// TOnOffCycle.cpp -- fixed or randomized on/off timing.
#include "TOnOffCycle.h"
#include "StdRandom.h"
#include "StdMathTrig.h"
// Sets fixed times for the on and off parts and starts a cycle, which begins with "on".
void TOnOffCycle::Init(float fOnTime, float fOffTime) // FUNCTION: SHH 0x10cadda0
{
	m_bRandomize = false;
	m_fMinOnTime = fOnTime;
	m_fMinOffTime = fOffTime;
	ResetTimers();
}
// Sets the ranges from which each new cycle picks its on and off times, and starts the first cycle.
void TOnOffCycle::Init(float fMinOnTime, float fMaxOnTime, float fMinOffTime, float fMaxOffTime) // FUNCTION: SHH 0x10cadde0
{
	m_fMinOnTime = fMinOnTime;
	m_fMaxOnTime = fMaxOnTime;
	m_fMinOffTime = fMinOffTime;
	m_fMaxOffTime = fMaxOffTime;
	// NOTE: The original compares the off-time maximum against the on-time maximum.
	if (m_fMaxOnTime != m_fMinOnTime || m_fMaxOffTime != m_fMaxOnTime)
	{
		m_bRandomize = true;
	}
	else
	{
		m_bRandomize = false;
	}
	ResetTimers();
}
// Starts a new cycle at the beginning of its on time, with newly picked times if they are random.
void TOnOffCycle::ResetTimers() // FUNCTION: SHH 0x10cade70
{
	if (m_bRandomize)
	{
		m_fRemainingONtime = TRandom::Rand(m_fMaxOnTime - m_fMinOnTime) + m_fMinOnTime;
		m_fTotalOnTime = m_fRemainingONtime;
		m_fTotalOffTime = TRandom::Rand(m_fMaxOffTime - m_fMinOffTime) + m_fMinOffTime;
	}
	else
	{
		m_fRemainingONtime = m_fMinOnTime;
		m_fTotalOnTime = m_fRemainingONtime;
		m_fTotalOffTime = m_fMinOffTime;
	}
	m_fRemainingOffTime = m_fTotalOnTime + m_fTotalOffTime;
	m_fCurrentRatio = 0.0f;
	m_fRampRatio = 0.0f;
	m_eState = STATE_ON;
}
// Switches to "on" and starts a new cycle.
void TOnOffCycle::SetOn() // FUNCTION: SHH 0x10cadf70
{
	ResetTimers();
}

// Switches to "off" at once: starts a new cycle and skips its on time.
void TOnOffCycle::SetOff() // FUNCTION: SHH 0x10cadf90
{
	ResetTimers();
	m_eState = STATE_OFF;
	m_fRemainingONtime = -0.000001f;
	m_fRemainingOffTime = m_fTotalOffTime;
}

// Returns whether the cycle is on or off now, updates its ratios, and then moves on by fElapsed.
TOnOffCycle::ECYCLE_STATE TOnOffCycle::Tick(float fElapsed) // FUNCTION: SHH 0x10cadfd0
{
	if (m_fRemainingOffTime <= 0.0f)
	{
		float saveRemainder = m_fRemainingOffTime;
		ResetTimers();

		while (saveRemainder < 0.0f)
		{
			m_fRemainingONtime += saveRemainder;
			m_fRemainingOffTime += saveRemainder;
			if (m_fRemainingOffTime <= 0.0f)
				saveRemainder = m_fRemainingOffTime;
			else
				saveRemainder = 0.0f;
		}
	}

	if (m_fRemainingOffTime > m_fTotalOffTime)
	{
		float fClampedOnTime = MClamp(m_fRemainingONtime, 0.0f, m_fTotalOnTime);
		m_fCurrentRatio = (m_fTotalOnTime - fClampedOnTime) / m_fTotalOnTime;
		m_fRampRatio = m_fCurrentRatio;
		m_eState = STATE_ON;
	}
	else
	{
		float fClampedOffTime = MClamp(m_fRemainingOffTime, 0.0f, m_fTotalOffTime);
		m_fCurrentRatio = (m_fTotalOffTime - fClampedOffTime) / m_fTotalOffTime;
		m_fRampRatio = 1.0 - m_fCurrentRatio;
		m_eState = STATE_OFF;
	}

	m_fRemainingOffTime -= fElapsed;
	m_fRemainingONtime -= fElapsed;
	return m_eState;
}
