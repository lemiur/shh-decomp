// StdMalloc.cpp -- C entry points for the engine heap.
#include "StdMalloc.h"
#include "StdMem_Track.h"
#include "StdMem_Helper.h"
#include "StdAssert.h"
#include <exception>
// Allocates memory from the engine's heap. Returns null for a size of 0.
void* StdMalloc(unsigned int size) // FUNCTION: SHH 0x100faa20
{
	if (!size)
		return 0;
	return new char[size];
}
// Not supported: asserts and returns null.
void* StdMemAlign(unsigned int align, unsigned int size) // FUNCTION: SHH 0x100faa50
{
	ASSERT(0);
	return 0;
}



// Moves the data to a new block of the given size and keeps as much of it as fits. A size of 0 returns null
// without freeing the old block.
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
// Allocates memory for an array and fills it with zeros. Returns null when either number is 0.
void* StdCalloc(unsigned int numElements, unsigned int elementSize) // FUNCTION: SHH 0x100fab20
{
	if (numElements == 0 || elementSize == 0)
		return 0;

	unsigned int size = numElements * elementSize;
	void* ptr = new char[size];
	MemSet(ptr, 0, size);
	return ptr;
}
// Returns a copy of a string, to be freed with StdFree(), or null for a null pointer.
char* StdStrDup(const char* str) // FUNCTION: SHH 0x100fab80
{
	if (!str)
		return 0;

	char* dst = new char[StrLen(str) + 1];
	StrCpy(dst, str);
	return dst;
}
// Frees memory from the functions above; a null pointer is ignored.
void StdFree(void* ptr) // FUNCTION: SHH 0x100fabe0
{
	if (!ptr)
		return;
	delete static_cast<char*>(ptr);
}
