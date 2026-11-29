#ifndef STDMEM_TRACK_H
#define STDMEM_TRACK_H

void* __Mem_Allocate(unsigned int size, unsigned int alignment, const char* pFileSource, int lineSource);
unsigned int Mem_GetAllocationSize(void* pData);
void Mem_Free(void* pData); // stdmem_track.h:352
void Mem_Verify_Ext(const char* file, int line, const char* description, int flags);
bool Mem_DataIsInGlobalHeap(const void* pData); // stdmem_track.h:516

inline void* operator new(unsigned int size)
{
	return __Mem_Allocate(size, 16, "Unknown", 0);
}
void operator delete(void* pMem);

inline void* operator new[](unsigned int size)
{
	return __Mem_Allocate(size, 16, "Unknown", 0);
}

inline void operator delete[](void* pMem)
{
	Mem_Free(pMem);
}

#endif
