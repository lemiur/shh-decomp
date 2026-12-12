// StdMemory.h -- the heap's categories and level-heap queries (StdMemory.cpp).
#ifndef STDMEMORY_H
#define STDMEMORY_H

enum TMemoryGroup {
	MEMORYGROUP_ENVIRONMENT_ART = 0,
	MEMORYGROUP_CHARACTER_ART = 1,
	MEMORYGROUP_SCRIPT_ANIMATION = 2,
	MEMORYGROUP_LEVEL_DESIGN = 3,
	MEMORYGROUP_CINEMATIC = 4,
	MEMORYGROUP_FX_UI = 5,
	MEMORYGROUP_AUDIO = 6,
	MEMORYGROUP_PROGRAMMING = 7,
	MEMORYGROUP_RENDERER_SYSTEM = 8,
	MEMORYGROUP_FIXED_OVERHEAD = 9,
	MEMORYGROUP_UNCATEGORIZED = 10,
	MEMORYGROUP_MAX = 11,
}; // sizeof 0x4

// The heap's counters (StdMemory.cpp); TIF_BaseGlobal publishes their addresses.
extern int g_memAllocForTimers;
extern int g_memFreeForTimers;
extern int g_memBytesLoaded;
extern int g_memAtomsLoaded;
extern int g_memBytesLoaded_2;
extern int g_memAtomsLoaded_2;
extern int g_memAllocs;
extern int g_memFrees;
extern float g_timeDiskSerialize;

void Mem_Cat_SetStrings(bool bStrings);
void Mem_Cat_SetIdStrings(bool bStrings);
bool Mem_IsInLevelHeap(); // stdmemory.cpp:453
void Mem_ActivateLevelHeap();
void Mem_PushCategory(const char* pBuffer, TMemoryGroup group); // stdmemory.cpp:613
void Mem_PopCategory(const char* pBuffer); // stdmemory.cpp:668

namespace memory
{
struct TScopeMemTracker
{
	TScopeMemTracker(const char* cat, TMemoryGroup group) : m_cat(cat), m_group(group)
	{
		Mem_PushCategory(cat, group);
	}
	~TScopeMemTracker()
	{
		Mem_PopCategory(m_cat);
	}

	const char* m_cat;
	TMemoryGroup m_group;
};
}

struct TPersistentDataPrim
{
	static void DebugLog(const char* pszDebug, const char* pszFile, int nLine);
	static void VerifyReady(int nUseCount, void* pPersistentData, const char* pszFile, int nLine);
};

template <class T>
struct TPersistentData : public TPersistentDataPrim
{
	static bool Init_(const char* pszFile, int nLine)
	{
		DebugLog("TPersistentData init", pszFile, nLine);
		return Init();
	}

	static bool Init()
	{
		if (sm_nUseCount)
		{
			++sm_nUseCount;
		}
		else
		{
			++sm_nUseCount;
			sm_pPersistentData = new T;
		}
		return sm_nUseCount == 1;
	}

	static bool Deinit_(const char* pszFile, int nLine)
	{
		DebugLog("TPersistentData deinit", pszFile, nLine);
		return Deinit();
	}

	static bool Deinit()
	{
		if (--sm_nUseCount == 0)
		{
			delete sm_pPersistentData;
			sm_pPersistentData = 0;
		}
		return sm_nUseCount == 0;
	}

	static T& Get_(const char* pszFile, int nLine)
	{
		VerifyReady(sm_nUseCount, sm_pPersistentData, pszFile, nLine);
		return *sm_pPersistentData;
	}

	static T& Get() { return Get_("<Unknown>", -1); }
	static T& FastGet() { return *sm_pPersistentData; }
	static bool IsReady() { return sm_nUseCount && sm_pPersistentData; }
	static int GetCount() { return sm_nUseCount; }

protected:
	static T* sm_pPersistentData;
	static int sm_nUseCount;
};

template <class T> T* TPersistentData<T>::sm_pPersistentData;
template <class T> int TPersistentData<T>::sm_nUseCount;
enum EPhysicalMemoryType
{
	EPHYSICALMEM_POOL = 0,
	EPHYSICALMEM_VERTEXBUFFER = 1,
	EPHYSICALMEM_TEXTURE = 2,
	EPHYSICALMEM_AUDIO = 3,
	EPHYSICALMEM_MISC = 4
};

const char* G_GetMemoryGroupName(TMemoryGroup group);
void Mem_PhysicalMem_Free(void* pData);

struct TFragReport;

bool G_GetMemoryStack(const char** descriptions, int& count, int maxCount);
void Mem_EnableDualHeapScheme(); // stdmemory.cpp
void Mem_ReportAndClearLevelHeapAllocations();
// PC-only level-heap tracker defined in StdMemory.cpp; only the members other units call are declared here.
class MemHeapTracker
{
public:
	struct TMemHeapTrackerNode
	{
		unsigned int start;
		unsigned int end;
		TMemHeapTrackerNode* next;
	};
	MemHeapTracker() { m_list = 0; }
	~MemHeapTracker();
	TMemHeapTrackerNode* GetPersistentNode(unsigned int start, unsigned int size, TMemHeapTrackerNode** pPrev);
	void ActivateLevelHeap();
	void ResetLevelHeap();
	bool IsInGlobalHeap(const void* ptr) { return GetPersistentNode(reinterpret_cast<unsigned int>(ptr), 1, 0) != 0; }
	void AddAllocation(unsigned int start, unsigned int size);
	void RemoveAllocation(unsigned int start, unsigned int size);
private:
	TMemHeapTrackerNode* m_savedList;
	TMemHeapTrackerNode* m_list;
};
extern MemHeapTracker g_MemHeapTracker;
void Mem_ForceMemoryCleanup(bool);
#endif
