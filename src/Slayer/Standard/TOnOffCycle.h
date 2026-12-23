#ifndef TONOFFCYCLE_H
#define TONOFFCYCLE_H
// Switches between on and off in a fixed or random rhythm, for example to make an effect pulse.
struct TOnOffCycle
{
	enum ECYCLE_STATE { STATE_ON, STATE_OFF };

	TOnOffCycle();
	bool IsOn();
	bool IsOff();
	bool IsRunning();
	void Init(float fOnTime, float fOffTime);
	void Init(float fMinOnTime, float fMaxOnTime, float fMinOffTime, float fMaxOffTime);
	void ResetTimers();
	void SetOn();
	void SetOff();
	ECYCLE_STATE Tick(float fElapsed);
	float CurrentRatio() const { return m_fCurrentRatio; }
	float RampRatio() const { return m_fRampRatio; }
	TOnOffCycle& operator=(const TOnOffCycle& src);

private:
	ECYCLE_STATE m_eState;
	bool m_bRandomize;
	float m_fMinOnTime;
	float m_fMaxOnTime;
	float m_fMinOffTime;
	float m_fMaxOffTime;
	float m_fRemainingOffTime;
	float m_fTotalOffTime;
	float m_fRemainingONtime;
	float m_fTotalOnTime;
	float m_fCurrentRatio;
	float m_fRampRatio;
};
inline TOnOffCycle::TOnOffCycle()
{
	m_eState = STATE_OFF;
	m_bRandomize = false;
	m_fMinOnTime = 0.0f;
	m_fMaxOnTime = 0.0f;
	m_fMinOffTime = 0.0f;
	m_fMaxOffTime = 0.0f;
	m_fRemainingOffTime = 0.0f;
	m_fRemainingONtime = 0.0f;
	m_fTotalOnTime = 0.0f;
	m_fCurrentRatio = 0.0f;
	m_fRampRatio = 0.0f;
}
// Returns true while the cycle is in its on time, as of the last Tick() or reset.
inline bool TOnOffCycle::IsOn() { return m_eState == STATE_ON; }
inline bool TOnOffCycle::IsOff() { return m_eState == STATE_OFF; }
inline bool TOnOffCycle::IsRunning() { return m_fRemainingOffTime > 0.0; }







// Copies the settings and also the current position in the cycle.
inline TOnOffCycle& TOnOffCycle::operator=(const TOnOffCycle& src) // FUNCTION: SHH 0x10e75b40
{
	m_eState = src.m_eState; m_bRandomize = src.m_bRandomize;
	m_fMinOnTime = src.m_fMinOnTime; m_fMaxOnTime = src.m_fMaxOnTime; m_fMinOffTime = src.m_fMinOffTime; m_fMaxOffTime = src.m_fMaxOffTime;
	m_fRemainingOffTime = src.m_fRemainingOffTime; m_fTotalOffTime = src.m_fTotalOffTime; m_fRemainingONtime = src.m_fRemainingONtime; m_fTotalOnTime = src.m_fTotalOnTime;
	m_fCurrentRatio = src.m_fCurrentRatio; m_fRampRatio = src.m_fRampRatio;
	return *this;
}

#endif
