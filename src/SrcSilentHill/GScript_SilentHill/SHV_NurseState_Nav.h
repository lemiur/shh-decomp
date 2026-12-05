#ifndef SHV_NURSESTATE_NAV_H
#define SHV_NURSESTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../SrcCore/GCore/AIBrain.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_nurse_navigation : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 1,
	};

	TScriptState_nurse_navigation(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "nurse_navigation", 0x10000000, score)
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
		c.tAnimSpeedTimer = 0;
		c.nav_State = WALKING;
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.Nav_Reset();
		c.Anim_Translate(true, false, true);
		c.tAnimSpeedTimer = 0;
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		{
			short sTargetSequence = sq_idx_Nurse_Idle;
			int iStartFrame = 0;
			int iBlendFrames = 10;
			c.Nav_SelectIdleSequence(sTargetSequence, iStartFrame, iBlendFrames);
			if (!c.IsCurSequence(sTargetSequence))
				c.Blend(sTargetSequence, iStartFrame, iBlendFrames, false);
		}
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		{
			const bool bIsAware = c.AI_GetBrain().Get_Awareness() > AWARE_Relaxed || c.AI_GetDestinationHint() > 0;
			const bool bAIIdleTurn = !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min)
				&& !(STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f));
			if ((!c.Player_Controlled() || c.GetID() != c.GetPlayerID()) && c.AI_GetCurrentActionID(0) == 0)
				return false;
			if (c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min)
				return false;
			return !bAIIdleTurn && bIsAware;
		}
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		{
			int iStartFrame = 0;
			int iBlendFrames = 10;
			c.Nav_UpdateFootsteps();

			const bool bWalking = (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min))
				&& (c.IsCurSequence(sq_idx_Nurse_WalkF_1) || c.IsCurSequence(sq_idx_Nurse_WalkF_2) || c.IsCurSequence(sq_idx_Nurse_WalkF_3));

			short sTargetSequence = sq_idx_Nurse_Idle;
			c.Nav_SelectIdleSequence(sTargetSequence, iStartFrame, iBlendFrames);

			if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min))
			{
				c.Nav_SelectWalkSequence(sTargetSequence, iStartFrame, iBlendFrames);
				if (c.tAnimSpeedTimer == 0)
				{
					c.Run_Anim_Speed_Min = 1.3f;
					c.Run_Anim_Speed_Max = 1.3f;
				}
				else if (c.tAnimSpeedTimer > 20 && c.tAnimSpeedTimer < 30)
				{
					c.Run_Anim_Speed_Min = 1.0f;
					c.Run_Anim_Speed_Max = 1.0f;
				}
				else if (c.tAnimSpeedTimer > 30 && c.tAnimSpeedTimer < 60)
				{
					c.Run_Anim_Speed_Min = 1.15f;
					c.Run_Anim_Speed_Max = 1.15f;
				}
				else
				{
					c.tAnimSpeedTimer = 0;
				}

				if (!c.IsCurSequence(sTargetSequence) && !bWalking)
					c.Blend(sTargetSequence, iStartFrame, iBlendFrames, false);

				c.Nav_UpdateStickControl();
			}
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
