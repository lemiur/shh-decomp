// flags: /O2 /Ob2

#include <string.h>
#include "StdQuickSort.h"
#include "StdContainerManager.h"
#include "StdDynArray.h"
#include "StdDynArray.hpp"
#include "StdMem_Helper.h"
#include "StdMem_Track.h"
#include <exception>
#define QUICKSORT_STACK_RESERVE 16 // the name is not recorded; invented
// Allocates space for one item of nSize bytes, which is needed to swap two items.
TQuickSortImpl::TQuickSortImpl(int nSize) : m_nSize(nSize) // FUNCTION: SHH 0x10096fb0
{

	m_pTemp = new unsigned char[nSize];
}
// Frees the swap space.
TQuickSortImpl::~TQuickSortImpl() // FUNCTION: SHH 0x10096ff0
{
	delete[] m_pTemp;
}
// Swaps two items byte by byte, without calling any constructor.
void TQuickSortImpl::SwapImpl(unsigned char* pItem1, unsigned char* pItem2) // FUNCTION: SHH 0x10097010
{
	MemCpy(m_pTemp, pItem1, m_nSize);
	MemCpy(pItem1, pItem2, m_nSize);
	MemCpy(pItem2, m_pTemp, m_nSize);
}

// A range of items still to sort.
struct TStackRange
{
	TStackRange(int nFirst, int nLast) : m_nFirst(nFirst), m_nLast(nLast) // FUNCTION: SHH 0x10097060
	{ }
	int m_nFirst; /* +0x000 */
	int m_nLast; /* +0x004 */
}; // sizeof 0x8

// Sorts the items nFirst to nLast (inclusive). Uses its own list of open ranges instead of recursion.
void TQuickSortImpl::SortImpl(unsigned char* pData, int nFirst, int nLast) // FUNCTION: SHH 0x10097aa0
{
	if (nFirst >= nLast)
		return;

	TArray<TStackRange> aBackStackRangeArray;

	aBackStackRangeArray.Reserve(QUICKSORT_STACK_RESERVE);
	TStackRange aStackRange(nFirst, nLast);
	for (;;)
	{
		int nPivot = SortImplPrim(pData, aStackRange.m_nFirst, aStackRange.m_nLast);

		if (nPivot + 1 < aStackRange.m_nLast)
		{
			aBackStackRangeArray.Push(TStackRange(nPivot + 1, aStackRange.m_nLast));
		}

		aStackRange.m_nLast = nPivot - 1;



		if (aStackRange.m_nFirst < aStackRange.m_nLast)
			continue;
		if (aBackStackRangeArray.IsEmpty())
			break;




		aStackRange = aBackStackRangeArray.Pop();
	}
}













// Splits the range around its last item: items that sort before it end up in front of it, items that sort after
// it end up behind it, and equal ones can be on either side. Returns the final position of that item, or -1 if
// the range has fewer than two items.
int TQuickSortImpl::SortImplPrim(unsigned char* pData, int nFirst, int nLast) // FUNCTION: SHH 0x10097080
{
	int nResult = -1;

	if (nFirst < nLast)
	{
		unsigned char* pPivot = pData + m_nSize * nLast;
		int i = nFirst - 1;
		int j = nLast;

		for (;;)
		{
			while (OnSortItemImpl(pData + m_nSize * ++i, pPivot))
			{
				if (i >= nLast) break;
			}




			while (OnSortItemImpl(pPivot, pData + m_nSize * --j))
			{
				if (j <= nFirst) break;
			}

			if (i >= j)
				break;






			SwapImpl(pData + m_nSize * i, pData + m_nSize * j);
		}

		SwapImpl(pData + m_nSize * i, pData + m_nSize * nLast);
		nResult = i;
	}

	return nResult;
}











// Swaps two blocks of memory. Afterwards pTmpData still holds the old content of pDest. Does nothing if both
// blocks are the same.
inline void SwapData(void* pTmpData, void* pDest, void* pSrc, unsigned int dataSize) // FUNCTION: SHH 0x10097220
{
	if (pDest != pSrc)
	{

		memcpy(pTmpData, pDest, dataSize);

		memcpy(pDest, pSrc, dataSize);
		memcpy(pSrc, pTmpData, dataSize);
	}
}

// Moves the items smaller than the pivot in front of it and returns the pivot's final position.
inline unsigned char* TStdContainerManager::QSort_Partition(const TStdContainerManager::TQSortData& tmpData, unsigned char* pLeft, unsigned char* pRight, unsigned char* pPivot) // FUNCTION: SHH 0x10097270
{

	// The pivot's value stays in m_pTmpPivotValue for the comparisons below.
	SwapData(tmpData.m_pTmpPivotValue, pPivot, pRight, tmpData.m_elementSize);

	unsigned char* pStore = pLeft;

	while (pLeft < pRight)
	{
		if (tmpData.m_pProc(pLeft, tmpData.m_pTmpPivotValue) < 0)
		{
			SwapData(tmpData.m_pTmpSwapValue, pLeft, pStore, tmpData.m_elementSize);

			pStore += tmpData.m_elementSize;
		}

		pLeft += tmpData.m_elementSize;
	}


	SwapData(tmpData.m_pTmpSwapValue, pRight, pStore, tmpData.m_elementSize);

	return pStore;
}

// Sorts the items from pLeft to pRight (inclusive) by recursion, with the first item as the pivot.
void TStdContainerManager::QSort_RecursePartition(const TStdContainerManager::TQSortData& tmpData, unsigned char* pLeft, unsigned char* pRight) // FUNCTION: SHH 0x10097360
{
	if (pRight > pLeft)
	{
		unsigned char* pPivot = QSort_Partition(tmpData, pLeft, pRight, pLeft);

		QSort_RecursePartition(tmpData, pLeft, pPivot - tmpData.m_elementSize);
		QSort_RecursePartition(tmpData, pPivot + tmpData.m_elementSize, pRight);
	}
}

// FUNCTION: SHH 0x10097640 ??_E?$TArray@UTStackRange@@@@UAEPAXI@Z
