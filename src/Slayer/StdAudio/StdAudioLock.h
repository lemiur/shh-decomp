#ifndef STDAUDIOLOCK_H
#define STDAUDIOLOCK_H

#include "Lib/Common/StdAudioObject.h"
#include "Lib/Common/StdAudioRest.h"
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
	operator T() { return Get(); }
protected:
	volatile T value; // volatile: audio state shared across threads
};

template <class T>
inline const T& StdAudioSafeBase<T>::Set(const T& newValue)
{
	while (IsError(Lock(reinterpret_cast<int>(this))))
		StdAudioRest::Rest();
	value = newValue;
	Unlock();
	return newValue;
}

template <class T>
inline T StdAudioSafeBase<T>::Get()
{
	while (IsError(Lock(reinterpret_cast<int>(this))))
		StdAudioRest::Rest();
	T result = value;
	Unlock();
	return result;
}

struct StdAudioSafeBool : public StdAudioSafeBase<bool>
{
};
}

#endif
