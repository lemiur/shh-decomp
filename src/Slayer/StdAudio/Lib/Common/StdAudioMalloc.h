#ifndef STDAUDIOMALLOC_H
#define STDAUDIOMALLOC_H

#include <stddef.h>

extern "C" {

extern int s_bAudioSoftHeapReset;
void* StdAudioGetMemoryBase();
size_t StdAudioGetMemoryLength();

typedef void* mspace;
mspace create_mspace(size_t capacity, int locked);
size_t destroy_mspace(mspace space);
int dl_mspace_mallopt(int parameter, int value);
void dl_mspace_malloc_stats(mspace space);
void* dl_mspace_malloc(mspace space, size_t size);
void* dl_mspace_memalign(mspace space, size_t alignment, size_t size);
void dl_mspace_free(mspace space, void* p);

}

#endif
