#ifndef SHV_SWARMSTATE_IDLE_H
#define SHV_SWARMSTATE_IDLE_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_swarm_idle : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 0,
	};

	TScriptState_swarm_idle(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "swarm_idle", 1, score)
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
		c.DisableHeadTracking();
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		c.Blend(sq_idx_Swarm_Idle, 0, 15, false);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		return true;
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		if (!c.IsSqCat(_sqcat_idle, -1))
			c.Blend(sq_idx_Swarm_Idle, 0, 15, false);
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
