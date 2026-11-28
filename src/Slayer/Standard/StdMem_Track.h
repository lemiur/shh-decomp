#ifndef STDMEM_TRACK_H
#define STDMEM_TRACK_H

void* __Mem_Allocate(unsigned int size, unsigned int alignment, const char* pFileSource, int lineSource);

inline void* operator new(unsigned int size)
{
	return __Mem_Allocate(size, 16, "Unknown", 0);
}
void operator delete(void* pMem);

#endif
