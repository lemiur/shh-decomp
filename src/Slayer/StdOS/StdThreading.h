#ifndef STDTHREADING_H
#define STDTHREADING_H

// Partial: only what this tree calls so far (stdos\pc\stdthreading_pcxbox.cpp).
int Threading_GetCurrentThreadIndex();
unsigned long Threading_GetCurrentThreadId();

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
	bool WaitForThread(unsigned int milliseconds);

private:
	void* m_thread;
	unsigned long m_threadId;
	unsigned long (*m_proc)(void*);
	void* m_pData;
	const char* m_pName;
	volatile bool m_bThreadHasExited; // volatile: PDB-recorded thread completion flag
	int m_result;
};

struct TMutex;

TMutex* Threading_CreateMutex();
void Threading_KillMutex(TMutex* pMutex);

void Threading_Sleep(float seconds, bool alertable);

#endif
