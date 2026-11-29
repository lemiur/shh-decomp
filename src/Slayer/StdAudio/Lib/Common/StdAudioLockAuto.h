#ifndef STDAUDIOLOCKAUTO_H
#define STDAUDIOLOCKAUTO_H

#include "StdAudioObject.h"

namespace StdAudio { struct StdAudioLock; }

namespace StdAudio
{
struct StdAudioLockAuto : public StdAudioObject
{
	StdAudioLockAuto(StdAudioLock& lock);
private:
	StdAudioLockAuto();
public:
	~StdAudioLockAuto();
protected:
	StdAudioLock* m_pLock;
};
}

#endif
