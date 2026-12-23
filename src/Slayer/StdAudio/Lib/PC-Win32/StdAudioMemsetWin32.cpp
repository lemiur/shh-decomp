#include "XMLHeader.h"
#include "../Common/StdAudioMemory.h"
#include <string.h>
#include "../../StdAudioFilter.h"



















// Fills n bytes with the value c and returns s, exactly like the standard memset().
void* StdAudio::StdAudioMemory::Memset(void* s, int c, unsigned int n) // FUNCTION: SHH 0x10c7e050
{
	return memset(s, c, n);
}
