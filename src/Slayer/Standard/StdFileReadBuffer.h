#ifndef STDFILEREADBUFFER_H
#define STDFILEREADBUFFER_H

enum { BUFFER_NUM_BLOCKS = 32, BUFFER_BLOCK_SIZE = 64 * 1024 };

struct TDiscAccessBufferBlock
{
	TDiscAccessBufferBlock();
	void Reserve(unsigned int id);
	void Release();

	TDiscAccessBufferBlock* m_pNextFree;
	int m_id;
	unsigned char m_data[BUFFER_BLOCK_SIZE];
};

struct TDiscAccessBufferPool
{
	TDiscAccessBufferPool();
	unsigned char* RequestBlock(int& id);
	void ReleaseBlock(int id);

private:
	static TDiscAccessBufferBlock m_pool[BUFFER_NUM_BLOCKS];
	TDiscAccessBufferBlock* m_pFreeList;
	TDiscAccessBufferBlock* m_pLastFree;
	unsigned int m_blockIdCounter;
};

#endif
