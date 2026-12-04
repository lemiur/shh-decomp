#ifndef SHV_HUMANSTATE_NAV_H
#define SHV_HUMANSTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_navigation : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 0,
	};

	TScriptState_navigation(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "navigation", 1, score)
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
		c.tPitchRestoreTimer = 0;
		c.tPitchResetTimer = 130;
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.IntendedBlendRatio = 0.0f;
		c.ActualBlendRatio = 0.0f;
		c.Nav_Reset();
		c.tPitchRestoreTimer = 0;
		c.tPitchResetTimer = 0;
	}

	virtual void SetAnim();

	virtual bool ScoreControl();

	virtual void ExecuteNavigation(float elapsed);

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		if (c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0))
			c.SwitchState(0, false);
	}
};

#endif
