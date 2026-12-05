#include "StdMem_util.h"
#include "StdTrivialMemoryPool.h"
#include "StdAssert.h"
#include "StdMem_Track.h"

static bool s_bTrackSystemMemory;
static TSystemMemoryTracker gExtendedSystemMemory;
static unsigned int g_systemMemoryAllocatedBytes; // guess: aggregate byte counter for system allocations.






































TSystemMemoryTracker::TSystemMemoryTracker()
	: m_nNodeAllocatedLists(0), m_pFree(0), m_nAllocated(0), m_sequentialCount(0), m_nPoolNode(0), m_initialized(false)
{
}





void TSystemMemoryTracker::CreateFreeBlocks() // FUNCTION: SHH 0x100fc150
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
inline void TSystemMemoryTracker::Init() // STUB: SHH 0x100fc0d0 // Open. The hash initialization agrees, but the retail stack frame is larger.
{
	m_initialized = true;
	m_nAllocated = 0;
	m_sequentialCount = 1;
	for (int i = 0; i < SYSTEM_MEMORY_HASH_BUCKETS; i++)
		m_hashTable[i] = 0;

	CreateFreeBlocks();
}


void TSystemMemoryTracker::Query(short minIndex, short maxIndex, bool (*cbfn)(int, short, short), bool (*cbfn_extended)(int, short, short, const char*, int)) // FUNCTION: SHH 0x100fc250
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
void TSystemMemoryTracker::LogCat(const TMemoryCategory* pCat) // STUB: SHH 0x100fc380 // Open. The per-category logging loop still needs the retail formatting and counters.
{
	// Per-category allocation totals and log formatting still need reconstruction.








}
void TSystemMemoryTracker::LogGroup(const TMemoryGroup, bool) // STUB: SHH 0x100fc4b0 // Open. The group logging loop still needs the retail aggregation and formatting.
{
	// Per-group totals and refinement filtering still need reconstruction.





























}
inline void TSystemMemoryTracker::Allocate(unsigned int size, void* pBuffer) // STUB: SHH 0x100fc7a0 // Open. The tracking path still differs in its bucket and reentry checks.
{
	if (!m_initialized)
		Init();
	if (!m_pFree)
		CreateFreeBlocks();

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

	if (pNode->m_pCategory)
	{
		unsigned int alignedSize = (size + 31) & ~15;
		pNode->m_pCategory->current += alignedSize;
		pNode->m_pCategory->countAllocs++;
		pNode->m_pCategory->systemAlloc_bytes += alignedSize;
		pNode->m_pCategory->systemAlloc_count++;
	}
	g_systemMemoryAllocatedBytes += (size + 31) & ~15;
	m_nAllocated++;











}
void TSystemMemoryTracker::Free(void* pBuffer) // STUB: SHH 0x100fca30 // Open. The free-list unlink and tracker counter updates still need reconstruction.
{



































}






void StdSystemMemTracker::Enable(bool enable) // STUB: SHH 0x100fbc40 // Open. The enable flag update agrees, but the retail wrapper reserves additional stack space.
{
	s_bTrackSystemMemory = enable;
	if (s_bTrackSystemMemory)
		gExtendedSystemMemory.Init();

}



void StdSystemMemTracker::Init() // STUB: SHH 0x100fbc70 // Open. The wrapped call agrees, but the retail wrapper reserves additional stack space.
{
	if (s_bTrackSystemMemory) gExtendedSystemMemory.Init();
}



void StdSystemMemTracker::QueryRefinementCategory(short minIndex, short maxIndex, bool (*cbfn)(int, short, short), bool (*cbfn_extended)(int, short, short, const char*, int)) // STUB: SHH 0x100fbc90 // Open. The callback dispatch agrees, but the retail wrapper reserves additional stack space.
{
	if (s_bTrackSystemMemory) gExtendedSystemMemory.Query(minIndex, maxIndex, cbfn, cbfn_extended);
}



void StdSystemMemTracker::LogSystem(const TMemoryCategory* pCat) // STUB: SHH 0x100fbcd0 // Open. The category logging call agrees, but the retail wrapper reserves additional stack space.
{
	if (s_bTrackSystemMemory) gExtendedSystemMemory.LogCat(pCat);
}


void StdSystemMemTracker::LogSystem(TMemoryGroup group, bool refinedMemory) // STUB: SHH 0x100fbd00 // Open. The group logging call agrees, but the retail wrapper reserves additional stack space.
{
	if (s_bTrackSystemMemory) gExtendedSystemMemory.LogGroup(group, refinedMemory);
}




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


bool StdSystemMemTracker::Register(void* address, unsigned int size) // STUB: SHH 0x100fbdf0 // Open. The pool check and registration calls agree, but the retail wrapper reserves additional stack space.
{
	if (TTrivialMemoryPool::GetActiveMemoryPool())
		return true;
	if (s_bTrackSystemMemory)
		gExtendedSystemMemory.Allocate(size, address);
	return true;




}

void StdSystemMemTracker::UnRegister(void* address) // STUB: SHH 0x100fbe30 // Open. The pool check and unregister call agree, but the retail wrapper reserves additional stack space.
{
	if (TTrivialMemoryPool::IsAllocationManaged(reinterpret_cast<unsigned int>(address), 0))
		return;
	if (s_bTrackSystemMemory)
		gExtendedSystemMemory.Free(address);



}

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


void StdSystemMemTracker::RegistePoolMemory(void* address, unsigned int size) // FUNCTION: SHH 0x100fbed0
{
	if (!s_bTrackSystemMemory)
		return;


	ASSERT(gExtendedSystemMemory.m_nPoolNode < MAX_MEMPOOL_NODE);
	gExtendedSystemMemory.m_dPoolNode[gExtendedSystemMemory.m_nPoolNode].m_pAddress = address;
	gExtendedSystemMemory.m_dPoolNode[gExtendedSystemMemory.m_nPoolNode].m_size = size;
	gExtendedSystemMemory.m_nPoolNode++;


}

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

bool TTrivialMemoryPool::IsAllocationManaged(unsigned int address, TTrivialMemoryPool** ppOwner) // FUNCTION: SHH 0x100fc990
{
	for (unsigned int i = 0; i < s_nBoundedMemory; i++)
	{
		if (address >= s_dBoundedMemory[i][0] && address < s_dBoundedMemory[i][1])
		{
			s_dInstances[i]->m_overview.m_frees++;
			if (ppOwner)
				*ppOwner = s_dInstances[i];
			return true;
		}
	}
	return false;
}
