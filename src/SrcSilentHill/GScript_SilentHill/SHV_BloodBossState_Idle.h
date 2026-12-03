#ifndef SHV_BLOODBOSSSTATE_IDLE_H
#define SHV_BLOODBOSSSTATE_IDLE_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_bloodboss_idle : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 0,
	};

	TScriptState_bloodboss_idle(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "bloodboss_idle", 1, score)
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
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		if (c.bOnCeiling)
			c.Blend(c.sIdle, 0, 0, false);
		else
			c.Blend(c.sIdle, 0, 15, true);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		return true;
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		{
			if (c.bIsBiped)
			{
				c.UpdateBBFacing();
				if (c.bBBDoingTurn)
					return;
			}

			short sTargetSequence = c.sIdle;
			if (c.bIsBiped && !c.IsCurSequence(sTargetSequence))
				c.Blend(sTargetSequence, 0, 5, false);
		}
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
