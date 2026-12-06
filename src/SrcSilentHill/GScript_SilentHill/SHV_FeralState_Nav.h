#ifndef SHV_FERALSTATE_NAV_H
#define SHV_FERALSTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../SrcCore/GCore/AIBrain.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_feral_navigation : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 1,
	};

	TScriptState_feral_navigation(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "feral_navigation", 0x10000000, score)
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
		if (c.IsCurSequence(sq_idx_Feral_StalkL))
		{
			if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f))
				c.Blend(sq_idx_Feral_IdleL_Trans_RunF, 0, 10, false);
		}
		else if (c.IsCurSequence(sq_idx_Feral_IdleR))
		{
			if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f))
				c.Blend(sq_idx_Feral_IdleR_Trans_RunF, 0, 10, false);
		}
		else
		{
			c.Blend(sq_idx_Feral_Idle, 0, 10, false);
		}
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		if (this == c.GetCurrentState())
		{
			TVector VNavDirection;
			VNavDirection = c.AI_GetBrain().Get_MoveDir();
			if (VNavDirection.IsZero())
				c.AI_GetFacingDirWorld(VNavDirection, 0);
			float fDegsToFacing = 0.0f;
			if (VNavDirection.IsNonZero())
				fDegsToFacing = c.AI_GetAngleToFacing(VNavDirection);
			// Original quirk: && instead of || makes this condition always false.
			if (fDegsToFacing >= 70.0 && fDegsToFacing <= -70.0)
				return false;
		}
		return (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f));
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		{
			c.Nav_UpdateFootsteps();

			const bool bInStalkTurn = c.bInTurn && (c.bStalkLeft || c.bStalkRight);
			c.nav_State = (!bInStalkTurn && (!c.bRetreating || (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f)))) ? RUNNING : WALKING;

			TVector VNavDirection;
			VNavDirection = c.AI_GetBrain().Get_MoveDir();
			float fDegsToFacing = 0.0f;
			fDegsToFacing = c.AI_GetAngleToFacing(VNavDirection);

			TBitField<96> bf;
			bf.Set(_sqcat_attack);
			bf.Set(_sqcat_reaction);
			bf.Set(_sqcat_grab);
			bf.Set(_sqcat_grabreact);
			bf.Set(_sqcat_block);
			bf.Set(_sqcat_counter);
			if (c.IsSqCat(bf, 0) || c.bInTransition || bInStalkTurn || c.bInTurn)
			{
				if (c.bInTransition)
					c.Anim_SetSpeed(1.0f, 0);
				return;
			}

			short sTargetSequence = sq_idx_Feral_Stalk_Idle;
			if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min))
			{
				if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f))
				{
					if (c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max)
					{
						sTargetSequence = sq_idx_Feral_RunF_Nav;
						c.Anim_Translate(true, false, true);
					}
					else
					{
						sTargetSequence = sq_idx_Feral_WalkF;
						c.Anim_Translate(true, false, true);
					}
				}
			}
			else
			{
				c.Anim_Translate(true, false, true);
			}

			if (!c.IsCurSequence(sTargetSequence))
				c.Blend(sTargetSequence, 0, 10, false);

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
