#ifndef STDAUDIOERRORDESCRIPTION_H
#define STDAUDIOERRORDESCRIPTION_H

#include "StdAudioObject.h"
#include "../../StdAudioError.h"

namespace StdAudio { struct StdAudioString; }

namespace StdAudio
{
struct StdAudioError : public StdAudioObject
{
	static StdAudioError* Instance();
	SA_ERROR Describe(const SA_ERROR, StdAudioString&, StdAudioString&);
protected:
	StdAudioError();
	static StdAudioError* m_pInstance_;
};
}

#endif
