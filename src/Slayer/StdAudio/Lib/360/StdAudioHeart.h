#ifndef STDAUDIOHEART_H
#define STDAUDIOHEART_H

#include "../../StdAudioProcess.h"

struct TThread;
namespace StdAudio { struct StdAudioSpeaker; }

namespace StdAudio
{
extern const char* const SA_HEARTBEAT_TIMER_NAME;

void SetThreadName(unsigned long dwThreadID, const char* szThreadName);
unsigned long StdAudioHeartbeat(void* pData);

struct StdAudioHeart : public StdAudioProcess
{
	StdAudioHeart();

	virtual ~StdAudioHeart();
	SA_ERROR Start();
	virtual SA_ERROR Stop();
	static SA_ERROR FreezeHeartbeat();
	static SA_ERROR ThawHeartbeat();
	StdAudioSafeBool m_bIsDying;
	StdAudioSafeBool m_bIsDead;
	static StdAudioSafeBool m_bForceThreadContinuation;
	TThread* m_Thread;
	StdAudioSpeaker* m_pDefaultOutput;
	void* m_Timer;



};
}

#endif
