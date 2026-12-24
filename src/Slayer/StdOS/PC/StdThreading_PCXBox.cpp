#include <windows.h>
#include "../StdThreading.h"
#include "../../Standard/StdAssert.h"
#include "../../Standard/StdThreadMgr.h"
#include "../../Standard/StdSimple.h"
// Record that tells the Visual C++ debugger the name of a thread.
struct tagTHREADNAME_INFO
{
	DWORD dwType;
	const char* szName;
	DWORD dwThreadID;
	DWORD dwFlags;
};

// GLOBAL: SHH 0x11b7bd50
unsigned long s_threadInfoKey;

















// Creates an empty thread object; no thread runs until Create() is called.
TThread::TThread() // FUNCTION: SHH 0x10c16740
	: m_thread(0), m_threadId(0), m_proc(0), m_pData(0), m_pName(0), m_bThreadHasExited(false)
{

}

// Describes a thread that is already running, such as the main thread. It has no handle, so it cannot be
// suspended or given a priority.
TThread::TThread(const char* pName, unsigned long threadId) // FUNCTION: SHH 0x10c16790
	: m_thread(0), m_threadId(threadId), m_proc(0), m_pData(0), m_pName(pName), m_bThreadHasExited(false)
{

}

// Takes a thread that is still running off the thread manager's list, and ends it by force if this object has a
// handle to it. The handle itself is never closed.
TThread::~TThread() // FUNCTION: SHH 0x10c167e0
{
	if (!m_bThreadHasExited)
	{
		TThreadManager::Remove(this);
		if (m_thread)
			TerminateThread(m_thread, 0);
		else
			CloseHandle(m_thread); // The retail destructor closes the null handle in this branch.
	}














}










// Creates the thread straight away; see Create() for the parameters.
TThread::TThread(unsigned long (*pThreadProc)(void*), void* pData, const char* pName, TThread::ThreadPriority priority, unsigned long createFlags, unsigned int stackSize, unsigned long* pThreadIdentifierVar) // FUNCTION: SHH 0x10c16830
	: m_thread(0), m_threadId(0), m_proc(0), m_pData(0), m_pName(0), m_bThreadHasExited(false)
{
	Create(pThreadProc, pData, pName, priority, createFlags, stackSize, pThreadIdentifierVar);
}

// Starts a thread that runs pThreadProc(pData), optionally suspended; its id goes to pThreadIdentifierVar.
void TThread::Create(unsigned long (*pThreadProc)(void*), void* pData, const char* pName, TThread::ThreadPriority priority, unsigned long createFlags, unsigned int stackSize, unsigned long* pThreadIdentifierVar) // FUNCTION: SHH 0x10c168a0
{
	ASSERT(pThreadProc != NULL);
	m_proc = pThreadProc;
	m_pData = pData;
	m_pName = pName;


































	m_thread = CreateThread(NULL, stackSize, reinterpret_cast<LPTHREAD_START_ROUTINE>(ThreadLauncher), this,
		(createFlags & CREATE_THREAD_SUSPENDED) ? CREATE_SUSPENDED : 0, &m_threadId);
	if (!m_thread)
	{

		ASSERTMSG(0, "Unable to create thread.");
	}
	else
	{
		if (pThreadIdentifierVar)
			*pThreadIdentifierVar = m_threadId;
		if (priority != PRIORITY_NORMAL)
			ChangePriority(priority);
	}













}


// Lets a suspended thread continue. Returns its previous suspend count, or -1 if there is no thread.
int TThread::Resume() // FUNCTION: SHH 0x10c169e0
{
	if (m_thread)
		return ResumeThread(m_thread);

	return -1;
}


// Pauses the thread until Resume() is called. Returns its previous suspend count, or -1 if there is no thread.
int TThread::Suspend() // FUNCTION: SHH 0x10c16a10
{
	if (m_thread)
		return SuspendThread(m_thread);

	return -1;
}

// Ends the calling thread, not necessarily the one this object describes, using the exit code of this object's
// thread. Does nothing without a thread handle.
void TThread::Exit() // FUNCTION: SHH 0x10c16a40
{
	if (m_thread)
	{
		unsigned long exitCode;

		if (GetExitCodeThread(m_thread, &exitCode))
			ExitThread(exitCode);
	}


}

// Sets the thread's priority, mapping the engine's seven levels to the Windows ones. The highest level is
// time-critical and the lowest only runs when the system is idle.
void TThread::ChangePriority(TThread::ThreadPriority priority) // FUNCTION: SHH 0x10c16a80
{
	if (m_thread)
	{
		int platformPriority;
		switch (priority)
		{
		case PRIORITY_HIGHEST:
			platformPriority = THREAD_PRIORITY_TIME_CRITICAL;
			break;
		case PRIORITY_VERY_HIGH:
			platformPriority = THREAD_PRIORITY_HIGHEST;
			break;
		case PRIORITY_HIGH:
			platformPriority = THREAD_PRIORITY_ABOVE_NORMAL;
			break;
		case PRIORITY_NORMAL:
			platformPriority = THREAD_PRIORITY_NORMAL;
			break;
		case PRIORITY_LOW:
			platformPriority = THREAD_PRIORITY_BELOW_NORMAL;
			break;
		case PRIORITY_VERY_LOW:
			platformPriority = THREAD_PRIORITY_LOWEST;
			break;
		case PRIORITY_LOWEST:
			platformPriority = THREAD_PRIORITY_IDLE;
			break;
		}

		SetThreadPriority(m_thread, platformPriority);
	}
}


// Does nothing on PC and returns 0; Windows decides which processor runs the thread.
int TThread::AssignThreadToCPU(CPUAssignment indexCPU) // FUNCTION: SHH 0x10c16b20
{













	return 0;
}

// Waits until the thread ends or the time runs out; pass -1 to wait without a limit. Returns false only on a
// timeout.
bool TThread::WaitForThread(unsigned int milliseconds) // FUNCTION: SHH 0x10c16b30
{
	return WaitForSingleObject(m_thread, milliseconds == static_cast<unsigned int>(-1) ? INFINITE : milliseconds) != WAIT_TIMEOUT;
}


// Posts a Windows message to the thread's message queue. Returns false if the thread has no handle or the
// message could not be posted.
bool TThread::PostMessageToThread(unsigned int message, unsigned int wParam, unsigned long lParam) // FUNCTION: SHH 0x10c16b70
{
	ASSERTMSG(m_threadId != 0, "Someone is trying to call TThread::PostThreadMessage() for a thread that has not yet been created.");
	BOOL posted = FALSE;
	if (m_thread)
		posted = PostThreadMessage(m_threadId, message, wParam, lParam);
	return posted != FALSE;
}











// Returns the name given at creation, or null if the thread has none.
const char* TThread::GetName() // FUNCTION: SHH 0x10c16c50
{
	return m_pName;
}

// Entry point of every engine thread: names the thread for the debugger, registers it with the thread manager
// and runs its procedure. Afterwards it unregisters the thread and ends it.
unsigned long ThreadLauncher(void* pData) // FUNCTION: SHH 0x10c16c70
{
	TThread* pThread = static_cast<TThread*>(pData);


	if (pThread->m_pName)
		TThreadManager::SetThreadName(pThread->m_threadId, pThread->m_pName);
	else
		TThreadManager::SetThreadName(pThread->m_threadId, "TThread");





	TThreadManager::Add(pThread);
	unsigned long result = pThread->m_proc(pThread->m_pData);
	pThread->m_bThreadHasExited = true;

	TThreadManager::Remove(pThread);

	ExitThread(result);





}



// Creates an event that threads can wait for. With keepAlive the event stays signalled until Reset(); without
// it, each signal releases a single waiting thread.
TSynchronizationEvent::TSynchronizationEvent(bool initialState, bool keepAlive) // FUNCTION: SHH 0x10c16d00
	: m_event(0)
{
	m_event = CreateEvent(NULL, keepAlive, initialState, NULL);
}

// Closes the event handle.
TSynchronizationEvent::~TSynchronizationEvent() // FUNCTION: SHH 0x10c16d40
{
	if (m_event)
		CloseHandle(m_event);
}




// Clears the event, so that threads waiting for it block again.
void TSynchronizationEvent::Reset() // FUNCTION: SHH 0x10c16d60
{
	ResetEvent(m_event);
}


// Signals the event, which releases the threads waiting for it, or just one of them if keepAlive was off.
void TSynchronizationEvent::Set() // FUNCTION: SHH 0x10c16d80
{
	SetEvent(m_event);
}


// Waits up to the given time and returns true if the event has still not been signalled.
bool TSynchronizationEvent::IsWaiting(unsigned int milliseconds) // FUNCTION: SHH 0x10c16da0
{
	return WaitForSingleObject(m_event, milliseconds) == WAIT_TIMEOUT;
}


// Blocks the calling thread until the event is signalled.
void TSynchronizationEvent::WaitDone() // FUNCTION: SHH 0x10c16dd0
{
	WaitForSingleObject(m_event, INFINITE);
}

// Waits up to the given time for the event; returns the Windows wait result, 0 if it was signalled.
unsigned int TSynchronizationEvent::WaitDone(unsigned int milliseconds) // FUNCTION: SHH 0x10c16df0
{
	return WaitForSingleObject(m_event, milliseconds);
}







// Adds an event to the set that Wait() waits for. There is room for 15 events.
void TWaitForMultipleObjects::AddWaitObject(const TSynchronizationEvent& event) // FUNCTION: SHH 0x10c16e10
{
	ASSERT(m_numObjs < MAX_EVENT_HANDLES-1);
	m_eventHandles[m_numObjs] = event.m_event;
	++m_numObjs;
}
// Blocks until any one of the added events is signalled and returns its index, or -1 on an error.
int TWaitForMultipleObjects::Wait() // FUNCTION: SHH 0x10c16e70
{
	DWORD result = WaitForMultipleObjects(m_numObjs, m_eventHandles, FALSE, INFINITE);
	int index = result - WAIT_OBJECT_0;

	if (index >= 0 && index < m_numObjs)

		return index;


	return -1;
}







// Creates a mutex that no thread holds yet.
TMutex::TMutex() // FUNCTION: SHH 0x10c16ec0
	: m_mutex(0), m_referenceCount(0), m_lastThreadIndex(0), m_lastLineLocked(0), m_lastLineUnlocked(0)
{
	m_mutex = CreateMutex(NULL, FALSE, NULL);
	ASSERTMSG(m_mutex, "Mutex creation failed");
}


// Closes the mutex; it is an error to destroy it while a thread still holds it.
TMutex::~TMutex() // FUNCTION: SHH 0x10c16fa0
{

	ASSERTMSG(m_referenceCount == 0, "Deleted mutex is still referenced!");

	if (m_mutex)
		CloseHandle(m_mutex);
}




// Takes the mutex and remembers the source file and line that locked it, as a help for tracking down deadlocks.
void TMutex::Lock(const char* pFile, int line) // FUNCTION: SHH 0x10c17050
{
	Lock();

	m_pStrLastFileLocked = pFile;
	m_lastLineLocked = line;
}


// Releases the mutex and remembers the source file and line that unlocked it.
void TMutex::Unlock(const char* pFile, int line) // FUNCTION: SHH 0x10c17080
{
	Unlock();

	m_pStrLastFileUnlocked = pFile;
	m_lastLineUnlocked = line;
}


// Waits until the mutex is free, takes it and records which thread holds it. The same thread may lock it more
// than once.
void TMutex::Lock() // FUNCTION: SHH 0x10c170b0
{
	if (m_mutex)
	{
		WaitForSingleObject(m_mutex, INFINITE);

		m_lastThreadIndex = Threading_GetCurrentThreadIndex();
		++m_referenceCount;
	}
	else
	{

		ASSERTMSG(FALSE, "NULL Mutex!!");
	}
}


// Releases one lock on the mutex. Asserts that it is held, and by the calling thread.
void TMutex::Unlock() // FUNCTION: SHH 0x10c17180
{
	if (m_mutex)
	{

		ASSERTMSG(m_referenceCount > 0, "Trying to release a mutex that was not acquired!");
		ASSERT(Threading_GetCurrentThreadIndex() == m_lastThreadIndex);
		--m_referenceCount;
		ReleaseMutex(m_mutex);
	}
	else
	{

		ASSERTMSG(FALSE, "NULL Mutex!!");
	}
}

// Puts the calling thread to sleep for the given number of milliseconds. If alertable is set, completed
// asynchronous file requests can wake it early.
void Threading_Sleep(float ms, bool alertable) // FUNCTION: SHH 0x10c172f0
{
	SleepEx(static_cast<DWORD>(ms), alertable);
}


// Returns the Windows id of the calling thread.
unsigned long Threading_GetCurrentThreadId() // FUNCTION: SHH 0x10c17330
{
	return GetCurrentThreadId();
}








// Gives a thread a name that the Visual C++ debugger shows. The name is passed by raising a special exception,
// which is ignored when no debugger is attached.
void TThreadManager::SetThreadName(unsigned int dwThreadID, const char* szThreadName) // FUNCTION: SHH 0x10c17340
{

	tagTHREADNAME_INFO info;
	info.dwType = 0x1000; // Visual C++ debugger thread-name record.
	info.szName = szThreadName;
	info.dwThreadID = dwThreadID;
	info.dwFlags = 0;


	__try
	{
		RaiseException(0x406D1388, 0, sizeof(info) / sizeof(ULONG_PTR), reinterpret_cast<ULONG_PTR*>(&info));
	}
	__except (EXCEPTION_CONTINUE_EXECUTION)
	{
	}
}

// Reserves the thread-local slot in which each thread keeps its thread info. The game aborts if there is no
// slot left.
void TThreadManager::AllocateThreadLocalStorage() // FUNCTION: SHH 0x10c173d0
{
	s_threadInfoKey = TlsAlloc();
	if (s_threadInfoKey == TLS_OUT_OF_INDEXES)
		Abort("Couldn't allocate thread local storage, so no multi-threading.");





}


// Gives back the thread-local slot reserved by AllocateThreadLocalStorage().
void TThreadManager::FreeThreadLocalStorage() // FUNCTION: SHH 0x10c17460
{


	TlsFree(s_threadInfoKey);
}


// Stores the index in this thread info and makes it the info of the calling thread.
void TThreadInfo::SetThreadIndex(int index) // FUNCTION: SHH 0x10c17480
{






	m_threadIndex = index;

	TlsSetValue(s_threadInfoKey, this);
}

// Returns the engine index of the calling thread; an unknown thread is registered with the manager first.
int Threading_GetCurrentThreadIndex() // FUNCTION: SHH 0x10c174b0
{





	TThreadInfo* pThreadInfo = static_cast<TThreadInfo*>(TlsGetValue(s_threadInfoKey));


	if (!pThreadInfo)
	{
		int index = TThreadManager::Add(0);
		return index;
	}
	return pThreadInfo->m_threadIndex;


}
