#include "XMLHeader.h"
#include "StdAudioEmitter.h"
#include "../../StdAudioFilter.h"















StdAudio::SA_ERROR StdAudio::StdAudioEmitter::CreatePatches() // FUNCTION: SHH 0x10c387d0
{
	return StdAudioProcess::CreatePatches();
}


StdAudio::SA_ERROR StdAudio::StdAudioEmitter::CreatePlugs() // FUNCTION: SHH 0x10c387f0
{
	return StdAudioPipe::CreateOutputPlug();
}
