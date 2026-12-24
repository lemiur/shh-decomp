#ifndef XMLSPECIALFX_DISPLAYOBJECTBASE_HPP
#define XMLSPECIALFX_DISPLAYOBJECTBASE_HPP

#include "XMLSpecialFXObjects.h"
#include "StdAssert.h"
#include "StdSimple.h"
#include "StdMathTrig.h"
// Shows one type of special effect. Effects are placed on channels, and the highest channel wins.
struct IDisplayObject
{
	virtual void Init(const TXMLSpecialFX* pInitialState) = 0;
	virtual void PushNewState(const TXMLSpecialFX* pNewState, int channel) = 0;
	virtual void ClearChannel(int channel) = 0;
	virtual void Reset() = 0;



	// Does nothing; for effects that use something from the renderer.
	virtual void Release() {} // FUNCTION: SHH 0x1081aaa0
	virtual void OnMapUnload() {} // FUNCTION: SHH 0x1081aab0
	virtual bool IsCurrentTarget(const TXMLSpecialFX* pTestTarget) = 0;
	virtual bool Tick(float elapsedTime) = 0;
}; // sizeof 0x4









// Stands in for an effect type that is not supported, and does nothing.
struct DisplayObjectNULL : public IDisplayObject
{
	virtual void Init(const TXMLSpecialFX* pInitialState) {} // FUNCTION: SHH 0x1081aac0
	virtual void PushNewState(const TXMLSpecialFX* pNewState, int channel) {} // FUNCTION: SHH 0x1081aad0
	virtual void ClearChannel(int channel) {} // FUNCTION: SHH 0x1081aae0
	virtual bool IsCurrentTarget(const TXMLSpecialFX* pTestTarget) { return false; } // FUNCTION: SHH 0x1081aaf0
	virtual bool Tick(float elapsedTime) { return false; } // FUNCTION: SHH 0x1081ab10
	virtual void Reset() {} // FUNCTION: SHH 0x1081ab30
}; // sizeof 0x4





// Keeps the settings of an effect on eight channels and blends from the current settings to those of the
// highest channel in use, or to a disabled effect when none is. UpdateEffect() passes the result on while the
// blending lasts. T is the class with the settings.
template <class T>
struct DisplayObjectBase : public IDisplayObject
{
	DisplayObjectBase()
	{
		DefaultConstructor();
	}

	void DefaultConstructor()
	{
		m_ChannelEnabled = 0;
		m_ElapsedInterpolationTime = 0.0f;
		m_InterpolationDuration = 1.0f;
		m_CurrentlyInterpolating = false;
		m_Initialised = false;
		m_ZeroState.m_enable = false;
	}

	virtual void ClearChannel(int channel)
	{
		ASSERT(channel >= 0 && channel < XMLSpecialFXConstants::NUMBER_OF_CHANNELS);
		if (channel < 0 || channel >= XMLSpecialFXConstants::NUMBER_OF_CHANNELS)
			return;

		int previousTarget = GetHightestEnabledChannel();
		DisableChannel(channel);
		int newTarget = GetHightestEnabledChannel();

		if (previousTarget != newTarget)
			SetupTransitionToChannel(newTarget);
	}

	virtual void PushNewState(const TXMLSpecialFX* pNewState, int channel)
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


	virtual bool Tick(float elapsedTime)
	{
		if (m_CurrentlyInterpolating)
		{
			int highestChannel = GetHightestEnabledChannel();

			TXMLSpecialFX* pTarget = 0;
			if (highestChannel != XMLSpecialFXConstants::DISABLED_CHANNEL)
				pTarget = &m_ChannelStates[highestChannel];
			else
				pTarget = &m_ZeroState;

			m_ElapsedInterpolationTime += elapsedTime;
			if (m_ElapsedInterpolationTime >= m_InterpolationDuration)
			{
				m_CurrentState = *pTarget;
				m_CurrentlyInterpolating = false;
			}
			else
			{
				bool bInterpolating = m_CurrentState.Interpolate(pTarget, &m_InterpolationSourceState, CalculateNormalizedInterpolant());
				m_CurrentlyInterpolating &= bInterpolating;
			}

			UpdateEffect();
		}

		return true;
	}


	virtual void Reset()
	{
		for (int i = 0; i < XMLSpecialFXConstants::NUMBER_OF_CHANNELS; ++i)
			m_ChannelStates[i] = m_ZeroState;

		m_InterpolationSourceState = m_ZeroState;
		m_CurrentState = m_ZeroState;




		PushNewState(&m_ZeroState, 0);
		m_InterpolationDuration = 0.0f;
	}


	virtual void OnMapUnload()
	{
		Reset();

		DefaultConstructor();
	}

protected:
	bool m_Initialised;
	T m_InterpolationSourceState;
	T m_CurrentState;
	T m_ChannelStates[XMLSpecialFXConstants::NUMBER_OF_CHANNELS];
	T m_ZeroState;
	int m_ChannelEnabled;


















	int GetHightestEnabledChannel()
	{
		if (m_ChannelEnabled == 0)
			return XMLSpecialFXConstants::DISABLED_CHANNEL;

		for (int i = XMLSpecialFXConstants::NUMBER_OF_CHANNELS - 1; i >= XMLSpecialFXConstants::DISABLED_CHANNEL; --i)
			if (((1 << i) & m_ChannelEnabled) != 0)
				return i;


		ASSERT(false);

		return XMLSpecialFXConstants::DISABLED_CHANNEL;
	}

	void EnableChannel(int channel)
	{
		ASSERT(channel >= 0 && channel < XMLSpecialFXConstants::NUMBER_OF_CHANNELS);
		if (channel < 0 || channel >= XMLSpecialFXConstants::NUMBER_OF_CHANNELS)
			return;

		m_ChannelEnabled |= (1 << channel);
	}

	void DisableChannel(int channel)
	{
		ASSERT(channel >= 0 && channel < XMLSpecialFXConstants::NUMBER_OF_CHANNELS);
		if (channel < 0 || channel >= XMLSpecialFXConstants::NUMBER_OF_CHANNELS)
			return;

		m_ChannelEnabled &= ~(1 << channel);
	}

	void SetupTransitionToChannel(int channel)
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

	float m_ElapsedInterpolationTime;
	float m_InterpolationDuration;
	bool m_CurrentlyInterpolating;





	float CalculateNormalizedInterpolant()
	{
		if (MAbs(m_InterpolationDuration) < 0.001f)
			return 1.0f;
		float interpolant = m_ElapsedInterpolationTime / m_InterpolationDuration;
		interpolant = interpolant < 0.0f ? 0.0f : (interpolant > 1.0f ? 1.0f : interpolant);

		return interpolant;
	}

	virtual void UpdateEffect() = 0;
};

#endif
