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

private:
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

struct TThread
{
	TThread();
	TThread(const char* pName, unsigned long threadId);
	~TThread();
	const char* GetName();
	void Exit();

private:
	void* m_thread;
	unsigned long m_threadId;
	unsigned long (*m_proc)(void*);
	void* m_pData;
	const char* m_pName;
	volatile bool m_bThreadHasExited; // volatile: the PDB qualifies the thread exit flag.
	int m_result;
};

#endif
