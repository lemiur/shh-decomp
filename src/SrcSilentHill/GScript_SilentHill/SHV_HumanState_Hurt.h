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

template <class T>
void TScriptState_hurt_nav<T>::ExecuteNavigation(float elapsed)
{
	T& c = *this->m_character;
	{
		if (!c.Hud_IsCombatWheelDisabled() && c.IsInInfoBound(3, NULL, NULL, NULL))
			c.Hud_DisableCombatWheel(true);

		if (c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min)
		{
			if (!c.IsCurSequence(c.sIdle) && !c.IsCurSequence(c.sIdle_Look) && !c.IsCurSequence(c.sIdle_Hurt) && !c.IsCurSequence(c.sIdle_Look_Hurt) && !(c.IsCurSequence(c.sOmni_Wade) && c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min))
				c.bIdle_FirstTime = true;
			c.nav_State = IDLING;
			c.Nav_ClearDecel();
			c.Idle_UpdateState();
			return;
		}

		const bool bDodgeRolling = c.Nav_DefenseValid() && c.gbCommand_WasOn(6, 20, 0, 2) && !(c.giCommand_On(10, 0) > 0) && !c.Swarm_IsAnyAttachmentPointOccupied() ? true : false;
		short sTargetSequence = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 220.0f) ? c.sOmni_NavF_Hurt : c.sOmni_NavB_Hurt;
		int iStartTick = 13;
		int iBlendTicks = 10;

		if (bDodgeRolling)
		{
			if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f))
				sTargetSequence = sq_idx_DodgeRoll_Forward;
			else if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f))
				sTargetSequence = sq_idx_DodgeRoll_Backward;
			else if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 90.0f))
				sTargetSequence = sq_idx_DodgeRoll_Left;
			else if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f))
				sTargetSequence = sq_idx_DodgeRoll_Right;

			iStartTick = 5;
			iBlendTicks = 5;

			c.Tween(sTargetSequence, iStartTick, iBlendTicks, false);
			return;
		}
		else if (c.IsCurSequence(c.sOmni_NavF_Hurt) || c.IsCurSequence(c.sOmni_NavB_Hurt))
		{
			const int iSequenceTick = c.Sequence_GetTick(0);

			const bool bOnRightFoot = (iSequenceTick >= 25 && iSequenceTick <= 35) ? true : false;
			const bool bOnLeftFoot = (iSequenceTick >= 70 && iSequenceTick <= 80) ? true : false;
			const bool bReadyToSwitch = (bOnRightFoot || bOnLeftFoot) ? true : false;

			if (bReadyToSwitch && !c.tNavSwitchTimer && !c.IsCurSequence(sTargetSequence))
			{
				c.tNavSwitchTimer = 30;
				iStartTick = iSequenceTick;
				iBlendTicks = 18;
			}
			else
			{
				sTargetSequence = c.CurSequence_GetIndex();
			}
		}

		if (!c.IsCurSequence(sTargetSequence))
			c.Blend(sTargetSequence, iStartTick, iBlendTicks, false);

		const bool bRunning = (c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max || MathMax(MAbs(c.rLastNavX), MAbs(c.rLastNavZ)) >= c.Walk_Stick_Max) && (c.bBump_DetectionAllowed ? c.bBump_AllowNav : 1) ? true : false;

		c.nav_State = bRunning ? RUNNING : WALKING;
		c.IntendedBlendRatio = bRunning ? 1.0f : 0.0f;

		c.Nav_UpdateStickControl();
	}
}

#endif
