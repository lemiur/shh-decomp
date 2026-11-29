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

enum eRndAllocationPolicy
{
	RND_MEM_ALLOC_BESTFIT,
	RND_MEM_ALLOC_FROMBOTTOM,
	RND_MEM_ALLOC_FROMTOP
};

struct TRndMemory
{
	typedef TRndStackPool StackPool;
	static void OnMapUnload();
};

struct TRndHeapDebugCategoryStats
{
	const char* m_pName;
	unsigned int m_allocSize;
	unsigned int m_numAllocs;

	TRndHeapDebugCategoryStats() { Clear(); }

	void Clear()
	{
		m_pName = 0;
		m_allocSize = 0;
		m_numAllocs = 0;
	}
};

struct TRndHeapDebugStats
{
	const char* m_name;
	unsigned int m_memBudget;
	unsigned int m_memRemaining;
	unsigned int m_memFailed;
	unsigned int m_numFailedAllocations;
	unsigned int m_memPeak;
	TRndHeapDebugCategoryStats m_categoryStats[32];
	unsigned int m_numCategoryStats;

	void Clear();
};

struct TRndHeap;
struct TMutex;

struct TRndPool
{
private:
	friend struct TRndHeap;

	unsigned int m_offset;
	unsigned int m_size;
	unsigned short m_alignment;
	unsigned char m_heapID;
	unsigned char m_numRefs;
	TRndPool* m_pNextFree;
	TRndPool** m_ppThis;
	TRndPool* m_pNextDead;
	TRndPool* m_pNeighbourPrev;
	TRndPool* m_pNeighbourNext;
	TRndHeapDebugCategoryStats* m_pCategoryStats;

	TRndPool() { Reset(); }
	void Reset();

public:
	void IncreaseRefCount();
	void* GetAddress();
	unsigned int GetSize();
	void Free();
};

struct TRndHeap
{
	struct TPoolBlock
	{
		TRndPool* m_pPool;
		TPoolBlock* m_pNext;
		TPoolBlock** m_ppThis;
		TPoolBlock* m_pNextFree;

		TPoolBlock();
		~TPoolBlock();
	};

private:
	friend struct TRndPool;

	unsigned int m_baseAddress;
	unsigned int m_baseSize;
	unsigned int m_id;
	TRndHeapDebugStats m_debugStats;
	TPoolBlock** m_ppNewPoolBlock;
	TPoolBlock* m_pPoolBlocks;
	TRndPool* m_pLivePool;
	TRndPool* m_pDeadPoolTop;
	TRndPool* m_pDeadPoolBottom;
	TRndPool** m_ppDeadPool;
	TMutex* m_pThreadSafetyMutex;

	void ReleasePool(TRndPool* pFreePool);
	TPoolBlock* AllocPoolBlock();
	void FreePoolBlock(TPoolBlock* pBlock);
	TRndPool* InternalAlloc(unsigned int size, unsigned int hiZSize, eRndStackAlignment alignment,
		eRndAllocationPolicy allocPolicy, bool bAllocHiZ);

public:
	TRndHeap();
	~TRndHeap();
	void Init(void* pHeapMem, unsigned int heapSize, unsigned int hiZSize);
	void Shutdown();
	void Reset();
	unsigned int GetBaseAddress();
	TRndPool* Alloc(unsigned int size, eRndStackAlignment alignment, eRndAllocationPolicy allocPolicy);
	unsigned int GetTotalMemRemaining();
	unsigned int GetTotalMemFailed();
	unsigned int GetNumFailedAllocations();
	static void DumpStats();
	static void PushCategory(const char* categoryName);
	static void PopCategory();
	static unsigned int GetNumHeaps();
	static void GetHeapStats(unsigned int index, TRndHeapDebugStats& debugStats);
	void OnMapUnload();
	static void InitPreAllocated(unsigned int numHandles);
	static void ShutdownPreAllocated();
};

#endif
