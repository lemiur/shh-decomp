#ifndef SHV_NIGHTMARESTATE_DEATH_H
#define SHV_NIGHTMARESTATE_DEATH_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_nightmare_death : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 13,
	};

	TScriptState_nightmare_death(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "nightmare_death", 0x10000000, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.Death_Enter();
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.Death_Exit();
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		c.Death_SetAnim();
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		{
			const bool bDead = !(c.Health_GetPoints() > 0.0f);
			return (c.bIsDeathStateAllowed && bDead);
		}
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
		c.Death_UpdateState();
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		c.Death_UpdateState();
	}
};

#endif
