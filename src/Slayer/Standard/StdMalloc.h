// StdMalloc.h -- the engine's heap entry points (StdMalloc.cpp).
// guess: the header's name; the PDB records no inline code in it. The functions have C linkage (undecorated
// _StdMalloc in the PC map) although StdMalloc.cpp is C++.
#ifndef STDMALLOC_H
#define STDMALLOC_H

#ifdef __cplusplus
extern "C" {
#endif

void* StdMalloc(unsigned int size);
void* StdMemAlign(unsigned int align, unsigned int size);
void* StdRealloc(void* ptr, unsigned int size);
void* StdCalloc(unsigned int numElements, unsigned int elementSize);
char* StdStrDup(const char* str);
void StdFree(void* ptr);

#ifdef __cplusplus
}
#endif

#endif
