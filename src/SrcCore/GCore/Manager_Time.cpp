#include "Manager_Time.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdSimple.h"
struct TScriptDef;


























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
TManager_Time::~TManager_Time() // STUB: SHH 0x1024db10 // The generated destructor differs in extent and in the base cleanup sequence.
{
}
float TManager_Time::QueryApplyTimescale() // FUNCTION: SHH 0x1024db70
{
	return QueryModifyTimescale() * m_timeScale;
}
// float TManager_Time::QueryModifyTimescale() // STUB: SHH 0x1024dba0 // Needs dynamic scale interpolation and stack selection.
// {





















// }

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

void TManager_Time::ClearTimedTimeScale() // STUB: SHH 0x1024e8c0 // The timer reset differs in instruction selection and extent.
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

// void TManager_Time::Frame_Tick(float elapsed) // STUB: SHH 0x1024e930 // Needs per-frame elapsed time tracking.
// {



























// }

// void TManager_Time::Frame_PostRender() // STUB: SHH 0x1024eaf0 // Needs post-render stopwatch and debug display logic.
// {





















// }


// Compiler-generated in this object:
// FUNCTION: SHH 0x1024f170 ??_GTManager_Time@@UAEPAXI@Z
