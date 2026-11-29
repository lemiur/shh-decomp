#ifndef STDAUDIOMALLOC_H
#define STDAUDIOMALLOC_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

extern int s_bAudioSoftHeapReset;
void* StdAudioGetMemoryBase();
size_t StdAudioGetMemoryLength();

typedef void* mspace;
mspace create_mspace(size_t capacity, int locked);
mspace create_dl_mspace_with_base(void* base, size_t capacity, int locked);
size_t destroy_mspace(mspace space);
int dl_mspace_mallopt(int parameter, int value);
void dl_mspace_malloc_stats(mspace space);
void* dl_mspace_malloc(mspace space, size_t size);
void* dl_mspace_memalign(mspace space, size_t alignment, size_t size);
void dl_mspace_free(mspace space, void* p);
void* dl_mspace_calloc(mspace space, size_t count, size_t size);
void* dl_mspace_realloc(mspace space, void* p, size_t size);
void** dl_mspace_independent_calloc(mspace space, size_t count, size_t size, void** chunks);
void** dl_mspace_independent_comalloc(mspace space, size_t count, size_t* sizes, void** chunks);
int dl_mspace_trim(mspace space, size_t pad);
size_t dl_mspace_footprint(mspace space);
size_t dl_mspace_max_footprint(mspace space);

#ifdef __cplusplus
}
#endif

#endif
