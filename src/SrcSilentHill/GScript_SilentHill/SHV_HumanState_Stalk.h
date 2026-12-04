#ifndef SHV_HUMANSTATE_STALK_H
#define SHV_HUMANSTATE_STALK_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"

template <class T>
struct TScriptState_stalk : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 8,
	};

	TScriptState_stalk(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "stalk", 0x10, score)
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
		c.IntendedBlendRatio = 0.0f;
		c.Nav_Reset();
		c.Ranged_Reset();
		if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
		{
			c.Target_FindProspects();
			c.Target_FindCharacterProspects();
			c.stalkTarget = c.GetCharacterTarget(false);
			c.DisableHeadTracking();
		}
		else
			c.stalkTarget = c.GetStalkTarget(false);
		if (c.GetSwarmCombatStatus(c.stalkTarget) == 0)
			c.stalkTarget = 0;
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.Nav_Reset();
		if (c.IsLayeredSequencePlaying(7, true, -1))
			c.StopLayeredSequence(7, 10);
		if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
		{
			c.EnableHeadTracking();
			c.StopHoming();
		}
		c.bFacingNewTarget = true;
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		short sTargetSequence = c.Nav_HurtStateNeeded() ? c.sIdle_ToStalk_Hurt : c.sIdle_ToStalk;
		c.Blend((c.IsCurSequence(c.sIdle) || c.IsCurSequence(c.sIdle_Look) || c.IsCurSequence(c.sIdle_Hurt) || c.IsCurSequence(c.sIdle_Look_Hurt)
			|| (c.IsCurSequence(c.sOmni_Wade) && c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min)) ? sTargetSequence : c.sOmni_Stalk, 0, 10, false);
		c.nav_State = STALKING;
		c.Stalk_UpdateState();
	}

	virtual bool ScoreControl();

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		if (c.stalkTarget && !c.IsLayeredSequencePlaying(7, true, -1) && !c.IsSqCat(_sqcat_groundAttack, -1)
			&& !c.IsSqCat(TBitField<96>(_sqcat_reaction, _sqcat_grabreact), 0))
			c.BlendLayer(sq_idx_Melee_AimBlend, 7, 0, 10, 10, false);
		else if (!c.stalkTarget && c.IsLayeredSequencePlaying(7, true, -1))
			c.StopLayeredSequence(7, 10);
		c.Stalk_UpdateState();
	}

	virtual void ExecuteMoves(float elapsed);

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		c.Stalk_UpdateState();
	}
};

#endif
