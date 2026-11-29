#ifndef STDTHREADING_PCXBOX_H
#define STDTHREADING_PCXBOX_H

struct TSynchronizationEvent
{
	TSynchronizationEvent(bool initialState, bool keepAlive);
	~TSynchronizationEvent();
	void Reset();
	void Set();
	bool IsWaiting(unsigned int milliseconds);
	void WaitDone();
	unsigned int WaitDone(unsigned int milliseconds);

private:
	friend struct TWaitForMultipleObjects;
	void* m_event;
};

struct TMutex
{
	TMutex();
	~TMutex();
	void Lock(const char* pFile, int line);
	void Unlock(const char* pFile, int line);

private:
	void Lock();
	void Unlock();
	void* m_mutex;
	int m_referenceCount;
	int m_lastThreadIndex;
	int m_lastLineLocked;
	int m_lastLineUnlocked;
	const char* m_pStrLastFileLocked;
	const char* m_pStrLastFileUnlocked;
};

enum CPUAssignment
{
	CPU_Main = 0,
	CPU_MovieStream = 1,
	CPU_RenderThread = 2,
	CPU_AsyncFileThread = 4,
	CPU_StreamingThread = 3,
	CPU_StdAudioThread = 5,
};

struct TThread
{
	enum ThreadPriority
	{
		PRIORITY_HIGHEST = 0,
		PRIORITY_VERY_HIGH = 1,
		PRIORITY_HIGH = 2,
		PRIORITY_NORMAL = 3,
		PRIORITY_LOW = 4,
		PRIORITY_VERY_LOW = 5,
		PRIORITY_LOWEST = 6,
	};

	// Inferred name for the engine flag translated to Win32 CREATE_SUSPENDED.
	enum { CREATE_THREAD_SUSPENDED = 1 };

	TThread();
	TThread(const char* pName, unsigned long threadId);
	TThread(unsigned long (*pThreadProc)(void*), void* pData, const char* pName, ThreadPriority priority,
		unsigned long createFlags, unsigned int stackSize, unsigned long* pThreadIdentifierVar);
	~TThread();
	void Create(unsigned long (*pThreadProc)(void*), void* pData, const char* pName, ThreadPriority priority,
		unsigned long createFlags, unsigned int stackSize, unsigned long* pThreadIdentifierVar);
	void ChangePriority(ThreadPriority priority);
	int AssignThreadToCPU(CPUAssignment indexCPU);
	const char* GetName();
	int Resume();
	int Suspend();
	void Exit();
	bool PostMessageToThread(unsigned int message, unsigned int wParam, unsigned long lParam);
	bool WaitForThread(unsigned int milliseconds);

private:
	friend unsigned long ThreadLauncher(void* pData);
	void* m_thread;
	unsigned long m_threadId;
	unsigned long (*m_proc)(void*);
	void* m_pData;
	const char* m_pName;
	volatile bool m_bThreadHasExited; // volatile: the PDB qualifies the thread exit flag.
	int m_result;
};

struct TWaitForMultipleObjects
{
	TWaitForMultipleObjects() : m_numObjs(0) {}
	~TWaitForMultipleObjects() {}
	void AddWaitObject(const TSynchronizationEvent& event);
	int Wait();
protected:
	int m_numObjs;
	enum { MAX_EVENT_HANDLES = 16 };
	void* m_eventHandles[MAX_EVENT_HANDLES];
};

unsigned long ThreadLauncher(void* pData);
extern unsigned long s_threadInfoKey;

#endif
