#include "RenderAPI.h"
#include "SHV_IScreenFilterMgr.h"
#include "InstanceManager.h"
#include "GOTypes.h"
#include "Scene/RndScene.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "SHV_CharClassNames.h"
// The timer group is named for its owner.
enum { SCREEN_FILTER_TIMER_GROUP = 21 };
#include "StdAssert.h"












INSTANCE_IMPLEMENT(IScreenFilterMgr, IObject) // FUNCTION: SHH 0x10edf3f0 // FUNCTION: SHH 0x10edf400 // FUNCTION: SHH 0x10edf410 // FUNCTION: SHH 0x10edf420 // FUNCTION: SHH 0x10edf430


// Registers as a singleton that ticks all the time and never sleeps.
IScreenFilterMgr::IScreenFilterMgr() // FUNCTION: SHH 0x10edf470
{
	managerFlags |= MANAGERFLAG_SINGLETON;
	managerFlags |= MANAGERFLAG_UNK8;
	Sleep_Allow(false);
	m_timerGroup = SCREEN_FILTER_TIMER_GROUP;
}


// Nothing to release beyond the members.
IScreenFilterMgr::~IScreenFilterMgr() // FUNCTION: SHH 0x10edf500
{
}


// Sets up the base object and starts with no filter on the screen.
bool IScreenFilterMgr::Init() // FUNCTION: SHH 0x10edf520
{
	bool bSuccess = true;

	bSuccess = bSuccess && Parent::Init();

	m_bActive = false;

	return bSuccess;
}

// Covers the screen with a color for the given number of seconds, which includes both fades. If a filter is
// still running, it blends over from the color shown last.
void IScreenFilterMgr::SetScreenFilter(const TRGBA& color, float time_overall_including_in_out, float time_fadein, float time_fadeout) // FUNCTION: SHH 0x10edf570
{
	ASSERT(time_fadein >= 0);
	ASSERT(time_fadeout >= 0);
	ASSERT(time_overall_including_in_out >= (time_fadein + time_fadeout));

	m_bActive = true;

	if (m_timeRemaining > 0.0f)
	{
		m_color_at_start = m_color_lastcomputed;
	}
	else
	{
		m_color_at_start = color;
		m_color_at_start.a = 0.0f;
	}

	m_color_target = color;
	m_timeRemaining = time_overall_including_in_out;
	m_timeTotal = time_overall_including_in_out;
	m_timeFadein = time_fadein;
	m_timeFadeout = time_fadeout;
}

// Ends the current filter at once, without fading it out.
void IScreenFilterMgr::StopScreenFilter() // FUNCTION: SHH 0x10edf710
{
	m_timeRemaining = 0.0f;
}


// Counts down the time that the filter has left.
void IScreenFilterMgr::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10edf730
{
	Parent::Tick(params);
	m_timeRemaining -= params.elapsed;

}

// Works out the faded color for this frame and draws it over the whole screen while a filter is active.
void IScreenFilterMgr::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x10edf770
{
	if (!m_bActive)
	{
		return;
	}

	m_color_lastcomputed = TRGBA(0.0f, 0.0f, 0.0f, 0.0f);

	if (m_timeRemaining > 0.0f)
	{

		if (m_timeRemaining < m_timeFadeout)
		{
			ASSERT(m_timeFadeout > 0);
			m_color_lastcomputed = m_color_target * (m_timeRemaining / m_timeFadeout);
		}
		else if (m_timeFadein > 0.0f && (m_timeTotal - m_timeRemaining) < m_timeFadein)
		{
			float t = (m_timeTotal - m_timeRemaining) / m_timeFadein;
			m_color_lastcomputed = m_color_target * t + m_color_at_start * (1.0f - t);
		}
		else
		{
			m_color_lastcomputed = m_color_target;
		}
	}
	else
	{
		m_bActive = false;
	}

	TRnd2DPrim::FullScreenRectangle(TColor(m_color_lastcomputed), true, 0.0f, true, TRndScene::GetDefaultUI2DListID());
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10edfd20 ??_GIScreenFilterMgr@@UAEPAXI@Z
// FUNCTION: SHH 0x10ee00b0 ??_G?$TScriptDefTemplate@UIScreenFilterMgr@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10edfd60
// FUNCTION: SHH 0x10edfee0
// FUNCTION: SHH 0x10edff10
