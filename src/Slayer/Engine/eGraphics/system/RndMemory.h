#ifndef RNDMEMORY_H
#define RNDMEMORY_H

#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdMem_Track.h"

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
	unsigned int GetSize() { return m_size; }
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

enum
{
	RND_STRUCTPOOLFLAG_DEFER_CONSTRUCTION = 1,
	RND_STRUCTPOOLFLAG_SKIP_DESTRUCTION = 2,
	RND_STRUCTPOOLFLAG_ALLOWARRAYBACKDOOR = 4,
};

template <class T>
class TRndStructPool
{
	enum ElementStat
	{
		ELEMENTSTAT_DEAD = 0,
		ELEMENTSTAT_ALIVE = 1,
		ELEMENTSTAT_DESTRUCTABLE = 2,
	};

	struct TRndElement
	{
		T m_data;
		unsigned int m_status;
		TRndElement* m_pNext;

		TRndElement() {}
		~TRndElement() {}
		static void* operator new(unsigned int, TRndElement* pThis) { return pThis; }
		static void operator delete(void*) {}
		static void operator delete(void*, TRndElement*) {}
	};

	unsigned char* m_pStack;
	TRndElement* m_pFree;
	unsigned int m_numElements;
	unsigned int m_flags;
public:
	T* GetHead(); T* GetNext(T* pData); T* New(); void Delete(T* pData);
	TRndStructPool() : m_pStack(0), m_pFree(0), m_numElements(0), m_flags(0) {}
	~TRndStructPool() { Shutdown(); }
	T* Alloc();
	void Free(T* pData);
	T& operator[](int index); bool IsValid(); void Reset();
	void Init(unsigned int numElements, unsigned int creationFlags);
	void Shutdown();
};









template <class T>
inline void TRndStructPool<T>::Shutdown()
{
	if (!(m_flags & RND_STRUCTPOOLFLAG_SKIP_DESTRUCTION))
	{
		TRndElement* pElement = reinterpret_cast<TRndElement*>(m_pStack);
		for (unsigned int i = 0; i < m_numElements; ++i)
		{
			if (pElement->m_status & ELEMENTSTAT_DESTRUCTABLE)
			{
				delete pElement;
			}
			++pElement;
		}
	}
	delete[] m_pStack;
	m_pStack = 0;
	m_pFree = 0;
	m_numElements = 0;
}
template <class T> inline T* TRndStructPool<T>::GetHead() { if (m_pStack) return &reinterpret_cast<TRndElement*>(m_pStack)->m_data; return 0; }
template <class T> inline T* TRndStructPool<T>::GetNext(T* pData) { if (pData) { TRndElement* pElement = reinterpret_cast<TRndElement*>(pData); if (pElement->m_pNext) return &pElement->m_pNext->m_data; } return 0; }
template <class T> inline bool TRndStructPool<T>::IsValid() { return m_pStack != 0; }












































































































template <class T>
inline T* TRndStructPool<T>::New()
{
	if (m_pFree)
	{
		TRndElement* pElement;

		m_pFree->m_status = ELEMENTSTAT_ALIVE;


		if (!(m_flags & RND_STRUCTPOOLFLAG_DEFER_CONSTRUCTION))
		{
			pElement = new (m_pFree) TRndElement;

			if (!(m_flags & RND_STRUCTPOOLFLAG_SKIP_DESTRUCTION))
			{
				pElement->m_status |= ELEMENTSTAT_DESTRUCTABLE;
			}
		}
		else
		{
			pElement = m_pFree;
		}
		m_pFree = m_pFree->m_pNext;

		return &pElement->m_data;
	}

	return 0;
}



template <class T>
inline T* TRndStructPool<T>::Alloc()
{
	if (m_pFree)
	{
		TRndElement* pElement = m_pFree;
		m_pFree->m_status |= ELEMENTSTAT_ALIVE;
		m_pFree = m_pFree->m_pNext;
		return &pElement->m_data;
	}
	return 0;
}
template <class T> inline void TRndStructPool<T>::Delete(T* pData)
{ if (pData && m_pStack) {
		TRndElement* pElement = reinterpret_cast<TRndElement*>(pData);
		ASSERTMSG(((pElement-((TRndElement*)m_pStack))<m_numElements), "Not a member!");
		ASSERTMSG((pElement->m_status & ELEMENTSTAT_ALIVE)==ELEMENTSTAT_ALIVE, "Element already free!");
		if (pElement->m_status & ELEMENTSTAT_DESTRUCTABLE)
			delete pElement;
		pElement->m_status = ELEMENTSTAT_DEAD;
		pElement->m_pNext = m_pFree;
		m_pFree = pElement;
} }






























extern bool g_ShuttingDown; // gamemodules.h: a pool freed during shutdown skips its membership checks

template <class T>
inline void TRndStructPool<T>::Free(T* pData)
{
	if (pData && m_pStack)
	{
		TRndElement* pElement = reinterpret_cast<TRndElement*>(pData);
		if (!g_ShuttingDown) {
			ASSERTMSG(((pElement-((TRndElement*)m_pStack))<m_numElements), "Not a member!");
			ASSERTMSG((pElement->m_status & ELEMENTSTAT_ALIVE)==ELEMENTSTAT_ALIVE, "Element already free!");
		}
		pElement->m_status &= ~ELEMENTSTAT_ALIVE;
		pElement->m_pNext = m_pFree;
		m_pFree = pElement;
	}
}









template <class T>
inline T& TRndStructPool<T>::operator[](int index)
{
	ASSERTMSG(m_flags & RND_STRUCTPOOLFLAG_ALLOWARRAYBACKDOOR, "Cannot access this as an array!");
	ASSERTMSG(index >= 0 && index < m_numElements, "Array element out of range!");

	TRndElement* pElement = &reinterpret_cast<TRndElement*>(m_pStack)[index];
	return pElement->m_data;
}







template <class T>
inline void TRndStructPool<T>::Reset()
{
	if (m_numElements)
	{
		TRndElement* pElement = reinterpret_cast<TRndElement*>(m_pStack);
		unsigned int count = m_numElements;
		while (count--)
		{
			pElement->m_status &= ~ELEMENTSTAT_ALIVE;
			pElement->m_pNext = pElement + 1;
			++pElement;
		}
		--pElement;
		pElement->m_pNext = 0;
		m_pFree = reinterpret_cast<TRndElement*>(m_pStack);
	}
}















































template <class T>
inline void TRndStructPool<T>::Init(unsigned int numElements, unsigned int creationFlags)
{
	ASSERT(m_numElements==0);
	m_pStack = new unsigned char[sizeof(TRndElement) * numElements];
	m_numElements = numElements;
	m_flags = creationFlags;

	unsigned int status = creationFlags ? ELEMENTSTAT_DEAD : ELEMENTSTAT_DESTRUCTABLE;
	if (m_numElements)
	{
		TRndElement* pElement = reinterpret_cast<TRndElement*>(m_pStack);
		unsigned int count = m_numElements;
		while (count--)
		{
			if (!(m_flags & RND_STRUCTPOOLFLAG_DEFER_CONSTRUCTION))
			{
				pElement = new (pElement) TRndElement;
			}
			pElement->m_status = status;
			pElement->m_pNext = pElement + 1;
			++pElement;
		}
		--pElement;
		pElement->m_pNext = 0;
		m_pFree = reinterpret_cast<TRndElement*>(m_pStack);
	}
}

#endif
