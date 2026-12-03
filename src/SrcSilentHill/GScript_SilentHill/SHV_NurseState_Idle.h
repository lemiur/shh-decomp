#ifndef SHV_NURSESTATE_IDLE_H
#define SHV_NURSESTATE_IDLE_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../SrcCore/GCore/AIBrain.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_nurse_idle : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 0,
	};

	TScriptState_nurse_idle(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "nurse_idle", 1, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.nav_State = IDLING;
		c.tAnimSpeedTimer = 0;
		c.DisableHeadTracking();
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.tAnimSpeedTimer = 0;
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		c.Blend(c.sIdle, 0, 15, true);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		return true;
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		{
			short sTargetSequence = c.sIdle;
			int iStartFrame = 0;
			int iBlendFrames = 10;

			if (c.Nurse_Idle_SelectTurnSequence(sTargetSequence))
			{
				c.Nav_UpdateRotation();
				if (!c.IsCurSequence(sTargetSequence))
					c.Blend(sTargetSequence, iStartFrame, iBlendFrames, false);
				return;
			}

			if (c.AI_GetBrain().Get_Awareness() > AWARE_Relaxed)
			{
				c.Nav_SelectIdleSequence(sTargetSequence, iStartFrame, iBlendFrames);
				c.bPoseSelected = false;
				c.bCooldownPose = false;
			}
			else if (c.bCooldown && c.Idle_SelectCooldown(sTargetSequence, iStartFrame, iBlendFrames))
			{
				c.bCooldown = false;
				c.AI_GetBrain().Set_Awareness(AWARE_Relaxed);
				c.bCooldownPose = true;
			}
			else if (!c.bPoseSelected)
			{
				c.Idle_SelectStartupPose(sTargetSequence);
				c.bPoseSelected = true;
			}

			if (c.tAnimSpeedTimer == 0)
			{
				c.Anim_SetSpeed(1.0f, 0);
			}
			else if (c.tAnimSpeedTimer > 20 && c.tAnimSpeedTimer < 30)
			{
				c.Anim_SetSpeed(2.0f, 0);
			}
			else if (c.tAnimSpeedTimer > 30 && c.tAnimSpeedTimer < 60)
			{
				c.Anim_SetSpeed(1.3f, 0);
			}
			else
			{
				c.tAnimSpeedTimer = 0;
			}

			if (!c.IsCurSequence(sTargetSequence)
				&& (!(c.IsCurSequence(sq_idx_Nurse_Idle) || c.IsCurSequence(sq_idx_Nurse_Idle1) || c.IsCurSequence(sq_idx_Nurse_Idle2)) || c.bCooldownPose))
			{
				c.Blend(sTargetSequence, iStartFrame, iBlendFrames, false);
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
