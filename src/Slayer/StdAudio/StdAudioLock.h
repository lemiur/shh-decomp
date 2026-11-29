#ifndef STDAUDIOLOCK_H
#define STDAUDIOLOCK_H

#include "Lib/Common/StdAudioObject.h"
#include "StdAudioError.h"

namespace StdAudio
{
struct StdAudioLock : public StdAudioObject
{
	StdAudioLock();
	~StdAudioLock();
	SA_ERROR Lock(int lockingProcess);
	SA_ERROR Unlock();
	int GetLocker();
protected:
	volatile int m_Locker; // volatile: audio state shared across threads
};

template <class T>
struct StdAudioSafeBase : public StdAudioLock
{
	const T& Set(const T& newValue);
	T Get();
	operator T();
protected:
	volatile T value; // volatile: audio state shared across threads
};

struct StdAudioSafeBool : public StdAudioSafeBase<bool>
{
};
}

#endif
