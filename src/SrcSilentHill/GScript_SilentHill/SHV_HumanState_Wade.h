#ifndef SHV_HUMANSTATE_WADE_H
#define SHV_HUMANSTATE_WADE_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_wade_nav : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 0,
	};

	TScriptState_wade_nav(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "wade_nav", 1, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.nav_State = WADING;
		c.IntendedBlendRatio = 0.0f;
		c.Nav_Reset();
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.Nav_Reset();
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		c.Blend(c.sOmni_Wade, 0, 10, false);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		if (c.bIdleOnly)
			return false;
		return c.bInWater_WadeBound;
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		short sTargetSequence = c.sOmni_Wade;
		c.Idle_SelectTurnSequence(sTargetSequence);
		if (!c.IsCurSequence(sTargetSequence))
			c.Blend(sTargetSequence, 0, 10, false);
		c.Nav_UpdateStickControl();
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
