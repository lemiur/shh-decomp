#ifndef SHV_LURKERSTATE_NAV_H
#define SHV_LURKERSTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_lurker_navigation : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 1,
	};

	TScriptState_lurker_navigation(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "lurker_navigation", 0x10000000, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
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
		short sNewSequence = (c.InShallowLiquid() && c.bLurkerStealthing) ? c.sIdleDown : c.sIdle;
		c.Blend(sNewSequence, 0, 10, false);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		{
			float fDegsToFacing = 0.0f;
			TVector vToTarget;
			if (c.AI_GetBrain().Get_NavStatus() == 1)
			{
				c.AI_GetMovementDirection(vToTarget);
				fDegsToFacing = MAbs(c.AI_GetAngleToFacing(vToTarget));
			}
			else if (c.AI_GetTargetCharClass() != -1)
			{
				c.AI_GetFacingToObjectByID(TGO::GetPlayer()->GetID(), vToTarget);
				fDegsToFacing = MAbs(c.AI_GetAngleToFacing(vToTarget));
			}
			else
				return false;
			if (c.bLurkerTurning || fDegsToFacing >= 45.0f)
				return false;
			if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f))
				return false;
			if (this == c.GetCurrentState())
			{
				bool bAIIdleTurn = c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min;
				if (bAIIdleTurn)
					return false;
				return true;
			}
			return !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min);
		}
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		{
			int iStartFrame = 0;
			int iBlendFrames = 0;
			const float rRunDist = 250.0f;
			const float rOuterRunDist = 330.0f;
			short sTargetSequence = c.CurSequence_GetIndex();
			bool bLurkerCrawling = (c.IsCurSequence(c.sCrawl) || c.IsCurSequence(c.sCrawl_V2));
			bool bLurkerSlithering = c.IsCurSequence(c.sSlither);
			if (bLurkerCrawling || bLurkerSlithering)
			{
				if (bLurkerCrawling && !c.bLurkerMidCrawlCycle)
				{
					iBlendFrames = 7;
					sTargetSequence = c.RandomLurkerCrawlSequence();
				}
				else
					sTargetSequence = c.CurSequence_GetIndex();
			}
			if (c.rBrainDistToEnemy >= rOuterRunDist)
				c.bNeedToBeRunning = true;
			if (c.bNeedToBeRunning && c.rBrainDistToEnemy > rRunDist)
				c.bNeedToBeRunning = true;
			else
				c.bNeedToBeRunning = false;
			if (c.bNeedToBeRunning)
				c.nav_State = RUNNING;
			else
				c.nav_State = WALKING;
			if (c.InShallowLiquid() && c.bLurkerStealthing)
				c.nav_State = RUNNING;
			if (c.nav_State == RUNNING && bLurkerCrawling)
				sTargetSequence = sq_idx_Lurker_Crawl_To_Raised;
			if (c.nav_State == WALKING && bLurkerSlithering)
				sTargetSequence = sq_idx_Lurker_Slither_To_Raised;
			if (c.CurSequence_GetIndex() == c.sIdle)
			{
				iBlendFrames = 7;
				if (c.nav_State == RUNNING)
					sTargetSequence = sq_idx_Lurker_Raised_To_Slither;
				else if (c.nav_State == WALKING)
					sTargetSequence = sq_idx_Lurker_Raised_To_Crawl;
			}
			if (c.CurSequence_GetIndex() == c.sIdleDown)
			{
				iBlendFrames = 7;
				if (c.nav_State == RUNNING)
					sTargetSequence = sq_idx_Lurker_Down_To_Slither;
			}
			c.turnSpeed = 200.0f;
			TVector vIntendedFacing;
			if (c.AI_GetBrain().Get_NavStatus() == 1)
			{
				c.AI_GetMovementDirection(vIntendedFacing);
				c.Rotate_TowardsFacing(vIntendedFacing, c.turnSpeed, false, false);
			}
			else
			{
				c.AI_GetFacingToTarget(vIntendedFacing);
				c.Rotate_TowardsFacing(vIntendedFacing, c.turnSpeed, false, false);
			}
			if (!c.IsCurSequence(sTargetSequence))
				c.Blend(sTargetSequence, iStartFrame, iBlendFrames, false);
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
