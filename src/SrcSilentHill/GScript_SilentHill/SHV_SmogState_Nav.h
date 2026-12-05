#ifndef SHV_SMOGSTATE_NAV_H
#define SHV_SMOGSTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_smog_nav : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 1,
	};

	TScriptState_smog_nav(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "smog_nav", 0x10000000, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.nav_State = WALKING;
		c.Nav_Reset();
		c.DisableHeadTracking();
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
		c.Blend(c.Nav_GetRandom_Walk(true), 0, 10, true);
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
		c.Nav_UpdateFootsteps();
		c.Nav_UpdateStickControl();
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
