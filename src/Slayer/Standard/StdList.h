#ifndef STDLIST_H
#define STDLIST_H
#include <exception>
#include "StdAssert.h"
#include "StdTypes.h"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include "StdArchive.h"
template <class T>
struct TParticlePool
{
private: friend struct TGO;
	T* m_pMasterList;
	T* m_pFreeList;
	int m_nCount;
	int m_nActive;
	int m_nAllocated;
	int m_nFreed;

public:
	TParticlePool(int nCount = 0) : m_pMasterList(0) { Init(nCount); } ~TParticlePool() { Clear(); } void Init(int nCount); void Reset(); T* GetMasterList() { return m_pMasterList; } void Clear();
	int GetIndex(T* pItem); T* Allocate();
	T* Free(T* pItem);
	void FreeChain(T* pHeadToFree);
};
// A queue in a ring buffer: Push() adds at the end, Pop() removes the oldest, and a full buffer grows.
template <class T>
struct TCircularArray
{
	struct iterator
	{
		iterator(const iterator& iter) { m_index = iter.m_index; m_container = iter.m_container; }
		iterator(const TCircularArray<T>* pBase, int index) : m_container(pBase), m_index(index) {}
		iterator GetNext() const { return iterator(m_container, m_container->_NextIndex(m_index)); }
		iterator GetPrev() const { return iterator(m_container, m_container->_PrevIndex(m_index)); }
		T& operator*() const { return m_container->m_buffer[m_index]; }
		T* operator->() const { return &m_container->m_buffer[m_index]; }
		bool operator!=(iterator iter) const { return m_index != iter.m_index; }
		iterator operator++();
		iterator operator--();

	private:
		const TCircularArray<T>* m_container;
		int m_index;
	};

	TCircularArray(unsigned int size);
	~TCircularArray();
	bool Push(const T& value);
	void Pop();
	bool IsEmpty() const { return m_tail == m_head; }
	bool IsFull() const { return _NextIndex(m_tail) == m_head; }
	int GetSize() const { return m_allocSize; }
	iterator Begin() const { return iterator(this, m_head); }
	iterator End() const { return iterator(this, m_tail); }
	iterator First() const { return iterator(this, m_head); }
	iterator Last() const { return iterator(this, _PrevIndex(m_tail)); }
	void Expand(int size);
	void Copy(const TCircularArray<T>& source);
	TCircularArray<T>& operator=(const TCircularArray<T>& copy) { Copy(copy); return *this; }

private:
	unsigned int m_head;
	unsigned int m_tail;
	unsigned int m_size;
	unsigned int m_allocSize;
	T* m_buffer;

	unsigned int _NextIndex(unsigned int _el) const { if (_el >= m_size - 1) return 0; return _el + 1; }
	unsigned int _PrevIndex(unsigned int _el) const;
};














































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































// Returns the position of an item in the pool, or 0xFFFF for null. The items link to each other by this number
// instead of by pointer.
template <class T>
inline int TParticlePool<T>::GetIndex(T* pItem)
{
	if (pItem)
	{
		ASSERT(((Slong)pItem >= (Slong)m_pMasterList) && ((Slong)pItem < ((Slong)m_pMasterList + (sizeof(T) * m_nCount))));
		return ((Slong)pItem - (Slong)m_pMasterList) / sizeof(T);
	}
	else
		return 0xFFFF;
}








// Takes an item from the free list, or returns null when the pool is used up. The item keeps the data of its
// last use.
template <class T>
inline T* TParticlePool<T>::Allocate()
{
	ASSERT((m_nActive >= 0) && (m_nActive <= m_nCount));
	T* pNewItem = m_pFreeList;
	int nNewIndex = GetIndex(pNewItem); // The original computes the index before unlinking the item.
	if (pNewItem)
	{
		m_pFreeList = m_pFreeList->Next();
		pNewItem->SetNextIndex(0xFFFF);
		++m_nActive;
		++m_nAllocated;
	}
	return pNewItem;
}






// Puts an item back on the free list. Returns the item that followed it in its chain, so that a loop can go on
// from there.
template <class T>
inline T* TParticlePool<T>::Free(T* pItem)
{
	ASSERT(pItem);
	ASSERT(((Slong)pItem >= (Slong)m_pMasterList) && ((Slong)pItem < ((Slong)m_pMasterList + (sizeof(T) * m_nCount))));
	T* pNext = pItem->Next();
	int nIndex = GetIndex(m_pFreeList);
	pItem->SetNextIndex(nIndex);
	m_pFreeList = pItem;
	--m_nActive;
	++m_nFreed;
	return pNext;
}

// Moves back to the element before this one and wraps around at the start of the buffer.
template <class T>
inline typename TCircularArray<T>::iterator TCircularArray<T>::iterator::operator--()
{
	m_index = m_container->_PrevIndex(m_index);
	return *this;
}
// Returns the slot before the given one; the slot before the first is the last.
template <class T>
inline unsigned int TCircularArray<T>::_PrevIndex(unsigned int _el) const
{
	if (_el <= 0)
		return m_size - 1;
	return _el - 1;



}
// One element of a TSList, with a link to the next one.
template<class T>
struct TNodeS_
{
	TNodeS_* pNext;
	T item;
};
// A singly linked list that owns its nodes. Its length and a node's predecessor are found by walking it.
template<class T>
struct TSList
{
	typedef TNodeS_<T> TNode;
protected:
	TNode* pHead;
	TNode* pTail;

public:
	TSList()
	{
		pTail = 0;
		pHead = 0;
	}
	TSList(const TSList<T>& aList)
	{
		pTail = 0;
		pHead = 0;
		Insert(begin(), aList);
	}

	~TSList() { Clear(); }
	void Clear();
	bool IsEmpty() const { return pHead == 0; }
	const T& GetFirstItem() const { return pHead->item; }
	TNode* GetHead() const { return pHead; }

	TNode* GetNodeOf(const T& item) const
	{
		for (TNode* pNode = pHead; pNode; pNode = pNode->pNext)
			if (pNode->item == item)
				return pNode;
		return 0;
	}
	struct iterator
	{
		TNode* pNode;
		iterator(TNode* node) : pNode(node) {}
		iterator() : pNode(0) {}
		iterator(const iterator& other) : pNode(other.pNode) {}
		T operator*() const { return pNode->item; }
		iterator operator++() { pNode = pNode->pNext; return *this; }
		iterator operator++(int) { TNode* pOld = pNode; pNode = pNode->pNext; return iterator(pOld); }
		int operator==(iterator other) const { return pNode == other.pNode; }
		int operator!=(iterator other) const { return pNode != other.pNode; }
	};

	TNode* GetNodeOfPrev(TNode* pNode) const
	{
		if (pHead != pNode)
		{
			for (TNode* pPrev = pHead; pPrev; pPrev = pPrev->pNext)
				if (pPrev->pNext == pNode)
					return pPrev;
		}
		return 0;
	}
	bool Contains(const T& item) const { return GetNodeOf(item) != 0; }
	iterator Insert(iterator pos, const T& item);
	iterator Insert(iterator pos, iterator first, iterator last);
	iterator Insert(iterator pos, const TSList<T>& aList);
	iterator Remove(const T& item);
	iterator Remove(iterator it);
	void PushBack(const T& item);
	int Length() const { int count = 0; for (TNode* pNode = pHead; pNode; pNode = pNode->pNext) ++count; return count; }
	void Serialize(TArchive& aArchive);
	TSList<T>& operator=(const TSList<T>& aList)
	{
		Clear();
		Insert(begin(), aList);
		return *this;
	}
	iterator begin() const { return iterator(pHead); }
	iterator end() const { return iterator(); }
};
// Removes the first element equal to item. Returns the position after it, or end() if there was none.
template<class T>
inline typename TSList<T>::iterator TSList<T>::Remove(const T& item)
{
	return Remove(iterator(GetNodeOf(item)));
}
// Removes the element at this position and returns the position after it. Does nothing for end().
template<class T>
inline typename TSList<T>::iterator TSList<T>::Remove(iterator it)
{
	if (it != iterator())
	{
		TNode* pNode = it.pNode;
		TNode* pNext = pNode->pNext;
		TNode* pPrev = GetNodeOfPrev(pNode);
		if (pPrev)
			pPrev->pNext = pNext;
		if (pHead == pNode)
			pHead = pNext;
		if (pTail == pNode)
			pTail = pPrev;
		delete pNode;
		it.pNode = pNext;
	}
	return it;
}
// Deletes all nodes. When the elements are pointers, the objects they point to are not deleted.
template<class T>
inline void TSList<T>::Clear()
{
	while (pHead)
	{
		pTail = pHead;
		pHead = pHead->pNext;
		delete pTail;
	}
	pTail = 0;
	pHead = 0;
}
// Adds a copy of the item at the end of the list.
template<class T>
inline void TSList<T>::PushBack(const T& item)
{
	TNode* pNode = new TNode;
	pNode->pNext = 0;
	pNode->item = item;
	if (pTail)
	{
		pTail->pNext = pNode;
		pTail = pNode;
	}
	else
	{
		pHead = pNode;
		pTail = pNode;
	}
}
// Inserts a copy of the item before pos, or at the end for end(), and returns the new element's position.
template<class T>
inline typename TSList<T>::iterator TSList<T>::Insert(iterator pos, const T& item)
{
	iterator ret;
	if (pos == end())
	{
		PushBack(item);
		ret.pNode = pTail;
	}
	else
	{
		TNode* pNewNode = new TNode;
		TNode* pNode = pos.pNode;
		pNewNode->pNext = pNode;
		pNewNode->item = item;
		if (pos != begin())
			GetNodeOfPrev(pNode)->pNext = pNewNode;
		else
			pHead = pNewNode;
		ret.pNode = pNewNode;
	}
	return ret;
}
// Inserts copies of the elements from first up to, but not including, last before pos, in the same order.
template<class T>
inline typename TSList<T>::iterator TSList<T>::Insert(iterator pos, iterator first, iterator last)
{
	for (; first != last; ++first)
		Insert(pos, first.pNode->item);
	return first;
}
// Inserts copies of all elements of another list before pos.
template<class T>
inline typename TSList<T>::iterator TSList<T>::Insert(iterator pos, const TSList<T>& aList)
{
	return Insert(pos, aList.begin(), aList.end());
}
// Reads or writes the number of elements and then each element; reading replaces the old contents.
template<class T>
void TSList<T>::Serialize(TArchive& aArchive)
{
	aArchive.LabelBegin("TSList");
	TNode* pNode;
	if (aArchive.IsReading())
	{
		Clear();
		int count;
		aArchive << count;
		for (int i = 0; i < count; ++i)
		{
			T item;
			aArchive << item;
			PushBack(item);
		}
	}
	else
	{
		int count = 0;
		for (pNode = pHead; pNode; pNode = pNode->pNext)
			++count;
		aArchive << count;
		for (pNode = pHead; pNode; pNode = pNode->pNext)
			aArchive << pNode->item;
	}
	aArchive.LabelEnd();
}
// Allocates room for `size` elements and one slot more, which tells a full buffer from an empty one.
template <class T>
inline TCircularArray<T>::TCircularArray(unsigned int size)
{
	m_size = size + 1;
	m_allocSize = 0;
	Mem_PushCategory("CircularArray", MEMORYGROUP_PROGRAMMING);
	m_buffer = new T[m_size];
	Mem_PopCategory("CircularArray");
	m_head = 0;
	m_tail = 0;
}
// Frees the buffer with all of its elements.
template <class T>
inline TCircularArray<T>::~TCircularArray()
{
	delete[] m_buffer;
}
// Adds a value at the end, after doubling the buffer when it is full. Always returns true.
template <class T>
inline bool TCircularArray<T>::Push(const T& value)
{
	if (IsFull())
		Expand(m_size * 2);
	m_buffer[m_tail] = value;
	m_tail = _NextIndex(m_tail);
	++m_allocSize;
	return true;
}
// Removes the oldest element; does nothing when the queue is empty.
template <class T>
inline void TCircularArray<T>::Pop()
{
	if (!IsEmpty())
	{
		m_head = _NextIndex(m_head);
		--m_allocSize;
	}
}
template <class T> inline typename TCircularArray<T>::iterator TCircularArray<T>::iterator::operator++() { m_index = m_container->_NextIndex(m_index); return *this; }
template <class T>
inline void TCircularArray<T>::Expand(int size)
{
	TCircularArray<T> expanded(size);
	int count = 0;
	for (iterator iter = Begin(); count < size && iter != End(); ++iter)
	{
		expanded.Push(*iter);
		++count;
	}
	*this = expanded;
}
// Becomes a copy of another queue, with a buffer of its own. Must not be used to copy a queue to itself.
template <class T>
inline void TCircularArray<T>::Copy(const TCircularArray<T>& source)
{
	m_size = source.m_size;
	m_allocSize = source.m_allocSize;
	m_head = source.m_head;
	m_tail = source.m_tail;
	Mem_PushCategory("CircularArray", MEMORYGROUP_PROGRAMMING);
	delete[] m_buffer;
	m_buffer = new T[m_size];
	Mem_PopCategory("CircularArray");
	for (unsigned int i = 0; i < m_size; ++i)
		m_buffer[i] = source.m_buffer[i];
}

// One element of a TDList, with links to the next and the previous one.
template <class T>
struct TNodeD_
{
	TNodeD_<T>* pNext;
	TNodeD_<T>* pPrev;
	T item;
};
// A doubly linked list that owns its nodes, so that an element can be removed without walking the list.
template <class T>
struct TDList
{
	typedef TNodeD_<T> TNode;
protected:
	TNode* pHead;
	TNode* pTail;
	struct iterator
	{
		TNode* pNode;

		iterator() : pNode(0) {}
		iterator(const iterator& iIterator) : pNode(iIterator.pNode) {}
		iterator(TNode* _pNode) : pNode(_pNode) {}

		T operator*() const { return pNode->item; }
		T* operator&() const;
		iterator operator++() { pNode = pNode->pNext; return *this; }
		iterator operator--() { pNode = pNode->pPrev; return *this; }
		int operator==(iterator iIterator) const { return pNode == iIterator.pNode; }
		int operator!=(iterator iIterator) const { return pNode != iIterator.pNode; }
	};
public:
	TDList() { pHead = pTail = 0; }
	TDList(const TDList<T>& aList);
	~TDList() { Clear(); }

	void Clear();
	void ClearAndDelete();
	bool IsEmpty() const { return pHead == 0; }
	const T& GetFirstItem() const { return pHead->item; }
	const T& GetLastItem() const { return pTail->item; }
	T ExtractFirstItem();
	T ExtractLastItem();
	TNode* GetHead() const;
	TNode* GetTail() const;
	TNode* GetNodeOf(const T& item) const
	{
		for (TNode* pNode = pHead; pNode; pNode = pNode->pNext)
		{
			if (pNode->item == item)
				return pNode;
		}
		return 0;
	}
	TNode* GetNodeOfPrev(TNode* pNode) const;
	TNode* GetNodeOfNext(TNode* pNode) const;
	TNode* GetNodeOfIndex(int index) const;
	int GetIndex(const T& item) const;
	int GetIndex(iterator iIterator) const;
	bool Contains(const T& item) const;
	iterator Insert(iterator pos, const T& item);
	iterator Insert(iterator pos, iterator first, iterator last);
	iterator Insert(iterator pos, const TDList<T>& list);
	iterator Insert(const T& item, int pos);
	iterator Insert(const T& item, const T& pos);
	iterator Remove(iterator pos);
	iterator Remove(iterator first, iterator last);
	iterator Remove(const T& item);
	iterator Remove(int pos);
	void PushFront(const T& item);
	void PushBack(const T& item);
	void PopFront();
	void PopBack();

	int Length() const
	{
		int count = 0;
		for (TNode* pNode = pHead; pNode; pNode = pNode->pNext)
			++count;
		return count;
	}

	virtual void Serialize(TArchive& aArchive);
	TDList<T>& operator=(const TDList<T>& aList);
	iterator Begin() const { return iterator(pHead); }
	iterator Last() const { return iterator(pTail); }
	iterator End() const { return iterator(); }
	const T& Front() const { return GetFirstItem(); }
	const T& Back() const { return GetLastItem(); }
	iterator begin() const { return Begin(); }
	iterator last() const;
	iterator end() const { return End(); }
};
// Deletes all nodes, but not the objects they point to when the elements are pointers.
template <class T>
inline void TDList<T>::Clear()
{
	while (pHead)
	{
		pTail = pHead;
		pHead = pHead->pNext;
		delete pTail;
	}
	pHead = pTail = 0;
}
// Appends a copy of the item to the list.
template <class T>
inline void TDList<T>::PushBack(const T& item)
{
	TNode* pNode = new TNode;
	pNode->pNext = 0;
	pNode->pPrev = pTail;
	pNode->item = item;
	if (pTail)
	{
		pTail->pNext = pNode;
		pTail = pNode;
	}
	else
		pTail = pHead = pNode;
}
// Reads or writes the element count followed by the elements; reading replaces the old contents.
template <class T>
void TDList<T>::Serialize(TArchive& aArchive)
{
	TNode* pNode;
	aArchive.LabelBegin("TDList");
	if (aArchive.IsReading())
	{
		Clear();
		int count;
		aArchive << count;
		for (int i = 0; i < count; ++i)
		{
			T item;
			aArchive << item;
			PushBack(item);
		}
	}
	else
	{
		int length = 0;
		for (pNode = pHead; pNode; pNode = pNode->pNext)
			++length;
		aArchive << length;
		for (pNode = pHead; pNode; pNode = pNode->pNext)
			aArchive << pNode->item;
	}
	aArchive.LabelEnd();
}

// Takes the element at this position out of the list and returns the position after it. Ignores End().
template <class T>
inline typename TDList<T>::iterator TDList<T>::Remove(iterator iItem)
{
	if (iItem != End())
	{
		TNode* pNode = iItem.pNode;
		TNode* pNext = pNode->pNext;
		TNode* pPrev = pNode->pPrev;
		if (pNext)
			pNext->pPrev = pPrev;
		if (pPrev)
			pPrev->pNext = pNext;
		if (pHead == pNode)
			pHead = pNext;
		if (pTail == pNode)
			pTail = pPrev;
		delete pNode;
		iItem.pNode = pNext;
	}
	return iItem;
}
// Removes the first element equal to item, if any, and returns the position after it.
template <class T>
inline typename TDList<T>::iterator TDList<T>::Remove(const T& item)
{
	return Remove(GetNodeOf(item));
}
// Puts a whole chain of linked items back on the free list, starting with the given one.
template <class T>
inline void TParticlePool<T>::FreeChain(T* pHeadToFree)
{
	if (pHeadToFree)
	{
		T* pOldFreeHead = m_pFreeList;
		T* pItem = pHeadToFree;
		m_pFreeList = pHeadToFree;

		while (pItem->Next())
		{
			--m_nActive;
			++m_nFreed;
			pItem = pItem->Next();
		}

		--m_nActive;
		++m_nFreed;
		pItem->SetNextIndex(GetIndex(pOldFreeHead));
	}
}
// Returns the position of the first element equal to item, counted from 0, or -1.
template <class T>
inline int TDList<T>::GetIndex(const T& item) const
{
	int index = 0;
	for (TNode* pNode = pHead; pNode; pNode = pNode->pNext)
	{
		if (pNode->item == item)
			return index;
		++index;
	}
	return -1;
}
// Inserts a copy of the item before pos, or at the end for End(). Returns the position of the new element.
template <class T>
inline typename TDList<T>::iterator TDList<T>::Insert(iterator pos, const T& item)
{
	TNode* pReturn = 0;
	if (pos == End())
	{
		PushBack(item);
		pReturn = pTail;
	}
	else
	{
		TNode* pNew = new TNode;
		TNode* pAfter = pos.pNode;
		pNew->pPrev = pAfter->pPrev;
		pNew->pNext = pAfter;
		pNew->item = item;
		pAfter->pPrev = pNew;
		if (pNew->pPrev)
			pNew->pPrev->pNext = pNew;
		else
			pHead = pNew;
		pReturn = pNew;
	}
	return iterator(pReturn);
}
// Inserts copies of the elements from first up to, but not including, last before pos; keeps their order.
template <class T>
inline typename TDList<T>::iterator TDList<T>::Insert(iterator pos, iterator first, iterator last)
{
	for (; first != last; ++first)
		Insert(pos, first.pNode->item);
	return first;
}
// Inserts copies of all elements of another list in front of pos.
template <class T>
inline typename TDList<T>::iterator TDList<T>::Insert(iterator pos, const TDList<T>& list)
{
	return Insert(pos, list.Begin(), list.End());
}
// Replaces the contents with copies of the other list's elements. Assigning a list to itself empties it.
template <class T>
inline TDList<T>& TDList<T>::operator=(const TDList<T>& aList)
{
	Clear();
	Insert(Begin(), aList);
	return *this;
}
// Allocates nCount items, all of them free. Items from before are deleted, even if they are still in use.
template <class T>
inline void TParticlePool<T>::Init(int nCount) // FUNCTION: SHH 0x1021c500 // FUNCTION: SHH 0x1021c720
{
	Clear();
	m_nCount = nCount;
	if (nCount == 0)
	{
		m_pMasterList = 0;
	}
	else
	{
		m_pMasterList = new T[nCount];
		Reset();
	}
	m_pFreeList = m_pMasterList;
}
// Deletes all items, including those still in use, and sets the counters to 0.
template <class T>
inline void TParticlePool<T>::Clear() // FUNCTION: SHH 0x1021c6a0 // FUNCTION: SHH 0x1021c810
{
	if (m_pMasterList)
		delete[] m_pMasterList;
	m_pMasterList = 0;
	m_pFreeList = 0;
	m_nCount = 0;
	m_nActive = 0;
	m_nAllocated = 0;
	m_nFreed = 0;
}
// Links all items into one chain and clears the counters. Leaves the start of the free list to Init().
template <class T>
inline void TParticlePool<T>::Reset() // FUNCTION: SHH 0x1021c890 // FUNCTION: SHH 0x1021c940
{
	T* pCur = m_pMasterList;
	for (int i = 0; i < m_nCount - 1; ++i)
		pCur[i].SetNextIndex(i + 1);
	m_nActive = 0;
	m_nAllocated = 0;
	m_nFreed = 0;
	pCur[m_nCount - 1].SetNextIndex(0xffff);
}

#endif
