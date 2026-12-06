// StdGlobalStream.h -- stream groups, memory buckets and asynchronous resource loading.
#ifndef STDGLOBALSTREAM_H
#define STDGLOBALSTREAM_H

#include "StdGlobalResource.h"
#include "../Standard/StdIDString.hpp"
#include "../Standard/StdColor.h"
#include "../Standard/StdCriticalSection.h"
#include "../Standard/StdFileRequest.h"

struct TTrivialMemoryPool;
struct TStreamManagerThreadStart;
struct TThread;
struct StreamingStatusAttributes
{
	TRGBA color;
	float percent;
};
enum { GlobalStreamingGroup = -1, InvalidStreamingBucket = -1 };
extern int s_cancelFrames;
extern int StreamingLogEntryIndex;
extern int s_tickFrame;

enum TStreamGroupState
{
	STREAM_INMEMORY = 0,
	STREAM_LOADING = 1,
	STREAM_TRIGGERED = 2,
	STREAM_UNLOADED = 3,
	STREAM_UNLOAD = 4,
	STREAM_NOTHING = 5,
}; // sizeof 0x4

enum TStreamingCallbackType
{
	StreamingCallbackTypeDeactivate = 0,
	StreamingCallbackTypeUnload = 1,
	StreamingCallbackTypeLoad = 2,
	StreamingCallbackTypeActivate = 3,
	NumStreamingCallbackTypes = 4,
}; // sizeof 0x4

struct TStreamManager
{
	// vfptr /* +0x000 */, 1-slot vtable
	virtual ~TStreamManager();
	void Tick(float& elapse, unsigned int& flags);
	void ForceShutDownImmediate();
	void RegisterStreamingCallback(void (*callback)(int, void*), void* pData); // stdglobalstream.cpp:736
	signed char GetStreamGroupIndexFromGroupName(TIDString); // stdglobalstream.cpp:757
	void LoadStreamGroup(int GroupIndex); // stdglobalstream.cpp:3558

	enum eAssetReportType
	{
		AssetReportComplete = 0,
		AssetReportName = 1,
	}; // sizeof 0x4
	enum eStreamingResourceState
	{
		StreamingStateIdle = 0,
		StreamingStateDeactivateGroup = 1,
		StreamingStateWait = 2,
		StreamingStateResetGroup = 3,
		StreamingStateResourceOpen = 4,
		StreamingStateResourceSeek = 5,
		StreamingStateResourceRead = 6,
		StreamingStateResourceSerialize = 7,
		StreamingStateActivateGroup = 8,
		StreamingStateGroupActivated = 9,
	}; // sizeof 0x4
	struct TStreamingTransactionTrail
	{
		TResource_Base* resource; /* +0x000 */
		TStreamManager::eStreamingResourceState state; /* +0x004 */
		int group; /* +0x008 */
		TStreamGroupState groupState; /* +0x00C */
		int cancelFrames; /* +0x010 */
		int waitFrames; /* +0x014 */
		int tickFrame; /* +0x018 */
		bool bAsyncPending; /* +0x01C */
	}; // sizeof 0x20
	struct StreamingAssetPerformance
	{
		float totalTime; /* +0x000 */
		float totalBytes; /* +0x004 */
		unsigned int numResources; /* +0x008 */
		unsigned int numSerializeOps; /* +0x00C */
	}; // sizeof 0x10
	struct StreamingGroupPerformance
	{
		unsigned __int64 timeMark; /* +0x000 */
		unsigned int bytesLoaded; /* +0x008 */
		float loadTime; /* +0x00C */
		float syncTime; /* +0x010 */
		float fakeLoadTime; /* +0x014 */
		TStreamManager::StreamingAssetPerformance assetStats[5]; /* +0x018 */
	}; // sizeof 0x68
	struct StreamingInstanceData
	{
		TResource_Base* pMaster; /* +0x000 */
		void* pInstance; /* +0x004 */
		void* pData; /* +0x008 */
		void (*pLoad)(TResource_Base*, void*, void*); /* +0x00C */
		void (*pActivate)(TResource_Base*, void*, void*); /* +0x010 */
		void (*pDeactivate)(TResource_Base*, void*, void*); /* +0x014 */
		void (*pUnload)(TResource_Base*, void*, void*); /* +0x018 */
	}; // sizeof 0x1C
	struct StreamingResourceCatalog
	{
		int groupOffset; /* +0x000 */
		int groupCount; /* +0x004 */
	}; // sizeof 0x8
	struct StreamingCallback
	{
		void (*pFunc)(int, void*); /* +0x000 */
		void* pData; /* +0x004 */
	}; // sizeof 0x8
	struct StreamingSector
	{
		const char* name; /* +0x000 */
		int groupIndex; /* +0x004 */
	}; // sizeof 0x8
	struct StreamingGroup
	{
		TIDString name; /* +0x000 */
		int bucketIndex; /* +0x00C */
		float totalAssetSize; /* +0x010 */
		float estimatedSize; /* +0x014 */
		float bandwidth; /* +0x018 */
		unsigned int flags; /* +0x01C */
		volatile TStreamGroupState status; // volatile: X360 PDB streaming state member.
		void* pDummyTexture; /* +0x024 */
	}; // sizeof 0x28
	struct StreamingBucket
	{
		TIDString name; /* +0x000 */
		float size; /* +0x00C */
		TTrivialMemoryPool* pBuffer; /* +0x010 */
		int occupyingGroupIndex; /* +0x014 */
		TMemoryGroup category; /* +0x018 */
	}; // sizeof 0x1C
	struct TStreamingJob
	{
		TIDString jobID; /* +0x000 */
		void (*pExecCallback)(const TIDString&, void*); /* +0x00C */
		void (*pSyncCallback)(const TIDString&, void*); /* +0x010 */
		void* pUserData; /* +0x014 */
		TStreamManager::TStreamingJob* pNext; /* +0x018 */
		TStreamingJob() { Reset(); } // stdglobalstream.h:229
		void Reset() { pExecCallback = NULL; pSyncCallback = NULL; pNext = NULL; pUserData = NULL; } // stdglobalstream.h:232
	}; // sizeof 0x1C
private:
	TArray<TStreamManager::StreamingBucket> m_Buckets; /* +0x008 */
	TArray<TStreamManager::StreamingGroup> m_Groups; /* +0x028 */
	TArray<TStreamManager::StreamingSector> m_Sectors; /* +0x048 */
	TArray<TStreamManager::StreamingCallback> m_Callbacks; /* +0x068 */
	TArray<TResource_Base *> m_StreamingResources; /* +0x088 */
	TArray<TStreamManager::StreamingResourceCatalog> m_StreamingResourceCatalog; /* +0x0A8 */
	TArray<TStreamManager::StreamingInstanceData> m_StreamingInstanceData; /* +0x0C8 */
	TArray<TString> m_validationWarnings; /* +0x0E8 */
	bool m_bStreamingEnabled; /* +0x108 */
	bool m_bEmulateStreaming; /* +0x109 */
	bool m_bPackModeEnabled; /* +0x10A */
	volatile bool m_bInitialLoadPhase; // volatile: X360 PDB streaming state member.
	volatile bool m_bAllowGroupActivation; // volatile: X360 PDB streaming state member.
	bool m_bStreamLogEnabled; /* +0x10D */
	bool m_bLoadingThumbnails; /* +0x10E */
	int m_SavedSetting; /* +0x110 */
	int m_TotalSizeOfAssets; /* +0x114 */
	volatile int m_CurrentStreamingGroup; // volatile: X360 PDB streaming state member.
	volatile int m_PreviousOccupantGroup; // volatile: X360 PDB streaming state member.
	int m_waitFrames; /* +0x120 */
	TStreamManager::StreamingGroupPerformance m_performance; /* +0x128 */
	unsigned char* m_pTempStreamBuffer; /* +0x190 */
	void* m_pDummyStreamTexture; /* +0x194 */
	TFileName m_PakFilename; /* +0x198 */
	const TStdFileHandle* m_AsyncFile; /* +0x1D8 */
	TResource_Base* m_pStreamingResource; /* +0x1DC */
	TStreamManager::eStreamingResourceState m_StreamingResourceState; /* +0x1E0 */
	StdFileAsyncCallbackResults m_AsyncStreamingResult; /* +0x1E4 */
	TConstraintBuffer m_TempStreamBufferProperties; /* +0x1F0 */
	TStreamManagerThreadStart* m_pStreamMgrThreadStart; /* +0x20C */
	TThread* m_pStreamMgrThread; /* +0x210 */
	TArray<int> m_dQueuedGroupsForActivation; /* +0x214 */
	int m_aDeferredCallbackQueue[8]; /* +0x234 */
	int m_iDeferredCallbackQueuePos; /* +0x254 */
	TStreamManager::TStreamingJob* m_pFinalizeStreamJob; /* +0x258 */
	TStreamManager::TStreamingJob* m_pStreamJobHead; /* +0x25C */
	TStreamManager::TStreamingJob* m_pStreamJobTail; /* +0x260 */
	TStreamManager::TStreamingJob* m_pStreamJobFreeList; /* +0x264 */
	TCriticalSection m_streamJobListCritSec; /* +0x268 */
	TString m_currentExternalJobName; /* +0x2A8 */
	static TStreamManager::TStreamingTransactionTrail StreamingTransactions[64];
	void*(*m_LoadCallback[45])(TArchive&, int, const TFileName&, void*); /* +0x2AC */
	void (*m_UnloadCallback[45])(void*); /* +0x360 */
	void (*m_InitCallback[45])(void*); /* +0x414 */
	TTrivialMemoryPool* AllocateStreamingBuffer(TIDString, int, float, unsigned int&, TMemoryGroup); // stdglobalstream.cpp:352
	void SortStreamingResources(TArray<TResource_Base *>& Resources); // stdglobalstream.cpp:1751
	void CatalogStreamingResources(TArray<TResource_Base *>& Resources, TArray<TStreamManager::StreamingResourceCatalog>& Catalog); // stdglobalstream.cpp:1781
	void ProcessStreamingState(); // stdglobalstream.cpp:3190
	void ProcessStreamingStateResourceOpen(TStreamManager::StreamingGroup& group); // stdglobalstream.cpp:2594
	void ProcessStreamingStateResourceSeek(TStreamManager::StreamingGroup& group); // stdglobalstream.cpp:2736
	void ProcessStreamingStateResourceSerialize(TStreamManager::StreamingGroup& group); // stdglobalstream.cpp:2823
	int GetNextStreamGroup(); // stdglobalstream.cpp:2220
	void ProcessPendingGroupList(bool bCheckCancellationOnly); // stdglobalstream.cpp:3605
	void RemoveGroupCallback(TResource_Base* pResource, void* pAppData); // stdglobalstream.cpp:2111
	void ResetGroupCallback(TResource_Base* pResource, void* pAppData); // stdglobalstream.cpp:2168
	void NotifyInstances(TResource_Base* pResource, TStreamingCallbackType type); // stdglobalstream.cpp:2021
	void InitGroupThumbnailsCallback(TResource_Base*, void*);
	void TallyAssetSizesCallback(TResource_Base* pResource, void* pAppData); // stdglobalstream.cpp:1995
	void GetNextAssetInGroupCallback(TResource_Base* pResource, void* pAppData); // stdglobalstream.cpp:2186
	void CompleteShutDown(); // stdglobalstream.cpp:967
	void CleanupExternalJobs(); // stdglobalstream.cpp:325
	void SetCurrentStreamGroup(int nGroup); // stdglobalstream.cpp:672
	int GetCurrentStreamGroup(); // stdglobalstream.cpp:665
	void FreeStreamBuckets(); // stdglobalstream.cpp:997
	bool StateIsStreamThreadManaged(TStreamManager::eStreamingResourceState eState); // stdglobalstream.cpp:204
	enum eShutDownState
	{
		SD_Idle = 0,
		SD_ForceUnloadStreamGroups = 1,
		SD_UnloadingStreamGroups = 2,
		SD_EndingThread = 3,
		SD_Complete = 4,
	}; // sizeof 0x4
	volatile TStreamManager::eShutDownState m_ShutDownState; // volatile: X360 PDB streaming state member.
	enum ShutdownFlags
	{
		SDFLAG_None = 0,
		SDFLAG_MainThreadReady = 1,
		SDFLAG_StreamThreadReady = 2,
		SDFLAG_ReadyForShutdown = -1,
	}; // sizeof 0x4
	volatile unsigned int m_ShutDownFlags; // volatile: X360 PDB streaming state member.
public:
	TStreamManager(); // stdglobalstream.cpp:1021
	void Update(float& elapsedTime, unsigned int& flags); // stdglobalstream.cpp:2304
	void ShutDown();
	void StreamingLog(TString); // stdglobalstream.cpp:182
	void Init(); // stdglobalstream.cpp:220
	void ReInit(); // stdglobalstream.cpp:297
	void BeginShutDown(); // stdglobalstream.cpp:950
	bool IsShutdownComplete() { return m_ShutDownState == SD_Complete; } // stdglobalstream.h:356
	bool IsBusy() const;
	signed char RegisterStreamBucket(TIDString, float, TMemoryGroup); // stdglobalstream.cpp:442
	signed char RegisterStreamGroup(TIDString, TIDString, unsigned int); // stdglobalstream.cpp:545
	void RegisterStreamSector(const char* sectorName, TIDString); // stdglobalstream.cpp:801
	void RegisterStreamingResource(TResource_Base* pRes); // stdglobalstream.cpp:836
	void RegisterLoadCallback(void*(*callback)(TArchive&, int, const TFileName&, void*), RESOURCETYPE type); // stdglobalstream.cpp:846
	void RegisterPreUnloadCallback(void (*)(void*), RESOURCETYPE);
	void RegisterUnloadCallback(void (*callback)(void*), RESOURCETYPE type); // stdglobalstream.cpp:853
	void RegisterInitCallback(void (*callback)(void*), RESOURCETYPE type); // stdglobalstream.cpp:860
	void RegisterInstanceCallback(TResource_Base* pMaster, void* pThis, void* pData, void (*pCallbackLoad)(TResource_Base*, void*, void*), void (*pCallbackActivate)(TResource_Base*, void*, void*), void (*pCallbackDeactivate)(TResource_Base*, void*, void*), void (*pCallbackUnload)(TResource_Base*, void*, void*)); // stdglobalstream.cpp:874
	void RemoveInstanceCallback(TResource_Base* pMaster, void* pThis); // stdglobalstream.cpp:913
	void RemoveInstanceCallbacks(void* pInstance); // stdglobalstream.cpp:933
	void AddExternalJob(TIDString& jobID, void (*pExecCallback)(const TIDString&, void*), void (*pSyncCallback)(const TIDString&, void*), void* pUserData); // stdglobalstream.cpp:400
	signed char GetStreamGroupIndexFromSectorName(const char* pSectorName); // stdglobalstream.cpp:776
	TStreamGroupState QueryStreamGroupStatus(int groupIndex, float* pLoadTime); // stdglobalstream.cpp:3493
	void AddSizeToStreamGroup(int GroupIndex, unsigned int Size); // stdglobalstream.cpp:3508
	void GetGroupOffsetAndCount(int group, int& Index, int& Count); // stdglobalstream.cpp:1678
	float GetStreamGroupSizeFromIndex(int IdGroup); // stdglobalstream.cpp:640
	TStreamGroupState GetStreamGroupStateByIndex(int groupIndex); // stdglobalstream.cpp:649
	float GetStreamGroupEstimatedSizeFromIndex(int IdGroup); // stdglobalstream.cpp:656
	TResource_Base* GetStreamingResourceByIndex(int resourceIndex); // stdglobalstream.cpp:729
	TTrivialMemoryPool* GetStreamBucketFromGroup(int IdGroup); // stdglobalstream.cpp:507
	int GetStreamBucketIndexFromGroupIndex(int IdGroup); // stdglobalstream.cpp:521
	float GetStreamBucketSizeFromIndex(int IdBucket); // stdglobalstream.cpp:529
	const char* GetStreamBucketNameFromIndex(int IdBucket); // stdglobalstream.cpp:537
	const char* GetStreamGroupNameFromIndex(int IdGroup); // stdglobalstream.cpp:680
	void LoadAndWaitForStreamGroup(int GroupIndex); // stdglobalstream.cpp:3760
	void WaitForStreamGroup(int GroupIndex); // stdglobalstream.cpp:3747
	bool IsStreamGroupLoaded(int groupIndex); // stdglobalstream.cpp:3768
	bool IsStreamGroupReadyForActivation(int groupIndex); // stdglobalstream.cpp:3787
	bool IsStreamGroupLargest(int groupIndex); // stdglobalstream.cpp:3812
	void UnloadStreamGroup(int GroupIndex); // stdglobalstream.cpp:3535
	bool IsStreamGroupUnloaded(int groupIndex); // stdglobalstream.cpp:3521
	bool GroupIsInitiallyLoaded(int groupIndex); // stdglobalstream.cpp:1523
	void SetStreamGroupDummyTexture(int groupIndex, void* pDummyTexture); // stdglobalstream.cpp:689
	void* GetStreamGroupDummyTexture(int groupIndex); // stdglobalstream.cpp:708
	bool StreamManagerThreadShouldExit(); // stdglobalstream.cpp:2479
	void SynchronizeWithRender(); // stdglobalstream.cpp:1108
	void Start(); // stdglobalstream.cpp:1980
	bool ValidateStreamingScheme(); // stdglobalstream.cpp:1394
	void EnableStreaming(bool bEnable, bool bEmulate, bool bFromPak, bool bLogEnabled); // stdglobalstream.cpp:1530
	void SetMap(const char* szMapName); // stdglobalstream.cpp:1597
	void QueryStreamInfo(int bucketFocusIndex, bool bExpandAll, TArray<TString>& dString, TArray<StreamingStatusAttributes>& dAttributes, TArray<TString>& dWarningStrings); // stdglobalstream.cpp:3825
	void InitStreamGroups(); // stdglobalstream.cpp:1919
	int GetNumStreamGroups(); // stdglobalstream.cpp:1718
	int GetNumStreamBuckets(); // stdglobalstream.cpp:1725
	int GetBucketAllocationsForCategory(TMemoryGroup category); // stdglobalstream.cpp:1732
	int GetTotalStreamGroupAssetSizes(); // stdglobalstream.cpp:1695
	int GetAutoDownResSetting(int setting); // stdglobalstream.cpp:1605
	void UpdatePlayerSegment(); // stdglobalstream.cpp:4182
	void Segment_SkipDebugDelay(); // stdglobalstream.cpp:4201
	void BeginInitialLoadPhase() { m_bInitialLoadPhase = true; } // stdglobalstream.h:426
	void EndInitialLoadPhase() { m_bInitialLoadPhase = false; } // stdglobalstream.h:427
	bool IsInInitialLoadPhase() const { return m_bInitialLoadPhase; } // stdglobalstream.h:428
	void SetAllowGroupActivation(bool bAllowed) { m_bAllowGroupActivation = bAllowed; } // stdglobalstream.h:429
	bool AllowDataDeletion(void* pData); // stdglobalstream.cpp:4219
protected:
	static TSynchronizationEvent* s_pIOSyncEvent;
	static TSynchronizationEvent* s_pStreamThreadSignal;
	static volatile bool s_bStreamThreadBusy; // volatile: X360 PDB streaming state member.
	static volatile bool s_bDestroyThread; // volatile: X360 PDB streaming state member.
	static unsigned long StreamManagerThread(void* pData); // stdglobalstream.cpp:2533
public:
	static void SetIOSynchronizationEvent(); // stdglobalstream.h:452
	static void ResetIOSynchronizationEvent(); // stdglobalstream.h:453
	void* GetDummyStreamTexture() const { return m_pDummyStreamTexture; }
}; // sizeof 0x4D0 on PC

#endif
