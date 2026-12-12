#ifndef STDMEM_UTIL_H
#define STDMEM_UTIL_H

#include "StdMemory.h"

struct TMemoryCategory {
	TMemoryCategory* pNext;
	unsigned int current;
	int countAllocs;
	int systemAlloc_bytes;
	int systemAlloc_count;
	TMemoryGroup group;
	unsigned short index;
	short pad1;
	unsigned int pad2;
	char pName[64];
	char pDisplayName[64];
}; // sizeof 0xA0
TMemoryGroup Mem_GetCategory();
TMemoryCategory* Mem_GetCurrentCategory();
const TMemoryCategory* Mem_QueryCurrentCategory();
short Mem_GetCurrentRefinementCategory();
const TMemoryCategory* Mem_QueryCategory(int& count);
enum { MAX_MEMPOOL_NODE = 4096, SYSTEM_MEMORY_HASH_BUCKETS = 317, SYSTEM_MEMORY_NODES_PER_BLOCK = 1024 };

struct TMemPoolNode
{
	void* m_pAddress;
	int m_size;
};

struct TSystemMemoryNode
{
	TSystemMemoryNode* m_pListNext;
	TSystemMemoryNode* m_pHashNext;
	TMemoryCategory* m_pCategory;
	void* m_pAddress;
	unsigned int m_size;
	short m_refinement;
	bool m_inFreeList;
	int m_sequentialIndex;
};

struct TSystemMemoryNode;
struct TMemoryCategory;
struct TSystemMemoryTracker {
	TSystemMemoryNode* m_dNodeAllocatedLists[64];
	int m_nNodeAllocatedLists;
	TSystemMemoryNode* m_pFree;
	TSystemMemoryNode* m_hashTable[SYSTEM_MEMORY_HASH_BUCKETS];
	int m_nAllocated;
	int m_sequentialCount;
	TMemPoolNode m_dPoolNode[MAX_MEMPOOL_NODE];
	int m_nPoolNode;
	bool m_initialized;
	TSystemMemoryTracker(); // stdmem_util.cpp:51
	void CreateFreeBlocks(); // stdmem_util.cpp:57
	void Init(); // stdmem_util.cpp:71
	void Query(short minIndex, short maxIndex, bool (*cbfn)(int, short, short), bool (*cbfn_extended)(int, short, short, const char*, int)); // stdmem_util.cpp:83
	void LogCat(const TMemoryCategory* pCat); // stdmem_util.cpp:104
	void LogGroup(const TMemoryGroup, bool); // stdmem_util.cpp:116
	void Allocate(unsigned int size, void* pBuffer); // stdmem_util.cpp:149
	void Free(void* pBuffer); // stdmem_util.cpp:191
}; // sizeof 0x860C

namespace StdSystemMemTracker
{
	void Enable(bool enable);
	void Init();
	void QueryRefinementCategory(short minIndex, short maxIndex, bool (*cbfn)(int, short, short), bool (*cbfn_extended)(int, short, short, const char*, int));
	void LogSystem(const TMemoryCategory* pCat);
	void LogSystem(TMemoryGroup group, bool refinedMemory);
	void Reset(void* pStartAddress, int lengthOfBlock);
	bool Register(void* address, unsigned int size);
	void UnRegister(void* address);
	unsigned int GetSize(void* ptr);
	void RegistePoolMemory(void* address, unsigned int size);
	void UnRegisterPoolMemory(void* address);
}

short Mem_GetRefinementCategory();
void Mem_SetRefinementCategory(short category);
extern unsigned int g_memoryPeakAllocation_Physical;
struct MemReport
{
	struct MemGroupStats
	{
		int TotalAllocs;
		int TotalBytes;
	};
	const TMemoryCategory* pCategory[256];
	MemGroupStats GroupStats[MEMORYGROUP_MAX];
	int NumCategories;
	int TotalAllocations;
	int DebugBytesPerAlloc;
	unsigned int TotalHeapInUse;
};
void Mem_GetAllocationStats(MemReport& ReportInfo);

#endif
