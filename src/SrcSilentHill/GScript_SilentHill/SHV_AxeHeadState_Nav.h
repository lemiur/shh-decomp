#ifndef SHV_AXEHEADSTATE_NAV_H
#define SHV_AXEHEADSTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_axehead_navigation : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 1,
	};

	TScriptState_axehead_navigation(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "axehead_navigation", 0x10000000, score)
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
		c.SoundPlay(c.sfxSlurp, 1.0f);
		c.SoundPlay(c.sfxBreathLong, 1.0f);
		c.nav_State = WALKING;
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.Nav_Reset();
		c.Anim_Translate(true, false, true);
		c.SoundStop(c.sfxSlurp);
		c.SoundStop(c.sfxBreathLong);
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		{
			short sTargetSequence = sq_idx_AxeHead_Idle;
			if (!c.Nav_SelectWalkSequence(sTargetSequence))
				sTargetSequence = sq_idx_AxeHead_RunF;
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
			const float bInnerRunDist = 200.0f;
			const float bOuterRunDist = (float)(bInnerRunDist + 100.0);
			const bool bNeedToBeWalking = (c.nav_State == RUNNING && c.rBrainDistToEnemy < bInnerRunDist);
			const bool bNeedToBeRunning = (c.nav_State == WALKING && c.rBrainDistToEnemy > bOuterRunDist);
			if (bNeedToBeWalking)
				c.nav_State = WALKING;
			else if (bNeedToBeRunning)
				c.nav_State = RUNNING;

			TBitField<96> bf;
			bf.Set(_sqcat_attack);
			bf.Set(_sqcat_reaction);
			bf.Set(_sqcat_grab);
			bf.Set(_sqcat_grabreact);
			bf.Set(_sqcat_block);
			bf.Set(_sqcat_counter);
			if (c.IsSqCat(bf, 0))
				return;

			const bool bWalking = (c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Min && c.replicatedControls.ctrlSpeed < c.Walk_Stick_Max)
				&& (c.IsCurSequence(sq_idx_AxeHead_WalkF_1) || c.IsCurSequence(sq_idx_AxeHead_WalkF_2) || c.IsCurSequence(sq_idx_AxeHead_WalkF_3) || c.IsCurSequence(sq_idx_AxeHead_WalkF_4));
			const bool bNeedWalkSeq = (c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Min && c.replicatedControls.ctrlSpeed < c.Walk_Stick_Max)
				&& !c.IsCurSequence(sq_idx_AxeHead_WalkF_1) && !c.IsCurSequence(sq_idx_AxeHead_WalkF_2) && !c.IsCurSequence(sq_idx_AxeHead_WalkF_3) && !c.IsCurSequence(sq_idx_AxeHead_WalkF_4);

			short sTargetSequence = sq_idx_AxeHead_Idle;
			if (c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max)
				sTargetSequence = sq_idx_AxeHead_RunF;
			else if (bNeedWalkSeq)
				c.Nav_SelectWalkSequence(sTargetSequence);

			if (!c.IsCurSequence(sTargetSequence) && !bWalking)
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
