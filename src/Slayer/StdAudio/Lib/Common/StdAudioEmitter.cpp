#include "XMLHeader.h"
#include "StdAudioEmitter.h"
#include "../../StdAudioFilter.h"














// Leaves it to the base process, which creates no buffers: a sound source has no input to store.
StdAudio::SA_ERROR StdAudio::StdAudioEmitter::CreatePatches() // FUNCTION: SHH 0x10c387d0
{
	return StdAudioProcess::CreatePatches();
}

// Creates only an output plug, because a sound source has no input.
StdAudio::SA_ERROR StdAudio::StdAudioEmitter::CreatePlugs() // FUNCTION: SHH 0x10c387f0
{
	return StdAudioPipe::CreateOutputPlug();
}
