#include "Slayer\Standard\TXMLPropertyFormatter.h"
#include "../../StdAudioEvent.h"
#include "TXMLPropertyFormatter.hpp"
#include "../../StdAudioFilter.h"
#include "XMLHeader.h"
// include: c:\slayer\PC
namespace StdAudio
{
// GLOBAL: SHH 0x118f3640
const char* g_EventTypeMap[] = {
	"SA_EVENT_NONE", "SA_EVENT_START", "SA_EVENT_PAUSE", "SA_EVENT_STOP", "SA_EVENT_SET_KNOB",
	"SA_EVENT_PREROLL", "SA_EVENT_FLUSH", "SA_EVENT_OPEN", "SA_EVENT_READ", "SA_EVENT_WRITE",
	"SA_EVENT_SEEK", "SA_EVENT_CLOSE", "SA_EVENT_END_OF_STREAM", "SA_EVENT_MARKER", "SA_EVENT_SERIALIZE",
	"SA_EVENT_DESERIALIZE", "SA_EVENT_ERROR", 0
};
}























// Starts as an inactive event without a type or a target process. Events are not saved with the context.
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
// Nothing to release beyond the members.
StdAudio::StdAudioEvent::~StdAudioEvent() // FUNCTION: SHH 0x10c393c0
{
}
// Reads or writes the event's type, the ID of its process and whether it is active.
void StdAudio::StdAudioEvent::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c393e0
{
	StdAudioItem::XML_Serialize(f);
	f.XML_Attr("Process", m_Process);
	f.XML_EnumAttr("EventType", reinterpret_cast<unsigned int&>(m_EventType), g_EventTypeMap);
	f.XML_Attr("Active", reinterpret_cast<unsigned int&>(const_cast<bool&>(m_bActive)));
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c39620 ??_EStdAudioEvent@StdAudio@@UAEPAXI@Z
