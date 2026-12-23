#include "XMLHeader.h"
#include "../../StdAudioLock.h"
#include <windows.h>
#include "../../StdAudioFilter.h"





















// Starts unlocked.
StdAudio::StdAudioLock::StdAudioLock() : m_Locker(0) // FUNCTION: SHH 0x10c7d9e0
{
}
// Nothing to release; a lock that is still held is not reported.
StdAudio::StdAudioLock::~StdAudioLock() // FUNCTION: SHH 0x10c7da00
{
}
// Returns the ID of whoever holds the lock, or 0 if it is free.
int StdAudio::StdAudioLock::GetLocker() // FUNCTION: SHH 0x10c7da20
{
	return m_Locker;
}
// Takes the lock if it is free. Doesn't wait: returns an error if it is held, even by the same process.
StdAudio::SA_ERROR StdAudio::StdAudioLock::Lock(int lockingProcess) // FUNCTION: SHH 0x10c7da30
{



	if (InterlockedCompareExchange(reinterpret_cast<volatile LONG*>(&m_Locker), lockingProcess, 0) == 0) // volatile: Windows interlocked API and PDB-recorded locker
	{
		return SA_ERROR_OK;
	}



	return SA_ERROR_CANNOT_LOCK;





}
// Frees the lock, no matter who holds it. Returns a warning code if it was not locked.
StdAudio::SA_ERROR StdAudio::StdAudioLock::Unlock() // FUNCTION: SHH 0x10c7da60
{

	if (m_Locker != 0)
	{
		m_Locker = 0;




		return SA_ERROR_OK;
	}
	return SA_WARNING_NOT_LOCKED;

}
