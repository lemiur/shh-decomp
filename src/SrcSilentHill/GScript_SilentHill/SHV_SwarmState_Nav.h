#ifndef SHV_SWARMSTATE_NAV_H
#define SHV_SWARMSTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_swarm_nav : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 1,
	};

	TScriptState_swarm_nav(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "swarm_nav", 0x10000000, score)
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
		c.Blend(sq_idx_Swarm_WalkF, 0, 15, false);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		return !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) && !c.bIsFlyer;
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
