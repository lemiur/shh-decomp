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

	virtual bool ScoreControl();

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
