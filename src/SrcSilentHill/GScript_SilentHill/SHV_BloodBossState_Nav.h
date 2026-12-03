#ifndef SHV_BLOODBOSSSTATE_NAV_H
#define SHV_BLOODBOSSSTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../SrcCore/GCore/AIBrain.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "../../SrcCore/GCore/GObjects/IObject.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_bloodboss_nav : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 1,
	};

	TScriptState_bloodboss_nav(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "bloodboss_nav", 4, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		if (c.bIsBiped)
		{
			if (TGO::Rand(1.0f) < 0.5)
				c.sIdle_ToStalk = sq_idx_BloodBoss_Bi_IdleToWalk_L;
			else
				c.sIdle_ToStalk = sq_idx_BloodBoss_Bi_IdleToWalk_R;
		}
		else if (c.bOnCeiling)
		{
			c.sIdle_ToStalk = sq_idx_BloodBoss_Quad_Ceiling_IdleToRun;
		}
		else
		{
			c.sIdle_ToStalk = sq_idx_BloodBoss_Quad_IdleToRun;
		}
		c.Blend(c.sIdle_ToStalk, 0, 5, false);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		if (c.bIsBiped)
		{
			TVector vToTarget;
			c.AI_GetFacingToObjectByID(TGO::GetPlayer()->GetID(), vToTarget);
			float fDegsToFacing = c.AI_GetAngleToFacing(vToTarget);
			float fDegsToFacingAbs = MAbs(fDegsToFacing);
			if (c.bBBDoingTurn || fDegsToFacingAbs >= 45.0)
				return false;
		}
		else
		{
			int iCurAction = c.AI_GetCurrentActionID(0);
			if (iCurAction == ACTIONTYPE_UseCharacterGoto)
				return false;
		}

		if (this == c.GetCurrentState())
		{
			bool bAIIdleTurn = c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min;
			if (bAIIdleTurn)
				return false;
			return true;
		}
		return !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min);
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		{
			short sTargetSequence = c.sOmni_Walk;
			int iStartFrame = 5;
			int iBlendFrames = 5;

			if (!c.IsCurSequence(c.sIdle_ToStalk) && !c.IsCurSequence(sTargetSequence))
				c.Blend(sTargetSequence, iStartFrame, iBlendFrames, false);

			TVector vIntendedFacing;
			if (c.bIsBiped)
			{
				c.AI_GetFacingToTarget(vIntendedFacing);
				c.turnSpeed = 200.0f;
				if (c.IsCurSequence(c.sIdle) || c.IsCurSequence(c.sIdle_ToStalk))
					c.turnSpeed = 25.0f;
				c.Rotate_TowardsFacing(vIntendedFacing, c.turnSpeed, false, false);
			}
			else
			{
				c.turnSpeed = 400.0f;
				if (!c.AI_GetFacingDirWorld(vIntendedFacing, 0))
					vIntendedFacing = c.AI_GetBrain().Get_MoveDir();
				c.Rotate_TowardsFacing(vIntendedFacing, c.turnSpeed, false, false);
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
