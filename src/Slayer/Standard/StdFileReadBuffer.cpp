// StdFileReadBuffer.cpp -- free list for asynchronous read buffers.
#include "StdFileReadBuffer.h"
#include "StdAssert.h"
#include <stdio.h>
#include <exception>

















// GLOBAL: SHH 0x11b7e860
TDiscAccessBufferBlock TDiscAccessBufferPool::m_pool[BUFFER_NUM_BLOCKS];













// Starts as a free block that is not in the free list yet.
TDiscAccessBufferBlock::TDiscAccessBufferBlock() // FUNCTION: SHH 0x10c9e870
	: m_pNextFree(0), m_id(-1)
{
}




// Marks the block as in use, under an id that was not used before.
void TDiscAccessBufferBlock::Reserve(unsigned int id) // FUNCTION: SHH 0x10c9e8a0
{
	m_id = id;
}




// Marks the block as free; putting it back in the free list is up to the pool.
void TDiscAccessBufferBlock::Release() // FUNCTION: SHH 0x10c9e8c0
{
	m_id = -1;
}





// Puts all 32 blocks of 64 KB into the free list.
TDiscAccessBufferPool::TDiscAccessBufferPool() // FUNCTION: SHH 0x10c9e8e0
{
	m_pFreeList = m_pool;
	TDiscAccessBufferBlock* block = m_pool;
	for (int blockIdx = 0; blockIdx < BUFFER_NUM_BLOCKS; ++blockIdx, ++block)
	{
		block->m_pNextFree = m_pool + 1 + blockIdx;
	}

	m_pLastFree = &m_pool[BUFFER_NUM_BLOCKS - 1];
	m_pLastFree->m_pNextFree = 0;
	m_blockIdCounter = 0;
}




// Takes a block from the pool and returns its memory; id receives the number that ReleaseBlock() needs. There
// is no recovery when the pool is empty: it asserts, prints a message and then uses a null pointer.
unsigned char* TDiscAccessBufferPool::RequestBlock(int& id) // FUNCTION: SHH 0x10c9e960
{

	ASSERTMSG(m_pFreeList!=NULL, "Hit free block limit, increase BUFFER_POOL_SIZE!");
	if (m_pFreeList == 0)
	{
		printf("Out of async file buffers!\n");
	}
	TDiscAccessBufferBlock* block = m_pFreeList;
	m_pFreeList = m_pFreeList->m_pNextFree;
	block->Reserve(m_blockIdCounter++);
	id = block->m_id;
	return block->m_data;
}


// Gives a block back to the pool, at the end of the free list. An id of -1 means that there is no block to give
// back.
void TDiscAccessBufferPool::ReleaseBlock(int id) // FUNCTION: SHH 0x10c9ea60
{
	if (id == -1)
	{
		return;
	}

	int blockIdx;
	TDiscAccessBufferBlock* pTargetBlock = m_pool;
	for (blockIdx = 0; blockIdx < BUFFER_NUM_BLOCKS; ++blockIdx, ++pTargetBlock)
	{
		if (pTargetBlock->m_id == id)
		{
			break;
		}
	}







	ASSERTMSG(blockIdx!=BUFFER_NUM_BLOCKS, "Block not found in TDiscAccessBufferPool::ReleaseBlock()!");
	pTargetBlock->Release();
	pTargetBlock->m_pNextFree = 0;
	m_pLastFree->m_pNextFree = pTargetBlock;
	m_pLastFree = pTargetBlock;
	if (!m_pFreeList)
	{
		m_pFreeList = m_pLastFree;
		m_pFreeList->m_pNextFree = 0;
	}
}
