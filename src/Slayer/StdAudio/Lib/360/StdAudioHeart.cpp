#define _WIN32_WINNT 0x0400
#include "StdAudioHeart.h"
#include "../Common/StdAudioSpeaker.h"
#include "../Common/StdAudioDebug.h"
#include "../../../StdOS/StdThreading.h"
#include "../../../Standard/StdMem_Track.h"
#include <windows.h>
#include "../../StdAudioFilter.h"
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
#include "XMLHeader.h"
const char* StdAudio::SA_HEARTBEAT_TIMER_NAME = "StdAudioHeartTimer"; // GLOBAL: SHH 0x118f36d0
StdAudio::StdAudioSafeBool StdAudio::StdAudioHeart::m_bForceThreadContinuation; // GLOBAL: SHH 0x11b7c538
#include "StdAudioContext.h"
#include "../Common/StdAudioReaper.h"
#include "../PC-Win32/StdAudioClockPCWin32.h"
#include "../../../Standard/StdCriticalSection.h"
#include "../../../Standard/StdTimer.h"











// Gives a thread a name that a debugger can show, by raising the exception that Visual C++ expects for this.
void StdAudio::SetThreadName(unsigned long dwThreadID, const char* szThreadName) // FUNCTION: SHH 0x10c406b0
{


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
// Starts without a thread, a timer or an output; Start() sets them up.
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
// Stops the audio thread before the object goes away.
StdAudio::StdAudioHeart::~StdAudioHeart() // FUNCTION: SHH 0x10c40830
{
	Stop();
	m_bIsDying.Set(true);
}
// The audio thread: updates the context until the output is filled, then destroys the items that are due.
unsigned long StdAudio::StdAudioHeartbeat(void* pData) // FUNCTION: SHH 0x10c408c0
{
	StdAudioHeart* pHeart = reinterpret_cast<StdAudioHeart*>(pData);
	unsigned int nPumpsSoFar = 0;
	Threading_GetCurrentThreadIndex();

	HANDLE m_Timer = OpenWaitableTimerA(TIMER_ALL_ACCESS, FALSE, SA_HEARTBEAT_TIMER_NAME);
	StdAudioClock clock;
	float fLastTime;
	float fCurrentTime;
	float fActualTime;
	float fReapTime;

	while (!pHeart->m_bIsDying.Get())
	{
		TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_HEAPSWITCH_AUDIO));
		fLastTime = static_cast<float>(clock.Get());
		TTimerManager::Update(-1);























		TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_AUDIO);
		TTimerManager::PushTimer(__FILE__, __LINE__, "StdAudioMasterHeartbeat");
		if (pHeart->m_pContext)
			pHeart->m_pContext->ResetCounters();

		if (pHeart->m_pContext)
			pHeart->m_pContext->Heartbeat();

		nPumpsSoFar = 0;
		while (pHeart->m_pContext
			&& !pHeart->m_bIsDying.Get()
			&& !StdAudioHeart::m_bForceThreadContinuation.Get()
			&& nPumpsSoFar++ < 100
			&& pHeart->m_pDefaultOutput->GetHunger() < 111)
		{
			if (pHeart->m_pContext)
				pHeart->m_pContext->Heartbeat();
		}



		TTimerManager::PopTimer(__FILE__, __LINE__);
		TTimerManager::PushTimer(__FILE__, __LINE__, "StdAudioReaper");
		fReapTime = static_cast<float>(clock.Get());

		if (!pHeart->m_bIsDying.Get() && pHeart->m_pContext && pHeart->m_pContext->m_pReaper)
		{
			pHeart->m_pContext->m_pReaper->Reap();
		}




		TTimerManager::PopTimer(__FILE__, __LINE__);
		TTimerManager::PopGroup(TIMERCAT_AUDIO);
		fCurrentTime = static_cast<float>(clock.Get());
		fActualTime = fCurrentTime - fLastTime;

		fLastTime = static_cast<float>(clock.Get());
		Sleep(1);
		fCurrentTime = static_cast<float>(clock.Get());
		fActualTime = fCurrentTime - fLastTime;


















		if (fActualTime > 500000.0)
		{
			STDAUDIO_DEBUG(*TString("Overslept!  Actual wait = %f us", fActualTime));
		}
	}

	pHeart->m_bIsDead.Set(true);
	return 0;
}





// Creates the audio thread and a timer, and lets the thread run. Returns the system error code if the timer
// can't be created or started. A thread that can't be created only asserts. Errors when assigning the thread to
// its CPU or resuming it are never noticed.
StdAudio::SA_ERROR StdAudio::StdAudioHeart::Start() // FUNCTION: SHH 0x10c40c20
{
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










// Asks the audio thread to end and waits for it. After 1024 short waits it gives up and leaves the thread
// object and the timer as they are; that also happens if the thread was never started. Always returns OK.
StdAudio::SA_ERROR StdAudio::StdAudioHeart::Stop() // FUNCTION: SHH 0x10c40e50
{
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








// Limits the audio thread to one update per pass, instead of as many as it takes to fill the output buffers.
StdAudio::SA_ERROR StdAudio::StdAudioHeart::FreezeHeartbeat() // FUNCTION: SHH 0x10c40fd0
{
	m_bForceThreadContinuation.Set(true);
	return SA_ERROR_OK;
}
// Lets the audio thread fill the output buffers again after FreezeHeartbeat().
StdAudio::SA_ERROR StdAudio::StdAudioHeart::ThawHeartbeat() // FUNCTION: SHH 0x10c40ff0
{
	m_bForceThreadContinuation.Set(false);
	return SA_ERROR_OK;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c41270 ??_GStdAudioHeart@StdAudio@@UAEPAXI@Z
