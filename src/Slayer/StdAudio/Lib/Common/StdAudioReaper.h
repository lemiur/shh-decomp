#ifndef STDAUDIOREAPER_H
#define STDAUDIOREAPER_H
#include "XMLHeader.h"
#include "../../StdAudioProcess.h"
#include "../../StdAudioError.h"

namespace StdAudio { struct StdAudioEvent; }

namespace StdAudio
{
struct StdAudioReaper : public StdAudioProcess
{
	StdAudioReaper();
	virtual ~StdAudioReaper();
	virtual SA_ERROR ProcessEvents();
	virtual SA_ERROR Reap();
	virtual SA_ERROR Destroy(int idItemToDestroy);
	virtual SA_ERROR ProcessEvent(StdAudioEvent* pCurrentEvent);
	virtual bool IsSpeakerTooHungry();
	unsigned int m_nMaxReap;
};
}

#endif
