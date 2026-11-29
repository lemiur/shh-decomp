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

#endif
