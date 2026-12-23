// StdMalloc.cpp -- C entry points for the engine heap.
#include "StdMalloc.h"
#include "StdMem_Track.h"
#include "StdMem_Helper.h"
#include "StdAssert.h"
#include <exception>

void* StdMalloc(unsigned int size) // FUNCTION: SHH 0x100faa20
{
	if (!size)
		return 0;
	return new char[size];
}

void* StdMemAlign(unsigned int align, unsigned int size) // FUNCTION: SHH 0x100faa50
{
	ASSERT(0);
	return 0;
}





void* StdRealloc(void* ptr, unsigned int size) // FUNCTION: SHH 0x100faa90
{
	if (size == 0)
		return 0;

	unsigned int oldSize = Mem_GetAllocationSize(ptr);
	if (oldSize != size)
	{
		void* newPtr = new char[size];
		MemCpy(newPtr, ptr, oldSize < size ? oldSize : size);
		delete static_cast<char*>(ptr);
		return newPtr;
	}
	return ptr;
}

void* StdCalloc(unsigned int numElements, unsigned int elementSize) // FUNCTION: SHH 0x100fab20
{
	if (numElements == 0 || elementSize == 0)
		return 0;

	unsigned int size = numElements * elementSize;
	void* ptr = new char[size];
	MemSet(ptr, 0, size);
	return ptr;
}

char* StdStrDup(const char* str) // FUNCTION: SHH 0x100fab80
{
	if (!str)
		return 0;

	char* dst = new char[StrLen(str) + 1];
	StrCpy(dst, str);
	return dst;
}

void StdFree(void* ptr) // FUNCTION: SHH 0x100fabe0
{
	if (!ptr)
		return;
	delete static_cast<char*>(ptr);
}
