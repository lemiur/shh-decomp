#include "StdStrHashNode.h"
#include "StdTrivialMemoryPool.h"
#include "StdAssert.h"
#include "StdCriticalSection.h"
#include "StdMem_Track.h"
#include "StdMem_Helper.h"
#include "StdMemory.h"
#include "../StdOS/StdThreading.h"
#include <new>

namespace StringsManager
{
	enum EBlockSize { BLK_None, BLK_Large, BLK_Med, BLK_Small };
	enum { LARGE_BLOCK_PAYLOAD = 60, MEDIUM_BLOCK_PAYLOAD = 28, SMALL_BLOCK_PAYLOAD = 12 };
	enum { BLOCK_POOL_BYTES = 16 * 1024 * 1024, LARGE_STRING_POOL_BYTES = 5 * 1024 * 1024 };

	template <int N>
	struct TDynBlock
	{
		char pData[N];
		TDynBlock* pNextBlock;
	};

	// GLOBAL: SHH 0x11b7e78c
	TTrivialMemoryPool* g_pLargeStringPool;
	// GLOBAL: SHH 0x11b7e790
	unsigned int s_nStringBytesInUse;
	// GLOBAL: SHH 0x11b7e794
	unsigned int s_nNumAllocationsActive;
	// GLOBAL: SHH 0x11b7e798
	unsigned int s_nLargeBlocksActive;
	// GLOBAL: SHH 0x11b7e79c
	unsigned int s_nMedBlocksActive;
	// GLOBAL: SHH 0x11b7e7a0
	unsigned int s_nSmallBlocksActive;
	// GLOBAL: SHH 0x11b7e7a4
	unsigned int s_nLargeBlocksAllocated;
	// GLOBAL: SHH 0x11b7e7a8
	unsigned int s_nMedBlocksAllocated;
	// GLOBAL: SHH 0x11b7e7ac
	unsigned int s_nSmallBlocksAllocated;
	// GLOBAL: SHH 0x11b7e7b0
	unsigned int s_nNumDirectlyAllocated;
	// GLOBAL: SHH 0x11b7e7b4
	unsigned int s_nMedFreesSinceConsolidation;
	// GLOBAL: SHH 0x11b7e7b8
	unsigned int s_nSmallFreesSinceConsolidation;
	// GLOBAL: SHH 0x11b7e7bc
	unsigned int s_nAllocID;
	// GLOBAL: SHH 0x11b7e7c0
	unsigned int s_nLargeStringBytes;
	// GLOBAL: SHH 0x11b7e7c4
	unsigned int s_nBlockBoundary;
	// GLOBAL: SHH 0x11b7e7c8
	bool s_bBlocksAllocated;
	// GLOBAL: SHH 0x11b7e7cc
	TDynBlock<LARGE_BLOCK_PAYLOAD>* s_pFreeBlocksLg;
	// GLOBAL: SHH 0x11b7e7d0
	TDynBlock<MEDIUM_BLOCK_PAYLOAD>* s_pFreeBlocksMed;
	// GLOBAL: SHH 0x11b7e7d4
	TDynBlock<SMALL_BLOCK_PAYLOAD>* s_pFreeBlocksSm;
	void* Allocate(unsigned int s);
	void Deallocate(void* p, unsigned int size);
	EBlockSize DetermineAllocationBlockSize(unsigned int s);
	void SplitLargeBlock();
	void SplitMediumBlock();
	void ConsolidateMediumBlocks();
	void ConsolidateSmallBlocks();
	void* AllocateLargeBlock(unsigned int s);
	void AddLargeBlockToFreeList(TDynBlock<LARGE_BLOCK_PAYLOAD>* pBlock);
	void FreeLargeBlock(void* p);
	void* AllocateMediumBlock(unsigned int s);
	void AddMediumBlockToFreeList(TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pBlock);
	void FreeMediumBlock(void* p);
	void* AllocateSmallBlock(unsigned int s);
	void AddSmallBlockToFreeList(TDynBlock<SMALL_BLOCK_PAYLOAD>* pBlock);
	void FreeSmallBlock(void* p);

	namespace
	{
		void SetupMemoryPool();
		void* AllocateRawMemoryForStrHashNode(int length);
		void FreeRawMemoryForStrHashNode(void* p, int length);
	}
}



















void StringsManager::GetDebugInfo(unsigned int& numBytesInUse, unsigned int& numStringsInUse, unsigned int& lgBlockCount, unsigned int& medBlockCount, unsigned int& smBlockCount, unsigned int& lgBlocksAllocated, unsigned int& medBlocksAllocated, unsigned int& smBlocksAllocated, unsigned int& bytesWasted, unsigned int& largeStringBytes) // FUNCTION: SHH 0x10c96f30
{
	numBytesInUse = s_nStringBytesInUse;
	numStringsInUse = s_nNumAllocationsActive;
	lgBlockCount = s_nLargeBlocksActive;
	medBlockCount = s_nMedBlocksActive;
	smBlockCount = s_nSmallBlocksActive;
	lgBlocksAllocated = s_nLargeBlocksAllocated;
	medBlocksAllocated = s_nMedBlocksAllocated;
	smBlocksAllocated = s_nSmallBlocksAllocated;
	bytesWasted = 0;
	bytesWasted += s_nLargeBlocksAllocated * LARGE_BLOCK_PAYLOAD;
	bytesWasted += s_nMedBlocksAllocated * MEDIUM_BLOCK_PAYLOAD;
	bytesWasted += s_nSmallBlocksAllocated * SMALL_BLOCK_PAYLOAD;
	bytesWasted -= s_nStringBytesInUse;
	largeStringBytes = 0;
	if (g_pLargeStringPool)
		largeStringBytes = g_pLargeStringPool->m_overview.m_bytesUsed_IncludingAlignment;



}
namespace StringsManager
{
	namespace
	{
		void SetupMemoryPool() // STUB: SHH 0x10c97000 // VC8 emits a different anonymous-namespace key for this definition.
		{
			Mem_Cat_SetStrings(true);
			TDynBlock<LARGE_BLOCK_PAYLOAD>* pBlock = static_cast<TDynBlock<LARGE_BLOCK_PAYLOAD>*>(
				__Mem_Allocate(BLOCK_POOL_BYTES, 16, __FILE__, __LINE__));
			s_pFreeBlocksLg = pBlock;
			s_nLargeBlocksActive = BLOCK_POOL_BYTES / sizeof(*pBlock);
			s_nBlockBoundary = reinterpret_cast<unsigned int>(pBlock);

			const unsigned int largeBlockSize = sizeof(TDynBlock<LARGE_BLOCK_PAYLOAD>);
			const unsigned int medBlockSize = sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>);
			const unsigned int smallBlockSize = sizeof(TDynBlock<SMALL_BLOCK_PAYLOAD>);
			for (unsigned int i = 0; i < BLOCK_POOL_BYTES / largeBlockSize; ++i)
			{
				if (i < BLOCK_POOL_BYTES / largeBlockSize - 1)
					pBlock->pNextBlock = pBlock + 1;
				else
					pBlock->pNextBlock = 0;
				++pBlock;
			}
			s_bBlocksAllocated = true;
			g_pLargeStringPool = new TTrivialMemoryPool(0, LARGE_STRING_POOL_BYTES, 0, PoolUse_Strings);
			g_pLargeStringPool->Init();
			Mem_Cat_SetStrings(false);
		}

		void* AllocateRawMemoryForStrHashNode(int length) // STUB: SHH 0x10c97140 // VC8 emits a different anonymous-namespace key for this definition.
		{
			TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_HEAPSWITCH_RENDER));
			if (!s_bBlocksAllocated)
				SetupMemoryPool();

			Threading_GetCurrentThreadIndex();
			Mem_Cat_SetStrings(true);
			unsigned int size = TStrHashNode::ComputeRawMemorySize(length);
			void* p = Allocate(size);
			Mem_Cat_SetStrings(false);
			return p;
		}

		void FreeRawMemoryForStrHashNode(void* p, int length) // STUB: SHH 0x10c971f0 // VC8 emits a different anonymous-namespace key for this definition.
		{
			TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_HEAPSWITCH_RENDER));
			unsigned int size = TStrHashNode::ComputeRawMemorySize(length);
			Deallocate(p, size);
		}
	}
}







































StringsManager::EBlockSize StringsManager::DetermineAllocationBlockSize(unsigned int s) // FUNCTION: SHH 0x10c97270
{
	if (s > LARGE_BLOCK_PAYLOAD)
		return BLK_None;
	if (s > MEDIUM_BLOCK_PAYLOAD)
		return BLK_Large;
	if (s > SMALL_BLOCK_PAYLOAD)
		return BLK_Med;
	return BLK_Small;

}


void StringsManager::SplitLargeBlock() // FUNCTION: SHH 0x10c972a0
{



	ASSERTMSG(!s_pFreeBlocksMed, "Shouldn't split large blocks when mediums are available!");
	if (!s_pFreeBlocksLg)
		return;

	TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pSplitBlock = reinterpret_cast<TDynBlock<MEDIUM_BLOCK_PAYLOAD>*>(s_pFreeBlocksLg);
	s_pFreeBlocksLg = s_pFreeBlocksLg->pNextBlock;

	unsigned int numMedBlocks = sizeof(TDynBlock<LARGE_BLOCK_PAYLOAD>) / sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>);

	ASSERT(numMedBlocks);

	TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pBlock = pSplitBlock;
	for (unsigned int i = 0; i < numMedBlocks - 1; ++i)
	{
		pBlock->pNextBlock = pBlock + 1;
		pBlock = pBlock->pNextBlock;
	}
	pBlock->pNextBlock = 0;
	s_pFreeBlocksMed = pSplitBlock;
	--s_nLargeBlocksActive;
	s_nMedBlocksActive += sizeof(TDynBlock<LARGE_BLOCK_PAYLOAD>) / sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>);




}

void StringsManager::SplitMediumBlock() // FUNCTION: SHH 0x10c97400
{
	ASSERTMSG(!s_pFreeBlocksSm, "Shouldn't split medium blocks when smalls are available!");
	if (!s_pFreeBlocksMed)
	{
		SplitLargeBlock();
		if (!s_pFreeBlocksMed)
			return;
	}

	TDynBlock<SMALL_BLOCK_PAYLOAD>* pSplitBlock = reinterpret_cast<TDynBlock<SMALL_BLOCK_PAYLOAD>*>(s_pFreeBlocksMed);
	s_pFreeBlocksMed = s_pFreeBlocksMed->pNextBlock;

	unsigned int numSmallBlocks = sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>) / sizeof(TDynBlock<SMALL_BLOCK_PAYLOAD>);


	ASSERT(numSmallBlocks);

	TDynBlock<SMALL_BLOCK_PAYLOAD>* pBlock = pSplitBlock;
	for (unsigned int i = 0; i < numSmallBlocks - 1; ++i)
	{
		pBlock->pNextBlock = pBlock + 1;
		pBlock = pBlock->pNextBlock;
	}
	pBlock->pNextBlock = 0;
	s_pFreeBlocksSm = pSplitBlock;
	--s_nMedBlocksActive;
	s_nSmallBlocksActive += sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>) / sizeof(TDynBlock<SMALL_BLOCK_PAYLOAD>);






}
void* StringsManager::AllocateLargeBlock(unsigned int s) // FUNCTION: SHH 0x10c97570
{
	if (s_pFreeBlocksLg)
	{
		TDynBlock<LARGE_BLOCK_PAYLOAD>* pBlock = s_pFreeBlocksLg;
		s_pFreeBlocksLg = s_pFreeBlocksLg->pNextBlock;
		++s_nLargeBlocksAllocated;
		ASSERT((s_nLargeBlocksAllocated + s_nMedBlocksAllocated + s_nSmallBlocksAllocated + s_nNumDirectlyAllocated) == s_nNumAllocationsActive+1);
		return pBlock;
	}
	return 0;



}


void* StringsManager::AllocateMediumBlock(unsigned int s) // FUNCTION: SHH 0x10c97600
{
	if (!s_pFreeBlocksMed)
		SplitLargeBlock();

	if (s_pFreeBlocksMed)
	{
		TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pBlock = s_pFreeBlocksMed;
		s_pFreeBlocksMed = s_pFreeBlocksMed->pNextBlock;
		++s_nMedBlocksAllocated;


		ASSERT((s_nLargeBlocksAllocated + s_nMedBlocksAllocated + s_nSmallBlocksAllocated + s_nNumDirectlyAllocated) == s_nNumAllocationsActive+1);
		return pBlock;
	}
	return 0;





}


void* StringsManager::AllocateSmallBlock(unsigned int s) // FUNCTION: SHH 0x10c976a0
{
	if (!s_pFreeBlocksSm)
		SplitMediumBlock();

	if (s_pFreeBlocksSm)
	{
		TDynBlock<SMALL_BLOCK_PAYLOAD>* pBlock = s_pFreeBlocksSm;
		s_pFreeBlocksSm = s_pFreeBlocksSm->pNextBlock;
		++s_nSmallBlocksAllocated;
		ASSERT((s_nLargeBlocksAllocated + s_nMedBlocksAllocated + s_nSmallBlocksAllocated + s_nNumDirectlyAllocated) == s_nNumAllocationsActive+1);
		return pBlock;
	}
	return 0;





}





void StringsManager::AddLargeBlockToFreeList(StringsManager::TDynBlock<60>* pBlock) // FUNCTION: SHH 0x10c97740
{
	TDynBlock<LARGE_BLOCK_PAYLOAD>* pRunner = s_pFreeBlocksLg;
	TDynBlock<LARGE_BLOCK_PAYLOAD>* pPrev = 0;

	while (pRunner)
	{
		if (pRunner > pBlock)
			break;
		pPrev = pRunner;
		pRunner = pRunner->pNextBlock;
	}

	if (pPrev)
	{
		pBlock->pNextBlock = pPrev->pNextBlock;
		pPrev->pNextBlock = pBlock;
	}
	else
	{
		pBlock->pNextBlock = s_pFreeBlocksLg;
		s_pFreeBlocksLg = pBlock;
	}
}


void StringsManager::AddMediumBlockToFreeList(StringsManager::TDynBlock<28>* pBlock) // FUNCTION: SHH 0x10c977b0
{
	TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pRunner = s_pFreeBlocksMed;
	TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pPrev = 0;

	while (pRunner)
	{
		if (pRunner > pBlock)
			break;
		pPrev = pRunner;
		pRunner = pRunner->pNextBlock;
	}

	if (pPrev)
	{
		pBlock->pNextBlock = pPrev->pNextBlock;
		pPrev->pNextBlock = pBlock;
	}
	else
	{
		pBlock->pNextBlock = s_pFreeBlocksMed;
		s_pFreeBlocksMed = pBlock;
	}
}


void StringsManager::AddSmallBlockToFreeList(StringsManager::TDynBlock<12>* pBlock) // FUNCTION: SHH 0x10c97820
{
	TDynBlock<SMALL_BLOCK_PAYLOAD>* pRunner = s_pFreeBlocksSm;
	TDynBlock<SMALL_BLOCK_PAYLOAD>* pPrev = 0;

	while (pRunner)
	{
		if (pRunner > pBlock)
			break;
		pPrev = pRunner;
		pRunner = pRunner->pNextBlock;
	}

	if (pPrev)
	{
		pBlock->pNextBlock = pPrev->pNextBlock;
		pPrev->pNextBlock = pBlock;
	}
	else
	{
		pBlock->pNextBlock = s_pFreeBlocksSm;
		s_pFreeBlocksSm = pBlock;
	}
}
void StringsManager::FreeLargeBlock(void* p) // FUNCTION: SHH 0x10c97890
{
	TDynBlock<LARGE_BLOCK_PAYLOAD>* pBlock = static_cast<TDynBlock<LARGE_BLOCK_PAYLOAD>*>(p);
	AddLargeBlockToFreeList(pBlock);
	--s_nLargeBlocksAllocated;
	ASSERT((s_nLargeBlocksAllocated + s_nMedBlocksAllocated + s_nSmallBlocksAllocated + s_nNumDirectlyAllocated) == s_nNumAllocationsActive-1);

}


void StringsManager::FreeMediumBlock(void* p) // FUNCTION: SHH 0x10c97910
{
	TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pBlock = static_cast<TDynBlock<MEDIUM_BLOCK_PAYLOAD>*>(p);
	AddMediumBlockToFreeList(pBlock);
	--s_nMedBlocksAllocated;
	ASSERT((s_nLargeBlocksAllocated + s_nMedBlocksAllocated + s_nSmallBlocksAllocated + s_nNumDirectlyAllocated) == s_nNumAllocationsActive-1);

	++s_nMedFreesSinceConsolidation;
	if (s_nMedFreesSinceConsolidation > 128)
	{
		ConsolidateMediumBlocks();
	}
}


void StringsManager::FreeSmallBlock(void* p) // FUNCTION: SHH 0x10c979b0
{
	TDynBlock<SMALL_BLOCK_PAYLOAD>* pBlock = static_cast<TDynBlock<SMALL_BLOCK_PAYLOAD>*>(p);
	AddSmallBlockToFreeList(pBlock);
	--s_nSmallBlocksAllocated;
	ASSERT((s_nLargeBlocksAllocated + s_nMedBlocksAllocated + s_nSmallBlocksAllocated + s_nNumDirectlyAllocated) == s_nNumAllocationsActive-1);

	++s_nSmallFreesSinceConsolidation;
	if (s_nSmallFreesSinceConsolidation > 128)
	{
		ConsolidateSmallBlocks();
		ConsolidateMediumBlocks();
	}
}


void StringsManager::ConsolidateMediumBlocks() // FUNCTION: SHH 0x10c97a50
{
	TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pBlock = s_pFreeBlocksMed;
	TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pPrev = 0;
	while (pBlock)
	{
		bool bAligned = (reinterpret_cast<unsigned int>(pBlock) - s_nBlockBoundary) % sizeof(TDynBlock<LARGE_BLOCK_PAYLOAD>) == 0;
		if (bAligned && pBlock->pNextBlock &&
			reinterpret_cast<const char*>(pBlock->pNextBlock) - reinterpret_cast<const char*>(pBlock) == sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>))
		{
			if (pPrev)
				pPrev->pNextBlock = pBlock->pNextBlock->pNextBlock;
			else
				s_pFreeBlocksMed = pBlock->pNextBlock->pNextBlock;

			++s_nLargeBlocksActive;
			s_nMedBlocksActive -= sizeof(TDynBlock<LARGE_BLOCK_PAYLOAD>) / sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>);
			AddLargeBlockToFreeList(reinterpret_cast<TDynBlock<LARGE_BLOCK_PAYLOAD>*>(pBlock));
			pPrev = 0;
			pBlock = s_pFreeBlocksMed;
			continue;
		}
		pPrev = pBlock;
		pBlock = pBlock->pNextBlock;
	}
	s_nMedFreesSinceConsolidation = 0;







}

void StringsManager::ConsolidateSmallBlocks() // FUNCTION: SHH 0x10c97b30
{
	TDynBlock<SMALL_BLOCK_PAYLOAD>* pBlock = s_pFreeBlocksSm;
	TDynBlock<SMALL_BLOCK_PAYLOAD>* pPrev = 0;
	while (pBlock)
	{
		bool bAligned = (reinterpret_cast<unsigned int>(pBlock) - s_nBlockBoundary) % sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>) == 0;
		if (bAligned && pBlock->pNextBlock &&
			reinterpret_cast<const char*>(pBlock->pNextBlock) - reinterpret_cast<const char*>(pBlock) == sizeof(TDynBlock<SMALL_BLOCK_PAYLOAD>))
		{
			if (pPrev)
				pPrev->pNextBlock = pBlock->pNextBlock->pNextBlock;
			else
				s_pFreeBlocksSm = pBlock->pNextBlock->pNextBlock;

			++s_nMedBlocksActive;
			s_nSmallBlocksActive -= sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>) / sizeof(TDynBlock<SMALL_BLOCK_PAYLOAD>);
			AddMediumBlockToFreeList(reinterpret_cast<TDynBlock<MEDIUM_BLOCK_PAYLOAD>*>(pBlock));
			pPrev = 0;
			pBlock = s_pFreeBlocksSm;
			continue;
		}
		pPrev = pBlock;
		pBlock = pBlock->pNextBlock;
	}
	s_nSmallFreesSinceConsolidation = 0;







}

void* StringsManager::Allocate(unsigned int s) // FUNCTION: SHH 0x10c97c10
{
	void* pBlock = 0;

	TTrivialMemoryPool::PushMemoryPool(0);
	switch (DetermineAllocationBlockSize(s))
	{
	case BLK_Large:
		pBlock = AllocateLargeBlock(s);
		break;
	case BLK_Med:
		pBlock = AllocateMediumBlock(s);
		break;
	case BLK_Small:
		pBlock = AllocateSmallBlock(s);
		break;
	default:
		pBlock = g_pLargeStringPool->AllocateFromPool(s, 16);
		s_nLargeStringBytes += s;
		++s_nNumDirectlyAllocated;
		break;
	}

	s_nStringBytesInUse += s;
	++s_nNumAllocationsActive;
	++s_nAllocID;
	TTrivialMemoryPool::PopMemoryPool();

	return pBlock;













































}

void StringsManager::Deallocate(void* p, unsigned int size) // FUNCTION: SHH 0x10c97cf0
{
	switch (DetermineAllocationBlockSize(size))
	{
	case BLK_Large:
		FreeLargeBlock(p);
		break;
	case BLK_Med:
		FreeMediumBlock(p);
		break;
	case BLK_Small:
		FreeSmallBlock(p);
		break;
	default:
		g_pLargeStringPool->FreeFromPool(p);
		s_nLargeStringBytes -= size;
		--s_nNumDirectlyAllocated;
		break;
	}
	s_nStringBytesInUse -= size;
	--s_nNumAllocationsActive;










}

inline StringsManager::TStrHashNode::TStrHashNode(const char* value, int length)
{
	m_Next = 0;
	m_RefCount = 1;
	m_Length = (unsigned short)length;
	MemCpy(m_Value, value, length + 1);
}

inline StringsManager::TStrHashNode::~TStrHashNode()
{










	ASSERT(!m_Next);
}











unsigned int StringsManager::TStrHashNode::ComputeRawMemorySize(int length) // FUNCTION: SHH 0x10c97d90
{
	return sizeof(TStrHashNode) + length;
}




void StringsManager::DestroyStrHashNode(StringsManager::TStrHashNode** p) // FUNCTION: SHH 0x10c97da0
{
	TStrHashNode* s = *p;
	*p = s->m_Next;
	int nLen = s->m_Length;
	s->m_Next = 0;
	s->~TStrHashNode();
	FreeRawMemoryForStrHashNode(s, nLen);


}









StringsManager::TStrHashNode::TStrHashNode(StringsManager::TStrHashNode::empty_ctor_helper) // FUNCTION: SHH 0x10c97e30
{
	m_Next = 0;
	m_RefCount = 0;
	m_Length = 0;
	m_Value[0] = 0;
}


StringsManager::TStrHashNode& StringsManager::TStrHashNode::MSVC_BugWorkaround() // FUNCTION: SHH 0x10c97e70
{
	static TStrHashNode n((empty_ctor_helper()));
	return n;
}


StringsManager::TStrHashNode& StringsManager::EmptyStrHashNode() // FUNCTION: SHH 0x10c97ef0
{
	return TStrHashNode::MSVC_BugWorkaround();
}




void StringsManager::CreateStrHashNode(StringsManager::TStrHashNode** p, const char* value, int length) // FUNCTION: SHH 0x10c97f00
{
	void* rawMemory = AllocateRawMemoryForStrHashNode(length);
	TStrHashNode* s = new (rawMemory) TStrHashNode(value, length);
	*p = s;






}
