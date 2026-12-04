#ifndef SHV_LURKERSTATE_IDLE_H
#define SHV_LURKERSTATE_IDLE_H

#include "../../SrcCore/GScriptCore/Scripting.h"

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

	virtual void SetAnim();

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		return true;
	}

	virtual void ExecuteNavigation(float elapsed);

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
