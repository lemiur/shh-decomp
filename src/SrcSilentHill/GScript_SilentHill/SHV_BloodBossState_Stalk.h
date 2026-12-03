#ifndef SHV_BLOODBOSSSTATE_STALK_H
#define SHV_BLOODBOSSSTATE_STALK_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../SrcCore/GCore/AIEnumValues.h"

template <class T>
struct TScriptState_bloodboss_stalk : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 8,
	};

	TScriptState_bloodboss_stalk(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "bloodboss_stalk", 0x10, score)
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
		c.Blend(c.sIdle, 0, 15, false);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		if (c.bIsBiped || c.bOnCeiling)
			return false;
		{
			bool bTryStalk = c.giCommand_On(7, 0) > 0;
			int iCurAction = c.AI_GetCurrentActionID(0);
			bool bTestAction = (iCurAction == ACTIONTYPE_GotoCharacterGoto || iCurAction == ACTIONTYPE_UseCharacterGoto);
			bool bAICanStalk = bTryStalk && !c.stalkTargetIsFar && c.stalkTarget != 0 && !bTestAction;
			return bAICanStalk;
		}
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		c.BBQuadStrafeBehavior();
	}

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		c.Stalk_UpdateState();
	}
};

#endif
