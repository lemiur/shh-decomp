#ifndef STDHASH_H
#define STDHASH_H

#include "StdAssert.h"
#include "StdMem_Track.h"

enum { MAX_HASH_LEN = 0x40000 };

template <class T> struct TArray;

template <class T>
struct THash
{
protected:
	void* (*m_pfnAllocate)(int);
	void (*m_pfnDeallocate)(void*, int);
	struct THashNode
	{
		THashNode* pNext;
		unsigned int key;
		T object;


	};
public:
	struct iterator
	{
		const THash<T>* pHash;
		THashNode* pNode;
		int nIndex;



















		iterator(const THash<T>* _pHash = 0) : pHash(_pHash), pNode(0), nIndex(-1) { (*this)++; }
		iterator(const THash<T>* _pHash, THashNode* _pNode, int _nIndex) : pHash(_pHash), pNode(_pNode), nIndex(_nIndex) {}
		iterator(const iterator& i) : pHash(i.pHash), pNode(i.pNode), nIndex(i.nIndex) {}

		unsigned int first() const { return pNode->key; }
		T& second() const { return pNode->object; }
		iterator& operator++()
		{
			if (pHash)
			{
				if (pNode)
				{
					pNode = pNode->pNext;
				}

				if (!pNode)
				{
					for (++nIndex; nIndex < (int)pHash->divisor; ++nIndex)
					{
						pNode = pHash->ppNode[nIndex];
						if (pNode)
						{
							break;
						}
					}
				}

				if (!pNode)
				{
					pHash = 0;
				}
			}

			return *this;
		}
		iterator operator++(int) { iterator iReturn = *this; ++(*this); return iReturn; }

		bool operator==(iterator i) const { return pHash == i.pHash && pNode == i.pNode; }
		bool operator!=(iterator i) const { return pHash != i.pHash || pNode != i.pNode; }

	};

public:
	THash()
	{
		divisor = 0;
		nCount = 0;
		ppNode = 0;
		m_pFreeNodes = 0;
		m_bPoolPersistentNodes = true;
		m_pfnAllocate = 0;
		m_pfnDeallocate = 0;
	}
	THash(unsigned int _divisor);

	~THash()
	{
		Purge();
	}



	int Length() const { return nCount; }
	void SetDivisor(unsigned int _divisor);
	unsigned int GetDivisor() const { return divisor; }
	iterator begin() const { return iterator(this); }
	iterator end() const { return iterator(0); }
	bool Contains(unsigned int key); bool Contains(T object);
	bool Find(T& object, unsigned int key);
	T Find(unsigned int key);
	iterator FindItem(unsigned int key) const;
	int Accumulate(TArray<T>& array) const;
	void Purge() { Clear(); delete[] ppNode; ppNode = 0; divisor = 0; }
	bool Replace(unsigned int key, T object);
	bool Insert(unsigned int key, T object)
	{
		unsigned int nIndex = key % divisor;
		THashNode* pNode = AllocNode();
		pNode->key = key;
		pNode->object = object;
		pNode->pNext = ppNode[nIndex];
		ppNode[nIndex] = pNode;
		++nCount;
		return true;
	}

	bool Remove(unsigned int key)
	{
		unsigned int pos = key % divisor;
		THashNode* pScan = ppNode[pos];
		THashNode* pPrev = 0;
		while (pScan)
		{
			if (pScan->key == key)
			{
				if (pPrev)
					pPrev->pNext = pScan->pNext;
				else
					ppNode[pos] = pScan->pNext;
				FreeNode(pScan);
				--nCount;
				return true;
			}
			pPrev = pScan;
			pScan = pScan->pNext;
		}
		return false;
	}

	void Clear()
	{
		for (unsigned int i = 0; i < divisor; ++i)
		{
			THashNode* pNode = ppNode[i];
			if (pNode)
			{
				while (pNode)
				{
					THashNode* pNext = pNode;
					pNode = pNode->pNext;
					FreeNode(pNext);
				}
				ppNode[i] = 0;
			}
		}
		nCount = 0;
	}
	void OnMapUnload();
protected:
	THashNode* AllocNode()
	{
		if (m_pFreeNodes)
		{
			THashNode* pNode = m_pFreeNodes;
			m_pFreeNodes = m_pFreeNodes->pNext;
			return pNode;
		}
		if (m_pfnAllocate)
			return static_cast<THashNode*>(m_pfnAllocate(sizeof(THashNode)));
		return new THashNode;

	}

	void FreeNode(THashNode* pNode)
	{
		if (m_bPoolPersistentNodes && Mem_DataIsInGlobalHeap(pNode))
		{
			pNode->pNext = m_pFreeNodes;
			m_pFreeNodes = pNode;
		}
		else if (m_pfnDeallocate)
		{
			m_pfnDeallocate(pNode, sizeof(THashNode));
		}
		else
		{
			delete pNode;
		}
	}

	THashNode** ppNode;
	unsigned int divisor;
	int nCount;
	bool m_bPoolPersistentNodes;
	THashNode* m_pFreeNodes;
};

template <class T>
inline THash<T>::THash(unsigned int _divisor)
{
	divisor = 0;
	nCount = 0;
	ppNode = 0;
	m_pFreeNodes = 0;
	m_bPoolPersistentNodes = true;
	m_pfnAllocate = 0;
	m_pfnDeallocate = 0;
	SetDivisor(_divisor);
}

template <class T>
inline bool THash<T>::Replace(unsigned int key, T object)
{
	bool bResult = false;
	iterator iItem = FindItem(key);
	if (iItem == end())
	{
		if (Insert(key, object))
			bResult = true;
	}
	else
	{
		iItem.second() = object;
		bResult = true;
	}
	return bResult;
}









template <class T>
inline void THash<T>::SetDivisor(unsigned int _divisor)
{

	ASSERTMSG(!ppNode, "Divisor already initialized!");
	divisor = _divisor;
	ASSERTMSG(divisor >= 1 && divisor < MAX_HASH_LEN, "Too many nodes!");
	ppNode = new THashNode*[divisor];
	MemSet(ppNode, 0, divisor * sizeof(*ppNode));
	nCount = 0;
}

































template <class T>
inline bool THash<T>::Contains(unsigned int key)
{
	return FindItem(key) != end();
}
template <class T> inline T THash<T>::Find(unsigned int key)
{
	iterator iter = FindItem(key);

	return iter == end() ? T() : iter.second();
}
template <class T>
inline bool THash<T>::Find(T& object, unsigned int key)
{
	bool bResult = false;
	iterator iItem = FindItem(key);

	if (iItem != end())
	{
		object = iItem.second();
		bResult = true;
	}

	return bResult;
}
template <class T>
inline typename THash<T>::iterator THash<T>::FindItem(unsigned int key) const
{
	iterator iReturn = end();
	unsigned int nIndex = key % divisor;

	for (THashNode* pNode = ppNode[nIndex]; pNode; pNode = pNode->pNext)
	{
		if (pNode->key == key)
		{
			iReturn = iterator(this, pNode, nIndex);
		}
	}

	return iReturn;
}

template <class T>
inline int THash<T>::Accumulate(TArray<T>& array) const
{
	int count = 0;
	for (unsigned int i = 0; i < divisor; ++i)
	{
		for (THashNode* pNode = ppNode[i]; pNode; pNode = pNode->pNext)
		{
			array.Add(pNode->object);
			++count;
		}
	}
	return count;
}

template <class T>
inline void THash<T>::OnMapUnload()
{
	for (unsigned int i = 0; i < divisor; ++i)
	{
		THashNode* pNode = ppNode[i];
		THashNode* pPrev = 0;
		while (pNode)
		{
			THashNode* pNext = pNode->pNext;
			if (!Mem_DataIsInGlobalHeap(pNode))
			{
				if (pPrev)
					pPrev->pNext = pNext;
				else
					ppNode[i] = pNext;
				if (true)
					delete pNode->object;
				delete pNode;
			}
			else
			{
				pPrev = pNode;
			}
			pNode = pNext;
		}
	}
	THashNode* pNode = m_pFreeNodes;
	THashNode* pPrev = 0;
	while (pNode)
	{
		THashNode* pNextFree = pNode->pNext;
		if (!Mem_DataIsInGlobalHeap(pNode))
		{
			if (pPrev)
				pPrev->pNext = pNextFree;
			else
				m_pFreeNodes = pNextFree;
			delete pNode;
		}
		else
		{
			pPrev = pNode;
		}
		pNode = pNextFree;
	}
}

template <class T>
inline bool THash<T>::Contains(T object)
{
	for (unsigned int i = 0; i < divisor; i++)
	{
		THashNode* pScan = ppNode[i];
		THashNode* pPrev = 0;
		while (pScan)
		{
			if (pScan->object == object)
				return true;
			pPrev = pScan;
			pScan = pScan->pNext;
		}
	}
	return false;
}






































































































































































































































template <class T, class Key>
struct THashCustom
{
protected:
	void* (*m_pfnAllocate)(int);
	void (*m_pfnDeallocate)(void*, int);

	struct THashNode
	{
		THashNode* pNext;
		Key key;
		T object;
	};

	struct iterator
	{
		const THashCustom* pHash;
		THashNode* pNode;
		Key nIndex;

		iterator(const THashCustom* hash = 0) : pHash(hash), pNode(0), nIndex(static_cast<Key>(-1)) { operator++(0); }
		iterator(const THashCustom* hash, THashNode* node, Key index) : pHash(hash), pNode(node), nIndex(index) {}
		iterator(const iterator& other) : pHash(other.pHash), pNode(other.pNode), nIndex(other.nIndex) {}

		T& second() const { return pNode->object; }
		Key first() const { return pNode->key; }
		bool operator==(iterator other) const { return pHash == other.pHash && pNode == other.pNode; }
		bool operator!=(iterator other) const { return pHash != other.pHash || pNode != other.pNode; }
		iterator& operator++()
		{
			if (pHash)
			{
				if (pNode)
					pNode = pNode->pNext;
				if (!pNode)
				{
					for (++nIndex; nIndex < pHash->divisor; ++nIndex)
					{
						pNode = pHash->ppNode[nIndex];
						if (pNode)
							break;
					}
				}
				if (!pNode)
					pHash = 0;
			}
			return *this;
		}

		iterator operator++(int)
		{
			iterator i(*this);
			++*this;
			return i;
		}
	};

public:
	THashCustom(Key _divisor)
	{
		divisor = 0;
		nCount = 0;
		ppNode = 0;
		m_pFreeNodes = 0;
		m_bPoolPersistentNodes = true;
		m_pfnAllocate = 0;
		m_pfnDeallocate = 0;
		SetDivisor(_divisor);
	}

	~THashCustom()
	{
		Clear();
		delete[] ppNode;
		ppNode = 0;
		divisor = 0;
	}

	void SetMemoryCallbacks(void* (*pAllocCallback)(int), void (*pDeallocCallback)(void*, int))
	{
		m_pfnAllocate = pAllocCallback;
		m_pfnDeallocate = pDeallocCallback;
	}

	Key Length() const { return nCount; }
	Key GetDivisor() const { return divisor; }
	iterator begin() const { return iterator(this); }
	iterator end() const { return iterator(0); }

	iterator FindItem(Key key) const
	{
		iterator iItem = end();
		Key nIndex = key % divisor;
		for (THashNode* pNode = ppNode[nIndex]; pNode; pNode = pNode->pNext)
			if (pNode->key == key)
				iItem = iterator(this, pNode, nIndex);
		return iItem;
	}
	void SetDivisor(Key _divisor)
	{
		ASSERTMSG(!ppNode, "Divisor already initialized!");
		divisor = _divisor;
		ASSERTMSG(divisor >= 1 && divisor < MAX_HASH_LEN, "Too many nodes!");
		ppNode = new THashNode*[static_cast<unsigned int>(divisor)];
		MemSet(ppNode, 0, static_cast<unsigned int>(divisor * sizeof(*ppNode)));
		nCount = 0;
	}
	void Clear()
	{
		for (Key i = 0; i < divisor; ++i) {
			THashNode* pNode = ppNode[i];
			if (pNode) {
				while (pNode) {
					THashNode* pDel = pNode;
					pNode = pNode->pNext;
					FreeNode(pDel);
				}
				ppNode[i] = 0;
			}
		}
		nCount = 0;
	}


protected:
	void FreeNode(THashNode* pNode)
	{
		if (m_bPoolPersistentNodes && Mem_DataIsInGlobalHeap(pNode))
		{
			pNode->pNext = m_pFreeNodes;
			m_pFreeNodes = pNode;
		}
		else if (m_pfnDeallocate)
			m_pfnDeallocate(pNode, sizeof(THashNode));
		else
			delete pNode;
	}

	THashNode** ppNode;
	Key divisor;
	Key nCount;
	bool m_bPoolPersistentNodes;
	THashNode* m_pFreeNodes;
};

#endif
