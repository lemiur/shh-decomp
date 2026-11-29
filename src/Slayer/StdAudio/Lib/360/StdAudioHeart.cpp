#define _WIN32_WINNT 0x0400
#include "StdAudioHeart.h"
#include "../Common/StdAudioSpeaker.h"
#include "../Common/StdAudioDebug.h"
#include "../../../StdOS/StdThreading.h"
#include "../../../Standard/StdMem_Track.h"
#include <windows.h>

namespace
{
const DWORD MS_VC_EXCEPTION = 0x406D1388;
struct THREADNAME_INFO
{
	DWORD dwType;
	LPCSTR szName;
	DWORD dwThreadID;
	DWORD dwFlags;
};
}

const char* const StdAudio::SA_HEARTBEAT_TIMER_NAME = "StdAudioHeartTimer"; // GLOBAL: SHH 0x118f36d0
StdAudio::StdAudioSafeBool StdAudio::StdAudioHeart::m_bForceThreadContinuation; // GLOBAL: SHH 0x11b7c538

















void StdAudio::SetThreadName(unsigned long dwThreadID, const char* szThreadName) // STUB: SHH 0x10c406b0
{ // The SEH metadata relocation still needs verification.


	THREADNAME_INFO info;
	info.dwType = 0x1000;
	info.szName = szThreadName;
	info.dwThreadID = dwThreadID;
	info.dwFlags = 0;
	__try
	{
		RaiseException(MS_VC_EXCEPTION, 0, sizeof(info) / sizeof(DWORD), reinterpret_cast<const ULONG_PTR*>(&info));
	}
	__except (EXCEPTION_CONTINUE_EXECUTION)
	{
	}
}

StdAudio::StdAudioHeart::StdAudioHeart() // FUNCTION: SHH 0x10c40740
{
	m_bIsDying.Set(false);
	m_bIsDead.Set(false);
	m_bForceThreadContinuation.Set(false);
	m_bIsProcess = false;
	m_bSerializeInContext = false;
	m_Thread = 0;
	m_Timer = 0;
	m_pDefaultOutput = 0;
}

StdAudio::StdAudioHeart::~StdAudioHeart() // FUNCTION: SHH 0x10c40830
{
	Stop();
	m_bIsDying.Set(true);
}

// unsigned long StdAudio::StdAudioHeartbeat(void* pData) // STUB: SHH 0x10c408c0
// The StdAudioContext lookup requires the canonical THashMulti definition.




















































































































StdAudio::SA_ERROR StdAudio::StdAudioHeart::Start() // STUB: SHH 0x10c40c20
{ // The timer-name pointer relocation still needs verification.
	m_pDefaultOutput = LockTurn<StdAudioSpeaker>(SA_DEFAULT_OUTPUT_ID);
	if (IsError(m_pDefaultOutput))
		STDAUDIO_DEBUG("Could not lock default output; heartbeat will not occur; no sounds will be heard");
	else
		m_pDefaultOutput->Unlock();

	unsigned long dResult;
	unsigned long dThreadId;
	m_Thread = new TThread(StdAudioHeartbeat, this, "StdAudio Engine", TThread::PRIORITY_HIGH,
		TThread::CREATE_THREAD_SUSPENDED, 0, &dThreadId);
	if (!m_Thread)
		return static_cast<SA_ERROR>(GetLastError());

	dResult = m_Thread->AssignThreadToCPU(CPU_Main);
	if (dResult < 0)
		return static_cast<SA_ERROR>(GetLastError());

	SECURITY_ATTRIBUTES security = {0};
	security.nLength = sizeof(security);
	security.bInheritHandle = TRUE;
	m_Timer = CreateWaitableTimerA(&security, FALSE, SA_HEARTBEAT_TIMER_NAME);
	if (!m_Timer)
		return static_cast<SA_ERROR>(GetLastError());

	LARGE_INTEGER liStart;
	liStart.QuadPart = 0;
	BOOL bResult = SetWaitableTimer(m_Timer, &liStart, 1, 0, 0, TRUE);
	if (!bResult)
		return static_cast<SA_ERROR>(GetLastError());

	dResult = m_Thread->Resume();
	if (dResult < 0)
		return static_cast<SA_ERROR>(GetLastError());

























	STDAUDIO_DEBUG("Heartbeat started");
	return SA_ERROR_OK;
}












StdAudio::SA_ERROR StdAudio::StdAudioHeart::Stop() // STUB: SHH 0x10c40e50
{ // The timer cleanup path has unresolved stack slots.
	Lock();
	m_bIsDying.Set(true);
	Unlock();
	unsigned int nDeathWatch = 0;
	enum { maxTries = 1024 };
	while (!m_bIsDead.Get() && nDeathWatch++ < maxTries)
		Sleep(1);
	if (nDeathWatch >= maxTries)
	{
		STDAUDIO_DEBUG("Death knell timeout; heartbeat thread was externally terminated");
		return SA_ERROR_OK;
	}

	if (m_Thread)
	{
		delete m_Thread;
		m_Thread = 0;
	}

	if (m_Timer)
	{
		CloseHandle(m_Timer);
		m_Timer = 0;
	}
	if (!m_bIsDying.Get())
		STDAUDIO_DEBUG("Heartbeat terminated");
	return SA_ERROR_OK;
}









StdAudio::SA_ERROR StdAudio::StdAudioHeart::FreezeHeartbeat() // FUNCTION: SHH 0x10c40fd0
{
	m_bForceThreadContinuation.Set(true);
	return SA_ERROR_OK;
}

StdAudio::SA_ERROR StdAudio::StdAudioHeart::ThawHeartbeat() // FUNCTION: SHH 0x10c40ff0
{
	m_bForceThreadContinuation.Set(false);
	return SA_ERROR_OK;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c41270 ??_GStdAudioHeart@StdAudio@@UAEPAXI@Z
