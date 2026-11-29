#ifndef STDAUDIOEVENT_H
#define STDAUDIOEVENT_H

#include "StdAudioItem.h"
#include "StdAudioError.h"

struct TXMLPropertyFormatter;

namespace StdAudio
{
enum SA_EVENT_TYPE
{
	SA_EVENT_NONE = 0,
	SA_EVENT_START = 1,
	SA_EVENT_PAUSE = 2,
	SA_EVENT_STOP = 3,
	SA_EVENT_DESTROY = 4,
	SA_EVENT_SET_KNOB = 5,
	SA_EVENT_PREROLL = 6,
	SA_EVENT_FLUSH = 7,
	SA_EVENT_OPEN = 8,
	SA_EVENT_READ = 9,
	SA_EVENT_WRITE = 10,
	SA_EVENT_SEEK = 11,
	SA_EVENT_CLOSE = 12,
	SA_EVENT_END_OF_STREAM = 13,
	SA_EVENT_MARKER = 14,
	SA_EVENT_SERIALIZE = 15,
	SA_EVENT_DESERIALIZE = 16,
	SA_EVENT_ERROR = 17,
	SA_EVENT_USER_DEFINED = 18,
};

struct StdAudioEvent : public StdAudioItem
{
	StdAudioEvent();
	virtual ~StdAudioEvent();
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName() { return "StdAudioEvent"; }
	volatile bool m_bActive; // volatile: audio state shared across threads
	SA_EVENT_TYPE m_EventType;
	int m_Process;
	double m_DispatchTime;
	SA_ERROR (*m_Callback)(void*);
	union
	{
		void* m_CallbackParameter;
		int m_idParameter;
	};
	void Reset();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};
inline const char* StdAudioEvent::XML_GetInstName() const // FUNCTION: SHH 0x10c39600
{
	return XML_GetName();
}
}

#endif
