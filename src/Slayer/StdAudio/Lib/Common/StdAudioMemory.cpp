#include "XMLHeader.h"
#include "StdAudioMemory.h"
#include "StdAudioRest.h"
#include "StdAudioMalloc.h"
#include "StdAudioDebug.h"
#include "../../../Standard/StdMemory.h"
#include "../../StdAudioFilter.h"
namespace StdAudio
{
namespace
{
// Inferred name for the PC audio mspace.
const int M_TRIM_THRESHOLD = -1;
// GLOBAL: SHH 0x11b7d49c
static mspace s_mspGenericAudio;
// GLOBAL: SHH 0x11b7d4b4
static StdAudioLock s_MemoryLock;
}
}
































































































































// Creates the 32 MB memory pool that all audio objects are allocated from.
void StdAudio::StdAudioMemory::Initialize() // FUNCTION: SHH 0x10c7dab0
{
	Mem_PushCategory("StdAudio generic memory pool", MEMORYGROUP_AUDIO);
	dl_mspace_mallopt(M_TRIM_THRESHOLD, 1024 * 1024 * 1024);
	s_mspGenericAudio = create_mspace(32 * 1024 * 1024, 0);
	Mem_PopCategory("StdAudio generic memory pool");































}
// Throws away everything in the audio pool and sets the pool up again in the same block of memory.
void StdAudio::StdAudioMemory::ResetHeap() // FUNCTION: SHH 0x10c7db00
{
	s_bAudioSoftHeapReset = 1;
	dl_mspace_malloc_stats(s_mspGenericAudio);
	Initialize();


}
// Prints the usage statistics of the audio memory pool.
void StdAudio::StdAudioMemory::DisplayMemoryUsage() // FUNCTION: SHH 0x10c7db30
{
	dl_mspace_malloc_stats(s_mspGenericAudio);
}
// Destroys the audio memory pool, if it was ever created.
void StdAudio::StdAudioMemory::Shutdown() // FUNCTION: SHH 0x10c7db50
{
	if (s_mspGenericAudio)
		destroy_mspace(s_mspGenericAudio);
}



// Allocates a block from the audio memory pool and waits while another thread is using the pool. The pool can't
// grow: when it is full, the program stops at a breakpoint instead of getting 0 back.
void* StdAudio::StdAudioMemory::Malloc(unsigned int size) // FUNCTION: SHH 0x10c7db70
{
	while (s_MemoryLock.Lock(reinterpret_cast<int>(&s_MemoryLock)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	void* p = dl_mspace_malloc(s_mspGenericAudio, size);
	s_MemoryLock.Unlock();
	if (!p)
	{











		STDAUDIO_DEBUG("Out of memory condition!");
		dl_mspace_malloc_stats(s_mspGenericAudio);
	}
	return p;


}
// Like Malloc(), but the block starts at a multiple of the given alignment.
void* StdAudio::StdAudioMemory::Memalign(unsigned int alignment, unsigned int size) // FUNCTION: SHH 0x10c7dc10
{
	while (s_MemoryLock.Lock(reinterpret_cast<int>(&s_MemoryLock)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	void* p = dl_mspace_memalign(s_mspGenericAudio, alignment, size);
	s_MemoryLock.Unlock();
	if (!p)
	{






		STDAUDIO_DEBUG("Out of memory condition!");
		dl_mspace_malloc_stats(s_mspGenericAudio);
	}
	return p;


}
// Returns a block to the audio memory pool. Always reports success.
StdAudio::SA_ERROR StdAudio::StdAudioMemory::Free(void* p) // FUNCTION: SHH 0x10c7dcb0
{
	while (s_MemoryLock.Lock(reinterpret_cast<int>(&s_MemoryLock)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	dl_mspace_free(s_mspGenericAudio, p);
	s_MemoryLock.Unlock();
	return SA_ERROR_OK;
}
// Returns whether the pointer lies within the audio pool's memory; it need not be the start of a block.
bool StdAudio::StdAudioMemory::IsValid(void* p) // FUNCTION: SHH 0x10c7dd00
{
	char* pBase = static_cast<char*>(StdAudioGetMemoryBase());
	unsigned int nLength = StdAudioGetMemoryLength();
	if (p >= pBase && p <= pBase + nLength)
		return true;







	STDAUDIO_DEBUG("Invalid pointer discovered");
	return false;
}
// Allocates an audio object from the audio memory pool. If that is full, the program stops at a breakpoint.
void* StdAudio::StdAudioObject::operator new(unsigned int size) // FUNCTION: SHH 0x10c7dd70
{
	while (s_MemoryLock.Lock(reinterpret_cast<int>(&s_MemoryLock)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	void* p = dl_mspace_malloc(s_mspGenericAudio, size);
	s_MemoryLock.Unlock();
	if (!p)
	{






		STDAUDIO_DEBUG("Out of memory condition!");
		dl_mspace_malloc_stats(s_mspGenericAudio);
	}
	return p;

}
// The form of new that takes a file and line: allocates from the audio pool and ignores both.
void* StdAudio::StdAudioObject::operator new(unsigned int size, const char* file, int line) // FUNCTION: SHH 0x10c7de10
{
	while (s_MemoryLock.Lock(reinterpret_cast<int>(&s_MemoryLock)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	void* p = dl_mspace_malloc(s_mspGenericAudio, size);
	s_MemoryLock.Unlock();
	if (!p)
	{






		STDAUDIO_DEBUG("Out of memory condition!");
		dl_mspace_malloc_stats(s_mspGenericAudio);
	}
	return p;

}
// Returns the object's memory to the audio memory pool.
void StdAudio::StdAudioObject::operator delete(void* p) // FUNCTION: SHH 0x10c7deb0
{
	while (s_MemoryLock.Lock(reinterpret_cast<int>(&s_MemoryLock)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	dl_mspace_free(s_mspGenericAudio, p);
	s_MemoryLock.Unlock();





}
// Counterpart of the new operator with file and line; both are ignored.
void StdAudio::StdAudioObject::operator delete(void* p, const char* file, int line) // FUNCTION: SHH 0x10c7def0
{
	while (s_MemoryLock.Lock(reinterpret_cast<int>(&s_MemoryLock)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	dl_mspace_free(s_mspGenericAudio, p);
	s_MemoryLock.Unlock();






}
