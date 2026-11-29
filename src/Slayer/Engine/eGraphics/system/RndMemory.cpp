#include "RndMemory.h"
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
static unsigned int s_numHeaps;
static unsigned int s_stackMainBuffer;
static TRndHeap::TPoolBlock* s_pPreAllocatedPoolBlocks;
static TRndHeap::TPoolBlock* s_pFreePoolBlock;
static TRndMemoryData s_memoryInstance[RND_STACK_BUFFERS];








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















inline void TRndMemoryData::OnMapUnload() // STUB: SHH 0x11152c60 // Recover stale bank cleanup and bank-selection order.
{
	TRndStackBank* pBank = m_poolBanks;
	for (unsigned int i = 0; i < RND_STACK_BANKS; ++i)
	{
		if (pBank->m_dataAddress && !Mem_DataIsInGlobalHeap(reinterpret_cast<void*>(pBank->m_dataAddress)))
		{
			delete[] reinterpret_cast<char*>(pBank->m_dataAddress);
			pBank->m_dataAddress = 0;
			pBank->m_currDataAddress = 0;
		}
		++pBank;
	}
	Clear();
}








inline unsigned int TRndMemoryData::_Alloc(unsigned int size, eRndStackAlignment alignment, unsigned int pushHdrSize, unsigned int pushHdrMask) // STUB: SHH 0x11152f50 // Recover push-header address calculation and bank rollover.
{
	unsigned int currAddr = m_pCurrentBank->m_currDataAddress;
	unsigned int alignedAddr = (currAddr + alignment) & ~alignment;
	unsigned int allocSize = alignedAddr - currAddr + size;
	unsigned int pushAddr = (currAddr + allocSize + pushHdrMask) & ~pushHdrMask;
	allocSize = pushAddr - currAddr + pushHdrSize;
	unsigned int bankUsed = currAddr + allocSize - m_pCurrentBank->m_dataAddress;




	ASSERTMSG(allocSize < m_pCurrentBank->m_bankSize, "Mem size too big!");


	if (bankUsed < m_pCurrentBank->m_bankSize)
	{
		unsigned int nextAddr = currAddr + allocSize;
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
		Log("RND MEM WARNING: had to allocate an extra stack pool!");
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

























inline void* TRndMemoryData::Alloc(unsigned int size, eRndStackAlignment alignment) // STUB: SHH 0x111532d0 // Recover the inline stack frame for allocation and retry.
{
	m_pushDepth = 0;
	unsigned int address = _Alloc(size, alignment, 0, 0);
	if (address == static_cast<unsigned int>(-1))
		return Alloc(size, alignment);
	return reinterpret_cast<void*>(address);
}






inline void* TRndMemoryData::Push(unsigned int size, eRndStackAlignment alignment) // STUB: SHH 0x11153340 // Recover the inline stack frame for push bookkeeping and retry.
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




inline void* TRndMemoryData::Pop() // STUB: SHH 0x111533d0 // Recover the push-header access and Pop temporary layout.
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
	unsigned int address = m_pCurrentBank->m_currDataAddress - popSize;
	m_pCurrentBank->m_currDataAddress = address;
	return reinterpret_cast<void*>(address);
}











static inline unsigned int GetStackBufferIndex()
{
	return 0;
}












































void TRndMemory::OnMapUnload() // STUB: SHH 0x11151270 // Recover the inline stack frame around the heap and bank loops.
{
	for (int i = 0; i < RND_STACK_BUFFERS; ++i)
		s_memoryInstance[i].OnMapUnload();

	for (unsigned int i = 0; i < s_numHeaps; ++i)
		s_pHeaps[i]->OnMapUnload();
}
































void TRndStackPool::Init(unsigned int bankSize, unsigned int preAllocSize) // STUB: SHH 0x111512e0 // Recover the stack pool initialization frame and assertion.
{
	if (preAllocSize == 0)
		preAllocSize = bankSize;

	unsigned int backgroundSize = preAllocSize;
	unsigned int mainSize = preAllocSize;
	for (int i = 0; i < RND_STACK_BUFFERS; ++i)
		s_memoryInstance[i].Init(bankSize, i == RND_STACK_BACKGROUND_BUFFER ? backgroundSize : mainSize);

	s_stackMainBuffer = 0;
}










void TRndStackPool::Shutdown() // FUNCTION: SHH 0x11151360
{
	for (int i = 0; i < RND_STACK_BUFFERS; ++i)
		s_memoryInstance[i].Shutdown();
}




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






void* TRndStackPool::Alloc(const unsigned int size, const eRndStackAlignment alignment) // STUB: SHH 0x11151420 // Recover the stack-buffer selection and allocation frame.
{
	return s_memoryInstance[GetStackBufferIndex()].Alloc(size, alignment);
}


void* TRndStackPool::Push(const unsigned int size, const eRndStackAlignment alignment) // STUB: SHH 0x11151490 // Recover the inline stack frame for stack-buffer selection.
{
	return s_memoryInstance[GetStackBufferIndex()].Push(size, alignment);
}


void* TRndStackPool::Pop() // FUNCTION: SHH 0x111514c0
{
	return s_memoryInstance[GetStackBufferIndex()].Pop();
}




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




struct TRndHeapDebug
{
	const char* m_pNames[8];
	int m_depth;

	TRndHeapDebug() : m_depth(0) { m_pNames[0] = 0; }
	const char* GetName() { return m_pNames[m_depth]; }
};

static TRndHeapDebug s_threadCategories[16];













void TRndHeap::PushCategory(const char* categoryName) // FUNCTION: SHH 0x11151540
{
	TRndHeapDebug& category = s_threadCategories[Threading_GetCurrentThreadIndex()];
	ASSERTMSG(category.m_depth < 7, "Stack too deep!");

	++category.m_depth;
	category.m_pNames[category.m_depth] = categoryName;
}




void TRndHeap::PopCategory() // FUNCTION: SHH 0x11151610
{
	TRndHeapDebug& category = s_threadCategories[Threading_GetCurrentThreadIndex()];
	ASSERTMSG(category.m_depth > 0, "Pop without push!");

	--category.m_depth;
}




void TRndHeap::DumpStats() // STUB: SHH 0x111516d0 // Recover the heap statistics reporting format and accumulator lifetimes.
{
	const float bytesPerMB = 1024.0f * 1024.0f;
	for (unsigned int i = 0; i < s_numHeaps; ++i)
	{
		TRndHeapDebugStats& stats = s_pHeaps[i]->m_debugStats;
		printf("\nHeap: %s\n", stats.m_name);
		printf("\tSize: %.2f MB\n", stats.m_memBudget / bytesPerMB);
		printf("\tRemaining: %.2f MB\n", stats.m_memRemaining / bytesPerMB);
		printf("\t%d failed allocations: %.2f MB\n\n", stats.m_numFailedAllocations, stats.m_memFailed / bytesPerMB);
		for (unsigned int j = 0; j < stats.m_numCategoryStats; ++j)
			printf("\t\t%Category: %s, %d allocations totalling %.2f MB\n", stats.m_categoryStats[j].m_pName,
				stats.m_categoryStats[j].m_numAllocs, stats.m_categoryStats[j].m_allocSize / bytesPerMB);
	}
}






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




TRndHeap::~TRndHeap() // FUNCTION: SHH 0x111519c0
{
	{
		TMutexSectionLocker lock(m_pThreadSafetyMutex);
		Shutdown();
	}
	delete m_pThreadSafetyMutex;
}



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






















void TRndHeap::OnMapUnload() // FUNCTION: SHH 0x11151c80
{
}
















































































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








void TRndHeap::Reset() // FUNCTION: SHH 0x11151d10
{
	TMutexSectionLocker lock(m_pThreadSafetyMutex);
	Shutdown();
	Init(reinterpret_cast<void*>(m_baseAddress), m_baseSize, static_cast<unsigned int>(-1));
}






unsigned int TRndHeap::GetNumHeaps() // FUNCTION: SHH 0x11151da0
{
	return s_numHeaps;
}

void TRndHeap::GetHeapStats(unsigned int index, TRndHeapDebugStats& debugStats) // FUNCTION: SHH 0x11151db0
{
	ASSERTMSG(index < s_numHeaps, "Heap index out of range!");


	debugStats = s_pHeaps[index]->m_debugStats;
}



















// STUB: SHH 0x111536b0 // Recover the heap's policy-based aligned free-pool search and splitting.





















































































































































































































































































































TRndPool* TRndHeap::Alloc(unsigned int size, eRndStackAlignment alignment, eRndAllocationPolicy allocPolicy) // STUB: SHH 0x11151e70 // Recover allocation-policy checks and the call to InternalAlloc.
{
	TMutexSectionLocker lock(m_pThreadSafetyMutex);
	return InternalAlloc(size, 0, alignment, allocPolicy, false);
}



// STUB: SHH 0x11151f10 // Recover pool coalescing and sorted-list reinsertion.




































































































void TRndHeap::InitPreAllocated(unsigned int numHandles) // FUNCTION: SHH 0x11152280
{
	unsigned int numBlocks = numHandles / RND_POOLS_PER_BLOCK;
	if (numBlocks == 0 && numHandles)
		++numBlocks;
	if (numBlocks)
	{
		Mem_PushCategory("Rnd Heap", MEMORYGROUP_RENDERER_SYSTEM);
		s_pPreAllocatedPoolBlocks = new TPoolBlock[numBlocks];
		Mem_PopCategory("Rnd Heap");

		TPoolBlock* pBlock = s_pPreAllocatedPoolBlocks;
		for (unsigned int i = 0; i < numBlocks - 1; ++i)
		{
			TPoolBlock* pNext = pBlock + 1;
			pBlock->m_pNextFree = pNext;
			pBlock = pNext;
		}
		s_pFreePoolBlock = s_pPreAllocatedPoolBlocks;
	}
}









void TRndHeap::ShutdownPreAllocated() // FUNCTION: SHH 0x111523d0
{
	delete[] s_pPreAllocatedPoolBlocks;
	s_pPreAllocatedPoolBlocks = 0;
	s_pFreePoolBlock = 0;
}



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








TRndHeap::TPoolBlock::TPoolBlock() // FUNCTION: SHH 0x11152640
{
	m_pPool = new TRndPool[RND_POOLS_PER_BLOCK];
	m_pNext = 0;
	m_pNextFree = 0;
}


TRndHeap::TPoolBlock::~TPoolBlock() // FUNCTION: SHH 0x11152700
{
	if (this)
	{
		delete[] m_pPool;
		m_pPool = 0;
	}
}





// The PC allocator resets each descriptor before linking it into a pool.
void TRndPool::Reset() // FUNCTION: SHH 0x11153ce0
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
