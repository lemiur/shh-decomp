#ifndef STDTRIVIALMEMORYPOOL_H
#define STDTRIVIALMEMORYPOOL_H
#include <exception>
#include "StdMem_Helper.h"
#include "StdMem_Track.h"

enum eTrivialMemoryPoolUse {
	PoolUse_LevelStreaming = 0,
	PoolUse_AudioMisc = 1,
	PoolUse_Strings = 2,
	PoolUse_GenericPool = 3,
	PoolUse_GenericBlock = 4,
	PoolUse_Other = 5,
};
struct TFileName;
struct TTrivialMemoryPool {
	struct TOverview {
		int m_uniqueIdentifier;
		unsigned int m_absoluteLimit;
		unsigned int m_monitoredLimit;
		const char* m_pPoolName;
		const char* m_pGroupName;
		bool m_limitViolated;
		unsigned int m_bytesUsed;
		unsigned int m_bytesUsed_IncludingAlignment;
		unsigned int m_bytesAvail;
		unsigned int m_allocations;
		unsigned int m_frees;
		unsigned int m_measurePeakUsed;
		int m_nodeCount;
		void* m_preAssignedAddress;
		bool m_ownedMemory;
		eTrivialMemoryPoolUse m_poolUseType;
		void Reset(); // stdtrivialmemorypool.h:91
	}; // sizeof 0x40
	struct TAssetReference {
		const char* m_pName;
		int m_totalBytes;
		short m_totalAllocations;
		short m_totalFrees;
		void Reset(const char* pName); // stdtrivialmemorypool.h:114
	}; // sizeof 0xC
	struct TPoolThreadLink {
		TPoolThreadLink(); // stdtrivialmemorypool.h:122
		TTrivialMemoryPool* pPool[8];
		unsigned int stackLevel;
		unsigned int nActiveCount;
	}; // sizeof 0x28
	TTrivialMemoryPool(int uniqueIdentifierIndex, unsigned int absoluteLimit, unsigned int monitoredLimit, eTrivialMemoryPoolUse poolUsageType); // stdtrivialmemorypool.cpp:336
	TTrivialMemoryPool(int uniqueIdentifierIndex, void* pBaseAddress, void* pTopAddress, unsigned int monitoredLimit, eTrivialMemoryPoolUse poolUsageType); // stdtrivialmemorypool.cpp:391
	~TTrivialMemoryPool(); // stdtrivialmemorypool.cpp:418
	void Init(); // stdtrivialmemorypool.cpp:428
	void UnInit(); // stdtrivialmemorypool.cpp:451
	void BeginAsset(const char* pName, bool lookForRepeats); // stdtrivialmemorypool.cpp:482
	void EndAsset(); // stdtrivialmemorypool.cpp:508
	void BeginGroup(const char* pPoolName, const char* pGroupName); // stdtrivialmemorypool.cpp:516
	void EndGroup(); // stdtrivialmemorypool.cpp:523
	void* AllocateFromPool(unsigned int size, int alignment); // stdtrivialmemorypool.cpp:737
	bool FreeFromPool(void* pData); // stdtrivialmemorypool.cpp:1120
	void Reset(); // stdtrivialmemorypool.cpp:1275
	static bool Enable(); // stdtrivialmemorypool.cpp:119
	static bool Disable(); // stdtrivialmemorypool.cpp:139
	static bool IsEnabled(); // stdtrivialmemorypool.cpp:129
	static bool SetActive(bool bActive); // stdtrivialmemorypool.cpp:92
	static void PushMemoryPool(TTrivialMemoryPool* pPool); // stdtrivialmemorypool.cpp:151
	static void PopMemoryPool(); // stdtrivialmemorypool.cpp:166
	static void PushPoolThreadLink(TTrivialMemoryPool* pPool, unsigned int threadId); // stdtrivialmemorypool.cpp:319
	static void PopPoolThreadLink(unsigned int threadId); // stdtrivialmemorypool.cpp:288
	static TTrivialMemoryPool* GetActiveMemoryPool(); // stdtrivialmemorypool.cpp:175
	void VerifyListHealth(); // stdtrivialmemorypool.cpp:533
	unsigned int Query_BytesUsed() const; // stdtrivialmemorypool.cpp:1297
	unsigned int Query_BytesBudget() const; // stdtrivialmemorypool.cpp:1303
	unsigned int Query_Allocations() const; // stdtrivialmemorypool.cpp:1315
	unsigned int Query_Frees() const; // stdtrivialmemorypool.cpp:1321
	float Query_Efficiency() const; // stdtrivialmemorypool.cpp:1327
	float Query_ToBudget() const; // stdtrivialmemorypool.cpp:1336
	bool Query_FailedToAllocate(); // stdtrivialmemorypool.cpp:1350
	unsigned int Query_MinimumSize() const; // stdtrivialmemorypool.cpp:1343
	unsigned int Query_AllocatedSize() const; // stdtrivialmemorypool.cpp:1309
	static TTrivialMemoryPool* s_dInstances[64];
	static unsigned int s_dBoundedMemory[64][2];
	static unsigned int s_nBoundedMemory;
	static int Query_RemainingAllocatablePools(); // stdtrivialmemorypool.cpp:190
	static void MeasureMemory(TTrivialMemoryPool* pPool, int iSegment); // stdtrivialmemorypool.cpp:198
	static void MeasureMemory_Output(const TFileName& filename); // stdtrivialmemorypool.cpp:224
	static TTrivialMemoryPool::TPoolThreadLink s_dPoolThreadLinks[10];
	static unsigned int s_nPoolThreadLinks;
	static bool s_measurePeak;
	static bool s_dMeasureIsDouble[32];
	static unsigned int s_dMeasureBytes[32];
	static int s_iMaxMeasureSegment;
	static unsigned int s_iBytesForSingleSegmentAtScale1;
	static void* Allocate(unsigned int size, int alignment); // stdtrivialmemorypool.cpp:1214
	static bool Free(void* pData); // stdtrivialmemorypool.cpp:1243
	static void AddPoolThreadLink(TTrivialMemoryPool*, unsigned int);
	static bool IsAllocationManaged(unsigned int address, TTrivialMemoryPool** ppOwner); // stdtrivialmemorypool.h:214
	TTrivialMemoryPool::TOverview m_overview;
	TTrivialMemoryPool::TAssetReference m_dAsset[512];
	int m_nAsset;
	TTrivialMemoryPool::TAssetReference* m_pCurrentAsset;
	unsigned int m_threadId;
	int m_userData;
	bool m_initialized;
	enum EAllocationNodeFlags {
		FLAG_None = 0,
		FLAG_InUse = 1,
		FLAG_Free = 2,
	}; // sizeof 0x4
	struct TAllocationNode {
		unsigned char m_header;
		unsigned char m_flags;
		unsigned short m_alignment;
		TTrivialMemoryPool::TAllocationNode* m_pNext;
		TTrivialMemoryPool::TAllocationNode* m_pPrev;
		int m_size;
	}; // sizeof 0x10
protected:
	TTrivialMemoryPool::TAllocationNode* m_pFreeList;
	TTrivialMemoryPool::TAllocationNode* m_pAllocList;
	void* m_pRawBlock;
	bool m_bAllowFailure;
	bool m_bFailed;
	bool PoolAllowsFree(); // stdtrivialmemorypool.cpp:1103
	void InitializeMemory(void* pData, int size, int sizeIncludingAlignment); // stdtrivialmemorypool.cpp:1360
	void ConsolidateFreeNode(TTrivialMemoryPool::TAllocationNode* pFreeNode); // stdtrivialmemorypool.cpp:634
	void* AllocateFromPool_Tracked(unsigned int size, int alignment); // stdtrivialmemorypool.cpp:751
	void* AllocateFromPool_UnTracked(unsigned int size, int alignment); // stdtrivialmemorypool.cpp:923
	void MoveToAllocList(TTrivialMemoryPool::TAllocationNode* pNode); // stdtrivialmemorypool.cpp:578
	void MoveToFreeList(TTrivialMemoryPool::TAllocationNode* pNode); // stdtrivialmemorypool.cpp:606
	TTrivialMemoryPool::TAllocationNode* FindFreeListPeg(TTrivialMemoryPool::TAllocationNode* pNode); // stdtrivialmemorypool.cpp:613
}; // sizeof 0x1864
// Sets the counters to 0 and clears the names. The limits and the address of the pool stay.
inline void TTrivialMemoryPool::TOverview::Reset() // FUNCTION: SHH 0x101034c0
{
	m_nodeCount = 0;
	m_limitViolated = false;
	m_bytesUsed_IncludingAlignment = 0;
	m_bytesUsed = 0;
	m_pGroupName = 0;
	m_pPoolName = 0;
	m_bytesAvail = m_absoluteLimit;
	m_frees = 0;
	m_allocations = 0;
	m_measurePeakUsed = 0;
}
// Starts counting for the named asset. The name is not copied.
inline void TTrivialMemoryPool::TAssetReference::Reset(const char* pName)
{
	m_pName = pName;
	m_totalFrees = 0;
	m_totalAllocations = 0;
	m_totalBytes = 0;
}
// Starts without a pool and with pools disabled.
inline TTrivialMemoryPool::TPoolThreadLink::TPoolThreadLink()
{
	MemSet(pPool, 0, sizeof(pPool));
	stackLevel = 0;
	nActiveCount = 0;
}





























































































































// Creates an object in the current memory pool of the thread, even if pools are disabled otherwise. Without a
// pool, the object goes on the normal heap. So it does when the pool is full, unless that pool has a monitored
// limit: then the game aborts.
template <class T>
inline T* pool_new()
{
	TTrivialMemoryPool::Enable();
	T* pAllocation = new T;
	TTrivialMemoryPool::Disable();
	return pAllocation;
}

// Creates an array in the current memory pool of the thread, or on the normal heap if there is no pool.
template <class T>
inline T* array_pool_new(unsigned int num)
{
	TTrivialMemoryPool::Enable();
	T* pArray = new T[num];
	TTrivialMemoryPool::Disable();
	return pArray;
}
// Returns true if an address lies in a pool and tells which one. It also counts as a free for that pool.
inline bool TTrivialMemoryPool::IsAllocationManaged(unsigned int address, TTrivialMemoryPool** ppOwner)
{
	for (unsigned int i = 0; i < s_nBoundedMemory; i++)
	{
		if (address >= s_dBoundedMemory[i][0] && address < s_dBoundedMemory[i][1])
		{
			s_dInstances[i]->m_overview.m_frees++;
			if (ppOwner)
				*ppOwner = s_dInstances[i];
			return true;
		}
	}
	return false;
}

#endif
