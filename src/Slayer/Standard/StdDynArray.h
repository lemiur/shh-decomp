// StdDynArray.h -- TArray, the engine's dynamic array. The member definitions are in StdDynArray.hpp.
#ifndef STDDYNARRAY_H
#define STDDYNARRAY_H

#include "StdContainerManager.h"
#include "StdMem_Track.h"

// The home of TArrayManaged is not recorded (no method has a body in the PDB); it is kept with TArray.
// It holds the array's state at the last heap switch (TStdContainerManaged), for OnHeapReset to restore.
struct TArrayManaged : public TStdContainerManaged /* +0x0 */ {
	TArrayManaged() { maxItem_GlobalHeap = 0; nItem_GlobalHeap = 0; pData_GlobalHeap = 0; }
	virtual ~TArrayManaged() {} // override
protected:
	int maxItem_GlobalHeap; /* +0x008 */
	int nItem_GlobalHeap; /* +0x00C */
	void* pData_GlobalHeap; /* +0x010 */
}; // sizeof 0x14

























// Tells TArray whether its elements are pointers and whether an element is in the global heap.
template <class T>
struct type_utils
{
	// Returns false: the elements are not pointers.
	static bool IsPtrType() { return false; } // FUNCTION: SHH 0x10097430 // FUNCTION: SHH 0x1009b200
	// Returns true when the element itself is stored in the global heap.
	static bool IsInGlobalHeap(const T& obj) // FUNCTION: SHH 0x10097440 // FUNCTION: SHH 0x1009b210
	{
		return Mem_DataIsInGlobalHeap(&obj);
	}
};
// The version for pointers: IsInGlobalHeap() tests the object pointed to, not the pointer.
template <class T>
struct type_utils<T*>
{
	static bool IsPtrType() { return true; }

	static bool IsInGlobalHeap(const T* obj)
	{
		return Mem_DataIsInGlobalHeap(obj);
	}
};

template <class T>
struct TArray : public TArrayManaged /* +0x0 */ {
	typedef int size_type;
	typedef int difference_type;
	typedef T* pointer;
	typedef T const* const_pointer;
	typedef T& reference;
	typedef T const& const_reference;
	typedef T value_type;
	typedef T* iterator;
	typedef T const* const_iterator;
	typedef int (*CmpProc)(T const*, T const*);
	TArray(); // stddynarray.hpp:38
	TArray(int);
	TArray(int, T const&);
	TArray(const TArray<T>&);
	virtual ~TArray(); // override, stddynarray.hpp:70
	TArray<T>& operator=(const TArray<T>&); // stddynarray.hpp:95
	void Clear(); // stddynarray.hpp:120
	void Reset(); // stddynarray.hpp:134
	void Swap(TArray<T>&);
	bool IsEmpty() const; // stddynarray.hpp:174
	virtual void OnHeapSwitch(); // override, stddynarray.hpp:873
	virtual void OnHeapReset(); // override, stddynarray.hpp:881
	int Length() const; // stddynarray.hpp:184
	void SetLength(int, T const& = T()); // stddynarray.hpp:192
	void Reserve(int lengthToReserve); // stddynarray.hpp:212
	int Capacity() const; // stddynarray.hpp:223
	void Shrink();
	T const* Begin() const; // stddynarray.hpp:243
	T* Begin(); // stddynarray.hpp:263
	T const* End() const; // stddynarray.hpp:253
	T* End(); // stddynarray.hpp:273
	T const& Front() const;
	T& Front();
	T const& Back() const;
	T& Back(); // stddynarray.hpp:313
	T const& operator[](int _idx) const; // stddynarray.hpp:323
	T& operator[](int _idx); // stddynarray.hpp:333
	T const& At(int _idx) const; // stddynarray.hpp:343
	T& At(int _idx); // stddynarray.hpp:354
	int Add(T const& value = T()); // stddynarray.hpp:364
	void Add(const TArray<T>&); // stddynarray.hpp:399
	template <class Iterator> void Add(Iterator first, Iterator last);
	int AddUnique(T const& value) { return Contains(value) ? -1 : Add(value); }
	T& AddAndGet(T const& = T());
	T* Insert(T*, T const&); // stddynarray.hpp:419
	void Insert(T*, const TArray<T>&);
	void Erase(T*);
	void Erase(T* first, T* last); // stddynarray.hpp:511
	T* Data(); // stddynarray.hpp:614
	T const* Data() const;
	void InsertAtIndex(int, T const&); // stddynarray.hpp:633
	bool Remove(int);
	bool Remove(int, int);
	bool RemoveItem(T const&);
	int Idx(T const&) const;
	bool Contains(T const&) const;
	bool FindItem(T const&, int&) const;
	void SetAllocLength(int nElement); // stddynarray.hpp:734
	void SetAllocLengthAndClear(int);
	void Push(T const& value); // stddynarray.hpp:775
	T Pop(); // stddynarray.hpp:785
	static int Sort_CmpProc_LessThan(T const*, T const*);
	void Sort(int (*)(T const*, T const*));
	void Sort(int, int, int (*)(T const*, T const*));
	void QuickSort();
private:
	void QuickSort_Recurse(unsigned int, unsigned int);
	void Expand(int newCount = -1); // stddynarray.hpp:533
	static T* Allocate(int numElements); // stddynarray.hpp:547
	void MoveToNewBuffer(); // stddynarray.hpp:724
	int maxItem; /* +0x014 */
	int nItem; /* +0x018 */
	T* pData; /* +0x01C */
}; // sizeof 0x20

struct TArchive;
template <class T> TArchive& operator<<(TArchive& archive, TArray<T>& array);

template <class Array>
void ClearAndDelete(Array& array);

#endif
