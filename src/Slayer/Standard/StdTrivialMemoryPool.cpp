// StdTrivialMemoryPool.cpp -- bounded pools, per-thread selection and memory accounting.
#include "StdTrivialMemoryPool.h"
#include "StdDynArray.hpp"
#include "StdCriticalSection.h"
#include "StdFile.h"
#include "StdFileName.h"
#include "StdSimple.h"
#include "../StdOS/StdThreading.h"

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
unsigned int TTrivialMemoryPool::s_nBoundedMemory; // GLOBAL: SHH 0x11a721b8
TTrivialMemoryPool::TPoolThreadLink TTrivialMemoryPool::s_dPoolThreadLinks[10]; // GLOBAL: SHH 0x11a721c8
unsigned int TTrivialMemoryPool::s_nPoolThreadLinks; // GLOBAL: SHH 0x11a721bc
bool TTrivialMemoryPool::s_measurePeak; // GLOBAL: SHH 0x11a721c0
unsigned int TTrivialMemoryPool::s_dMeasureBytes[32]; // GLOBAL: SHH 0x11a72138
int TTrivialMemoryPool::s_iMaxMeasureSegment = -1; // GLOBAL: SHH 0x118e22c8
unsigned int TTrivialMemoryPool::s_iBytesForSingleSegmentAtScale1; // GLOBAL: SHH 0x11a721c4































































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




bool TTrivialMemoryPool::Enable() // FUNCTION: SHH 0x100ff9b0
{



	return SetActive(true);
}



bool TTrivialMemoryPool::IsEnabled() // FUNCTION: SHH 0x100ff9c0
{
	int threadId = Threading_GetCurrentThreadIndex();

	TPoolThreadLink* pLink = &s_dPoolThreadLinks[threadId];
	return pLink->nActiveCount > 0;
}



bool TTrivialMemoryPool::Disable() // FUNCTION: SHH 0x100ff9f0
{




	return SetActive(false);
}




void TTrivialMemoryPool::PushMemoryPool(TTrivialMemoryPool* pPool) // FUNCTION: SHH 0x100ffa00
{






	int threadId = Threading_GetCurrentThreadIndex();

	PushPoolThreadLink(pPool, threadId);
}



void TTrivialMemoryPool::PopMemoryPool() // FUNCTION: SHH 0x100ffa20
{
	int threadId = Threading_GetCurrentThreadIndex();

	PopPoolThreadLink(threadId);
}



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

int TTrivialMemoryPool::Query_RemainingAllocatablePools() // FUNCTION: SHH 0x100ffa90
{
	return MAX_EXISTING_MEM_POOL - s_nBoundedMemory;
}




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


static int S_Get3DigitFloat(float f) // STUB: SHH 0x10100450 static S_Get3DigitFloat // The SSE2 comparison converts the truncated integer to double earlier than retail.
{
	int ver_int = static_cast<int>(f * 1000.0);
	if (static_cast<float>(ver_int) < f * 1000.0)
		++ver_int;
	return ver_int % 1000;
}


void TTrivialMemoryPool::MeasureMemory_Output(const TFileName& filename) // STUB: SHH 0x100ffb00 // The report still needs the retail scale and segment-sorting calculations.
{






	ASSERT(s_iMaxMeasureSegment >= 0);
	TArray<TString> dOutput;
	TArray<float> dScale;
	TArray<int> dSortIndex;
	dOutput.Add(TString("======= %d segments ======", s_iMaxMeasureSegment + 1));
	dOutput.Add(TString("=========================="));

	const float bytesPerMegabyte = 1024.0f * 1024.0f;
	unsigned int largestSize = 0;
	for (int i = 0; i <= s_iMaxMeasureSegment; ++i)
	{
		if (s_dMeasureBytes[i] > largestSize)
			largestSize = s_dMeasureBytes[i];
	}
	dOutput.Add(TString("Maximum single size: %5.3f Megs", largestSize / bytesPerMegabyte));
	dOutput.Add(TString("=========================="));
	for (int i = 0; i <= s_iMaxMeasureSegment; ++i)
	{
		float scale = static_cast<float>(s_dMeasureBytes[i]) / s_iBytesForSingleSegmentAtScale1;
		dOutput.Add(TString("[%2d, s] { scale=%6.4f } %5.3f Megs | %4d kilobytes | %7d bytes", i, scale,
			s_dMeasureBytes[i] / bytesPerMegabyte, s_dMeasureBytes[i] / 1024, s_dMeasureBytes[i]));
		dSortIndex.Add(i);
		dScale.Add(scale);
	}
	for (int i = 0; i < dScale.Length() - 1; ++i)
	{
		for (int j = i + 1; j < dScale.Length(); ++j)
		{
			if (dScale[i] < dScale[j])
			{
				float scale = dScale[i];
				dScale[i] = dScale[j];
				dScale[j] = scale;
				int index = dSortIndex[i];
				dSortIndex[i] = dSortIndex[j];
				dSortIndex[j] = index;
			}
		}
	}
	for (int i = 0; i < dScale.Length(); ++i)
	{
		float scale = dScale[i];
		dOutput.Add(TString("   [optimize seg %d] => %d.%03d", dSortIndex[i], static_cast<int>(scale), S_Get3DigitFloat(scale)));
	}
	const TStdFileHandle* file = StdFile::Open(CreateAccess, filename.GetFilePath(KEEP_EXT), false);
	if (StdFile::GetError(file))
		IStandard->base.pAbort(TErrorString("Couldn't create pack output file '%s'", filename.GetFilePath(KEEP_EXT)).GetBuffer());
	else
	{
		for (int i = 0; i < dOutput.Length(); ++i)
		{
			StdFile::Serialize(file, dOutput[i].Length(), const_cast<char*>(dOutput[i].GetBufPtr()));
		}
		StdFile::Close(file);
	}
}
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


TTrivialMemoryPool::~TTrivialMemoryPool() // FUNCTION: SHH 0x101009d0
{
	UnInit();
}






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

void TTrivialMemoryPool::EndAsset() // FUNCTION: SHH 0x10100ec0
{
	ASSERT(m_pCurrentAsset);
	m_pCurrentAsset = 0;
}



void TTrivialMemoryPool::BeginGroup(const char* pPoolName, const char* pGroupName) // FUNCTION: SHH 0x10100f10
{

	m_overview.m_pPoolName = pPoolName;
	m_overview.m_pGroupName = pGroupName;
}

void TTrivialMemoryPool::EndGroup() // FUNCTION: SHH 0x10100f30
{
	m_overview.m_pPoolName = 0;
	m_overview.m_pGroupName = 0;
}





void TTrivialMemoryPool::VerifyListHealth() // FUNCTION: SHH 0x10100f50
{







































}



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



void TTrivialMemoryPool::MoveToFreeList(TTrivialMemoryPool::TAllocationNode* pNode) // FUNCTION: SHH 0x10101030
{
	ASSERT(0);
}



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




void TTrivialMemoryPool::ConsolidateFreeNode(TTrivialMemoryPool::TAllocationNode* pFreeNode) // STUB: SHH 0x101010c0 // The insertion peg and its neighbors use different stack slots.
{
	TAllocationNode* peg = FindFreeListPeg(pFreeNode);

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

	if (peg)
	{
		pFreeNode->m_pNext = peg->m_pNext;
		if (pFreeNode->m_pNext)
			pFreeNode->m_pNext->m_pPrev = pFreeNode;
		peg->m_pNext = pFreeNode;
		pFreeNode->m_pPrev = peg;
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
	TAllocationNode* pPrev = pFreeNode->m_pPrev;
	TAllocationNode* pNext = pFreeNode->m_pNext;

	if (pPrev && (pPrev->m_flags & FLAG_Free) &&
		reinterpret_cast<char*>(pPrev) + pPrev->m_size + sizeof(TAllocationNode) == reinterpret_cast<char*>(pFreeNode))
	{
		pPrev->m_size = pFreeNode->m_size + pPrev->m_size + sizeof(TAllocationNode);
		pPrev->m_pNext = pFreeNode->m_pNext;
		if (pFreeNode->m_pNext)
			pFreeNode->m_pNext->m_pPrev = pPrev;
		pFreeNode = pPrev;
		pNext = pPrev->m_pNext;
		--m_overview.m_nodeCount;
	}

	if (pNext && (pNext->m_flags & FLAG_Free) &&
		reinterpret_cast<char*>(pFreeNode) + pFreeNode->m_size + sizeof(TAllocationNode) == reinterpret_cast<char*>(pNext))
	{
		pFreeNode->m_size = pNext->m_size + pFreeNode->m_size + sizeof(TAllocationNode);
		pFreeNode->m_pNext = pNext->m_pNext;
		if (pFreeNode->m_pNext)
			pFreeNode->m_pNext->m_pPrev = pFreeNode;
		--m_overview.m_nodeCount;
	}


































}



void* TTrivialMemoryPool::AllocateFromPool(unsigned int size, int alignment) // FUNCTION: SHH 0x10101320
{



	if (PoolAllowsFree())
		return AllocateFromPool_Tracked(size, alignment);
	else
		return AllocateFromPool_UnTracked(size, alignment);
}




void* TTrivialMemoryPool::AllocateFromPool_Tracked(unsigned int size, int alignment) // STUB: SHH 0x10101360 // The tracked allocator's aligned split, bookkeeping and assert expansion need further recovery.
{
	ASSERTMSG(m_initialized, TErrorString("Can't use memory pool %d without having initialized it (allocation, size=%d)", m_overview.m_uniqueIdentifier, size));
	ASSERTMSG(alignment >= 4, "Alignment must be >= 4");
	ASSERTMSG((alignment & (alignment - 1)) == 0, TErrorString("Alignment %d invalid - it must be a power of two!", alignment));

	unsigned int alignmentMask = alignment - 1;
	if (!m_pFreeList)
	{
		unsigned int dataAddress = (reinterpret_cast<unsigned int>(m_pRawBlock) + alignmentMask + sizeof(TAllocationNode)) & ~alignmentMask;
		m_pFreeList = reinterpret_cast<TAllocationNode*>(dataAddress) - 1;
		m_pFreeList->m_header = ALLOCATION_HEADER;
		m_pFreeList->m_alignment = reinterpret_cast<char*>(m_pFreeList) - static_cast<char*>(m_pRawBlock);
		m_pFreeList->m_flags = FLAG_Free;
		m_pFreeList->m_pPrev = 0;
		m_pFreeList->m_pNext = 0;
		m_pFreeList->m_size = m_overview.m_absoluteLimit - ((dataAddress - reinterpret_cast<unsigned int>(m_pRawBlock)) >> 2);
		++m_overview.m_nodeCount;
	}

	if (!m_bFailed)
	{
		for (TAllocationNode* pScan = m_pFreeList; pScan;)
		{
			TAllocationNode* pNext = pScan->m_pNext;
			ASSERT((pScan->m_flags & FLAG_InUse) == 0);
			if (!(pScan->m_flags & FLAG_InUse))
			{
				unsigned int pDataBegin = (reinterpret_cast<unsigned int>(pScan + 1) + alignmentMask) & ~alignmentMask;
				unsigned int nAlignmentLoss = pDataBegin - reinterpret_cast<unsigned int>(pScan + 1);
				unsigned int allocationSize = size + nAlignmentLoss;
				if (static_cast<unsigned int>(pScan->m_size) >= allocationSize)
				{
					TAllocationNode* pAllocNode = pScan;
					if (static_cast<unsigned int>(pScan->m_size) == allocationSize && !nAlignmentLoss)
					{
						pScan->m_flags &= ~FLAG_Free;
						pScan->m_flags |= FLAG_InUse;
						pScan->m_alignment = nAlignmentLoss;
						MoveToAllocList(pScan);
						unsigned int base = reinterpret_cast<unsigned int>(m_overview.m_preAssignedAddress);
						ASSERTMSG(pDataBegin >= base && pDataBegin + allocationSize < base + m_overview.m_absoluteLimit, "Allocation is out of range.");
						InitializeMemory(reinterpret_cast<void*>(pDataBegin), size, allocationSize);
						return reinterpret_cast<void*>(pDataBegin);
					}

					pAllocNode = reinterpret_cast<TAllocationNode*>(pDataBegin) - 1;
					ASSERT(reinterpret_cast<unsigned int>(pAllocNode) == reinterpret_cast<unsigned int>(pScan) + nAlignmentLoss);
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

					if (static_cast<unsigned int>(pAllocNode->m_size) > allocationSize + 2 * sizeof(TAllocationNode))
					{
						TAllocationNode* pRemainderNode = reinterpret_cast<TAllocationNode*>(pDataBegin + size);
						ASSERT(reinterpret_cast<char*>(pAllocNode + 1) + size == reinterpret_cast<char*>(pRemainderNode));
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
						ASSERT(reinterpret_cast<char*>(pScan + 1) + pAllocNode->m_size == reinterpret_cast<char*>(pRemainderNode));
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
					InitializeMemory(reinterpret_cast<void*>(pDataBegin), size, allocationSize);
					return reinterpret_cast<void*>(pDataBegin);
				}
			}
			pScan = pNext;
		}
	}

	if (m_bAllowFailure)
	{
		if (m_overview.m_pPoolName)
		{
			IStandard->base.pAbort(TErrorString("\nFixed memory pool \"%s\" could not accommodate an allocation request for %d bytes with alignment of %d bytes from group \"%s\". \nTotal pool size is %d bytes (%d MB), only %d available bytes left in pool.",
				m_overview.m_pPoolName, size, alignment, m_overview.m_pGroupName, m_overview.m_absoluteLimit,
				m_overview.m_absoluteLimit / (1024 * 1024), m_overview.m_bytesAvail).GetBuffer());
		}
		else
		{
			IStandard->base.pAbort(TErrorString("\nFixed memory pool %d could not accommodate an allocation request for %d bytes with alignment of %d bytes.\nTotal pool size is %d bytes (%d MB), only %d available bytes left in pool.",
				m_overview.m_uniqueIdentifier, size, alignment, m_overview.m_absoluteLimit,
				m_overview.m_absoluteLimit / (1024 * 1024), m_overview.m_bytesAvail).GetBuffer());
		}
	}
	m_bFailed = true;
	return 0;
}




























































void* TTrivialMemoryPool::AllocateFromPool_UnTracked(unsigned int size, int alignment) // STUB: SHH 0x10101ad0 // The untracked allocator's second scan, split and failure branches differ from retail.
{
	ASSERTMSG(m_initialized, TErrorString("Can't use memory pool %d without having initialized it (allocation, size=%d)", m_overview.m_uniqueIdentifier, size));
	ASSERTMSG((alignment & (alignment - 1)) == 0, TErrorString("Alignment %d invalid - it must be a power of two!", alignment));
	ASSERTMSG(alignment >= 16, "Alignment must be at least 16");

	unsigned int alignmentMask = alignment - 1;
	int allocationSize = (size + alignment - 1) & ~alignmentMask;
	if (!m_pFreeList && !m_overview.m_allocations)
	{
		m_pFreeList = static_cast<TAllocationNode*>(m_pRawBlock);
		m_pFreeList->m_size = m_overview.m_absoluteLimit;
		m_pFreeList->m_pPrev = 0;
		m_pFreeList->m_pNext = 0;
	}

	if (!m_bFailed)
	{
		for (TAllocationNode* pScan = m_pFreeList; pScan; pScan = pScan->m_pNext)
		{
			if (pScan->m_size < allocationSize || (reinterpret_cast<unsigned int>(pScan) & alignmentMask))
				continue;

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

		for (TAllocationNode* pScan = m_pFreeList; pScan; pScan = pScan->m_pNext)
		{
			int initialSize = pScan->m_size;
			unsigned int address = reinterpret_cast<unsigned int>(pScan);
			unsigned int alignedAddress = (address + alignment - 1) & ~alignmentMask;
			int skipSpace = alignedAddress - address;
			if (!skipSpace)
				continue;

			ASSERT(skipSpace < alignment);
			if (address + pScan->m_size == alignedAddress + allocationSize)
			{
				pScan->m_size -= allocationSize;
				InitializeMemory(reinterpret_cast<void*>(alignedAddress), size, allocationSize);
				return reinterpret_cast<void*>(alignedAddress);
			}

			if (address + pScan->m_size > alignedAddress + allocationSize)
			{
				TAllocationNode* pNewNode = reinterpret_cast<TAllocationNode*>(alignedAddress + allocationSize);
				pNewNode->m_pPrev = pScan;
				pNewNode->m_pNext = pScan->m_pNext;
				if (pNewNode->m_pNext)
					pNewNode->m_pNext->m_pPrev = pNewNode;
				pScan->m_pNext = pNewNode;
				pNewNode->m_size = address + pScan->m_size - (alignedAddress + allocationSize);
				pScan->m_size = alignedAddress - address;
				ASSERT(pNewNode->m_size > 0);
				ASSERT(pScan->m_size > 0);
				ASSERT(pNewNode->m_size + pScan->m_size + allocationSize == initialSize);
				InitializeMemory(reinterpret_cast<void*>(alignedAddress), size, allocationSize);
				return reinterpret_cast<void*>(alignedAddress);
			}
		}
	}

	if (m_bAllowFailure)
	{
		if (m_overview.m_pPoolName)
		{
			IStandard->base.pAbort(TErrorString("\nFixed memory pool \"%s\" could not accommodate an allocation request for %d bytes with alignment of %d bytes from group \"%s\". \nTotal pool size is %d bytes (%d MB), only %d available bytes left in pool.",
				m_overview.m_pPoolName, size, alignment, m_overview.m_pGroupName, m_overview.m_absoluteLimit,
				m_overview.m_absoluteLimit / (1024 * 1024), m_overview.m_bytesAvail).GetBuffer());
		}
		else
		{
			IStandard->base.pAbort(TErrorString("\nFixed memory pool %d could not accommodate an allocation request for %d bytes with alignment of %d bytes.\nTotal pool size is %d bytes (%d MB), only %d available bytes left in pool.",
				m_overview.m_uniqueIdentifier, size, alignment, m_overview.m_absoluteLimit,
				m_overview.m_absoluteLimit / (1024 * 1024), m_overview.m_bytesAvail).GetBuffer());
		}
	}
	else
	{
		m_bFailed = true;
		InitializeMemory(static_cast<char*>(m_overview.m_preAssignedAddress) + m_overview.m_absoluteLimit, size, allocationSize);
	}
	return 0;
}





































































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



bool TTrivialMemoryPool::FreeFromPool(void* pData) // STUB: SHH 0x101021e0 // The breakpoint local and aligned-header restoration use different stack slots.
{


	if (!PoolAllowsFree())
		return false;

	// The original leaves a breakpoint location for the selected free count.
	static unsigned int breakOnFreeCount;
	if (m_overview.m_frees == breakOnFreeCount)
	{
		int breakpoint = 1;
	}

	unsigned char* pBase = static_cast<unsigned char*>(m_pRawBlock);
	unsigned char* pEnd = pBase + m_overview.m_absoluteLimit;

	if (pData >= pBase && pData < pEnd)
	{
		TAllocationNode* pNode = reinterpret_cast<TAllocationNode*>(pData) - 1;
		if (pNode->m_header != ALLOCATION_HEADER)
			return false;
		if (!(pNode->m_flags & FLAG_InUse))
			return false;
		if (pNode->m_pNext && pNode->m_pNext->m_header != ALLOCATION_HEADER)
			return false;
		if (pNode->m_pPrev && pNode->m_pPrev->m_header != ALLOCATION_HEADER)
			return false;

		TAllocationNode* pFreeNode = reinterpret_cast<TAllocationNode*>(reinterpret_cast<unsigned char*>(pNode) - pNode->m_alignment);
		if (pNode->m_alignment > 0)
		{
			TAllocationNode* pSavedNext = pNode->m_pNext;
			TAllocationNode* pSavedPrev = pNode->m_pPrev;
			if (pNode->m_pPrev)
				pNode->m_pPrev->m_pNext = pFreeNode;
			if (pNode->m_pNext)
				pNode->m_pNext->m_pPrev = pFreeNode;
			if (m_pAllocList == pNode)
				m_pAllocList = pFreeNode;

			TAllocationNode cacheNode;
			MemCpy(&cacheNode, pNode, sizeof(cacheNode));
			MemCpy(pFreeNode, &cacheNode, sizeof(cacheNode));
			pFreeNode->m_pPrev = pSavedPrev;
			pFreeNode->m_pNext = pSavedNext;
		}

		int sizeIncludingAlignment = pFreeNode->m_size;
		int size = sizeIncludingAlignment - pFreeNode->m_alignment;
		++m_overview.m_frees;
		m_overview.m_bytesUsed -= size;
		m_overview.m_bytesUsed_IncludingAlignment -= sizeIncludingAlignment;
		m_overview.m_bytesAvail += sizeIncludingAlignment;
		ConsolidateFreeNode(pFreeNode);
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



void TTrivialMemoryPool::Reset() // FUNCTION: SHH 0x101025b0
{
	m_overview.Reset();
	m_pAllocList = 0;
	m_pFreeList = 0;
	m_pCurrentAsset = 0;
	m_nAsset = 0;










}




unsigned int TTrivialMemoryPool::Query_BytesUsed() const // FUNCTION: SHH 0x10102600
{
	return m_overview.m_bytesUsed_IncludingAlignment;
}


unsigned int TTrivialMemoryPool::Query_BytesBudget() const // FUNCTION: SHH 0x10102620
{
	return m_overview.m_monitoredLimit;
}


unsigned int TTrivialMemoryPool::Query_AllocatedSize() const // FUNCTION: SHH 0x10102640
{
	return m_overview.m_absoluteLimit;
}


unsigned int TTrivialMemoryPool::Query_Allocations() const // FUNCTION: SHH 0x10102660
{
	return m_overview.m_allocations;
}


unsigned int TTrivialMemoryPool::Query_Frees() const // FUNCTION: SHH 0x10102680
{
	return m_overview.m_frees;
}


float TTrivialMemoryPool::Query_Efficiency() const // FUNCTION: SHH 0x101026a0
{
	if (!m_overview.m_bytesUsed_IncludingAlignment)
		return 1.0f;

	return static_cast<float>(m_overview.m_bytesUsed) / static_cast<float>(m_overview.m_bytesUsed_IncludingAlignment);
}


float TTrivialMemoryPool::Query_ToBudget() const // FUNCTION: SHH 0x101026f0
{
	return static_cast<float>(m_overview.m_bytesUsed_IncludingAlignment) / static_cast<float>(m_overview.m_monitoredLimit);
}



unsigned int TTrivialMemoryPool::Query_MinimumSize() const // FUNCTION: SHH 0x10102730
{
	return m_overview.m_measurePeakUsed;
}



bool TTrivialMemoryPool::Query_FailedToAllocate() // FUNCTION: SHH 0x10102750
{


	ASSERT(!m_bAllowFailure);
	return m_bFailed;
}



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

// STUB: SHH 0x10103550 (no PDB evidence: ??1?$TArray@M@@UAE@XZ) // The float array destructor differs in cleanup temporaries.

// FUNCTION: SHH 0x10103640 (no PDB evidence: ?OnHeapSwitch@?$TArray@M@@UAEXXZ)

// STUB: SHH 0x10103680 (no PDB evidence: ?OnHeapReset@?$TArray@M@@UAEXXZ) // The float array's heap reset differs in cleanup temporaries.


// Compiler-generated in this object:
// FUNCTION: SHH 0x10103740 ??_G?$TArray@M@@UAEPAXI@Z
