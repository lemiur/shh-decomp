// StdQuickSort.h -- a quick sort over raw, fixed-size items, with an explicit stack in place of recursion.
// guess: the header's name and that TQuickSortImpl lives here; all its recorded bodies are in StdQuickSort.cpp.
#ifndef STDQUICKSORT_H
#define STDQUICKSORT_H

struct TQuickSortImpl {
	TQuickSortImpl(int nSize); // stdquicksort.cpp:13
	~TQuickSortImpl(); // stdquicksort.cpp:19
	virtual bool OnSortItemImpl(unsigned char*, unsigned char*) = 0; // vtbl slot 0
	void SwapImpl(unsigned char* pItem1, unsigned char* pItem2); // stdquicksort.cpp:24
	void SortImpl(unsigned char* pData, int nFirst, int nLast); // stdquicksort.cpp:41
protected:
	int SortImplPrim(unsigned char* pData, int nFirst, int nLast); // stdquicksort.cpp:90
	int m_nSize; /* +0x004 */
	unsigned char* m_pTemp; /* +0x008 */
}; // sizeof 0xC

template<class T>
struct TQuickSort : public TQuickSortImpl
{
	TQuickSort() : TQuickSortImpl(sizeof(T)) {}
	void Sort(T* pData, int nFirst, int nLast)
	{
		SortImpl(reinterpret_cast<unsigned char*>(pData), nFirst, nLast);
	}
	virtual bool OnSortItem(T& item1, T& item2) = 0;
protected:
	virtual bool OnSortItemImpl(unsigned char* pItem1, unsigned char* pItem2)
	{
		return OnSortItem(*reinterpret_cast<T*>(pItem1), *reinterpret_cast<T*>(pItem2));
	}
};

#endif
