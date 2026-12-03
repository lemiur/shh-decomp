#ifndef XMLSPECIALFX_DISPLAYOBJECTBASE_HPP
#define XMLSPECIALFX_DISPLAYOBJECTBASE_HPP

#include "XMLSpecialFXObjects.h"
#include "StdAssert.h"
#include "StdMathTrig.h"
#include "StdSimple.h"

struct IDisplayObject
{
	virtual void Init(const TXMLSpecialFX* pInitialState) = 0;
	virtual void PushNewState(const TXMLSpecialFX* pNewState, int channel) = 0;
	virtual void ClearChannel(int channel) = 0;
	virtual void Reset() = 0;
	virtual void Release();
	virtual void OnMapUnload();
	virtual bool IsCurrentTarget(const TXMLSpecialFX* pTestState) = 0;
	virtual bool Tick(float elapsedTime) = 0;
};

namespace XMLSpecialFXConstants
{
	enum { NUMBER_OF_CHANNELS = 8, DEFAULT_CHANNEL = 2, EDITOR_CHANNEL = 7,
		SHV_HACK_CHANNEL = 6, DISABLED_CHANNEL = -1 };
}

template <class T>
struct DisplayObjectBase : public IDisplayObject
{
	DisplayObjectBase();
	void DefaultConstructor();
	virtual void ClearChannel(int channel);
	virtual void PushNewState(const TXMLSpecialFX* pNewState, int channel);
	virtual bool Tick(float elapsedTime);
	virtual void Reset();
	virtual void OnMapUnload();

protected:
	bool m_Initialised;
	T m_InterpolationSourceState;
	T m_CurrentState;
	T m_ChannelStates[XMLSpecialFXConstants::NUMBER_OF_CHANNELS];
	T m_ZeroState;
	int m_ChannelEnabled;
	int GetHightestEnabledChannel();
	void EnableChannel(int channel);
	void DisableChannel(int channel);
	void SetupTransitionToChannel(int channel);
	float m_ElapsedInterpolationTime;
	float m_InterpolationDuration;
	bool m_CurrentlyInterpolating;
	float CalculateNormalizedInterpolant();
	virtual void UpdateEffect() = 0;
};




























template <class T> inline void DisplayObjectBase<T>::PushNewState(const TXMLSpecialFX* pNewState, int channel) // FUNCTION: SHH 0x10809d50 // FUNCTION: SHH 0x10809f10 // FUNCTION: SHH 0x1080a0c0
{
	ASSERT(channel >= 0 && channel < XMLSpecialFXConstants::NUMBER_OF_CHANNELS);
	if (channel < 0 || channel >= XMLSpecialFXConstants::NUMBER_OF_CHANNELS)
		channel = XMLSpecialFXConstants::DEFAULT_CHANNEL;
	m_ChannelStates[channel] = *pNewState;
	EnableChannel(channel);
	if (GetHightestEnabledChannel() == channel)
		SetupTransitionToChannel(channel);
	if (pNewState != &m_ZeroState && !m_Initialised)
	{
		Warning(WARNING_Programming, "Trying to trigger an effect without it being properly initialised, will initialise with default");
		Init(&m_ChannelStates[channel]);
	}
}



template <class T>
inline bool DisplayObjectBase<T>::Tick(float elapsedTime) // STUB: SHH 0x1080a270 // STUB: SHH 0x1080a3c0 // The base tick still needs the exact display-state interpolation order.
{
	if (m_CurrentlyInterpolating)
	{
		int channel = GetHightestEnabledChannel();
		TXMLSpecialFX* pTarget = 0;
		if (channel != -1)
		{
			pTarget = &m_ChannelStates[channel];
		}
		else
		{
			pTarget = &m_ZeroState;
		}

		m_ElapsedInterpolationTime += elapsedTime;
		if (m_ElapsedInterpolationTime >= m_InterpolationDuration)
		{
			m_CurrentState = *pTarget;
			m_CurrentlyInterpolating = false;
		}
		else
		{
			m_CurrentlyInterpolating &= m_CurrentState.Interpolate(pTarget, &m_InterpolationSourceState, CalculateNormalizedInterpolant());
		}
		UpdateEffect();
	}
	return true;
}
















































template <class T>
inline int DisplayObjectBase<T>::GetHightestEnabledChannel() // FUNCTION: SHH 0x1080a510 // FUNCTION: SHH 0x1080a760 // STUB: SHH 0x1080a9a0 // FUNCTION: SHH 0x1080abe0 // FUNCTION: SHH 0x1080adc0 // Compile and assertion path verification pending.
{
	if (!m_ChannelEnabled)
		return XMLSpecialFXConstants::DISABLED_CHANNEL;

	// The retail loop also visits the sentinel channel.
	for (int channel = XMLSpecialFXConstants::NUMBER_OF_CHANNELS - 1; channel >= XMLSpecialFXConstants::DISABLED_CHANNEL; --channel)
	{
		if ((1 << channel) & m_ChannelEnabled)
			return channel;
	}
	ASSERT(false);
	return XMLSpecialFXConstants::DISABLED_CHANNEL;
}


template <class T> inline void DisplayObjectBase<T>::EnableChannel(int channel) // FUNCTION: SHH 0x1080a5c0 // FUNCTION: SHH 0x1080a810 // FUNCTION: SHH 0x1080aa50
{
	ASSERT(channel >= 0 && channel < XMLSpecialFXConstants::NUMBER_OF_CHANNELS);
	if (channel < 0 || channel >= XMLSpecialFXConstants::NUMBER_OF_CHANNELS)
		return;
	m_ChannelEnabled |= 1 << channel;
}











template <class T> inline void DisplayObjectBase<T>::SetupTransitionToChannel(int channel) // STUB: SHH 0x1080a650 // FUNCTION: SHH 0x1080a8a0 // FUNCTION: SHH 0x1080aae0 // The particle-fog ramp transition has a different inline expansion.
{
	ASSERT(channel >= XMLSpecialFXConstants::DISABLED_CHANNEL && channel < XMLSpecialFXConstants::NUMBER_OF_CHANNELS);
	if (channel < XMLSpecialFXConstants::DISABLED_CHANNEL || channel >= XMLSpecialFXConstants::NUMBER_OF_CHANNELS)
		channel = XMLSpecialFXConstants::DISABLED_CHANNEL;

	m_InterpolationSourceState = m_CurrentState;
	if (channel != XMLSpecialFXConstants::DISABLED_CHANNEL)
		m_InterpolationDuration = m_ChannelStates[channel].GetRampTime();
	else
		m_InterpolationDuration = 1.0f;

	m_ElapsedInterpolationTime = 0.0f;
	m_CurrentlyInterpolating = true;
}






template <class T>
inline float DisplayObjectBase<T>::CalculateNormalizedInterpolant() // FUNCTION: SHH 0x1080ac90 // FUNCTION: SHH 0x1080ae70
{
	if (MAbs(m_InterpolationDuration) < 0.001f)
	{
		return 1.0f;
	}

	float interpolant = m_ElapsedInterpolationTime / m_InterpolationDuration;
	interpolant = interpolant < 0.0f ? 0.0f : (interpolant > 1.0f ? 1.0f : interpolant);
	return interpolant;
}

#endif
