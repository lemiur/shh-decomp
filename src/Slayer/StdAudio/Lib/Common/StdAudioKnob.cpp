#include "../../StdAudioKnob.h"
#include <TXMLPropertyFormatter.hpp>
inline void StdAudio::StdAudioKnob::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c48130 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Minimum", m_Min);
	f.XML_Attr("Maximum", m_Max);
	f.XML_Attr("Current", m_Current);
	f.XML_Attr("Step", m_Step);
}
#include "../../StdAudioFilter.h"






// Starts at 0, with a range from 0 to 1 and a step of 0.01.
StdAudio::StdAudioKnob::StdAudioKnob() // FUNCTION: SHH 0x10c47eb0
{
	m_Min = 0.0f;
	m_Max = 1.0f;
	m_Target = 0.0f;
	m_Step = 0.01f;
	m_Current = 0.0f;
	m_Type = SA_ITEM_KNOB;
	m_tLastHeartbeatStep = 0.0f;
	m_Size = sizeof(StdAudioKnob);
}
// Nothing to release beyond the members.
StdAudio::StdAudioKnob::~StdAudioKnob() // FUNCTION: SHH 0x10c47f50
{

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c481c0 ??_EStdAudioKnob@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c48200 ??_E?$StdAudioKnobBase@M@StdAudio@@UAEPAXI@Z
