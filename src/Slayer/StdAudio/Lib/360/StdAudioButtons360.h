#ifndef STDAUDIOBUTTONS360_H
#define STDAUDIOBUTTONS360_H

#include "../Common/StdAudioObject.h"
#include "../../StdAudioError.h"

namespace StdAudio
{
struct StdAudioButtons : public StdAudioObject
{
	static StdAudioButtons* Instance();
	SA_ERROR Get(unsigned long& buttonsChanged, unsigned long& buttonsPressed, unsigned long& buttonsReleased);

protected:
	StdAudioButtons();
	StdAudioButtons(const StdAudioButtons&);
	static StdAudioButtons* m_pInstance_;
};
}

#endif
