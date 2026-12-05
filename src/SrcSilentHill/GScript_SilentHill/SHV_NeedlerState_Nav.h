#ifndef SHV_NEEDLERSTATE_NAV_H
#define SHV_NEEDLERSTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "../../SrcCore/GCore/GObjects/IObject.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_needler_navigation : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 1,
	};

	TScriptState_needler_navigation(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "needler_navigation", 0x10000000, score)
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
		c.nav_State = WALKING;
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
		{
			short sTargetSequence = sq_idx_Needler_Idle;
			int iStartFrame = 3;
			int iBlendFrames = 3;

			if (c.bCylinderIsInverted)
			{
				if (!(c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max))
					sTargetSequence = sq_idx_Needler_Ceil_WalkF;
				else
					sTargetSequence = sq_idx_Needler_Ceil_RunF;
			}
			else
			{
				if (!(c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max))
				{
					sTargetSequence = sq_idx_Needler_WalkF;
				}
				else
				{
					sTargetSequence = sq_idx_Needler_RunF;
					iBlendFrames = 10;
				}
			}

			c.Blend(sTargetSequence, iStartFrame, iBlendFrames, false);
		}
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		if (c.bIsNDLDoingTurn)
			return false;
		if (this == c.GetCurrentState())
		{
			const bool bPlayerIdleTurn = (c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min)
				&& !(c.replicatedControls.ctrlCameraSpeed <= 0.1f);
			const bool bAIIdleTurn = !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min)
				&& !(STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f));
			TVector vToTarget;
			c.AI_GetFacingToObjectByID(TGO::GetPlayer()->GetID(), vToTarget);
			float rDegsToFacing = c.AI_GetAngleToFacing(vToTarget);
			bool bAIShouldTurn1st = MAbs(rDegsToFacing) >= 30.0;
			if (c.Player_Controlled() ? bPlayerIdleTurn : (bAIShouldTurn1st && bAIIdleTurn))
				return false;
			return MathMax(MAbs(c.rLastNavX), MAbs(c.rLastNavZ)) != 0.0f;
		}
		return !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min);
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		{
			c.Nav_UpdateFootsteps();
			const float bInnerRunDist = 200.0f;
			const float bOuterRunDist = (float)(bInnerRunDist + 100.0);

			TBitField<96> sqCategories;
			sqCategories.Set(_sqcat_attack);
			sqCategories.Set(_sqcat_reaction);
			sqCategories.Set(_sqcat_grab);
			sqCategories.Set(_sqcat_grabreact);
			sqCategories.Set(_sqcat_block);
			sqCategories.Set(_sqcat_counter);
			if (c.IsSqCat(sqCategories, 0))
				return;

			const bool bIsWalkingSeq = c.IsCurSequence(sq_idx_Needler_WalkF) || c.IsCurSequence(sq_idx_Needler_Ceil_WalkF);
			const bool bWalkInputAndSeqOK = (c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Min && c.replicatedControls.ctrlSpeed < c.Walk_Stick_Max)
				&& bIsWalkingSeq;
			const bool bNeedWalkSeq = (c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Min && c.replicatedControls.ctrlSpeed < c.Walk_Stick_Max)
				&& !bIsWalkingSeq;

			short sTargetSequence = sq_idx_Needler_Idle;
			if (!c.Nav_HandleCeilingTransition())
			{
				if (c.bCylinderIsInverted)
				{
					sTargetSequence = sq_idx_Needler_Ceil_Idle;
					if (c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max)
						sTargetSequence = sq_idx_Needler_Ceil_RunF;
					else if (bNeedWalkSeq)
						sTargetSequence = sq_idx_Needler_Ceil_WalkF;
				}
				else
				{
					if (c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max)
						sTargetSequence = sq_idx_Needler_RunF;
					else if (bNeedWalkSeq)
						sTargetSequence = sq_idx_Needler_WalkF;
				}

				if (!c.IsCurSequence(sTargetSequence) && !bWalkInputAndSeqOK)
					c.Blend(sTargetSequence, 0, 15, false);
			}

			c.Nav_UpdateStickControl();
		}
	}

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
		if (!(c.Health_GetPoints() > 0.0f) && !c.bIsDeathStateAllowed && c.bIsUsingCeilingNav)
			c.Blend(sq_idx_NDL_Ceil_Release, 0, 10, false);
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		c.Nav_HandleCeilingTransition();
	}
};

#endif
