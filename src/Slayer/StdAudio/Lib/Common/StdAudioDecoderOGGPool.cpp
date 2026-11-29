#include "StdAudioDecoderOGGPool.h"
#include "StdAudioDebug.h"
#include "../../../Standard/StdMem_Helper.h"
#include <string.h>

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






// StdAudio::SA_ERROR StdAudioPoolSet(TTrivialMemoryPool* pCurrentPool) // STUB: SHH 0x10c35430

// Needs the Standard TTrivialMemoryPool declaration for the pool operation.








StdAudio::SA_ERROR StdAudioPoolCheck() // FUNCTION: SHH 0x10c35470
{
	if (!s_pCurrentPool)
	{	STDAUDIO_DEBUG("No current pool set");
		return SA_ERROR_OUT_OF_MEMORY;
	}
	return SA_ERROR_OK;
}

// void* StdAudioPoolMalloc(unsigned int size) // STUB: SHH 0x10c354d0
// Needs the Standard TTrivialMemoryPool declaration for the pool operation.





















// void StdAudioPoolFree(void* ptr) // STUB: SHH 0x10c35520
// Needs the Standard TTrivialMemoryPool declaration for the pool operation.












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
