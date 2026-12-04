#include "Manager_Time.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdSimple.h"
struct TScriptDef;
#include "StdDynArray.hpp"

#include "StdTimer.h"
#include "../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "../../Slayer/Standard/StdColor.h"
#include "gameexec.h"
#include "Manager_Object.h"
#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"
#include "../../Slayer/Engine/eShellManager/input/input.h"
#include <dinput.h>
#include "GObjects/ILevelProperties.h"














// static bool L_ClearProfileRender(TScriptDef* pDef, int depth, void* pAppData) // The PC callback body remains to recover.
// {


// }


// static bool L_ClearProfileTick(TScriptDef* pDef, int depth, void* pAppData) // The PC callback body remains to recover.
// {


// }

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
float TManager_Time::QueryModifyTimescale() // STUB: SHH 0x1024dba0 // Retail expands DebugKeyState and GetGlobalInstance at these call sites.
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
	if (IStandard->base.pIF->Input()->DebugKeyState(DIK_ADD))
	{
		scale *= IStandard->base.pIF->pDynamicParams->timeScale_fast;
		ILevelProperties::GetGlobalInstance()->Segment_SkipDebugDelay();
	}

	if (IStandard->base.pIF->Input()->DebugKeyState(DIK_SUBTRACT))
		scale *= IStandard->base.pIF->pDynamicParams->timeScale_slow;
	if (IStandard->base.pIF->Input()->DebugKeyState(DIK_MULTIPLY))
		scale = 0.0f;
	return scale;
}

bool TManager_Time::IsFrozen() // FUNCTION: SHH 0x1024de30
{
	return inTimeFreezeMode;
}

void TManager_Time::SetFrozen(bool bState) // FUNCTION: SHH 0x1024de50
{
	inTimeFreezeMode = bState;

	if (!bState)
		IStandard->base.pIF->pDynamicParams->logTransInfo = false;
}

void TManager_Time::ResetTimeScale() // FUNCTION: SHH 0x1024de80
{
	m_rampDownTicks = 0;
	m_holdTicks = 0;
	m_rampDownTicks = 0; // NOTE: Retail clears the ramp-down count twice.
}

// void TManager_Time::Frame_Enter(float& elapsed) // STUB: SHH 0x1024deb0 // Needs frame-entry timing and debug input logic.
// {








































































































































































































// }

void TManager_Time::Advance_GameElapsed(float t) // FUNCTION: SHH 0x1024e8b0
{




}

void TManager_Time::ClearTimedTimeScale() // FUNCTION: SHH 0x1024e8c0
{
	TimeScalePop(m_lastInterpTicks);
	m_timeToPop = 0.0f;
}

void TManager_Time::ScaleTime(float scale, int rampUpTicks, int holdTicks, int rampDownTicks) // FUNCTION: SHH 0x1024e8f0
{
	m_targetTimeScale = scale;
	m_rampUpTicks = rampUpTicks;
	m_holdTicks = holdTicks;
	m_rampDownTicks = rampDownTicks;
}

void TManager_Time::Frame_Tick(float elapsed) // STUB: SHH 0x1024e930 // VC8 emits DebugKeyState calls where retail expands the helper.
{
	float trueElapsed = GetTrueElapsed();
	float additionalElapsed = trueElapsed - elapsed;
	if (additionalElapsed > 0.0)
		gGame->m_pManagerObject->AdditionalGameObjectTick(additionalElapsed);
	if (IStandard->base.pIF->Input()->DebugKeyState(DIK_SEMICOLON) == 1 && !IStandard->base.pIF->lpConsole->GetActive())
	{
		if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LCONTROL))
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
