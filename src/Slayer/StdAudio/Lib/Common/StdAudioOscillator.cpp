
#include "../../StdAudioGenerator.h"
#include "../../StdAudioKnob.h"
#include "../../StdAudioPatch.h"
#include <math.h>
#include <TXMLPropertyFormatter.hpp>















StdAudio::SA_ERROR StdAudio::StdAudioTriangle::Attach() // FUNCTION: SHH 0x10c48860
{
	m_pkFrequency = 0;
	return StdAudioPipe::Attach();
}

StdAudio::SA_ERROR StdAudio::StdAudioTriangle::Detach() // FUNCTION: SHH 0x10c48880
{
	m_pkFrequency = 0;
	return StdAudioPipe::Detach();
}

StdAudio::SA_ERROR StdAudio::StdAudioTriangle::Heartbeat(const double& timeToWork) // STUB: SHH 0x10c488a0
{ // fFreqAccel and pfTriangleOriginal swap slots: the two share a hash bucket with fVolume, and retail's order needs pfTriangleOriginal declared before fVolume and fVolume before fFreqAccel (rankvars), unlike the X360 order kept here.
	unsigned int nRequestedSamples = 1024;
	if (!m_ppOutput)
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(m_ppOutput->Lock()))
		return SA_ERROR_CANNOT_LOCK;

	float* pfTriangle;
	unsigned int nActualSamples;
	m_ppOutput->AcquireInputBuffer(nRequestedSamples, &pfTriangle, nActualSamples);
	unsigned int nSampleRate = static_cast<float>(m_MinorType.m_SampleRate); // The original converts the stored rate through floating point.

	float fFreqStart = 440.0f;
	float fFreqEnd = 440.0f;
	if (m_pkFrequency)
	{
		fFreqStart = m_pkFrequency->Get();
		fFreqEnd = m_pkFrequency->GetNext();
	}

	float fFreqStepStart, fFreqStepEnd;
	float fVolStart = 1.0f;
	float fVolEnd = 1.0f;
	fFreqStepStart = fVolStart / (nSampleRate / fFreqStart / 4.0f);
	if (m_fStep < 0)
		m_fStep = -fFreqStepStart;
	else
		m_fStep = fFreqStepStart;
	fFreqStepEnd = fVolEnd / (nSampleRate / fFreqEnd / 4.0f);
	if (m_fStep < 0)
		fFreqStepEnd = -fFreqStepEnd;

	float fFreqAccel = (fFreqStepEnd - m_fStep) / nActualSamples;
	float fVolAccel = (fVolEnd - fVolStart) / nActualSamples;
	float fVolume = fVolStart;
	// The PC code preserves the input range for the original diagnostics.
	unsigned int nActualSamplesOriginal = nActualSamples;
	float* pfTriangleOriginal = pfTriangle;
	while (nActualSamples--)
	{
		if (fabsf(m_fCurrent + m_fStep) > 1.0)
		{
			if (m_fCurrent > 0)
				m_fCurrent = static_cast<float>(2.0 - m_fCurrent - m_fStep);
			else
				m_fCurrent = static_cast<float>(-2.0 - m_fCurrent - m_fStep);
			m_fStep = -m_fStep;
			fFreqAccel = -fFreqAccel;
		}
		else
			m_fCurrent += m_fStep;
		m_fStep += fFreqAccel;
		fVolume += fVolAccel;
		*pfTriangle += fVolume * m_fCurrent;
		pfTriangle++;
	}

	m_ppOutput->ReleaseInputBuffer();
	m_ppOutput->Unlock();
	return StdAudioProcess::Heartbeat(timeToWork);
}






















































































void StdAudio::StdAudioOscillator::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c48cc0 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Current", m_fCurrent);
	f.XML_Attr("Max", m_fMax);
	f.XML_Attr("Step", m_fStep);
}
