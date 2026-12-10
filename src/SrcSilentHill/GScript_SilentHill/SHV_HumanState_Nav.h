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
	{ // RULE-EXCEPTION: R17, the Xbox 360 debug symbols record these navigation decisions in a separate block.
		const bool bBumpAllowNav = c.bBump_DetectionAllowed ? c.bBump_AllowNav : 1;
		const bool bAllowState = !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) && !c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0) && bBumpAllowNav ? true : false;
		const bool bDecelFromState = this == c.GetCurrentState() && MathMax(MAbs(c.rLastNavX), MAbs(c.rLastNavZ)) != 0.0f ? true : false;
		return bAllowState || bDecelFromState;
	}
}

template <class T>
void TScriptState_navigation<T>::SetAnim()
{
	T& c = *this->m_character;
	c.Blend(STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 220.0f) ? c.sOmni_NavF : c.sOmni_NavB, 13, c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0) ? 5 : 10, false);
	{ // RULE-EXCEPTION: R17, the Xbox 360 debug symbols place the locomotion decisions in this block.
		const bool bRunning = c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max || MathMax(MAbs(c.rLastNavX), MAbs(c.rLastNavZ)) >= c.Walk_Stick_Max ? true : false;
		const bool bSwarmObscures = (c.Swarm_IsBugOnAttachment(3) || c.Swarm_IsBugOnAttachment(5)) && (c.Swarm_IsBugOnAttachment(4) || c.Swarm_IsBugOnAttachment(6)) ? true : false;
		c.nav_State = bRunning && !bSwarmObscures ? RUNNING : (c.InShallowLiquid() ? SPLASHING : WALKING);
		c.IntendedBlendRatio = bRunning && !bSwarmObscures ? 1.0f : 0.0f;
		c.Nav_UpdateStickControl();
	}
}
























template <class T>
void TScriptState_navigation<T>::ExecuteNavigation(float elapsed)
{
	T& c = *this->m_character;
	{
		const bool bBumpAllowNav = c.bBump_DetectionAllowed ? c.bBump_AllowNav : 1;
		const bool bSwarmObscures = (c.Swarm_IsBugOnAttachment(3) || c.Swarm_IsBugOnAttachment(5)) && (c.Swarm_IsBugOnAttachment(4) || c.Swarm_IsBugOnAttachment(6)) ? true : false;
		const bool bDodgeRolling = bBumpAllowNav && c.Nav_DefenseValid() && c.gbCommand_WasOn(6, 20, 0, 2) && !(c.giCommand_On(10, 0) > 0) && !c.Swarm_IsAnyAttachmentPointOccupied() ? true : false;

		short targetSeq = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 220.0f) ? c.sOmni_NavF : c.sOmni_NavB;

		int iStartTick = 0;
		int iBlendTicks = 10;

		bool bReadyToSwitch = true;

		if (bDodgeRolling)
		{
			if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f))
				targetSeq = sq_idx_DodgeRoll_Forward;
			else if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f))
				targetSeq = sq_idx_DodgeRoll_Backward;
			else if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 90.0f))
				targetSeq = sq_idx_DodgeRoll_Left;
			else if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f))
				targetSeq = sq_idx_DodgeRoll_Right;

			iStartTick = 5;
			iBlendTicks = 5;
		}
		else
		{
			iStartTick = c.Sequence_GetTick(0);
			iBlendTicks = 18;

			const bool bOnRightFoot = (iStartTick >= 25 && iStartTick <= 35) ? true : false;
			const bool bOnLeftFoot = (iStartTick >= 70 && iStartTick <= 80) ? true : false;

			bReadyToSwitch = (bOnRightFoot || bOnLeftFoot) && !c.tNavSwitchTimer;
		}

		if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) && bReadyToSwitch && !c.IsCurSequence(targetSeq))
		{
			if (c.bNeedStateEquipTrans)
			{
				c.bNeedStateEquipTrans = false;
				iBlendTicks = 10;
			}

			if (bDodgeRolling)
				c.Tween(targetSeq, iStartTick, iBlendTicks, false);
			else
			{
				c.tNavSwitchTimer = 30;
				c.Blend(targetSeq, iStartTick, iBlendTicks, false);
			}
		}

		const bool bRunning = (c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max || MathMax(MAbs(c.rLastNavX), MAbs(c.rLastNavZ)) >= c.Walk_Stick_Max) && bBumpAllowNav ? true : false;

		c.nav_State = bRunning && !bSwarmObscures ? RUNNING : (c.InShallowLiquid() ? SPLASHING : WALKING);
		c.IntendedBlendRatio = bRunning && !bSwarmObscures ? 1.0f : 0.0f;

		if (!c.IsSqCat(_sqcat_dodge, -1))
			c.Nav_UpdateStickControl();
























		ASSERT(c.GetElapsed() == elapsed);
	}
}

#endif
