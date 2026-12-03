#ifndef SHV_NEEDLERSTATE_STALK_H
#define SHV_NEEDLERSTATE_STALK_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_needler_stalk : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 8,
	};

	TScriptState_needler_stalk(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "needler_stalk", 0x10, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.nav_State = STALKING;
		c.Nav_Reset();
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
		if (c.bCylinderIsInverted)
			c.Blend(sq_idx_Needler_Ceil_Omni_Stalk, 0, 15, false);
		else
			c.Blend(sq_idx_Needler_Omni_Stalk, 0, 15, false);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		{
			const bool bIsPlayer = c.Player_Controlled();
			const bool bTryStalk = c.giCommand_On(7, 0) > 0;
			const bool bAICanStalk = bTryStalk && !c.stalkTargetIsFar && c.stalkTarget != 0 && !c.bIsUsingCeilingNav;
			return bIsPlayer ? bTryStalk : bAICanStalk;
		}
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		if (!c.Nav_HandleCeilingTransition())
			c.Stalk_UpdateState();
	}

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		if (!c.Nav_HandleCeilingTransition())
			c.Stalk_UpdateState();
	}
};

#endif
