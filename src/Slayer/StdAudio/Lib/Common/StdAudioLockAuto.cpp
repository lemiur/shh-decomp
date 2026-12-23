#include "XMLHeader.h"
#include "StdAudioLockAuto.h"
#include "../../StdAudioLock.h"
#include "StdAudioRest.h"
#include "StdAudioDebug.h"
#include "../../StdAudioFilter.h"












StdAudio::StdAudioLockAuto::StdAudioLockAuto(StdAudio::StdAudioLock& lock)
	: m_pLock(&lock) // FUNCTION: SHH 0x10c48590
{


	SA_ERROR error;
	while ((error = m_pLock->Lock(reinterpret_cast<int>(m_pLock))) == SA_ERROR_CANNOT_LOCK)
	{
		StdAudioRest::Rest();
	}
	if (IsError(error))
		STDAUDIO_DEBUG("Auto-lock failed");
}

StdAudio::StdAudioLockAuto::~StdAudioLockAuto() // FUNCTION: SHH 0x10c48650
{
	if (m_pLock)
	{
		m_pLock->Unlock();
	}
}
