#ifndef SHV_LURKERSTATE_IDLE_H
#define SHV_LURKERSTATE_IDLE_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_lurker_idle : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 0,
	};

	TScriptState_lurker_idle(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "lurker_idle", 1, score)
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
		c.iTicksSinceLastEmerge = 0;
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.iTicksSinceLastEmerge = 0;
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		if (c.IsCurSequence(c.sCrawl) || c.IsCurSequence(c.sCrawl_V2))
			c.Blend(sq_idx_Lurker_Crawl_To_Raised, 0, 10, false);
		if (!c.IsCurSequence(sq_idx_Lurker_Crawl_To_Raised))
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
			short sTargetSequence = (c.InShallowLiquid() && c.bLurkerStealthing) ? c.sIdleDown : c.sIdle;
			if (sTargetSequence == c.sIdle && c.IsCurSequence(c.sIdleDown))
				sTargetSequence = sq_idx_Lurker_Down_Trans_Raised;
			int iStartFrame = 0;
			int iBlendFrames = 20;
			TVector vToTarget;
			float fDegsToFacing = 0.0f;
			if (c.AI_GetBrain().Get_NavStatus() == 1)
			{
				c.AI_GetMovementDirection(vToTarget);
				fDegsToFacing = c.AI_GetAngleToFacing(vToTarget);
			}
			else if (c.AI_GetTargetCharClass() != -1)
			{
				c.AI_GetFacingToTarget(vToTarget);
				fDegsToFacing = c.AI_GetAngleToFacing(vToTarget);
			}
			c.UpdateLurkerFacing(fDegsToFacing);
			if (c.bLurkerTurning || c.bLurkerAmbient)
				return;
			if (c.iTicksSinceLastEmerge > 240 && c.InShallowLiquid())
			{
				bool bChanceEmerge = (c.giRandom(1, 6) == 1);
				if (bChanceEmerge)
					sTargetSequence = c.SelectLurkerAmbientSequence();
				else
					c.iTicksSinceLastEmerge = 0;
			}
			if (!c.IsCurSequence(sTargetSequence))
				c.Blend(sTargetSequence, iStartFrame, iBlendFrames, false);
			if (!c.bLurkerAmbient)
				c.iTicksSinceLastEmerge++;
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
