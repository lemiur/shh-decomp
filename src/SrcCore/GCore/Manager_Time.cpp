#include "Manager_Time.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdSimple.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdTime.h"
#include "StdTimer.h"
#include "../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "../../Slayer/Standard/StdColor.h"
#include "gameexec.h"
#include "Manager_Object.h"
#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"
#include "input.h"
#include <dinput.h>
#include "GObjects/ILevelProperties.h"
// Returns the engine interface.
static inline TEInterface* IEngine() { return IStandard->base.pIF; }













// Clears the render timings of one script class. Always returns true, to go on with the next class.
static bool L_ClearProfileRender(TScriptDef* pDef, int depth, void* pAppData)
{
	pDef->m_renderProfile.Reset();
	return true;
}
// Clears the tick timings of one script class, and returns true to go on with the next.
static bool L_ClearProfileTick(TScriptDef* pDef, int depth, void* pAppData)
{
	pDef->m_tickProfile.Reset();
	return true;
}
// Starts at normal speed, not frozen, with the game clocks at zero and the debug stopwatch stopped.
TManager_Time::TManager_Time(TGameStatus* pStatus) : TManager_Base(pStatus) // FUNCTION: SHH 0x1024d9c0
{


	inTimeFreezeMode = false;
	trueElapsedTime = 0.0f;
	modifiedElapsedTime = 0.0f;
	totalElapsedGameTime = 0.0f;
	totalElapsedGameTimeWithPause = 0.0f;
	m_stopwatchRunning = false;
	m_stopwatchStart = 0;
	m_stopwatchLast = 0.0f;
	m_scaleDynamicTarget = 1.0f;
	m_scaleDynamicCur = 1.0f;
	m_scaleDynamicTicks = 0;
	isTimeModified = false;
	m_bOneTickSet = false;
	m_timeScale = 1.0f;
	m_targetTimeScale = 1.0f;
	m_rampUpTicks = 0;
	m_rampDownTicks = 0;
	m_holdTicks = 0;
	m_bDebugTimeStepped = false;


}
TManager_Time::~TManager_Time() // FUNCTION: SHH 0x1024db10
{
}
float TManager_Time::QueryApplyTimescale() // FUNCTION: SHH 0x1024db70
{
	return QueryModifyTimescale() * m_timeScale;
}
float TManager_Time::QueryModifyTimescale() // FUNCTION: SHH 0x1024dba0
{
	float scale = TGame::QueryTimeScale();

	if (IStandard->base.pIF->pDynamicParams->timeScale_fast < 1.0)
		IStandard->base.pIF->pDynamicParams->timeScale_fast = 1.0f;
	if (IStandard->base.pIF->pDynamicParams->timeScale_fast > 10.0)
		IStandard->base.pIF->pDynamicParams->timeScale_fast = 10.0f;
	if (IStandard->base.pIF->pDynamicParams->timeScale_slow < 0.0)
		IStandard->base.pIF->pDynamicParams->timeScale_slow = 0.0f;
	if (IStandard->base.pIF->pDynamicParams->timeScale_slow > 1.0)
		IStandard->base.pIF->pDynamicParams->timeScale_slow = 1.0f;
	if (IEngine()->Input()->DebugKeyState(DIK_ADD))
	{
		scale *= IStandard->base.pIF->pDynamicParams->timeScale_fast;
		ILevelProperties::GetGlobalInstance()->Segment_SkipDebugDelay();
	}

	if (IEngine()->Input()->DebugKeyState(DIK_SUBTRACT))
		scale *= IStandard->base.pIF->pDynamicParams->timeScale_slow;
	if (IEngine()->Input()->DebugKeyState(DIK_MULTIPLY))
		scale = 0.0f;
	return scale;
}
// Returns whether the debug freeze has stopped game time.
bool TManager_Time::IsFrozen() // FUNCTION: SHH 0x1024de30
{
	return inTimeFreezeMode;
}
// Freezes game time or lets it run again. Letting it run also turns off the AI log (logTransInfo).
void TManager_Time::SetFrozen(bool bState) // FUNCTION: SHH 0x1024de50
{
	inTimeFreezeMode = bState;

	if (!bState)
		IStandard->base.pIF->pDynamicParams->logTransInfo = false;
}
// Cancels the hold and ramp-down of the last ScaleTime(). A ramp-up that is still running goes on.
void TManager_Time::ResetTimeScale() // FUNCTION: SHH 0x1024de80
{
	m_rampDownTicks = 0;
	m_holdTicks = 0;
	m_rampDownTicks = 0; // NOTE: Retail clears the ramp-down count twice.
}
// Turns real frame time into game time: caps it at 0.5 s, then applies time scales and the debug freeze.
void TManager_Time::Frame_Enter(float& elapsed) // FUNCTION: SHH 0x1024deb0
{
	totalElapsedGameTimeWithPause += elapsed;

	if (m_rampUpTicks > 0)
	{
		m_timeScale += (m_targetTimeScale - m_timeScale) / (float)m_rampUpTicks;
		--m_rampUpTicks;
	}
	else if (m_holdTicks > 0)
	{
		--m_holdTicks;
		m_timeScale = m_targetTimeScale;
	}
	else if (m_rampDownTicks > 0)
	{
		m_timeScale += (1.0f - m_timeScale) / (float)m_rampDownTicks;
		--m_rampDownTicks;
	}
	else
	{
		m_timeScale = 1.0f;
	}

	float timeScale = QueryModifyTimescale() * m_timeScale;

	if (elapsed > 0.5f)
		elapsed = 0.5f;
	if (elapsed < 0.0f)
		elapsed = 0.0f;

	trueElapsedTime = elapsed;

	if (m_bOneTickSet)
	{
		timeScale = m_fOneTickScale;
		m_bOneTickSet = false;
	}
	else if (isTimeModified || m_scaleDynamicTicks)
	{
		float accumulatedElapse = 0.0f;
		float remainingElapse = elapsed;

		if (m_timeToPop > 0.0f)
		{
			m_timeToPop -= elapsed;
			if (m_timeToPop <= 0.0f)
				ClearTimedTimeScale();
		}

		float tToTick = gGame->m_pManagerObject->QueryTimeToTickSynch();
		float scaleRcp = 1.0f;
		if (m_scaleDynamicCur != 0.0f)
			scaleRcp /= m_scaleDynamicCur;
		else
			scaleRcp = 1e38f;

		while (remainingElapse != 0.0f)
		{
			if (remainingElapse >= tToTick * scaleRcp)
			{
				accumulatedElapse += tToTick;
				remainingElapse -= tToTick * scaleRcp;
			}
			else
			{
				accumulatedElapse += remainingElapse * m_scaleDynamicCur;
				break;
			}

			if (m_scaleDynamicTicks)
			{
				float t = 1.0f / (float)m_scaleDynamicTicks;
				m_scaleDynamicCur = m_scaleDynamicCur * (1.0f - t) + m_scaleDynamicTarget * t;
			}
			else
			{
				m_scaleDynamicCur = m_scaleDynamicTarget;
			}

			if (m_scaleDynamicTicks > 0)
				--m_scaleDynamicTicks;

			if (!isTimeModified && !m_scaleDynamicTicks)
			{
				accumulatedElapse += remainingElapse;
				remainingElapse = 0.0f;
			}

			tToTick = TTickTime::m_tickTime;
		}

		elapsed = accumulatedElapse;
	}

	if (elapsed > 0.5f)
		elapsed = 0.5f;

	elapsed *= timeScale;
	float prePauseElapsed = elapsed;
	float freezeElapsed = 0.0f;

	static bool bFirstFrame = true;
	if (bFirstFrame)
	{
		if (IEngine()->pStaticParams->startPaused)
			inTimeFreezeMode = true;
		bFirstFrame = false;
	}





























	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_DEBUG);
	TTimerManager::PushTimer(__FILE__, __LINE__, "ResetProfilers");
	if (elapsed != 0.0f && !inTimeFreezeMode)
	{
		TScriptDef::ForEachScriptDef(L_ClearProfileTick, 0, 0, 0);
	}

	if (!IEngine()->Input()->DebugKeyState(DIK_LCONTROL) && !IEngine()->Input()->DebugKeyState(DIK_RCONTROL))
	{
		if ((IEngine()->Input()->DebugKeyState(DIK_Z) == 1 || IEngine()->Input()->DebugKeyState(DIK_BACKSLASH) == 1) && !IStandard->base.pIF->lpConsole->GetActive())
		{
			SetFrozen(!IsFrozen());
			if (inTimeFreezeMode)
			{
				freezeElapsed = gGame->m_pManagerObject->QueryTimeToTickSynch();
				freezeElapsed -= 0.000001f;
			}
		}
	}

	if (elapsed != 0.0f && !inTimeFreezeMode)
	{
		TScriptDef::ForEachScriptDef(L_ClearProfileRender, 0, 0, 0);
	}















	TTimerManager::PopTimer(__FILE__, __LINE__);
	TTimerManager::PopGroup(TIMERCAT_DEBUG);

	m_bDebugTimeStepped = false;
	if (inTimeFreezeMode)
	{
		if (IEngine()->Input()->DebugKeyState(DIK_RBRACKET) == 1)
		{
			freezeElapsed += TTickTime::m_tickTime;
			m_bDebugTimeStepped = true;
		}
		elapsed = freezeElapsed;
		if (elapsed < 0.0f)
			elapsed = 0.0f;
	}





	ASSERT(elapsed >= 0.0f);
	totalElapsedGameTime += elapsed;
	modifiedElapsedTime = elapsed;
}
// Does nothing: game time can't be moved forward by hand.
void TManager_Time::Advance_GameElapsed(float t) // FUNCTION: SHH 0x1024e8b0
{




}
// Drops the last pushed time scale and ends its countdown. Nothing starts such a countdown.
void TManager_Time::ClearTimedTimeScale() // FUNCTION: SHH 0x1024e8c0
{
	TimeScalePop(m_lastInterpTicks);
	m_timeToPop = 0.0f;
}
// Changes speed over rampUpTicks frames, stays for holdTicks, then returns to normal over rampDownTicks.
void TManager_Time::ScaleTime(float scale, int rampUpTicks, int holdTicks, int rampDownTicks) // FUNCTION: SHH 0x1024e8f0
{
	m_targetTimeScale = scale;
	m_rampUpTicks = rampUpTicks;
	m_holdTicks = holdTicks;
	m_rampDownTicks = rampDownTicks;
}
// Gives real-time objects the time that slow motion took away, and runs the semicolon-key stopwatch.
void TManager_Time::Frame_Tick(float elapsed) // FUNCTION: SHH 0x1024e930
{
	float trueElapsed = GetTrueElapsed();
	float additionalElapsed = trueElapsed - elapsed;
	if (additionalElapsed > 0.0)
		gGame->m_pManagerObject->AdditionalGameObjectTick(additionalElapsed);
	if (IEngine()->Input()->DebugKeyState(DIK_SEMICOLON) == 1 && !IStandard->base.pIF->lpConsole->GetActive())
	{
		if (IEngine()->Input()->DebugKeyState(DIK_LCONTROL))
		{

			m_stopwatchRunning = false;

			m_stopwatchLast = 0.0f;

		}
		else
		{
			if (m_stopwatchRunning)

				m_stopwatchLast = TTimerManager::GetClocksDeltaAndConvertMs(m_stopwatchStart);
			else
			{
				m_stopwatchStart = TTimerManager::GetClocks();
				m_stopwatchLast = 0.0f;
			}
			m_stopwatchRunning = !m_stopwatchRunning;
		}
	}
}
// Shows the debug stopwatch in seconds at the top left, while it runs or holds a stopped time.
void TManager_Time::Frame_PostRender() // FUNCTION: SHH 0x1024eaf0
{
	if (m_stopwatchRunning || m_stopwatchLast != 0.0)
	{

		float time;


		if (m_stopwatchRunning)

			time = TTimerManager::GetClocksDeltaAndConvertMs(m_stopwatchStart);

		else
			time = m_stopwatchLast;

		TString display("Time : %8.2f", time * 0.001f);

		int displayWidth = static_cast<int>(TRndFont::GetASCIIStringWidth(0, *display, 0.5f));
		int displayHeight = static_cast<int>(TRndFont::GetHeight(0, 0.5f));

		TRnd2DPrim::Rectangle(TRectangle(10.0f, 10.0f, displayWidth + 10, displayHeight + 10), true, TColor(255, 0, 0, 0), true, 0.0f, false, -1);
		TRndFont::DrawASCIIString(15.0f, 15.0f, *display, TColor(255, 255, 255, 255), 0.5f, 0.5f, -1, -1);
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1024f170 ??_GTManager_Time@@UAEPAXI@Z
