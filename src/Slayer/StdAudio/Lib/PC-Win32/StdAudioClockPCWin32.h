#ifndef STDAUDIOCLOCKPCWIN32_H
#define STDAUDIOCLOCKPCWIN32_H

#include "../Common/StdAudioObject.h"

namespace StdAudio
{
struct StdAudioClock : public StdAudioObject
{
	StdAudioClock();
	~StdAudioClock();
	virtual double Get();

	double m_fTicksPerMicrosecond;
};
}

#endif
