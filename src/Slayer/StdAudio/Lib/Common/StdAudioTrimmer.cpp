#include "../../StdAudioFilter.h"
#include "StdAudioPatch.h"
#include "StdAudioProperty.h"
#include <TXMLPropertyFormatter.hpp>
#include "XMLHeader.h"
namespace
{
const float defaultTrimmerValue = 0.0f;
const float defaultTrimmerVelocity = 0.025f;
}











// Starts at a value of 0; when a new value is set, it moves there by 0.025 per sample.
StdAudio::StdAudioTrimmer::StdAudioTrimmer() // FUNCTION: SHH 0x10c63ad0
{
	m_Type = SA_ITEM_TRIMMER;
	m_fValue = defaultTrimmerValue;
	m_fVelocity = defaultTrimmerVelocity;
	m_fTarget = defaultTrimmerValue;
	m_Size = sizeof(StdAudioTrimmer);
}
// Nothing to release beyond the members.
StdAudio::StdAudioTrimmer::~StdAudioTrimmer() // FUNCTION: SHH 0x10c63b40
{

}
// Connects the trimmer to the default output before creating the usual plugs and patches.
StdAudio::SA_ERROR StdAudio::StdAudioTrimmer::CreatePossessions() // FUNCTION: SHH 0x10c63ba0
{




	AttachToDefaultOutput();
	return StdAudioPipe::CreatePossessions();

}
// Fills the output with the current value and moves it a step closer to the target with each sample.
StdAudio::SA_ERROR StdAudio::StdAudioTrimmer::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c63bd0
{



	unsigned int nRequestedSamples = DetermineFramesToProcess(timeToWork);
	if (!m_ppOutput)
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(m_ppOutput->Lock()))
		return SA_ERROR_CANNOT_LOCK;

	float* pfOutput;
	unsigned int nActualSamples;
	m_ppOutput->AcquireInputBuffer(nRequestedSamples, &pfOutput, nActualSamples);
	if (m_fValue == m_fTarget)
	{
		while (nActualSamples--)
			*pfOutput++ = m_fValue;
	}
	else
	{
		while (nActualSamples--)
		{
			m_fValue += m_fVelocity;
			if ((m_fVelocity > 0.0 && m_fValue > m_fTarget) ||
				(m_fVelocity < 0.0 && m_fValue < m_fTarget))
				m_fValue = m_fTarget;
			*pfOutput++ = m_fValue;
		}
	}
	m_ppOutput->ReleaseInputBuffer();
	m_ppOutput->Unlock();
	return StdAudioProcess::Heartbeat(timeToWork);












}
// Has nothing to change for use on a bus.
StdAudio::SA_ERROR StdAudio::StdAudioTrimmer::BecomeBusProcess() // FUNCTION: SHH 0x10c63d60
{
	return StdAudioProcess::BecomeBusProcess();
}

// Returns the current value, which may still be on its way to the target.
float StdAudio::StdAudioTrimmer::Get() // FUNCTION: SHH 0x10c63d80
{

	return m_fValue;
}
// Returns the value that the trimmer is moving to.
float StdAudio::StdAudioTrimmer::GetTarget() // FUNCTION: SHH 0x10c63da0
{
	return m_fTarget;
}
// Sets a new target value and turns the direction of movement towards it.
void StdAudio::StdAudioTrimmer::Set(float newValue) // FUNCTION: SHH 0x10c63dc0
{


	if ((newValue > m_fValue && m_fVelocity < 0.0) ||
		(newValue < m_fValue && m_fVelocity > 0.0))
		m_fVelocity = -m_fVelocity;
	m_fTarget = newValue;
}
// Jumps to a new value without moving there gradually.
void StdAudio::StdAudioTrimmer::SetInstantly(float newValue) // FUNCTION: SHH 0x10c63e40
{

	if ((newValue > m_fValue && m_fVelocity < 0.0) ||
		(newValue < m_fValue && m_fVelocity > 0.0))
		m_fVelocity = -m_fVelocity;
	m_fTarget = newValue;
	m_fValue = newValue;
}
// Returns the change of the value per sample; it is negative when the value last moved down.
float StdAudio::StdAudioTrimmer::GetVelocity() // FUNCTION: SHH 0x10c63ed0
{

	return m_fVelocity;
}
void StdAudio::StdAudioTrimmer::SetVelocity(float newVelocity) // FUNCTION: SHH 0x10c63ef0
{
	if (newVelocity == 0.0)
		STDAUDIO_DEBUG("Velocity is zero -- trimmer won't slew");
	m_fVelocity = newVelocity;


}
// Returns true while the value is still on its way to the target.
bool StdAudio::StdAudioTrimmer::IsSlewing() // FUNCTION: SHH 0x10c63f60
{
	return m_fTarget != m_fValue;
}
// Attaches the trimmer like any pipe.
StdAudio::SA_ERROR StdAudio::StdAudioTrimmer::Attach() // FUNCTION: SHH 0x10c63fa0
{
	return StdAudioPipe::Attach();
}

// Detaches the trimmer like any pipe; the current value is kept.
StdAudio::SA_ERROR StdAudio::StdAudioTrimmer::Detach() // FUNCTION: SHH 0x10c63fc0
{
	return StdAudioPipe::Detach();
}

// Serializes the target value. After reading, the trimmer is at that value right away.
void StdAudio::StdAudioTrimmer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c63fe0 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Value", m_fTarget);
	if (f.XML_IsReading())
		m_fValue = m_fTarget;
}





// Serializes the target value and the speed of change. Text output leaves out settings that have their default.
// After reading, the trimmer is at the target right away.
void StdAudio::StdAudioTrimmer::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c64050 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	bool bReadOrBinary = f.XML_IsReading() || f.XML_IsBinary();
	if (bReadOrBinary || m_fTarget != defaultTrimmerValue)
		f.XML_Attr("Value", m_fTarget);
	if (bReadOrBinary || m_fVelocity != defaultTrimmerVelocity)
		f.XML_Attr("Velocity", m_fVelocity);
	if (f.XML_IsReading())
		m_fValue = m_fTarget;
}







// Loads the target value and the speed of change from packed floats and jumps to the target. Returns the number
// of bytes read.
long StdAudio::StdAudioTrimmer::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c64170
{

	const float* pValues = reinterpret_cast<const float*>(pProperties);
	m_fTarget = pValues[0];
	m_fVelocity = pValues[1];
	m_fValue = m_fTarget;
	return 2 * sizeof(float);

}
// Writes target value and speed as packed floats, byte-swapped if asked, and returns the byte count.
long StdAudio::StdAudioTrimmer::GetProperties(char* pProperties, bool bSwapEndian) const // FUNCTION: SHH 0x10c641b0
{
	float* pValues = reinterpret_cast<float*>(pProperties);
	pValues[0] = m_fTarget;
	pValues[1] = m_fVelocity;
	if (bSwapEndian)
	{
		SA_SWAP_PROPERTY_ENDIAN(reinterpret_cast<char*>(pValues));
		SwapPropertyEndian(reinterpret_cast<char*>(pValues + 1));
	}
	return 2 * sizeof(float);
}








// Compiler-generated in this object:
// FUNCTION: SHH 0x10c645f0 ??_EStdAudioTrimmer@StdAudio@@UAEPAXI@Z
