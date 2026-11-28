#ifndef STDCONTAINERMANAGER_H
#define STDCONTAINERMANAGER_H

struct TStdContainerManaged {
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

#endif
