#include "../Common/StdAudioRest.h"
#include <windows.h>
#include "../../StdAudioFilter.h"
#include "XMLHeader.h"














// Gives up the rest of the thread's time slice, for use while waiting for a lock.
void StdAudio::StdAudioRest::Rest() // FUNCTION: SHH 0x10c7e070
{
	Sleep(0);








}
