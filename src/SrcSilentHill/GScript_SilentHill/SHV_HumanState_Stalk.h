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
		{
			const short sTargetSequence = c.Nav_HurtStateNeeded() ? c.sIdle_ToStalk_Hurt : c.sIdle_ToStalk;
			c.Blend((c.IsCurSequence(c.sIdle) || c.IsCurSequence(c.sIdle_Look) || c.IsCurSequence(c.sIdle_Hurt) || c.IsCurSequence(c.sIdle_Look_Hurt)
				|| (c.IsCurSequence(c.sOmni_Wade) && c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min)) ? sTargetSequence : c.sOmni_Stalk, 0, 10, false);
		}
		c.nav_State = STALKING;
		c.Stalk_UpdateState();
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		{
			if (c.bIdleOnly)
				return false;

			const bool bHeldWeaponValid = (c.IV.ReEquip_InStalk || (c.IV.IsEquipped && (c.Item_IsMeleeInHand() || c.Item_IsTempInHand()))) ? true : false;
			const bool bAllowEnterState = (c.giCommand_On(7, 0) > 0 && bHeldWeaponValid && c.tCoughTimer.time == 0.0 && !c.Item_IsWeaponInHand(1, -1)) ? true : false; // the PC slot order gives these names; the X360 PDB swaps bAllowEnterState and bCanStalk
			const bool bInStalk = (this == c.GetCurrentState());
			const bool bIsBusy = c.IV.IsBusy();
			const bool bBusyInState = (bInStalk && bIsBusy) ? true : false;
			const bool bBusyNotInState = (!bInStalk && bIsBusy) ? true : false;
			const bool bAttachingToIMS = c.bIMS_AttemptingToAttach;
			const bool bPlayerCanStalk = (!bBusyNotInState && (bBusyInState || bAllowEnterState) && !bAttachingToIMS) ? true : false;
			const bool bAICanStalk = (bPlayerCanStalk && c.stalkTarget != 0 && !c.stalkTargetIsFar) ? true : false;
			const bool bCanStalk = (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) ? bPlayerCanStalk : bAICanStalk;
			if (bInStalk && !bCanStalk && c.replicatedControls.ctrlSpeed == 0.0 && c.replicatedControls.ctrlCameraSpeed == 0.0
				&& !c.IsCurSequence(c.sIdle_FromStalk) && !c.IsCurSequence(c.sIdle_FromStalk_Hurt))
				c.Blend(c.Nav_HurtStateNeeded() ? c.sIdle_FromStalk_Hurt : c.sIdle_FromStalk, 0, 10, false);
			return bCanStalk;
		}
	}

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

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
		if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
		{
			c.Target_FindProspects();
			c.Target_StalkState_FindCharacterProspects();
			if (c.bCanSelectNewTarget && ((c.replicatedControls.ctrlCameraX < -0.2f && MAbs(c.replicatedControls.ctrlCameraY) < MAbs(c.replicatedControls.ctrlCameraX))
				|| (c.replicatedControls.ctrlCameraX > 0.2f && MAbs(c.replicatedControls.ctrlCameraY) < MAbs(c.replicatedControls.ctrlCameraX))))
			{
				int newTarget = (c.replicatedControls.ctrlCameraX < -0.2f && MAbs(c.replicatedControls.ctrlCameraY) < MAbs(c.replicatedControls.ctrlCameraX))
					? c.GetTargetLeft(c.stalkTarget) : c.GetTargetRight(c.stalkTarget);
				if (newTarget != 0)
				{
					c.stalkTarget = newTarget;
					c.bCanSelectNewTarget = false;
					c.bFacingNewTarget = false;
				}
			}
			else if (!c.bCanSelectNewTarget && c.replicatedControls.ctrlCameraSpeed <= 0.1f)
			{
				c.bCanSelectNewTarget = true;
			}
			if (!c.bFacingNewTarget && MAbs(c.grFacingAngle(c.Target_Dir(c.stalkTarget))) <= 30.0f)
			{
				c.bFacingNewTarget = true;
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
