#include "XMLHeader.h"
#include "../../StdAudioLock.h"
#include <windows.h>
#include "../../StdAudioFilter.h"






















StdAudio::StdAudioLock::StdAudioLock() : m_Locker(0) // FUNCTION: SHH 0x10c7d9e0
{
}

StdAudio::StdAudioLock::~StdAudioLock() // FUNCTION: SHH 0x10c7da00
{
}

int StdAudio::StdAudioLock::GetLocker() // FUNCTION: SHH 0x10c7da20
{
	return m_Locker;
}

StdAudio::SA_ERROR StdAudio::StdAudioLock::Lock(int lockingProcess) // FUNCTION: SHH 0x10c7da30
{



	if (InterlockedCompareExchange(reinterpret_cast<volatile LONG*>(&m_Locker), lockingProcess, 0) == 0) // volatile: Windows interlocked API and PDB-recorded locker
	{
		return SA_ERROR_OK;
	}



	return SA_ERROR_CANNOT_LOCK;





}

StdAudio::SA_ERROR StdAudio::StdAudioLock::Unlock() // FUNCTION: SHH 0x10c7da60
{

	if (m_Locker != 0)
	{
		m_Locker = 0;




		return SA_ERROR_OK;
	}
	return SA_WARNING_NOT_LOCKED;

}
