#ifndef STDAUDIOMEMORY_H
#define STDAUDIOMEMORY_H

#include "../../StdAudioItem.h"
#include "../../StdAudioError.h"
#include "../../StdAudioLock.h"

namespace StdAudio
{
struct StdAudioMemory : public StdAudioItem
{
	static void Initialize();
	static void Shutdown();
	static void ResetHeap();
	static void* Malloc(unsigned int size);
	static void* Memalign(unsigned int alignment, unsigned int size);
	static SA_ERROR Free(void* p);
	static void* Memset(void* s, int c, unsigned int n);
	static void DisplayMemoryUsage();
	static bool IsValid(void* p);
	StdAudioLock m_lMemory;
};
}

#endif
