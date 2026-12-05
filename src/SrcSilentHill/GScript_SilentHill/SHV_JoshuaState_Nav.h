#ifndef SHV_JOSHUASTATE_NAV_H
#define SHV_JOSHUASTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_joshua_nav : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 1,
	};

	TScriptState_joshua_nav(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "joshua_nav", 0x10000000, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.nav_State = RUNNING;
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
			short sTargetSequence = c.sIdle;
			if (!c.IsCurSequence(sTargetSequence))
				c.Blend(sTargetSequence, 0, 10, false);
		}
	}

	virtual bool ScoreControl();

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		c.Nav_UpdateFootsteps();
	}

	virtual void ExecuteMoves(float elapsed);

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
	}
};

#endif
