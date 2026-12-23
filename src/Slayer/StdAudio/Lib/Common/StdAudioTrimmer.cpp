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












StdAudio::StdAudioTrimmer::StdAudioTrimmer() // FUNCTION: SHH 0x10c63ad0
{
	m_Type = SA_ITEM_TRIMMER;
	m_fValue = defaultTrimmerValue;
	m_fVelocity = defaultTrimmerVelocity;
	m_fTarget = defaultTrimmerValue;
	m_Size = sizeof(StdAudioTrimmer);
}

StdAudio::StdAudioTrimmer::~StdAudioTrimmer() // FUNCTION: SHH 0x10c63b40
{

}

StdAudio::SA_ERROR StdAudio::StdAudioTrimmer::CreatePossessions() // FUNCTION: SHH 0x10c63ba0
{




	AttachToDefaultOutput();
	return StdAudioPipe::CreatePossessions();

}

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

StdAudio::SA_ERROR StdAudio::StdAudioTrimmer::BecomeBusProcess() // FUNCTION: SHH 0x10c63d60
{
	return StdAudioProcess::BecomeBusProcess();
}


float StdAudio::StdAudioTrimmer::Get() // FUNCTION: SHH 0x10c63d80
{

	return m_fValue;
}

float StdAudio::StdAudioTrimmer::GetTarget() // FUNCTION: SHH 0x10c63da0
{
	return m_fTarget;
}

void StdAudio::StdAudioTrimmer::Set(float newValue) // FUNCTION: SHH 0x10c63dc0
{


	if ((newValue > m_fValue && m_fVelocity < 0.0) ||
		(newValue < m_fValue && m_fVelocity > 0.0))
		m_fVelocity = -m_fVelocity;
	m_fTarget = newValue;
}

void StdAudio::StdAudioTrimmer::SetInstantly(float newValue) // FUNCTION: SHH 0x10c63e40
{

	if ((newValue > m_fValue && m_fVelocity < 0.0) ||
		(newValue < m_fValue && m_fVelocity > 0.0))
		m_fVelocity = -m_fVelocity;
	m_fTarget = newValue;
	m_fValue = newValue;
}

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

bool StdAudio::StdAudioTrimmer::IsSlewing() // FUNCTION: SHH 0x10c63f60
{
	return m_fTarget != m_fValue;
}

StdAudio::SA_ERROR StdAudio::StdAudioTrimmer::Attach() // FUNCTION: SHH 0x10c63fa0
{
	return StdAudioPipe::Attach();
}


StdAudio::SA_ERROR StdAudio::StdAudioTrimmer::Detach() // FUNCTION: SHH 0x10c63fc0
{
	return StdAudioPipe::Detach();
}


void StdAudio::StdAudioTrimmer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c63fe0 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Value", m_fTarget);
	if (f.XML_IsReading())
		m_fValue = m_fTarget;
}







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









long StdAudio::StdAudioTrimmer::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c64170
{

	const float* pValues = reinterpret_cast<const float*>(pProperties);
	m_fTarget = pValues[0];
	m_fVelocity = pValues[1];
	m_fValue = m_fTarget;
	return 2 * sizeof(float);

}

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
