#include "RenderAPI.h"
#include "System/RndMemory.h"
#include "StdSimple.h"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include "StdAssert.h"
#include "StdThreading.h"
#include <stdio.h>
enum
{
	RND_STACK_BANKS = 256,
	RND_STACK_BUFFERS = 1,
	RND_STACK_BACKGROUND_BUFFER = 2,
	RND_MAX_HEAPS = 16,
	RND_POOLS_PER_BLOCK = 128
};
// One block of stack memory and how far it is filled.
struct TRndStackBank
{
	unsigned int m_dataAddress;
	unsigned int m_currDataAddress;
	unsigned int m_bankSize;

	void Clean()
	{
		m_dataAddress = 0;
		m_currDataAddress = 0;
		m_bankSize = 0;
	}
};
// Stack allocator for temporary render data; moves on to another bank of memory when one is full.
struct TRndMemoryData
{
	TRndStackBank m_poolBanks[RND_STACK_BANKS];
	TRndStackBank* m_pCurrentBank;
	unsigned int m_bankIndex;
	unsigned int m_bankSize;
	unsigned int m_pushDepth;

	TRndMemoryData() : m_pCurrentBank(0), m_bankIndex(0), m_bankSize(0), m_pushDepth(0) {}
	void Init(unsigned int bankSize, unsigned int preAllocSize);
	void Shutdown();
	void OnMapUnload();
	unsigned int _Alloc(unsigned int size, eRndStackAlignment alignment, unsigned int pushHdrSize, unsigned int pushHdrMask);
	void* Alloc(unsigned int size, eRndStackAlignment alignment);
	void* Push(unsigned int size, eRndStackAlignment alignment);
	void* Pop();

	void Clear()
	{
		m_pushDepth = 0;
		m_bankIndex = 0;
		m_pCurrentBank = m_poolBanks;
		m_pCurrentBank->m_currDataAddress = m_pCurrentBank->m_dataAddress;
	}
};

static TRndHeap* s_pHeaps[RND_MAX_HEAPS];
static unsigned int s_numHeaps = 0;
static unsigned int s_stackMainBuffer = 0;
static TRndHeap::TPoolBlock* s_pPreAllocatedBlocks = 0;
static TRndHeap::TPoolBlock* s_pFreePoolBlock = 0; static TRndHeap::TPoolBlock* s_pEmergencyAllocatedBlocks = 0;
static TRndMemoryData s_memoryInstance[RND_STACK_BUFFERS];






// Allocates the first bank, with preAllocSize bytes. Further banks get bankSize bytes each, but only when they
// are needed.
inline void TRndMemoryData::Init(unsigned int bankSize, unsigned int preAllocSize) // FUNCTION: SHH 0x11152d50
{
	Mem_PushCategory("Stack Pool", MEMORYGROUP_RENDERER_SYSTEM);
	m_bankSize = bankSize;
	m_bankIndex = 0;
	m_pushDepth = 0;

	for (unsigned int i = 0; i < RND_STACK_BANKS; ++i)
		m_poolBanks[i].Clean();

	unsigned int address = reinterpret_cast<unsigned int>(new char[preAllocSize]);
	m_pCurrentBank = m_poolBanks;
	m_pCurrentBank->m_dataAddress = address;
	m_pCurrentBank->m_currDataAddress = m_pCurrentBank->m_dataAddress;
	m_pCurrentBank->m_bankSize = preAllocSize;
	Mem_PopCategory("Stack Pool");
}




// Frees all banks.
inline void TRndMemoryData::Shutdown() // FUNCTION: SHH 0x11152e90
{
	for (unsigned int i = 0; i < RND_STACK_BANKS; ++i)
	{
		unsigned int address = m_poolBanks[i].m_dataAddress;
		if (address)
			delete[] reinterpret_cast<char*>(address);
		m_poolBanks[i].Clean();
	}
	m_pCurrentBank = m_poolBanks;
	m_pushDepth = 0;
}














// Frees the banks that were not allocated from the global heap, and empties the stack.
inline void TRndMemoryData::OnMapUnload() // FUNCTION: SHH 0x11152c60
{
	TRndStackBank* pBank = m_poolBanks;
	for (unsigned int i = 0; i < RND_STACK_BANKS; ++i)
	{
		if (pBank->m_dataAddress && !Mem_DataIsInGlobalHeap(reinterpret_cast<void*>(pBank->m_dataAddress)))
		{
			char* pData = reinterpret_cast<char*>(pBank->m_dataAddress);
			delete[] pData;
			pBank->m_dataAddress = 0;
			pBank->m_currDataAddress = 0;
		}
		++pBank;
	}
	Clear();
}




// Takes memory from the current bank. With a push header, the block's size and a check value are stored behind
// it for Pop. Returns the address, 0 when no memory is left, or -1 after moving to the next bank: then the
// caller has to try again.
inline unsigned int TRndMemoryData::_Alloc(unsigned int size, eRndStackAlignment alignment, unsigned int pushHdrSize, unsigned int pushHdrMask) // FUNCTION: SHH 0x11152f50
{
	unsigned int curAddr = m_pCurrentBank->m_currDataAddress;
	unsigned int alignedAddr = (curAddr + alignment) & ~alignment;
	unsigned int allocSize = alignedAddr - curAddr + size;
	unsigned int hdrAddr = (curAddr + allocSize + pushHdrMask) & ~pushHdrMask;
	allocSize = hdrAddr - curAddr + pushHdrSize;
	unsigned int usedBytes = curAddr + allocSize - m_pCurrentBank->m_dataAddress;




	ASSERTMSG(allocSize < m_pCurrentBank->m_bankSize, "Mem size too big!");


	if (usedBytes < m_pCurrentBank->m_bankSize)
	{
		unsigned int nextAddr = curAddr + allocSize;
		unsigned int* pPushSize = reinterpret_cast<unsigned int*>(nextAddr) - pushHdrSize / sizeof(unsigned int);
		unsigned int* pPushMagic = reinterpret_cast<unsigned int*>(nextAddr) - pushHdrSize / (2 * sizeof(unsigned int));
		*pPushMagic = 0xBADF000D;
		*pPushSize = allocSize;
		m_pCurrentBank->m_currDataAddress = nextAddr;
		return alignedAddr;
	}

	if (m_pCurrentBank - m_poolBanks == RND_STACK_BANKS - 1)
		return 0;
	++m_pCurrentBank;
	++m_bankIndex;

	if (m_pCurrentBank->m_dataAddress == 0)
	{
		Mem_PushCategory("Stack Pool", MEMORYGROUP_RENDERER_SYSTEM);
		unsigned int address = reinterpret_cast<unsigned int>(new char[m_bankSize]);
		m_pCurrentBank->m_bankSize = m_bankSize;
		m_pCurrentBank->m_dataAddress = address;
		Log(TErrorString("RND MEM WARNING: had to allocate an extra stack pool!"));
		Mem_PopCategory("Stack Pool");
		if (address == 0)
		{
			--m_pCurrentBank;
			--m_bankIndex;
			return 0;
		}
	}
	m_pCurrentBank->m_currDataAddress = m_pCurrentBank->m_dataAddress;
	return static_cast<unsigned int>(-1);
}























// Allocates memory that stays valid until the stack is cleared, or returns null when all banks are full.
// Earlier pushes can't be popped any more after this.
inline void* TRndMemoryData::Alloc(unsigned int size, eRndStackAlignment alignment) // FUNCTION: SHH 0x111532d0
{
	m_pushDepth = 0;
	unsigned int address = _Alloc(size, alignment, 0, 0);
	if (address == static_cast<unsigned int>(-1))
		return Alloc(size, alignment);
	return reinterpret_cast<void*>(address);
}





// Allocates memory that the matching Pop frees again. Returns null when all banks are full.
inline void* TRndMemoryData::Push(unsigned int size, eRndStackAlignment alignment) // FUNCTION: SHH 0x11153340
{
	enum { PushHeaderSize = 2 * sizeof(unsigned int), PushHeaderMask = PushHeaderSize - 1 };
	++m_pushDepth;
	unsigned int address = _Alloc(size, alignment, PushHeaderSize, PushHeaderMask);
	if (address == static_cast<unsigned int>(-1))
	{
		--m_pushDepth;
		return Push(size, alignment);
	}
	return reinterpret_cast<void*>(address);
}


// Frees the block that was pushed last, stepping back to the previous bank if needed, and returns the new top
// of the stack. Asserts when the check value behind the block was overwritten.
inline void* TRndMemoryData::Pop() // FUNCTION: SHH 0x111533d0
{
	ASSERTMSG(m_pushDepth, "Nothing to pop!");

	--m_pushDepth;

	if (m_pCurrentBank->m_currDataAddress == m_pCurrentBank->m_dataAddress)
	{

		ASSERTMSG(m_bankIndex > 0, "Nothing to pop!");

		--m_bankIndex;
		--m_pCurrentBank;
	}

	unsigned int* pPopSize = reinterpret_cast<unsigned int*>(m_pCurrentBank->m_currDataAddress) - 2;


	ASSERTMSG(pPopSize[1] == 0xBADF000D, "Stack pool has probably stomped itself!");

	unsigned int popSize = pPopSize[0];
	unsigned int newAddress = m_pCurrentBank->m_currDataAddress - popSize;
	m_pCurrentBank->m_currDataAddress = newAddress;
	return reinterpret_cast<void*>(newAddress);
}










// Always returns 0, because there is only one stack buffer.
static inline unsigned int GetStackBufferIndex()
{
	return 0;
}










































// Frees the stack banks outside the global heap and empties the stack. The heaps are told as well, but do
// nothing.
void TRndMemory::OnMapUnload() // FUNCTION: SHH 0x11151270
{
	for (int i = 0; i < RND_STACK_BUFFERS; ++i)
		s_memoryInstance[i].OnMapUnload();

	for (unsigned int i = 0; i < s_numHeaps; ++i)
		s_pHeaps[i]->OnMapUnload();
}































// Creates the stack pool with its first bank. A preAllocSize of 0 means bankSize.
void TRndStackPool::Init(unsigned int bankSize, unsigned int preAllocSize) // FUNCTION: SHH 0x111512e0
{
	if (preAllocSize == 0)
		preAllocSize = bankSize;

	unsigned int bgSize = preAllocSize;
	unsigned int mainSize = preAllocSize;
	for (int i = 0; i < RND_STACK_BUFFERS; ++i)
		s_memoryInstance[i].Init(bankSize, i == RND_STACK_BACKGROUND_BUFFER ? bgSize : mainSize);

	s_stackMainBuffer = 0;
}









// Frees all memory of the stack pool.
void TRndStackPool::Shutdown() // FUNCTION: SHH 0x11151360
{
	for (int i = 0; i < RND_STACK_BUFFERS; ++i)
		s_memoryInstance[i].Shutdown();
}



// Empties the stack pool: everything allocated or pushed so far becomes invalid. The banks are kept for reuse.
void TRndStackPool::Clear() // FUNCTION: SHH 0x111513a0
{
	unsigned int index = GetStackBufferIndex();
	if (index != RND_STACK_BACKGROUND_BUFFER)
	{
		s_stackMainBuffer = (s_stackMainBuffer + 1) & (RND_STACK_BUFFERS - 1);
		index = s_stackMainBuffer;
	}
	s_memoryInstance[index].Clear();
}





// Allocates temporary render memory that stays valid until the next Clear.
void* TRndStackPool::Alloc(const unsigned int size, const eRndStackAlignment alignment) // FUNCTION: SHH 0x11151420
{
	return s_memoryInstance[GetStackBufferIndex()].Alloc(size, alignment);
}

// Allocates temporary render memory that the matching Pop frees again.
void* TRndStackPool::Push(const unsigned int size, const eRndStackAlignment alignment) // FUNCTION: SHH 0x11151490
{
	return s_memoryInstance[GetStackBufferIndex()].Push(size, alignment);
}

// Frees the memory of the last Push and returns the new top of the stack.
void* TRndStackPool::Pop() // FUNCTION: SHH 0x111514c0
{
	return s_memoryInstance[GetStackBufferIndex()].Pop();
}


// Sets the totals to zero and forgets the heap's name. The old category entries stay in memory, but no longer
// count.
void TRndHeapDebugStats::Clear() // FUNCTION: SHH 0x111514e0
{
	m_memBudget = 0;
	m_memRemaining = 0;
	m_memFailed = 0;
	m_numFailedAllocations = 0;
	m_numCategoryStats = 0;
	m_name = 0;
	m_memPeak = 0;
}




// The memory categories one thread has opened, innermost last. Heap allocations are counted under the innermost
// one.
struct TRndHeapDebug
{
	const char* m_pNames[8];
	int m_depth;



	TRndHeapDebug()
	{
		m_pNames[0] = "UNKNOWN";
		m_depth = 0;
	}

	const char* GetName() { return m_pNames[m_depth]; }
};

static TRndHeapDebug s_threadCategories[16];

// Names the category under which this thread's TRndHeap allocations are counted until PopCategory. The name is
// not copied. At most seven categories can be open at once. No TRndHeap is created on PC, so nothing is
// counted.
void TRndHeap::PushCategory(const char* categoryName) // FUNCTION: SHH 0x11151540
{
	TRndHeapDebug& category = s_threadCategories[Threading_GetCurrentThreadIndex()];
	ASSERTMSG(category.m_depth < 7, "Stack too deep!");

	++category.m_depth;
	category.m_pNames[category.m_depth] = categoryName;
}



// Goes back to the category that was open before this thread's last PushCategory.
void TRndHeap::PopCategory() // FUNCTION: SHH 0x11151610
{
	TRndHeapDebug& category = s_threadCategories[Threading_GetCurrentThreadIndex()];
	ASSERTMSG(category.m_depth > 0, "Pop without push!");

	--category.m_depth;
}


// Prints the size, free memory and failed allocations of every heap. The category lines are broken: a stray %
// in their format puts each value in the wrong place.
void TRndHeap::DumpStats() // FUNCTION: SHH 0x111516d0
{
	for (unsigned int i = 0; i < s_numHeaps; ++i)
	{
		TRndHeapDebugStats* pDebugStats = &s_pHeaps[i]->m_debugStats;
		printf("\nHeap: %s\n", pDebugStats->m_name);
		printf("\tSize: %.2f MB\n", pDebugStats->m_memBudget / (1024.0 * 1024.0));
		printf("\tRemaining: %.2f MB\n", pDebugStats->m_memRemaining / (1024.0 * 1024.0));
		printf("\t%d failed allocations: %.2f MB\n\n", pDebugStats->m_numFailedAllocations, pDebugStats->m_memFailed / (1024.0 * 1024.0));
		for (unsigned int j = 0; j < pDebugStats->m_numCategoryStats; ++j)
			printf("\t\t%Category: %s, %d allocations totalling %.2f MB\n", pDebugStats->m_categoryStats[j].m_pName,
				pDebugStats->m_categoryStats[j].m_numAllocs, pDebugStats->m_categoryStats[j].m_allocSize / (1024.0 * 1024.0));
	}
}





// Adds the heap to the global list (16 at most) and names it after the thread's current memory category. It has
// no memory until Init.
TRndHeap::TRndHeap() // FUNCTION: SHH 0x11151830
{
	ASSERTMSG(s_numHeaps < RND_MAX_HEAPS, "Out of heap banks! Please increase.");




	s_pHeaps[s_numHeaps] = this;
	m_id = s_numHeaps++;
	m_baseAddress = 0;
	m_baseSize = 0;
	m_pDeadPoolTop = 0;
	m_pDeadPoolBottom = 0;
	m_pLivePool = 0;
	m_pThreadSafetyMutex = 0;
	m_debugStats.Clear();
	m_debugStats.m_name = s_threadCategories[Threading_GetCurrentThreadIndex()].GetName();
}


// Gives the heap's descriptor blocks back. The heap is not taken off the global list, so the list keeps a dead
// entry.
TRndHeap::~TRndHeap() // FUNCTION: SHH 0x111519c0
{
	{
		TMutexSectionLocker lock(m_pThreadSafetyMutex);
		Shutdown();
	}
	delete m_pThreadSafetyMutex;
}

// Takes over a block of memory as one large free area and creates the lock. The heap never frees this memory
// itself. hiZSize is not used.
void TRndHeap::Init(void* pHeapMem, unsigned int heapSize, unsigned int hiZSize) // FUNCTION: SHH 0x11151a80
{
	Mem_PushCategory("Rnd Heap", MEMORYGROUP_RENDERER_SYSTEM);
	m_baseAddress = reinterpret_cast<unsigned int>(pHeapMem);
	m_baseSize = heapSize;
	m_ppNewPoolBlock = &m_pPoolBlocks;
	m_pPoolBlocks = 0;
	TPoolBlock* pBlock = AllocPoolBlock();
	m_pDeadPoolBottom = pBlock->m_pPool;
	m_pLivePool = pBlock->m_pPool + 1;
	m_pDeadPoolBottom->m_heapID = static_cast<unsigned char>(m_id);
	m_pDeadPoolBottom->m_pNextFree = 0;
	m_pDeadPoolBottom->m_offset = m_baseAddress;
	m_pDeadPoolBottom->m_size = m_baseSize;
	m_pDeadPoolBottom->m_ppThis = &m_pDeadPoolBottom;
	m_ppDeadPool = &m_pDeadPoolBottom->m_pNextDead;
	if (!m_pThreadSafetyMutex)
		m_pThreadSafetyMutex = new TMutex;
	m_debugStats.m_memBudget = m_baseSize;
	m_debugStats.m_memRemaining = heapSize;
	m_debugStats.m_memFailed = 0;
	m_debugStats.m_numFailedAllocations = 0;
	m_debugStats.m_numCategoryStats = 0;
	m_debugStats.m_memPeak = 0;
	for (unsigned int i = 0; i < sizeof(m_debugStats.m_categoryStats) / sizeof(m_debugStats.m_categoryStats[0]); ++i)
		m_debugStats.m_categoryStats[i].Clear();
	Mem_PopCategory("Rnd Heap");
}





















// Does nothing when a map is unloaded.
void TRndHeap::OnMapUnload() // FUNCTION: SHH 0x11151c80
{
}














































































// Gives the descriptor blocks back and clears the main statistics. Everything allocated from the heap becomes
// invalid.
void TRndHeap::Shutdown() // FUNCTION: SHH 0x11151c90
{
	while (m_pPoolBlocks)
		FreePoolBlock(m_pPoolBlocks);

	m_pDeadPoolBottom = 0;
	m_pDeadPoolTop = 0;
	m_pLivePool = 0;
	m_debugStats.m_memBudget = 0;
	m_debugStats.m_memRemaining = 0;
	m_debugStats.m_memFailed = 0;
	m_debugStats.m_numFailedAllocations = 0;
}







// Empties the heap and starts again with the same memory. Everything allocated from it becomes invalid.
void TRndHeap::Reset() // FUNCTION: SHH 0x11151d10
{
	TMutexSectionLocker lock(m_pThreadSafetyMutex);
	Shutdown();
	Init(reinterpret_cast<void*>(m_baseAddress), m_baseSize, static_cast<unsigned int>(-1));
}





// Returns how many heaps have been created so far, including deleted ones.
unsigned int TRndHeap::GetNumHeaps() // FUNCTION: SHH 0x11151da0
{
	return s_numHeaps;
}
// Copies the statistics of one heap into debugStats.
void TRndHeap::GetHeapStats(unsigned int index, TRndHeapDebugStats& debugStats) // FUNCTION: SHH 0x11151db0
{
	ASSERTMSG(index < s_numHeaps, "Heap index out of range!");


	debugStats = s_pHeaps[index]->m_debugStats;
}
















// Finds a free area by the given policy (tightest fit, lowest or highest address), splits off what is needed
// and counts it for the thread's memory category. Returns null, and counts a failure, when nothing fits. Takes
// no lock itself. hiZSize and bAllocHiZ are not used.
inline TRndPool* TRndHeap::InternalAlloc(unsigned int size, unsigned int hiZSize, eRndStackAlignment alignment, eRndAllocationPolicy allocPolicy, bool bAllocHiZ) // FUNCTION: SHH 0x111536b0
{
	TRndPool* pPool = m_pDeadPoolBottom;
	TRndPool* pBestPool = 0;
	int bestRemainder = m_baseSize;
	unsigned int bestAlignedSize = size;

	switch (allocPolicy)
	{
	case RND_MEM_ALLOC_BESTFIT:
		while (pPool)
		{
			unsigned int address = pPool->m_offset;
			unsigned int alignAddress = (address + alignment) & ~alignment;
			unsigned int alignSize = alignAddress - address + size;
			int remainder = pPool->m_size - alignSize;
			if (remainder > -1 && remainder < bestRemainder)
			{
				pBestPool = pPool;
				bestRemainder = remainder;
				if (remainder == 0)
					break;
				bestAlignedSize = alignSize;
			}
			pPool = pPool->m_pNextDead;
		}
		break;

	case RND_MEM_ALLOC_FROMBOTTOM:
		{
			unsigned int bestBase = 0xFFFFFFFF;
			while (pPool)
			{
				unsigned int address = pPool->m_offset;
				unsigned int alignAddress = (address + alignment) & ~alignment;
				unsigned int alignSize = alignAddress - address + size;
				int remainder = pPool->m_size - alignSize;
				if (remainder > -1 && alignAddress < bestBase)
				{
					pBestPool = pPool;
					bestRemainder = remainder;
					bestAlignedSize = alignSize;
					bestBase = alignAddress;
				}
				pPool = pPool->m_pNextDead;
			}
		}
		break;

	case RND_MEM_ALLOC_FROMTOP:
		{
			unsigned int bestBase = 0;
			while (pPool)
			{
				unsigned int startAddress = pPool->m_offset;
				if (startAddress >= bestBase)
				{
					unsigned int poolSize = pPool->m_size;
					unsigned int endAddress = startAddress + poolSize;
					unsigned int alignAddress = (endAddress - size) & ~alignment;
					unsigned int alignedSize = endAddress - alignAddress;
					int remainder = pPool->m_size - alignedSize;
					if (remainder > -1)
					{
						pBestPool = pPool;
						bestAlignedSize = alignedSize;
						bestRemainder = remainder;
						bestBase = alignAddress;
					}
				}
				pPool = pPool->m_pNextDead;
			}
		}
		break;
	}

	if (pBestPool)
	{
		TRndPool* pNewPool;
		if (bestRemainder == 0)
		{
			*pBestPool->m_ppThis = pBestPool->m_pNextDead;
			if (pBestPool->m_pNextDead)
				pBestPool->m_pNextDead->m_ppThis = pBestPool->m_ppThis;
			else
				m_ppDeadPool = pBestPool->m_ppThis;
			pNewPool = pBestPool;
		}
		else
		{
			pNewPool = m_pLivePool;
			if (allocPolicy == RND_MEM_ALLOC_FROMTOP)
			{
				TRndPool* pNext = pBestPool->m_pNeighbourNext;
				pNewPool->m_offset = pBestPool->m_offset + bestRemainder;
				pNewPool->m_pNeighbourPrev = pBestPool;
				pNewPool->m_pNeighbourNext = pNext;
				if (pNext)
					pNext->m_pNeighbourPrev = pNewPool;
				pBestPool->m_pNeighbourNext = pNewPool;
			}
			else
			{
				TRndPool* pPrev = pBestPool->m_pNeighbourPrev;
				pNewPool->m_offset = pBestPool->m_offset;
				pNewPool->m_pNeighbourPrev = pPrev;
				pNewPool->m_pNeighbourNext = pBestPool;
				if (pPrev)
					pPrev->m_pNeighbourNext = pNewPool;
				pBestPool->m_offset += bestAlignedSize;
				pBestPool->m_pNeighbourPrev = pNewPool;
			}

			pNewPool->m_size = bestAlignedSize;
			pBestPool->m_size = bestRemainder;

			TRndPool* pNextFree = pNewPool->m_pNextFree;
			if (pNextFree)
				m_pLivePool = pNextFree;
			else
			{
				TPoolBlock* pNewBlock = AllocPoolBlock();
				m_pLivePool = pNewBlock->m_pPool;
			}
		}

		pNewPool->m_alignment = static_cast<unsigned short>(alignment);
		pNewPool->m_ppThis = 0;
		pNewPool->m_pNextFree = 0;
		pNewPool->m_pNextDead = 0;

		m_debugStats.m_memRemaining -= pNewPool->GetSize();
		unsigned int totalAllocated = m_debugStats.m_memBudget - m_debugStats.m_memRemaining;
		if (totalAllocated > m_debugStats.m_memPeak)
			m_debugStats.m_memPeak = totalAllocated;

		TRndHeapDebug& category = s_threadCategories[Threading_GetCurrentThreadIndex()];
		unsigned int catIndex;
		for (catIndex = 0; catIndex < m_debugStats.m_numCategoryStats; ++catIndex)
		{
			if (m_debugStats.m_categoryStats[catIndex].m_pName == category.GetName())
				break;
		}
		if (catIndex == m_debugStats.m_numCategoryStats)
		{
			m_debugStats.m_categoryStats[m_debugStats.m_numCategoryStats].m_pName = category.GetName();
			m_debugStats.m_categoryStats[m_debugStats.m_numCategoryStats].m_allocSize = 0;
			m_debugStats.m_numCategoryStats = (m_debugStats.m_numCategoryStats + 1) & 0x1F;
		}
		pNewPool->m_pCategoryStats = &m_debugStats.m_categoryStats[catIndex];
		pNewPool->m_pCategoryStats->m_allocSize += pNewPool->m_size;
		++pNewPool->m_pCategoryStats->m_numAllocs;
		pNewPool->m_numRefs = 0;
		return pNewPool;
	}

	m_debugStats.m_memFailed += size;
	++m_debugStats.m_numFailedAllocations;
	return 0;
}




















































































































































































































































































































// Allocates a piece of the heap under the heap's lock. Returns null when no free area is large enough.
TRndPool* TRndHeap::Alloc(unsigned int size, eRndStackAlignment alignment, eRndAllocationPolicy allocPolicy) // FUNCTION: SHH 0x11151e70
{
	TMutexSectionLocker lock(m_pThreadSafetyMutex);
	return InternalAlloc(size, 0, alignment, allocPolicy, false);
}

// Drops one reference. When none is left, the piece goes back to its heap and is joined with free neighbours. A
// piece without references is freed at once.
void TRndPool::Free() // FUNCTION: SHH 0x11151f10
{
	if (m_numRefs)
		--m_numRefs;


	if (!m_numRefs)
	{
		m_numRefs = 0;

		TRndHeap* pHeap = s_pHeaps[m_heapID];

		TMutexSectionLocker __aMutexLocker__(pHeap->m_pThreadSafetyMutex);


		TRndPool* pPrev = m_pNeighbourPrev;
		TRndPool* pNext = m_pNeighbourNext;



		pHeap->m_debugStats.m_memRemaining += GetSize();

		--m_pCategoryStats->m_numAllocs;
		m_pCategoryStats->m_allocSize -= m_size;
		m_pCategoryStats = 0;


		if (pPrev && pPrev->m_ppThis)
		{


			if (pNext && pNext->m_ppThis)
			{


				TRndPool* pNextNext = pNext->m_pNeighbourNext;
				if (pNextNext)
				{
					pNextNext->m_pNeighbourPrev = pPrev;
				}



				pPrev->m_pNeighbourNext = pNextNext;
				pPrev->m_size = m_size + pNext->m_size + pPrev->m_size;


				*pNext->m_ppThis = pNext->m_pNextDead;
				if (pNext->m_pNextDead)
					pNext->m_pNextDead->m_ppThis = pNext->m_ppThis;
				else
					pHeap->m_ppDeadPool = pNext->m_ppThis;


				pNext->m_pNextDead = 0;
				pNext->m_pNeighbourPrev = reinterpret_cast<TRndPool*>(0xCDCDCDCD);
				pNext->m_pNeighbourNext = reinterpret_cast<TRndPool*>(0xCDCDCDCD);
				pNext->m_ppThis = 0;
				pNext->m_pNextFree = pHeap->m_pLivePool;
				pHeap->m_pLivePool = pNext;
			}
			else
			{
				pPrev->m_pNeighbourNext = pNext;
				pPrev->m_size += m_size;
				if (pNext)
				{
					pNext->m_pNeighbourPrev = pPrev;
				}
			}

			m_pNeighbourPrev = reinterpret_cast<TRndPool*>(0xCDCDCDCD);
			m_pNeighbourNext = reinterpret_cast<TRndPool*>(0xCDCDCDCD);
			m_ppThis = 0;
			m_pNextFree = pHeap->m_pLivePool;
			pHeap->m_pLivePool = this;
			return;
		}
		else if (pNext && pNext->m_ppThis)
		{


			TRndPool* pNextNext = pNext->m_pNeighbourNext;
			if (pNextNext)
			{
				pNextNext->m_pNeighbourPrev = this;
			}


			m_pNeighbourNext = pNextNext;
			m_size += pNext->m_size;


			*pNext->m_ppThis = pNext->m_pNextDead;
			if (pNext->m_pNextDead)
				pNext->m_pNextDead->m_ppThis = pNext->m_ppThis;
			else
				pHeap->m_ppDeadPool = pNext->m_ppThis;


			pNext->m_pNextDead = 0;
			pNext->m_pNeighbourPrev = reinterpret_cast<TRndPool*>(0xCDCDCDCD);
			pNext->m_pNeighbourNext = reinterpret_cast<TRndPool*>(0xCDCDCDCD);
			pNext->m_ppThis = 0;
			pNext->m_pNextFree = pHeap->m_pLivePool;
			pHeap->m_pLivePool = pNext;
		}

		m_ppThis = pHeap->m_ppDeadPool;
		*pHeap->m_ppDeadPool = this;
		pHeap->m_ppDeadPool = &m_pNextDead;
	}
}

































































































// Allocates the descriptors for heap pieces in advance, in blocks of 128 that all heaps share. The number is
// rounded down to whole blocks, but at least one block is made for any number above 0. With 0 nothing is
// allocated.
void TRndHeap::InitPreAllocated(unsigned int numHandles) // FUNCTION: SHH 0x11152280
{
	unsigned int numBlocks = numHandles / RND_POOLS_PER_BLOCK;
	if (numBlocks == 0 && numHandles)
		++numBlocks;
	if (numBlocks)
	{
		Mem_PushCategory("Rnd Heap", MEMORYGROUP_RENDERER_SYSTEM);
		s_pPreAllocatedBlocks = new TPoolBlock[numBlocks];
		Mem_PopCategory("Rnd Heap");

		TPoolBlock* pBlock = s_pPreAllocatedBlocks;
		for (unsigned int i = 0; i < numBlocks - 1; ++i)
		{
			TPoolBlock* pNext = pBlock + 1;
			pBlock->m_pNextFree = pNext;
			pBlock = pNext;
		}
		s_pFreePoolBlock = s_pPreAllocatedBlocks;
	}
}








// Frees the blocks from InitPreAllocated. Heaps that still use them become invalid.
void TRndHeap::ShutdownPreAllocated() // FUNCTION: SHH 0x111523d0
{
	delete[] s_pPreAllocatedBlocks;
	s_pPreAllocatedBlocks = 0;
	s_pFreePoolBlock = 0;
}

// Takes a block of 128 descriptors from the shared free list and adds it to this heap. If the list is empty, it
// calls Abort and then allocates one more block.
TRndHeap::TPoolBlock* TRndHeap::AllocPoolBlock() // FUNCTION: SHH 0x11152420
{
	if (!s_pFreePoolBlock)
	{
		Abort("Had to allocate a new rnd heap block pool! Bad! Please increase initial allocation");
		Mem_PushCategory("Emergency Rnd Heap", MEMORYGROUP_RENDERER_SYSTEM);
		s_pFreePoolBlock = new TPoolBlock;
		Mem_PopCategory("Emergency Rnd Heap");
	}
	TPoolBlock* pBlock = s_pFreePoolBlock;
	s_pFreePoolBlock = s_pFreePoolBlock->m_pNextFree;

	for (unsigned int i = 0; i < RND_POOLS_PER_BLOCK; ++i)
	{
		pBlock->m_pPool[i].Reset();
		pBlock->m_pPool[i].m_heapID = static_cast<unsigned char>(m_id);
		pBlock->m_pPool[i].m_pNextFree = &pBlock->m_pPool[i + 1];
	}
	pBlock->m_pPool[RND_POOLS_PER_BLOCK - 1].m_pNextFree = 0;
	pBlock->m_pNext = 0;
	pBlock->m_ppThis = m_ppNewPoolBlock;
	*m_ppNewPoolBlock = pBlock;
	m_ppNewPoolBlock = &pBlock->m_pNext;
	return pBlock;
}












// Takes a descriptor block off this heap and returns it to the shared free list.
void TRndHeap::FreePoolBlock(TRndHeap::TPoolBlock* pBlock) // FUNCTION: SHH 0x111525e0
{
	TPoolBlock* pNext = pBlock->m_pNext;
	if (pNext)
		pNext->m_ppThis = pBlock->m_ppThis;
	else
		m_ppNewPoolBlock = pBlock->m_ppThis;
	*pBlock->m_ppThis = pNext;
	pBlock->m_pNextFree = s_pFreePoolBlock;
	s_pFreePoolBlock = pBlock;
}







// Allocates the block's 128 descriptors.
TRndHeap::TPoolBlock::TPoolBlock() // FUNCTION: SHH 0x11152640
{
	m_pPool = new TRndPool[RND_POOLS_PER_BLOCK];
	m_pNext = 0;
	m_pNextFree = 0;
}

// Frees the block's descriptors; does nothing for a null pointer.
TRndHeap::TPoolBlock::~TPoolBlock() // FUNCTION: SHH 0x11152700
{
	if (this)
	{
		delete[] m_pPool;
		m_pPool = 0;
	}
}





// The PC allocator resets each descriptor before linking it into a pool.
inline void TRndPool::Reset() // FUNCTION: SHH 0x11153ce0
{
	m_offset = 0;
	m_size = 0;
	m_alignment = RND_MEM_ALIGN_1;
	m_numRefs = 0;
	m_heapID = static_cast<unsigned char>(-1);
	m_pNextFree = 0;
	m_ppThis = 0;
	m_pNextDead = 0;
	m_pNeighbourPrev = 0;
	m_pNeighbourNext = 0;
	m_pCategoryStats = 0;
}

// FUNCTION: SHH 0x11153680 ??1TMutexSectionLocker@@QAE@XZ
// FUNCTION: SHH 0x11153c50 ??_ETPoolBlock@TRndHeap@@QAEPAXI@Z
