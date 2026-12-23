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

































































































































void StdAudio::StdAudioMemory::Initialize() // FUNCTION: SHH 0x10c7dab0
{
	Mem_PushCategory("StdAudio generic memory pool", MEMORYGROUP_AUDIO);
	dl_mspace_mallopt(M_TRIM_THRESHOLD, 1024 * 1024 * 1024);
	s_mspGenericAudio = create_mspace(32 * 1024 * 1024, 0);
	Mem_PopCategory("StdAudio generic memory pool");































}

void StdAudio::StdAudioMemory::ResetHeap() // FUNCTION: SHH 0x10c7db00
{
	s_bAudioSoftHeapReset = 1;
	dl_mspace_malloc_stats(s_mspGenericAudio);
	Initialize();


}

void StdAudio::StdAudioMemory::DisplayMemoryUsage() // FUNCTION: SHH 0x10c7db30
{
	dl_mspace_malloc_stats(s_mspGenericAudio);
}

void StdAudio::StdAudioMemory::Shutdown() // FUNCTION: SHH 0x10c7db50
{
	if (s_mspGenericAudio)
		destroy_mspace(s_mspGenericAudio);
}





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

StdAudio::SA_ERROR StdAudio::StdAudioMemory::Free(void* p) // FUNCTION: SHH 0x10c7dcb0
{
	while (s_MemoryLock.Lock(reinterpret_cast<int>(&s_MemoryLock)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	dl_mspace_free(s_mspGenericAudio, p);
	s_MemoryLock.Unlock();
	return SA_ERROR_OK;
}

bool StdAudio::StdAudioMemory::IsValid(void* p) // FUNCTION: SHH 0x10c7dd00
{
	char* pBase = static_cast<char*>(StdAudioGetMemoryBase());
	unsigned int nLength = StdAudioGetMemoryLength();
	if (p >= pBase && p <= pBase + nLength)
		return true;







	STDAUDIO_DEBUG("Invalid pointer discovered");
	return false;
}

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

void StdAudio::StdAudioObject::operator delete(void* p) // FUNCTION: SHH 0x10c7deb0
{
	while (s_MemoryLock.Lock(reinterpret_cast<int>(&s_MemoryLock)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	dl_mspace_free(s_mspGenericAudio, p);
	s_MemoryLock.Unlock();





}

void StdAudio::StdAudioObject::operator delete(void* p, const char* file, int line) // FUNCTION: SHH 0x10c7def0
{
	while (s_MemoryLock.Lock(reinterpret_cast<int>(&s_MemoryLock)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	dl_mspace_free(s_mspGenericAudio, p);
	s_MemoryLock.Unlock();






}
