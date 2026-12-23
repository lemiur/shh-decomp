#include "XMLHeader.h"
#include "../Common/StdAudioMemory.h"
#include <string.h>
#include "../../StdAudioFilter.h"




















void* StdAudio::StdAudioMemory::Memset(void* s, int c, unsigned int n) // FUNCTION: SHH 0x10c7e050
{
	return memset(s, c, n);
}
