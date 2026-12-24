#ifndef MANAGER_TIME_H
#define MANAGER_TIME_H

#include "GObjects/Manager_Base.h"
#include "../../Slayer/Standard/StdDynArray.h"

struct TGameStatus;
// Turns real time into game time: time scales, the debug freeze with single steps, and a debug stopwatch.
struct TManager_Time : public TManager_Base /* +0x0 */ {
	TManager_Time(TGameStatus* pStatus); // manager_time.cpp:46
	virtual ~TManager_Time(); // override, manager_time.cpp:72
	virtual void Frame_Enter(float& elapsed); // override, manager_time.cpp:124
	virtual void Frame_Tick(float elapsed); // override, manager_time.cpp:350
	virtual void Frame_PostRender(); // override, manager_time.cpp:381
	float GetTrueElapsed() { return trueElapsedTime; } // manager_time.h:30
	float GetModifiedElapsed() { return modifiedElapsedTime; } // manager_time.h:31
	float QueryApplyTimescale(); // manager_time.cpp:75
	void TimeScalePush(int nTicks, float scale); // manager_time.h:103
	void TimeScalePop(int nTicks); // manager_time.h:125
	void ScaleTime(float scale, int rampUpTicks, int holdTicks, int rampDownTicks); // manager_time.cpp:342
	void TimeScaleSetOneTick(float scale) { m_bOneTickSet = true; m_fOneTickScale = scale; } // manager_time.h:119
	void ResetTimeScale(); // manager_time.cpp:117
	bool IsDebugTimeStepped() { return m_bDebugTimeStepped; } // manager_time.h:41
	bool IsFrozen(); // manager_time.cpp:104
	void SetFrozen(bool bState); // manager_time.cpp:109
	void Advance_GameElapsed(float t); // manager_time.cpp:328
	bool inTimeFreezeMode; /* +0x008 */
	float totalElapsedGameTime; /* +0x00C */
	float totalElapsedGameTimeWithPause; /* +0x010 */
	bool isTimeModified; /* +0x014 */
protected:
	float QueryModifyTimescale(); // manager_time.cpp:79
	void ClearTimedTimeScale(); // manager_time.cpp:336
	float trueElapsedTime; /* +0x018 */
	float modifiedElapsedTime; /* +0x01C */
	float m_timeToPop; /* +0x020 */
	int m_lastInterpTicks; /* +0x024 */
	float m_scaleDynamicCur; /* +0x028 */
	float m_scaleDynamicTarget; /* +0x02C */
	int m_scaleDynamicTicks; /* +0x030 */
	TArray<float> m_dScales; /* +0x034 */
	bool m_stopwatchRunning; /* +0x054 */
	unsigned __int64 m_stopwatchStart; /* +0x058 */
	float m_stopwatchLast; /* +0x060 */
	bool m_bOneTickSet; /* +0x064 */
	float m_fOneTickScale; /* +0x068 */
	bool m_bDebugTimeStepped; /* +0x06C */
	float m_timeScale; /* +0x070 */
	int m_rampUpTicks; /* +0x074 */
	int m_rampDownTicks; /* +0x078 */
	int m_holdTicks; /* +0x07C */
	float m_targetTimeScale; /* +0x080 */
}; // sizeof 0x88
// Goes back to the time scale before the last push, over nTicks ticks, or to normal speed if none is left.
inline void TManager_Time::TimeScalePop(int nTicks) // FUNCTION: SHH 0x1021ba30
{
	if (isTimeModified)
	{
		if (m_dScales.Length())
			m_scaleDynamicTarget = m_dScales.Pop();

		if (nTicks)
		{
			m_scaleDynamicTicks = nTicks;
			if (m_scaleDynamicCur == 0.0)
				m_scaleDynamicCur = 0.1f;
		}
		else
		{
			m_scaleDynamicTicks = 0;
			m_scaleDynamicCur = m_scaleDynamicTarget;
		}

		if (!m_dScales.Length())
			isTimeModified = false;
	}
	else
	{
		isTimeModified = false;
		m_scaleDynamicTarget = 1.0f;
		m_scaleDynamicCur = 1.0f;
		m_scaleDynamicTicks = 0;
	}
}
// Moves to a new time scale over nTicks ticks, or at once for 0, and saves the old one for TimeScalePop().
inline void TManager_Time::TimeScalePush(int nTicks, float scale) // FUNCTION: SHH 0x1021b9a0
{
	if (m_timeToPop > 0.0)
		ClearTimedTimeScale();

	isTimeModified = true;
	m_dScales.Add(m_scaleDynamicTarget);
	m_scaleDynamicTarget = scale;
	m_scaleDynamicTicks = nTicks;
	if (!nTicks)
		m_scaleDynamicCur = scale;
}

#endif
