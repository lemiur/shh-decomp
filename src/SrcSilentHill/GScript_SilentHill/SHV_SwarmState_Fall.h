#ifndef SHV_SWARMSTATE_FALL_H
#define SHV_SWARMSTATE_FALL_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../SrcCore/GScriptCore/ScriptTimer.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_swarm_fall : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 12,
	};

	TScriptState_swarm_fall(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "swarm_fall", 0x10000000, score)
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
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		if (!c.IsSqCat(_sqcat_falling, -1))
			c.Blend(sq_idx_Swarm_Fall, 0, 6, false);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		if (c.IMS_IsUsingIMS(0))
			return false;
		return c.rDistanceToGround > 30.0 && !c.IsSqCat(_sqcat_inair, -1);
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
		if (c.rDistanceToGround < 30.0 && !c.IsCurSequence(sq_idx_Swarm_FallLand) && !c.IMS_IsUsingIMS(0))
		{
			if (tTimeInFall <= 30)
			{
				c.SwitchState(0, true);
			}
			else
			{
				c.SwitchState(0, false);
				c.Blend(sq_idx_Swarm_FallLand, 6, 6, false);
			}
		}
	}
};

#endif
