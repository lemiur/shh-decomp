#ifndef SHV_HUMANSTATE_PRECISION_H
#define SHV_HUMANSTATE_PRECISION_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_precision : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 6,
	};

	TScriptState_precision(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "precision", 0x10000000, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.nav_State = PRECISION;
		c.IntendedBlendRatio = 0.0f;
		c.PrecisionMode = 1;
		c.Nav_Reset();
		c.Ranged_Reset();
		c.IV.Precision_Enter();
		c.DisableHeadTracking();
		c.TwoHandWeaponIK_Enable(true);
		c.CancelHoming(0);
		if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
		{
			c.Flashlight_EnableParticleFogHighlighting(false, 0.5f);
			if (c.Item_Is1HRangedInHand())
				c.AddBoundToWorld(c.precisionGunBound);
			else
				c.AddBoundToWorld(c.precisionRifleBound);
			c.Target_FindProspects();
			c.Target_FindCharacterProspects();
		}
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.Nav_Reset();
		c.IV.Precision_Exit();
		c.PrecisionMode = 0;
		if (c.IsLayeredSequencePlaying(1, true, -1))
			c.StopLayeredSequence(1, 10);
		c.TwoHandWeaponIK_Enable(false);
		c.EnableHeadTracking();
		c.Flashlight_SetSourceAndTargetToDefault();
		if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
		{
			c.Flashlight_EnableParticleFogHighlighting(true, 0.3f);
			c.RemoveBoundFromWorld(c.precisionGunBound);
			c.RemoveBoundFromWorld(c.precisionRifleBound);
		}
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		c.Blend(sq_idx_Pistol_Aim_OmniNav, 0, 10, false);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		{
			if (c.bIdleOnly)
				return false;

			const bool bPrecisionLockInfoBound = c.IsInInfoBound(17, 0, 0, 0);
			const bool bSwarmObscures = (c.Swarm_IsBugOnAttachment(0) || c.Swarm_IsBugOnAttachment(1) || c.Swarm_IsBugOnAttachment(2)) ? true : false;
			const bool bHeldWeaponValid = (c.IV.ReEquip_InPrecision || (c.IV.IsEquipped && c.Item_IsRangedInHand())) ? true : false;
			const bool bDisallowForDodge = (c.gbCommand_WasOn(6, 15, 0, 2) && c.giCommand_On(10, 0) <= 0 && !c.Hud_IsPlayerInTextMessage()) ? true : false;
			const bool bAllowEnterState = ((c.giCommand_On(7, 0) > 0 && bHeldWeaponValid && !bSwarmObscures && !c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0) && c.tCoughTimer.time == 0.0 && !bDisallowForDodge) || bPrecisionLockInfoBound) ? true : false; // the PC slot order gives these names; the X360 PDB swaps bAllowEnterState and bCanPrecision
			const bool bInPrecision = (this == c.GetCurrentState());
			const bool bIsBusy = c.IV.IsBusy();
			const bool bBusyInState = (bInPrecision && bIsBusy) ? true : false;
			const bool bBusyNotInState = (!bInPrecision && bIsBusy) ? true : false;
			const bool bAttachingToIMS = c.bIMS_AttemptingToAttach;
			const bool bPlayerCanPrecision = (!bBusyNotInState && (bBusyInState || bAllowEnterState) && !bAttachingToIMS) ? true : false;
			const bool bAICanPrecision = ((bPlayerCanPrecision && c.stalkTarget != 0 && !c.stalkTargetIsFar) || bBusyInState) ? true : false;
			const bool bCanPrecision = (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) ? bPlayerCanPrecision : bAICanPrecision;
			return bCanPrecision;
		}
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		{
			const bool bBumpAllowNav = c.bBump_DetectionAllowed ? c.bBump_AllowNav : 1;
			const bool bStickInIdle = (c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min || !bBumpAllowNav) ? true : false;
			short sTargetSequence = c.sOmni_Precision;
			int iStartTick = 0;
			int iBlendTicks = 10;
			const bool bDisableTurnForShotgun = (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && c.Item_IsWeaponInHand(9, -1)) ? true : false;
			const bool bSelectedTurn = (!bDisableTurnForShotgun && c.Idle_SelectTurnSequence(sTargetSequence)) ? true : false;
			if (bSelectedTurn)
			{
				iStartTick = 0;
			}
			else
			{
				c.rCurNavX = bStickInIdle ? c.Nav_UpdateDecel(c.rLastNavX) : c.Nav_UpdateAccel(c.replicatedControls.ctrlX, c.rLastNavX);
				c.rCurNavZ = bStickInIdle ? c.Nav_UpdateDecel(c.rLastNavZ) : c.Nav_UpdateAccel(c.replicatedControls.ctrlZ, c.rLastNavZ);
				c.Setup4AnimAndCenterBlend(c.rCurNavX, c.rCurNavZ, c.rLastNavX, c.rLastNavZ, 0.7f, elapsed, 8.0f);
				c.UpdateBlendRatio(0, 1.0f);
			}
			c.Nav_UpdateStickControl();
			bool bUpdateAimLayer = false;
			if (c.bNeedStateEquipTrans)
			{
				c.bNeedStateEquipTrans = false;
				bUpdateAimLayer = true;
				iStartTick = 0;
				iBlendTicks = 10;
			}
			if (!c.IsCurSequence(sTargetSequence))
				c.Blend(sTargetSequence, iStartTick, iBlendTicks, false);
			if (!c.IsLayeredSequencePlaying(1, true, -1) || bUpdateAimLayer)
				c.BlendLayer(sq_idx_Pistol_AimBlend, 1, 0, 10, 10, false);
		}
	}

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		if (c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0))
			c.SwitchState(0, false);
	}
};

#endif
