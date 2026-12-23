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





StdAudio::SA_ERROR StdAudioPoolSet(TTrivialMemoryPool* pCurrentPool) // FUNCTION: SHH 0x10c35430
{
	if (s_pCurrentPool && pCurrentPool != s_pCurrentPool)
		TTrivialMemoryPool::Disable();
	s_pCurrentPool = pCurrentPool;
	if (pCurrentPool)
		TTrivialMemoryPool::Enable();
	return SA_ERROR_OK;
}


StdAudio::SA_ERROR StdAudioPoolCheck() // FUNCTION: SHH 0x10c35470
{
	if (!s_pCurrentPool)
	{	STDAUDIO_DEBUG("No current pool set");
		return SA_ERROR_OUT_OF_MEMORY;
	}
	return SA_ERROR_OK;
}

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


void StdAudioPoolFree(void* ptr) // FUNCTION: SHH 0x10c35520
{
	if (StdAudioPoolCheck() != SA_ERROR_OK)
		return;

	if (!ptr)
		return;

	s_pCurrentPool->FreeFromPool(static_cast<StdAudioPoolBlock*>(ptr) - 1);
}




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
