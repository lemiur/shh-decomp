#ifndef STDCONTAINERMANAGER_H
#define STDCONTAINERMANAGER_H

#include "StdHash.h"
// Base of containers that outlive a level and must let go of level heap memory when that heap is reset.
struct TStdContainerManaged {
	friend struct TStdContainerManager;
	enum EManagedFlags {
		MANAGED_None = 0,
		MANAGED_Registered = 1,
		MANAGED_UnRegistered = 2,
		MANAGED_Ignore = 4,
		MANAGED_ResetCallbackIssued = 8,
	}; // sizeof 0x4
	virtual void SetManagedFlags(unsigned short); // vtbl slot 0
	unsigned short GetManagedFlags();
protected:
	TStdContainerManaged(); // stdcontainermanager.cpp:18
	virtual ~TStdContainerManaged(); // vtbl slot 1, stdcontainermanager.cpp:23
	virtual void OnHeapSwitch() = 0; // vtbl slot 2
	virtual void OnHeapReset() = 0; // vtbl slot 3
	virtual void OnHeapResetComplete(); // vtbl slot 4
	void Test(); // stdcontainermanager.cpp:65
	void Managed_Register(); // stdcontainermanager.cpp:28
	void Managed_UnRegister(); // stdcontainermanager.cpp:50
	unsigned short m_eManagedFlags; /* +0x004 */
}; // sizeof 0x8

class TCriticalSection;

// A chained hash table keyed by an unsigned int. Only the layout and the interface are here so far.
template <class T>
struct THashInternal {
	struct THashNode {
		THashNode* pNext; /* +0x000 */
		unsigned int key; /* +0x004 */
		T object; /* +0x008 */
	}; // sizeof 0xC
	struct iterator {
		THashInternal<T>* pHash; /* +0x000 */
		THashNode* pNode; /* +0x004 */
		int nIndex; /* +0x008 */
		iterator(const iterator& i); // stdcontainermanager.h:38
		iterator(THashInternal<T>* _pHash, THashNode* _pNode, int _nIndex); // stdcontainermanager.h:37
		iterator(THashInternal<T>* _pHash); // stdcontainermanager.h:36
		unsigned int first() const;
		T& second() const;
		iterator operator++(int); // stdcontainermanager.h:70
		iterator& operator++(); // stdcontainermanager.h:42
		bool operator==(iterator) const;
		bool operator!=(iterator) const; // stdcontainermanager.h:72
	}; // sizeof 0xC
	THashInternal(unsigned int);
	THashInternal(); // stdcontainermanager.h:125
	~THashInternal(); // stdcontainermanager.h:144
	void SetDivisor(unsigned int _divisor); // stdcontainermanager.h:212
	unsigned int GetDivisor() const; // stdcontainermanager.h:81
	bool Insert(unsigned int key, T object); // stdcontainermanager.h:222
	bool Replace(unsigned int, T);
	bool Contains(unsigned int key); // stdcontainermanager.h:256
	bool Find(T&, unsigned int);
	T Find(unsigned int);
	iterator FindItem(unsigned int key); // stdcontainermanager.h:281
	iterator FindFirstItem(unsigned int);
	bool Remove(unsigned int key); // stdcontainermanager.h:307
	iterator RemoveItem(iterator);
	void Clear(); // stdcontainermanager.h:386
	void Purge(); // stdcontainermanager.h:378
	int Length() const;
	bool IsEmpty() const;
	iterator begin(); // stdcontainermanager.h:97
	iterator end(); // stdcontainermanager.h:98
	void PreAllocate(unsigned int nNodes); // stdcontainermanager.h:173
	void OnMapUnload(); // stdcontainermanager.h:149
protected:
	THashNode** ppNode; /* +0x000 */
	unsigned int divisor; /* +0x004 */
	int nCount; /* +0x008 */
	THashNode* m_pFreeList; /* +0x00C */
	THashNode* m_pPreAllocList; /* +0x010 */
	unsigned int m_nNumPreAllocated; /* +0x014 */
	void* AllocNode(); // stdcontainermanager.h:191
	void FreeNode(THashNode* pNode); // stdcontainermanager.h:204
}; // sizeof 0x18
// Keeps the list of containers to call when the level heap comes into use and when it is reset.
struct TStdContainerManager {
	TStdContainerManager(); // stdcontainermanager.cpp:71
	~TStdContainerManager(); // stdcontainermanager.cpp:76
	void OnHeapSwitch(); // stdcontainermanager.cpp:81
	void OnHeapReset(); // stdcontainermanager.cpp:136
	void OnHeapResetComplete(); // stdcontainermanager.cpp:193
	void Register(TStdContainerManaged* pContainer); // stdcontainermanager.cpp:265
	void UnRegister(TStdContainerManaged* pContainer); // stdcontainermanager.cpp:280
	void Test(); // stdcontainermanager.cpp:259
	void DebugNotify(TStdContainerManaged* pContainer); // stdcontainermanager.cpp:255
	void DebugNotify(void* pData, unsigned int nSize); // stdcontainermanager.cpp:249
	THashInternal<TStdContainerManaged*>& GetHashedItems();
	static TStdContainerManager* GetInstance(); // stdcontainermanager.h:433
	static void CreateInstance(); // stdcontainermanager.h:438
	// What one QSort call shares with its partition steps (StdQuickSort.cpp).
	struct TQSortData {
		unsigned char* m_pTmpSwapValue; /* +0x000 */
		unsigned char* m_pTmpPivotValue; /* +0x004 */
		unsigned int m_elementSize; /* +0x008 */
		int (*m_pProc)(const void*, const void*); /* +0x00C */
	}; // sizeof 0x10
protected:
	void AddItem(TStdContainerManaged* pContainer); // stdcontainermanager.cpp:295
	void RemoveItem(TStdContainerManaged* pContainer); // stdcontainermanager.cpp:328
	static unsigned char* QSort_Partition(const TQSortData& tmpData, unsigned char* pLeft, unsigned char* pRight, unsigned char* pPivot); // stdquicksort.cpp:158
	static void QSort_RecursePartition(const TQSortData& tmpData, unsigned char* pLeft, unsigned char* pRight); // stdquicksort.cpp:185
	TCriticalSection* m_pCritSec; /* +0x000 */
	THashInternal<TStdContainerManaged*> m_dRegisteredItems; /* +0x004 */
	bool m_bListDirty; /* +0x01C */
	static TStdContainerManager* s_pInstance;
	static TQSortData s_tmpQuickSortData;
public:
	static void QSort(void* pData, int left, int numElements, int (*proc)(const void*, const void*), const unsigned int elementSize); // stdcontainermanager.h:477
}; // sizeof 0x20



































































// Replaces all flags of the container. A registered container is taken off the manager's list first, so it gets
// no more heap callbacks until it registers again.
inline void TStdContainerManaged::SetManagedFlags(unsigned short flags)
{
	if (m_eManagedFlags & (MANAGED_Registered | MANAGED_Ignore))
		Managed_UnRegister();
	m_eManagedFlags = flags;
}
// Returns the EManagedFlags bits of the container.
inline unsigned short TStdContainerManaged::GetManagedFlags()
{
	return m_eManagedFlags;
}
// Does nothing; a container overrides it when it has to rebuild data after a reset of the level heap.
inline void TStdContainerManaged::OnHeapResetComplete()
{
}
// Returns the manager, or null as long as CreateInstance() has not run.
inline TStdContainerManager* TStdContainerManager::GetInstance()
{
	return s_pInstance;
}
// Allocates the buckets, all empty. It can be called only once, unless Purge() has freed them.
template <class T>
inline void THashInternal<T>::SetDivisor(unsigned int _divisor)
{
	ASSERTMSG(!ppNode, TString("Divisor already initialized!"));
	divisor = _divisor;
	ASSERTMSG(divisor >= 1 && divisor < MAX_HASH_LEN, TString("Too many nodes!"));
	ppNode = new THashNode*[divisor];
	MemSet(ppNode, 0, divisor * sizeof(*ppNode));
	nCount = 0;
}
// Copies the position of another iterator.
template <class T>
inline THashInternal<T>::iterator::iterator(const iterator& i)
	: pHash(i.pHash), pNode(i.pNode), nIndex(i.nIndex)
{
}
// Points at one known node in the given bucket.
template <class T>
inline THashInternal<T>::iterator::iterator(THashInternal<T>* _pHash, THashNode* _pNode, int _nIndex)
	: pHash(_pHash), pNode(_pNode), nIndex(_nIndex)
{
}
// Points at the first item of the table. With a null or empty table it equals end().
template <class T>
inline THashInternal<T>::iterator::iterator(THashInternal<T>* _pHash)
	: pHash(_pHash), pNode(0), nIndex(-1)
{
	(*this)++;
}
// Moves on to the next item, in this bucket or a later one; after the last item it equals end().
template <class T>
inline typename THashInternal<T>::iterator& THashInternal<T>::iterator::operator++()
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
// Moves on to the next item and returns the old position.
template <class T>
inline typename THashInternal<T>::iterator THashInternal<T>::iterator::operator++(int)
{
	iterator old(*this);
	++(*this);
	return old;
}
// Returns the item at this position; not valid for end().
template <class T>
inline T& THashInternal<T>::iterator::second() const
{
	return pNode->object;
}
// Returns true when the two iterators point at different nodes or tables.
template <class T>
inline bool THashInternal<T>::iterator::operator!=(iterator i) const
{
	return pHash != i.pHash || pNode != i.pNode;
}
// Starts without buckets. SetDivisor() must be called before an item is added or looked up.
template <class T>
inline THashInternal<T>::THashInternal()
{
	m_pFreeList = 0;
	m_pPreAllocList = 0;
	divisor = 0;
	nCount = 0;
	m_nNumPreAllocated = 0;
	ppNode = 0;
}
// Frees the buckets. The nodes are not freed; they stay behind on the free list.
template <class T>
inline THashInternal<T>::~THashInternal()
{
	Purge();
}
// Removes all items and frees the buckets; the nodes stay on the free list for later use.
template <class T>
inline void THashInternal<T>::Purge()
{
	Clear();
	delete[] ppNode;
	ppNode = 0;
	divisor = 0;
}
// Returns the number of buckets, or 0 as long as SetDivisor() has not been called.
template <class T>
inline unsigned int THashInternal<T>::GetDivisor() const
{
	return divisor;
}
// Returns an iterator to the first item, or end() when the table is empty.
template <class T>
inline typename THashInternal<T>::iterator THashInternal<T>::begin()
{
	return iterator(this);
}
// Returns the iterator that marks the end of the table.
template <class T>
inline typename THashInternal<T>::iterator THashInternal<T>::end()
{
	return iterator(0);
}
// Adds an item. A key that is already there gets a second entry. Always returns true.
template <class T>
bool THashInternal<T>::Insert(unsigned int key, T object)
{
	unsigned int nIndex = key % divisor;
	THashNode* pNode = static_cast<THashNode*>(AllocNode());
	pNode->key = key;
	pNode->object = object;
	pNode->pNext = ppNode[nIndex];
	ppNode[nIndex] = pNode;
	++nCount;
	return true;
}
// Returns true when the table has an item with this key.
template <class T>
inline bool THashInternal<T>::Contains(unsigned int key)
{
	return FindItem(key) != end();
}
// Returns an iterator to the item with this key, or end(). Of several, it finds the one added first.
template <class T>
inline typename THashInternal<T>::iterator THashInternal<T>::FindItem(unsigned int key)
{
	iterator iReturn = end();
	unsigned int nIndex = key % divisor;

	for (THashNode* pNode = ppNode[nIndex]; pNode; pNode = pNode->pNext)
	{
		if (pNode->key == key)
			iReturn = iterator(this, pNode, nIndex);
	}
	return iReturn;
}
// Removes one item with this key, the newest if there are several. Returns false when there is none.
template <class T>
bool THashInternal<T>::Remove(unsigned int key)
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
// Fills the free list with a block of nodes, so that inserts need no allocation. Works only once per table.
template <class T>
void THashInternal<T>::PreAllocate(unsigned int nNodes)
{
	if (m_pPreAllocList)
		return;

	m_pPreAllocList = new THashNode[nNodes];
	m_nNumPreAllocated = nNodes;
	for (unsigned int i = 0; i < nNodes; ++i)
	{
		THashNode* pNode = &m_pPreAllocList[i];
		FreeNode(pNode);
	}
}
// Deletes the items whose nodes are not in the global heap. The item count and free list are not corrected.
template <class T>
inline void THashInternal<T>::OnMapUnload()
{
	for (unsigned int i = 0; i < divisor; ++i)
	{
		THashNode* pScan = ppNode[i];
		THashNode* pPrev = 0;
		while (pScan)
		{
			THashNode* pSucc = pScan->pNext;
			if (!Mem_DataIsInGlobalHeap(pScan))
			{
				if (pPrev)
					pPrev->pNext = pScan->pNext;
				else
					ppNode[i] = pScan->pNext;
				delete pScan;
			}
			else
				pPrev = pScan;
			pScan = pSucc;
		}
	}
}
// Takes a node from the free list, or allocates one when the list is empty.
template <class T>
inline void* THashInternal<T>::AllocNode()
{
	if (m_pFreeList)
	{
		THashNode* pNode = m_pFreeList;
		m_pFreeList = m_pFreeList->pNext;
		pNode->pNext = 0;
		return pNode;
	}
	return new THashNode;
}
// Resets a node's item and key and puts the node on the free list.
template <class T>
inline void THashInternal<T>::FreeNode(THashNode* pNode)
{
	pNode->object = T();
	pNode->key = 0;
	pNode->pNext = m_pFreeList;
	m_pFreeList = pNode;
}
// Removes all items; their nodes go to the free list and the buckets stay.
template <class T>
inline void THashInternal<T>::Clear()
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

// Sorts numElements elements of elementSize bytes, from index `left` on, with a qsort-style compare function.
// Leaves the data unsorted when there is no memory for its two scratch elements.
inline void TStdContainerManager::QSort(void* pData, int left, int numElements, int (*proc)(const void*, const void*), const unsigned int elementSize) // FUNCTION: SHH 0x10096d50
{
	int right = left + numElements - 1;
	if (left < right)
	{
		unsigned int alignedSize = (elementSize + 15) & ~15;

		unsigned char* pScratch = static_cast<unsigned char*>(__Mem_Allocate(alignedSize * 2, 16, __FILE__, __LINE__));
		if (pScratch)
		{
			TQSortData tmpQuickSortData;
			tmpQuickSortData.m_pTmpSwapValue = pScratch;
			tmpQuickSortData.m_pTmpPivotValue = pScratch + alignedSize;
			tmpQuickSortData.m_elementSize = elementSize;
			tmpQuickSortData.m_pProc = proc;
			QSort_RecursePartition(tmpQuickSortData, static_cast<unsigned char*>(pData) + left * elementSize,
				static_cast<unsigned char*>(pData) + right * elementSize);
			Mem_Free(pScratch);
		}
	}
}

// Creates the manager if it does not exist yet.
inline void TStdContainerManager::CreateInstance() // FUNCTION: SHH 0x1118bb40
{
	if (!s_pInstance)
		s_pInstance = new TStdContainerManager;
}
#endif
