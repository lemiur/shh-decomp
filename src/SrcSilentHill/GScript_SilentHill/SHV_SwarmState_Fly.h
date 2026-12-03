#ifndef SHV_SWARMSTATE_FLY_H
#define SHV_SWARMSTATE_FLY_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../SrcCore/GScriptCore/ScriptTimer.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_swarm_fly : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 3,
	};

	TScriptState_swarm_fly(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "swarm_fly", 0x10000000, score)
	{
	}

	float fTimeForNextJump;
	ScriptTimer fTimeSinceFly;

	virtual void Init()
	{
		T& c = *this->m_character;
		fTimeForNextJump = (float)c.giRandom(3, 6);
		fTimeSinceFly = 0.0f;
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
		c.Blend(sq_idx_Swarm_WalkF, 0, 12, false);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		{
			const bool bMoving = !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) && c.bIsFlyer;
			const bool bFlying = (this == c.GetCurrentState()) && c.IsSqCat(_sqcat_inair, -1);
			if (bMoving || bFlying)
				return true;
			else
				return false;
		}
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		c.Nav_UpdateFootsteps();
		c.Nav_UpdateStickControl();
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
