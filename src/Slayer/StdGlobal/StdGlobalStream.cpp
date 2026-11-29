#include "StdGlobalStream.h"
#include "EGInterface.h"
#include <string.h>

#include "StdDynArray.hpp"
#include "../Standard/StdTrivialMemoryPool.h"

#include "../StdOS/PC/StdThreading_PCXbox.h"
#include "../StdOS/StdThreading.h"

enum { GlobalStreamingGroup = -1 };
enum { STREAMGROUP_INITIALLY_LOADED = 1, STREAMGROUP_LARGEST = 0x10 };

TSynchronizationEvent* TStreamManager::s_pIOSyncEvent;
TSynchronizationEvent* TStreamManager::s_pStreamThreadSignal;
volatile bool TStreamManager::s_bStreamThreadBusy; // volatile: X360 PDB streaming state member.
volatile bool TStreamManager::s_bDestroyThread; // volatile: X360 PDB streaming state member.

static bool s_bStreamingStarted;
static int s_pendingGroupList[8];
static int s_numPendingGroups;
int s_cancelFrames;
int StreamingLogEntryIndex;
int s_tickFrame;

struct TDuplicateResource
{
	TIDString filename;
	unsigned short type;
	unsigned short duplicationCount;
};






#include <windows.h>




































































































































































void TStreamManager::StreamingLog(TString logString) // FUNCTION: SHH 0x10f2a3e0
{
	if (m_bStreamLogEnabled)
	{
		const TStdFileHandle* logFile = StdFile::Open(AppendAccess, "streaming.log", true);
		if (logFile)
		{
			static const char lineEnd[] = "\r\n";
			StdFile::Serialize(logFile, logString.Length(), (void*)*logString);
			StdFile::Serialize(logFile, sizeof(lineEnd) - 1, (void*)lineEnd);
			StdFile::Close(logFile);
		}
	}
}
























void TStreamManager::Init() // STUB: SHH 0x10f2a4c0 // Open. The array reset and filename temporary expansions still produce a different frame and unwind record.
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
	m_PakFilename = TFileName("", LOWERCASE);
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
	m_pDummyStreamTexture = IStandard->base.pIF->Res()->GetResource(TFileName(*DummyName, LOWERCASE), RESOURCETYPE_TEXTURE)->m_pData;
	ASSERT(m_pDummyStreamTexture != NULL);
	for (unsigned int i = 0; i < sizeof(s_pendingGroupList) / sizeof(s_pendingGroupList[0]); ++i)
		s_pendingGroupList[i] = GlobalStreamingGroup;
	s_numPendingGroups = 0;
}




















void TStreamManager::ReInit() // STUB: SHH 0x10f2a950 // Open. The calls agree, and the array-reset path reserves a different stack frame.
{
	m_StreamingResourceCatalog.Reset();
	FreeStreamBuckets();
	CleanupExternalJobs();
	Init();


















}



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






// STUB: SHH 0x10f2aa70 TTrivialMemoryPool* TStreamManager::AllocateStreamingBuffer(TIDString, int, float, unsigned int&, TMemoryGroup) // Open. The PC streaming pool allocation fallback and memory-category bookkeeping remain open.















































// STUB: SHH 0x10f2ac50 void TStreamManager::AddExternalJob(TIDString& jobID, void (*pExecCallback)(const TIDString&, void*), void (*pSyncCallback)(const TIDString&, void*), void* pUserData) // Open. The streaming-job free list, critical section, and job constructor path remain open.









































// STUB: SHH 0x10f2ae10 signed char TStreamManager::RegisterStreamBucket(TIDString, float, TMemoryGroup) // Open. The stream-bucket allocation and duplicate-name checks still need reconstruction.

























































TTrivialMemoryPool* TStreamManager::GetStreamBucketFromGroup(int IdGroup) // FUNCTION: SHH 0x10f2b1c0
{
	ASSERT(IdGroup > GlobalStreamingGroup);
	if (IdGroup < 0)
		return 0;

	return m_Buckets[m_Groups[IdGroup].bucketIndex].pBuffer;

}











int TStreamManager::GetStreamBucketIndexFromGroupIndex(int IdGroup) // FUNCTION: SHH 0x10f2b240
{
	int index = m_Groups[IdGroup].bucketIndex;
	return index;
}



float TStreamManager::GetStreamBucketSizeFromIndex(int IdBucket) // FUNCTION: SHH 0x10f2b270
{
	return m_Buckets[IdBucket].size;
}




const char* TStreamManager::GetStreamBucketNameFromIndex(int IdBucket) // FUNCTION: SHH 0x10f2b2a0
{
	return m_Buckets[IdBucket].name.ToCharPtr();
}




// STUB: SHH 0x10f2b2d0 signed char TStreamManager::RegisterStreamGroup(TIDString, TIDString, unsigned int) // Open. The stream-group registration and allocation policy remain open.






























































































float TStreamManager::GetStreamGroupSizeFromIndex(int IdGroup) // FUNCTION: SHH 0x10f2b850
{


	return m_Groups[IdGroup].totalAssetSize;
}



TStreamGroupState TStreamManager::GetStreamGroupStateByIndex(int groupIndex) // FUNCTION: SHH 0x10f2b880
{
	return m_Groups[groupIndex].status;
}



float TStreamManager::GetStreamGroupEstimatedSizeFromIndex(int IdGroup) // FUNCTION: SHH 0x10f2b8b0
{


	return m_Groups[IdGroup].estimatedSize;
}



int TStreamManager::GetCurrentStreamGroup() // FUNCTION: SHH 0x10f2b8e0
{
	return m_CurrentStreamingGroup;
}



void TStreamManager::SetCurrentStreamGroup(int nGroup) // FUNCTION: SHH 0x10f2b900
{
	m_CurrentStreamingGroup = nGroup;
}




const char* TStreamManager::GetStreamGroupNameFromIndex(int IdGroup) // FUNCTION: SHH 0x10f2b920
{
	return m_Groups[IdGroup].name.ToCharPtr();
}





void TStreamManager::SetStreamGroupDummyTexture(int groupIndex, void* pDummyTexture) // FUNCTION: SHH 0x10f2b950
{
	if (groupIndex > GlobalStreamingGroup)
	{
		ASSERTMSG(pDummyTexture != NULL, "You may not set a stream group dummy texture to NULL.\nDoing so will cause the \"__missingTexture\" texture to appear instead of the streamed texture. See TRndTexture::CreateFromAsset().");
		m_Groups[groupIndex].pDummyTexture = pDummyTexture;
	}
}











void* TStreamManager::GetStreamGroupDummyTexture(int groupIndex) // FUNCTION: SHH 0x10f2ba10
{
	if (groupIndex > GlobalStreamingGroup && groupIndex < m_Groups.Length())
		return m_Groups[groupIndex].pDummyTexture;
	return m_pDummyStreamTexture;





}










TResource_Base* TStreamManager::GetStreamingResourceByIndex(int resourceIndex) // FUNCTION: SHH 0x10f2ba60
{
	return m_StreamingResources[resourceIndex];
}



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















// STUB: SHH 0x10f2bd50 void TStreamManager::RegisterStreamSector(const char* sectorName, TIDString) // Open. The sector-name registration, de-duplication, and group assignment remain open.


































void TStreamManager::RegisterStreamingResource(TResource_Base* pRes) // FUNCTION: SHH 0x10f2c040
{
	if (!m_bStreamingEnabled)
		return;

	m_StreamingResources.Add(pRes);
}



void TStreamManager::RegisterLoadCallback(void*(*callback)(TArchive&, int, const TFileName&, void*), RESOURCETYPE type) // FUNCTION: SHH 0x10f2c070
{
	m_LoadCallback[type] = callback;
}



void TStreamManager::RegisterUnloadCallback(void (*callback)(void*), RESOURCETYPE type) // FUNCTION: SHH 0x10f2c090
{
	m_UnloadCallback[type] = callback;
}



void TStreamManager::RegisterInitCallback(void (*callback)(void*), RESOURCETYPE type) // FUNCTION: SHH 0x10f2c0b0
{
	m_InitCallback[type] = callback;
}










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
















void TStreamManager::RemoveInstanceCallback(TResource_Base* pMaster, void* pThis) // STUB: SHH 0x10f2c190 // Open. Shared TArray::Remove expands inline here, while retail calls its out-of-line instance.
{
	int i = m_StreamingInstanceData.Length();
	while (i--)
	{
		StreamingInstanceData& instance = m_StreamingInstanceData[i];
		if (instance.pInstance == pThis && instance.pMaster == pMaster)
			m_StreamingInstanceData.Remove(i);
	}







}



void TStreamManager::RemoveInstanceCallbacks(void* pInstance) // STUB: SHH 0x10f2c200 // Open. Shared TArray::Remove expands inline here, while retail calls its out-of-line instance.
{
	int i = m_StreamingInstanceData.Length();
	while (i--)
	{
		StreamingInstanceData& instance = m_StreamingInstanceData[i];
		if (instance.pInstance == pInstance)
			m_StreamingInstanceData.Remove(i);
	}
}

void TStreamManager::BeginShutDown() // FUNCTION: SHH 0x10f2c260
{
	ASSERTMSG(Threading_GetCurrentThreadIndex() == 0, "StreamMgr Shutdown() can only be called from the main thread!");
	m_ShutDownState = SD_ForceUnloadStreamGroups;
}


















void TStreamManager::CompleteShutDown() // STUB: SHH 0x10f2c310 // Open. The reset calls agree, and the temporary-buffer free and array-reset expansions still differ.
{
	Mem_Free(m_pTempStreamBuffer);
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
















void TStreamManager::FreeStreamBuckets() // STUB: SHH 0x10f2c3e0 // Open. Shared TArray::Remove is inlined, and the temporary-buffer free uses a different expansion.
{
	int i = m_Buckets.Length();
	while (i--)
	{
		StreamingBucket& bucket = m_Buckets[i];
		if (!Mem_DataIsInGlobalHeap(bucket.pBuffer))
		{
			delete bucket.pBuffer;
			bucket.pBuffer = 0;
			m_Buckets.Remove(i);
		}
	}
	if (m_pTempStreamBuffer)
	{
		Mem_Free(m_pTempStreamBuffer);
		m_pTempStreamBuffer = 0;
	}
}





TStreamManager::TStreamManager() // FUNCTION: SHH 0x10f2c4d0
{
	Mem_PushCategory("Streaming Compression Buffers", MEMORYGROUP_FIXED_OVERHEAD);
	s_pIOSyncEvent = new TSynchronizationEvent(true, true);
	s_pStreamThreadSignal = new TSynchronizationEvent(false, true);
	Init();
}




















TStreamManager::~TStreamManager() // STUB: SHH 0x10f2c6b0 // Open. The destructor control flow agrees, and the array cleanup frame shifts the unwind funclets.
{
	ASSERTMSG(IsShutdownComplete(), "Cannot delete the StreamMgr without first shutting it down!");
	delete s_pIOSyncEvent;
	s_pIOSyncEvent = 0;
	delete s_pStreamThreadSignal;
	s_pStreamThreadSignal = 0;
	CompleteShutDown();
}



















































// STUB: SHH 0x10f2c900 void TStreamManager::SynchronizeWithRender() // Open. The render-synchronization state machine and callback order remain open.





























































































































































































































































































// STUB: SHH 0x10f2d660 bool TStreamManager::ValidateStreamingScheme() // Open. The streaming-scheme validation rules and diagnostic reporting remain open.
































































































































bool TStreamManager::GroupIsInitiallyLoaded(int groupIndex) // FUNCTION: SHH 0x10f2ddb0
{
	return (bool)(m_Groups[groupIndex].flags & STREAMGROUP_INITIALLY_LOADED);
}



// STUB: SHH 0x10f2dde0 void TStreamManager::EnableStreaming(bool bEnable, bool bEmulate, bool bFromPak, bool bLogEnabled) // Open. The streaming-enable path, bucket setup, and saved options remain open.


































































void TStreamManager::SetMap(const char* szMapName) // STUB: SHH 0x10f2e000 // Open. The scoped TFileName temporary starts two bytes lower in the frame than in retail.
{
	{
		TFileName pakFilename(szMapName, LOWERCASE);
		m_PakFilename = pakFilename;
	}
	m_PakFilename.SetExt(".pak");
}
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














void TStreamManager::GetGroupOffsetAndCount(int group, int& Index, int& Count) // STUB: SHH 0x10f2e160 // Open. The formatted assertion has a different temporary and exception frame.
{
	if (group < m_Groups.Length())
	{
		Index = m_StreamingResourceCatalog[group].groupOffset;
		Count = Index + m_StreamingResourceCatalog[group].groupCount;
	}
	else
	{
		ASSERTMSG(0, TString("The Stream Manager was unable to find any resources for stream group index of %d (there are only %d stream groups)", group, m_Groups.Length()));
		Index = 0;
		Count = 0;
	}
}



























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







int TStreamManager::GetNumStreamGroups() // FUNCTION: SHH 0x10f2e350
{
	return m_Groups.Length();
}



int TStreamManager::GetNumStreamBuckets() // FUNCTION: SHH 0x10f2e370
{
	return m_Buckets.Length();
}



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








// STUB: SHH 0x10f2e510 void TStreamManager::CatalogStreamingResources(TArray<TResource_Base *>& Resources, TArray<TStreamManager::StreamingResourceCatalog>& Catalog) // Open. The duplicate-resource catalog pass and group range construction remain open.









































































































































void TStreamManager::InitStreamGroups() // STUB: SHH 0x10f2ea80 // Open. The first group lookup and its local lifetimes are still unresolved.
{
	CatalogStreamingResources(m_StreamingResources, m_StreamingResourceCatalog);
	m_TotalSizeOfAssets = GetTotalStreamGroupAssetSizes();
	int i = m_Groups.Length();
	while (i--)
	{
		int start, end;
		GetGroupOffsetAndCount(i, start, end);
		void* pDummyTexture = m_Groups[i].pDummyTexture;
		for (int index = start; index < end; ++index)
		{
			TResource_Base* pResource = m_StreamingResources[index];
			if (pResource->m_type == RESOURCETYPE_TEXTURE)
				pResource->m_pData = pDummyTexture;
		}
	}
}











































void TStreamManager::Start() // FUNCTION: SHH 0x10f2eb70
{
	m_dQueuedGroupsForActivation.Reserve(m_Groups.Length());
	s_bStreamingStarted = true;







}



void TStreamManager::TallyAssetSizesCallback(TResource_Base* pResource, void* pAppData) // FUNCTION: SHH 0x10f2ebb0
{
	int* pTotalSize = static_cast<int*>(pAppData);
	int assetSize = (int)pResource->m_origSize;
	*pTotalSize += assetSize;
}



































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


































void TStreamManager::ResetGroupCallback(TResource_Base* pResource, void* pAppData) // FUNCTION: SHH 0x10f2ee10
{
	if (!m_bEmulateStreaming && pResource->m_type != RESOURCETYPE_TEXTURE)
		pResource->m_pData = 0;










}



void TStreamManager::GetNextAssetInGroupCallback(TResource_Base* pResource, void* pAppData) // FUNCTION: SHH 0x10f2ee50
{
	TResource_Base** pNext = static_cast<TResource_Base**>(pAppData);
	if (!*pNext && !(pResource->m_flags & (RESOURCEFLAG_IN_MEMORY)) && pResource->m_origSize > 0.0)
		*pNext = pResource;











}




void StreamingAsyncCallback(StdFileCallbackResults& Result, void* pReturnData) // FUNCTION: SHH 0x10f2eea0
{
	StdFileAsyncCallbackResults* pResult = static_cast<StdFileAsyncCallbackResults*>(pReturnData);
	pResult->ErrorCode = Result.ErrorCode;
	pResult->TimeSpent = Result.TimeSpent;
	pResult->bOperationComplete = true;



}



// STUB: SHH 0x10f2eed0 int TStreamManager::GetNextStreamGroup() // Open. The next-group selection policy and group traversal remain open.



















































































// STUB: SHH 0x10f2f180 void TStreamManager::Update(float& elapsedTime, unsigned int& flags) // Open. The update loop and its streaming-shutdown transitions remain open.














































































































































































// STUB: SHH 0x10f2f460 bool TStreamManager::StreamManagerThreadShouldExit() // Open. The shutdown handshake and assertions over group and resource state remain open.





















































unsigned long TStreamManager::StreamManagerThread(void* pData) // FUNCTION: SHH 0x10f2f600
{

	return 0;






































}









void TStreamManager::Tick(float& elapsedTime, unsigned int& flags) // FUNCTION: SHH 0x10f2f610
{
	Update(elapsedTime, flags);


}



// STUB: SHH 0x10f2f630 void TStreamManager::ProcessStreamingStateResourceOpen(TStreamManager::StreamingGroup& group) // Open. The streaming open state and pack-file setup remain open.













































































































































// STUB: SHH 0x10f2fbf0 void TStreamManager::ProcessStreamingStateResourceSeek(TStreamManager::StreamingGroup& group) // Open. The streaming seek state and asynchronous completion handling remain open.






















































































// STUB: SHH 0x10f2fee0 void TStreamManager::ProcessStreamingStateResourceSerialize(TStreamManager::StreamingGroup& group) // Open. The streaming serialization state, format selection, and callback ordering remain open.














































































































































































































































































































































































// STUB: SHH 0x10f30900 void TStreamManager::ProcessStreamingState() // Open. The streaming state dispatch and transitions remain open.














































































































































































































































































































TStreamGroupState TStreamManager::QueryStreamGroupStatus(int groupIndex, float* pLoadTime) // FUNCTION: SHH 0x10f311f0
{
	if (groupIndex < 0)
		return STREAM_INMEMORY;
	if (pLoadTime)
		*pLoadTime = m_Groups[groupIndex].status == STREAM_LOADING ? m_performance.loadTime : 0.0f;
	return m_Groups[groupIndex].status;
}







void TStreamManager::AddSizeToStreamGroup(int GroupIndex, unsigned int Size) // FUNCTION: SHH 0x10f31270
{
	if (m_bStreamingEnabled && GroupIndex > GlobalStreamingGroup && GroupIndex < m_Groups.Length())
		m_Groups[GroupIndex].totalAssetSize += Size;
}








bool TStreamManager::IsStreamGroupUnloaded(int groupIndex) // FUNCTION: SHH 0x10f312e0
{
	if (groupIndex == GlobalStreamingGroup)
		return false;
	return m_Groups[groupIndex].status == STREAM_UNLOADED;




}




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






void TStreamManager::LoadStreamGroup(int GroupIndex) // STUB: SHH 0x10f31370 // Open. The shared critical-section enum is 34, and the PC call uses 35 for the trigger-list lock.
{
	if (!m_bStreamingEnabled)
		return;
	if (GroupIndex < 0)
		return;
	if (m_ShutDownState != SD_Idle)
		return;

	TCriticalSection::StdCriticalSection(STD_CRITSEC_STREAMGROUPTRIGGERLIST).Enter();
	if (s_numPendingGroups >= (int)(sizeof(s_pendingGroupList) / sizeof(s_pendingGroupList[0])))
	{
		Warning(WARNING_LevelDesign, "Too many groups have been triggered.  Some requests will be ignored.");
		s_numPendingGroups = 0;
	}

	bool bFound = false;
	for (unsigned int i = 0; i < sizeof(s_pendingGroupList) / sizeof(s_pendingGroupList[0]); ++i)
	{
		if (s_pendingGroupList[i] == GroupIndex)
		{
			bFound = true;
			break;
		}
	}
	if (!bFound)
		s_pendingGroupList[s_numPendingGroups++] = GroupIndex;
	TCriticalSection::StdCriticalSection(STD_CRITSEC_STREAMGROUPTRIGGERLIST).Exit();
}


















// STUB: SHH 0x10f314c0 void TStreamManager::ProcessPendingGroupList(bool bCheckCancellationOnly) // Open. The pending-group cancellation and activation transitions still need reconstruction.













































































































































void TStreamManager::WaitForStreamGroup(int GroupIndex) // FUNCTION: SHH 0x10f31d50
{







}



void TStreamManager::LoadAndWaitForStreamGroup(int GroupIndex) // FUNCTION: SHH 0x10f31d60
{
	LoadStreamGroup(GroupIndex);
	WaitForStreamGroup(GroupIndex);
}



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



// STUB: SHH 0x10f31df0 bool TStreamManager::IsStreamGroupReadyForActivation(int groupIndex) // Open. The initial-load assertion and activation-queue checks remain open.
























bool TStreamManager::IsStreamGroupLargest(int groupIndex) // FUNCTION: SHH 0x10f31f20
{
	if (groupIndex == GlobalStreamingGroup)
		return false;
	return (m_Groups[groupIndex].flags & STREAMGROUP_LARGEST) != 0;




}



// STUB: SHH 0x10f31f60 void TStreamManager::QueryStreamInfo(int bucketFocusIndex, bool bExpandAll, TArray<TString>& dString, TArray<StreamingStatusAttributes>& dAttributes, TArray<TString>& dWarningStrings) // Open. The stream-info formatting and per-group status reporting remain open.




































































































































































































































































































































































void TStreamManager::UpdatePlayerSegment() // FUNCTION: SHH 0x10f331e0
{













}



void TStreamManager::Segment_SkipDebugDelay() // FUNCTION: SHH 0x10f331f0
{












}



bool TStreamManager::AllowDataDeletion(void* pData) // FUNCTION: SHH 0x10f33200
{
	if (pData == m_pDummyStreamTexture)
		return false;
	return true;

}



// STUB: SHH 0x10f374d0 (no PDB evidence: ?Pop@?$TArray@H@@QAEHXZ) // Open. The shared array Pop uses a different last-element and erase temporary.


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

void TStreamManager::ForceShutDownImmediate() // FUNCTION: SHH 0x10f2f440
{
	m_ShutDownState = SD_Complete;
}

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











// FUNCTION: SHH 0x10f35660 ??0?$TArray@UStreamingBucket@TStreamManager@@@@QAE@XZ
// STUB: SHH 0x10f356e0 ??1?$TArray@UStreamingBucket@TStreamManager@@@@UAE@XZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// STUB: SHH 0x10f357e0 ?Reset@?$TArray@UStreamingBucket@TStreamManager@@@@QAEXXZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// FUNCTION: SHH 0x10f358a0 ?OnHeapSwitch@?$TArray@UStreamingBucket@TStreamManager@@@@UAEXXZ
// STUB: SHH 0x10f358e0 ?OnHeapReset@?$TArray@UStreamingBucket@TStreamManager@@@@UAEXXZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// STUB: SHH 0x10f359b0 ?Add@?$TArray@UStreamingBucket@TStreamManager@@@@QAEHABUStreamingBucket@TStreamManager@@@Z // Open. The shared array insertion has a different placement-copy expansion.
// STUB: SHH 0x10f35b40 ?Remove@?$TArray@UStreamingBucket@TStreamManager@@@@QAE_NH@Z // Open. The shared array Remove uses a different bounds and erase sequence.
// FUNCTION: SHH 0x10f35bb0 ??0?$TArray@UStreamingGroup@TStreamManager@@@@QAE@XZ
// STUB: SHH 0x10f35c30 ??1?$TArray@UStreamingGroup@TStreamManager@@@@UAE@XZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// STUB: SHH 0x10f35d30 ?Reset@?$TArray@UStreamingGroup@TStreamManager@@@@QAEXXZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// FUNCTION: SHH 0x10f35df0 ?OnHeapSwitch@?$TArray@UStreamingGroup@TStreamManager@@@@UAEXXZ
// STUB: SHH 0x10f35e30 ?OnHeapReset@?$TArray@UStreamingGroup@TStreamManager@@@@UAEXXZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// STUB: SHH 0x10f35f00 ?Add@?$TArray@UStreamingGroup@TStreamManager@@@@QAEHABUStreamingGroup@TStreamManager@@@Z // Open. The shared array insertion has a different placement-copy expansion.
// FUNCTION: SHH 0x10f36090 ??0?$TArray@UStreamingSector@TStreamManager@@@@QAE@XZ
// STUB: SHH 0x10f36110 ??1?$TArray@UStreamingSector@TStreamManager@@@@UAE@XZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// STUB: SHH 0x10f36220 ?Reset@?$TArray@UStreamingSector@TStreamManager@@@@QAEXXZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// FUNCTION: SHH 0x10f362f0 ?OnHeapSwitch@?$TArray@UStreamingSector@TStreamManager@@@@UAEXXZ
// STUB: SHH 0x10f36330 ?OnHeapReset@?$TArray@UStreamingSector@TStreamManager@@@@UAEXXZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// STUB: SHH 0x10f36410 ?Add@?$TArray@UStreamingSector@TStreamManager@@@@QAEHABUStreamingSector@TStreamManager@@@Z // Open. The shared array insertion has a different placement-copy expansion.
// FUNCTION: SHH 0x10f36570 ??0?$TArray@UStreamingCallback@TStreamManager@@@@QAE@XZ
// STUB: SHH 0x10f365f0 ??1?$TArray@UStreamingCallback@TStreamManager@@@@UAE@XZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// STUB: SHH 0x10f36700 ?Reset@?$TArray@UStreamingCallback@TStreamManager@@@@QAEXXZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// FUNCTION: SHH 0x10f367d0 ?OnHeapSwitch@?$TArray@UStreamingCallback@TStreamManager@@@@UAEXXZ
// STUB: SHH 0x10f36810 ?OnHeapReset@?$TArray@UStreamingCallback@TStreamManager@@@@UAEXXZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// STUB: SHH 0x10f368f0 ?Add@?$TArray@UStreamingCallback@TStreamManager@@@@QAEHABUStreamingCallback@TStreamManager@@@Z // Open. The shared array insertion has a different placement-copy expansion.
// STUB: SHH 0x10f36a50 ?Reset@?$TArray@PAUTResource_Base@@@@QAEXXZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// FUNCTION: SHH 0x10f36b00 ??0?$TArray@UStreamingResourceCatalog@TStreamManager@@@@QAE@XZ
// STUB: SHH 0x10f36b80 ??1?$TArray@UStreamingResourceCatalog@TStreamManager@@@@UAE@XZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// STUB: SHH 0x10f36c90 ?Reset@?$TArray@UStreamingResourceCatalog@TStreamManager@@@@QAEXXZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// FUNCTION: SHH 0x10f36d60 ?OnHeapSwitch@?$TArray@UStreamingResourceCatalog@TStreamManager@@@@UAEXXZ
// STUB: SHH 0x10f36da0 ?OnHeapReset@?$TArray@UStreamingResourceCatalog@TStreamManager@@@@UAEXXZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// FUNCTION: SHH 0x10f36e80 ?SetLength@?$TArray@UStreamingResourceCatalog@TStreamManager@@@@QAEXHABUStreamingResourceCatalog@TStreamManager@@@Z
// FUNCTION: SHH 0x10f36f90 ??0?$TArray@UStreamingInstanceData@TStreamManager@@@@QAE@XZ
// STUB: SHH 0x10f37010 ??1?$TArray@UStreamingInstanceData@TStreamManager@@@@UAE@XZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// STUB: SHH 0x10f37120 ?Reset@?$TArray@UStreamingInstanceData@TStreamManager@@@@QAEXXZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// FUNCTION: SHH 0x10f371f0 ?OnHeapSwitch@?$TArray@UStreamingInstanceData@TStreamManager@@@@UAEXXZ
// STUB: SHH 0x10f37230 ?OnHeapReset@?$TArray@UStreamingInstanceData@TStreamManager@@@@UAEXXZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// STUB: SHH 0x10f37310 ?Add@?$TArray@UStreamingInstanceData@TStreamManager@@@@QAEHABUStreamingInstanceData@TStreamManager@@@Z // Open. The shared array insertion has a different placement-copy expansion.
// STUB: SHH 0x10f37460 ?Remove@?$TArray@UStreamingInstanceData@TStreamManager@@@@QAE_NH@Z // Open. The shared array Remove uses a different bounds and erase sequence.
// STUB: SHH 0x10f37530 ??1?$TArray@UTDuplicateResource@@@@UAE@XZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// FUNCTION: SHH 0x10f37630 ?OnHeapSwitch@?$TArray@UTDuplicateResource@@@@UAEXXZ
// STUB: SHH 0x10f37670 ?OnHeapReset@?$TArray@UTDuplicateResource@@@@UAEXXZ // Open. The shared array destruction and heap-reset code uses different element-destruction temporaries.
// STUB: SHH 0x10f37740 ?Add@?$TArray@UTDuplicateResource@@@@QAEHABUTDuplicateResource@@@Z // Open. The shared array insertion has a different placement-copy expansion.
// STUB: SHH 0x10f37900 ?Add@?$TArray@UStreamingStatusAttributes@@@@QAEHABUStreamingStatusAttributes@@@Z // Open. The shared array insertion has a different placement-copy expansion.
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
// STUB: SHH 0x10f39310 ?SetAllocLength@?$TArray@UStreamingBucket@TStreamManager@@@@QAEXH@Z // Open. The shared array allocation and move path uses a different buffer lifetime.
// STUB: SHH 0x10f394e0 ?Allocate@?$TArray@UStreamingBucket@TStreamManager@@@@CAPAUStreamingBucket@TStreamManager@@H@Z // Open. The shared array allocator emits a shorter allocation expression and uses a different argument temporary.
// STUB: SHH 0x10f39530 ?SetAllocLength@?$TArray@UStreamingGroup@TStreamManager@@@@QAEXH@Z // Open. The shared array allocation and move path uses a different buffer lifetime.
// STUB: SHH 0x10f39700 ?Allocate@?$TArray@UStreamingGroup@TStreamManager@@@@CAPAUStreamingGroup@TStreamManager@@H@Z // Open. The shared array allocator emits a shorter allocation expression and uses a different argument temporary.
// STUB: SHH 0x10f39750 ?SetAllocLength@?$TArray@UStreamingSector@TStreamManager@@@@QAEXH@Z // Open. The shared array allocation and move path uses a different buffer lifetime.
// STUB: SHH 0x10f39980 ?Allocate@?$TArray@UStreamingSector@TStreamManager@@@@CAPAUStreamingSector@TStreamManager@@H@Z // Open. The shared array allocator emits a shorter allocation expression and uses a different argument temporary.
// STUB: SHH 0x10f399d0 ?SetAllocLength@?$TArray@UStreamingCallback@TStreamManager@@@@QAEXH@Z // Open. The shared array allocation and move path uses a different buffer lifetime.
// STUB: SHH 0x10f39c00 ?Allocate@?$TArray@UStreamingCallback@TStreamManager@@@@CAPAUStreamingCallback@TStreamManager@@H@Z // Open. The shared array allocator emits a shorter allocation expression and uses a different argument temporary.
// STUB: SHH 0x10f39c50 ?SetAllocLength@?$TArray@UStreamingResourceCatalog@TStreamManager@@@@QAEXH@Z // Open. The shared array allocation and move path uses a different buffer lifetime.
// STUB: SHH 0x10f39e80 ?SetAllocLength@?$TArray@UStreamingInstanceData@TStreamManager@@@@QAEXH@Z // Open. The shared array allocation and move path uses a different buffer lifetime.
// STUB: SHH 0x10f3a0b0 ?Allocate@?$TArray@UStreamingInstanceData@TStreamManager@@@@CAPAUStreamingInstanceData@TStreamManager@@H@Z // Open. The shared array allocator emits a shorter allocation expression and uses a different argument temporary.
// STUB: SHH 0x10f3a100 ?SetAllocLength@?$TArray@UTDuplicateResource@@@@QAEXH@Z // Open. The shared array allocation and move path uses a different buffer lifetime.
// STUB: SHH 0x10f3a2e0 ?Allocate@?$TArray@UTDuplicateResource@@@@CAPAUTDuplicateResource@@H@Z // Open. The shared array allocator emits a shorter allocation expression and uses a different argument temporary.
// STUB: SHH 0x10f3a330 ?SetAllocLength@?$TArray@UStreamingStatusAttributes@@@@QAEXH@Z // Open. The shared array allocation and move path uses a different buffer lifetime.
// STUB: SHH 0x10f3a510 ?Allocate@?$TArray@UStreamingStatusAttributes@@@@CAPAUStreamingStatusAttributes@@H@Z // Open. The shared array allocator emits a shorter allocation expression and uses a different argument temporary.
// FUNCTION: SHH 0x10f3a560 ??$Move@PAUStreamingBucket@TStreamManager@@PAU12@@opt@@YAXPAUStreamingBucket@TStreamManager@@00@Z
// FUNCTION: SHH 0x10f3a610 ?Erase@?$TArray@UStreamingGroup@TStreamManager@@@@QAEXPAUStreamingGroup@TStreamManager@@0@Z
// FUNCTION: SHH 0x10f3a700 ??$Move@PAUStreamingGroup@TStreamManager@@PAU12@@opt@@YAXPAUStreamingGroup@TStreamManager@@00@Z
// FUNCTION: SHH 0x10f3a7b0 ?Erase@?$TArray@UStreamingSector@TStreamManager@@@@QAEXPAUStreamingSector@TStreamManager@@0@Z
// FUNCTION: SHH 0x10f3a8b0 ?Erase@?$TArray@UStreamingCallback@TStreamManager@@@@QAEXPAUStreamingCallback@TStreamManager@@0@Z
// STUB: SHH 0x10f3a9b0 ?Allocate@?$TArray@UStreamingResourceCatalog@TStreamManager@@@@CAPAUStreamingResourceCatalog@TStreamManager@@H@Z // Open. The shared array allocator emits a shorter allocation expression and uses a different argument temporary.
// FUNCTION: SHH 0x10f3aa00 ?Erase@?$TArray@UTDuplicateResource@@@@QAEXPAUTDuplicateResource@@0@Z
// FUNCTION: SHH 0x10f3ab00 ??$Move@PAUTDuplicateResource@@PAU1@@opt@@YAXPAUTDuplicateResource@@00@Z
// FUNCTION: SHH 0x10f3abc0 ?Erase@?$TArray@UStreamingStatusAttributes@@@@QAEXPAUStreamingStatusAttributes@@0@Z
// FUNCTION: SHH 0x10f3ad70 ??$placement_new@UStreamingStatusAttributes@@U1@@@YAPAUStreamingStatusAttributes@@PAXABU0@@Z

// Template instances emitted by this object.
template TArray<TStreamManager::StreamingBucket>::TArray();
template TArray<TStreamManager::StreamingBucket>::~TArray();
template void TArray<TStreamManager::StreamingBucket>::Reset();
template void TArray<TStreamManager::StreamingBucket>::OnHeapSwitch();
template void TArray<TStreamManager::StreamingBucket>::OnHeapReset();
template int TArray<TStreamManager::StreamingBucket>::Add(const TStreamManager::StreamingBucket& value);
template bool TArray<TStreamManager::StreamingBucket>::Remove(int i);
template TArray<TStreamManager::StreamingGroup>::TArray();
template TArray<TStreamManager::StreamingGroup>::~TArray();
template void TArray<TStreamManager::StreamingGroup>::Reset();
template void TArray<TStreamManager::StreamingGroup>::OnHeapSwitch();
template void TArray<TStreamManager::StreamingGroup>::OnHeapReset();
template int TArray<TStreamManager::StreamingGroup>::Add(const TStreamManager::StreamingGroup& value);
template TArray<TStreamManager::StreamingSector>::TArray();
template TArray<TStreamManager::StreamingSector>::~TArray();
template void TArray<TStreamManager::StreamingSector>::Reset();
template void TArray<TStreamManager::StreamingSector>::OnHeapSwitch();
template void TArray<TStreamManager::StreamingSector>::OnHeapReset();
template int TArray<TStreamManager::StreamingSector>::Add(const TStreamManager::StreamingSector& value);
template TArray<TStreamManager::StreamingCallback>::TArray();
template TArray<TStreamManager::StreamingCallback>::~TArray();
template void TArray<TStreamManager::StreamingCallback>::Reset();
template void TArray<TStreamManager::StreamingCallback>::OnHeapSwitch();
template void TArray<TStreamManager::StreamingCallback>::OnHeapReset();
template int TArray<TStreamManager::StreamingCallback>::Add(const TStreamManager::StreamingCallback& value);
template void TArray<TResource_Base *>::Reset();
template TArray<TStreamManager::StreamingResourceCatalog>::TArray();
template TArray<TStreamManager::StreamingResourceCatalog>::~TArray();
template void TArray<TStreamManager::StreamingResourceCatalog>::Reset();
template void TArray<TStreamManager::StreamingResourceCatalog>::OnHeapSwitch();
template void TArray<TStreamManager::StreamingResourceCatalog>::OnHeapReset();
template void TArray<TStreamManager::StreamingResourceCatalog>::SetLength(int nElement, const TStreamManager::StreamingResourceCatalog& value);
template TArray<TStreamManager::StreamingInstanceData>::TArray();
template TArray<TStreamManager::StreamingInstanceData>::~TArray();
template void TArray<TStreamManager::StreamingInstanceData>::Reset();
template void TArray<TStreamManager::StreamingInstanceData>::OnHeapSwitch();
template void TArray<TStreamManager::StreamingInstanceData>::OnHeapReset();
template int TArray<TStreamManager::StreamingInstanceData>::Add(const TStreamManager::StreamingInstanceData& value);
template bool TArray<TStreamManager::StreamingInstanceData>::Remove(int i);
template TArray<TDuplicateResource>::~TArray();
template void TArray<TDuplicateResource>::OnHeapSwitch();
template void TArray<TDuplicateResource>::OnHeapReset();
template int TArray<TDuplicateResource>::Add(const TDuplicateResource& value);
template int TArray<StreamingStatusAttributes>::Add(const StreamingStatusAttributes& value);
template TStreamManager::StreamingBucket& TArray<TStreamManager::StreamingBucket>::At(int _idx);
template void TArray<TStreamManager::StreamingBucket>::Erase(TStreamManager::StreamingBucket* first, TStreamManager::StreamingBucket* last);
template void TArray<TStreamManager::StreamingBucket>::Expand(int newCount);
template void TArray<TStreamManager::StreamingBucket>::MoveToNewBuffer();
template void opt::Destroy<TStreamManager::StreamingBucket *>(TStreamManager::StreamingBucket* first, TStreamManager::StreamingBucket* last);
template TStreamManager::StreamingGroup& TArray<TStreamManager::StreamingGroup>::At(int _idx);
template void TArray<TStreamManager::StreamingGroup>::Expand(int newCount);
template void TArray<TStreamManager::StreamingGroup>::MoveToNewBuffer();
template void opt::Destroy<TStreamManager::StreamingGroup *>(TStreamManager::StreamingGroup* first, TStreamManager::StreamingGroup* last);
template TStreamManager::StreamingSector& TArray<TStreamManager::StreamingSector>::At(int _idx);
template void TArray<TStreamManager::StreamingSector>::Expand(int newCount);
template void TArray<TStreamManager::StreamingSector>::MoveToNewBuffer();
template TStreamManager::StreamingCallback& TArray<TStreamManager::StreamingCallback>::At(int _idx);
template void TArray<TStreamManager::StreamingCallback>::Expand(int newCount);
template void TArray<TStreamManager::StreamingCallback>::MoveToNewBuffer();
template TStreamManager::StreamingResourceCatalog& TArray<TStreamManager::StreamingResourceCatalog>::At(int _idx);
template void TArray<TStreamManager::StreamingResourceCatalog>::Erase(TStreamManager::StreamingResourceCatalog* first, TStreamManager::StreamingResourceCatalog* last);
template void TArray<TStreamManager::StreamingResourceCatalog>::Expand(int newCount);
template TStreamManager::StreamingInstanceData& TArray<TStreamManager::StreamingInstanceData>::At(int _idx);
template void TArray<TStreamManager::StreamingInstanceData>::Erase(TStreamManager::StreamingInstanceData* first, TStreamManager::StreamingInstanceData* last);
template void TArray<TStreamManager::StreamingInstanceData>::Expand(int newCount);
template void TArray<TStreamManager::StreamingInstanceData>::MoveToNewBuffer();
template TDuplicateResource& TArray<TDuplicateResource>::At(int _idx);
template void TArray<TDuplicateResource>::Expand(int newCount);
template void TArray<TDuplicateResource>::MoveToNewBuffer();
template void opt::Destroy<TDuplicateResource *>(TDuplicateResource* first, TDuplicateResource* last);
template void TArray<StreamingStatusAttributes>::Expand(int newCount);
template void TArray<StreamingStatusAttributes>::MoveToNewBuffer();
template void TArray<TStreamManager::StreamingBucket>::SetAllocLength(int nElement);
template TStreamManager::StreamingBucket* TArray<TStreamManager::StreamingBucket>::Allocate(int numElements);
template void TArray<TStreamManager::StreamingGroup>::SetAllocLength(int nElement);
template TStreamManager::StreamingGroup* TArray<TStreamManager::StreamingGroup>::Allocate(int numElements);
template void TArray<TStreamManager::StreamingSector>::SetAllocLength(int nElement);
template TStreamManager::StreamingSector* TArray<TStreamManager::StreamingSector>::Allocate(int numElements);
template void TArray<TStreamManager::StreamingCallback>::SetAllocLength(int nElement);
template TStreamManager::StreamingCallback* TArray<TStreamManager::StreamingCallback>::Allocate(int numElements);
template void TArray<TStreamManager::StreamingResourceCatalog>::SetAllocLength(int nElement);
template void TArray<TStreamManager::StreamingInstanceData>::SetAllocLength(int nElement);
template TStreamManager::StreamingInstanceData* TArray<TStreamManager::StreamingInstanceData>::Allocate(int numElements);
template void TArray<TDuplicateResource>::SetAllocLength(int nElement);
template TDuplicateResource* TArray<TDuplicateResource>::Allocate(int numElements);
template void TArray<StreamingStatusAttributes>::SetAllocLength(int nElement);
template StreamingStatusAttributes* TArray<StreamingStatusAttributes>::Allocate(int numElements);
template void opt::Move<TStreamManager::StreamingBucket *,TStreamManager::StreamingBucket *>(TStreamManager::StreamingBucket* first, TStreamManager::StreamingBucket* last, TStreamManager::StreamingBucket* where);
template void TArray<TStreamManager::StreamingGroup>::Erase(TStreamManager::StreamingGroup* first, TStreamManager::StreamingGroup* last);
template void opt::Move<TStreamManager::StreamingGroup *,TStreamManager::StreamingGroup *>(TStreamManager::StreamingGroup* first, TStreamManager::StreamingGroup* last, TStreamManager::StreamingGroup* where);
template void TArray<TStreamManager::StreamingSector>::Erase(TStreamManager::StreamingSector* first, TStreamManager::StreamingSector* last);
template void TArray<TStreamManager::StreamingCallback>::Erase(TStreamManager::StreamingCallback* first, TStreamManager::StreamingCallback* last);
template TStreamManager::StreamingResourceCatalog* TArray<TStreamManager::StreamingResourceCatalog>::Allocate(int numElements);
template void TArray<TDuplicateResource>::Erase(TDuplicateResource* first, TDuplicateResource* last);
template void opt::Move<TDuplicateResource *,TDuplicateResource *>(TDuplicateResource* first, TDuplicateResource* last, TDuplicateResource* where);
template void TArray<StreamingStatusAttributes>::Erase(StreamingStatusAttributes* first, StreamingStatusAttributes* last);
template StreamingStatusAttributes* placement_new<StreamingStatusAttributes,StreamingStatusAttributes>(void* where, const StreamingStatusAttributes& a1);

template int TArray<int>::Pop();
