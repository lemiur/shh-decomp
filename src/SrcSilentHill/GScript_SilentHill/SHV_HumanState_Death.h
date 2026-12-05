#ifndef SHV_HUMANSTATE_DEATH_H
#define SHV_HUMANSTATE_DEATH_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_death : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 13,
	};

	TScriptState_death(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "death", 0x10000000, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		if (c.GetCharacterClass(0) == 11)
			c.SetAchievement(27);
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
		return c.bIsDeathStateAllowed && !(c.Health_GetPoints() > 0.0f);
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
