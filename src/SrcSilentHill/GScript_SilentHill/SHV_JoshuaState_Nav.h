#ifndef SHV_JOSHUASTATE_NAV_H
#define SHV_JOSHUASTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../SrcCore/GCore/AIBrain.h"

template <class T>
struct TScriptState_joshua_nav : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 1,
	};

	TScriptState_joshua_nav(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "joshua_nav", 0x10000000, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.nav_State = RUNNING;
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
			short sTargetSequence = c.sIdle;
			if (!c.IsCurSequence(sTargetSequence))
				c.Blend(sTargetSequence, 0, 10, false);
		}
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		if (this == c.GetCurrentState())
		{
			const bool bPlayerIdleTurn = c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min && !(c.replicatedControls.ctrlCameraSpeed <= 0.1f);
			const bool bAIIdleTurn = !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) && !(STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f));
			if (c.Player_Controlled() ? bPlayerIdleTurn : bAIIdleTurn)
				return false;
			return MathMax(MathAbs(c.rLastNavX), MathAbs(c.rLastNavZ)) != 0.0;
		}
		return STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f);
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		c.Nav_UpdateFootsteps();
	}

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
		{
			const TVector& movedir = c.AI_GetBrain().Get_MoveDir();
			c.Rotate_TowardsFacing(movedir, c.GetTurnSpeed(), false, false);
			short sTargetSequence = c.sOmni_NavF;
			if (c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max)
				sTargetSequence = c.sOmni_Run;
			if (!c.IsCurSequence(sTargetSequence))
				c.Blend(sTargetSequence, 0, 15, false);
			c.Nav_UpdateStickControl();
		}
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
	}
};

#endif
