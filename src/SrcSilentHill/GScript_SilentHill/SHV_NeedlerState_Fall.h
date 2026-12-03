#ifndef SHV_NEEDLERSTATE_FALL_H
#define SHV_NEEDLERSTATE_FALL_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../SrcCore/GScriptCore/ScriptTimer.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_needler_fall : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 12,
	};

	TScriptState_needler_fall(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "needler_fall", 0x10000000, score)
	{
	}

	ScriptTimer tTimeInFall;

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		tTimeInFall = 0;
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		tTimeInFall = 0;
		c.rNDLDistanceToGround = -999.0f;
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		if (!c.bIsUsingCeilingNav && !c.IsSqCat(_sqcat_falling, -1))
		{
			if (c.IsCurSequence(sq_idx_NDL_Ceil_Death_Release))
				c.Blend(sq_idx_NDL_Ceil_Death_Fall, 0, 6, false);
			else if (c.IsSqCat(_sqcat_knockdown, -1))
				c.Blend(sq_idx_NDL_Fall_OnBack, 0, 6, false);
			else
				c.Blend(sq_idx_Needler_Fall, 0, 12, false);
		}
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		if (c.bInTransToCeilingSeq || c.bIsUsingCeilingNav || c.bIsUsingElevatorNav)
			return false;
		return c.rNDLDistanceToGround > 60.0;
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		c.BlendFromCommittedState(-1, -1);
	}

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		tTimeInFall++;
		c.EnableNormalGravity(true);
		c.bInvertedGravityDebug = false;
		c.rNDLDistanceToGround = c.DistToGroundOffset(0.0f, 0.0f, 0.0f, 400.0f, false, 0);
		if (c.rNDLDistanceToGround < 60.0
			&& !c.IsCurSequence(sq_idx_NDL_Ceil_Death_Land)
			&& !c.IsCurSequence(sq_idx_NDL_FallLand_OnBack)
			&& !c.IsCurSequence(sq_idx_NDL_FallLand))
		{
			c.rNDLDistanceToGround = -999.0f;
			if (c.IsCurSequence(sq_idx_NDL_Ceil_Death_Fall))
				c.Blend(sq_idx_NDL_Ceil_Death_Land, 0, 0, false);
			else if (c.IsSqCat(_sqcat_knockdown, -1))
				c.Blend(sq_idx_NDL_FallLand_OnBack, 0, 0, false);
			else if (!c.IsCurSequence(sq_idx_NDL_FallLand))
				c.Blend(sq_idx_NDL_FallLand, 6, 0, false);
			c.SwitchState(0, false);
		}
	}
};

#endif
