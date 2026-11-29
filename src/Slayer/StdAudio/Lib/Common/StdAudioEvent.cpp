#include "../../StdAudioEvent.h"








































StdAudio::StdAudioEvent::StdAudioEvent() // FUNCTION: SHH 0x10c39300
{
	m_DispatchTime = 0.0;
	m_Type = SA_ITEM_EVENT;
	m_EventType = SA_EVENT_NONE;
	m_Size = sizeof(StdAudioEvent);
	m_bSerializeInContext = false;
	Reset();
}
void StdAudio::StdAudioEvent::Reset() // FUNCTION: SHH 0x10c39390
{
	m_Process = 0;
	m_Callback = 0;
	m_CallbackParameter = 0;
	m_bActive = false;
}

StdAudio::StdAudioEvent::~StdAudioEvent() // FUNCTION: SHH 0x10c393c0
{
}

void StdAudio::StdAudioEvent::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10c393e0
{
	StdAudioItem::XML_Serialize(f);
	// XML attribute writes need the Standard formatter templates.


}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c39620 ??_EStdAudioEvent@StdAudio@@UAEPAXI@Z
