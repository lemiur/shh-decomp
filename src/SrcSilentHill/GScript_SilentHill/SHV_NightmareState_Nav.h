#ifndef SHV_NIGHTMARESTATE_NAV_H
#define SHV_NIGHTMARESTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../Slayer/Standard/StdMathTrig.h"

template <class T>
struct TScriptState_nightmare_navigation : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 1,
	};

	TScriptState_nightmare_navigation(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "nightmare_navigation", 0x10000000, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.Nav_Reset();
		c.DisableHeadTracking();
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.Nav_Reset();
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		if (!(c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max))
			c.Blend(c.sOmni_Walk, c.Walk_Anim_Start_Frame, 15, false);
		else
			c.Blend(c.sOmni_Run, c.Run_Anim_Start_Frame, 15, false);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		if (this == c.GetCurrentState())
		{
			if (c.nav_State == WALKING)
			{
				if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 180.0f))
					return false;
			}
			return (c.rLastNavX != 0.0f || c.rLastNavZ != 0.0f);
		}
		return (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f));
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		{
			c.Nav_UpdateFootsteps();
			const bool bRunning = (c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min)
				? (MathMax(c.rLastNavX, c.rLastNavZ) >= c.Run_Stick_Min)
				: (c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max);
			short sTargetSequence = bRunning ? c.sOmni_Run : c.sOmni_Walk;
			int iStartFrame = bRunning ? c.Run_Anim_Start_Frame : c.Walk_Anim_Start_Frame;
			if (!c.IsCurSequence(sTargetSequence))
				c.Blend(sTargetSequence, iStartFrame, 15, false);
			c.nav_State = bRunning ? RUNNING : WALKING;
			c.Nav_UpdateStickControl();
		}
	}

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
	}
};

#endif
