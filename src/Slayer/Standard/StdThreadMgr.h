#ifndef STDTHREADMGR_H
#define STDTHREADMGR_H

#include "StdDynArray.h"

enum eThreadManagerNotifyType
{
	ThreadManager_NotifyThreadExit = 1
};

struct TThread;

struct TThreadInfo
{
	TThreadInfo() : m_pThread(0), m_threadId(0), m_threadIndex(0), m_flags(0) {}
	void SetThreadIndex(int index);

	TThread* m_pThread;
	unsigned int m_threadId;
	int m_threadIndex;
	unsigned int m_flags;
};

typedef void (*TThreadManagerNotifyCallback)(const TThreadInfo&, eThreadManagerNotifyType);

struct TThreadManager
{
	static void Init();
	static void Shutdown();
	static int Add(TThread* pThread);
	static void Remove(TThread* pThread);
	static const char* GetThreadNameByIndex(int threadIndex);
	static int GetNumActiveThreads();
	static void RegisterNotifyCallback(TThreadManagerNotifyCallback callback);

private:
	static void Reset();
	static TThreadInfo s_threads[64];
	static TArray<TThreadManagerNotifyCallback> s_callbacks;
	static int s_numThreadSlots;
	static int s_numActiveThreads;
	static bool s_bInitialized;
	static void AllocateThreadLocalStorage();
	static void FreeThreadLocalStorage();
	friend unsigned long ThreadLauncher(void* pData);
	static void SetThreadName(unsigned int dwThreadID, const char* szThreadName);
};

#endif
