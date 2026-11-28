#ifndef STDDYNARRAY_HPP
#define STDDYNARRAY_HPP

#include "StdContainerManager.h"

// The home of TArrayManaged is not recorded (no method has a body in the PDB); it is kept with TArray.
struct TArrayManaged : public TStdContainerManaged /* +0x0 */ {
	TArrayManaged();
	virtual ~TArrayManaged(); // override
protected:
	int maxItem_GlobalHeap; /* +0x008 */
	int nItem_GlobalHeap; /* +0x00C */
	void* pData_GlobalHeap; /* +0x010 */
}; // sizeof 0x14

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
	TArray(const TArray<T>&);
	TArray(int, T const&);
	TArray(int);
	TArray(); // stddynarray.hpp:38
	virtual ~TArray(); // override, stddynarray.hpp:70
	TArray<T>& operator=(const TArray<T>&);
	void Clear();
	void Reset();
	void Swap(TArray<T>&);
	bool IsEmpty() const;
	virtual void OnHeapSwitch(); // override, stddynarray.hpp:873
	virtual void OnHeapReset(); // override, stddynarray.hpp:881
	int Length() const; // stddynarray.hpp:184
	void SetLength(int, T const&);
	void Reserve(int);
	int Capacity() const;
	void Shrink();
	T* Begin(); // stddynarray.hpp:263
	T const* Begin() const;
	T* End(); // stddynarray.hpp:273
	T const* End() const;
	T& Front();
	T const& Front() const;
	T& Back();
	T const& Back() const;
	T& operator[](int _idx); // stddynarray.hpp:333
	T const& operator[](int) const;
	T& At(int _idx); // stddynarray.hpp:354
	T const& At(int) const;
	void Add(const TArray<T>&);
	int Add(T const& value); // stddynarray.hpp:364
	int AddUnique(T const&);
	T& AddAndGet(T const&);
	void Insert(T*, const TArray<T>&);
	T* Insert(T*, T const&);
	void Erase(T* first, T* last); // stddynarray.hpp:511
	void Erase(T*);
	T const* Data() const;
	T* Data();
	void InsertAtIndex(int, T const&);
	bool Remove(int, int);
	bool Remove(int);
	bool RemoveItem(T const&);
	int Idx(T const&) const;
	bool Contains(T const&) const;
	bool FindItem(T const&, int&) const;
	void SetAllocLength(int nElement); // stddynarray.hpp:734
	void SetAllocLengthAndClear(int);
	void Push(T const&);
	T Pop();
	static int Sort_CmpProc_LessThan(T const*, T const*);
	void Sort(int, int, int (*)(T const*, T const*));
	void Sort(int (*)(T const*, T const*));
	void QuickSort();
private:
	void QuickSort_Recurse(unsigned int, unsigned int);
	void Expand(int newCount); // stddynarray.hpp:533
	static T* Allocate(int numElements); // stddynarray.hpp:547
	void MoveToNewBuffer(); // stddynarray.hpp:724
	int maxItem; /* +0x014 */
	int nItem; /* +0x018 */
	T* pData; /* +0x01C */
}; // sizeof 0x20

#endif
