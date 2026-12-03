#ifndef SHV_NIGHTMARESTATE_STALK_H
#define SHV_NIGHTMARESTATE_STALK_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "../GGame_SilentHill/SHV_AIEnumValues.h"

template <class T>
struct TScriptState_nightmare_stalk : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 8,
	};

	TScriptState_nightmare_stalk(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "nightmare_stalk", 0x10, score)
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
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		c.Blend(c.sOmni_Stalk, 0, 15, false);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		{
			const bool bPlayer = c.Player_Controlled();
			const bool bCommand = c.giCommand_On(7, 0) > 0;
			const bool bSiamOverride = (c.AI_GetCharClass() == CHARCLASS_Siam)
				&& (MAbs(c.Target_Angle(0)) > 60.0f || c.bNMareInTurnSeq || c.Target_DistanceBeyond(175.0f, c.stalkTarget));
			const bool bAI = (bCommand && !c.stalkTargetIsFar && c.stalkTarget != 0 && c.eAINavMode != SCRIPTNAV_CombatRush && !bSiamOverride);
			return bPlayer ? bCommand : bAI;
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
