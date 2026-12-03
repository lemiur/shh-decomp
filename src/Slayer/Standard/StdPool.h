#ifndef STDPOOL_H
#define STDPOOL_H

#include "StdPlacementNew.h"
#include "StdContainerManager.h"
#include "StdMem_Track.h"
#include "StdAssert.h"

template <class T>
struct TSimplePool : public TStdContainerManaged
{
	struct SimplePoolHeader
	{
		SimplePoolHeader* m_pPrevious;
		SimplePoolHeader* m_pNext;
		unsigned int m_padding[2];
	};

	struct SimplePoolNode : public SimplePoolHeader
	{
		unsigned char m_Data[sizeof(T)];
	};

	virtual void OnHeapSwitch();
	virtual void OnHeapReset();

protected:
	SimplePoolNode* m_pPreAllocListPersistent;
	int m_nPreAllocCountPersistent;

private:
	SimplePoolNode* m_pAllocationList;
	SimplePoolNode* m_pFreeList;
	SimplePoolNode* m_pPreAllocList;
	int m_nPreAllocCount;

	TSimplePool(const TSimplePool<T>&);
	TSimplePool<T>& operator=(const TSimplePool<T>&);
	SimplePoolNode* GetMemory();

public:
	TSimplePool();
	virtual ~TSimplePool();
	void OnMapUnload();
	void CleanupLevelHeapItems();
	void PreAllocate(int nNodes);
	T* Alloc();
	void Free(T* ptr);
	void Reset();
};








































































template <class T>
inline TSimplePool<T>::TSimplePool()
	: m_pPreAllocListPersistent(0), m_nPreAllocCountPersistent(0),
	  m_pAllocationList(0), m_pFreeList(0), m_pPreAllocList(0), m_nPreAllocCount(0)
{
	Managed_Register();
}

template <class T>
inline TSimplePool<T>::~TSimplePool()
{
	Reset();
	Managed_UnRegister();
}
















































template <class T>
inline void TSimplePool<T>::OnHeapSwitch()
{
	m_pPreAllocListPersistent = m_pPreAllocList;
	m_nPreAllocCountPersistent = m_nPreAllocCount;
}

template <class T>
inline void TSimplePool<T>::OnHeapReset()
{
	Reset();
	m_nPreAllocCount = m_nPreAllocCountPersistent;
	m_pPreAllocList = m_pPreAllocListPersistent;
	m_pFreeList = m_pPreAllocList;
}

template <class T>
inline void TSimplePool<T>::PreAllocate(int nNodes)
{
	m_pPreAllocList = new SimplePoolNode[nNodes];
	m_nPreAllocCount = nNodes;
	SimplePoolNode* pWalk = m_pPreAllocList;
	int iNode = 0;
	while (iNode < nNodes)
	{
		if (iNode == 0)
			pWalk->m_pPrevious = 0;
		else
			pWalk->m_pPrevious = pWalk - 1;
		if (iNode == nNodes - 1)
			pWalk->m_pNext = m_pFreeList;
		else
			pWalk->m_pNext = pWalk + 1;
		++iNode;
		++pWalk;
	}
	m_pFreeList = m_pPreAllocList;
}

template <class T>
inline void TSimplePool<T>::Reset()
{
	while (m_pAllocationList)
	{
		SimplePoolNode* node = m_pAllocationList;
		SimplePoolNode* next = static_cast<SimplePoolNode*>(node->m_pNext);
		Free(reinterpret_cast<T*>(node->m_Data));
		m_pAllocationList = next;
	}
	while (m_pFreeList)
	{
		SimplePoolNode* node = m_pFreeList;
		m_pFreeList = static_cast<SimplePoolNode*>(node->m_pNext);
		if (node)
		{
			if (!m_pPreAllocList || node < m_pPreAllocList || node > m_pPreAllocList + m_nPreAllocCount)
			{
				if (!Mem_DataIsInGlobalHeap(node))
				{
					Mem_Free(node);
				}
			}
		}
	}
	if (m_pPreAllocList)
	{
		if (!Mem_DataIsInGlobalHeap(m_pPreAllocList))
		{
			delete[] m_pPreAllocList;
		}
		m_pPreAllocList = 0;
		m_nPreAllocCount = 0;
	}
	m_pAllocationList = 0;
	m_pFreeList = 0;
}



















template <class T>
inline typename TSimplePool<T>::SimplePoolNode* TSimplePool<T>::GetMemory()
{
	SimplePoolNode* node = 0;
	if (m_pFreeList)
	{
		node = m_pFreeList;
		m_pFreeList = static_cast<SimplePoolNode*>(node->m_pNext);
		node->m_pNext = m_pAllocationList;
		if (m_pAllocationList)
		{
			m_pAllocationList->m_pPrevious = node;
		}
		m_pAllocationList = node;
		if (m_pFreeList)
		{
			m_pFreeList->m_pPrevious = 0;
		}
	}
	else
	{
		node = static_cast<SimplePoolNode*>(__Mem_Allocate(sizeof(SimplePoolNode), 16, __FILE__, __LINE__));
		node->m_pPrevious = 0;
		node->m_pNext = m_pAllocationList;
		if (m_pAllocationList)
		{
			m_pAllocationList->m_pPrevious = node;
		}
		m_pAllocationList = node;
	}
	return node;
}





















































template <class T>
inline T* TSimplePool<T>::Alloc()
{
	SimplePoolNode* node = GetMemory();
	ASSERT(node != NULL);
	return placement_new<T>(node->m_Data);
}

template <class T>
inline void TSimplePool<T>::Free(T* ptr)
{
	SimplePoolNode* current = static_cast<SimplePoolNode*>(reinterpret_cast<SimplePoolHeader*>(ptr) - 1);
	SimplePoolHeader* previous = current->m_pPrevious;
	if (previous)
	{
		previous->m_pNext = current->m_pNext;
		if (previous->m_pNext)
		{
			previous->m_pNext->m_pPrevious = previous;
		}
	}
	if (current == m_pAllocationList)
	{
		m_pAllocationList = static_cast<SimplePoolNode*>(m_pAllocationList->m_pNext);
		if (m_pAllocationList)
		{
			m_pAllocationList->m_pPrevious = 0;
		}
	}
	T* element = reinterpret_cast<T*>(current->m_Data);
	element->~T();
	current->m_pNext = m_pFreeList;
	current->m_pPrevious = 0;
	if (m_pFreeList)
	{
		m_pFreeList->m_pPrevious = current;
	}
	m_pFreeList = current;
}

#endif
