#ifndef RNDMEMORY_H
#define RNDMEMORY_H

enum eRndStackAlignment
{
	RND_MEM_ALIGN_1 = 0,
	RND_MEM_ALIGN_2 = 1,
	RND_MEM_ALIGN_4 = 3,
	RND_MEM_ALIGN_8 = 7,
	RND_MEM_ALIGN_16 = 15,
	RND_MEM_ALIGN_64 = 63,
	RND_MEM_ALIGN_128 = 127,
	RND_MEM_ALIGN_256 = 255,
	RND_MEM_ALIGN_512 = 511,
	RND_MEM_ALIGN_1K = 1023,
	RND_MEM_ALIGN_2K = 2047,
	RND_MEM_ALIGN_4K = 4095,
	RND_MEM_ALIGN_8K = 8191,
	RND_MEM_ALIGN_16K = 16383,
	RND_MEM_ALIGN_32K = 32767,
	RND_MEM_ALIGN_64K = 65535
};

struct TRndStackPool
{
	static void Init(unsigned int bankSize, unsigned int preAllocSize);
	static void Shutdown();
	static void Clear();
	static void* Alloc(unsigned int size, eRndStackAlignment alignment);
	static void* Push(unsigned int size, eRndStackAlignment alignment);
	static void* Pop();
};

#endif
