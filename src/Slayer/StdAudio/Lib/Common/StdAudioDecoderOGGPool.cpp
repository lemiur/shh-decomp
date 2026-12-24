#include "StdAudioDecoderOGGPool.h"
#include "StdAudioDebug.h"
#include "../../../Standard/StdMem_Helper.h"
#include "../../../Standard/StdTrivialMemoryPool.h"
#include <string.h>
#include "../../StdAudioFilter.h"
#include "XMLHeader.h"
using namespace StdAudio;
namespace StdAudio
{
// GLOBAL: SHH 0x11b7c18c
TTrivialMemoryPool* s_pCurrentPool;
}

namespace
{
struct __declspec(align(16)) StdAudioPoolBlock
{
	unsigned int size;
};
}



// Selects the pool that the functions below allocate from; null selects none. Use of memory pools is also
// switched on for this thread while one is selected.
StdAudio::SA_ERROR StdAudioPoolSet(TTrivialMemoryPool* pCurrentPool) // FUNCTION: SHH 0x10c35430
{
	if (s_pCurrentPool && pCurrentPool != s_pCurrentPool)
		TTrivialMemoryPool::Disable();
	s_pCurrentPool = pCurrentPool;
	if (pCurrentPool)
		TTrivialMemoryPool::Enable();
	return SA_ERROR_OK;
}

// Returns an error if no memory pool is selected.
StdAudio::SA_ERROR StdAudioPoolCheck() // FUNCTION: SHH 0x10c35470
{
	if (!s_pCurrentPool)
	{	STDAUDIO_DEBUG("No current pool set");
		return SA_ERROR_OUT_OF_MEMORY;
	}
	return SA_ERROR_OK;
}
// Allocates from the selected pool. Returns null if size is 0 or none is selected; a full pool aborts the game.
void* StdAudioPoolMalloc(unsigned int size) // FUNCTION: SHH 0x10c354d0
{
	if (StdAudioPoolCheck() != SA_ERROR_OK)
		return 0;

	if (!size)
		return 0;

	void* pvMemory = s_pCurrentPool->AllocateFromPool(size + sizeof(StdAudioPoolBlock), 16);

	if (pvMemory)
	{
		static_cast<StdAudioPoolBlock*>(pvMemory)->size = size;

		return static_cast<StdAudioPoolBlock*>(pvMemory) + 1;
	}
	else
	{
		return 0;
	}
}

// Frees a block, but only if the pool supports it. The decoders' pools don't and are reset as a whole instead.
void StdAudioPoolFree(void* ptr) // FUNCTION: SHH 0x10c35520
{
	if (StdAudioPoolCheck() != SA_ERROR_OK)
		return;

	if (!ptr)
		return;

	s_pCurrentPool->FreeFromPool(static_cast<StdAudioPoolBlock*>(ptr) - 1);
}

// Copies a block into a new one of another size in the selected pool. Returns null if ptr or size is 0 or no
// pool is selected. After a copy the old block stays allocated: the decoders' pools can't free single blocks,
// and the address passed on for that is wrong too.
void* StdAudioPoolRealloc(void* ptr, unsigned int size) // FUNCTION: SHH 0x10c35550
{
	if (StdAudioPoolCheck() != SA_ERROR_OK)
		return 0;

	if (!ptr || !size)
		return 0;

	unsigned int iOriginalSize = (static_cast<StdAudioPoolBlock*>(ptr) - 1)->size;
	if (!iOriginalSize)
		return 0;

	void* pvNewMemory = StdAudioPoolMalloc(size);
	if (!pvNewMemory)
		return 0;

	MemCpy(pvNewMemory, ptr, size > iOriginalSize ? iOriginalSize : size);
	// BUG: StdAudioPoolFree also subtracts the header from its argument.
	StdAudioPoolFree(static_cast<StdAudioPoolBlock*>(ptr) - 1);
	return pvNewMemory;



}
// Allocates memory filled with zeros from the selected pool. Such a block can't be freed on its own.
void* StdAudioPoolCalloc(unsigned int numel, unsigned int elsize) // FUNCTION: SHH 0x10c355e0
{
	if (StdAudioPoolCheck() != SA_ERROR_OK)
		return 0;

	if (!numel || !elsize)
		return 0;

	unsigned int iSize = numel * elsize;

	void* pvNewMemory = StdAudioPoolMalloc(iSize + sizeof(StdAudioPoolBlock));

	if (!pvNewMemory)
		return 0;

	// BUG: the PC build adds a second header after calling StdAudioPoolMalloc.
	memset(pvNewMemory, 0, iSize + sizeof(StdAudioPoolBlock));
	static_cast<StdAudioPoolBlock*>(pvNewMemory)->size = iSize;
	return static_cast<StdAudioPoolBlock*>(pvNewMemory) + 1;

}
