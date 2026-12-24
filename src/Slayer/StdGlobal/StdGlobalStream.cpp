#include "StdGlobalStream.h"
#include "EGInterface.h"
#include <string.h>

#include "StdDynArray.hpp"
#include "../Standard/StdTrivialMemoryPool.h"
#include "StdGlobalParams.h"
#include "../StdOS/PC/StdThreading_PCXbox.h"
#include "../StdOS/StdThreading.h"
#include "../Standard/StdTimer.h"

enum { STREAMGROUP_INITIALLY_LOADED = 1, STREAMGROUP_UI_OWNED = 4, STREAMGROUP_CANCELLED = 8, STREAMGROUP_LARGEST = 0x10, STREAMGROUP_ACTIVATION_DEFERRED = 0x20 };
static const STD_CRITSEC_CATEGORY STD_CRITSEC_STREAMGROUPTRIGGERLIST_PC = static_cast<STD_CRITSEC_CATEGORY>(35); // The PC build locks the trigger list with 35; the shared enum's STREAMGROUPTRIGGERLIST is 34.
static bool s_bTempHackForceShutdown = false; static bool s_bStrMgrStarted = false;
volatile bool TStreamManager::s_bStreamThreadBusy = false; // volatile: X360 PDB streaming state member.
volatile bool TStreamManager::s_bDestroyThread = false; // volatile: X360 PDB streaming state member.
static volatile int s_iPendingGroupListIndex = 0; // volatile: ProcessPendingGroupList (0x10f314c0) loads it into a register before the slot compare, as VC8 does only for a volatile operand.
int nResourceBytes = 0; // GLOBAL: SHH 0x11df459c
TSynchronizationEvent* TStreamManager::s_pIOSyncEvent = 0;
static int s_aPendingGroupsForLoad[8];
TSynchronizationEvent* TStreamManager::s_pStreamThreadSignal = 0;
int s_cancelFrames;
int StreamingLogEntryIndex;
int s_tickFrame;
// Counts how many extra copies of one resource the stream groups contain.
struct TDuplicateResource
{
	TIDString filename;
	unsigned short type;
	unsigned short duplicationCount;
};

static const char* g_groupStateNames[7] = { "In Memory", "Loading", "Triggered", "Unloaded", "Unload", "Nothing" };
static const char pStreamingLogFileName[] = "streaming.log"; static const char pStreamingLogLineFeed[] = "\r\n"; // One unpooled copy each (0x117483fc, 0x1174840c) serves StreamingLog and EnableStreaming.
enum { BYTES_PER_MEGABYTE = 1024 * 1024 };
static const float EmulatedStreamingBandwith = 5.5f; // Emulated streaming rate; unpooled at 0x11748410.

#include <windows.h>

TStreamManager::TStreamingTransactionTrail TStreamManager::StreamingTransactions[64];

































































































































































// Appends a line to streaming.log if the streaming log is enabled.
void TStreamManager::StreamingLog(TString logString) // FUNCTION: SHH 0x10f2a3e0
{
	if (m_bStreamLogEnabled)
	{
		const TStdFileHandle* logFile = StdFile::Open(AppendAccess, pStreamingLogFileName, true);
		if (logFile)
		{

			StdFile::Serialize(logFile, logString.Length(), (void*)*logString);
			StdFile::Serialize(logFile, sizeof(pStreamingLogLineFeed) - 1, (void*)pStreamingLogLineFeed);
			StdFile::Close(logFile);
		}
	}
}
// Returns true while files are opened or read and right after activation, false for all other states.
bool TStreamManager::StateIsStreamThreadManaged(TStreamManager::eStreamingResourceState eState) // FUNCTION: SHH 0x10f2a490
{
	switch (eState)
	{
	case StreamingStateIdle:
	case StreamingStateDeactivateGroup:
	case StreamingStateWait:
	case StreamingStateResetGroup:
	case StreamingStateActivateGroup:
		return false;
	default:
		return true;
	}
}







// Resets the stream manager to an empty state: no buckets, groups, sectors or callbacks, and streaming off. The
// "white" texture becomes the placeholder for textures that are not loaded yet.
void TStreamManager::Init() // FUNCTION: SHH 0x10f2a4c0
{
	m_bInitialLoadPhase = false;
	m_bAllowGroupActivation = false;
	m_Buckets.Reset();
	m_Groups.Reset();
	m_Sectors.Reset();
	m_Callbacks.Reset();
	m_StreamingResources.Reset();
	m_StreamingResourceCatalog.Reset();
	m_StreamingInstanceData.Reset();
	m_validationWarnings.Reset();
	m_dQueuedGroupsForActivation.Reset();

	m_bStreamingEnabled = false;
	m_bEmulateStreaming = false;
	m_bPackModeEnabled = false;
	m_bStreamLogEnabled = false;
	m_TotalSizeOfAssets = 0;
	m_pDummyStreamTexture = 0;
	m_StreamingResourceState = StreamingStateIdle;
	m_pStreamingResource = 0;
	SetCurrentStreamGroup(GlobalStreamingGroup);
	m_PakFilename = "";
	m_AsyncFile = 0;
	m_AsyncStreamingResult.bOperationComplete = false;
	m_waitFrames = 0;
	m_SavedSetting = -1;
	StreamingLogEntryIndex = 0;
	s_cancelFrames = 0;
	s_tickFrame = 0;
	m_ShutDownState = SD_Idle;
	m_ShutDownFlags = SDFLAG_None;
	m_pTempStreamBuffer = 0;
	m_iDeferredCallbackQueuePos = -1;
	m_pStreamJobHead = 0;
	m_pStreamJobTail = 0;
	m_pStreamJobFreeList = 0;
	m_pFinalizeStreamJob = 0;
	m_currentExternalJobName.Empty();
	memset(m_LoadCallback, 0, sizeof(m_LoadCallback));
	memset(m_UnloadCallback, 0, sizeof(m_UnloadCallback));
	memset(m_InitCallback, 0, sizeof(m_InitCallback));

	TString DummyName("white");
	TString DummyExt;
	DummyExt.Set("%s", IStandard->base.pIF->pRes->QueryResourceTypeExtension(RESOURCETYPE_TEXTURE));
	DummyExt.ToLower();
	DummyName.Append(*DummyExt);
	TResource_Base* pResource = IStandard->base.pIF->pRes->GetResource(TFileName(*DummyName, LOWERCASE), RESOURCETYPE_TEXTURE);
	m_pDummyStreamTexture = pResource->m_pData;
	ASSERT(m_pDummyStreamTexture != NULL);
	for (unsigned int i = 0; i < sizeof(s_aPendingGroupsForLoad) / sizeof(s_aPendingGroupsForLoad[0]); ++i)
		s_aPendingGroupsForLoad[i] = GlobalStreamingGroup;
	s_iPendingGroupListIndex = 0;
}



















// Frees the buckets and the external jobs and starts again from an empty state.
void TStreamManager::ReInit() // FUNCTION: SHH 0x10f2a950 // Open. The calls agree, and the array-reset path reserves a different stack frame.
{
	m_StreamingResourceCatalog.Reset();
	FreeStreamBuckets();
	CleanupExternalJobs();
	Init();


















}

// Frees the external jobs. The link to the next job is overwritten before it is followed, so only the first
// waiting job is freed. If there are unused jobs as well, the loop never ends.
void TStreamManager::CleanupExternalJobs() // FUNCTION: SHH 0x10f2a990
{
	TStreamingJob* pActiveJob = m_pStreamJobHead;
	while (pActiveJob)
	{
		// The original advances through the link after replacing it with the free-list head.
		pActiveJob->pNext = m_pStreamJobFreeList;
		m_pStreamJobFreeList = pActiveJob;
		pActiveJob = pActiveJob->pNext;
	}
	m_pStreamJobHead = 0;
	m_pStreamJobTail = 0;

	TStreamingJob* pFreeJob = m_pStreamJobFreeList;
	while (pFreeJob)
	{
		TStreamingJob* pNext = pFreeJob->pNext;
		if (!Mem_DataIsInGlobalHeap(pFreeJob))
			delete pFreeJob;
		pFreeJob = pNext;
	}
}


// Allocates the memory pool of a stream bucket. It gets only 30 percent of the given size in megabytes, rounded
// up to 4 KB; outBufferSize returns that size in bytes. When streaming is only emulated, no memory is allocated
// and the result is NULL.
TTrivialMemoryPool* TStreamManager::AllocateStreamingBuffer(TIDString bucketName, int IdBuffer, float Size, unsigned int& outBufferSize, TMemoryGroup category) // FUNCTION: SHH 0x10f2aa70
{
	TTrivialMemoryPool* pBuffer = NULL;
	const unsigned int AlignmentMod = 4095;

	Size *= 0.3f;
	outBufferSize = (unsigned int)(Size * (1024.0 * 1024.0));
	outBufferSize += AlignmentMod;
	outBufferSize &= ~AlignmentMod;

	StreamingLog(TString("Bucket \"%s\" %s % 3.2f MB for memory pool #%d.", bucketName.ToCharPtr(), m_bEmulateStreaming ? "set to size" : "allocating", Size, IdBuffer));

	if (!m_bEmulateStreaming)
	{
		Mem_PushCategory("StreamBucket", category);
		pBuffer = new TTrivialMemoryPool(IdBuffer, outBufferSize, 0, PoolUse_LevelStreaming);
		if (pBuffer)
			pBuffer->Init();
		Mem_PopCategory("StreamBucket");

		StreamingLog(TString("Memory pool #%d has range (0x%p - 0x%p).", IdBuffer, pBuffer, reinterpret_cast<unsigned char*>(pBuffer) + outBufferSize));
	}

	return pBuffer;
}















// Queues a job from outside the stream manager. Update() runs pExecCallback, and SynchronizeWithRender() then
// runs pSyncCallback if there is one. Jobs run in the order they were added.
void TStreamManager::AddExternalJob(TIDString& jobID, void (*pExecCallback)(const TIDString&, void*), void (*pSyncCallback)(const TIDString&, void*), void* pUserData) // FUNCTION: SHH 0x10f2ac50
{
	m_streamJobListCritSec.Enter();


	TStreamingJob* pNewJob = NULL;
	if (m_pStreamJobFreeList)
	{
		pNewJob = m_pStreamJobFreeList;
		pNewJob->Reset();
		m_pStreamJobFreeList = m_pStreamJobFreeList->pNext;
	}
	else
	{
		pNewJob = new TStreamingJob;
	}

	ASSERT(pNewJob);
	if (!pNewJob)
		return;

	pNewJob->jobID = jobID;
	pNewJob->pExecCallback = pExecCallback;
	pNewJob->pSyncCallback = pSyncCallback;
	pNewJob->pUserData = pUserData;


	if (m_pStreamJobTail)
	{
		m_pStreamJobTail->pNext = pNewJob;
		m_pStreamJobTail = pNewJob;
	}
	else
	{
		m_pStreamJobTail = pNewJob;
		m_pStreamJobHead = pNewJob;
	}

	m_streamJobListCritSec.Exit();
}






// Adds a stream bucket, the memory that the groups assigned to it take turns to use. A bucket of that name that
// has no memory yet gets it now. Returns its index, or -1 if streaming is off or the size is not between 0 and
// 512 MB.
signed char TStreamManager::RegisterStreamBucket(TIDString name, float Size, TMemoryGroup category) // FUNCTION: SHH 0x10f2ae10
{
	if (!m_bStreamingEnabled)
		return -1;

	if (Size < 0.0 || Size > 512.0)
	{
		m_validationWarnings.Add(TString("Ignoring Stream Bucket \"%s\" with invalid size of %f MB!", name.ToCharPtr(), Size));
		Warning(WARNING_LevelDesign, m_validationWarnings[m_validationWarnings.Length() - 1]);
		return -1;
	}

	unsigned int BufferSize = 0;
	int iBucket = m_Buckets.Length();
	while (iBucket--)
	{
		StreamingBucket& Bucket = m_Buckets[iBucket];
		if (Bucket.name == name)
		{
			if (Size != 0.0 && !Bucket.pBuffer)
			{
				Bucket.pBuffer = AllocateStreamingBuffer(name, iBucket, Size, BufferSize, category);
				Bucket.size = (float)BufferSize;
				Bucket.category = category;
			}
			return (signed char)iBucket;
		}
	}

	StreamingBucket Bucket;
	iBucket = m_Buckets.Length();
	Bucket.name = name;
	Bucket.occupyingGroupIndex = -1;
	Bucket.category = category;
	if (Size > 0.0)
	{
		Bucket.pBuffer = AllocateStreamingBuffer(name, m_Buckets.Length(), Size, BufferSize, category);
		Bucket.size = (float)BufferSize;
	}
	else
	{
		Bucket.pBuffer = NULL;
		Bucket.size = 0.0f;
	}
	m_Buckets.Add(Bucket);
	return (signed char)iBucket;
}










// Returns the memory pool of the bucket that a group loads into, or NULL for the global group.
TTrivialMemoryPool* TStreamManager::GetStreamBucketFromGroup(int IdGroup) // FUNCTION: SHH 0x10f2b1c0
{
	ASSERT(IdGroup > GlobalStreamingGroup);
	if (IdGroup < 0)
		return 0;

	return m_Buckets[m_Groups[IdGroup].bucketIndex].pBuffer;

}










// Returns the index of the bucket that a group loads into, or -1 if it has none.
int TStreamManager::GetStreamBucketIndexFromGroupIndex(int IdGroup) // FUNCTION: SHH 0x10f2b240
{
	int index = m_Groups[IdGroup].bucketIndex;
	return index;
}


// Returns the size of a bucket in bytes, or 0 if it has no memory yet.
float TStreamManager::GetStreamBucketSizeFromIndex(int IdBucket) // FUNCTION: SHH 0x10f2b270
{
	return m_Buckets[IdBucket].size;
}



// Returns the name of a bucket, for logs and reports.
const char* TStreamManager::GetStreamBucketNameFromIndex(int IdBucket) // FUNCTION: SHH 0x10f2b2a0
{
	return m_Buckets[IdBucket].name.ToCharPtr();
}

// Adds a stream group, or updates the one with this name, and assigns it to a bucket if one is given. If two
// groups in a bucket are set to load at level start, only the one registered last keeps that flag. Returns the
// group's index, or -1 if streaming is off or the name is empty.
signed char TStreamManager::RegisterStreamGroup(TIDString groupName, TIDString bucketName, unsigned int Flags) // FUNCTION: SHH 0x10f2b2d0
{
	if (!m_bStreamingEnabled)
		return -1;

	if (groupName.IsEmpty())
	{
		m_validationWarnings.Add("Trying to register an unnamed Stream Group!");
		Warning(WARNING_LevelDesign, m_validationWarnings[m_validationWarnings.Length() - 1]);
		return -1;
	}

	bool bGroupAlreadyExists = false;
	StreamingGroup* pGroup;
	int iGroup = m_Groups.Length();
	while (iGroup--)
	{
		StreamingGroup& Group = m_Groups[iGroup];
		if (Group.name == groupName)
		{
			bGroupAlreadyExists = true;
			pGroup = &m_Groups[iGroup];
			break;
		}
	}

	if (!bGroupAlreadyExists)
	{
		StreamingGroup Group;
		iGroup = m_Groups.Length();
		Group.bucketIndex = -1;
		Group.flags = 0;
		Group.name = groupName;
		Group.pDummyTexture = m_pDummyStreamTexture;
		Group.totalAssetSize = 0.0f;
		Group.estimatedSize = 0.0f;
		Group.bandwidth = 0.0f;
		Group.status = STREAM_UNLOADED;
		m_Groups.Add(Group);
		pGroup = &m_Groups[iGroup];
	}

	if (!bucketName.IsEmpty())
	{
		pGroup->bucketIndex = RegisterStreamBucket(bucketName, 0.0f, MEMORYGROUP_UNCATEGORIZED);
		pGroup->flags = Flags;
		StreamingLog(TString("Group \"%s\" (group %d) using bucket \"%s\".", groupName.ToCharPtr(), iGroup, bucketName.ToCharPtr()));
		if (pGroup->flags & STREAMGROUP_INITIALLY_LOADED)
			StreamingLog(TString("Group \"%s\" flagged to load before level start.", groupName.ToCharPtr()));
	}

	if (pGroup->flags & STREAMGROUP_INITIALLY_LOADED)
	{
		int iTestGroup = m_Groups.Length();
		while (iTestGroup--)
		{
			if (iTestGroup == iGroup)
				continue;

			if ((m_Groups[iTestGroup].flags & STREAMGROUP_INITIALLY_LOADED) && m_Groups[iTestGroup].bucketIndex == pGroup->bucketIndex)
			{
				m_Groups[iTestGroup].flags &= ~STREAMGROUP_INITIALLY_LOADED;
				Warning(WARNING_LevelDesign, TErrorString("Stream groups \"%s\" and \"%s\" are both set to load at level start, but they are in the same bucket.  Only the second group will be loaded.", m_Groups[iTestGroup].name.ToCharPtr(), pGroup->name.ToCharPtr()));
			}
		}
	}
	return (signed char)iGroup;
}

























// Returns the size in bytes counted for a group's textures so far. Goes back to 0 when the group is unloaded or
// loaded again.
float TStreamManager::GetStreamGroupSizeFromIndex(int IdGroup) // FUNCTION: SHH 0x10f2b850
{


	return m_Groups[IdGroup].totalAssetSize;
}


// Returns whether a group is unloaded, triggered, loading or in memory.
TStreamGroupState TStreamManager::GetStreamGroupStateByIndex(int groupIndex) // FUNCTION: SHH 0x10f2b880
{
	return m_Groups[groupIndex].status;
}


// Returns the total file size in bytes of a group's resources, as estimated when they were cataloged.
float TStreamManager::GetStreamGroupEstimatedSizeFromIndex(int IdGroup) // FUNCTION: SHH 0x10f2b8b0
{


	return m_Groups[IdGroup].estimatedSize;
}


// Returns the group that is being loaded or unloaded at the moment, or -1 if there is none.
int TStreamManager::GetCurrentStreamGroup() // FUNCTION: SHH 0x10f2b8e0
{
	return m_CurrentStreamingGroup;
}


// Sets the group that is being loaded or unloaded; -1 means none.
void TStreamManager::SetCurrentStreamGroup(int nGroup) // FUNCTION: SHH 0x10f2b900
{
	m_CurrentStreamingGroup = nGroup;
}



// Returns the name of a group, for logs and reports.
const char* TStreamManager::GetStreamGroupNameFromIndex(int IdGroup) // FUNCTION: SHH 0x10f2b920
{
	return m_Groups[IdGroup].name.ToCharPtr();
}



// Sets the texture that stands in for a group's textures while they are not loaded. It must not be NULL. The
// global group is ignored.
void TStreamManager::SetStreamGroupDummyTexture(int groupIndex, void* pDummyTexture) // FUNCTION: SHH 0x10f2b950
{
	if (groupIndex > GlobalStreamingGroup)
	{
		ASSERTMSG(pDummyTexture != NULL, "You may not set a stream group dummy texture to NULL.\nDoing so will cause the \"__missingTexture\" texture to appear instead of the streamed texture. See TRndTexture::CreateFromAsset().");
		m_Groups[groupIndex].pDummyTexture = pDummyTexture;
	}
}









// Returns the texture that stands in for a group's textures while they are not loaded. For the global group or
// an unknown one, this is the common "white" texture.
void* TStreamManager::GetStreamGroupDummyTexture(int groupIndex) // FUNCTION: SHH 0x10f2ba10
{
	if (groupIndex > GlobalStreamingGroup && groupIndex < m_Groups.Length())
		return m_Groups[groupIndex].pDummyTexture;
	return m_pDummyStreamTexture;





}









// Returns a resource by its index in the list of all streaming resources. The index is not checked.
TResource_Base* TStreamManager::GetStreamingResourceByIndex(int resourceIndex) // FUNCTION: SHH 0x10f2ba60
{
	return m_StreamingResources[resourceIndex];
}

// Adds a function that is called with the group's index each time a stream group has become active. Adding the
// same function and data twice has no effect.
void TStreamManager::RegisterStreamingCallback(void (*callback)(int, void*), void* pData) // FUNCTION: SHH 0x10f2ba90
{
	StreamingCallback handler = { callback, pData };
	unsigned int i;
	for (i = 0; i < (unsigned int)m_Callbacks.Length(); ++i)
	{
		if (m_Callbacks[i].pFunc == callback && m_Callbacks[i].pData == pData)
			break;
	}
	if (i == (unsigned int)m_Callbacks.Length())
		m_Callbacks.Add(handler);






}


// Finds a stream group by name. Returns its index, or -1 if there is no such group.
signed char TStreamManager::GetStreamGroupIndexFromGroupName(TIDString groupName) // FUNCTION: SHH 0x10f2bb40
{
	int i = m_Groups.Length();
	while (i--)
	{
		const TIDString& name = m_Groups[i].name;
		if (name == groupName)
			return (signed char)i;
	}
	return GlobalStreamingGroup;
}

// Returns the index of the group that a sector is linked to, or -1 if the sector is not registered.
signed char TStreamManager::GetStreamGroupIndexFromSectorName(const char* pSectorName) // FUNCTION: SHH 0x10f2bc50
{
	if (!StrLen(pSectorName))
	{
		ASSERTMSG(0, "Called GetStreamGroupIndexFromSectorName() without specifying a valid name!");
		return GlobalStreamingGroup;
	}
	int i = m_Sectors.Length();
	while (i--)
	{
		StreamingSector& sector = m_Sectors[i];
		if (!StrICmp(sector.name, pSectorName))
			return (signed char)sector.groupIndex;
	}
	return GlobalStreamingGroup;
}













// Links a sector to a stream group, and adds the group if it does not exist yet. Warns and does nothing if
// either name is missing.
void TStreamManager::RegisterStreamSector(const char* sectorName, TIDString groupName) // FUNCTION: SHH 0x10f2bd50
{
	if (!m_bStreamingEnabled)
		return;

	if (!sectorName)
	{
		m_validationWarnings.Add("Ignoring ISectorInfo registration. This ISectorInfo is not linked to a SectorBound!");
		Warning(WARNING_LevelDesign, m_validationWarnings[m_validationWarnings.Length() - 1]);
		return;
	}

	if (groupName.IsEmpty())
	{
		m_validationWarnings.Add(TString("Ignoring ISectorInfo \"%s\" that specifies an unnamed Stream Group!", sectorName));
		Warning(WARNING_LevelDesign, m_validationWarnings[m_validationWarnings.Length() - 1]);
		return;
	}

	int idSector = m_Sectors.Length();
	StreamingSector Sector;
	Sector.name = sectorName;
	Sector.groupIndex = RegisterStreamGroup(groupName, TIDString(""), 0);
	m_Sectors.Add(Sector);

	StreamingLog(TString("Sector \"%s\" links to group \"%s\".", sectorName, groupName.ToCharPtr()));
}







// Adds a resource to the list of streaming resources. Does nothing if streaming is off.
void TStreamManager::RegisterStreamingResource(TResource_Base* pRes) // FUNCTION: SHH 0x10f2c040
{
	if (!m_bStreamingEnabled)
		return;

	m_StreamingResources.Add(pRes);
}


// Sets the function that loads streamed resources of a type.
void TStreamManager::RegisterLoadCallback(void*(*callback)(TArchive&, int, const TFileName&, void*), RESOURCETYPE type) // FUNCTION: SHH 0x10f2c070
{
	m_LoadCallback[type] = callback;
}


// Sets the function that frees streamed resources of a type.
void TStreamManager::RegisterUnloadCallback(void (*callback)(void*), RESOURCETYPE type) // FUNCTION: SHH 0x10f2c090
{
	m_UnloadCallback[type] = callback;
}


// Sets the function that prepares streamed resources of a type when their group is activated.
void TStreamManager::RegisterInitCallback(void (*callback)(void*), RESOURCETYPE type) // FUNCTION: SHH 0x10f2c0b0
{
	m_InitCallback[type] = callback;
}







// Tells an object when the resource it uses is loaded, activated, deactivated or unloaded, through one function
// for each event. An object is registered only once; a second call for it is ignored. Does nothing if streaming
// is off or emulated.
void TStreamManager::RegisterInstanceCallback(TResource_Base* pMaster, void* pThis, void* pData, void (*pCallbackLoad)(TResource_Base*, void*, void*), void (*pCallbackActivate)(TResource_Base*, void*, void*), void (*pCallbackDeactivate)(TResource_Base*, void*, void*), void (*pCallbackUnload)(TResource_Base*, void*, void*)) // FUNCTION: SHH 0x10f2c0d0
{
	if (!m_bStreamingEnabled || m_bEmulateStreaming)
		return;

	int i = m_StreamingInstanceData.Length();
	while (i--)
	{
		const StreamingInstanceData& instance = m_StreamingInstanceData[i];
		if (instance.pInstance == pThis)
			return;
	}

	pMaster->m_flags |= RESOURCEFLAG_HAS_STREAMING_INSTANCES;
	StreamingInstanceData InstanceData;
	InstanceData.pMaster = pMaster;
	InstanceData.pInstance = pThis;
	InstanceData.pData = pData;
	InstanceData.pLoad = pCallbackLoad;
	InstanceData.pActivate = pCallbackActivate;
	InstanceData.pDeactivate = pCallbackDeactivate;
	InstanceData.pUnload = pCallbackUnload;
	m_StreamingInstanceData.Add(InstanceData);
}















// Stops telling an object about streaming of one resource.
void TStreamManager::RemoveInstanceCallback(TResource_Base* pMaster, void* pThis) // FUNCTION: SHH 0x10f2c190
{
	int i = m_StreamingInstanceData.Length();
	while (i--)
	{
		StreamingInstanceData& instance = m_StreamingInstanceData[i];
		if (instance.pInstance == pThis && instance.pMaster == pMaster)
			m_StreamingInstanceData.Remove(i);
	}







}


// Stops telling an object about streaming of any resource. Call this before the object is deleted.
void TStreamManager::RemoveInstanceCallbacks(void* pInstance) // FUNCTION: SHH 0x10f2c200
{
	int i = m_StreamingInstanceData.Length();
	while (i--)
	{
		StreamingInstanceData& instance = m_StreamingInstanceData[i];
		if (instance.pInstance == pInstance)
			m_StreamingInstanceData.Remove(i);
	}
}
// Asks for a shutdown. Update() and SynchronizeWithRender() must both keep running to unload all groups.
void TStreamManager::BeginShutDown() // FUNCTION: SHH 0x10f2c260
{
	ASSERTMSG(Threading_GetCurrentThreadIndex() == 0, "StreamMgr Shutdown() can only be called from the main thread!");
	m_ShutDownState = SD_ForceUnloadStreamGroups;
}

















// Frees the buckets, the external jobs and all lists of groups, sectors, resources and callbacks.
void TStreamManager::CompleteShutDown() // FUNCTION: SHH 0x10f2c310
{
	delete [] m_pTempStreamBuffer;
	m_pTempStreamBuffer = 0;
	CleanupExternalJobs();
	FreeStreamBuckets();
	m_Groups.Reset();
	m_Sectors.Reset();
	m_Callbacks.Reset();
	m_StreamingResources.Reset();
	m_StreamingResourceCatalog.Reset();
	m_StreamingInstanceData.Reset();
	m_validationWarnings.Reset();
}














// Frees the memory of all stream buckets that is not in the global heap and removes those buckets from the
// list. Also frees the temporary buffer.
void TStreamManager::FreeStreamBuckets() // FUNCTION: SHH 0x10f2c3e0
{
	int numBuffers = m_Buckets.Length();
	while (numBuffers--)
	{
		StreamingBucket& entry = m_Buckets[numBuffers];
		if (!Mem_DataIsInGlobalHeap(entry.pBuffer))
		{
			delete entry.pBuffer;
			entry.pBuffer = 0;
			m_Buckets.Remove(numBuffers);
		}
	}
	if (m_pTempStreamBuffer)
	{
		delete [] m_pTempStreamBuffer;
		m_pTempStreamBuffer = 0;
	}
}



// Creates the synchronization events and starts empty, with streaming off. The memory category pushed here is
// never popped.
TStreamManager::TStreamManager() // FUNCTION: SHH 0x10f2c4d0
{
	Mem_PushCategory("Streaming Compression Buffers", MEMORYGROUP_FIXED_OVERHEAD);
	s_pIOSyncEvent = new TSynchronizationEvent(true, true);
	s_pStreamThreadSignal = new TSynchronizationEvent(false, true);
	Init();
}



















// Frees everything the manager still holds. The shutdown must be complete by then.
TStreamManager::~TStreamManager() // FUNCTION: SHH 0x10f2c6b0
{
	ASSERTMSG(IsShutdownComplete(), "Cannot delete the StreamMgr without first shutting it down!");
	delete s_pIOSyncEvent;
	s_pIOSyncEvent = 0;
	delete s_pStreamThreadSignal;
	s_pStreamThreadSignal = 0;
	CompleteShutDown();
}



























// Does the part of streaming that happens at the start of a frame, before anything is rendered: finishes an
// external job, activates a group that has been loaded, deactivates and unloads the group it replaces, and
// calls the functions registered for newly active groups. During the initial load, Update() calls it.
void TStreamManager::SynchronizeWithRender() // FUNCTION: SHH 0x10f2c900
{
	if (!m_bStreamingEnabled)
		return;

	if (m_pFinalizeStreamJob)
	{
		if (m_pFinalizeStreamJob->pSyncCallback)
			m_pFinalizeStreamJob->pSyncCallback(m_pFinalizeStreamJob->jobID, m_pFinalizeStreamJob->pUserData);

		m_streamJobListCritSec.Enter();
		m_pFinalizeStreamJob->pNext = m_pStreamJobFreeList;
		m_pStreamJobFreeList = m_pFinalizeStreamJob;
		m_currentExternalJobName.Empty();
		m_streamJobListCritSec.Exit();
		m_pFinalizeStreamJob = NULL;
	}

	if (m_bAllowGroupActivation && m_StreamingResourceState == StreamingStateIdle && m_dQueuedGroupsForActivation.Length() != 0)
	{









		ASSERTMSG(RunningFromMainThread, "Group activation can only occur from main thread!");
		int iGroupIndex = m_dQueuedGroupsForActivation.Pop();
		StreamingGroup& Group = m_Groups[iGroupIndex];
		Group.status = STREAM_LOADING;
		SetCurrentStreamGroup(iGroupIndex);
		m_StreamingResourceState = StreamingStateActivateGroup;
		Log(TString("STREAMING: Activating deferred Group %d.", iGroupIndex));
	}

	m_waitFrames++;
	s_cancelFrames++;

	if (GetCurrentStreamGroup() != -1)
	{
		StreamingGroup& group = m_Groups[GetCurrentStreamGroup()];
		int bucketIndex = group.bucketIndex;

		switch (m_StreamingResourceState)
		{
		case StreamingStateActivateGroup:
			{
				TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_STREAMINGUPDATE));
				int index;
				int count;
				GetGroupOffsetAndCount(GetCurrentStreamGroup(), index, count);
				for (int iResource = index; iResource < count; iResource++)
				{
					TResource_Base* pResource = m_StreamingResources[iResource];
					pResource->m_pData = pResource->m_pStreamedData;
					if (m_InitCallback[pResource->m_type])
						m_InitCallback[pResource->m_type](pResource->m_pData);
					if (pResource->m_flags & RESOURCEFLAG_HAS_STREAMING_INSTANCES)
						NotifyInstances(pResource, StreamingCallbackTypeActivate);
					pResource->m_flags |= RESOURCEFLAG_IN_MEMORY;
				}
				m_StreamingResourceState = StreamingStateGroupActivated;
				group.flags &= ~STREAMGROUP_ACTIVATION_DEFERRED;
			}
			break;

		case StreamingStateDeactivateGroup:




























			ASSERTMSG(InvalidStreamingBucket < bucketIndex, *TString("\"%s\" is streaming into a non-existent stream bucket (index %d)", group.name, bucketIndex));
			ASSERTMSG(GetCurrentStreamGroup() != m_Buckets[bucketIndex].occupyingGroupIndex || group.status == STREAM_UNLOAD, "Hey! Wait a minute! Why are we replacing this group with itself?");
			m_PreviousOccupantGroup = m_Buckets[bucketIndex].occupyingGroupIndex;
			if (m_PreviousOccupantGroup > -1)
			{
				TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_STREAMINGUPDATE));
				int index;
				int count;
				GetGroupOffsetAndCount(m_PreviousOccupantGroup, index, count);
				for (int iResource = index; iResource < count; iResource++)
				{
					TResource_Base* pResource = m_StreamingResources[iResource];
					int type = pResource->m_type;
					if (type == RESOURCETYPE_SECTOR || type == RESOURCETYPE_MODEL)
						RemoveGroupCallback(pResource, m_Groups[m_PreviousOccupantGroup].pDummyTexture);
					if (pResource->m_flags & RESOURCEFLAG_HAS_STREAMING_INSTANCES)
						NotifyInstances(pResource, StreamingCallbackTypeDeactivate);
					pResource->m_flags &= ~RESOURCEFLAG_IN_MEMORY;
				}
			}
			m_waitFrames = 0;
			m_StreamingResourceState = StreamingStateWait;
			break;

		case StreamingStateResetGroup:
			{
				TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_STREAMINGUPDATE));
				if (!m_bEmulateStreaming && m_PreviousOccupantGroup != -1 && m_Groups[m_PreviousOccupantGroup].status == STREAM_TRIGGERED)
				{
					group.status = STREAM_UNLOADED;
					m_CurrentStreamingGroup = -1;
					m_PreviousOccupantGroup = -1;
					m_Buckets[bucketIndex].occupyingGroupIndex = -1;
					m_StreamingResourceState = StreamingStateIdle;
					break;
				}

				if (!m_bEmulateStreaming && m_PreviousOccupantGroup != -1 && m_PreviousOccupantGroup > -1)
				{






































					ASSERTMSG(bucketIndex == m_Groups[m_PreviousOccupantGroup].bucketIndex, "Current stream group is resetting a group in a different bucket!!");
					int index;
					int count;
					GetGroupOffsetAndCount(m_PreviousOccupantGroup, index, count);
					for (int iResource = index; iResource < count; iResource++)
					{
						TResource_Base* pResource = m_StreamingResources[iResource];
						int type = pResource->m_type;
						if (type == RESOURCETYPE_TEXTURE)
							RemoveGroupCallback(pResource, m_Groups[m_PreviousOccupantGroup].pDummyTexture);
						else
							ResetGroupCallback(pResource, NULL);
						if (pResource->m_flags & RESOURCEFLAG_HAS_STREAMING_INSTANCES)
							NotifyInstances(pResource, StreamingCallbackTypeUnload);
					}

					if (!m_bEmulateStreaming)
						m_Groups[m_PreviousOccupantGroup].totalAssetSize = 0.0f;

					TTrivialMemoryPool* pBuffer = m_Buckets[bucketIndex].pBuffer;
					pBuffer->Reset();
				}

				m_performance.syncTime = TTimerManager::GetClocksDeltaAndConvertMs(m_performance.timeMark) / 1000.0;
				m_performance.timeMark = TTimerManager::GetClocks();
				if (!m_bEmulateStreaming)
					m_performance.loadTime += m_performance.syncTime;

				if (group.status == STREAM_UNLOAD)
				{





























					ASSERTMSG(m_Buckets[bucketIndex].occupyingGroupIndex == GetCurrentStreamGroup(), "Current stream group was marked for unloading, but was not the previous occupant of its stream bucket.");
					m_Buckets[bucketIndex].occupyingGroupIndex = -1;
					SetCurrentStreamGroup(-1);
					group.status = STREAM_UNLOADED;
					m_StreamingResourceState = StreamingStateIdle;
				}
				else
				{
					if (m_PreviousOccupantGroup != -1)
						m_Groups[m_PreviousOccupantGroup].status = STREAM_UNLOADED;
					m_Buckets[bucketIndex].occupyingGroupIndex = GetCurrentStreamGroup();
					m_StreamingResourceState = StreamingStateResourceOpen;
				}
			}
			break;
		}
	}
	else if (m_iDeferredCallbackQueuePos < 0 && m_ShutDownState == SD_EndingThread)
	{
		IStandard->base.pIF->pStreamMgr->StreamManagerThreadShouldExit();
	}

	while (m_iDeferredCallbackQueuePos >= 0)
	{
		int groupIndex = m_aDeferredCallbackQueue[m_iDeferredCallbackQueuePos];
		m_iDeferredCallbackQueuePos--;
		int iCallback = m_Callbacks.Length();
		while (iCallback--)
		{
			StreamingCallback& callback = m_Callbacks[iCallback];
			callback.pFunc(groupIndex, callback.pData);
		}
	}
}

















// The PC frame orders the group and sector loop locals as other names do: the X360 PDB's groupIndex, iGroupParent and sectorIndex give the reverse slots.
bool TStreamManager::ValidateStreamingScheme() // FUNCTION: SHH 0x10f2d660
{
	int numErrors = 0;
	int numAbortErrors = 0;
	bool bEmptyEntries = false;

	int iEntry = m_Buckets.Length();
	while (iEntry--)
	{
		if (m_Buckets[iEntry].pBuffer == NULL)
		{
			bEmptyEntries = true;
		}
		else
		{
			bool bIsOrphan = true;
			bool bParentIsOrphan = true;
			int iParentGroup = -1;
			int groupNo = m_Groups.Length();
			int GroupLoadingCount = 0;

			while (groupNo--)
			{
				if (m_Groups[groupNo].bucketIndex == iEntry)
				{
					bIsOrphan = false;
					iParentGroup = groupNo;

					if (m_Groups[groupNo].flags & STREAMGROUP_INITIALLY_LOADED)
						GroupLoadingCount++;

					if (m_Groups[groupNo].flags & STREAMGROUP_UI_OWNED)
						bParentIsOrphan = false;

					int iSectorParent = -1;
					int iSector = m_Sectors.Length();
					while (iSector--)
					{
						if (m_Sectors[iSector].groupIndex == iParentGroup)
						{
							iSectorParent = iSector;
							bParentIsOrphan = false;
							break;
						}
					}
				}
			}

			if (bIsOrphan)
			{
				m_validationWarnings.Add(TString("Stream Bucket \"%s\" is wasting %.0f bytes of memory. No streaming groups link to it!", m_Buckets[iEntry].name.ToCharPtr(), m_Buckets[iEntry].size));
				Warning(WARNING_LevelDesign, m_validationWarnings[m_validationWarnings.Length() - 1]);
				numErrors++;
			}

			if (GroupLoadingCount > 1 || bParentIsOrphan)
			{
				groupNo = m_Groups.Length();
				while (groupNo--)
				{
					if (m_Groups[groupNo].bucketIndex == iEntry)
					{
						if (GroupLoadingCount > 1 && (m_Groups[groupNo].flags & STREAMGROUP_INITIALLY_LOADED))
						{
							m_validationWarnings.Add(TString("\"%s\" is flagged to be loaded on level start but shares bucket \"%s\" with others that are also flagged!", m_Groups[groupNo].name.ToCharPtr(), m_Buckets[iEntry].name.ToCharPtr()));
							Warning(WARNING_LevelDesign, m_validationWarnings[m_validationWarnings.Length() - 1]);
							numErrors++;
							numAbortErrors++;
						}

						if (bParentIsOrphan)
						{
							int iSectorParent = -1;
							int iSector = m_Sectors.Length();
							while (iSector--)
							{
								if (m_Sectors[iSector].groupIndex == iParentGroup)
								{
									iSectorParent = iSector;
									break;
								}
							}

							if (iSectorParent == -1)
							{
								int index;
								int count;
								GetGroupOffsetAndCount(groupNo, index, count);
								if (count == 0)
								{
									m_validationWarnings.Add(TString("Stream Bucket \"%s\" is wasting %.0f bytes of memory. No assets found in group \"%s\"!", m_Buckets[iEntry].name.ToCharPtr(), m_Buckets[iEntry].size, m_Groups[groupNo].name.ToCharPtr()));
									Warning(WARNING_LevelDesign, m_validationWarnings[m_validationWarnings.Length() - 1]);
									numErrors++;
								}
							}
						}
					}
				}
			}
		}
	}

	if (numAbortErrors > 0)
		Abort("More than one stream group is flagged to load into the same bucket at level start. See message log for details.");

	return numErrors == 0;
}










































// Returns true if the group is set to load before the level starts.
bool TStreamManager::GroupIsInitiallyLoaded(int groupIndex) // FUNCTION: SHH 0x10f2ddb0
{
	return (bool)(m_Groups[groupIndex].flags & STREAMGROUP_INITIALLY_LOADED);
}

// Turns streaming on or off, real or emulated, from pak or loose files, and starts a new log if asked to.
void TStreamManager::EnableStreaming(bool bEnable, bool bEmulate, bool bFromPak, bool bLogEnabled) // FUNCTION: SHH 0x10f2dde0
{
	m_bStreamingEnabled = bEnable;
	m_bStreamLogEnabled = bLogEnabled != 0;
	TString startMessage;

	if (m_bStreamingEnabled)
	{
		m_bEmulateStreaming = bEmulate;
		m_bPackModeEnabled = bFromPak;

		if (bLogEnabled)
		{
			if (m_bEmulateStreaming)
			{
				if (m_bPackModeEnabled)
				{
					startMessage.Set("[Emulating streaming (Pak Mode)]");
				}
				else
				{
					startMessage.Set("[Emulating streaming (Loose Assets Mode)]");
				}
			}
			else
			{
				if (m_bPackModeEnabled)
				{
					startMessage.Set("[Enabled streaming (Pak Mode)]");
				}
				else
				{
					startMessage.Set("[Enabled streaming (Loose Assets Mode)]");
				}
			}
		}
	}
	else
	{
		m_bEmulateStreaming = false;
		m_bPackModeEnabled = false;

		if (bLogEnabled)
			startMessage.Set("[Streaming is disabled for current map]");
	}

	if (bLogEnabled)
	{
		const TStdFileHandle* pLogFile = StdFile::Open(CreateAccess, pStreamingLogFileName, false);

		if (!pLogFile)
		{
			Warning(WARNING_Programming, "Unable to open streaming.log file");
			m_bStreamLogEnabled = false;
		}
		else
		{
			StdFile::Serialize(pLogFile, startMessage.Length(), const_cast<char*>(*startMessage));
			StdFile::Serialize(pLogFile, sizeof(pStreamingLogLineFeed) - 1, (void*)pStreamingLogLineFeed);
			StdFile::Serialize(pLogFile, sizeof(pStreamingLogLineFeed) - 1, (void*)pStreamingLogLineFeed);
			StdFile::Close(pLogFile);
		}
	}
}



// Remembers the level's name, from which the names of its streaming pak files are made.
void TStreamManager::SetMap(const char* szMapName) // FUNCTION: SHH 0x10f2e000
{
	m_PakFilename = szMapName;
	m_PakFilename.SetExt(".pak");
}

// Returns 4096 while a resource is streaming in, otherwise the given setting or one saved by an earlier call.
// The limit that is worked out from the size of all assets never reaches the result.
int TStreamManager::GetAutoDownResSetting(int setting) // FUNCTION: SHH 0x10f2e050
{
	int downRes = setting;
	if (m_SavedSetting == -1)
		m_SavedSetting = setting;

	if (m_bEmulateStreaming && m_TotalSizeOfAssets > 0)
	{
		int sizeMB = (int)((float)m_TotalSizeOfAssets * (1.0 / (1024.0 * 1024.0)));
		if (sizeMB > 200)
			downRes = 32;
		else if (sizeMB > 150)
			downRes = 64;
		else if (sizeMB > 100)
			downRes = 128;
		else if (sizeMB > 50)
			downRes = 256;
		else if (sizeMB > 25)
			downRes = 512;

		if (setting == 0 || setting > downRes)
			setting = downRes;
	}

	if (m_pStreamingResource)
	{
		setting = 4096;
	}
	else if (m_SavedSetting != -1)
	{
		setting = m_SavedSetting;
		m_SavedSetting = -1;
	}
	return setting;
}












// Returns where a group's resources are in the list of streaming resources. Index is the first one. Count is
// not a number of resources but the index after the last one.
void TStreamManager::GetGroupOffsetAndCount(int group, int& Index, int& Count) // FUNCTION: SHH 0x10f2e160
{
	if (group < m_Groups.Length())
	{
		Index = m_StreamingResourceCatalog[group].groupOffset;
		Count = Index + m_StreamingResourceCatalog[group].groupCount;
	}
	else
	{
		ASSERTMSG(0, TString("The Stream Manager was unable to find any resources for stream group index of %d (there are only %d stream groups)", group, m_Groups.Length()).GetBufPtr());
		Index = 0;
		Count = 0;
	}
}


























// Returns the total file size in bytes of the resources in all stream groups.
int TStreamManager::GetTotalStreamGroupAssetSizes() // FUNCTION: SHH 0x10f2e2b0
{
	int TotalSize = 0;
	int count = m_Groups.Length();
	while (count--)
	{
		int groupSize = 0;
		int iEnd;
		int iStart;
		GetGroupOffsetAndCount(count, iStart, iEnd);
		for (int index = iStart; index < iEnd; ++index)
			TallyAssetSizesCallback(m_StreamingResources[index], &groupSize);
		TotalSize += groupSize;
	}
	return TotalSize;
}






// Returns the number of registered stream groups.
int TStreamManager::GetNumStreamGroups() // FUNCTION: SHH 0x10f2e350
{
	return m_Groups.Length();
}


// Returns the number of registered stream buckets.
int TStreamManager::GetNumStreamBuckets() // FUNCTION: SHH 0x10f2e370
{
	return m_Buckets.Length();
}


// Returns the memory in bytes that the buckets of one memory group have allocated.
int TStreamManager::GetBucketAllocationsForCategory(TMemoryGroup category) // FUNCTION: SHH 0x10f2e390
{
	int i = m_Buckets.Length();
	int nBytes = 0;
	while (i--)
	{
		StreamingBucket& bucket = m_Buckets[i];
		if (bucket.category == category && bucket.pBuffer)
			nBytes += bucket.pBuffer->Query_AllocatedSize();
	}
	return nBytes;
}





// Sorts the resources by group and puts higher type numbers first, so textures come before models and sectors.
// Does nothing with pak files.
void TStreamManager::SortStreamingResources(TArray<TResource_Base *>& Resources) // FUNCTION: SHH 0x10f2e400
{
	if (m_bPackModeEnabled)
		return;

	int count = Resources.Length();
	for (int i = 0; i < count - 1; ++i)
	{
		for (int j = i + 1; j < count; ++j)
		{
			TResource_Base* pSelected = Resources[i];
			TResource_Base* pCandidate = Resources[j];
			if ((pSelected->m_streamGroup == pCandidate->m_streamGroup && pSelected->m_type < pCandidate->m_type) ||
				pSelected->m_streamGroup > pCandidate->m_streamGroup)
			{
				TResource_Base* pSwap = Resources[j];
				Resources[j] = Resources[i];
				Resources[i] = pSwap;
			}
		}
	}
}





// Sorts the streaming resources and records where each group's part of the list starts and how long it is. Also
// estimates the size of each group, marks the largest group of each bucket, and logs resources that occur in
// several groups.
void TStreamManager::CatalogStreamingResources(TArray<TResource_Base *>& Resources, TArray<TStreamManager::StreamingResourceCatalog>& Catalog) // FUNCTION: SHH 0x10f2e510
{
	SortStreamingResources(Resources);

	TArray<TDuplicateResource> tempResources;
	int iResource = Resources.Length();
	while (iResource--)
	{
		bool bDuplicateResource = false;
		TResource_Base* pResource = Resources[iResource];
		int iEntry = tempResources.Length();
		while (iEntry--)
		{
			TDuplicateResource& DupEntry = tempResources[iEntry];
			if (DupEntry.filename == pResource->m_filename && DupEntry.type == pResource->m_type)
			{
				DupEntry.duplicationCount++;
				bDuplicateResource = true;
				break;
			}
		}
		if (!bDuplicateResource)
		{
			TDuplicateResource DupEntry;
			DupEntry.filename = pResource->m_filename;
			DupEntry.type = pResource->m_type;
			DupEntry.duplicationCount = 0;
			tempResources.Add(DupEntry);
		}
	}

	int iEntry = tempResources.Length();
	while (iEntry--)
	{
		TDuplicateResource& DupEntry = tempResources[iEntry];
		if (DupEntry.duplicationCount > 0)
		{
			TString ResourceName = DupEntry.filename.ToString();
			ResourceName.Append(IStandard->base.pIF->pRes->QueryResourceTypeExtension(DupEntry.type));
			ResourceName.ToLower();
			StreamingLog(TString("%d groups contain duplicates of resource \"%s\"", DupEntry.duplicationCount + 1, *ResourceName));
		}
	}

	int iGroup = m_Groups.Length();
	Catalog.SetLength(iGroup, StreamingResourceCatalog());
	for (int j = 0; j < Catalog.Length(); ++j)
	{
		Catalog[j].groupOffset = -1;
		Catalog[j].groupCount = 0;
	}

	while (iGroup--)
	{
		int numResources = Resources.Length();
		while (numResources--)
		{
			TResource_Base* pResource = Resources[numResources];
			if (pResource->m_streamGroup == iGroup)
			{
				Catalog[iGroup].groupOffset = numResources;
				Catalog[iGroup].groupCount++;
				int size = (int)pResource->m_origSize;
				if (pResource->m_type == RESOURCETYPE_TEXTURE)
					size += (size + 4095) & 4096;
				m_Groups[iGroup].estimatedSize += (float)size;
			}
			else if (Catalog[iGroup].groupCount)
			{
				break;
			}
		}
	}

	int iBucket = m_Buckets.Length();
	while (iBucket--)
	{
		float fLargestGroupSize = -1.0f;
		int indexForLargetstGroup = -1;
		int iGroup = m_Groups.Length();
		while (iGroup--)
		{
			StreamingGroup& Group = m_Groups[iGroup];
			if (Group.bucketIndex == iBucket && fLargestGroupSize < Group.estimatedSize)
			{
				fLargestGroupSize = Group.estimatedSize;
				indexForLargetstGroup = iGroup;
			}
		}
		if (indexForLargetstGroup != -1)
			m_Groups[indexForLargetstGroup].flags |= STREAMGROUP_LARGEST;
	}


}









































// Catalogs the streaming resources of all groups and gives every streamed texture the placeholder of its group
// until it is loaded.
void TStreamManager::InitStreamGroups() // FUNCTION: SHH 0x10f2ea80
{
	CatalogStreamingResources(m_StreamingResources, m_StreamingResourceCatalog);
	m_TotalSizeOfAssets = GetTotalStreamGroupAssetSizes();
	int iGroup = m_Groups.Length();
	while (iGroup--)
	{
		TResource_Base* pResource = 0;
		StreamingGroup& Group = m_Groups[iGroup];
		int index, count;
		GetGroupOffsetAndCount(iGroup, index, count);
		void* pDummyTexture = m_Groups[iGroup].pDummyTexture;
		for (int iResource = index; iResource < count; ++iResource)
		{
			pResource = m_StreamingResources[iResource];
			if (pResource->m_type == RESOURCETYPE_TEXTURE)
				pResource->m_pData = pDummyTexture;
		}
	}
}








































// Reserves room for the groups that wait for activation. The started flag set here is not read anywhere.
void TStreamManager::Start() // FUNCTION: SHH 0x10f2eb70
{
	m_dQueuedGroupsForActivation.Reserve(m_Groups.Length());
	s_bStrMgrStarted = true;







}


// Adds a resource's file size in bytes to the total that pAppData points to.
void TStreamManager::TallyAssetSizesCallback(TResource_Base* pResource, void* pAppData) // FUNCTION: SHH 0x10f2ebb0
{
	int* pTotalSize = static_cast<int*>(pAppData);
	int assetSize = (int)pResource->m_origSize;
	*pTotalSize += assetSize;
}


































// Calls the objects that use a resource and tells them that it was loaded, activated, deactivated or unloaded.
void TStreamManager::NotifyInstances(TResource_Base* pResource, TStreamingCallbackType type) // FUNCTION: SHH 0x10f2ebe0
{
	int i = m_StreamingInstanceData.Length();
	while (i--)
	{
		StreamingInstanceData& instance = m_StreamingInstanceData[i];
		if (instance.pMaster == pResource)
		{
			void (*callback)(TResource_Base*, void*, void*) = 0;
			switch (type)
			{
			case StreamingCallbackTypeDeactivate:
				callback = instance.pDeactivate;
				break;
			case StreamingCallbackTypeUnload:
				callback = instance.pUnload;
				break;
			case StreamingCallbackTypeLoad:
				callback = instance.pLoad;
				break;
			case StreamingCallbackTypeActivate:
				callback = instance.pActivate;
				break;
			default:
				ASSERTMSG(FALSE, "Specified streaming callback type not yet supported.");
				break;
			}
			if (callback)
				callback(instance.pMaster, instance.pInstance, instance.pData);
		}
	}
}









































// Unloads a resource and puts the placeholder texture in pAppData in place of a texture, or NULL for any other
// type. When streaming is emulated, nothing is freed and the data is only hidden.
void TStreamManager::RemoveGroupCallback(TResource_Base* pResource, void* pAppData) // FUNCTION: SHH 0x10f2ed40
{
	if (!m_bEmulateStreaming)
	{
		pResource->m_flags &= ~RESOURCEFLAG_IN_MEMORY;
		if (pResource->m_type == RESOURCETYPE_TEXTURE && pResource->m_pData == pAppData)
			return;
		if (m_UnloadCallback[pResource->m_type] && pResource->m_pData)
			m_UnloadCallback[pResource->m_type](pResource->m_pData);
	}

	if (pResource->m_type == RESOURCETYPE_TEXTURE)
	{
		pResource->m_pData = pAppData;
		pResource->m_pStreamedData = 0;
	}
	else
	{
		if (m_bEmulateStreaming)
			pResource->m_pStreamedData = pResource->m_pData;
		pResource->m_pData = 0;
	}
}







// Clears the data pointer of anything but a texture, after the resource was unloaded. Does nothing when
// streaming is emulated.
void TStreamManager::ResetGroupCallback(TResource_Base* pResource, void* pAppData) // FUNCTION: SHH 0x10f2ee10
{
	if (!m_bEmulateStreaming && pResource->m_type != RESOURCETYPE_TEXTURE)
		pResource->m_pData = 0;










}

// Stores the resource in pAppData if none has been found so far and this one is not in memory yet. Empty files
// are skipped.
void TStreamManager::GetNextAssetInGroupCallback(TResource_Base* pResource, void* pAppData) // FUNCTION: SHH 0x10f2ee50
{
	TResource_Base** pNext = static_cast<TResource_Base**>(pAppData);
	if (!*pNext && !(pResource->m_flags & (RESOURCEFLAG_IN_MEMORY)) && pResource->m_origSize > 0.0)
		*pNext = pResource;











}



// Copies the result of an asynchronous file operation and marks it as complete.
void StreamingAsyncCallback(StdFileCallbackResults& Result, void* pReturnData) // FUNCTION: SHH 0x10f2eea0
{
	StdFileAsyncCallbackResults* pResult = static_cast<StdFileAsyncCallbackResults*>(pReturnData);
	pResult->ErrorCode = Result.ErrorCode;
	pResult->TimeSpent = Result.TimeSpent;
	pResult->bOperationComplete = true;



}

// Picks the next group to load or unload and sets its first state. Returns -1 if there is nothing to do.
int TStreamManager::GetNextStreamGroup() // FUNCTION: SHH 0x10f2eed0
{

	ProcessPendingGroupList(false);







	int iGroup = m_Groups.Length();

	while (iGroup--)
	{
		StreamingGroup& Group = m_Groups[iGroup];

		if (m_ShutDownState == SD_UnloadingStreamGroups)
		{
			if (Group.status == STREAM_INMEMORY)
			{

				Group.status = STREAM_UNLOAD;
				m_StreamingResourceState = StreamingStateDeactivateGroup;
				return iGroup;
			}
			else if (Group.status == STREAM_TRIGGERED)
			{

				Group.status = STREAM_UNLOADED;
			}
			else if (Group.status != STREAM_UNLOADED)
			{


				ASSERTMSG(0, TErrorString("Stream group '%s' has status '%s', which is invalid during shutdown!", Group.name.ToCharPtr(), g_groupStateNames[Group.status]));
			}
		}
		else if (Group.status == STREAM_UNLOAD)
		{
			if (!m_bEmulateStreaming)

				Group.totalAssetSize = 0.0f;


			m_StreamingResourceState = StreamingStateDeactivateGroup;
			return iGroup;
		}
		else if (Group.status == STREAM_TRIGGERED)
		{
			if (!m_bEmulateStreaming)

				Group.totalAssetSize = 0.0f;

			Group.status = STREAM_LOADING;
			ASSERTMSG(iGroup != m_Buckets[Group.bucketIndex].occupyingGroupIndex, "Hey! Wait a minute! Why are we replacing this group with itself?");









			if (m_bInitialLoadPhase)
			{
				SetCurrentStreamGroup(iGroup);
				m_Buckets[Group.bucketIndex].occupyingGroupIndex = GetCurrentStreamGroup();
				m_StreamingResourceState = StreamingStateResourceOpen;
			}
			else
			{
				m_StreamingResourceState = StreamingStateDeactivateGroup;
			}
			return iGroup;
		}
	}

	return -1;
}



























// Moves streaming forward: runs one external job and up to eight steps of the current group, and picks the next
// group when none is active. During a shutdown, unloads all groups until none is left.
void TStreamManager::Update(float& elapsedTime, unsigned int& flags) // FUNCTION: SHH 0x10f2f180
{
	if (m_bInitialLoadPhase && m_bAllowGroupActivation)
		SynchronizeWithRender();

	TStreamingJob* pJob = NULL;
	m_streamJobListCritSec.Enter();
	if (!m_pFinalizeStreamJob && m_pStreamJobHead)
	{
		pJob = m_pStreamJobHead;
		m_pStreamJobHead = m_pStreamJobHead->pNext;
		if (!m_pStreamJobHead)
			m_pStreamJobTail = NULL;
		m_currentExternalJobName = TString(pJob->jobID.ToCharPtr());
	}
	m_streamJobListCritSec.Exit();

	if (pJob)
	{
		if (pJob->pExecCallback)
			pJob->pExecCallback(pJob->jobID, pJob->pUserData);

		if (pJob->pSyncCallback)
		{
			m_pFinalizeStreamJob = pJob;
		}
		else
		{
			m_streamJobListCritSec.Enter();
			pJob->pNext = m_pStreamJobFreeList;
			m_pStreamJobFreeList = pJob;
			m_currentExternalJobName.Empty();
			m_streamJobListCritSec.Exit();
		}
	}

	if (GetCurrentStreamGroup() >= 0)
	{
		TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_STREAMINGUPDATE));
		if (m_StreamingResourceState != StreamingStateIdle)
		{
			if (m_bEmulateStreaming && elapsedTime > 0.0 && elapsedTime < 2.0)
				m_performance.loadTime += elapsedTime;

			int iLoops = 8;
			while (iLoops--)
				ProcessStreamingState();
		}
	}

	if (GetCurrentStreamGroup() == GlobalStreamingGroup && m_StreamingResourceState == StreamingStateIdle)
	{
		if (m_ShutDownState == SD_ForceUnloadStreamGroups)
			m_ShutDownState = SD_UnloadingStreamGroups;

		SetCurrentStreamGroup(GetNextStreamGroup());

		if (m_ShutDownState == SD_UnloadingStreamGroups && GetCurrentStreamGroup() == GlobalStreamingGroup)
			m_ShutDownState = SD_Complete;
	}
}
// Marks the shutdown as complete right away, without unloading any group.
void TStreamManager::ForceShutDownImmediate() // FUNCTION: SHH 0x10f2f440
{
	m_ShutDownState = SD_Complete;
}





















































































// Returns true once the shutdown is complete. The part that waits for a streaming thread to end is never used,
// because nothing sets that state.
bool TStreamManager::StreamManagerThreadShouldExit() // FUNCTION: SHH 0x10f2f460
{

	if (m_ShutDownState == SD_EndingThread)
	{
		if (RunningFromMainThread)
		{

			if (!(m_ShutDownFlags & SDFLAG_MainThreadReady))
				m_ShutDownFlags |= SDFLAG_MainThreadReady;
		}
		else
		{

			if (!(m_ShutDownFlags & SDFLAG_StreamThreadReady))
				m_ShutDownFlags |= SDFLAG_StreamThreadReady;
		}

		if (RunningFromMainThread)
		{


			if (m_ShutDownFlags & (SDFLAG_MainThreadReady | SDFLAG_StreamThreadReady))
			{


				for (unsigned int i = 0; i < m_Groups.Length(); ++i)
				{
					ASSERT(m_Groups[i].status == STREAM_UNLOADED);

					int iStart, nCount;

					GetGroupOffsetAndCount(i, iStart, nCount);
					for (int j = iStart; j < nCount; ++j)
					{
						ASSERT(!(m_StreamingResources[j]->m_flags & RESOURCEFLAG_IN_MEMORY));
					}
				}



				m_ShutDownState = SD_Complete;
				return true;
			}
		}
	}

	return m_ShutDownState == SD_Complete;
}

























// Entry point of a streaming thread, but it ends at once: all streaming work is done in Update() and
// SynchronizeWithRender().
unsigned long TStreamManager::StreamManagerThread(void* pData) // FUNCTION: SHH 0x10f2f600
{

	return 0;






































}








// Advances streaming by one step, see Update().
void TStreamManager::Tick(float& elapsedTime, unsigned int& flags) // FUNCTION: SHH 0x10f2f610
{
	Update(elapsedTime, flags);


}

// Opens the group's pak file, or the file of its next resource. When all files are loaded, activates the group
// or queues it for later. When streaming is emulated, only waits until the simulated load time is over.
void TStreamManager::ProcessStreamingStateResourceOpen(TStreamManager::StreamingGroup& group) // FUNCTION: SHH 0x10f2f630
{
	if (m_bEmulateStreaming)
	{
		if (m_performance.loadTime > m_performance.fakeLoadTime)
			m_StreamingResourceState = StreamingStateActivateGroup;
	}
	else if (m_bPackModeEnabled)
	{
		m_AsyncStreamingResult.bOperationComplete = false;
		TString pakFilename("pak\\pc\\");
		pakFilename.Append(m_PakFilename.GetFile(REMOVE_EXT));
		pakFilename.Append(TString("_%02d.pak", m_CurrentStreamingGroup));
		m_AsyncFile = StdFile::Open(ReadAccess, *pakFilename, false);
		StdFile::SetStreamedMode(m_AsyncFile, true);
		m_AsyncStreamingResult.TimeSpent = 0.0f;
		m_AsyncStreamingResult.bOperationComplete = true;
		m_AsyncStreamingResult.ErrorCode = StdFile::GetError(m_AsyncFile);
		StdFile::SetPackMode(m_AsyncFile, true);
		if (m_AsyncFile)
			m_StreamingResourceState = StreamingStateResourceSeek;
	}
	else
	{
		if (!m_pStreamingResource)
		{
			int index, count;
			GetGroupOffsetAndCount(GetCurrentStreamGroup(), index, count);
			const char* pGroupName = m_Groups[GetCurrentStreamGroup()].name.ToCharPtr();
			const char* pBufferName = m_Buckets[m_Groups[GetCurrentStreamGroup()].bucketIndex].name.ToCharPtr();
			for (int iResource = index; iResource < count; ++iResource)
			{
				GetNextAssetInGroupCallback(m_StreamingResources[iResource], &m_pStreamingResource);
				if (m_pStreamingResource)
					break;
			}
		}

		if (!m_pStreamingResource)
		{
			if (!m_bAllowGroupActivation)
			{
				int nGroup = m_CurrentStreamingGroup;
				m_dQueuedGroupsForActivation.Add(nGroup);
				m_CurrentStreamingGroup = GlobalStreamingGroup;
				group.status = STREAM_NOTHING;
				group.flags |= STREAMGROUP_ACTIVATION_DEFERRED;
				m_StreamingResourceState = StreamingStateIdle;
				Log(TString("STREAMING: Group %d has loaded but activation has been deferred.", nGroup));
			}
			else
			{
				m_StreamingResourceState = StreamingStateActivateGroup;
			}
		}
		else
		{
			TFileName fullPath;
			IStandard->base.pIF->pRes->GetResourceFilename(m_pStreamingResource, fullPath);
			m_AsyncStreamingResult.bOperationComplete = false;
			if (m_pStreamingResource->m_type == RESOURCETYPE_MODEL && (!IStandard->base.pIF->pStaticParams || (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->disableMemoryImages)))
				fullPath.SetExt("pc_mdl");
			m_AsyncFile = StdFile::Open(ReadAccess, fullPath.GetFullFilePath(), false);
			StdFile::SetStreamedMode(m_AsyncFile, true);
			m_AsyncStreamingResult.TimeSpent = 0.0f;
			m_AsyncStreamingResult.bOperationComplete = true;
			m_AsyncStreamingResult.ErrorCode = StdFile::GetError(m_AsyncFile);
			if (m_AsyncFile)
				m_StreamingResourceState = StreamingStateResourceSerialize;
		}
	}
}























































// Finds the group's next resource in the open pak file and moves to its position. When there is none left,
// closes the file and activates the group, or queues it if activation is not allowed yet.
void TStreamManager::ProcessStreamingStateResourceSeek(TStreamManager::StreamingGroup& group) // FUNCTION: SHH 0x10f2fbf0
{



	ASSERT(!m_bEmulateStreaming);


	if (m_AsyncStreamingResult.bOperationComplete)
	{
		if (m_AsyncStreamingResult.ErrorCode == 0)
		{

			if (!m_pStreamingResource)
			{
				int index, count;
				GetGroupOffsetAndCount(GetCurrentStreamGroup(), index, count);
				for (int iResource = index; iResource < count; ++iResource)
				{
					GetNextAssetInGroupCallback(m_StreamingResources[iResource], &m_pStreamingResource);

					if (m_pStreamingResource)
						break;
				}
			}


			if (!m_pStreamingResource)
			{





				StdFile::Close(m_AsyncFile);

				m_AsyncFile = NULL;



				if (!m_bAllowGroupActivation)
				{
					int nGroup = m_CurrentStreamingGroup;
					m_dQueuedGroupsForActivation.Add(nGroup);
					m_CurrentStreamingGroup = GlobalStreamingGroup;
					group.status = STREAM_NOTHING;
					group.flags |= STREAMGROUP_ACTIVATION_DEFERRED;
					m_StreamingResourceState = StreamingStateIdle;


					Log(TString("STREAMING: Group %d has loaded but activation has been deferred.", nGroup));
				}

				else
				{
					m_StreamingResourceState = StreamingStateActivateGroup;
				}
			}



			else
			{

				m_AsyncStreamingResult.bOperationComplete = false;




				m_AsyncStreamingResult.ErrorCode = StdFile::Seek(m_AsyncFile, SeekPosStart, m_pStreamingResource->m_pakFilePos);
				m_AsyncStreamingResult.TimeSpent = 0.0f;
				m_AsyncStreamingResult.bOperationComplete = true;
				m_AsyncStreamingResult.TimeSpent = 0.0f;

				m_StreamingResourceState = StreamingStateResourceSerialize;
			}
		}

		else
		{

			Abort("Stream Manager failed async open operation.");
		}
	}
}
// Loads the current resource into the group's bucket. Stops the group if it was cancelled in the meantime.
void TStreamManager::ProcessStreamingStateResourceSerialize(TStreamManager::StreamingGroup& group) // FUNCTION: SHH 0x10f2fee0
{

	ASSERT(!m_bEmulateStreaming);
	ASSERT(m_pStreamingResource != NULL);

	Mem_PushCategory("StreamingMisc", MEMORYGROUP_UNCATEGORIZED);

	ECompressionMethod compType = (ECompressionMethod)((m_pStreamingResource->m_flags & RESOURCEFLAG_NO_DOWNRES) != 0);
	StdFile::SetFileCompressionType(m_AsyncFile, compType);

	int nFileSize = (int)(m_pStreamingResource->m_fileSize ? m_pStreamingResource->m_fileSize : m_pStreamingResource->m_origSize);
	TArchiveReadFile archiveRead(m_AsyncFile, false);
	archiveRead.SetRequiresEndianSwap(TResourceManager::QueryAssetEndianSwap(m_pStreamingResource->m_type));




































	ASSERTMSG(m_LoadCallback[m_pStreamingResource->m_type] != NULL, TString("Streaming resource type %d is not yet implemented.", m_pStreamingResource->m_type));
	if (m_LoadCallback)
	{
		TFileName streamingResourceFilename;
		TTrivialMemoryPool* pBuffer = m_Buckets[group.bucketIndex].pBuffer;
		ASSERT(group.bucketIndex == m_Groups[m_pStreamingResource->m_streamGroup].bucketIndex);
		IStandard->base.pIF->pRes->GetResourceFilename(m_pStreamingResource, streamingResourceFilename);
		IStandard->base.pIF->pRes->BeginStreamGroup(GetCurrentStreamGroup());
		TTrivialMemoryPool::PushMemoryPool(pBuffer);

		char BucketName[64];
		char GroupName[64];
		StrNCpy(BucketName, m_Buckets[group.bucketIndex].name.ToCharPtr(), 64);
		StrNCpy(GroupName, group.name.ToCharPtr(), 64);
		pBuffer->BeginGroup(BucketName, GroupName);

		TString resourceName(m_pStreamingResource->m_filename.ToCharPtr());
		resourceName.Append(IStandard->base.pIF->pRes->QueryResourceTypeExtension(m_pStreamingResource->m_type));
		resourceName.ToLower();
		pBuffer->BeginAsset(*resourceName, false);

		if (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->strDebugLoadResource.IsEmpty())
		{
			TString strFilename("%s%s", m_pStreamingResource->m_filename.ToCharPtr(), IStandard->base.pIF->pRes->QueryResourceTypeExtension(m_pStreamingResource->m_type));
			if (StrICmp(*strFilename, *IStandard->base.pIF->pStaticParams->strDebugLoadResource) == 0)











				ASSERTMSG(0, "Streaming debug resource");
		}

		unsigned int nBytesUsed = pBuffer->Query_BytesUsed();
		unsigned int nAssetBytesLoaded = 0;
		unsigned int nAssetBytesAlloc = 0;
		unsigned int nAssetDiscReadTime = 0;
		unsigned int nAssetDecTime = 0;
		unsigned int nAssetSerTime = 0;
		{
			int pos = archiveRead.Pos();
			m_pStreamingResource->m_pStreamedData = m_LoadCallback[m_pStreamingResource->m_type](archiveRead, nFileSize, streamingResourceFilename, NULL);
			nAssetBytesLoaded = archiveRead.Pos() - pos;
		}
		pBuffer->EndAsset();
		pBuffer->EndGroup();

		m_performance.bytesLoaded += nFileSize;
		if (m_pStreamingResource->m_type != RESOURCETYPE_SECTOR)
			m_pStreamingResource->m_pData = m_pStreamingResource->m_pStreamedData;
		if (m_pStreamingResource->m_pStreamedData)
			m_pStreamingResource->m_flags |= RESOURCEFLAG_IN_MEMORY;
		if (m_pStreamingResource->m_flags & RESOURCEFLAG_HAS_STREAMING_INSTANCES)
			NotifyInstances(m_pStreamingResource, StreamingCallbackTypeLoad);

		if (m_bPackModeEnabled)
			StdFile::SetFileCompressionType(m_AsyncFile, (ECompressionMethod)0);
		TTrivialMemoryPool::PopMemoryPool();
		IStandard->base.pIF->pRes->EndStreamGroup();
		if (m_bPackModeEnabled)
			StdFile::SetFileCompressionType(m_AsyncFile, (ECompressionMethod)0);

		float elapsed = TTimerManager::GetClocksDeltaAndConvertMs(m_performance.timeMark) / 1000.0;
		m_performance.timeMark = TTimerManager::GetClocks();
		if (!m_bEmulateStreaming)
			m_performance.loadTime += elapsed;
	}

	if (!m_bPackModeEnabled)
	{
		StdFile::Close(m_AsyncFile);
		m_AsyncFile = NULL;
	}

	ProcessPendingGroupList(true);

	if (group.flags & STREAMGROUP_CANCELLED)
	{
		group.status = STREAM_UNLOAD;
		group.flags &= ~STREAMGROUP_CANCELLED;
		if (!m_bEmulateStreaming)
		{
			group.totalAssetSize = 0.0f;
			if (m_AsyncFile)
			{
				StdFile::Close(m_AsyncFile);
				m_AsyncFile = NULL;
			}
		}
		m_pStreamingResource = NULL;
		SetCurrentStreamGroup(-1);
		m_StreamingResourceState = StreamingStateIdle;
	}
	else if (m_pStreamingResource->m_pStreamedData && (m_pStreamingResource->m_flags & RESOURCEFLAG_IN_MEMORY))
	{
		m_pStreamingResource = NULL;
		if (m_bPackModeEnabled)
			m_StreamingResourceState = StreamingStateResourceSeek;
		else
			m_StreamingResourceState = StreamingStateResourceOpen;
	}

	Mem_PopCategory("StreamingMisc");
}





























































































































































































































#define MAX_DEFERRED_CALLBACK_QUEUE 8
void TStreamManager::ProcessStreamingState() // FUNCTION: SHH 0x10f30900
{
	if (GetCurrentStreamGroup() < 0)
		return;
	s_tickFrame++;
	{
		TStreamingTransactionTrail& MyLog = StreamingTransactions[StreamingLogEntryIndex];
		if (MyLog.resource != m_pStreamingResource || MyLog.state != m_StreamingResourceState || MyLog.group != GetCurrentStreamGroup() || MyLog.bAsyncPending != !m_AsyncStreamingResult.bOperationComplete)
		{
			StreamingLogEntryIndex++;
			StreamingLogEntryIndex %= 64;
			TStreamingTransactionTrail& MyLog = StreamingTransactions[StreamingLogEntryIndex];
			MyLog.resource = m_pStreamingResource;
			MyLog.state = m_StreamingResourceState;
			MyLog.group = GetCurrentStreamGroup();
			MyLog.groupState = (GetCurrentStreamGroup() == -1) ? STREAM_NOTHING : m_Groups[GetCurrentStreamGroup()].status;
			MyLog.cancelFrames = s_cancelFrames;
			MyLog.bAsyncPending = !m_AsyncStreamingResult.bOperationComplete;
			MyLog.waitFrames = m_waitFrames;
			MyLog.tickFrame = s_tickFrame;
		}
	}
	StreamingGroup& group = m_Groups[GetCurrentStreamGroup()];
	switch (m_StreamingResourceState)
	{
	case StreamingStateDeactivateGroup:
	case StreamingStateResetGroup:
	case StreamingStateActivateGroup:
		break;
	case StreamingStateWait:
		if (m_waitFrames > 4)
			m_StreamingResourceState = StreamingStateResetGroup;
		break;
	case StreamingStateResourceOpen:
		ProcessStreamingStateResourceOpen(group);
		break;
	case StreamingStateResourceSeek:
		ProcessStreamingStateResourceSeek(group);
		break;
	case StreamingStateResourceRead:
	{












































































































		ASSERT(!m_bEmulateStreaming);
		if (m_AsyncStreamingResult.bOperationComplete)
		{
			if (m_AsyncStreamingResult.ErrorCode == 0)
			{
				m_AsyncStreamingResult.bOperationComplete = false;
				ECompressionMethod compType = (m_pStreamingResource->m_flags & RESOURCEFLAG_NO_DOWNRES) ? COMP_LZO : COMP_NONE;
				StdFile::SetFileCompressionType(m_AsyncFile, compType);
				m_AsyncStreamingResult.ErrorCode = 0;
				m_AsyncStreamingResult.TimeSpent = 0.0f;
				m_AsyncStreamingResult.bOperationComplete = true;
				m_StreamingResourceState = StreamingStateResourceSerialize;
			}
			else
			{
				Abort("Stream Manager failed async open operation.");
			}
		}
		break;
	}
	case StreamingStateResourceSerialize:
		if (m_AsyncStreamingResult.bOperationComplete)
		{
			if (m_AsyncStreamingResult.ErrorCode == 0)
				ProcessStreamingStateResourceSerialize(group);
			else
				Abort("Stream Manager failed async read operation.");
		}
		break;
	case StreamingStateGroupActivated:
	{
		int StreamGroupIndex = GetCurrentStreamGroup();
		StreamingGroup& Group = m_Groups[StreamGroupIndex];
		Group.status = STREAM_INMEMORY;
		if (m_performance.loadTime > 0.0f)
		{
			unsigned int LoadSize = (unsigned int)(m_bEmulateStreaming ? Group.totalAssetSize : (float)m_Buckets[Group.bucketIndex].pBuffer->Query_BytesUsed());
			Group.bandwidth = (float)((double)m_performance.bytesLoaded * (1.0 / 1048576.0) / m_performance.loadTime);
		}





































































































		ASSERT(m_iDeferredCallbackQueuePos < MAX_DEFERRED_CALLBACK_QUEUE + 1);
		m_aDeferredCallbackQueue[++m_iDeferredCallbackQueuePos] = m_CurrentStreamingGroup;
		SetCurrentStreamGroup(GlobalStreamingGroup);
		if (!m_bEmulateStreaming)
		{
			StreamingBucket& Bucket = m_Buckets[Group.bucketIndex];
			float groupSize = (float)Bucket.pBuffer->Query_BytesUsed();
			if (Bucket.pBuffer->Query_FailedToAllocate())
				Abort(TErrorString("Stream Group \"%s\" (%.2f MB) has spilled over Stream Bucket \"%s\" (%.2f MB).", Group.name.ToCharPtr(), groupSize / 1048576.0, Bucket.name.ToCharPtr(), Bucket.size / 1048576.0));
		}
		m_StreamingResourceState = StreamingStateIdle;
		break;
	}
	case StreamingStateIdle:
		break;
	default:




























		ASSERTMSG(0, "Streaming system is in an unknown state!");
		break;
	}
	{
		TStreamingTransactionTrail& MyLog = StreamingTransactions[StreamingLogEntryIndex];
		if (MyLog.resource != m_pStreamingResource || MyLog.state != m_StreamingResourceState || MyLog.group != GetCurrentStreamGroup() || MyLog.bAsyncPending != !m_AsyncStreamingResult.bOperationComplete)
		{
			StreamingLogEntryIndex++;
			StreamingLogEntryIndex %= 64;
			TStreamingTransactionTrail& MyLog = StreamingTransactions[StreamingLogEntryIndex];
			MyLog.resource = m_pStreamingResource;
			MyLog.state = m_StreamingResourceState;
			MyLog.group = GetCurrentStreamGroup();
			MyLog.groupState = (GetCurrentStreamGroup() == -1) ? STREAM_NOTHING : m_Groups[GetCurrentStreamGroup()].status;
			MyLog.cancelFrames = s_cancelFrames;
			MyLog.bAsyncPending = !m_AsyncStreamingResult.bOperationComplete;
			MyLog.waitFrames = m_waitFrames;
			MyLog.tickFrame = s_tickFrame;
		}
	}
}
// Returns a group's load state, and its load time so far in seconds. A negative index counts as loaded.
TStreamGroupState TStreamManager::QueryStreamGroupStatus(int groupIndex, float* pLoadTime) // FUNCTION: SHH 0x10f311f0
{
	if (groupIndex < 0)
		return STREAM_INMEMORY;
	if (pLoadTime)
		*pLoadTime = m_Groups[groupIndex].status == STREAM_LOADING ? m_performance.loadTime : 0.0f;
	return m_Groups[groupIndex].status;
}






// Adds Size bytes to a group's asset total. Ignored when streaming is off, and for the global group.
void TStreamManager::AddSizeToStreamGroup(int GroupIndex, unsigned int Size) // FUNCTION: SHH 0x10f31270
{
	if (m_bStreamingEnabled && GroupIndex > GlobalStreamingGroup && GroupIndex < m_Groups.Length())
		m_Groups[GroupIndex].totalAssetSize += Size;
}






// Returns true while the group is unloaded, which includes the time a load request for it still waits in the
// queue. Always false for the global group.
bool TStreamManager::IsStreamGroupUnloaded(int groupIndex) // FUNCTION: SHH 0x10f312e0
{
	if (groupIndex == GlobalStreamingGroup)
		return false;
	return m_Groups[groupIndex].status == STREAM_UNLOADED;




}

// Marks a group for unloading; the memory is freed later, when the stream manager picks the group up. A group
// whose files are being loaded loses the mark once it is activated, and stays in memory. Does nothing when
// streaming is off, for the global group, or when the group is already unloaded.
void TStreamManager::UnloadStreamGroup(int GroupIndex) // FUNCTION: SHH 0x10f31320
{
	if (!m_bStreamingEnabled)
		return;
	if (GroupIndex < 0)
		return;
	StreamingGroup& group = m_Groups[GroupIndex];
	if (group.status == STREAM_UNLOADED)
		return;
	group.status = STREAM_UNLOAD;






}



// Queues a group for loading unless one of the 8 slots already holds it. Does nothing when streaming is off,
// for the global group, or while the manager shuts down. When all slots are taken, a warning is logged and the
// waiting requests are dropped; asking again for a dropped group has no effect until its slot is reused.
void TStreamManager::LoadStreamGroup(int GroupIndex) // FUNCTION: SHH 0x10f31370
{
	if (!m_bStreamingEnabled)
		return;
	if (GroupIndex < 0)
		return;
	if (m_ShutDownState != SD_Idle)
		return;

	TCriticalSection::StdCriticalSection(STD_CRITSEC_STREAMGROUPTRIGGERLIST_PC).Enter();
	if (s_iPendingGroupListIndex >= (int)(sizeof(s_aPendingGroupsForLoad) / sizeof(s_aPendingGroupsForLoad[0])))
	{
		Warning(WARNING_LevelDesign, "Too many groups have been triggered.  Some requests will be ignored.");
		s_iPendingGroupListIndex = 0;
	}

	bool bFound = false;
	for (unsigned int i = 0; i < sizeof(s_aPendingGroupsForLoad) / sizeof(s_aPendingGroupsForLoad[0]); ++i)
	{
		if (s_aPendingGroupsForLoad[i] == GroupIndex)
		{
			bFound = true;
			break;
		}
	}
	if (!bFound)
		s_aPendingGroupsForLoad[s_iPendingGroupListIndex++] = GroupIndex;
	TCriticalSection::StdCriticalSection(STD_CRITSEC_STREAMGROUPTRIGGERLIST_PC).Exit();
}














// Takes the first waiting load request that may start, throws out the other groups in its bucket (cancelling
// one that is still loading), and marks the group as triggered. A request for a group that is not unloaded is
// dropped. With bCheckCancellationOnly, it only looks for a request that needs the bucket of the group now
// loading, and cancels that load.
void TStreamManager::ProcessPendingGroupList(bool bCheckCancellationOnly) // FUNCTION: SHH 0x10f314c0
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_STREAMGROUPTRIGGERLIST_PC));
	int GroupIndex = -1;
	int currentGroupIndex = GetCurrentStreamGroup();

	if (s_iPendingGroupListIndex >= 8)
		IStandard->base.pLog(TErrorString("OMG List Full %d\n", s_iPendingGroupListIndex).GetBuffer());
	else if (s_iPendingGroupListIndex < 0 || s_iPendingGroupListIndex >= 8)
		IStandard->base.pLog(TErrorString("OMG0 %d\n", s_iPendingGroupListIndex).GetBuffer());

	for (unsigned int iSlot = 0; iSlot < s_iPendingGroupListIndex; iSlot++)
	{
		if (iSlot >= 8)
			IStandard->base.pLog(TErrorString("OMG1 %d\n", iSlot).GetBuffer());

		int iTestGroupIndex = s_aPendingGroupsForLoad[iSlot];
		if (iTestGroupIndex < 0 || iTestGroupIndex >= m_Groups.Length())
			IStandard->base.pLog(TErrorString("OMG2 %d\n", iTestGroupIndex).GetBuffer());

		if (m_bInitialLoadPhase && !(m_Groups[iTestGroupIndex].flags & STREAMGROUP_INITIALLY_LOADED))
			continue;

		if (iTestGroupIndex != -1)
		{
			if (bCheckCancellationOnly && (currentGroupIndex < 0 || currentGroupIndex >= m_Groups.Length()))
				IStandard->base.pLog(TErrorString("OMG3 %d\n", currentGroupIndex).GetBuffer());

			if (bCheckCancellationOnly && currentGroupIndex >= 0 && currentGroupIndex < m_Groups.Length() && m_Groups[iTestGroupIndex].bucketIndex != m_Groups[currentGroupIndex].bucketIndex)
				continue;

			GroupIndex = iTestGroupIndex;
			if (bCheckCancellationOnly)
				break;

			int iMaxIndex = s_iPendingGroupListIndex;
			for (; iSlot < iMaxIndex; iSlot++)
			{
				if (iSlot + 1 >= 8)
					IStandard->base.pLog(TErrorString("OMG4 %d\n", iSlot).GetBuffer());
				s_aPendingGroupsForLoad[iSlot] = s_aPendingGroupsForLoad[iSlot + 1];
			}
			s_iPendingGroupListIndex--;
			break;
		}
	}

	if (GroupIndex == -1)
		return;

	if (GroupIndex < 0 || GroupIndex >= m_Groups.Length())
		IStandard->base.pLog(TErrorString("OMG5 %d\n", GroupIndex).GetBuffer());

	StreamingGroup& Group = m_Groups[GroupIndex];
	if (Group.status != STREAM_UNLOADED)
		return;

	int bucketIndex = Group.bucketIndex;
	int iGroup = m_Groups.Length();
	while (iGroup--)
	{
		if (iGroup < 0 || iGroup >= m_Groups.Length())
			IStandard->base.pLog(TErrorString("OMG6 %d\n", iGroup).GetBuffer());

		StreamingGroup& Occupant = m_Groups[iGroup];
		if (Occupant.bucketIndex == bucketIndex)
		{
			if (m_bEmulateStreaming && (Occupant.status == STREAM_LOADING || Occupant.status == STREAM_TRIGGERED))
				Log(TString("Triggering IStreamGroup \"%s\" cancels loading of previously triggered IStreamGroup \"%s\"", Group.name.ToCharPtr(), Occupant.name.ToCharPtr()));

			if (Occupant.status == STREAM_LOADING)
			{
				Occupant.flags |= STREAMGROUP_CANCELLED;
				s_cancelFrames = 0;
			}
			else
			{
				Occupant.status = STREAM_UNLOADED;
			}
		}
	}

	if (bCheckCancellationOnly)
		return;

	if (Group.status == STREAM_LOADING)
		Warning(WARNING_LevelDesign, TErrorString("Something is triggering group %d too frequently!", Group.name.ToCharPtr()));

	if (Group.status != STREAM_INMEMORY && Group.status != STREAM_LOADING)
	{
		if (m_bEmulateStreaming)
			m_performance.fakeLoadTime = m_Groups[GroupIndex].totalAssetSize * (1 / (EmulatedStreamingBandwith * BYTES_PER_MEGABYTE));

		m_performance.loadTime = 0.0f;
		Group.bandwidth = 0.0f;
		m_performance.bytesLoaded = 0;
		unsigned int iResourceType = 5;
		while (iResourceType--)
		{
			StreamingAssetPerformance& stats = m_performance.assetStats[iResourceType];
			stats.totalBytes = 0.0f;
			stats.totalTime = 0.0f;
			stats.numResources = 0;
			stats.numSerializeOps = 0;
		}
		m_performance.timeMark = TTimerManager::GetClocks();
		Group.status = STREAM_TRIGGERED;
	}
}
































// Does nothing, so a caller never actually waits for the group to load.
void TStreamManager::WaitForStreamGroup(int GroupIndex) // FUNCTION: SHH 0x10f31d50
{







}


// Requests a group's load but returns at once, because WaitForStreamGroup() is empty.
void TStreamManager::LoadAndWaitForStreamGroup(int GroupIndex) // FUNCTION: SHH 0x10f31d60
{
	LoadStreamGroup(GroupIndex);
	WaitForStreamGroup(GroupIndex);
}


// Returns true when the group is in memory and active; the global group always counts as loaded.
bool TStreamManager::IsStreamGroupLoaded(int groupIndex) // FUNCTION: SHH 0x10f31d90
{
	if (groupIndex == GlobalStreamingGroup)
		return true;
	if (groupIndex < 0)
		return false;
	if (m_Groups.Length() <= groupIndex)
		return false;
	return m_Groups[groupIndex].status == STREAM_INMEMORY;






}



























































// Returns true once a group's data has been read, whether it still waits for activation or is already in
// memory. Only allowed during initial loading, while group activation is switched off.
bool TStreamManager::IsStreamGroupReadyForActivation(int groupIndex) // FUNCTION: SHH 0x10f31df0
{

	ASSERTMSG(RunningFromMainThread && !m_bAllowGroupActivation, "This can only be called during initial group loading.");

	if (groupIndex < 0)
		return false;

	if (m_Groups.Length() <= groupIndex)
		return false;




	if (m_Groups[groupIndex].status == STREAM_NOTHING && m_dQueuedGroupsForActivation.Contains(groupIndex))
	{
		return true;
	}


	return m_Groups[groupIndex].status == STREAM_INMEMORY;
}



// Returns true for the group with the largest estimated size in its bucket; always false for the global group.
bool TStreamManager::IsStreamGroupLargest(int groupIndex) // FUNCTION: SHH 0x10f31f20
{
	if (groupIndex == GlobalStreamingGroup)
		return false;
	return (m_Groups[groupIndex].flags & STREAMGROUP_LARGEST) != 0;




}

// Builds the text of the debug streaming display: the memory total, then each bucket and how full it is. A
// bucket's groups are listed too when it has the focus, is streaming, or bExpandAll is set.
void TStreamManager::QueryStreamInfo(int bucketFocusIndex, bool bExpandAll, TArray<TString>& dString, TArray<StreamingStatusAttributes>& dAttributes, TArray<TString>& dWarningStrings) // FUNCTION: SHH 0x10f31f60
{
	StreamingStatusAttributes Attributes;
	if (m_Buckets.Length() == 0)
	{
		TString NoBucketsMsg("No streaming scheme has been registered.");
		TString Nothing(" ");
		dString.Add(NoBucketsMsg);
		dString.Add(Nothing);
		Attributes.color.Set(1.0f, 1.0f, 1.0f, 0.5f);
		Attributes.percent = -1.0f;
		dAttributes.Add(Attributes);
		dAttributes.Add(Attributes);
		return;
	}
	int bucketFocus = -1;
	if (bucketFocusIndex != 0)
	{
		int absFocus = (bucketFocusIndex > 0) ? bucketFocusIndex : -bucketFocusIndex;
		bucketFocus = absFocus % (m_Buckets.Length() + 1);
	}
	{
		int bytesAvail = 0;
		int bytesUsed = 0;
		TString Name;
		int longestBucketNameSize = 0;
		int longestGroupNameSize = 0;
		int iEntry = m_Buckets.Length();
		while (iEntry--)
		{
			StreamingBucket& Buffer = m_Buckets[iEntry];
			Name = Buffer.name.ToString();
			if (Name.Length() > longestBucketNameSize)
				longestBucketNameSize = Name.Length();
			if (m_bEmulateStreaming)
			{
				bytesAvail += Buffer.size;
			}
			else if (Buffer.pBuffer != NULL)
			{
				bytesAvail += Buffer.size;
				bytesUsed += Buffer.pBuffer->Query_BytesUsed();
			}
		}
		iEntry = m_Groups.Length();
		while (iEntry--)
		{
			Name = m_Groups[iEntry].name.ToString();
			if (Name.Length() > longestGroupNameSize)
				longestGroupNameSize = Name.Length();
		}
		if (m_bEmulateStreaming)
		{
			bytesUsed = 0;
			iEntry = m_Groups.Length();
			while (iEntry--)
			{
				if (m_bEmulateStreaming && m_Groups[iEntry].status == STREAM_INMEMORY)
				{
					bytesUsed += m_Groups[iEntry].totalAssetSize;
				}
			}
		}
		TString SummaryBare;
		TString Summary;
		SummaryBare.Set(TString("Using %.2f of %.2f MB (%d pct)", (float)bytesUsed / (1024.0 * 1024.0), (float)bytesAvail / (1024.0 * 1024.0), (int)(((float)bytesUsed / (float)bytesAvail) * 100.0)).GetBufPtr());
		int PadLength = longestGroupNameSize + longestBucketNameSize + 21 - SummaryBare.Length();
		if (PadLength > 0)
		{
			for (int pad = 1; pad < PadLength; pad += 2)
				Summary.Append(" ");
		}
		Summary.Append(SummaryBare);
		dString.Add(Summary);
		Attributes.color.Set(1.0f, 1.0f, 1.0f, 0.5f);
		Attributes.percent = -1.0f;
		dAttributes.Add(Attributes);
		Summary.Empty();
		PadLength = longestGroupNameSize + longestBucketNameSize + 21;
		PadLength = (PadLength > SummaryBare.Length()) ? PadLength : SummaryBare.Length();
		while (PadLength--)
		{
			Summary.Append("-");
		}
		dString.Add(Summary);
		Attributes.color.Set(1.0f, 0.75f, 0.75f, 0.75f);
		dAttributes.Add(Attributes);
		for (int iBucket = 0; iBucket < m_Buckets.Length(); iBucket++)
		{
			unsigned int LoadedCount = 0;
			bool bShowGroups = false;
			int streamingBucket = (GetCurrentStreamGroup() == -1) ? -1 : m_Groups[GetCurrentStreamGroup()].bucketIndex;
			StreamingBucket* pBucket = &m_Buckets[iBucket];
			if (pBucket->size > 0.0)
			{
				TString BucketName;
				BucketName.Set("%s", pBucket->name.ToCharPtr());
				while (BucketName.Length() < longestGroupNameSize + 1)
				{
					BucketName.Append(" ");
				}
				TString BucketSizeTemp;
				TString BucketSizeString;
				BucketSizeTemp.Set("%.2f MB", m_Buckets[iBucket].size / 1024.0 / 1024.0);
				while (BucketSizeString.Length() < 9 - BucketSizeTemp.Length())
				{
					BucketSizeString.Append(" ");
				}
				BucketSizeString.Append(*BucketSizeTemp);
				dString.Add(TString("%s %s  [%s]       ", *BucketName, *BucketSizeString, (pBucket->occupyingGroupIndex == -1) ? "Empty" : m_Groups[pBucket->occupyingGroupIndex].name.ToCharPtr()));
				Attributes.color.Set(1.0f, 1.0f, 1.0f, 1.0f);
				if (pBucket->pBuffer == NULL)
				{
					Attributes.percent = (float)((double)m_Groups[pBucket->occupyingGroupIndex].totalAssetSize / (double)pBucket->size);
				}
				else
				{
					Attributes.percent = (float)pBucket->pBuffer->Query_BytesUsed() / pBucket->size;
				}
				dAttributes.Add(Attributes);
			}
			if (iBucket == bucketFocus || iBucket == streamingBucket || bExpandAll)
			{
				bShowGroups = true;
			}
			Attributes.percent = -1.0f;
			for (int iGroup = 0; iGroup < m_Groups.Length(); iGroup++)
			{
				StreamingGroup& Group = m_Groups[iGroup];
				if (Group.bucketIndex == iBucket)
				{
					TString GroupName;
					GroupName.Set("%s", Group.name.ToCharPtr());
					while (GroupName.Length() < longestGroupNameSize)
					{
						GroupName.Append(" ");
					}
					TString status;
					float time;
					TStreamGroupState State = QueryStreamGroupStatus(iGroup, &time);
					TString GroupSizeTemp;
					TString GroupSize;
					if (m_bEmulateStreaming)
					{
						GroupSizeTemp.Set("%.2f", Group.totalAssetSize / 1024.0 / 1024.0);
					}
					else
					{
						GroupSizeTemp.Set("%.2f", (Group.status == STREAM_UNLOADED || Group.status == STREAM_TRIGGERED) ? 0.0 : (pBucket->pBuffer->Query_BytesUsed() / (1024.0 * 1024.0)));
					}
					while (GroupSize.Length() < 6 - GroupSizeTemp.Length())
					{
						GroupSize.Append(" ");
					}
					GroupSize.Append(*GroupSizeTemp);
					Attributes.color.Set(1.0f, 1.0f, 1.0f, 1.0f);
					float fGroupSize = m_bEmulateStreaming ? Group.totalAssetSize : (m_Buckets[Group.bucketIndex].pBuffer ? (float)m_Buckets[Group.bucketIndex].pBuffer->Query_BytesUsed() : 0.0f);
					switch (State)
					{
					case STREAM_INMEMORY:
						status = "  Loaded  ";
						if (LoadedCount >= 1)
						{
							dWarningStrings.Add(TString("More than one group is loaded into Stream Bucket \"%s\"!", pBucket->name.ToCharPtr()));
						}
						LoadedCount++;
						if ((double)fGroupSize > (double)pBucket->size)
						{
							dWarningStrings.Add(TString("Stream Group \"%s\" is larger than Stream Bucket \"%s\"!", Group.name.ToCharPtr(), pBucket->name.ToCharPtr()));
						}
						break;
					case STREAM_LOADING:
						status.Set("= Loading = % 5.1f seconds", time);
						break;
					case STREAM_TRIGGERED:
						status.Set("- Triggered -");
						break;
					case STREAM_UNLOADED:
						Attributes.color.Set(1.0f, 0.5f, 0.5f, 0.5f);
						status.Set("<unloaded>");
						break;
					}
					if (bShowGroups)
					{
						dString.Add(TString(" %s %s    %s  (%.2f MB / Sec)", *GroupName, *GroupSize, *status, Group.bandwidth));
						dAttributes.Add(Attributes);
					}
				}
			}
			if (bShowGroups && m_Buckets[iBucket].size > 0.0)
			{
				dString.Add(TString(" "));
				dAttributes.Add(Attributes);
			}
		}
		m_streamJobListCritSec.Enter();
		if (!m_currentExternalJobName.IsEmpty())
		{
			dString.Add(TString("Executing external job \"%s\"...", *m_currentExternalJobName));
			Attributes.color.Set(1.0f, 0.75f, 0.75f, 0.75f);
			dAttributes.Add(Attributes);
		}
		m_streamJobListCritSec.Exit();
		dString.Add(Summary);
		Attributes.color.Set(1.0f, 0.75f, 0.75f, 0.75f);
		dAttributes.Add(Attributes);
		int iWarning = m_validationWarnings.Length();
		while (iWarning--)
		{
			dWarningStrings.Add(m_validationWarnings[iWarning]);
		}
	}
}































// Does nothing; the stream manager keeps no player segment.
void TStreamManager::UpdatePlayerSegment() // FUNCTION: SHH 0x10f331e0
{













}


// Empty; there is no delay here to skip.
void TStreamManager::Segment_SkipDebugDelay() // FUNCTION: SHH 0x10f331f0
{












}

// Returns false only for the shared dummy texture that stands in for streamed textures, which must stay in
// memory.
bool TStreamManager::AllowDataDeletion(void* pData) // FUNCTION: SHH 0x10f33200
{
	if (pData == m_pDummyStreamTexture)
		return false;
	return true;

}



// FUNCTION: SHH 0x10f374d0 ?Pop@?$TArray@H@@QAEHXZ


// Compiler-generated in this object:
// FUNCTION: SHH 0x10f355c0 ??1StreamingBucket@TStreamManager@@QAE@XZ
// FUNCTION: SHH 0x10f355e0 ??1StreamingGroup@TStreamManager@@QAE@XZ
// FUNCTION: SHH 0x10f35600 ??_ETStreamManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10f35640 ??1TDuplicateResource@@QAE@XZ
// FUNCTION: SHH 0x10f37b30 ??_E?$TArray@UStreamingBucket@TStreamManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f37b70 ??_G?$TArray@UStreamingGroup@TStreamManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f37bb0 ??_E?$TArray@UStreamingSector@TStreamManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f37bf0 ??_E?$TArray@UStreamingCallback@TStreamManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f37c30 ??_E?$TArray@UStreamingResourceCatalog@TStreamManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f37c70 ??_E?$TArray@UStreamingInstanceData@TStreamManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f37cb0 ??_E?$TArray@UTDuplicateResource@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f392b0 ??4StreamingBucket@TStreamManager@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10f3ace0 ??4StreamingGroup@TStreamManager@@QAEAAU01@ABU01@@Z































// FUNCTION: SHH 0x10f35660 ??0?$TArray@UStreamingBucket@TStreamManager@@@@QAE@XZ
// FUNCTION: SHH 0x10f356e0 ??1?$TArray@UStreamingBucket@TStreamManager@@@@UAE@XZ
// FUNCTION: SHH 0x10f357e0 ?Reset@?$TArray@UStreamingBucket@TStreamManager@@@@QAEXXZ
// FUNCTION: SHH 0x10f358a0 ?OnHeapSwitch@?$TArray@UStreamingBucket@TStreamManager@@@@UAEXXZ
// FUNCTION: SHH 0x10f358e0 ?OnHeapReset@?$TArray@UStreamingBucket@TStreamManager@@@@UAEXXZ
// FUNCTION: SHH 0x10f359b0 ?Add@?$TArray@UStreamingBucket@TStreamManager@@@@QAEHABUStreamingBucket@TStreamManager@@@Z
// FUNCTION: SHH 0x10f35b40 ?Remove@?$TArray@UStreamingBucket@TStreamManager@@@@QAE_NH@Z
// FUNCTION: SHH 0x10f35bb0 ??0?$TArray@UStreamingGroup@TStreamManager@@@@QAE@XZ
// FUNCTION: SHH 0x10f35c30 ??1?$TArray@UStreamingGroup@TStreamManager@@@@UAE@XZ
// FUNCTION: SHH 0x10f35d30 ?Reset@?$TArray@UStreamingGroup@TStreamManager@@@@QAEXXZ
// FUNCTION: SHH 0x10f35df0 ?OnHeapSwitch@?$TArray@UStreamingGroup@TStreamManager@@@@UAEXXZ
// FUNCTION: SHH 0x10f35e30 ?OnHeapReset@?$TArray@UStreamingGroup@TStreamManager@@@@UAEXXZ
// FUNCTION: SHH 0x10f35f00 ?Add@?$TArray@UStreamingGroup@TStreamManager@@@@QAEHABUStreamingGroup@TStreamManager@@@Z
// FUNCTION: SHH 0x10f36090 ??0?$TArray@UStreamingSector@TStreamManager@@@@QAE@XZ
// FUNCTION: SHH 0x10f36110 ??1?$TArray@UStreamingSector@TStreamManager@@@@UAE@XZ
// FUNCTION: SHH 0x10f36220 ?Reset@?$TArray@UStreamingSector@TStreamManager@@@@QAEXXZ
// FUNCTION: SHH 0x10f362f0 ?OnHeapSwitch@?$TArray@UStreamingSector@TStreamManager@@@@UAEXXZ
// FUNCTION: SHH 0x10f36330 ?OnHeapReset@?$TArray@UStreamingSector@TStreamManager@@@@UAEXXZ
// FUNCTION: SHH 0x10f36410 ?Add@?$TArray@UStreamingSector@TStreamManager@@@@QAEHABUStreamingSector@TStreamManager@@@Z
// FUNCTION: SHH 0x10f36570 ??0?$TArray@UStreamingCallback@TStreamManager@@@@QAE@XZ
// FUNCTION: SHH 0x10f365f0 ??1?$TArray@UStreamingCallback@TStreamManager@@@@UAE@XZ
// FUNCTION: SHH 0x10f36700 ?Reset@?$TArray@UStreamingCallback@TStreamManager@@@@QAEXXZ
// FUNCTION: SHH 0x10f367d0 ?OnHeapSwitch@?$TArray@UStreamingCallback@TStreamManager@@@@UAEXXZ
// FUNCTION: SHH 0x10f36810 ?OnHeapReset@?$TArray@UStreamingCallback@TStreamManager@@@@UAEXXZ
// FUNCTION: SHH 0x10f368f0 ?Add@?$TArray@UStreamingCallback@TStreamManager@@@@QAEHABUStreamingCallback@TStreamManager@@@Z
// FUNCTION: SHH 0x10f36a50 ?Reset@?$TArray@PAUTResource_Base@@@@QAEXXZ
// FUNCTION: SHH 0x10f36b00 ??0?$TArray@UStreamingResourceCatalog@TStreamManager@@@@QAE@XZ
// FUNCTION: SHH 0x10f36b80 ??1?$TArray@UStreamingResourceCatalog@TStreamManager@@@@UAE@XZ
// FUNCTION: SHH 0x10f36c90 ?Reset@?$TArray@UStreamingResourceCatalog@TStreamManager@@@@QAEXXZ
// FUNCTION: SHH 0x10f36d60 ?OnHeapSwitch@?$TArray@UStreamingResourceCatalog@TStreamManager@@@@UAEXXZ
// FUNCTION: SHH 0x10f36da0 ?OnHeapReset@?$TArray@UStreamingResourceCatalog@TStreamManager@@@@UAEXXZ
// FUNCTION: SHH 0x10f36e80 ?SetLength@?$TArray@UStreamingResourceCatalog@TStreamManager@@@@QAEXHABUStreamingResourceCatalog@TStreamManager@@@Z
// FUNCTION: SHH 0x10f36f90 ??0?$TArray@UStreamingInstanceData@TStreamManager@@@@QAE@XZ
// FUNCTION: SHH 0x10f37010 ??1?$TArray@UStreamingInstanceData@TStreamManager@@@@UAE@XZ
// FUNCTION: SHH 0x10f37120 ?Reset@?$TArray@UStreamingInstanceData@TStreamManager@@@@QAEXXZ
// FUNCTION: SHH 0x10f371f0 ?OnHeapSwitch@?$TArray@UStreamingInstanceData@TStreamManager@@@@UAEXXZ
// FUNCTION: SHH 0x10f37230 ?OnHeapReset@?$TArray@UStreamingInstanceData@TStreamManager@@@@UAEXXZ
// FUNCTION: SHH 0x10f37310 ?Add@?$TArray@UStreamingInstanceData@TStreamManager@@@@QAEHABUStreamingInstanceData@TStreamManager@@@Z
// FUNCTION: SHH 0x10f37460 ?Remove@?$TArray@UStreamingInstanceData@TStreamManager@@@@QAE_NH@Z
// FUNCTION: SHH 0x10f37530 ??1?$TArray@UTDuplicateResource@@@@UAE@XZ
// FUNCTION: SHH 0x10f37630 ?OnHeapSwitch@?$TArray@UTDuplicateResource@@@@UAEXXZ
// FUNCTION: SHH 0x10f37670 ?OnHeapReset@?$TArray@UTDuplicateResource@@@@UAEXXZ
// FUNCTION: SHH 0x10f37740 ?Add@?$TArray@UTDuplicateResource@@@@QAEHABUTDuplicateResource@@@Z
// FUNCTION: SHH 0x10f37900 ?Add@?$TArray@UStreamingStatusAttributes@@@@QAEHABUStreamingStatusAttributes@@@Z
// FUNCTION: SHH 0x10f37cf0 ?At@?$TArray@UStreamingBucket@TStreamManager@@@@QAEAAUStreamingBucket@TStreamManager@@H@Z
// FUNCTION: SHH 0x10f37de0 ?Erase@?$TArray@UStreamingBucket@TStreamManager@@@@QAEXPAUStreamingBucket@TStreamManager@@0@Z
// FUNCTION: SHH 0x10f37ed0 ?Expand@?$TArray@UStreamingBucket@TStreamManager@@@@AAEXH@Z
// FUNCTION: SHH 0x10f37f70 ?MoveToNewBuffer@?$TArray@UStreamingBucket@TStreamManager@@@@AAEXXZ
// FUNCTION: SHH 0x10f38050 ??$Destroy@PAUStreamingBucket@TStreamManager@@@opt@@YAXPAUStreamingBucket@TStreamManager@@0@Z
// FUNCTION: SHH 0x10f380b0 ?At@?$TArray@UStreamingGroup@TStreamManager@@@@QAEAAUStreamingGroup@TStreamManager@@H@Z
// FUNCTION: SHH 0x10f381a0 ?Expand@?$TArray@UStreamingGroup@TStreamManager@@@@AAEXH@Z
// FUNCTION: SHH 0x10f38240 ?MoveToNewBuffer@?$TArray@UStreamingGroup@TStreamManager@@@@AAEXXZ
// FUNCTION: SHH 0x10f38320 ??$Destroy@PAUStreamingGroup@TStreamManager@@@opt@@YAXPAUStreamingGroup@TStreamManager@@0@Z
// FUNCTION: SHH 0x10f38380 ?At@?$TArray@UStreamingSector@TStreamManager@@@@QAEAAUStreamingSector@TStreamManager@@H@Z
// FUNCTION: SHH 0x10f38470 ?Expand@?$TArray@UStreamingSector@TStreamManager@@@@AAEXH@Z
// FUNCTION: SHH 0x10f38510 ?MoveToNewBuffer@?$TArray@UStreamingSector@TStreamManager@@@@AAEXXZ
// FUNCTION: SHH 0x10f385f0 ?At@?$TArray@UStreamingCallback@TStreamManager@@@@QAEAAUStreamingCallback@TStreamManager@@H@Z
// FUNCTION: SHH 0x10f386e0 ?Expand@?$TArray@UStreamingCallback@TStreamManager@@@@AAEXH@Z
// FUNCTION: SHH 0x10f38780 ?MoveToNewBuffer@?$TArray@UStreamingCallback@TStreamManager@@@@AAEXXZ
// FUNCTION: SHH 0x10f38860 ?At@?$TArray@UStreamingResourceCatalog@TStreamManager@@@@QAEAAUStreamingResourceCatalog@TStreamManager@@H@Z
// FUNCTION: SHH 0x10f38950 ?Erase@?$TArray@UStreamingResourceCatalog@TStreamManager@@@@QAEXPAUStreamingResourceCatalog@TStreamManager@@0@Z
// FUNCTION: SHH 0x10f38a50 ?Expand@?$TArray@UStreamingResourceCatalog@TStreamManager@@@@AAEXH@Z
// FUNCTION: SHH 0x10f38af0 ?At@?$TArray@UStreamingInstanceData@TStreamManager@@@@QAEAAUStreamingInstanceData@TStreamManager@@H@Z
// FUNCTION: SHH 0x10f38be0 ?Erase@?$TArray@UStreamingInstanceData@TStreamManager@@@@QAEXPAUStreamingInstanceData@TStreamManager@@0@Z
// FUNCTION: SHH 0x10f38cf0 ?Expand@?$TArray@UStreamingInstanceData@TStreamManager@@@@AAEXH@Z
// FUNCTION: SHH 0x10f38d90 ?MoveToNewBuffer@?$TArray@UStreamingInstanceData@TStreamManager@@@@AAEXXZ
// FUNCTION: SHH 0x10f38e70 ?At@?$TArray@UTDuplicateResource@@@@QAEAAUTDuplicateResource@@H@Z
// FUNCTION: SHH 0x10f38f60 ?Expand@?$TArray@UTDuplicateResource@@@@AAEXH@Z
// FUNCTION: SHH 0x10f39000 ?MoveToNewBuffer@?$TArray@UTDuplicateResource@@@@AAEXXZ
// FUNCTION: SHH 0x10f390f0 ??$Destroy@PAUTDuplicateResource@@@opt@@YAXPAUTDuplicateResource@@0@Z
// FUNCTION: SHH 0x10f39150 ?Expand@?$TArray@UStreamingStatusAttributes@@@@AAEXH@Z
// FUNCTION: SHH 0x10f391f0 ?MoveToNewBuffer@?$TArray@UStreamingStatusAttributes@@@@AAEXXZ
// FUNCTION: SHH 0x10f39310 ?SetAllocLength@?$TArray@UStreamingBucket@TStreamManager@@@@QAEXH@Z
// FUNCTION: SHH 0x10f394e0 ?Allocate@?$TArray@UStreamingBucket@TStreamManager@@@@CAPAUStreamingBucket@TStreamManager@@H@Z
// FUNCTION: SHH 0x10f39530 ?SetAllocLength@?$TArray@UStreamingGroup@TStreamManager@@@@QAEXH@Z
// FUNCTION: SHH 0x10f39700 ?Allocate@?$TArray@UStreamingGroup@TStreamManager@@@@CAPAUStreamingGroup@TStreamManager@@H@Z
// FUNCTION: SHH 0x10f39750 ?SetAllocLength@?$TArray@UStreamingSector@TStreamManager@@@@QAEXH@Z
// FUNCTION: SHH 0x10f39980 ?Allocate@?$TArray@UStreamingSector@TStreamManager@@@@CAPAUStreamingSector@TStreamManager@@H@Z
// FUNCTION: SHH 0x10f399d0 ?SetAllocLength@?$TArray@UStreamingCallback@TStreamManager@@@@QAEXH@Z
// FUNCTION: SHH 0x10f39c00 ?Allocate@?$TArray@UStreamingCallback@TStreamManager@@@@CAPAUStreamingCallback@TStreamManager@@H@Z
// FUNCTION: SHH 0x10f39c50 ?SetAllocLength@?$TArray@UStreamingResourceCatalog@TStreamManager@@@@QAEXH@Z
// FUNCTION: SHH 0x10f39e80 ?SetAllocLength@?$TArray@UStreamingInstanceData@TStreamManager@@@@QAEXH@Z
// FUNCTION: SHH 0x10f3a0b0 ?Allocate@?$TArray@UStreamingInstanceData@TStreamManager@@@@CAPAUStreamingInstanceData@TStreamManager@@H@Z
// FUNCTION: SHH 0x10f3a100 ?SetAllocLength@?$TArray@UTDuplicateResource@@@@QAEXH@Z
// FUNCTION: SHH 0x10f3a2e0 ?Allocate@?$TArray@UTDuplicateResource@@@@CAPAUTDuplicateResource@@H@Z
// FUNCTION: SHH 0x10f3a330 ?SetAllocLength@?$TArray@UStreamingStatusAttributes@@@@QAEXH@Z
// FUNCTION: SHH 0x10f3a510 ?Allocate@?$TArray@UStreamingStatusAttributes@@@@CAPAUStreamingStatusAttributes@@H@Z
// FUNCTION: SHH 0x10f3a560 ??$Move@PAUStreamingBucket@TStreamManager@@PAU12@@opt@@YAXPAUStreamingBucket@TStreamManager@@00@Z
// FUNCTION: SHH 0x10f3a610 ?Erase@?$TArray@UStreamingGroup@TStreamManager@@@@QAEXPAUStreamingGroup@TStreamManager@@0@Z
// FUNCTION: SHH 0x10f3a700 ??$Move@PAUStreamingGroup@TStreamManager@@PAU12@@opt@@YAXPAUStreamingGroup@TStreamManager@@00@Z
// FUNCTION: SHH 0x10f3a7b0 ?Erase@?$TArray@UStreamingSector@TStreamManager@@@@QAEXPAUStreamingSector@TStreamManager@@0@Z
// FUNCTION: SHH 0x10f3a8b0 ?Erase@?$TArray@UStreamingCallback@TStreamManager@@@@QAEXPAUStreamingCallback@TStreamManager@@0@Z
// FUNCTION: SHH 0x10f3a9b0 ?Allocate@?$TArray@UStreamingResourceCatalog@TStreamManager@@@@CAPAUStreamingResourceCatalog@TStreamManager@@H@Z
// FUNCTION: SHH 0x10f3aa00 ?Erase@?$TArray@UTDuplicateResource@@@@QAEXPAUTDuplicateResource@@0@Z
// FUNCTION: SHH 0x10f3ab00 ??$Move@PAUTDuplicateResource@@PAU1@@opt@@YAXPAUTDuplicateResource@@00@Z
// FUNCTION: SHH 0x10f3abc0 ?Erase@?$TArray@UStreamingStatusAttributes@@@@QAEXPAUStreamingStatusAttributes@@0@Z
// FUNCTION: SHH 0x10f3ad70 ??$placement_new@UStreamingStatusAttributes@@U1@@@YAPAUStreamingStatusAttributes@@PAXABU0@@Z

// Template instances emitted by this object.



































































































