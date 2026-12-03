#ifndef SHV_AXEHEADSTATE_STALK_H
#define SHV_AXEHEADSTATE_STALK_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_axehead_stalk : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 8,
	};

	TScriptState_axehead_stalk(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "axehead_stalk", 0x10, score)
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
		c.SoundPlay(c.sfxSlurp, 1.0f);
		c.SoundPlay(c.sfxBreathLong, 1.0f);
		c.Nav_Reset();
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.Nav_Reset();
		c.SoundStop(c.sfxSlurp);
		c.SoundStop(c.sfxBreathLong);
		c.Anim_Translate(true, false, true);
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		c.Blend(sq_idx_AxeHead_Omni_Stalk, 0, 15, false);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		{
			const bool bIsPlayer = c.Player_Controlled();
			const bool bTryStalk = c.giCommand_On(7, 0) > 0;
			const bool bAICanStalk = (bTryStalk && !c.stalkTargetIsFar && c.stalkTarget != 0);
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
		{
			bool bCanTaunt = (c.giRandom(1, 6) == 1 && c.tTauntTimer.time >= 20.0f);
			if (bCanTaunt)
			{
				c.tTauntTimer = 0;
				c.Blend(sq_idx_AxeHead_Scream, 0, 10, false);
			}
		}
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		c.Stalk_UpdateState();
	}
};

#endif
