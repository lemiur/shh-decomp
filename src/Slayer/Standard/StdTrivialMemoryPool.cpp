// StdTrivialMemoryPool.cpp -- bounded pools, per-thread selection and memory accounting.
#include "StdTrivialMemoryPool.h"
#include "StdDynArray.hpp"
#include "StdCriticalSection.h"
#include "StdFile.h"
#include "StdFileName.h"
#include "StdSimple.h"
#include "../StdOS/StdThreading.h"
#include "StdMathTrig.h"
enum
{
	MAX_EXISTING_MEM_POOL = 64,
	MAX_POOL_THREAD_LINKS = 10,
	MAX_POOL_STACK_LEVELS = 8,
	MAX_STREAM_ASSET = 512,
	ALLOCATION_HEADER = 0xbb
};

TTrivialMemoryPool* TTrivialMemoryPool::s_dInstances[64]; // GLOBAL: SHH 0x11a72038
unsigned int TTrivialMemoryPool::s_dBoundedMemory[64][2]; // GLOBAL: SHH 0x11a71e38
unsigned int TTrivialMemoryPool::s_nBoundedMemory = 0; // GLOBAL: SHH 0x11a721b8
TTrivialMemoryPool::TPoolThreadLink TTrivialMemoryPool::s_dPoolThreadLinks[10]; // GLOBAL: SHH 0x11a721c8
unsigned int TTrivialMemoryPool::s_nPoolThreadLinks = 0; // GLOBAL: SHH 0x11a721bc
bool TTrivialMemoryPool::s_measurePeak = false; // GLOBAL: SHH 0x11a721c0
unsigned int TTrivialMemoryPool::s_dMeasureBytes[32]; // GLOBAL: SHH 0x11a72138
int TTrivialMemoryPool::s_iMaxMeasureSegment = -1; // GLOBAL: SHH 0x118e22c8
unsigned int TTrivialMemoryPool::s_iBytesForSingleSegmentAtScale1 = 0; // GLOBAL: SHH 0x11a721c4





























































// Switches the use of memory pools on or off for the calling thread. Calls nest, so each "on" needs an "off" of
// its own. Returns whether pools were in use before the call.
bool TTrivialMemoryPool::SetActive(bool bActive) // FUNCTION: SHH 0x100ff850
{

	bool bWasActive = false;
	int threadId = Threading_GetCurrentThreadIndex();
	// NOTE: The original retains the thread-link count after switching to indexed lookup.
	unsigned int nLinks = s_nPoolThreadLinks;
	TPoolThreadLink* pLink = &s_dPoolThreadLinks[threadId];
	bWasActive = pLink->nActiveCount > 0;

	if (bActive)
	{
		ASSERTMSG(pLink->nActiveCount < 64, "Someone's missing a TTrivialMemoryPool::Disable()");
		++pLink->nActiveCount;
	}
	else
	{
		ASSERTMSG(pLink->nActiveCount > 0, "Disable()'ing a TTrivialMemoryPool that hasn't been Enable()'d.");
		--pLink->nActiveCount;
	}

	return bWasActive;
}


// Lets the calling thread allocate from its current pool until the matching Disable(). Returns whether pools
// were already in use.
bool TTrivialMemoryPool::Enable() // FUNCTION: SHH 0x100ff9b0
{



	return SetActive(true);
}


// Returns true while the calling thread may allocate from pools; it need not have a current pool.
bool TTrivialMemoryPool::IsEnabled() // FUNCTION: SHH 0x100ff9c0
{
	int threadId = Threading_GetCurrentThreadIndex();

	TPoolThreadLink* pLink = &s_dPoolThreadLinks[threadId];
	return pLink->nActiveCount > 0;
}

// Ends one Enable() of the calling thread. Pools stay in use while an outer Enable() is open. Returns whether
// they were in use before.
bool TTrivialMemoryPool::Disable() // FUNCTION: SHH 0x100ff9f0
{




	return SetActive(false);
}


// Makes a pool the current one of the calling thread until PopMemoryPool(). It only takes effect while pools
// are enabled. Push null to use the normal heap for a while.
void TTrivialMemoryPool::PushMemoryPool(TTrivialMemoryPool* pPool) // FUNCTION: SHH 0x100ffa00
{






	int threadId = Threading_GetCurrentThreadIndex();

	PushPoolThreadLink(pPool, threadId);
}


// Goes back to the pool that was current before the last PushMemoryPool() of the calling thread.
void TTrivialMemoryPool::PopMemoryPool() // FUNCTION: SHH 0x100ffa20
{
	int threadId = Threading_GetCurrentThreadIndex();

	PopPoolThreadLink(threadId);
}

// Returns the pool that the calling thread allocates from now, or null if pools are disabled, none is set, or
// more than 7 are pushed on top of each other.
TTrivialMemoryPool* TTrivialMemoryPool::GetActiveMemoryPool() // FUNCTION: SHH 0x100ffa40
{
	int threadId = Threading_GetCurrentThreadIndex();

	// NOTE: The original retains the count from the former thread-link lookup.
	unsigned int nLinks = s_nPoolThreadLinks;
	TPoolThreadLink* pLink = &s_dPoolThreadLinks[threadId];
	if (pLink->nActiveCount > 0 && pLink->stackLevel < MAX_POOL_STACK_LEVELS)
		return pLink->pPool[pLink->stackLevel];

	return 0;


}
// Returns how many more pools can be initialized before the limit of 64 is reached.
int TTrivialMemoryPool::Query_RemainingAllocatablePools() // FUNCTION: SHH 0x100ffa90
{
	return MAX_EXISTING_MEM_POOL - s_nBoundedMemory;
}


// Records the peak memory use of a pool for one streaming segment (0 to 31), to be reported by
// MeasureMemory_Output(). The peak is only measured while s_measurePeak is set, and no code sets it.
void TTrivialMemoryPool::MeasureMemory(TTrivialMemoryPool* pPool, int iSegment) // FUNCTION: SHH 0x100ffaa0
{

	static bool bInitialized = false;
	if (!bInitialized)
	{
		bInitialized = true;
		MemSet(s_dMeasureBytes, 0, sizeof(s_dMeasureBytes));
	}

	unsigned int size = pPool->Query_MinimumSize();
	s_dMeasureBytes[iSegment] = size;
	if (iSegment > s_iMaxMeasureSegment)
		s_iMaxMeasureSegment = iSegment;
}

// Returns the first three decimals of a number, rounded up, as an integer from 0 to 999.
static int S_Get3DigitFloat(float f) // FUNCTION: SHH 0x10100450 static S_Get3DigitFloat
{
	int ver_int = static_cast<int>(f * 1000);
	if (static_cast<float>(ver_int) < f * 1000)
		++ver_int;
	return ver_int % 1000;
}

// Writes the streaming segment sizes to a file. The proposed scale is useless: its base size is never set.
void TTrivialMemoryPool::MeasureMemory_Output(const TFileName& filename) // FUNCTION: SHH 0x100ffb00
{






	ASSERT(s_iMaxMeasureSegment >= 0);
	TArray<TString> dOutput;
	dOutput.Add(TString("======= %d segments ======", s_iMaxMeasureSegment + 1));
	dOutput.Add(TString("=========================="));
	dOutput.Add(TString("Maximum single size: %5.3f Megs", s_iBytesForSingleSegmentAtScale1 / (1024.0f * 1024.0f)));
	dOutput.Add(TString("=========================="));
	float maxScale = 0.0f;
	TArray<int> dSortIndex;
	TArray<float> dScale;
	for (int i = 0; i <= s_iMaxMeasureSegment; i++)
	{
		unsigned int assumedBytes = s_dMeasureBytes[i] + 2048;
		float scale = static_cast<float>(assumedBytes) / static_cast<float>(s_iBytesForSingleSegmentAtScale1);
		float megs = s_dMeasureBytes[i] / (1024.0f * 1024.0f);
		dOutput.Add(TString("[%2d, s] { scale=%6.4f } %5.3f Megs | %4d kilobytes | %7d bytes", i, scale, megs, s_dMeasureBytes[i] / 1024, s_dMeasureBytes[i]));

		if (scale > maxScale)
			maxScale = scale;

		dSortIndex.Add(i);
		dScale.Add(scale);
	}
	for (int i = 0; i < dSortIndex.Length() - 1; i++)
	{
		for (int j = i + 1; j < dSortIndex.Length(); j++)
		{
			if (dScale[i] < dScale[j])
			{
				float f = dScale[i]; dScale[i] = dScale[j]; dScale[j] = f;
				int s = dSortIndex[i]; dSortIndex[i] = dSortIndex[j]; dSortIndex[j] = s;
			}
		}
	}

	float scale1Megs = s_iBytesForSingleSegmentAtScale1 * 3 / (1024.0f * 1024.0f);
	float scaleOptimalMegs = scale1Megs * maxScale;

	dOutput.Add(TString("=========================="));
	dOutput.Add(TString("streamingmemoryscale   %d.%03d  <=== Use this number (%4.2f M => %4.2f M, Global size = %4.2f M)", MFloor(maxScale), S_Get3DigitFloat(maxScale), scale1Megs, scaleOptimalMegs, scale1Megs - scaleOptimalMegs));
	for (int i = 1; i < dSortIndex.Length(); i++)
		dOutput.Add(TString("   [optimize seg %d] => %d.%03d", dSortIndex[i - 1], MFloor(dScale[i]), S_Get3DigitFloat(dScale[i]))); // The original pairs each scale with the previous segment index.
	dOutput.Add(TString("=========================="));

	const TStdFileHandle* fileHandle = StdFile::Open(CreateAccess, filename.GetFilePath(), false);
	if (StdFile::GetError(fileHandle))
	{
		Abort(TErrorString("Couldn't create pack output file '%s'", filename.GetFilePath()));
	}

	for (int i = 0; i < dOutput.Length(); i++)
		StdFile::Serialize(fileHandle, dOutput[i].Length(), (void*)dOutput[i].GetBufPtr());
	StdFile::Close(fileHandle);
}


// Takes the current pool off the stack of a thread. Asserts when more pools are popped than were pushed.
void TTrivialMemoryPool::PopPoolThreadLink(unsigned int threadId) // FUNCTION: SHH 0x101004a0
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));

	bool bFoundThreadLink = false;
	// NOTE: The original reads the previous count before using the thread index.
	unsigned int count = s_nPoolThreadLinks;
	TPoolThreadLink* pLink = &s_dPoolThreadLinks[threadId];
	bFoundThreadLink = true;




	ASSERTMSG(bFoundThreadLink || s_nPoolThreadLinks == MAX_POOL_THREAD_LINKS, "Trying to Pop a memory pool that has not been activated!");

	if (bFoundThreadLink)
	{
		if (pLink->stackLevel > 0)
		{
			--pLink->stackLevel;
		}
		else

		{
			ASSERTMSG(pLink->stackLevel > 0, "Push/Pop mismatch for memory pool");
		}
	}
}

// Puts a pool on the stack of a thread. The stack holds 7 pools; one that is pushed on top of those is not
// stored, and no pool is used until it is popped.
void TTrivialMemoryPool::PushPoolThreadLink(TTrivialMemoryPool* pPool, unsigned int threadId) // FUNCTION: SHH 0x10100620
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));

	// NOTE: The original retains the count from the former thread-link lookup.
	unsigned int count = s_nPoolThreadLinks;
	TPoolThreadLink* pLink = &s_dPoolThreadLinks[threadId];
	++pLink->stackLevel;
	if (pLink->stackLevel < MAX_POOL_STACK_LEVELS)
		pLink->pPool[pLink->stackLevel] = pPool;



}

// Allocates memory for a pool of absoluteLimit bytes; it is ready after Init(). A full pool returns null if
// monitoredLimit is 0, and aborts the game otherwise.
TTrivialMemoryPool::TTrivialMemoryPool(int uniqueIdentifierIndex, unsigned int absoluteLimit, unsigned int monitoredLimit, eTrivialMemoryPoolUse poolUsageType) // FUNCTION: SHH 0x10100690
{
	ASSERTMSG((absoluteLimit & 0xF) == 0, TErrorString("Limit must be 16-byte aligned (absolute=%d)", absoluteLimit));
	ASSERTMSG((monitoredLimit & 0xF) == 0, TErrorString("Limit must be 16-byte aligned (monitored=%d)", monitoredLimit));

	if (poolUsageType == PoolUse_LevelStreaming)
		m_threadId = Threading_GetCurrentThreadIndex();

	m_overview.m_uniqueIdentifier = uniqueIdentifierIndex;
	m_overview.m_absoluteLimit = absoluteLimit;
	m_bAllowFailure = monitoredLimit != 0;
	m_bFailed = false;
	m_overview.m_monitoredLimit = monitoredLimit == 0 ? absoluteLimit : monitoredLimit;
	m_overview.m_poolUseType = poolUsageType;

































	m_overview.m_preAssignedAddress = __Mem_Allocate(absoluteLimit, 16, __FILE__, __LINE__);
	m_overview.m_ownedMemory = true;
	m_initialized = false;


}

// Makes a pool in memory that belongs to the caller, from pBaseAddress up to pTopAddress.
TTrivialMemoryPool::TTrivialMemoryPool(int uniqueIdentifierIndex, void* pBaseAddress, void* pTopAddress, unsigned int monitoredLimit, eTrivialMemoryPoolUse poolUsageType) // FUNCTION: SHH 0x10100830
{
	if (poolUsageType == PoolUse_LevelStreaming)
		m_threadId = Threading_GetCurrentThreadIndex();

	m_overview.m_uniqueIdentifier = uniqueIdentifierIndex;
	m_overview.m_absoluteLimit = static_cast<char*>(pTopAddress) - static_cast<char*>(pBaseAddress);
	m_bAllowFailure = monitoredLimit != 0;
	m_bFailed = false;
	m_overview.m_monitoredLimit = monitoredLimit == 0 ? m_overview.m_absoluteLimit : monitoredLimit;
	m_overview.m_poolUseType = poolUsageType;




	ASSERTMSG((m_overview.m_absoluteLimit & 0xF) == 0, TErrorString("Limit must be 16-byte aligned (absolute=%d)", m_overview.m_absoluteLimit));
	ASSERTMSG((m_overview.m_monitoredLimit & 0xF) == 0, TErrorString("Limit must be 16-byte aligned (monitored=%d)", m_overview.m_monitoredLimit));

	m_overview.m_preAssignedAddress = pBaseAddress;
	m_overview.m_ownedMemory = false;
	m_initialized = false;



}

// Calls UnInit(), which frees the memory if the pool owns it. A pool that never saw Init() leaks its memory.
TTrivialMemoryPool::~TTrivialMemoryPool() // FUNCTION: SHH 0x101009d0
{
	UnInit();
}




// Makes the pool ready for use and registers its address range, so that Mem_Free() can tell to which pool a
// block belongs. A second call does nothing.
void TTrivialMemoryPool::Init() // FUNCTION: SHH 0x101009f0
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));

	if (m_initialized)
		return;

	m_initialized = true;

	m_pRawBlock = m_overview.m_preAssignedAddress;

	m_userData = -1;

	Reset();

	ASSERTMSG(s_nBoundedMemory < MAX_EXISTING_MEM_POOL, TErrorString("Can't construct more than %d memory pools!", MAX_EXISTING_MEM_POOL));
	s_dBoundedMemory[s_nBoundedMemory][0] = reinterpret_cast<unsigned int>(m_pRawBlock);
	s_dBoundedMemory[s_nBoundedMemory][1] = reinterpret_cast<unsigned int>(m_pRawBlock) + m_overview.m_absoluteLimit;
	s_dInstances[s_nBoundedMemory] = this;
	++s_nBoundedMemory;
}

// Removes the pool from the list of pools and frees its memory if it owns that. Does nothing before Init().
void TTrivialMemoryPool::UnInit() // FUNCTION: SHH 0x10100b50
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));

	if (!m_initialized)
		return;

	Reset();

	m_initialized = false;

	for (unsigned int i = 0; i < s_nBoundedMemory; ++i)
	{
		if (s_dBoundedMemory[i][0] == reinterpret_cast<unsigned int>(m_pRawBlock))
		{
			--s_nBoundedMemory;
			for (; i < s_nBoundedMemory; ++i)
			{
				s_dBoundedMemory[i][0] = s_dBoundedMemory[i + 1][0];
				s_dBoundedMemory[i][1] = s_dBoundedMemory[i + 1][1];
				s_dInstances[i] = s_dInstances[i + 1];
			}
		}
	}

	if (m_overview.m_ownedMemory)
		Mem_PhysicalMem_Free(m_pRawBlock);
}

// Books the allocations that follow under an asset name, until EndAsset(). With lookForRepeats, they are added
// to an earlier entry of the same name. The name is not copied.
void TTrivialMemoryPool::BeginAsset(const char* pName, bool lookForRepeats) // FUNCTION: SHH 0x10100ca0
{
	ASSERTMSG(m_initialized, TErrorString("Can't use memory pool (%d) without having initialized - trying to init asset %s", m_overview.m_uniqueIdentifier, pName));
	ASSERTMSG(m_nAsset < MAX_STREAM_ASSET, "Too many streamed assets in this memory pool. Time to increase MAX_STREAM_ASSET.\n");
	ASSERT(!m_pCurrentAsset);

	if (lookForRepeats)
	{
		for (int i = m_nAsset - 1; i >= 0; --i)
		{
			if (StrCmp(m_dAsset[i].m_pName, pName) == 0)
			{
				m_pCurrentAsset = &m_dAsset[i];
				break;
			}
		}
	}

	if (!m_pCurrentAsset)
	{
		m_pCurrentAsset = &m_dAsset[m_nAsset];
		++m_nAsset;
		m_pCurrentAsset->Reset(pName);
	}
}
// Stops booking allocations under the current asset.
void TTrivialMemoryPool::EndAsset() // FUNCTION: SHH 0x10100ec0
{
	ASSERT(m_pCurrentAsset);
	m_pCurrentAsset = 0;
}

// Sets the names for the message with which a full pool aborts the game. Only pools with a monitored limit do
// that; for the others the names have no use. The names are not copied.
void TTrivialMemoryPool::BeginGroup(const char* pPoolName, const char* pGroupName) // FUNCTION: SHH 0x10100f10
{

	m_overview.m_pPoolName = pPoolName;
	m_overview.m_pGroupName = pGroupName;
}
// Clears the pool and group names.
void TTrivialMemoryPool::EndGroup() // FUNCTION: SHH 0x10100f30
{
	m_overview.m_pPoolName = 0;
	m_overview.m_pGroupName = 0;
}




// Does nothing; there is no check of the block lists.
void TTrivialMemoryPool::VerifyListHealth() // FUNCTION: SHH 0x10100f50
{







































}


// Moves a block from the free list to the front of the list of blocks in use.
void TTrivialMemoryPool::MoveToAllocList(TTrivialMemoryPool::TAllocationNode* pNode) // FUNCTION: SHH 0x10100f60
{


	if (pNode->m_pPrev)
		pNode->m_pPrev->m_pNext = pNode->m_pNext;
	if (pNode->m_pNext)
		pNode->m_pNext->m_pPrev = pNode->m_pPrev;

	TAllocationNode* pOriginalNode = reinterpret_cast<TAllocationNode*>(reinterpret_cast<unsigned char*>(pNode) - pNode->m_alignment);
	if (m_pFreeList == pOriginalNode)
	{
		m_pFreeList = pNode->m_pNext;
		if (m_pFreeList)
			m_pFreeList->m_pPrev = 0;
	}

	pNode->m_pNext = m_pAllocList;
	if (m_pAllocList)
		m_pAllocList->m_pPrev = pNode;

	pNode->m_pPrev = 0;
	m_pAllocList = pNode;

}


// Not usable: it only asserts. Freed blocks go through ConsolidateFreeNode() instead.
void TTrivialMemoryPool::MoveToFreeList(TTrivialMemoryPool::TAllocationNode* pNode) // FUNCTION: SHH 0x10101030
{
	ASSERT(0);
}

// Returns the last free block that lies before pNode in memory, or null if there is none. The free list is
// sorted by address.
TTrivialMemoryPool::TAllocationNode* TTrivialMemoryPool::FindFreeListPeg(TTrivialMemoryPool::TAllocationNode* pNode) // FUNCTION: SHH 0x10101070
{


	TAllocationNode* pScan = m_pFreeList;
	while (pScan)
	{
		if (pScan < pNode && (!pScan->m_pNext || pScan->m_pNext > pNode))
			return pScan;
		pScan = pScan->m_pNext;
	}

	return 0;



}


// Moves a block from the list in use to its place in the free list, and joins it with the free blocks directly
// before and after it.
void TTrivialMemoryPool::ConsolidateFreeNode(TTrivialMemoryPool::TAllocationNode* pFreeNode) // FUNCTION: SHH 0x101010c0
{
	TAllocationNode* pPeg = FindFreeListPeg(pFreeNode);

	if (pFreeNode->m_pNext)
		pFreeNode->m_pNext->m_pPrev = pFreeNode->m_pPrev;
	if (pFreeNode->m_pPrev)
		pFreeNode->m_pPrev->m_pNext = pFreeNode->m_pNext;

	if (m_pAllocList == pFreeNode)
	{
		m_pAllocList = pFreeNode->m_pNext;
		if (m_pAllocList)
			m_pAllocList->m_pPrev = 0;
	}

	if (pPeg)
	{
		pFreeNode->m_pNext = pPeg->m_pNext;
		if (pFreeNode->m_pNext)
			pFreeNode->m_pNext->m_pPrev = pFreeNode;
		pPeg->m_pNext = pFreeNode;
		pFreeNode->m_pPrev = pPeg;
	}
	else
	{
		pFreeNode->m_pNext = m_pFreeList;
		if (pFreeNode->m_pNext)
			pFreeNode->m_pNext->m_pPrev = pFreeNode;
		m_pFreeList = pFreeNode;
		pFreeNode->m_pPrev = 0;
	}




	ASSERT(m_pFreeList->m_pPrev == NULL);

	pFreeNode->m_flags &= ~FLAG_InUse;
	pFreeNode->m_flags |= FLAG_Free;
	pFreeNode->m_alignment = 0;
	TAllocationNode* pPrevNode = pFreeNode->m_pPrev;
	TAllocationNode* pNextNode = pFreeNode->m_pNext;

	if (pPrevNode && (pPrevNode->m_flags & FLAG_Free) &&
		reinterpret_cast<char*>(pPrevNode) + pPrevNode->m_size + sizeof(TAllocationNode) == reinterpret_cast<char*>(pFreeNode))
	{
		pPrevNode->m_size = pFreeNode->m_size + pPrevNode->m_size + sizeof(TAllocationNode);
		pPrevNode->m_pNext = pFreeNode->m_pNext;
		if (pFreeNode->m_pNext)
			pFreeNode->m_pNext->m_pPrev = pPrevNode;
		pFreeNode = pPrevNode;
		pNextNode = pPrevNode->m_pNext;
		--m_overview.m_nodeCount;
	}

	if (pNextNode && (pNextNode->m_flags & FLAG_Free) &&
		reinterpret_cast<char*>(pFreeNode) + pFreeNode->m_size + sizeof(TAllocationNode) == reinterpret_cast<char*>(pNextNode))
	{
		pFreeNode->m_size = pNextNode->m_size + pFreeNode->m_size + sizeof(TAllocationNode);
		pFreeNode->m_pNext = pNextNode->m_pNext;
		if (pFreeNode->m_pNext)
			pFreeNode->m_pNext->m_pPrev = pFreeNode;
		--m_overview.m_nodeCount;
	}


































}

// Allocates a block. Pools that can free single blocks keep a header in front of each block; other pools do
// without. Returns null if the pool is full, unless that aborts the game.
void* TTrivialMemoryPool::AllocateFromPool(unsigned int size, int alignment) // FUNCTION: SHH 0x10101320
{



	if (PoolAllowsFree())
		return AllocateFromPool_Tracked(size, alignment);
	else
		return AllocateFromPool_UnTracked(size, alignment);
}



#define IN_RANGE(ptr, len) (reinterpret_cast<unsigned char*>(ptr) >= static_cast<unsigned char*>(m_overview.m_preAssignedAddress) && reinterpret_cast<unsigned char*>(ptr) + (len) < static_cast<unsigned char*>(m_overview.m_preAssignedAddress) + m_overview.m_absoluteLimit)
void* TTrivialMemoryPool::AllocateFromPool_Tracked(unsigned int size, int alignment) // FUNCTION: SHH 0x10101360
{
	ASSERTMSG(m_initialized, TErrorString("Can't use memory pool %d without having initialized it (allocation, size=%d)", m_overview.m_uniqueIdentifier, size));
	ASSERTMSG(alignment >= 4, "Alignment must be >= 4");
	ASSERTMSG((alignment & (alignment - 1)) == 0, TErrorString("Alignment %d invalid - it must be a power of two!", alignment));

	unsigned int maskForZero = alignment - 1;




	if (!m_pFreeList)
	{
		unsigned char* pData = reinterpret_cast<unsigned char*>((reinterpret_cast<unsigned int>(m_pRawBlock) + maskForZero + sizeof(TAllocationNode)) & ~maskForZero);
		m_pFreeList = reinterpret_cast<TAllocationNode*>(pData) - 1;
		m_pFreeList->m_header = ALLOCATION_HEADER;
		m_pFreeList->m_alignment = reinterpret_cast<char*>(m_pFreeList) - static_cast<char*>(m_pRawBlock);
		m_pFreeList->m_flags = FLAG_Free;
		m_pFreeList->m_pPrev = 0;
		m_pFreeList->m_pNext = 0;
		m_pFreeList->m_size = m_overview.m_absoluteLimit - ((pData - static_cast<unsigned char*>(m_pRawBlock)) >> 2);
		++m_overview.m_nodeCount;
	}

	// Retail debug breakpoint hook (allocCount and _q from Slayer_d.pdb).
	static unsigned int allocCount = 0;
	if (m_overview.m_allocations == allocCount)
	{
		int _q = 1;
	}

	TAllocationNode* pScan = m_pFreeList;
	if (!m_bFailed)
	{
		while (pScan)
		{
			TAllocationNode* pPrevNode = pScan->m_pPrev;
			TAllocationNode* pNextNode = pScan->m_pNext;


			ASSERT((pScan->m_flags & FLAG_InUse) == 0);
			if (!(pScan->m_flags & FLAG_InUse))
			{
				unsigned char* pDataBegin = reinterpret_cast<unsigned char*>((reinterpret_cast<unsigned int>(pScan + 1) + maskForZero) & ~maskForZero);
				unsigned int nAlignmentLoss = pDataBegin - reinterpret_cast<unsigned char*>(pScan + 1);
				unsigned int allocationSize = size + nAlignmentLoss;
				if (static_cast<unsigned int>(pScan->m_size) >= allocationSize)
				{
					if (static_cast<unsigned int>(pScan->m_size) == allocationSize && !(reinterpret_cast<unsigned int>(pScan + 1) & maskForZero))
					{
						pScan->m_flags &= ~FLAG_Free;
						pScan->m_flags |= FLAG_InUse;
						pScan->m_alignment = pDataBegin - reinterpret_cast<unsigned char*>(pScan + 1);
						MoveToAllocList(pScan);









						ASSERTMSG(IN_RANGE( pDataBegin, allocationSize ), "Allocation is out of range.");
						InitializeMemory(pDataBegin, size, allocationSize);
						return pDataBegin;
					}
					else
					{
						TAllocationNode* pAllocNode = reinterpret_cast<TAllocationNode*>(pDataBegin) - 1;










						ASSERT((Ulong)pAllocNode == (Ulong)pScan + nAlignmentLoss);
						if (nAlignmentLoss > 0)
						{
							TAllocationNode cacheNode;
							MemCpy(&cacheNode, pScan, sizeof(cacheNode));
							MemCpy(pAllocNode, &cacheNode, sizeof(cacheNode));
							if (pAllocNode->m_pPrev)
								pAllocNode->m_pPrev->m_pNext = pAllocNode;
							if (pAllocNode->m_pNext)
								pAllocNode->m_pNext->m_pPrev = pAllocNode;
						}

						void* pNextData = pDataBegin + size + sizeof(TAllocationNode);
						if (static_cast<unsigned int>(pAllocNode->m_size) > allocationSize + 2 * sizeof(TAllocationNode))
						{
							TAllocationNode* pRemainderNode = reinterpret_cast<TAllocationNode*>(pNextData) - 1;





							ASSERT((Ulong)((Ulong)pAllocNode + sizeof(TAllocationNode) + size) == (Ulong)pRemainderNode);
							++m_overview.m_nodeCount;
							pRemainderNode->m_pNext = pAllocNode->m_pNext;
							if (pAllocNode->m_pNext)
								pAllocNode->m_pNext->m_pPrev = pRemainderNode;
							pRemainderNode->m_pPrev = pAllocNode;
							pAllocNode->m_pNext = pRemainderNode;
							pRemainderNode->m_header = ALLOCATION_HEADER;
							pRemainderNode->m_flags = FLAG_Free;
							pRemainderNode->m_alignment = 0;
							pRemainderNode->m_size = pAllocNode->m_size - (allocationSize + sizeof(TAllocationNode));
							pAllocNode->m_size = allocationSize;






							ASSERT((Ulong)((Ulong)pScan + sizeof(TAllocationNode) + pAllocNode->m_size) == (Ulong)pRemainderNode);
						}
						else
						{
							size = pAllocNode->m_size - nAlignmentLoss;
							allocationSize = size + nAlignmentLoss;
						}

						pAllocNode->m_alignment = nAlignmentLoss;
						pAllocNode->m_flags &= ~FLAG_Free;
						pAllocNode->m_flags |= FLAG_InUse;
						MoveToAllocList(pAllocNode);
						InitializeMemory(pDataBegin, size, allocationSize);
						return pDataBegin;
					}
				}
			}
			pScan = pNextNode;
		}
	}

	if (m_bAllowFailure)
	{
		if (m_overview.m_pPoolName && m_overview.m_pGroupName)
		{
			Abort(TErrorString("\nFixed memory pool \"%s\" could not accommodate an allocation request for %d bytes with alignment of %d bytes from group \"%s\". \nTotal pool size is %d bytes (%d MB), only %d available bytes left in pool.",
				m_overview.m_pPoolName, size, alignment, m_overview.m_pGroupName, m_overview.m_absoluteLimit,
				m_overview.m_absoluteLimit / (1024 * 1024), m_overview.m_bytesAvail));
		}
		else
		{
			Abort(TErrorString("\nFixed memory pool %d could not accommodate an allocation request for %d bytes with alignment of %d bytes.\nTotal pool size is %d bytes (%d MB), only %d available bytes left in pool.",
				m_overview.m_uniqueIdentifier, size, alignment, m_overview.m_absoluteLimit,
				m_overview.m_absoluteLimit / (1024 * 1024), m_overview.m_bytesAvail));
		}
	}
	else
	{
		m_bFailed = true;
	}
	return 0;
}
#undef IN_RANGE







// Allocates from a pool that cannot free single blocks. The size is rounded up to the alignment, which must be
// 16 or more. When nothing fits, a pool with a monitored limit aborts the game; any other pool returns null,
// for this and every later request.
void* TTrivialMemoryPool::AllocateFromPool_UnTracked(unsigned int size, int alignment) // FUNCTION: SHH 0x10101ad0
{
	ASSERTMSG(m_initialized, TErrorString("Can't use memory pool %d without having initialized it (allocation, size=%d)", m_overview.m_uniqueIdentifier, size));



	ASSERTMSG((alignment & (alignment - 1)) == 0, TErrorString("Alignment %d invalid - it must be a power of two!", alignment));
	ASSERTMSG(alignment >= 16, "Alignment must be at least 16");

	unsigned int maskForZero = alignment - 1;
	int allocationSize = (size + alignment - 1) & ~maskForZero;



























	if (!m_pFreeList && !m_overview.m_allocations)
	{
		m_pFreeList = static_cast<TAllocationNode*>(m_pRawBlock);
		m_pFreeList->m_size = m_overview.m_absoluteLimit;
		m_pFreeList->m_pPrev = 0;
		m_pFreeList->m_pNext = 0;
	}


	TAllocationNode* pScan = m_pFreeList;
	if (!m_bFailed)
	{
		while (pScan)
		{
			if (pScan->m_size >= allocationSize && !(reinterpret_cast<unsigned int>(pScan) & maskForZero))
			{
				if (pScan->m_size == allocationSize)
				{
					if (pScan->m_pPrev)
						pScan->m_pPrev->m_pNext = pScan->m_pNext;
					else
						m_pFreeList = pScan->m_pNext;
					if (pScan->m_pNext)
						pScan->m_pNext->m_pPrev = pScan->m_pPrev;
					InitializeMemory(pScan, size, allocationSize);
					return pScan;
				}
				else
				{
					TAllocationNode* pNewTarget = reinterpret_cast<TAllocationNode*>(reinterpret_cast<char*>(pScan) + allocationSize);
					if (reinterpret_cast<char*>(pNewTarget) < static_cast<char*>(m_pRawBlock) + m_overview.m_absoluteLimit - sizeof(TAllocationNode))
					{
						pNewTarget->m_pPrev = pScan->m_pPrev;
						pNewTarget->m_pNext = pScan->m_pNext;
						pNewTarget->m_size = pScan->m_size - allocationSize;





						ASSERT(pNewTarget->m_size > 0);
						if (pScan->m_pPrev)
							pScan->m_pPrev->m_pNext = pNewTarget;
						else
							m_pFreeList = pNewTarget;
						if (pScan->m_pNext)
							pScan->m_pNext->m_pPrev = pNewTarget;
					}
					InitializeMemory(pScan, size, allocationSize);
					return pScan;
				}
			}
			pScan = pScan->m_pNext;
		}








		// Retail initializes pLastGoodBlock (from Slayer_d.pdb) without reading it again.
		TAllocationNode* pLastGoodBlock = 0;
		pScan = m_pFreeList;
		while (pScan)
		{
			unsigned int initialSize = pScan->m_size;
			unsigned int offset = reinterpret_cast<unsigned int>(pScan);
			unsigned int mustStartAt = (offset + alignment - 1) & ~maskForZero;
			unsigned int skipSpace = mustStartAt - offset;
			if (skipSpace)
			{
				ASSERT(skipSpace < alignment);
				if (offset + pScan->m_size == mustStartAt + allocationSize)
				{
					pScan->m_size -= allocationSize;
					void* pReturn = reinterpret_cast<void*>(mustStartAt);
					InitializeMemory(pReturn, size, allocationSize);
					return pReturn;
				}
				else if (offset + pScan->m_size > mustStartAt + allocationSize)
				{
					TAllocationNode* pNewNode = reinterpret_cast<TAllocationNode*>(mustStartAt + allocationSize);
					pNewNode->m_pPrev = pScan;
					pNewNode->m_pNext = pScan->m_pNext;
					if (pNewNode->m_pNext)
						pNewNode->m_pNext->m_pPrev = pNewNode;
					pScan->m_pNext = pNewNode;
					pNewNode->m_size = offset + pScan->m_size - (mustStartAt + allocationSize);
					pScan->m_size = mustStartAt - offset;







					ASSERT(pNewNode->m_size > 0);
					ASSERT(pScan->m_size > 0);
					ASSERT(pNewNode->m_size + pScan->m_size + allocationSize == initialSize);
					void* pReturn = reinterpret_cast<void*>(mustStartAt);
					InitializeMemory(pReturn, size, allocationSize);
					return pReturn;
				}
			}
			pLastGoodBlock = pScan;
			pScan = pScan->m_pNext;
		}
	}









	if (m_bAllowFailure)
	{
		if (m_overview.m_pPoolName && m_overview.m_pGroupName)
		{
			Abort(TErrorString("\nFixed memory pool \"%s\" could not accommodate an allocation request for %d bytes with alignment of %d bytes from group \"%s\". \nTotal pool size is %d bytes (%d MB), only %d available bytes left in pool.",
				m_overview.m_pPoolName, size, alignment, m_overview.m_pGroupName, m_overview.m_absoluteLimit,
				m_overview.m_absoluteLimit / (1024 * 1024), m_overview.m_bytesAvail));
		}
		else
		{
			Abort(TErrorString("\nFixed memory pool %d could not accommodate an allocation request for %d bytes with alignment of %d bytes.\nTotal pool size is %d bytes (%d MB), only %d available bytes left in pool.",
				m_overview.m_uniqueIdentifier, size, alignment, m_overview.m_absoluteLimit,
				m_overview.m_absoluteLimit / (1024 * 1024), m_overview.m_bytesAvail));
		}
	}
	else
	{
		m_bFailed = true;
		InitializeMemory(static_cast<char*>(m_overview.m_preAssignedAddress) + m_overview.m_absoluteLimit, size, allocationSize);
	}
	return 0;
}
// Returns true for the types PoolUse_Strings, GenericPool and Other. The rest can only be emptied as a whole.
bool TTrivialMemoryPool::PoolAllowsFree() // FUNCTION: SHH 0x101021b0
{
	switch (m_overview.m_poolUseType)
	{
	case PoolUse_Strings:
	case PoolUse_GenericPool:
	case PoolUse_Other:
		return true;
	default:
		return false;
	}


}

// Gives a block back to the pool. Returns false if this type of pool cannot free single blocks, or if pData is
// not a block in use in this pool.
bool TTrivialMemoryPool::FreeFromPool(void* pData) // FUNCTION: SHH 0x101021e0
{


	if (!PoolAllowsFree())
		return false;

	// The original leaves a breakpoint location for the selected free count.
	static unsigned int freeCount;
	if (m_overview.m_frees == freeCount)
	{
		int _q = 1;
	}

	unsigned int start = reinterpret_cast<unsigned int>(m_pRawBlock);
	unsigned int end = start + m_overview.m_absoluteLimit;

	if (reinterpret_cast<unsigned int>(pData) >= start && reinterpret_cast<unsigned int>(pData) < end)
	{
		TAllocationNode* pFreeNode = reinterpret_cast<TAllocationNode*>(pData) - 1;
		if (pFreeNode->m_header != ALLOCATION_HEADER)
			return false;
		if (!(pFreeNode->m_flags & FLAG_InUse))
			return false;
		if (pFreeNode->m_pNext && pFreeNode->m_pNext->m_header != ALLOCATION_HEADER)
			return false;
		if (pFreeNode->m_pPrev && pFreeNode->m_pPrev->m_header != ALLOCATION_HEADER)
			return false;

		TAllocationNode* pFreeNodeOrig = reinterpret_cast<TAllocationNode*>(reinterpret_cast<unsigned char*>(pFreeNode) - pFreeNode->m_alignment);
		if (pFreeNode->m_alignment > 0)
		{
			TAllocationNode* pNext = pFreeNode->m_pNext;
			TAllocationNode* pPrev = pFreeNode->m_pPrev;
			if (pFreeNode->m_pPrev)
				pFreeNode->m_pPrev->m_pNext = pFreeNodeOrig;
			if (pFreeNode->m_pNext)
				pFreeNode->m_pNext->m_pPrev = pFreeNodeOrig;
			if (m_pAllocList == pFreeNode)
				m_pAllocList = pFreeNodeOrig;

			TAllocationNode cacheNode;
			MemCpy(&cacheNode, pFreeNode, sizeof(cacheNode));
			MemCpy(pFreeNodeOrig, &cacheNode, sizeof(cacheNode));
			pFreeNodeOrig->m_pPrev = pPrev;
			pFreeNodeOrig->m_pNext = pNext;
		}

		unsigned int sizeWithAlignment = pFreeNodeOrig->m_size;
		unsigned int size = sizeWithAlignment - pFreeNodeOrig->m_alignment;
		++m_overview.m_frees;
		m_overview.m_bytesUsed -= size;
		m_overview.m_bytesUsed_IncludingAlignment -= sizeWithAlignment;
		m_overview.m_bytesAvail += sizeWithAlignment;
		ConsolidateFreeNode(pFreeNodeOrig);
		return true;
	}
	return false;



































}
void* TTrivialMemoryPool::Allocate(unsigned int size, int alignment) // FUNCTION: SHH 0x101023d0
{
	int threadId = Threading_GetCurrentThreadIndex();
	// NOTE: The original also reads the count for the indexed thread lookup.
	unsigned int nLinks = s_nPoolThreadLinks;
	TPoolThreadLink* pLink = &s_dPoolThreadLinks[threadId];

	if (pLink->nActiveCount > 0 && pLink->stackLevel < MAX_POOL_STACK_LEVELS)
	{
		TTrivialMemoryPool* pPool = pLink->pPool[pLink->stackLevel];
		return pPool->AllocateFromPool(size, alignment);
	}











	ASSERTMSG(0, "No active memory pool to allocate from.");
	return 0;
}

// Frees a block in the current pool of the calling thread, even while pools are disabled. Returns true if there
// is such a pool, whether or not the block was freed.
bool TTrivialMemoryPool::Free(void* pData) // FUNCTION: SHH 0x101024c0
{

	int threadId = Threading_GetCurrentThreadIndex();
	// NOTE: The original also reads the count for the indexed thread lookup.
	unsigned int nLinks = s_nPoolThreadLinks;
	TPoolThreadLink* pLink = &s_dPoolThreadLinks[threadId];

	if (pLink->pPool[pLink->stackLevel])
	{
		TTrivialMemoryPool* pPool = pLink->pPool[pLink->stackLevel];
		pPool->FreeFromPool(pData);
		return true;
	}











	ASSERTMSG(0, "No active memory pool to free from.");
	return false;

}

// Forgets all blocks at once, without touching their contents. A pool that ran out of memory before keeps
// refusing requests.
void TTrivialMemoryPool::Reset() // FUNCTION: SHH 0x101025b0
{
	m_overview.Reset();
	m_pAllocList = 0;
	m_pFreeList = 0;
	m_pCurrentAsset = 0;
	m_nAsset = 0;










}



// Returns the bytes in use, including alignment losses. Requests that did not fit can count as well.
unsigned int TTrivialMemoryPool::Query_BytesUsed() const // FUNCTION: SHH 0x10102600
{
	return m_overview.m_bytesUsed_IncludingAlignment;
}

// Returns the monitored limit in bytes; it equals the size of the pool if no limit was given.
unsigned int TTrivialMemoryPool::Query_BytesBudget() const // FUNCTION: SHH 0x10102620
{
	return m_overview.m_monitoredLimit;
}

// Returns the total size of the pool in bytes.
unsigned int TTrivialMemoryPool::Query_AllocatedSize() const // FUNCTION: SHH 0x10102640
{
	return m_overview.m_absoluteLimit;
}

// Returns the number of allocations since the last Reset(); freed blocks still count.
unsigned int TTrivialMemoryPool::Query_Allocations() const // FUNCTION: SHH 0x10102660
{
	return m_overview.m_allocations;
}

// Returns the number of frees since the last Reset(). A block freed by Mem_Free() may count twice.
unsigned int TTrivialMemoryPool::Query_Frees() const // FUNCTION: SHH 0x10102680
{
	return m_overview.m_frees;
}

// Returns the part of the used memory, from 0 to 1, that is not lost to alignment; 1 for an empty pool.
float TTrivialMemoryPool::Query_Efficiency() const // FUNCTION: SHH 0x101026a0
{
	if (!m_overview.m_bytesUsed_IncludingAlignment)
		return 1.0f;

	return static_cast<float>(m_overview.m_bytesUsed) / static_cast<float>(m_overview.m_bytesUsed_IncludingAlignment);
}

// Returns the used memory as a part of the monitored limit. More than 1 means over budget.
float TTrivialMemoryPool::Query_ToBudget() const // FUNCTION: SHH 0x101026f0
{
	return static_cast<float>(m_overview.m_bytesUsed_IncludingAlignment) / static_cast<float>(m_overview.m_monitoredLimit);
}

// Returns the highest number of bytes that were in use at once since the last Reset(). It is only measured
// while s_measurePeak is set, and no code sets it.
unsigned int TTrivialMemoryPool::Query_MinimumSize() const // FUNCTION: SHH 0x10102730
{
	return m_overview.m_measurePeakUsed;
}

// Returns true once an allocation did not fit. Only for pools without a monitored limit, because the others
// abort the game instead.
bool TTrivialMemoryPool::Query_FailedToAllocate() // FUNCTION: SHH 0x10102750
{


	ASSERT(!m_bAllowFailure);
	return m_bFailed;
}

// Counts a new allocation for the pool and the current asset, notes whether it goes past the monitored limit,
// and fills the block with the pattern 0xdeadcafe.
void TTrivialMemoryPool::InitializeMemory(void* pData, int size, int sizeIncludingAlignment) // FUNCTION: SHH 0x101027a0
{
	unsigned int endOffset = static_cast<char*>(pData) - static_cast<char*>(m_pRawBlock) + size;
	if (endOffset > m_overview.m_monitoredLimit)
		m_overview.m_limitViolated = true;

	m_overview.m_bytesUsed += size;
	m_overview.m_bytesUsed_IncludingAlignment += sizeIncludingAlignment;
	m_overview.m_bytesAvail -= sizeIncludingAlignment;
	++m_overview.m_allocations;

	if (s_measurePeak)
	{
		unsigned int bytesUsed = m_overview.m_bytesUsed_IncludingAlignment;
		if (bytesUsed > m_overview.m_measurePeakUsed)
			m_overview.m_measurePeakUsed = bytesUsed;
	}

	if (m_pCurrentAsset)
	{
		++m_pCurrentAsset->m_totalAllocations;
		m_pCurrentAsset->m_totalBytes += size;
	}

	if (endOffset < m_overview.m_absoluteLimit)
		MemSet4(pData, 0xdeadcafeU, size / static_cast<int>(sizeof(unsigned int)));











}

// FUNCTION: SHH 0x10103550 ??1?$TArray@M@@UAE@XZ

// FUNCTION: SHH 0x10103640 (no PDB evidence: ?OnHeapSwitch@?$TArray@M@@UAEXXZ)

// FUNCTION: SHH 0x10103680 ?OnHeapReset@?$TArray@M@@UAEXXZ


// Compiler-generated in this object:
// FUNCTION: SHH 0x10103740 ??_G?$TArray@M@@UAEPAXI@Z
