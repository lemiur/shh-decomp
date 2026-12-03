#ifndef SHV_PYRHEADSTATE_NAV_H
#define SHV_PYRHEADSTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_pyramidhead_navigation : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 1,
	};

	TScriptState_pyramidhead_navigation(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "pyramidhead_navigation", 0x10000000, score)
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
		c.nav_State = WALKING;
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.Nav_Reset();
		c.Anim_Translate(true, false, true);
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		{
			short sTargetSequence = sq_idx_PH_2Hand_Idle;
			if (!c.IsCurSequence(sTargetSequence))
				c.Blend(sTargetSequence, 0, 10, false);
		}
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		if (this == c.GetCurrentState())
		{
			const bool bPlayerIdleTurn = (c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min)
				&& !(c.replicatedControls.ctrlCameraSpeed <= 0.1f);
			const bool bAIIdleTurn = !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min)
				&& !(STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f));
			if (c.Player_Controlled() ? bPlayerIdleTurn : bAIIdleTurn)
				return false;
			return MathMax(MAbs(c.rLastNavX), MAbs(c.rLastNavZ)) != 0.0f;
		}
		return (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f));
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		{
			c.Nav_UpdateFootsteps();
			if (MAbs(c.Target_Angle(0)) > 15.0f)
			{
				c.Rotate_TowardsFacing(c.IntendedFacingDir(), c.GetTurnSpeed(), false, false);
			}

			short sTargetSequence = sq_idx_PH_RunF;
			if (c.bPyramidHeadJog)
			{
				sTargetSequence = sq_idx_PH_JogF;
			}
			else if (c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Min && c.replicatedControls.ctrlSpeed < c.Walk_Stick_Max)
			{
				sTargetSequence = sq_idx_PH_WalkF;
			}
			else
			{
				sTargetSequence = sq_idx_PH_RunF;
			}

			if (!c.IsCurSequence(sTargetSequence))
				c.Blend(sTargetSequence, 0, 15, false);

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
