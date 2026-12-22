#ifndef STDHASHSTRING_H
#define STDHASHSTRING_H

#include "StdAssert.h"
#include "StdMem_Track.h"
#include "StdMem_Helper.h"
#include "StdMemory.h"
#include "StdDynArray.h"

template<class T> struct TArray;

template<class T>
struct THashNode
{
	T m_lpData;
	const char* m_lpszKey;
	THashNode* m_lpNext;
	THashNode* m_lpPrev;

	THashNode() : m_lpszKey(0), m_lpNext(0), m_lpPrev(0) {}
};

template<class T>
struct THashAllocator
{
	THashNode<T>* m_dNodeAlloc;
	THashNode<T>* m_pFreeList;
	int m_preallocCount;
	int m_nAllocated;

	THashAllocator(int preallocCount);








	~THashAllocator()
	{
		if (!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(m_dNodeAlloc))
			delete[] m_dNodeAlloc;
	}

	THashNode<T>* Allocate()
	{
		ASSERT(m_pFreeList);

		++m_nAllocated;

		THashNode<T>* pRet = m_pFreeList;
		m_pFreeList = m_pFreeList->m_lpNext;
		if (m_pFreeList)
			m_pFreeList->m_lpPrev = 0;

		pRet->m_lpNext = 0;

		if (pRet == reinterpret_cast<THashNode<T>*>(0xcdcdcdcd))
			int i = 1; // a node the free list never initialised: somewhere to break
		return pRet;
	}
	THashNode<T>* Free(THashNode<T>* pNode)
	{
		THashNode<T>* pNext = pNode->m_lpNext;
		pNode->m_lpPrev = 0;
		pNode->m_lpNext = m_pFreeList;
		if (m_pFreeList)
			m_pFreeList->m_lpPrev = pNode;
		m_pFreeList = pNode;
		--m_nAllocated;
		return pNext;
	}

	void PreAllocate(int count);
	void OnMapUnload();
};


template<class T, int N>
struct THashString
{
	typedef THashNode<T> TNode;

	THashString(bool copyStrings = true, THashAllocator<T>* pAllocator = 0)
	{
		m_iSize = N;
		m_copyStrings = copyStrings;
		MemSet(m_rglpNodes, 0, sizeof(m_rglpNodes));
		m_pAllocator = pAllocator;
		m_bDeleteAllocator = false;
		m_hashPointersOnly = false;
	}
	int m_iSize;
	TNode* m_rglpNodes[N];
	bool m_copyStrings;
	bool m_bDeleteAllocator;
	bool m_hashPointersOnly;
	THashAllocator<T>* m_pAllocator;

	THashString(bool copyStrings, int preallocate);
	virtual ~THashString()
	{
		Clear();

		if (m_bDeleteAllocator)
		{
			if (!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(m_pAllocator))
				delete m_pAllocator;
		}
	}
	void OnMapUnload();
	void AccumulateNames(TArray<const char*>& dName) const;
	void AccumulateData(TArray<T>& dData) const; void AccumulateDataPointers(TArray<T*>& dData) const;

	unsigned int HashKey(const char* lpszKey) const;
	bool Compare(const char* val1, const char* val2) const
	{
		if (m_hashPointersOnly)
			return val1 == val2;
		return !StrICmp(val1, val2);
	}
	T Find(const char* lpszKey) const;
	bool Find(T*& outData, const char* lpszKey) const;
	bool Find(T& outData, const char* lpszKey) const;
	bool Remove(const char* key);
	void Insert(const char* lpszKey, T lpData); void Replace(const char* lpszKey, T lpData);
	int TableSize() const { return m_iSize; }
	const TNode* operator[](int iIndex) const;
	void Clear();
	void ClearAndDelete(); template<class F> void ClearAndDelete(const F& f);
};
template<class T>
inline THashAllocator<T>::THashAllocator(int preallocCount)
	: m_preallocCount(0), m_nAllocated(0)
{
	m_dNodeAlloc = 0;
	m_pFreeList = 0;
	if (preallocCount > 0)
		PreAllocate(preallocCount);
}

template<class T>
inline void THashAllocator<T>::PreAllocate(int count)
{
	if (count <= 0)
		return;
	if (m_preallocCount)
		return;

	m_preallocCount = count;
	m_dNodeAlloc = new THashNode<T>[m_preallocCount];
	m_pFreeList = m_dNodeAlloc;
	int last = m_preallocCount - 1;
	m_pFreeList[0].m_lpPrev = 0;
	m_pFreeList[0].m_lpNext = &m_pFreeList[1];
	for (int i = 1; i < last; ++i)
	{
		m_pFreeList[i].m_lpPrev = &m_pFreeList[i - 1];
		m_pFreeList[i].m_lpNext = &m_pFreeList[i + 1];
	}
	m_pFreeList[last].m_lpPrev = &m_pFreeList[last - 1];
	m_pFreeList[last].m_lpNext = 0;
}

template<class T, int N>
inline T THashString<T, N>::Find(const char* lpszKey) const
{
	unsigned int key = HashKey(lpszKey);
	TNode* pNode = m_rglpNodes[key];
	while (pNode)
	{
		if (Compare(pNode->m_lpszKey, lpszKey))
			return pNode->m_lpData;
		pNode = pNode->m_lpNext;
	}
	return 0;
}

template<class T, int N>
inline void THashString<T, N>::AccumulateNames(TArray<const char*>& dName) const
{
	for (int i = 0; i < N; ++i)
	{
		TNode* pNode = m_rglpNodes[i];
		while (pNode)
		{
			dName.Add(pNode->m_lpszKey);
			pNode = pNode->m_lpNext;
		}
	}
}

template<class T, int N>
inline unsigned int THashString<T, N>::HashKey(const char* lpszKey) const
{
	if (m_hashPointersOnly)
		return reinterpret_cast<unsigned int>(lpszKey) % N;
	const unsigned char* pKey = reinterpret_cast<const unsigned char*>(lpszKey);
	int iHash = 0;
	for (; *pKey; ++pKey)
	{
		unsigned char c = *pKey >= 'A' && *pKey <= 'Z' ? *pKey + ('a' - 'A') : *pKey;
		iHash = ((iHash << 5) + c) % N;
	}
	return iHash;
}

template<class T, int N>
inline bool THashString<T, N>::Find(T& outData, const char* lpszKey) const
{
	int iHash = HashKey(lpszKey);
	TNode* lpNode = m_rglpNodes[iHash];
	while (lpNode)
	{
		if (Compare(lpNode->m_lpszKey, lpszKey))
		{
			outData = lpNode->m_lpData;
			return true;
		}
		lpNode = lpNode->m_lpNext;
	}
	return false;
}

template<class T, int N>
inline void THashString<T, N>::Insert(const char* lpszKey, T lpData)
{
	unsigned int key = HashKey(lpszKey);
	TNode* pNewNode;
	if (m_pAllocator)
		pNewNode = m_pAllocator->Allocate();
	else
		pNewNode = new TNode;

	TNode* pNode;
	if (!m_rglpNodes[key])
	{
		m_rglpNodes[key] = pNewNode;
		pNode = m_rglpNodes[key];
	}
	else
	{
		pNode = m_rglpNodes[key];
		while (pNode->m_lpNext)
			pNode = pNode->m_lpNext;
		pNode->m_lpNext = pNewNode;
		pNode->m_lpNext->m_lpPrev = pNode;
		pNode = pNode->m_lpNext;
	}

	pNode->m_lpData = lpData;
	if (m_copyStrings)
	{
		pNode->m_lpszKey = new char[StrLen(lpszKey) + 1];
		StrCpy(const_cast<char*>(pNode->m_lpszKey), lpszKey);
	}
	else
		pNode->m_lpszKey = lpszKey;
}

template<class T, int N>
inline void THashString<T, N>::Clear()
{
	TNode* lpTemp;
	TNode* lpNode;
	for (int i = 0; i < m_iSize; ++i)
	{
		lpNode = m_rglpNodes[i];
		while (lpNode)
		{
			lpTemp = lpNode->m_lpNext;
			if (!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(lpNode->m_lpszKey))
			{
				if (m_copyStrings)
					delete[] lpNode->m_lpszKey;
			}
			if (m_pAllocator)
			{
				m_pAllocator->Free(lpNode);
			}
			else
			{
				if (!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(lpNode))
					delete lpNode;
			}
			lpNode = lpTemp;
		}
		m_rglpNodes[i] = 0;
	}
}







template<class T, int N>
inline bool THashString<T, N>::Find(T*& outData, const char* lpszKey) const
{
	unsigned int key = HashKey(lpszKey);
	TNode* pNode = m_rglpNodes[key];
	while (pNode)
	{
		if (Compare(pNode->m_lpszKey, lpszKey))
		{
			outData = &pNode->m_lpData;
			return true;
		}
		pNode = pNode->m_lpNext;
	}
	return false;
}


























































































































































template<class T, int N>
inline const THashNode<T>* THashString<T, N>::operator[](int iIndex) const
{
	ASSERT(iIndex >= 0 && iIndex <= m_iSize);
	return m_rglpNodes[iIndex];
}
template<class T, int N>
inline void THashString<T, N>::AccumulateData(TArray<T>& dData) const
{
	for (int i = 0; i < N; ++i)
	{
		TNode* pNode = m_rglpNodes[i];
		while (pNode)
		{
			dData.Add(pNode->m_lpData);
			pNode = pNode->m_lpNext;
		}
	}
}















































template<class T, int N>
inline bool THashString<T, N>::Remove(const char* key)
{
	unsigned int index = HashKey(key);
	for (TNode* pNode = m_rglpNodes[index]; pNode; pNode = pNode->m_lpNext)
	{
		if (Compare(pNode->m_lpszKey, key))
		{
			if (pNode->m_lpPrev)
				pNode->m_lpPrev->m_lpNext = pNode->m_lpNext;
			if (pNode->m_lpNext)
				pNode->m_lpNext->m_lpPrev = pNode->m_lpPrev;
			if (m_rglpNodes[index] == pNode)
				m_rglpNodes[index] = pNode->m_lpNext;
			if (!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(pNode))
			{
				if (m_copyStrings)
					delete[] pNode->m_lpszKey;
				delete pNode;
			}
			return true;
		}
	}
	return false;
}

template<class T, int N>
inline void THashString<T, N>::ClearAndDelete()
{
	TNode* pNext;
	TNode* pNode;
	for (int i = 0; i < m_iSize; ++i)
	{
		pNode = m_rglpNodes[i];
		while (pNode)
		{
			pNext = pNode->m_lpNext;
			if (!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(pNode->m_lpszKey))
			{
				delete pNode->m_lpData;
				if (m_copyStrings)
					delete[] pNode->m_lpszKey;
			}
			if (m_pAllocator)
				m_pAllocator->Free(pNode);
			else if (!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(pNode))
				delete pNode;
			pNode = pNext;
		}
		m_rglpNodes[i] = 0;
	}
}

template <class T, int N>
inline void THashString<T, N>::OnMapUnload()
{
	for (unsigned int i = 0; i < N; ++i)
	{
		TNode* pNode = m_rglpNodes[i];
		TNode* pPrev = 0;
		while (pNode)
		{
			TNode* pNext = pNode->m_lpNext;
			if (!Mem_DataIsInGlobalHeap(pNode))
			{
				if (pNode == m_rglpNodes[i])
				{
					m_rglpNodes[i] = pNext;
					if (pNext)
						pNext->m_lpPrev = 0;
				}
				else
				{
					if (pNode->m_lpPrev)
						pNode->m_lpPrev->m_lpNext = pNext;
					if (pNext)
						pNext->m_lpPrev = pNode->m_lpPrev;
				}
				if (m_copyStrings)
					delete[] pNode->m_lpszKey;
				delete pNode;
			}
			else
			{
				// The original records the last retained node without reading it back.
				pPrev = pNode;
			}
			pNode = pNext;
		}
	}
}

template<class T, int N>
inline THashString<T, N>::THashString(bool copyStrings, int preallocate)
{
	m_iSize = N;
	m_copyStrings = copyStrings;
	MemSet(m_rglpNodes, 0, sizeof(m_rglpNodes));
	if (preallocate == 0)
		m_pAllocator = 0;
	else
		m_pAllocator = new THashAllocator<T>(preallocate);
	m_bDeleteAllocator = true;
	m_hashPointersOnly = false;
}

template<class T, int N>
template<class F>
inline void THashString<T, N>::ClearAndDelete(const F& f)
{
	for (int i = 0; i < m_iSize; ++i)
	{
		TNode* pNode = m_rglpNodes[i];
		while (pNode)
		{
			TNode* pNext = pNode->m_lpNext;
			f(pNode->m_lpData);
			if ((!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(pNode->m_lpszKey)) && m_copyStrings)
				delete[] pNode->m_lpszKey;
			if (m_pAllocator)
				m_pAllocator->Free(pNode);
			else if (!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(pNode))
				delete pNode;
			pNode = pNext;
		}
		m_rglpNodes[i] = 0;
	}
}

template<class T, int N>
inline void THashString<T, N>::AccumulateDataPointers(TArray<T*>& dData) const
{
	for (int i = 0; i < N; ++i)
	{
		TNode* pNode = m_rglpNodes[i];
		while (pNode)
		{
			dData.Add(&pNode->m_lpData);
			pNode = pNode->m_lpNext;
		}
	}
}

template<class T, int N>
inline void THashString<T, N>::Replace(const char* lpszKey, T lpData)
{
	unsigned int key = HashKey(lpszKey);
	TNode* pNode = m_rglpNodes[key];
	while (pNode)
	{
		if (Compare(pNode->m_lpszKey, lpszKey))
		{
			pNode->m_lpData = lpData;
			return;
		}
		pNode = pNode->m_lpNext;
	}
	TNode* pNewNode;
	if (m_pAllocator)
		pNewNode = m_pAllocator->Allocate();
	else
		pNewNode = new TNode;

	if (!m_rglpNodes[key])
	{
		m_rglpNodes[key] = pNewNode;
		pNode = m_rglpNodes[key];
	}
	else
	{
		pNode = m_rglpNodes[key];
		while (pNode->m_lpNext)
			pNode = pNode->m_lpNext;
		pNode->m_lpNext = pNewNode;
		pNode->m_lpNext->m_lpPrev = pNode;
		pNode = pNode->m_lpNext;
	}

	pNode->m_lpData = lpData;
	if (m_copyStrings)
	{
		pNode->m_lpszKey = new char[StrLen(lpszKey) + 1];
		StrCpy(const_cast<char*>(pNode->m_lpszKey), lpszKey);
	}
	else
		pNode->m_lpszKey = lpszKey;
}

template<class T, int N, class F>
inline void ClearAndDelete(THashString<T, N>& hash, const F& f)
{
	hash.ClearAndDelete(f);
}

#endif
