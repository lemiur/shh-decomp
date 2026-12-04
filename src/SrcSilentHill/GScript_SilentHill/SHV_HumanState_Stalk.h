#ifndef SHV_HUMANSTATE_STALK_H
#define SHV_HUMANSTATE_STALK_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_stalk : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 0,
	};

	TScriptState_stalk(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "stalk", 1, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter();

	virtual void Exit();

	virtual void SetAnim();

	virtual bool ScoreControl();

	virtual void ExecuteNavigation(float elapsed);

	virtual void ExecuteMoves(float elapsed);

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		c.Stalk_UpdateState();
	}
};

#endif
