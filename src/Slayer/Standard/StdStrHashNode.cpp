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
	unsigned int s_nStringBytesInUse = 0;
	// GLOBAL: SHH 0x11b7e794
	unsigned int s_nNumAllocationsActive = 0;
	// GLOBAL: SHH 0x11b7e798
	unsigned int s_nLargeBlocksActive = 0;
	// GLOBAL: SHH 0x11b7e79c
	unsigned int s_nMedBlocksActive = 0;
	// GLOBAL: SHH 0x11b7e7a0
	unsigned int s_nSmallBlocksActive = 0;
	// GLOBAL: SHH 0x11b7e7a4
	unsigned int s_nLargeBlocksAllocated = 0;
	// GLOBAL: SHH 0x11b7e7a8
	unsigned int s_nMedBlocksAllocated = 0;
	// GLOBAL: SHH 0x11b7e7ac
	unsigned int s_nSmallBlocksAllocated = 0;
	// GLOBAL: SHH 0x11b7e7b0
	unsigned int s_nNumDirectlyAllocated = 0;
	// GLOBAL: SHH 0x11b7e7b4
	unsigned int s_nMedFreesSinceConsolidation = 0;
	// GLOBAL: SHH 0x11b7e7b8
	unsigned int s_nSmallFreesSinceConsolidation = 0;
	// GLOBAL: SHH 0x11b7e7bc
	unsigned int s_nAllocID = 0;
	// GLOBAL: SHH 0x11b7e7c0
	unsigned int s_nLargeStringBytes = 0;
	// GLOBAL: SHH 0x11b7e7c4
	unsigned int s_nBlockBoundary = 0;
	// GLOBAL: SHH 0x11b7e7c8
	bool s_bBlocksAllocated = false;
	// GLOBAL: SHH 0x11b7e7cc
	TDynBlock<LARGE_BLOCK_PAYLOAD>* s_pFreeBlocksLg = 0;
	// GLOBAL: SHH 0x11b7e7d0
	TDynBlock<MEDIUM_BLOCK_PAYLOAD>* s_pFreeBlocksMed = 0;
	// GLOBAL: SHH 0x11b7e7d4
	TDynBlock<SMALL_BLOCK_PAYLOAD>* s_pFreeBlocksSm = 0; struct TPersistentAllocBlock; TPersistentAllocBlock* s_pPersistentBlockHead = 0;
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
















// Reports the memory use of the string system. The "BlockCount" values count all blocks of a size, free or
// used; the "BlocksAllocated" values count those in use. bytesWasted is the room in used blocks minus all
// string bytes; long strings live outside the blocks but are subtracted too, so it can wrap around.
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
		void SetupMemoryPool() // FUNCTION: SHH 0x10c97000
		{
			Mem_Cat_SetStrings(true);
			TDynBlock<LARGE_BLOCK_PAYLOAD>* pBlock = static_cast<TDynBlock<LARGE_BLOCK_PAYLOAD>*>(
				__Mem_Allocate(BLOCK_POOL_BYTES, 16, __FILE__, __LINE__));
			s_pFreeBlocksLg = pBlock;
			s_nLargeBlocksActive = BLOCK_POOL_BYTES / sizeof(*pBlock);
			s_nBlockBoundary = reinterpret_cast<unsigned int>(pBlock);

			const unsigned int nLargeBlockSize = sizeof(TDynBlock<LARGE_BLOCK_PAYLOAD>);
			const unsigned int nMedBlockSize = sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>);
			const unsigned int nSmallBlockSize = sizeof(TDynBlock<SMALL_BLOCK_PAYLOAD>);
			for (unsigned int i = 0; i < BLOCK_POOL_BYTES / nLargeBlockSize; ++i)
			{
				if (i < BLOCK_POOL_BYTES / nLargeBlockSize - 1)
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
		// Allocates memory for a node of the given text length, setting up the string pools on the first call.
		void* AllocateRawMemoryForStrHashNode(int length) // FUNCTION: SHH 0x10c97140
		{
			TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_STRINGHASHNODEMODIFY));
			if (!s_bBlocksAllocated)
				SetupMemoryPool();

			Threading_GetCurrentThreadIndex();
			Mem_Cat_SetStrings(true);
			unsigned int size = TStrHashNode::ComputeRawMemorySize(length);
			void* p = Allocate(size);
			Mem_Cat_SetStrings(false);
			return p;
		}
		// Returns a node's memory to its pool; length must be the text length it was allocated with.
		void FreeRawMemoryForStrHashNode(void* p, int length) // FUNCTION: SHH 0x10c971f0
		{
			TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_STRINGHASHNODEMODIFY));
			unsigned int size = TStrHashNode::ComputeRawMemorySize(length);
			Deallocate(p, size);
		}
	}
}





































// Returns the smallest block size that holds s bytes: small up to 12, medium up to 28, large up to 60. BLK_None
// means it is too big for a block and goes into the pool for long strings.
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

// Turns one free large block into two medium ones; does nothing when no large block is free.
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
// Turns one free medium block into two small ones, splitting a large block first if it has to.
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

// Takes a free medium block, splitting a large one if needed; returns null when the pool is used up.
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

// Takes a free small block, splitting a medium one if needed; returns null when the pool is used up.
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




// Puts a large block back into the list of free blocks, which is kept in order of address.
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

// Puts a medium block into its free list in address order, so that neighbours can be merged later.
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

// Puts a small block into its free list in address order, so that neighbours can be merged later.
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

// Frees a medium block. After more than 128 of these, free neighbours are merged into large blocks.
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

// Frees a small block. After more than 128 of these, free neighbours are merged into bigger blocks.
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

// Joins pairs of free medium blocks that came from the same large block back into large blocks.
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
// Joins pairs of free small blocks that came from the same medium block back into medium blocks.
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
// Allocates s bytes from the block size that fits, or from the long string pool, and updates the counters.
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
// Frees memory from Allocate(); size must be the same as then, because it decides which pool p belongs to.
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
// Copies the text with its terminator. The first reference belongs to the string table.
inline StringsManager::TStrHashNode::TStrHashNode(const char* value, int length)
{
	m_Next = 0;
	m_RefCount = 1;
	m_Length = (unsigned short)length;
	MemCpy(m_Value, value, length + 1);
}
// Expects that the node has already been taken out of its hash chain.
inline StringsManager::TStrHashNode::~TStrHashNode()
{










	ASSERT(!m_Next);
}










// Returns the bytes needed for a node with a text of the given length, including its terminator.
unsigned int StringsManager::TStrHashNode::ComputeRawMemorySize(int length) // FUNCTION: SHH 0x10c97d90
{
	return sizeof(TStrHashNode) + length;
}



// Takes the node that *p points to out of its hash chain, so that *p becomes the next node, and frees it.
void StringsManager::DestroyStrHashNode(StringsManager::TStrHashNode** p) // FUNCTION: SHH 0x10c97da0
{
	TStrHashNode* s = *p;
	*p = s->m_Next;
	int nLen = s->m_Length;
	s->m_Next = 0;
	s->~TStrHashNode();
	FreeRawMemoryForStrHashNode(s, nLen);


}








// Makes the static empty string. Its reference count of 0 marks it as not registered in the string table.
StringsManager::TStrHashNode::TStrHashNode(StringsManager::TStrHashNode::empty_ctor_helper) // FUNCTION: SHH 0x10c97e30
{
	m_Next = 0;
	m_RefCount = 0;
	m_Length = 0;
	m_Value[0] = 0;
}

// Returns the one shared empty node, which is created on the first call.
StringsManager::TStrHashNode& StringsManager::TStrHashNode::MSVC_BugWorkaround() // FUNCTION: SHH 0x10c97e70
{
	static TStrHashNode n((empty_ctor_helper()));
	return n;
}

// Returns the static empty string. It is separate from the "" in the string table and is never freed.
StringsManager::TStrHashNode& StringsManager::EmptyStrHashNode() // FUNCTION: SHH 0x10c97ef0
{
	return TStrHashNode::MSVC_BugWorkaround();
}



// Allocates a node with a copy of the text and stores it in *p. The table's reference is already counted.
void StringsManager::CreateStrHashNode(StringsManager::TStrHashNode** p, const char* value, int length) // FUNCTION: SHH 0x10c97f00
{
	void* rawMemory = AllocateRawMemoryForStrHashNode(length);
	TStrHashNode* s = new (rawMemory) TStrHashNode(value, length);
	*p = s;






}
