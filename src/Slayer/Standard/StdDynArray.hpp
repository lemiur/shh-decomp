// StdDynArray.hpp -- the member definitions of TArray (StdDynArray.h). At() embeds this file's name and
// line in its assert, and the original reached it through the lowercase include directory c:\slayer\pc\slayer\standard.
// Headers that need only the class include StdDynArray.h, because their element types may still be incomplete.
// A global-heap buffer is never freed while the level heap is active
// (Mem_IsInLevelHeap): the array moves to a level-heap buffer, and OnHeapReset restores the global-heap state.
#ifndef STDDYNARRAY_HPP
#define STDDYNARRAY_HPP

#include "StdDynArray.h"
#include "StdMemory.h"
#include "StdAssert.h"
#include "StdSequenceOptimizers.hpp"

// The names of these constants are not recorded; they are invented.
#define TARRAY_FIRST_ALLOC 4 // the capacity an empty array grows to
#define TARRAY_GROW_FACTOR 1.5

#include "StdArchive.h"

namespace detail
{
	inline void ReadArrayFooter(TArchive& archive);
	inline void WriteArrayFooter(TArchive& archive);
}










// Starts empty and allocates nothing until the first element is added.
template <class T>
inline TArray<T>::TArray() : maxItem(0), nItem(0), pData(0) // FUNCTION: SHH 0x100973b0
{
}
// Creates a copy with its own buffer and its own copies of the elements.
template <class T>
TArray<T>::TArray(const TArray<T>& srcArray) : maxItem(0), nItem(0), pData(0)
{
	Add(srcArray);
}
// Creates an array of n default elements.
template <class T>
inline TArray<T>::TArray(int n) : maxItem(0), nItem(0), pData(0)
{
	SetLength(n, T());
}














// Destroys the elements and frees the buffer. A buffer in the global heap is left alone while the level heap is
// active.
template <class T>
inline TArray<T>::~TArray() // FUNCTION: SHH 0x10097550
{
	Managed_UnRegister();
	if (!(Mem_IsInLevelHeap() && Mem_DataIsInGlobalHeap(pData)))
	{
		opt::Destroy(Begin(), End());
		delete[] (char*)pData;
	}
}













// Replaces the contents with copies of the other array's elements, and keeps the buffer when it is large
// enough. Assigning an array to itself empties it.
template <class T>
TArray<T>& TArray<T>::operator=(const TArray<T>& srcArray)
{

	if (maxItem >= srcArray.nItem)
	{


		Erase(Begin(), End());
		for (const_iterator walk = srcArray.Begin(), end = srcArray.End(); walk != end; ++walk)
			Add(*walk);
	}
	else
	{
		Reset();
		Add(srcArray);
	}

	return *this;
}



// Removes all elements but keeps the buffer. Elements in the global heap are not destroyed while the level heap
// is active, because OnHeapReset() brings them back.
template <class T>
inline void TArray<T>::Clear()
{
	if (!(Mem_IsInLevelHeap() && Mem_DataIsInGlobalHeap(pData)))
	{
		opt::Destroy(Begin(), End());
	}
	nItem = 0;
}




// Removes all elements and gives up the buffer, so that the capacity is 0 as well.
template <class T>
inline void TArray<T>::Reset()
{
	if (!(Mem_IsInLevelHeap() && Mem_DataIsInGlobalHeap(pData)))
	{
		opt::Destroy(Begin(), End());
		delete[] (char*)pData;
	}
	maxItem = 0; nItem = 0;
	pData = 0;
}




























// Returns true when the array has no elements, even if it has a buffer.
template <class T>
inline bool TArray<T>::IsEmpty() const // FUNCTION: SHH 0x100974b0
{
	return Length() <= 0;
}




// Returns the number of elements.
template <class T>
inline int TArray<T>::Length() const // FUNCTION: SHH 0x10097400 // FUNCTION: SHH 0x1009b230
{
	return nItem;
}

// Makes the array nElement long: cuts elements off the end, or appends copies of the given value.
template <class T>
void TArray<T>::SetLength(int nElement, T const& value)
{
	int nOldLength = Length();
	if (nOldLength > nElement)
		Erase(Begin() + nElement, End());
	else if (nOldLength < nElement)
	{
		if (nElement > maxItem)
			Expand(nElement);

		for (int i = nItem; i < nElement; ++i)
			new (&pData[i]) T(value);
		nItem = nElement;
	}
}



// Makes room for at least lengthToReserve elements. It never makes the buffer smaller and does not change the
// length.
template <class T>
inline void TArray<T>::Reserve(int lengthToReserve) // FUNCTION: SHH 0x10097980
{
	if (maxItem < lengthToReserve) SetAllocLength(lengthToReserve);
}





// Returns how many elements fit in the current buffer.
template <class T>
inline int TArray<T>::Capacity() const
{
	return maxItem;
}














// Returns a pointer to the first element, or null when the array has no buffer.
template <class T>
inline T const* TArray<T>::Begin() const
{
	return pData;
}




// Returns the position just past the last element; it must not be read.
template <class T>
inline T const* TArray<T>::End() const
{
	return pData + Length();
}



// Returns a pointer to the first element, or null when the array has no buffer. Adding elements can make the
// pointer invalid.
template <class T>
inline T* TArray<T>::Begin() // FUNCTION: SHH 0x10097410 // FUNCTION: SHH 0x1009b220
{
	return pData;
}




// Returns the position just past the last element; it must not be read or written.
template <class T>
inline T* TArray<T>::End() // FUNCTION: SHH 0x10097420 // FUNCTION: SHH 0x1009db40
{
	return pData + Length();
}














// Returns the last element; the array must not be empty.
template <class T>
inline T const& TArray<T>::Back() const
{
	return At(Length() - 1);
}









// Returns the first element without checking that there is one.
template <class T>
inline T& TArray<T>::Front()
{
	return *Begin();
}
template <class T>
inline T& TArray<T>::Back()
{
	return At(Length() - 1);
}




// Returns the element at an index, with the bounds check of At().
template <class T>
inline T const& TArray<T>::operator[](int _idx) const
{
	return At(_idx);
}




// Returns the element at an index for changing, with the bounds check of At().
template <class T>
inline T& TArray<T>::operator[](int _idx)
{
	return At(_idx);
}




// Returns the element at an index; an index out of bounds raises an assert.
template <class T>
inline T const& TArray<T>::At(int _idx) const
{
	ASSERTMSG(_idx >= 0 && _idx < nItem, TErrorString("Array index %d out of bounds! (%d max, %d alloc, size=%d)", _idx, nItem, maxItem, sizeof(T)));
	return pData[_idx];
}




// Returns the element at an index for changing; an index out of bounds raises an assert.
template <class T>
inline T& TArray<T>::At(int _idx)
{
	ASSERTMSG(_idx >= 0 && _idx < nItem, TErrorString("Array index %d out of bounds! (%d max, %d alloc, size=%d)", _idx, nItem, maxItem, sizeof(T)));
	return pData[_idx];
}


// Appends a copy of the value and returns its index. When a level heap pointer is added to an array in the
// global heap, the array first moves to a level heap buffer, so that the pointer is gone after the heap reset.
template <class T>
int TArray<T>::Add(T const& value) // FUNCTION: SHH 0x100979a0
{
	Managed_Register();


	if (Mem_IsInLevelHeap() && Mem_DataIsInGlobalHeap(pData) && type_utils<T>::IsPtrType() && !type_utils<T>::IsInGlobalHeap(value))
		MoveToNewBuffer();

	if (nItem == maxItem)
	{
		// value may be an element of this array, and Expand moves the elements
		T valueCopy(value);
		Expand();
		new (Begin() + nItem) T(valueCopy);
	}
	else
		new (Begin() + nItem) T(value);

	return nItem++;
}













// Appends copies of all elements of another array.
template <class T>
void TArray<T>::Add(const TArray<T>& other)
{
	Reserve(Length() + other.Length());
	Add(other.Begin(), other.End());
}





// Appends copies of the elements from first up to, but not including, last.
template <class T>
template <class Iterator>
void TArray<T>::Add(Iterator first, Iterator last)
{
	for (; first != last; ++first)
		Add(*first);
}
// Inserts a copy of the value before the given position and returns the new element's position.
template <class T>
T* TArray<T>::Insert(T* where, T const& value)
{
	Managed_Register();
	ASSERTMSG(where || !Begin(), "Invalid insert iterator, try using InsertAtIndex");

	int index = where - Begin();
	if (Mem_IsInLevelHeap() && index < nItem && type_utils<T>::IsPtrType() && Mem_DataIsInGlobalHeap(pData) && !type_utils<T>::IsInGlobalHeap(value))
	{
		MoveToNewBuffer();
		where = Begin() + index;
	}

	T element(value);
	int offset = where - Begin();
	if (Length() == Capacity())
	{
		Expand();
	}
	where = Begin() + offset;
	opt::MoveBackwards(where, End(), End() + 1);
	new (where) T(element);
	++nItem;
	return where;
}


























































// Removes one element; the elements after it move down by one place.
template <class T>
inline void TArray<T>::Erase(T* where)
{
	Erase(where, where + 1);
}

// Removes the elements from first up to, but not including, last, and closes the gap. The buffer keeps its
// size.
template <class T>
void TArray<T>::Erase(T* first, T* last) // FUNCTION: SHH 0x10097670
{
	if (first != last)
	{
		for (; last != End(); ++first, ++last)
			*first = *last;

		if (!(Mem_IsInLevelHeap() && Mem_DataIsInGlobalHeap(first)))
		{
			opt::Destroy(first, End());
		}
		nItem = first - Begin();
	}
}





// Allocates a buffer for newCount elements. Without a count the capacity becomes 1.5 times the old one plus 1,
// or 4 elements when the array has no buffer yet.
template <class T>
void TArray<T>::Expand(int newCount) // FUNCTION: SHH 0x100978a0
{
	Managed_Register();
	if (newCount == -1)
		maxItem = maxItem ? (int)((float)maxItem * TARRAY_GROW_FACTOR + 1) : TARRAY_FIRST_ALLOC;
	else
		maxItem = newCount;
	SetAllocLength(maxItem);
}



// Returns uninitialized memory for the given number of elements, or null for 0 elements. No constructors run.
template <class T>
T* TArray<T>::Allocate(int numElements) // FUNCTION: SHH 0x10097450
{
	return numElements ? (T*)new char[numElements * sizeof(T)] : 0;





}






// Returns true when both arrays have the same length and equal elements in the same order.
template <class T>
bool operator==(const TArray<T>& left, const TArray<T>& right)
{
	if (left.Length() != right.Length())
		return false;
	for (int i = 0; i < left.Length(); ++i)
		if (left[i] != right[i])
			return false;
	return true;
}







































// Returns the buffer as a plain pointer, or null when there is none.
template <class T>
inline T* TArray<T>::Data()
{
	return pData;
}













// Inserts a copy of the value so that it ends up at index `slot`; a slot equal to the length appends it.
template <class T>
inline void TArray<T>::InsertAtIndex(int slot, T const& value)
{
	ASSERTMSG(slot >= 0 && slot <= Length(), "Index out of range for InsertAtIndex!");
	Insert(Begin() + slot, value);
}



// Removes the element at an index and closes the gap. Returns false when there is no such element.
template <class T>
bool TArray<T>::Remove(int index)
{
	if (index < 0 || index >= nItem)
		return false;


	T* pItem = Begin() + index;
	T* pLast = pItem + 1;
	Erase(pItem, pLast);

	return true;
}


// Removes up to `count` elements from index i on; a count that is too large stops at the end of the array.
// Returns false when i is out of range.
template <class T>
bool TArray<T>::Remove(int i, int count)
{
	if (i < 0 || i >= nItem)
		return false;
	if (i + count > nItem)
		count = nItem - i;


	T* first = Begin() + i;
	T* last = first + count;
	Erase(first, last);

	return true;
}















































// Copies the elements to a new buffer of the same capacity. The old buffer is not freed, because it stays in
// the global heap for OnHeapReset() to return to.
template <class T>
void TArray<T>::MoveToNewBuffer() // FUNCTION: SHH 0x10097910
{
	T* pNewData = Allocate(maxItem);
	opt::UninitializedCopy(Begin(), End(), pNewData);
	pData = pNewData;
}


// Moves the elements to a new buffer with room for exactly nElement; elements that do not fit are removed.
template <class T>
void TArray<T>::SetAllocLength(int nElement) // FUNCTION: SHH 0x100977b0
{
	if (nItem > nElement)
		Erase(Begin() + nElement, End());

	maxItem = nElement;
	T* pDst = Allocate(maxItem);
	if (Mem_IsInLevelHeap() && Mem_DataIsInGlobalHeap(pData))
	{
		opt::UninitializedCopy(Begin(), End(), pDst);
	}
	else
	{
		opt::Move(Begin(), End(), pDst);
		delete[] (char*)pData;
	}
	pData = pDst;
}



// Removes all elements and allocates a new buffer for nElement elements, whatever the size of the old one.
template <class T>
void TArray<T>::SetAllocLengthAndClear(int nElement)
{
	if (!(Mem_IsInLevelHeap() && Mem_DataIsInGlobalHeap(pData)))
	{
		opt::Destroy(Begin(), End());
		delete[] (char*)pData;
	}
	T* pNewData = Allocate(nElement);
	maxItem = nElement;
	nItem = 0;
	pData = pNewData;
}




// Appends a copy of the value, as Add() does, but returns nothing.
template <class T>
inline void TArray<T>::Push(T const& value) // FUNCTION: SHH 0x10097a90
{
	Add(value);
}




// Removes the last element and returns a copy of it. The array must not be empty; this is not checked.
template <class T>
inline T TArray<T>::Pop() // FUNCTION: SHH 0x10097770
{
	T* pEnd = End();
	T item = *(pEnd - 1);
	Erase(pEnd - 1, pEnd);
	return item;
}
















// Sorts the elements from startIdx up to, but not including, endIdx. The compare function returns a negative
// number, 0 or a positive number, as for qsort.
template <class T>
void TArray<T>::Sort(int startIdx, int endIdx, int (*proc)(T const*, T const*))
{
	ASSERTMSG((startIdx >= 0) && (startIdx <= endIdx) && (endIdx <= nItem), "TArray: Invalid sort indices");
	if (startIdx == endIdx)
		return;
	TStdContainerManager::QSort(pData, startIdx, endIdx - startIdx, reinterpret_cast<int (*)(const void*, const void*)>(proc), sizeof(T));
}
















































// Sorts the whole array with a qsort-style compare function.
template <class T>
void TArray<T>::Sort(int (*proc)(T const*, T const*))
{
	Sort(0, nItem, proc);
}
template <class T>
void TArray<T>::OnHeapSwitch() // FUNCTION: SHH 0x100973e0
{
	pData_GlobalHeap = pData;
	nItem_GlobalHeap = nItem;
	maxItem_GlobalHeap = maxItem;
}
// Drops a buffer from the level heap and goes back to the buffer and length saved by OnHeapSwitch().
template <class T>
void TArray<T>::OnHeapReset() // FUNCTION: SHH 0x100975f0
{
	if (pData != pData_GlobalHeap)
	{
		if (!Mem_DataIsInGlobalHeap(pData))
		{
			opt::Destroy(Begin(), End());
			delete[] (char*)pData;
		}
	}

	pData = (T*)pData_GlobalHeap;
	nItem = nItem_GlobalHeap;
	maxItem = maxItem_GlobalHeap;
}
// Returns the buffer as a plain read-only pointer, or null when there is none.
template <class T>
inline const T* TArray<T>::Data() const
{
	return pData;
}
// VC8 resolves ReadArrayHeader and WriteArrayHeader at instantiation. Forward declarations change MXML::ReadNodes codegen.
template <class T>
TArchive& operator<<(TArchive& archive, TArray<T>& array)
{
	if (archive.IsReading())
	{
		array.SetLength(detail::ReadArrayHeader(archive), T());
		for (int i = 0; i < array.Length(); ++i)
			archive << array[i];
		detail::ReadArrayFooter(archive);
	}
	else
	{
		detail::WriteArrayHeader(archive, array);
		for (int i = 0; i < array.Length(); ++i)
			archive << array[i];
		detail::WriteArrayFooter(archive);
	}
	return archive;
}























namespace detail
{
	inline int ReadArrayHeader(TArchive& archive)
	{
		ASSERT(archive.IsReading());
		archive.LabelBegin("TArray");
		int maxItem; archive << maxItem;
		int nItem; archive << nItem;
		return nItem;
	}



	inline void ReadArrayFooter(TArchive& archive)
	{
		ASSERT(archive.IsReading());
		archive.LabelEnd();
	}


	template <class T>
	void WriteArrayHeader(TArchive& archive, const TArray<T>& array)
	{
		ASSERT(!archive.IsReading());
		archive.LabelBegin("TArray");
		int capacity = array.Capacity();
		archive << capacity;
		int length = array.Length();
		archive << length;
	}

	inline void WriteArrayFooter(TArchive& archive)
	{
		ASSERT(!archive.IsReading());
		archive.LabelEnd();
	}
}
// Finds the first element equal to value and sets index to it; if there is none, index becomes the length.
template <class T>
bool TArray<T>::FindItem(T const& value, int& index) const
{
	for (index = 0; index < nItem; ++index)
	{
		if (pData[index] == value)
			return true;
	}
	return false;
}
// Removes the first element equal to value. Returns false when there is none.
template <class T>
inline bool TArray<T>::RemoveItem(T const& value)
{
	return Remove(Idx(value));
}
// Returns the index of the first element equal to value, or -1.
template <class T>
int TArray<T>::Idx(T const& value) const
{
	for (int i = 0; i < nItem; ++i)
		if (pData[i] == value)
			return i;
	return -1;
}
// Returns true when an element equal to value is in the array.
template <class T>
bool TArray<T>::Contains(T const& value) const
{
	for (int i = 0; i < nItem; ++i)
		if (pData[i] == value)
			return true;
	return false;
}
// Appends a copy of the value and returns the new element.
template <class T>
inline T& TArray<T>::AddAndGet(T const& value)
{
	Add(value);
	return (*this)[Length() - 1];
}


















// Delete entries owned by the current heap before releasing the array contents.
template <class Array>
void ClearAndDelete(Array& array)
{
	for (int i = 0; i < array.Length(); ++i)
	{
		if (!Mem_DataIsInGlobalHeap(array[i]))
			delete array[i];
	}
	array.Clear();
}
// Compare function that sorts from small to large, using the elements' own < and ==.
template <class T>
int TArray<T>::Sort_CmpProc_LessThan(T const* pFirst, T const* pSecond)
{
	if (*pFirst < *pSecond)
		return -1;
	else if (*pFirst == *pSecond)
		return 0;
	else
		return 1;
}
// Reallocates the buffer so that it has no unused room.
template <class T>
inline void TArray<T>::Shrink()
{
	SetAllocLength(Length());
}

#endif
