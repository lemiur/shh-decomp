// StdGlobalResource.h -- the resource manager and the handles to its entries.
#ifndef STDGLOBALRESOURCE_H
#define STDGLOBALRESOURCE_H

#include "../Standard/StdFileName.h"
#include "../Standard/StdIDString.hpp"
#include "../Standard/StdDynArray.h"
#include "StdHash.h"
#include "../Standard/StdCriticalSection.h"
#include "../Standard/StdSimple.h"
#include "../Standard/StdAssert.h"
template <class T> struct TResource;
enum RESOURCETYPE {
	RESOURCETYPE_RENDERSCENE = 0,
	RESOURCETYPE_SECTOR = 1,
	RESOURCETYPE_MODEL = 2,
	RESOURCETYPE_MATERIAL = 3,
	RESOURCETYPE_TEXTURE = 4,
	RESOURCETYPE_GIN = 5,
	RESOURCETYPE_PINTEXT = 6,
	RESOURCETYPE_WAVEBANK = 7,
	RESOURCETYPE_SOUNDBANK = 8,
	RESOURCETYPE_CSVFILE = 9,
	RESOURCETYPE_BONEANIM = 10,
	RESOURCETYPE_DIALOGUE = 11,
	RESOURCETYPE_STANDARDTEXT = 12,
	RESOURCETYPE_CINEMATIC = 13,
	RESOURCETYPE_CINEMATIC_DYNAMICLOAD = 14,
	RESOURCETYPE_STRINGTABLE = 15,
	RESOURCETYPE_PARTICLE_TEMPLATE = 16,
	RESOURCETYPE_PARTICLE_GROUP = 17,
	RESOURCETYPE_PARTICLE_MODULATORTABLES = 18,
	RESOURCETYPE_PHONEME_PACKFILE = 19,
	RESOURCETYPE_MESHFX_TEMPLATE = 20,
	RESOURCETYPE_XML = 21,
	RESOURCETYPE_GAT = 22,
	RESOURCETYPE_CAP = 23,
	RESOURCETYPE_FOOTSTEP_RULES = 24,
	RESOURCETYPE_XMLDATA = 25,
	RESOURCETYPE_LOCALTEXTTABLE = 26,
	RESOURCETYPE_PACKAGE = 27,
	RESOURCETYPE_SKELETON_MODEL = 28,
	RESOURCETYPE_SKELETON_ANIM = 29,
	RESOURCETYPE_HAVOK_COLLISION = 30,
	RESOURCETYPE_SLAYEDSCENE = 31,
	RESOURCETYPE_SOUNDXGS = 32,
	RESOURCETYPE_STREAMED_WAVEBANK = 33,
	RESOURCETYPE_HAVOK_DATA = 34,
	RESOURCETYPE_NAVMESH_DATA = 35,
	RESOURCETYPE_PAKLIST = 36,
	RESOURCETYPE_STRIPFX_TEMPLATE = 37,
	RESOURCETYPE_BINK_MOVIE = 38,
	RESOURCETYPE_OGG_VORBIS = 39,
	RESOURCETYPE_AUDIO_CONFIGURATION = 40,
	RESOURCETYPE_BINARY_XML = 41,
	RESOURCETYPE_BINARY_GAT = 42,
	RESOURCETYPE_BINARY_CAP = 43,
	RESOURCETYPE_BINARY_FOOTSTEP_RULES = 44,
	RESOURCETYPE_COUNT = 45,
}; // sizeof 0x4 // sizeof 0x4







// The buffer a raw-data resource holds (TResourceManager::_RawData_Load); the file image follows the header.
struct TRawResourceData
{
	int size;
	void* pBuffer;
};



enum ResourceFlags
{
	RESOURCEFLAG_PLATFORM_PC = 2, RESOURCEFLAG_IN_MEMORY = 6,
	RESOURCEFLAG_NO_DOWNRES = 0x10, RESOURCEFLAG_STREAMING = 0x20,
	RESOURCEFLAG_HAS_STREAMING_INSTANCES = 0x80, RESOURCEFLAG_GLOBALPAK = 0x100,
	RESOURCEFLAG_DISABLED = 0x400, RESOURCEFLAG_DEAD = 0x800,
	RESOURCEFLAG_SILENT = 0x1000,
	RESOURCEFLAG_ALREADY_DOWNRESSED = 0x4000,
	RESOURCEFLAG_UNLOCK_DURING_MAP_UNLOAD = 0x8000,
};

struct TResource_Base
{

	TResource_Base() : m_type(0), m_lockCount(0), m_streamGroup(-1), m_flags(0), m_pData(0), m_pStreamedData(0), m_origSize(0.0f), m_fileSize(0), m_pakFilePos(0), m_refinementCategory(0), m_hasBeenLoaded(false) // stdglobalresource.h:77
	{
		MemSet(m_untrackedBytes, 0, sizeof(m_untrackedBytes));
	}




	const TIDString& GetName() const { return m_filename; } // stdglobalresource.h:85
	unsigned short GetType() const { return m_type; } // stdglobalresource.h:86

	TFileName m_resourceManagerFilename; /* +0x000 */
	TIDString m_filename; /* +0x040 */
	unsigned short m_type; /* +0x04C */
	unsigned short m_lockCount; /* +0x04E */
	int m_streamGroup; /* +0x050 */
	unsigned int m_flags; /* +0x054 */
	void* m_pData; /* +0x058 */
	void* m_pStreamedData; /* +0x05C */
	float m_origSize; /* +0x060 */
	int m_fileSize; /* +0x064 */
	unsigned int m_pakFilePos; /* +0x068 */
	unsigned int m_unCompressedSize; /* +0x06C */
	unsigned short m_untrackedBytes[5]; /* +0x070 */
	int m_refinementCategory; /* +0x07C */
	bool m_hasBeenLoaded; /* +0x080 */
}; // sizeof 0x84

struct TArchiveReadFile;
struct TFileDependency
{
	TIDString m_strFileName;
	unsigned short m_iFileType;
	short m_iStreamGroup;
};
struct TTextReaderParams;
template <class T> struct TArray;
template <class T> struct TResource;

struct TString;
namespace PackageSystem { struct TAssetTree; }
struct TSlayEdStreamingCacheManager;
struct TSynchronizationEvent;
struct TStdFileHandle;
struct TTextReader;
struct TResourceDesc;
extern bool s_bUnloadingMap;
extern TResource_Base* s_pLastResToLoad;

enum EPakFileType
{
	PakFileType_Global = 0,
	PakFileType_Level = 1,
	PakFileType_Streaming = 2,
}; // sizeof 0x4

enum EUntrackedMemCat
{
	UNTRACKED_HavokAnim = 0,
	UNTRACKED_HavokCollision = 1,
	UNTRACKED_HavokData = 2,
	UNTRACKED_SkinnedModel = 3,
	UNTRACKED_Uncategorized = 4,
	UNTRACKED_MAX = 5,
}; // sizeof 0x4

enum TRACKING_STAGE
{
	TRACK_INITIALIZED = 0,
	TRACK_BEFORE_INIT = 1,
	TRACK_ON_INIT = 2,
	TRACK_AFTER_INIT = 3,
	TRACK_ABORTED = 4,
}; // sizeof 0x4

struct TResourceManager
{
	// vfptr /* +0x000 */, 1-slot vtable
	virtual ~TResourceManager();
	void Tick(float& elapse, unsigned int& flags);
	static bool s_bUseResourceManager;
	typedef void* (*AssetSerializeFunc)(TArchive&, int, const TFileName&, void*);
	typedef void (*AssetFreeFunc)(void*);
	typedef const char* (*AssetNameFunc)(void*, int, int, char*);
	typedef void (*AssetDependenciesFunc)(TArchiveReadFile&, TArray<TFileDependency>&);
	static bool RegisterAssetType(unsigned int type, bool unk1, AssetSerializeFunc serialize, AssetFreeFunc unk3,
		AssetFreeFunc freeAsset, AssetNameFunc getName, AssetDependenciesFunc getDependencies, AssetFreeFunc unk7);
	TResource_Base* GetResource(const TIDString& filename, unsigned int type);
	bool QueryResourceExists(const TFileName& filename, unsigned int type);
	bool Lock(TResource_Base* resource, TTextReaderParams* readerParams);
	template <typename T> bool Lock(TResource<T>& resource, TTextReaderParams* textReaderParams = 0) { return Lock(resource.m_pResBase, textReaderParams); }
	template <typename T> bool Unlock(TResource<T>& resource, bool unlockAll = false) { return Unlock(resource.m_pResBase, unlockAll, false); }
	TResource_Base* PreCache(const TFileName& filename, unsigned int type, unsigned int flags); // stdglobalresource.cpp:999
	TResource_Base* PreCache(const TIDString& filename, unsigned int type, unsigned int flags); // stdglobalresource.cpp:1044
	bool Unlock(TResource_Base* resource, bool unlockAll, bool unloadEvenIfPersistent); // stdglobalresource.cpp:1704
	bool Unlock(void* pData); // stdglobalresource.cpp:3787
	template <typename T> bool Unlock(TResource<T>& res, bool unlockAll, bool unloadEvenIfPersistent);
	bool QueryPath(const char* filename, unsigned int type, TFileName& path);
	const char* QueryResourceTypeExtension(unsigned int type);
	int QueryStreamingGroup();
	static bool QueryAssetIsRawData(unsigned int type) { return m_assetIsRawData[type]; } // name invented: inline in every PC caller
	static unsigned int s_streamingThread;
	void PreCacheGlobalResources(); // stdglobalresource.cpp:313
	void BeginPreCaching(); // stdglobalresource.cpp:415
	void DonePreCaching(); // stdglobalresource.cpp:420
	void OnMapUnload(const TString& prevMapName, const TString& newMapName); // stdglobalresource.cpp:5160
	PackageSystem::TAssetTree* GetAssetTree();
	void* Lock(const TFileName& filename, unsigned int type, unsigned int flags); // stdglobalresource.cpp:3739
	void* Lock(const TIDString& filename, unsigned int type, unsigned int flags); // stdglobalresource.cpp:3751
	bool ReadPakFile(TFileName, EPakFileType); // stdglobalresource.cpp:3214
	void RecursiveSendDependenciesToSlayEd(const TIDString& filename, unsigned int type, int nDepth); // stdglobalresource.cpp:1004
	void GetDependencies(TResource_Base* resource, TArray<TFileDependency>& fileDependencies); // stdglobalresource.cpp:1756
	TResource_Base* GetResource(const TFileName& filename, unsigned int type) { return GetResource(TIDString(filename.GetFile(REMOVE_EXT)), type); }
	template <typename T> void GetResource(TResource<T>& res, const TFileName& filename, unsigned int type);
	template <typename T> void GetResource(TResource<T>& res, const TIDString& filename, unsigned int type);
	template <typename T> void PreCache(TResource<T>& res, const TFileName& filename, unsigned int type, unsigned int flags = 0);
	template <typename T> void PreCache(TResource<T>& res, const TIDString& filename, unsigned int type, unsigned int flags = 0);
	TResource_Base* FindResource(const TIDString& filename, unsigned int type); // stdglobalresource.cpp:593
	void DisableResource(const TIDString& filename, unsigned int type); // stdglobalresource.cpp:972
	void DisableResource(TResource_Base* pResource); // stdglobalresource.cpp:981
	void DisableResource(void* pData); // stdglobalresource.cpp:988
	bool IsPreCaching() { return m_isPrecaching; } // stdglobalresource.h:170
	bool IsPackMode(); // stdglobalresource.cpp:1751
	void PrintResources(); // stdglobalresource.cpp:3292
	void LogStreamGroups(TString); // stdglobalresource.cpp:5280
	void GenerateDummyLoadedFile() const; // stdglobalresource.cpp:5136
	static bool QueryRefinementCallback(int size, short refinement, short category); // stdglobalresource.cpp:4232
	struct TApproximatedAggregates
	{
		int nGlobalEnvTextures; /* +0x000 */
		int nGlobalCharTextures; /* +0x004 */
		int nGlobalFXTextures; /* +0x008 */
		int nTotalApproxTextures; /* +0x00C */
		TApproximatedAggregates() { nGlobalEnvTextures = nGlobalCharTextures = nGlobalFXTextures = nTotalApproxTextures = 0; } // stdglobalresource.h:210
	}; // sizeof 0x10
	void ApproximateAggregateAssetTotals(TResourceManager::TApproximatedAggregates& approxAggregates); // stdglobalresource.cpp:4298
	void LogMemoryStats(); // stdglobalresource.cpp:4344
	void SetSlayEdStreamingCacheManager(TSlayEdStreamingCacheManager* pStreamingCacheManager); // stdglobalresource.cpp:1034
	TSlayEdStreamingCacheManager* GetSlayEdStreamingCacheManager(); // stdglobalresource.cpp:1039
	void LoadAllResources(bool bGlobalOnly); // stdglobalresource.cpp:2071
	void LoadGlobalResources(); // stdglobalresource.cpp:2061
	bool IsGameReinitializing() { return m_bGameReinitializing; } // stdglobalresource.h:232
	void SetGameReinitializing(bool bReInit) { m_bGameReinitializing = bReInit; } // stdglobalresource.h:233
protected:
	static TSynchronizationEvent* s_pIOSyncEvent;
public:
	static void SetIOSynchronizationEvent(); // stdglobalresource.h:243
	static void ResetIOSynchronizationEvent(); // stdglobalresource.h:244
protected:
	TResource_Base* AddResource(const TIDString& filename, unsigned int type, unsigned int flags); // stdglobalresource.cpp:675
	void AddResourceBatch(TArray<TResource_Base>& dBatchResources); // stdglobalresource.cpp:646
	void HandleMissingStreamingResource(const TIDString, unsigned int, unsigned int&, int&); // stdglobalresource.cpp:478
	void PreCacheDependencies(TResource_Base& resource); // stdglobalresource.cpp:508
	void SortResourcesForPakFile(TArray<TResource_Base *>& sortedResources); // stdglobalresource.cpp:1890
	void ConsolidateStreamingResources(); // stdglobalresource.cpp:1989
	void RegisterStreamingResources(); // stdglobalresource.cpp:2033
	bool LoadFromLooseAsset(TResource_Base* resource, TTextReaderParams* textReaderParams, int& bytesRead); // stdglobalresource.cpp:1414
	void LoadPakResources(int, int);
	void LoadFromPakFile(const TStdFileHandle* pakHandle, TResource_Base* resource, TTextReaderParams* textReaderParams); // stdglobalresource.cpp:1204
	bool LoadFromGlobalPakFile(const TStdFileHandle* pakHandle, TResource_Base* resource, TTextReaderParams* textReaderParams, int& bytesRead); // stdglobalresource.cpp:1307
	bool LoadFromLevelPakFile(const TStdFileHandle* pakHandle, TResource_Base* resource, TTextReaderParams* textReaderParams, int& bytesRead); // stdglobalresource.cpp:1352
	THash<TResource_Base *> m_resourceHash; /* +0x004 */
	enum { MAX_RESOURCES = 10000 };
	TResource_Base m_resources[MAX_RESOURCES]; /* +0x020, PC capacity */
	unsigned int m_numResources; /* +0x142460 */
	unsigned int m_startOfType[RESOURCETYPE_COUNT]; /* +0x142464 */
	bool m_isPrecaching; /* +0x142518 */
	bool m_bIsGlobalPreCachePhase; /* +0x142519 */
	const TStdFileHandle* m_globalPakHandle; /* +0x14251C */
	const TStdFileHandle* m_levelPakHandle; /* +0x142520 */
	const TStdFileHandle* m_debugOut; /* +0x142524 */
	unsigned int m_platform; /* +0x142528 */
	int m_refinementCategory; /* +0x14252C */
	PackageSystem::TAssetTree* m_pTree; /* +0x142530 */
	bool m_bGameReinitializing; /* +0x142534 */
	struct TMemoryRefinement
	{
		int bytes; /* +0x000 */
		int allocs; /* +0x004 */
		short category; /* +0x008 */
		short subcategory; /* +0x00A */
	}; // sizeof 0xC
	TArray<TResourceManager::TMemoryRefinement> m_dRefinement; /* +0x142538 */
	TSlayEdStreamingCacheManager* m_pSlayEdStreamingCacheManager; /* +0x142558 */
public:
	enum EResourceManagerMode
	{
		eTool = 0,
		eToolDebug = 1,
		eGame = 2,
	}; // sizeof 0x4
protected:
	typedef void*(*TLegacyManualArchive)(const TFileName&, TArchive&);
	typedef bool (*TQueryLooseAssetPath)(const char*, unsigned int, TFileName*);
	typedef void*(*TLoadCallback)(TArchive&, int, const TFileName&, void*);
	typedef void (*TInitCallback)(void*);
	typedef void (*TUnloadCallback)(void*);
	typedef void (*TMapUnloadCallback)(void*);
	typedef const char*(*TAssetStatCallback)(void*, int, int, char*);
	typedef void (*TDependencyCallback)(TArchiveReadFile&, TArray<TFileDependency>&);
	typedef void (*TResourcePreLoadCallback)(TResource_Base&);
	typedef void (*TResourcePostLoadCallback)(TResource_Base&);
public:
	static bool QueryAssetIsStandardText(unsigned int type) { return m_assetIsStandardText[type]; } // name invented: inline in every PC caller
	static unsigned int GetPackedAssetPadBytes();
	static unsigned int GetCompressionBufferSize();
	static unsigned int GetDecompressionBufferSize();
	static unsigned int GetTemporaryBufferSize();
	bool LockCompressionBuffer(unsigned char*& pBuffer, unsigned int& size);
	bool LockDecompressionBuffer(unsigned char*& pBuffer, unsigned int& size);
	bool LockTemporaryBuffer(unsigned char*& pBuffer, unsigned int& size);
	void ReleaseCompressionBuffer();
	void ReleaseDecompressionBuffer();
	void ReleaseTemporaryBuffer();
	void WritePakFiles(const TFileName& filename);
	void WritePakFile(TArray<TResource_Base*>& resources, const char* filename, EPakFileType pakFileType, int streamGroup);
	void HandlePakCreation();
	static bool RegisterAssetTypeAsRawData(unsigned int type);
	static void* _RawData_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData);
	static void _RawData_Unload(void* pData);
	static bool FlagAssetForEndianSwap(unsigned int type); // stdglobalresource.cpp:3336
	static bool QueryAssetEndianSwap(unsigned int type); // stdglobalresource.cpp:3343
	static bool QueryRegisterAssetType(unsigned int type, bool& canBeImmediatelyLoaded, void*(*& _load)(TArchive&, int, const TFileName&, void*), void (*& _init)(void*), void (*& _unload)(void*)); // stdglobalresource.cpp:3455
	static bool RegisterAssetTypeAsStandardText(unsigned int type); // stdglobalresource.cpp:3349
	TResourceManager(TResourceManager::EResourceManagerMode eResourceManagerMode, unsigned int platform); // stdglobalresource.cpp:3487
	void Reset(); // stdglobalresource.cpp:3665
	void InitPackMode(const char* szMapName); // stdglobalresource.cpp:3643
	void SuspendStreamGroup(bool suspended); // stdglobalresource.cpp:3683
	void BeginStreamGroup(int idxGroup); // stdglobalresource.cpp:3693
	void EndStreamGroup(); // stdglobalresource.cpp:3712
	void BeginGlobalPreCachePhase(); // stdglobalresource.cpp:3723
	void EndGlobalPreCachePhase(); // stdglobalresource.cpp:3731
	void* LoadAssetTree(void* pData, unsigned int platform); unsigned int GetPlatform() const { return m_platform; } // stdglobalresource.cpp:3357
	TTextReader* Lock_Ext(const TFileName& filename, unsigned int type, unsigned int flags, TTextReaderParams& params); // stdglobalresource.cpp:3763
	TTextReader* Lock_Ext(const TIDString& filename, unsigned int type, unsigned int flags, TTextReaderParams& params); // stdglobalresource.cpp:3775
	void* _Legacy_FileManualArchive(const TFileName& filename, void*(*callback)(const TFileName&, TArchive&)); // stdglobalresource.cpp:3805
	bool _Legacy_QueryResourceLocations(const TFileName& filenameOnly, unsigned int type, TArray<TFileName>& dFullPaths); // stdglobalresource.cpp:3823
	void SetDefaultResource(unsigned int type, void* pData); // stdglobalresource.cpp:3839
	void* GetDefaultResource(unsigned int type); // stdglobalresource.cpp:3848
	bool IsLoadComplete() const; // stdglobalresource.cpp:3857
	void SetLoadComplete(); // stdglobalresource.cpp:3863
	void TrackObject(const char* className, int ID, const TIDString& instanceName, TRACKING_STAGE stage); // stdglobalresource.cpp:3932
	void ForEachResourceOfType(unsigned int, void (*)(const TResourceDesc&, void*), void*);
	void ForEachResourceOfType_DirAndNameOnly(unsigned int type, void (*callback)(const char*, const char*, const char*, void*), void* pAppData); // stdglobalresource.cpp:3941
	int GetNumResources(); // stdglobalresource.cpp:3966
	TResource_Base* GetResourceNum(int iResource); // stdglobalresource.cpp:3974
	bool QueryPath(const char* pResName, unsigned int type, TFileName& filename, void* pData); // stdglobalresource.cpp:4004
	bool QueryIsResourceAddress(const void* pData, unsigned int type); // stdglobalresource.cpp:4014
	const char* QueryResourceTypeExtension(unsigned int type, void* pData); // stdglobalresource.cpp:4039
	bool QueryTypeFromExtension(const char* pszExt, unsigned int& type); // stdglobalresource.cpp:4047
	bool QueryResourceNameFromData(TFileName& output, void* pData, unsigned int type); // stdglobalresource.cpp:4075
	void GetResourceFilename(TResource_Base* pResource, TFileName& outFilename); // stdglobalresource.cpp:4092
	bool QueryIsCurrentlyUnlockingResource() const;
	TMemoryGroup QueryMemoryCategoryFromResourcePath(const char* pPath); // stdglobalresource.cpp:4099
	bool QueryResourceMemCategory(const char* pPath, char* pCategoryName, TMemoryGroup& MemGroup); // stdglobalresource.cpp:4122
	void RegisterGameTitleMemoryBudget(float* pBudget); // stdglobalresource.cpp:4219
	void BeginDebugLock(); // stdglobalresource.cpp:4144
	void EndDebugLock(); // stdglobalresource.cpp:4151
	bool IsDebugLockEnabled() const { return m_debugLock; } // stdglobalresource.h:389
	void Push_DepartmentWarningCategory(TWarningCategory category); // stdglobalresource.cpp:4158
	void Pop_DepartmentWarningCategory(); // stdglobalresource.cpp:4165
	TWarningCategory GetCurrentDeparthmentWarningCategory(TWarningCategory defaultCat); // stdglobalresource.cpp:4171
	void RegisterQueryLooseAssetPath(bool (*fnQueryLooseAssetPath)(const char*, unsigned int, TFileName*)); // stdglobalresource.cpp:4210
	EUntrackedMemCat GetUntrackedCategory(unsigned int resType); // stdglobalresource.cpp:258
	const char* GetUntrackedCategoryName(unsigned int resType); // stdglobalresource.cpp:275
	void SetResourcePreLoadCallback(void (*pCallback)(TResource_Base&)) { m_pResPreLoadCallback = pCallback; } // stdglobalresource.h:400
	void SetResourcePostLoadCallback(void (*pCallback)(TResource_Base&)) { m_pResPostLoadCallback = pCallback; } // stdglobalresource.h:401
protected:
	void CreateCompressionBuffers();
	void DestroyCompressionBuffers();
	static bool m_assetIsRawData[RESOURCETYPE_COUNT];
	static bool m_assetIsStandardText[RESOURCETYPE_COUNT];
	static bool m_assetRequiresEndianSwap[RESOURCETYPE_COUNT];
	static bool m_callbackSystemInitialized;
	static bool m_callbackIsInitialized[RESOURCETYPE_COUNT];
	static bool m_callbackCanBeImmediateApplied[RESOURCETYPE_COUNT];
	static void*(*m_callbackLoad[RESOURCETYPE_COUNT])(TArchive&, int, const TFileName&, void*);
	static void (*m_callbackInit[RESOURCETYPE_COUNT])(void*);
	static void (*m_callbackUnload[RESOURCETYPE_COUNT])(void*);
	static const char*(*m_callbackStat[RESOURCETYPE_COUNT])(void*, int, int, char*);
	static void (*m_callbackDep[RESOURCETYPE_COUNT])(TArchiveReadFile&, TArray<TFileDependency>&);
	static void (*m_callbackMapUnload[RESOURCETYPE_COUNT])(void*);
	struct TResourceInstance
	{
		TIDString m_fileName; /* +0x000 */
		unsigned short m_debugFileNameAndPath; /* +0x00C */
		unsigned char m_type; /* +0x00E */
		unsigned char m_loadClass; /* +0x00F */
		short m_streamingSegment; /* +0x010 */
		short m_lockCount; /* +0x012 */
		int m_iRefinementCategory; /* +0x014 */
		void* m_pReturnData; /* +0x018 */
		TResourceInstance();
	}; // sizeof 0x1C
	bool m_loadComplete; /* +0x14255C */
	bool m_debugLock; /* +0x14255D */
	TResourceManager::EResourceManagerMode m_eResourceManagerMode; /* +0x142560 */
	bool m_unlocking; /* +0x142564 */
	void* m_pDefaultResource[RESOURCETYPE_COUNT]; /* +0x142568 */
	float m_dLoadTime[RESOURCETYPE_COUNT]; /* +0x14261C */
	int m_dLoadCount[RESOURCETYPE_COUNT]; /* +0x1426D0 */
	int m_dLoadBytes[RESOURCETYPE_COUNT]; /* +0x142784 */
	bool (*m_fnQueryLooseAssetPath)(const char*, unsigned int, TFileName*); /* +0x142838 */
	void (*m_pResPreLoadCallback)(TResource_Base&); /* +0x14283C */
	void (*m_pResPostLoadCallback)(TResource_Base&); /* +0x142840 */
private:
	TCriticalSection unk142844;
	TCriticalSection unk142884;
	TCriticalSection unk1428C4;
	bool unk142904;
	bool unk142905;
	bool unk142906;
public:
	int m_suspendStreamingCount; /* +0x142908 */
	enum EThreadContext
	{
		TC_Main = 0,
		TC_Streaming = 1,
		TC_Count = 2,
	}; // sizeof 0x4
	int m_dStackSegment[2][64]; /* +0x14290C */
	int m_nStackSegment[2]; /* +0x142B0C */
	int m_numStreamGroups; /* +0x142B14 */
	TArray<TWarningCategory> m_dWarningCategory; /* +0x142B18 */
	void _MissingAsset(const TIDString& name, unsigned int type, unsigned int flags); // stdglobalresource.cpp:4179
	static void* _StdText_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData); // stdglobalresource.cpp:4192
	static void _StdText_Unload(void* pData); // stdglobalresource.cpp:4202
	static void AddAssetForDelete(TResource_Base* pBase); // stdglobalresource.cpp:3306
	static void DeleteDeferredAssets(); // stdglobalresource.cpp:3315
}; // sizeof 0x142B38 on PC






































































































































unsigned long Threading_GetCurrentThreadId();

template <class T>
struct TResource
{
	TResource_Base* m_pResBase; /* +0x000 */

	TResource(TResource_Base* pData = 0) : m_pResBase(pData) {} // emitted out of line at 0x1118d880

	bool IsPtrValid() const { return m_pResBase && m_pResBase->m_pData; }

protected:


	bool IsMemoryValid() const { unsigned short flag = (Threading_GetCurrentThreadId() == TResourceManager::s_streamingThread) ? 4 : 2; return (m_pResBase->m_flags & flag) != 0; } // stdglobalresource.h:514
public:






	bool CanBeStreamed() const { return m_pResBase && (m_pResBase->m_flags & RESOURCEFLAG_STREAMING); } // stdglobalresource.h:522
	bool IsLoaded() const { return IsPtrValid() && IsMemoryValid(); } // stdglobalresource.h:523


	bool IsResourceValid() const { return IsPtrValid() && (!CanBeStreamed() || IsLoaded()); } // stdglobalresource.h:526







	T* operator->() // stdglobalresource.h:534
	{
		if (!IsPtrValid())
		{
			if (m_pResBase) {
				ASSERTMSG(0, TErrorString("Resource '%s' of type %d has invalid ptr.", m_pResBase->m_filename.ToCharPtr(), m_pResBase->m_type));
			}
			else
			{
				ASSERT(m_pResBase);
			}
		}
		return static_cast<T*>(m_pResBase->m_pData);
	}




	bool operator==(const TResource<T>& other) const; // stdglobalresource.h:552
	bool operator!=(const TResource<T>& other) const; // stdglobalresource.h:553

	T* GetPtr(); // stdglobalresource.h:555
	const T* GetPtr() const { return IsPtrValid() ? static_cast<const T*>(m_pResBase->m_pData) : 0; } // stdglobalresource.h:556
	T* GetNonConstPtr() const;

	const T* operator->() const { const T* pData = GetPtr(); ASSERT(pData); return pData; } // stdglobalresource.h:559
	T& operator*() { T* pData = GetPtr(); ASSERT(pData); return *pData; } // stdglobalresource.h:560

	TResource_Base* GetResourceBase() { return m_pResBase; } // stdglobalresource.h:562
	void InvalidateMemory() { m_pResBase->m_flags &= ~RESOURCEFLAG_IN_MEMORY; } // stdglobalresource.h:565
	void SetPtr(T* pData) { m_pResBase->m_pData = pData; } // stdglobalresource.h:568












	bool Allocate(T* data, RESOURCETYPE resourceType) // stdglobalresource.h:578
	{
		ASSERT(m_pResBase == NULL);
		m_pResBase = new TResource_Base;
		if (!m_pResBase)
			return false;


		m_pResBase->m_type = resourceType;
		m_pResBase->m_pData = data;
		m_pResBase->m_flags |= RESOURCEFLAG_UNLOCK_DURING_MAP_UNLOAD;
		return m_pResBase->m_pData != NULL;
	}


	bool Allocate(RESOURCETYPE resourceType) // stdglobalresource.h:593
	{
		ASSERTMSG(m_pResBase == NULL, "Allocating already allocated resource.");
		m_pResBase = new TResource_Base;
		if (!m_pResBase)
			return false;

		m_pResBase->m_type = resourceType;
		m_pResBase->m_pData = new T;
		m_pResBase->m_flags |= RESOURCEFLAG_UNLOCK_DURING_MAP_UNLOAD;
		return m_pResBase->m_pData != NULL;
	}



	bool Free(bool onlyFreeBase) // stdglobalresource.h:608
	{
		if (m_pResBase)
		{
			ASSERTMSG((onlyFreeBase || m_pResBase->m_pData), "Freeing unallocated resource.");
			ASSERTMSG(m_pResBase->m_filename.IsEmpty(), "Freeing managed resource.");


			if (m_pResBase && m_pResBase->m_pData && !onlyFreeBase)
			{
				if (TResourceManager::s_bUseResourceManager)
					TResourceManager::AddAssetForDelete(m_pResBase);
				else
					delete static_cast<T*>(m_pResBase->m_pData);
			}
			if (m_pResBase)
				delete m_pResBase;
			m_pResBase = 0;
		}
		return true;
	}
	static const TResource<T> Null;
}; // sizeof 0x4
template <class T> const TResource<T> TResource<T>::Null;


template <class T>
inline T* TResource<T>::GetPtr() { return IsPtrValid() ? static_cast<T*>(m_pResBase->m_pData) : 0; }
template <class T>
inline bool TResource<T>::operator==(const TResource<T>& other) const { return m_pResBase == other.m_pResBase; }
template <class T>
inline bool TResource<T>::operator!=(const TResource<T>& other) const { return m_pResBase != other.m_pResBase; }

template <>
struct TResource<void>
{
	TResource_Base* m_pResBase;
	TResource(TResource_Base* pData = 0) : m_pResBase(pData) {} static const TResource<void> Null;
	bool operator!=(const TResource<void>& other) const { return m_pResBase != other.m_pResBase; }
	bool IsPtrValid() const { return m_pResBase && m_pResBase->m_pData; }
};

template <class T>
inline void TResourceManager::GetResource(TResource<T>& res, const TIDString& filename, unsigned int type)
{
	res.m_pResBase = GetResource(filename, type);
}

template <class T>
inline void TResourceManager::GetResource(TResource<T>& res, const TFileName& filename, unsigned int type)
{
	GetResource(res, TIDString(filename.GetFile(REMOVE_EXT)), type);
}

extern bool g_isThisProgramExemptFromPrecaching;

template <class T>
inline void TResourceManager::PreCache(TResource<T>& res, const TIDString& filename, unsigned int type, unsigned int flags)
{
	res.m_pResBase = PreCache(filename, type, flags);
}

template <class T>
inline void TResourceManager::PreCache(TResource<T>& res, const TFileName& filename, unsigned int type, unsigned int flags)
{
	PreCache(res, TIDString(filename.GetFile(REMOVE_EXT)), type, flags);
}

template <class T>
inline bool TResourceManager::Unlock(TResource<T>& res, bool unlockAll, bool unloadEvenIfPersistent)
{
	return Unlock(res.m_pResBase, unlockAll, unloadEvenIfPersistent);
}
#endif
