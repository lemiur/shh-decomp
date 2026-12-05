#ifndef SHV_ALEXSTATE_INVESTIGATION_H
#define SHV_ALEXSTATE_INVESTIGATION_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_investigation : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 9,
	};

	TScriptState_investigation(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "investigation", 0x10000000, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter();

	virtual void Exit();

	virtual void SetAnim();

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		return false;
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void DuringCommitted(float elapsed);
};

#endif
