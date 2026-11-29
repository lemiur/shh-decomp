#ifndef TONOFFCYCLE_H
#define TONOFFCYCLE_H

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
	float CurrentRatio() const;
	float RampRatio() const;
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

#endif
