#ifndef STDAUDIOEMITTER_H
#define STDAUDIOEMITTER_H

#include "StdAudioPipe.h"
#include "../../StdAudioError.h"

namespace StdAudio
{
struct StdAudioEmitter : public StdAudioPipe
{
	virtual SA_ERROR CreatePatches();
	virtual SA_ERROR CreatePlugs();
};
}

#endif
