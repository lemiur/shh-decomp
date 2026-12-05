#ifndef STDHASHMULTI_H
#define STDHASHMULTI_H

#include <new>
#include <string.h>
#include <windows.h>
#include "StdAssert.h"
#include "StdMem_Track.h"

template <class T> struct THashMulti;

template <class T>
struct THashNodeMulti
{
	friend struct THashMulti<T>;

private:
	unsigned int m_key;
	THashNodeMulti* m_pNext;
	T m_object;

	THashNodeMulti() {}
	~THashNodeMulti() {}

public:
	operator T() { return m_object; }
	T Get() { return m_object; }
	T& GetRef() { return m_object; }
	THashNodeMulti* GetNextWithKey(unsigned int key);
};

template <class T>
struct THashMulti
{
private:
	unsigned int m_count;
	unsigned int m_divisor;
	THashNodeMulti<T>** m_ppNodes;
	void* (*m_pfnAllocate)(int);
	void (*m_pfnDeallocate)(void*, int);
	bool m_bMemoryIsVolatile;

	THashNodeMulti<T>* GetNewNode();
	void FreeNode(THashNodeMulti<T>* pNode);

public:
	THashMulti();
	THashMulti(unsigned int divisor);
	THashMulti(void* (*pAllocateCallback)(int), void (*pDeallocateCallback)(void*, int), bool bMemoryIsVolatile);
	~THashMulti();
	void SetDivisor(unsigned int divisor);
	unsigned int GetDivisor() const { return m_divisor; }
	THashNodeMulti<T>* Find(unsigned int key) const;
	THashNodeMulti<T>* Find(unsigned int key, T object) const;
	bool Contains(unsigned int key) const;
	bool Contains(unsigned int key, T object) const;
	void Remove(unsigned int key);
	void Remove(unsigned int key, T object);
	void Remove(THashNodeMulti<T>* item);
	void Insert(unsigned int key, T object);
	void Clear();
	void Purge();
	unsigned int Length() const { return m_count; }
	bool IsEmpty() const { return m_count == 0; }
};



























template <class T>
THashNodeMulti<T>* THashNodeMulti<T>::GetNextWithKey(unsigned int key)
{
	THashNodeMulti<T>* pNode = m_pNext;
	while (pNode)
	{
		if (pNode->m_key == key)
			return pNode;
		pNode = pNode->m_pNext;
	}
	return 0;
}

template <class T>
THashMulti<T>::THashMulti()
{
	m_pfnAllocate = 0;
	m_pfnDeallocate = 0;
	m_count = 0;
	m_divisor = 0;
	m_ppNodes = 0;
	m_bMemoryIsVolatile = false;
}

template <class T>
THashMulti<T>::THashMulti(unsigned int divisor)
	: m_count(0), m_divisor(0), m_ppNodes(0), m_pfnAllocate(0), m_pfnDeallocate(0), m_bMemoryIsVolatile(false)
{
	SetDivisor(divisor);
}









template <class T>
THashMulti<T>::THashMulti(void* (*pAllocateCallback)(int), void (*pDeallocateCallback)(void*, int), bool bMemoryIsVolatile)
{
	ASSERTMSG(pAllocateCallback && pDeallocateCallback, "Valid allocation AND deallocation callbacks are required for this constructor.");
	m_pfnAllocate = pAllocateCallback;
	m_pfnDeallocate = pDeallocateCallback;
	m_count = 0;
	m_divisor = 0;
	m_ppNodes = 0;
	m_bMemoryIsVolatile = bMemoryIsVolatile;
}


template <class T>
THashMulti<T>::~THashMulti()
{
	Clear();
	delete[] m_ppNodes;
	m_ppNodes = 0;
}
template <class T>
inline THashNodeMulti<T>* THashMulti<T>::GetNewNode()
{
	if (m_pfnAllocate)
	{
		void* pMem = m_pfnAllocate(sizeof(THashNodeMulti<T>));
		return new (pMem) THashNodeMulti<T>;
	}
	else
	{
		return new THashNodeMulti<T>;
	}
}








template <class T>
inline void THashMulti<T>::FreeNode(THashNodeMulti<T>* pNode)
{
	if (!m_bMemoryIsVolatile)
	{
		if (m_pfnDeallocate)
		{
			pNode->~THashNodeMulti<T>();
			m_pfnDeallocate(pNode, sizeof(THashNodeMulti<T>));
		}
		else
		{
			delete pNode;
		}
	}
}


template <class T>
inline void THashMulti<T>::SetDivisor(unsigned int divisor)
{
	ASSERTMSG(m_ppNodes==NULL, "Divisor already set");
	m_divisor = divisor;
	m_ppNodes = new THashNodeMulti<T>*[m_divisor];
	memset(m_ppNodes, 0, m_divisor * sizeof(THashNodeMulti<T>*));
}



template <class T>
inline THashNodeMulti<T>* THashMulti<T>::Find(unsigned int key) const
{
	ASSERT(m_ppNodes);
	unsigned int index = key % m_divisor;
	THashNodeMulti<T>* pNode = m_ppNodes[index];
	while (pNode)
	{
		if (pNode->m_key == key)
			return pNode;
		pNode = pNode->m_pNext;
	}
	return 0;
}




template <class T>
inline THashNodeMulti<T>* THashMulti<T>::Find(unsigned int key, T object) const
{
	ASSERT(m_ppNodes);
	unsigned int index = key % m_divisor;
	THashNodeMulti<T>* pNode = m_ppNodes[index];
	while (pNode)
	{
		if (pNode->m_object == object)
			return pNode;
		pNode = pNode->m_pNext;
	}
	return 0;
}





template <class T>
inline bool THashMulti<T>::Contains(unsigned int key) const
{
	if (Find(key))
		return true;
	else
		return false;
}

template <class T>
inline bool THashMulti<T>::Contains(unsigned int key, T object) const
{
	if (Find(key, object))
		return true;
	else
		return false;
}



template <class T>
inline void THashMulti<T>::Remove(unsigned int key)
{
	ASSERT(m_ppNodes);
	unsigned int idx = key % m_divisor;
	THashNodeMulti<T>* pCurrentNode = m_ppNodes[idx];
	THashNodeMulti<T>* pPreviousNode = 0;
	while (pCurrentNode)
	{
		THashNodeMulti<T>* pNode = pCurrentNode;
		pCurrentNode = pCurrentNode->m_pNext;
		if (pNode->m_key == key)
		{
			if (pPreviousNode)
				pPreviousNode->m_pNext = pCurrentNode;
			else
				m_ppNodes[idx] = pCurrentNode;
			FreeNode(pNode);
			--m_count;
		}
		else
		{
			pPreviousNode = pNode;
		}
	}
}


template <class T>
inline void THashMulti<T>::Remove(unsigned int key, T object)
{
	Remove(Find(key, object));


}
template <class T>
inline void THashMulti<T>::Remove(THashNodeMulti<T>* item)
{
	ASSERT(m_ppNodes);
	ASSERT(item);

	unsigned int index = item->m_key % m_divisor;
	THashNodeMulti<T>* pNode = m_ppNodes[index];
	while (pNode)
	{
		if (pNode == item && pNode == m_ppNodes[index])
		{
			m_ppNodes[index] = pNode->m_pNext;
			FreeNode(item);
			--m_count;
			return;
		}
		else if (pNode->m_pNext == item)
		{
			pNode->m_pNext = item->m_pNext;
			FreeNode(item);
			--m_count;
			return;
		}
		pNode = pNode->m_pNext;
	}


	ASSERTMSG(FALSE, "Could not find item in hash table!");
}


template <class T>
inline void THashMulti<T>::Insert(unsigned int key, T object)
{
	ASSERT(m_ppNodes);
	unsigned int index = key % m_divisor;
	THashNodeMulti<T>* pNode = GetNewNode();
	pNode->m_key = key;
	pNode->m_object = object;
	pNode->m_pNext = m_ppNodes[index];
	m_ppNodes[index] = pNode;
	++m_count;
}




template <class T>
inline void THashMulti<T>::Clear()
{
	m_count = 0;
	if (m_ppNodes)
	{
		for (unsigned int index = 0; index < m_divisor; ++index)
		{
			if (!m_bMemoryIsVolatile)
			{
				THashNodeMulti<T>* pNode = m_ppNodes[index];
				while (pNode)
				{
					THashNodeMulti<T>* pNext = pNode->m_pNext;
					FreeNode(pNode);
					pNode = pNext;
				}
			}
			m_ppNodes[index] = 0;
		}
	}
}

template <class T>
inline void THashMulti<T>::Purge()
{
	Clear(); delete[] m_ppNodes; m_ppNodes = 0;
}

#endif
