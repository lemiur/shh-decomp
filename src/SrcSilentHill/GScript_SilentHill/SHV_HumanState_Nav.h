#ifndef SHV_HUMANSTATE_NAV_H
#define SHV_HUMANSTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_navigation : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 1,
	};

	TScriptState_navigation(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "navigation", 0x10000000, score)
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
		c.tPitchRestoreTimer = 0;
		c.tPitchResetTimer = 130;
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.IntendedBlendRatio = 0.0f;
		c.ActualBlendRatio = 0.0f;
		c.Nav_Reset();
		c.tPitchRestoreTimer = 0;
		c.tPitchResetTimer = 0;
	}

	virtual void SetAnim();

	virtual bool ScoreControl();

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
bool TScriptState_navigation<T>::ScoreControl()
{
	T& c = *this->m_character;
	if (c.bIdleOnly)
		return false;
	{
		bool bBumpAllowsNav = c.bBump_DetectionAllowed ? c.bBump_AllowNav : 1;
		bool bStickNav = !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) && !c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0) && bBumpAllowsNav ? true : false;
		bool bDecelerating = this == c.GetCurrentState() && MathMax(MAbs(c.rLastNavX), MAbs(c.rLastNavZ)) != 0.0f ? true : false;
		return bStickNav || bDecelerating;
	}
}

template <class T>
void TScriptState_navigation<T>::SetAnim()
{
	T& c = *this->m_character;
	c.Blend(STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 220.0f) ? c.sOmni_NavF : c.sOmni_NavB, 13, c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0) ? 5 : 10, false);
	{
		bool bRunning = c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max || MathMax(MAbs(c.rLastNavX), MAbs(c.rLastNavZ)) >= c.Walk_Stick_Max ? true : false;
		bool bBugged = (c.Swarm_IsBugOnAttachment(3) || c.Swarm_IsBugOnAttachment(5)) && (c.Swarm_IsBugOnAttachment(4) || c.Swarm_IsBugOnAttachment(6)) ? true : false;
		c.nav_State = bRunning && !bBugged ? RUNNING : (c.InShallowLiquid() ? SPLASHING : WALKING);
		c.IntendedBlendRatio = bRunning && !bBugged ? 1.0f : 0.0f;
		c.Nav_UpdateStickControl();
	}
}

#endif
