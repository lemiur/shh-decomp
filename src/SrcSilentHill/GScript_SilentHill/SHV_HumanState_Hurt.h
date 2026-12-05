#ifndef SHV_HUMANSTATE_HURT_H
#define SHV_HUMANSTATE_HURT_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_hurt_nav : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 2,
	};

	TScriptState_hurt_nav(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "hurt_nav", 0x10000000, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		if (c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min)
		{
			c.bIdle_FirstTime = true;
			c.nav_State = IDLING;
		}
		c.Nav_Reset();
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.IntendedBlendRatio = 0.0f;
		c.ActualBlendRatio = 0.0f;
		if (c.Hud_IsCombatWheelDisabled())
			c.Hud_DisableCombatWheel(false);
		c.Nav_Reset();
	}

	virtual void SetAnim();

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		if (c.bIdleOnly)
			return false;
		return c.Nav_HurtStateNeeded();
	}

	virtual void ExecuteNavigation(float elapsed);

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		if (c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0))
			c.SwitchState(0, false);
	}
};

template <class T>
void TScriptState_hurt_nav<T>::SetAnim()
{
	T& c = *this->m_character;
	if (c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min)
	{
		c.bIdle_FirstTime = true;
		c.nav_State = IDLING;
		c.Idle_UpdateState();
	}
	else
	{
		short sBlendSeq = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 220.0f) ? c.sOmni_NavF_Hurt : c.sOmni_NavB_Hurt;
		int iStartFrame = 13;
		c.Blend(sBlendSeq, iStartFrame, 10, false);
		bool bBumpAllowsNav = c.bBump_DetectionAllowed ? c.bBump_AllowNav : 1;
		bool bRunning = c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max || MathMax(MAbs(c.rLastNavX), MAbs(c.rLastNavZ)) >= c.Walk_Stick_Max ? true : false;
		c.nav_State = bRunning ? RUNNING : WALKING;
		c.IntendedBlendRatio = bRunning ? 1.0f : 0.0f;
		c.Nav_UpdateStickControl();
	}
}

#endif
