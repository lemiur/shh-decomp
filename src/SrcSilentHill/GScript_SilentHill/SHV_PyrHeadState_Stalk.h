#ifndef SHV_PYRHEADSTATE_STALK_H
#define SHV_PYRHEADSTATE_STALK_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../Slayer/Standard/StdMathTrig.h"

template <class T>
struct TScriptState_pyramidhead_stalk : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 8,
	};

	TScriptState_pyramidhead_stalk(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "pyramidhead_stalk", 0x10, score)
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
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		{
			const bool bIsPlayer = c.Player_Controlled();
			const bool bTryStalk = c.giCommand_On(7, 0) > 0;
			const bool bFacingEnemy = MAbs(c.Target_Angle(0)) <= 45.0f;
			const bool bAICanStalk = (bTryStalk && !c.stalkTargetIsFar && c.stalkTarget != 0 && bFacingEnemy);
			return bIsPlayer;
		}
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		c.Stalk_UpdateState();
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
