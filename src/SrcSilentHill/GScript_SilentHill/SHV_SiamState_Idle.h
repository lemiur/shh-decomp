#ifndef SHV_SIAMSTATE_IDLE_H
#define SHV_SIAMSTATE_IDLE_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_siam_idle : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 0,
	};

	TScriptState_siam_idle(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "siam_idle", 1, score)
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
		c.UpdateSiamFacing();
		if (c.bIsSiamDoingTurn)
			return;
		{
			short sTargetSequence = c.sIdle;
			if (!c.IsCurSequence(sTargetSequence))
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
