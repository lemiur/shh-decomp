#ifndef STDAUDIOKNOB_H
#define STDAUDIOKNOB_H
#include "XMLHeader.h"
#include "StdAudioProcess.h"
#include "StdAudioError.h"

struct TXMLPropertyFormatter;

namespace StdAudio
{
template <class T>
struct StdAudioKnobBase : public StdAudioProcess
{
	virtual SA_ERROR Set(const T& newSetting);
	SA_ERROR SetRange(const T&, const T&);
	SA_ERROR SetStep(const T&);
	T Get() { return m_Current; }
	T GetNext();
	T Clamp(const T& valueToClamp, const T& lowClamp, const T& highClamp);
	virtual SA_ERROR Heartbeat(const double& timeToWork);
	T m_Min;
	T m_Max;
	T m_Target;
	T m_Step;
	T m_Current;
	T m_tLastHeartbeatStep;
};
// Returns the value, limited to the range from lowClamp to highClamp.
template <class T>
inline T StdAudioKnobBase<T>::Clamp(const T& valueToClamp, const T& lowClamp, const T& highClamp)
{
	T value = valueToClamp;
	if (valueToClamp < lowClamp)
		value = lowClamp;
	if (valueToClamp > highClamp)
		value = highClamp;
	return value;
}
// Returns the value expected after the next heartbeat, or the current one if the knob is not moving.
template <class T>
inline T StdAudioKnobBase<T>::GetNext() // FUNCTION: SHH 0x10c48fc0
{
	if (IsPlaying())
	{
		T result = m_Current + m_tLastHeartbeatStep;
		result = Clamp(result, m_Min, m_Max);
		return result;
	}
	return m_Current;
}
// Starts moving the knob to a new value. The value is not limited to the range: the clamped result is lost.
template <class T>
inline SA_ERROR StdAudioKnobBase<T>::Set(const T& newSetting) // FUNCTION: SHH 0x10c48240
{
	if (m_Step < 0)
		m_Step = -m_Step;
	m_Target = newSetting;
	// BUG: the PC build discards the clamped setting.
	Clamp(m_Target, m_Min, m_Max);
	if (m_Current > m_Target)
		m_Step = -m_Step;
	if (!IsPlaying())
		Play();
	return SA_ERROR_OK;
}
// Moves the value one block closer to the target and stops the knob when it arrives there.
template <class T>
inline SA_ERROR StdAudioKnobBase<T>::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c48390
{
	unsigned int nFrames = DetermineFramesToProcess(timeToWork);
	m_tLastHeartbeatStep = m_Step * nFrames;
	m_Current += m_tLastHeartbeatStep;
	if (m_Step > 0)
	{
		if (m_Current >= m_Target)
		{
			m_Current = m_Target;
			m_tLastHeartbeatStep = 0;
			Stop();
		}
		else if (m_Current + m_tLastHeartbeatStep > m_Target)
			m_Step = (m_Target - m_Current) / nFrames;
	}
	else
	{
		if (m_Current <= m_Target)
		{
			m_Current = m_Target;
			m_tLastHeartbeatStep = 0;
			Stop();
		}
		else if (m_Current + m_tLastHeartbeatStep < m_Target)
			m_Step = (m_Target - m_Current) / nFrames;
	}
	return StdAudioProcess::Heartbeat(timeToWork);
}
// A control value of type float that moves to each new setting gradually.
struct StdAudioKnob : public StdAudioKnobBase<float>
{
	StdAudioKnob();
	virtual ~StdAudioKnob();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c48110
	static const char* XML_GetName() { return "StdAudioKnob"; }
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};
// A control value of type int that moves to each new setting gradually.
struct StdAudioKnobInt : public StdAudioKnobBase<int>
{
	StdAudioKnobInt() {}
	virtual ~StdAudioKnobInt() {}
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName() { return "StdAudioKnobInt"; }
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};
}

#endif
