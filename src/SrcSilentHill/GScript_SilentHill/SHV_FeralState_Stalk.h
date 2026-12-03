#ifndef SHV_FERALSTATE_STALK_H
#define SHV_FERALSTATE_STALK_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_feral_stalk : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 8,
	};

	TScriptState_feral_stalk(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "feral_stalk", 0x10, score)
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
		c.nav_State = STALKING;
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
		if (c.IsCurSequence(sq_idx_Feral_RunF))
			c.Blend(sq_idx_Feral_RunF, c.Sequence_GetTick(0), 0, false);
		else
			c.Blend(sq_idx_Feral_Stalk_Idle, 0, 10, false);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		if (c.bInGotoStalk)
			return true;
		{
			const bool bIsPlayer = c.Player_Controlled();
			const bool bTryStalk = c.giCommand_On(7, 0) > 0;
			const bool bFacingEnemy = MAbs(c.Target_Angle(0)) <= 180.0;
			const bool bAICanStalk = bTryStalk && !c.stalkTargetIsFar && c.stalkTarget != 0 && bFacingEnemy;
			return bIsPlayer ? bTryStalk : bAICanStalk;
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
	}
};

#endif
