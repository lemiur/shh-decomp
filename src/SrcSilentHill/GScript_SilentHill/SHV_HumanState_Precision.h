#ifndef SHV_HUMANSTATE_PRECISION_H
#define SHV_HUMANSTATE_PRECISION_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_precision : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 0,
	};

	TScriptState_precision(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "precision", 1, score)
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

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void DuringCommitted(float elapsed);
};

#endif
