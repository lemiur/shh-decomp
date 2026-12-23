#include "StdThreadMgr.h"
#include "StdCriticalSection.h"
#include "StdAssert.h"
#include "StdMem_Track.h"
#include "../StdOS/StdThreading.h"
#include "../StdOS/PC/StdThreading_PCXbox.h"

enum { TMGR_MAX_THREADS = 64, ThreadActive = 1, ThreadOwnedByManager = 2 };

// GLOBAL: SHH 0x11de5468
int TThreadManager::s_numActiveThreads;

// GLOBAL: SHH 0x11de546c
int TThreadManager::s_numThreadSlots = 0;

// GLOBAL: SHH 0x11de5470
bool TThreadManager::s_bInitialized = false;




// GLOBAL: SHH 0x11de5498
TThreadInfo TThreadManager::s_threads[64];
TArray<TThreadManagerNotifyCallback> TThreadManager::s_callbacks; // GLOBAL: SHH 0x11de5474













// Sets up the list of threads and enters the calling thread as "Main Thread" in slot 0.
void TThreadManager::Init() // FUNCTION: SHH 0x10cbbbc0
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));

	Reset();

	AllocateThreadLocalStorage();

	s_numThreadSlots = 1;
	s_numActiveThreads = 1;
	s_threads[0].SetThreadIndex(0);
	s_threads[0].m_pThread = new TThread("Main Thread", Threading_GetCurrentThreadId());
	s_threads[0].m_threadId = Threading_GetCurrentThreadId();
	s_threads[0].m_flags = ThreadActive | ThreadOwnedByManager;
	SetThreadName(Threading_GetCurrentThreadId(), "Main Thread");
	s_bInitialized = true;







}

// Deletes the thread objects that the manager made itself (for the main thread and unnamed threads) and empties
// the list. Other threads are not stopped.
void TThreadManager::Shutdown() // FUNCTION: SHH 0x10cbbcd0
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));
	if (s_bInitialized)
	{
		int entry = s_numThreadSlots;
		TThreadInfo* pThreadInfo = s_threads;
		while (entry--)
		{
			if (pThreadInfo->m_pThread && (pThreadInfo->m_flags & ThreadOwnedByManager))
			{
				pThreadInfo->m_pThread->Exit();
				delete pThreadInfo->m_pThread;
				pThreadInfo->m_pThread = NULL;
			}
			pThreadInfo++;
		}
		Reset();
		FreeThreadLocalStorage();
	}
	s_bInitialized = false;






}


// Sets the thread counts to 0 and drops all callbacks. The slots themselves are not cleared.
void TThreadManager::Reset() // FUNCTION: SHH 0x10cbbde0 // Open. The counter updates and array reset agree, but the retail wrapper has a stack frame.
{
	s_numActiveThreads = 0;
	s_numThreadSlots = 0;
	s_callbacks.Reset();



}


// Adds a function that is called when a thread leaves the list. Adding the same function twice has no effect.
void TThreadManager::RegisterNotifyCallback(void (*callback)(const TThreadInfo&, eThreadManagerNotifyType)) // FUNCTION: SHH 0x10cbbe10
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));
	ASSERT(callback != NULL);

	int i = s_callbacks.Length();
	while (i--)
	{
		if (s_callbacks[i] == callback)
			return;
	}

	s_callbacks.Add(callback);

}


// Takes a thread off the list and tells all callbacks that it is gone.
void TThreadManager::Remove(TThread* pThread) // FUNCTION: SHH 0x10cbbef0
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));
	int i;
	for (i = 0; i < s_numThreadSlots; i++)
	{
		TThreadInfo& info = s_threads[i];
		if (info.m_pThread == pThread)
		{
			s_numActiveThreads--;
			int j = s_callbacks.Length();
			while (j--)
				s_callbacks.At(j)(info, ThreadManager_NotifyThreadExit);
			info.m_pThread = 0;
			info.m_threadId = 0;
			info.m_flags &= ~ThreadActive;
			break;
		}
	}
	if (i == s_numThreadSlots - 1)
		s_numThreadSlots--;

















}

// Enters the calling thread in the list and returns its index; a thread that is already there keeps its index.
// If pThread is null, the manager makes an object named "Unnamed Thread" for it.
int TThreadManager::Add(TThread* pThread) // FUNCTION: SHH 0x10cbc010
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));

	if (!s_bInitialized)
		Init();

	unsigned long threadId = Threading_GetCurrentThreadId();


	for (int i = 0; i < s_numThreadSlots; i++)
	{
		if (s_threads[i].m_threadId == threadId)
			return i;
	}



	int newThreadIndex;
	for (newThreadIndex = 0; newThreadIndex < s_numThreadSlots; newThreadIndex++)
	{
		if (!(s_threads[newThreadIndex].m_flags & ThreadActive))
			break;
	}





	ASSERTMSG(newThreadIndex < TMGR_MAX_THREADS, "Out of thread slots! Please increase.");
	TThreadInfo& threadInfo = s_threads[newThreadIndex];
	threadInfo.m_threadId = threadId;
	threadInfo.SetThreadIndex(newThreadIndex);
	if (!pThread)
	{
		threadInfo.m_pThread = new TThread("Unnamed Thread", threadId);
		threadInfo.m_flags = ThreadActive | ThreadOwnedByManager;
	}
	else
	{
		threadInfo.m_pThread = pThread;
		threadInfo.m_flags = ThreadActive;
	}

	if (newThreadIndex == s_numThreadSlots)
		s_numThreadSlots++;

	s_numActiveThreads++;
	return newThreadIndex;










}
// Returns the number of threads in the list, including the main thread.
int TThreadManager::GetNumActiveThreads() // FUNCTION: SHH 0x10cbc230
{
	return s_numActiveThreads;
}


// Returns the name of a thread, or "UNKNOWN THREAD (DELETED?)" if the slot is empty or does not exist.
const char* TThreadManager::GetThreadNameByIndex(int threadIndex) // FUNCTION: SHH 0x10cbc240
{
	ASSERTMSG(0 <= threadIndex && threadIndex < s_numThreadSlots, TErrorString("StdOS ThreadManager does not know about any thread with index %d. Perhaps somebody created a thread directly through the OS.", threadIndex));
	if (threadIndex >= 0 && threadIndex < s_numThreadSlots && s_threads[threadIndex].m_pThread)
		return s_threads[threadIndex].m_pThread->GetName();

	return "UNKNOWN THREAD (DELETED?)";





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10cbcda0 ??_G?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@UAEPAXI@Z

#include <StdDynArray.hpp>

// FUNCTION: SHH 0x10cbc4f0 ?Reset@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@QAEXXZ
// FUNCTION: SHH 0x10cbc5a0 ?Add@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@QAEHABQ6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@Z
// FUNCTION: SHH 0x10cbc700 ?At@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@QAEAAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@ZH@Z
// FUNCTION: SHH 0x10cbc7f0 ?Expand@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@AAEXH@Z
// FUNCTION: SHH 0x10cbc890 ?MoveToNewBuffer@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@AAEXXZ
// FUNCTION: SHH 0x10cbc940 ?SetAllocLength@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@QAEXH@Z
// FUNCTION: SHH 0x10cbcaf0 ?Allocate@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@CAPAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@ZH@Z
// FUNCTION: SHH 0x10cbcb40 ?Erase@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@QAEXPAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z2@Z
// FUNCTION: SHH 0x10cbcc20 ??0?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@QAE@XZ
// FUNCTION: SHH 0x10cbcca0 ?OnHeapSwitch@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@UAEXXZ
// FUNCTION: SHH 0x10cbcce0 ?OnHeapReset@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@UAEXXZ
// FUNCTION: SHH 0x10cbcde0 ??1?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@UAE@XZ



