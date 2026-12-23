#include "StdMem_util.h"
#include "StdTrivialMemoryPool.h"
#include "StdAssert.h"
#include "StdSimple.h"
#include "StdMem_Track.h"

static bool s_bTrackSystemMemory;










































// Starts without any nodes; Init() creates the first block of them.
inline TSystemMemoryTracker::TSystemMemoryTracker()
{
	m_initialized = false;
	m_nNodeAllocatedLists = 0;
}
inline void TSystemMemoryTracker::CreateFreeBlocks() // FUNCTION: SHH 0x100fc150
{
	Mem_PushCategory("SystemMemTrackBlocks", MEMORYGROUP_PROGRAMMING);
	TSystemMemoryNode* pNodes = m_dNodeAllocatedLists[m_nNodeAllocatedLists] = new TSystemMemoryNode[SYSTEM_MEMORY_NODES_PER_BLOCK];
	m_nNodeAllocatedLists++;
	Mem_PopCategory("SystemMemTrackBlocks");

	m_pFree = pNodes;
	for (int i = 0; i < SYSTEM_MEMORY_NODES_PER_BLOCK; i++) {
		pNodes[i].m_inFreeList = true;
		pNodes[i].m_pListNext = &pNodes[i + 1];
	}
	pNodes[SYSTEM_MEMORY_NODES_PER_BLOCK - 1].m_pListNext = 0;
}
inline void TSystemMemoryTracker::Init() // FUNCTION: SHH 0x100fc0d0
{
	m_initialized = true;
	m_nAllocated = 0;
	m_sequentialCount = 1;
	for (int i = 0; i < SYSTEM_MEMORY_HASH_BUCKETS; i++)
		m_hashTable[i] = 0;

	CreateFreeBlocks();
}

// Calls cbfn, or else cbfn_extended, for each tracked allocation in a range of refinement categories.
inline void TSystemMemoryTracker::Query(short minIndex, short maxIndex, bool (*cbfn)(int, short, short), bool (*cbfn_extended)(int, short, short, const char*, int)) // FUNCTION: SHH 0x100fc250
{
	for (int i = 0; i < m_nNodeAllocatedLists; i++)
	{
		TSystemMemoryNode* pNode = m_dNodeAllocatedLists[i];
		for (int j = 0; j < SYSTEM_MEMORY_NODES_PER_BLOCK; j++, pNode++)
		{
			if (!pNode->m_inFreeList && pNode->m_refinement >= minIndex && pNode->m_refinement <= maxIndex)
			{
				if (cbfn)
					cbfn(pNode->m_size, pNode->m_refinement, pNode->m_pCategory->group);
				else if (cbfn_extended)
					cbfn_extended(pNode->m_size, pNode->m_refinement, pNode->m_pCategory->group, "", 0);
			}
		}
	}




}
inline void TSystemMemoryTracker::LogCat(const TMemoryCategory* pCat) // FUNCTION: SHH 0x100fc380
{
	for (int i = 0; i < m_nNodeAllocatedLists; i++)
	{
		TSystemMemoryNode* pNode = m_dNodeAllocatedLists[i];
		for (int j = 0; j < SYSTEM_MEMORY_NODES_PER_BLOCK; j++, pNode++)
		{
			if (!pNode->m_inFreeList && pNode->m_pCategory == pCat)
			{
				Log(TErrorString("\tSize = %7d    Seq = %6d", pNode->m_size, pNode->m_sequentialIndex));
			}
		}
	}
}
inline void TSystemMemoryTracker::LogGroup(const TMemoryGroup group, bool refinedMemory) // FUNCTION: SHH 0x100fc4b0
{
	int count = 0;
	int bytes = 0;
	for (int i = 0; i < m_nNodeAllocatedLists; i++)
	{
		TSystemMemoryNode* pNode = m_dNodeAllocatedLists[i];
		for (int j = 0; j < SYSTEM_MEMORY_NODES_PER_BLOCK; j++, pNode++)
		{
			if (!pNode->m_inFreeList && pNode->m_pCategory->group == group && (pNode->m_refinement != 0) == refinedMemory)
			{
				count++;
				bytes += pNode->m_size;
			}
		}
	}
	if (count == 0)
		return;
	Log("===========");
	Log(TErrorString("%d SYSTEM allocs, %d bytes", count, bytes));
	count = 0;
	bytes = 0;
	for (int i = 0; i < m_nNodeAllocatedLists; i++)
	{
		TSystemMemoryNode* pNode = m_dNodeAllocatedLists[i];
		for (int j = 0; j < SYSTEM_MEMORY_NODES_PER_BLOCK; j++, pNode++)
		{
			if (!pNode->m_inFreeList && pNode->m_pCategory->group == group && (pNode->m_refinement != 0) == refinedMemory)
			{
				Log(TErrorString("\tSize = %7d    Seq = %6d", pNode->m_size, pNode->m_sequentialIndex));
			}
		}
	}
}
inline void TSystemMemoryTracker::Allocate(unsigned int size, void* pBuffer) // FUNCTION: SHH 0x100fc7a0
{
	if (!m_initialized) Init();
	if (!m_pFree)
	{
		CreateFreeBlocks();
	}
	unsigned int hash = reinterpret_cast<unsigned int>(pBuffer) % SYSTEM_MEMORY_HASH_BUCKETS;
	TSystemMemoryNode* pNode = m_pFree;
	m_pFree = m_pFree->m_pListNext;
	pNode->m_pHashNext = m_hashTable[hash];
	m_hashTable[hash] = pNode;

	pNode->m_pCategory = Mem_GetCurrentCategory();
	pNode->m_refinement = Mem_GetCurrentRefinementCategory();
	pNode->m_pAddress = pBuffer;
	pNode->m_size = size;
	pNode->m_inFreeList = false;
	pNode->m_sequentialIndex = m_sequentialCount++;

	static int s_compare = 0;
	if (pNode->m_sequentialIndex == s_compare)
	{
		// NOTE: original debug breakpoint trap (dead store kept by /Od).
		int a = 5;
	}

	if (pNode->m_pCategory)
	{
		unsigned int alignedSize = (size + 31) & ~15;
		pNode->m_pCategory->current += alignedSize;
		pNode->m_pCategory->countAllocs++;
		pNode->m_pCategory->systemAlloc_bytes += alignedSize;
		pNode->m_pCategory->systemAlloc_count++;
	}
	g_memoryPeakAllocation_Physical += (size + 31) & ~15;
	m_nAllocated++;
}
inline void TSystemMemoryTracker::Free(void* pBuffer) // FUNCTION: SHH 0x100fca30
{
	unsigned int hashIndex = reinterpret_cast<unsigned int>(pBuffer) % SYSTEM_MEMORY_HASH_BUCKETS;
	TSystemMemoryNode* pPrev = 0;
	TSystemMemoryNode* pScan = m_hashTable[hashIndex];
	while (pScan)
	{
		if (pScan->m_pAddress == pBuffer)
			break;
		pPrev = pScan;
		pScan = pScan->m_pHashNext;
	}
	if (!pScan)
		return;
	if (pPrev)
		pPrev->m_pHashNext = pScan->m_pHashNext;
	else
		m_hashTable[hashIndex] = pScan->m_pHashNext;
	pScan->m_pListNext = m_pFree;
	pScan->m_inFreeList = true;
	m_pFree = pScan;
	if (pScan->m_pCategory)
	{
		unsigned int size = (pScan->m_size + 31) & ~15;
		pScan->m_pCategory->current -= size;
		pScan->m_pCategory->countAllocs--;
		pScan->m_pCategory->systemAlloc_bytes -= size;
		pScan->m_pCategory->systemAlloc_count--;
	}
	g_memoryPeakAllocation_Physical -= (pScan->m_size + 31) & ~15;
	m_nAllocated--;
}








static TSystemMemoryTracker gExtendedSystemMemory;



// Turns the tracking of system memory on or off. Turning it on also initializes the tracker.
void StdSystemMemTracker::Enable(bool enable) // FUNCTION: SHH 0x100fbc40
{
	s_bTrackSystemMemory = enable;
	if (s_bTrackSystemMemory)
		gExtendedSystemMemory.Init();

}


// Initializes the tracker, but only if tracking is on.
void StdSystemMemTracker::Init() // FUNCTION: SHH 0x100fbc70
{
	if (s_bTrackSystemMemory) gExtendedSystemMemory.Init();
}


// Calls one of the callbacks for each tracked allocation whose refinement category lies in the range.
void StdSystemMemTracker::QueryRefinementCategory(short minIndex, short maxIndex, bool (*cbfn)(int, short, short), bool (*cbfn_extended)(int, short, short, const char*, int)) // FUNCTION: SHH 0x100fbc90
{
	if (s_bTrackSystemMemory) gExtendedSystemMemory.Query(minIndex, maxIndex, cbfn, cbfn_extended);
}


// Logs the size and sequence number of each tracked allocation in the category.
void StdSystemMemTracker::LogSystem(const TMemoryCategory* pCat) // FUNCTION: SHH 0x100fbcd0
{
	if (s_bTrackSystemMemory) gExtendedSystemMemory.LogCat(pCat);
}

// Logs the tracked allocations of a memory group, either the refined or the unrefined ones.
void StdSystemMemTracker::LogSystem(TMemoryGroup group, bool refinedMemory) // FUNCTION: SHH 0x100fbd00
{
	if (s_bTrackSystemMemory) gExtendedSystemMemory.LogGroup(group, refinedMemory);
}



// Forgets all pool blocks that were registered with an address inside the given range of memory.
void StdSystemMemTracker::Reset(void* pStartAddress, int lengthOfBlock) // FUNCTION: SHH 0x100fbd30
{
	if (!s_bTrackSystemMemory)
		return;

	char* pBegin = static_cast<char*>(pStartAddress);
	char* pEnd = pBegin + lengthOfBlock;
	for (int i = gExtendedSystemMemory.m_nPoolNode - 1; i >= 0; i--)
	{
		if (gExtendedSystemMemory.m_dPoolNode[i].m_pAddress >= pBegin && gExtendedSystemMemory.m_dPoolNode[i].m_pAddress < pEnd)
		{
			gExtendedSystemMemory.m_nPoolNode--;
			for (int j = i; j < gExtendedSystemMemory.m_nPoolNode; j++)
				gExtendedSystemMemory.m_dPoolNode[j] = gExtendedSystemMemory.m_dPoolNode[j + 1];
		}
	}


}

// Tracks an allocation, unless a trivial memory pool is active. Always returns true.
bool StdSystemMemTracker::Register(void* address, unsigned int size) // FUNCTION: SHH 0x100fbdf0
{
	if (TTrivialMemoryPool::GetActiveMemoryPool())
		return true;
	if (s_bTrackSystemMemory)
		gExtendedSystemMemory.Allocate(size, address);
	return true;




}
// Stops tracking an allocation. Ignores addresses that belong to a trivial memory pool.
void StdSystemMemTracker::UnRegister(void* address) // FUNCTION: SHH 0x100fbe30
{
	if (TTrivialMemoryPool::IsAllocationManaged(reinterpret_cast<unsigned int>(address), 0))
		return;
	if (s_bTrackSystemMemory)
		gExtendedSystemMemory.Free(address);



}
// Returns the size of a registered pool block, or 0. It doesn't know the allocations from Register().
unsigned int StdSystemMemTracker::GetSize(void* ptr) // FUNCTION: SHH 0x100fbe70
{
	if (!s_bTrackSystemMemory)
		return 0;
	for (int i = 0; i < gExtendedSystemMemory.m_nPoolNode; i++)
	{
		if (gExtendedSystemMemory.m_dPoolNode[i].m_pAddress == ptr)
			return gExtendedSystemMemory.m_dPoolNode[i].m_size;
	}
	return 0;






}

// Remembers the address and size of a memory pool block, so that GetSize() can find it.
void StdSystemMemTracker::RegistePoolMemory(void* address, unsigned int size) // FUNCTION: SHH 0x100fbed0
{
	if (!s_bTrackSystemMemory)
		return;


	ASSERT(gExtendedSystemMemory.m_nPoolNode < MAX_MEMPOOL_NODE);
	gExtendedSystemMemory.m_dPoolNode[gExtendedSystemMemory.m_nPoolNode].m_pAddress = address;
	gExtendedSystemMemory.m_dPoolNode[gExtendedSystemMemory.m_nPoolNode].m_size = size;
	gExtendedSystemMemory.m_nPoolNode++;


}
// Forgets a memory pool block.
void StdSystemMemTracker::UnRegisterPoolMemory(void* address) // FUNCTION: SHH 0x100fbf50
{
	if (!s_bTrackSystemMemory)
		return;

	for (int i = 0; i < gExtendedSystemMemory.m_nPoolNode; i++)
	{
		if (gExtendedSystemMemory.m_dPoolNode[i].m_pAddress == address)
		{
			gExtendedSystemMemory.m_nPoolNode--;
			for (int j = i; j < gExtendedSystemMemory.m_nPoolNode; j++)
				gExtendedSystemMemory.m_dPoolNode[j] = gExtendedSystemMemory.m_dPoolNode[j + 1];
		}
	}



}

// FUNCTION: SHH 0x100fc990 ?IsAllocationManaged@TTrivialMemoryPool@@SA_NIPAPAU1@@Z













