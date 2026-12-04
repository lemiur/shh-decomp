#include "SHV_BloodBossCharacter.h"
#include "StdRTTI.h"
#include "SHV_HumanCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "../../SrcCore/GCore/AIBrain.h"
#include "../../SrcCore/GCore/AIAttributes.h"
#include "SHV_HumanState_Idle.h"
#include "SHV_HumanState_Death.h"
#include "SHV_HumanState_Nav.h"
#include "SHV_HumanState_Hurt.h"
struct TRTTI;

// FUNCTION: SHH 0x10afaae0 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Human@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Human>::GetTypeInfo() const;
// FUNCTION: SHH 0x10afab10 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Human@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
template bool scripting::TScriptStateImpl<char_script_Human>::IsTypeOf(TTypeInfoPrim) const;
// FUNCTION: SHH 0x10afab90 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Human@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Human>::GetParentTypeInfo() const;
// FUNCTION: SHH 0x10afabc0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Human@@@scripting@@UAEPBDXZ
template const char* scripting::TScriptStateImpl<char_script_Human>::GetTypeName();
// FUNCTION: SHH 0x10afd100 ??_G?$TScriptStateImpl@Uchar_script_Human@@@scripting@@UAEPAXI@Z
template scripting::TScriptStateImpl<char_script_Human>::TScriptStateImpl(char_script_Human*, const char*, unsigned int, int);

// FUNCTION: SHH 0x10afd140 ??$rtti_cast@Uchar_script_BloodBoss@@@@YAPAUchar_script_BloodBoss@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10afd1b0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Human@@@scripting@@UAEPAUTScriptCharacter@2@XZ

template char_script_BloodBoss* rtti_cast<char_script_BloodBoss>(TRTTI*);
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Human>::Construct();

// FUNCTION: SHH 0x10afa950 ?Init@?$TScriptState_idle@Uchar_script_Human@@@@UAEXXZ
template void TScriptState_idle<char_script_Human>::Init();
// FUNCTION: SHH 0x10afa970 ?Enter@?$TScriptState_idle@Uchar_script_Human@@@@UAEXXZ
template void TScriptState_idle<char_script_Human>::Enter();
// FUNCTION: SHH 0x10afa9d0 ?Exit@?$TScriptState_idle@Uchar_script_Human@@@@UAEXXZ
template void TScriptState_idle<char_script_Human>::Exit();
// FUNCTION: SHH 0x10afa9f0 ?SetAnim@?$TScriptState_idle@Uchar_script_Human@@@@UAEXXZ
template void TScriptState_idle<char_script_Human>::SetAnim();
// FUNCTION: SHH 0x10afaa40 ?ScoreControl@?$TScriptState_idle@Uchar_script_Human@@@@UAE_NXZ
template bool TScriptState_idle<char_script_Human>::ScoreControl();
// FUNCTION: SHH 0x10afaa60 ?ExecuteNavigation@?$TScriptState_idle@Uchar_script_Human@@@@UAEXM@Z
template void TScriptState_idle<char_script_Human>::ExecuteNavigation(float);
// FUNCTION: SHH 0x10afaaa0 ?ExecuteMoves@?$TScriptState_idle@Uchar_script_Human@@@@UAEXM@Z
template void TScriptState_idle<char_script_Human>::ExecuteMoves(float);
// FUNCTION: SHH 0x10afaac0 ?DuringCommitted@?$TScriptState_idle@Uchar_script_Human@@@@UAEXM@Z
template void TScriptState_idle<char_script_Human>::DuringCommitted(float);
// FUNCTION: SHH 0x10afd000 ??_G?$TScriptState_idle@Uchar_script_Human@@@@UAEPAXI@Z
template TScriptState_idle<char_script_Human>::TScriptState_idle(char_script_Human*);
// FUNCTION: SHH 0x10afce50 ?Init@?$TScriptState_death@Uchar_script_Human@@@@UAEXXZ
template void TScriptState_death<char_script_Human>::Init();
// FUNCTION: SHH 0x10afce70 ?Enter@?$TScriptState_death@Uchar_script_Human@@@@UAEXXZ
template void TScriptState_death<char_script_Human>::Enter();
// FUNCTION: SHH 0x10afcec0 ?Exit@?$TScriptState_death@Uchar_script_Human@@@@UAEXXZ
template void TScriptState_death<char_script_Human>::Exit();
// FUNCTION: SHH 0x10afcef0 ?SetAnim@?$TScriptState_death@Uchar_script_Human@@@@UAEXXZ
template void TScriptState_death<char_script_Human>::SetAnim();
// FUNCTION: SHH 0x10afcf20 ?ScoreControl@?$TScriptState_death@Uchar_script_Human@@@@UAE_NXZ
template bool TScriptState_death<char_script_Human>::ScoreControl();
// FUNCTION: SHH 0x10afcf80 ?ExecuteNavigation@?$TScriptState_death@Uchar_script_Human@@@@UAEXM@Z
template void TScriptState_death<char_script_Human>::ExecuteNavigation(float);
// FUNCTION: SHH 0x10afcfa0 ?ExecuteMoves@?$TScriptState_death@Uchar_script_Human@@@@UAEXM@Z
template void TScriptState_death<char_script_Human>::ExecuteMoves(float);
// FUNCTION: SHH 0x10afcfd0 ?DuringCommitted@?$TScriptState_death@Uchar_script_Human@@@@UAEXM@Z
template void TScriptState_death<char_script_Human>::DuringCommitted(float);
// FUNCTION: SHH 0x10afd0c0 ??_G?$TScriptState_death@Uchar_script_Human@@@@UAEPAXI@Z
template TScriptState_death<char_script_Human>::TScriptState_death(char_script_Human*);
// FUNCTION: SHH 0x10afabe0 ?Init@?$TScriptState_navigation@Uchar_script_Human@@@@UAEXXZ
template void TScriptState_navigation<char_script_Human>::Init();
// FUNCTION: SHH 0x10afac00 ?Enter@?$TScriptState_navigation@Uchar_script_Human@@@@UAEXXZ
template void TScriptState_navigation<char_script_Human>::Enter();
// FUNCTION: SHH 0x10afac60 ?Exit@?$TScriptState_navigation@Uchar_script_Human@@@@UAEXXZ
template void TScriptState_navigation<char_script_Human>::Exit();
// FUNCTION: SHH 0x10afbd20 ?ExecuteMoves@?$TScriptState_navigation@Uchar_script_Human@@@@UAEXM@Z
template void TScriptState_navigation<char_script_Human>::ExecuteMoves(float);
// FUNCTION: SHH 0x10afbd40 ?DuringCommitted@?$TScriptState_navigation@Uchar_script_Human@@@@UAEXM@Z
template void TScriptState_navigation<char_script_Human>::DuringCommitted(float);
// FUNCTION: SHH 0x10afd040 ??_G?$TScriptState_navigation@Uchar_script_Human@@@@UAEPAXI@Z
template TScriptState_navigation<char_script_Human>::TScriptState_navigation(char_script_Human*);
// FUNCTION: SHH 0x10afbdf0 ?Init@?$TScriptState_hurt_nav@Uchar_script_Human@@@@UAEXXZ
template void TScriptState_hurt_nav<char_script_Human>::Init();
// FUNCTION: SHH 0x10afbe10 ?Enter@?$TScriptState_hurt_nav@Uchar_script_Human@@@@UAEXXZ
template void TScriptState_hurt_nav<char_script_Human>::Enter();
// FUNCTION: SHH 0x10afbe80 ?Exit@?$TScriptState_hurt_nav@Uchar_script_Human@@@@UAEXXZ
template void TScriptState_hurt_nav<char_script_Human>::Exit();
// FUNCTION: SHH 0x10afc240 ?ScoreControl@?$TScriptState_hurt_nav@Uchar_script_Human@@@@UAE_NXZ
template bool TScriptState_hurt_nav<char_script_Human>::ScoreControl();
// FUNCTION: SHH 0x10afcd80 ?ExecuteMoves@?$TScriptState_hurt_nav@Uchar_script_Human@@@@UAEXM@Z
template void TScriptState_hurt_nav<char_script_Human>::ExecuteMoves(float);
// FUNCTION: SHH 0x10afcda0 ?DuringCommitted@?$TScriptState_hurt_nav@Uchar_script_Human@@@@UAEXM@Z
template void TScriptState_hurt_nav<char_script_Human>::DuringCommitted(float);
// FUNCTION: SHH 0x10afd080 ??_G?$TScriptState_hurt_nav@Uchar_script_Human@@@@UAEPAXI@Z
template TScriptState_hurt_nav<char_script_Human>::TScriptState_hurt_nav(char_script_Human*);

SCRIPT_CHARACTER_CLASS_INFO(char_script_Human) // FUNCTION: SHH 0x10ada850 // FUNCTION: SHH 0x10ada8d0

	m_classInfo->m_charType1 = "Human";
}

void char_script_Human::Bounds_Update() // FUNCTION: SHH 0x10ae5d00
{ SCRIPT_CHARACTER_CONTEXT(char_script_Human); }

void char_script_Human::StartFX() // FUNCTION: SHH 0x10adddf0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Human); }

void char_script_Human::StopFX() // FUNCTION: SHH 0x10adde10
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Human); }

void char_script_Human::TickScript(float elapsed) // FUNCTION: SHH 0x10adde30
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Human); }

void char_script_Human::TickStateManager(float elapsed) // FUNCTION: SHH 0x10ae4f80
{ SCRIPT_CHARACTER_CONTEXT(char_script_Human); parent::TickStateManager(elapsed); }

void char_script_Human::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10ae5320
{ SCRIPT_CHARACTER_CONTEXT(char_script_Human); parent::ExecuteFirstScriptTick(elapsed); }

bool char_script_Human::Item_IsSelectedInHand() // FUNCTION: SHH 0x10af35b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	return c.Inventory_GetPickupID(0) == c.IV.Selected_PickupID;
}

bool char_script_Human::Item_IsShotgunInHand() // FUNCTION: SHH 0x10af37e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	return c.Inventory_GetPickupID(0) == c.IV.Shotgun_ID;
}

bool char_script_Human::Item_IsAnythingInHand() // FUNCTION: SHH 0x10af3560
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	return c.Inventory_GetPickupID(0) != -1 || c.Inventory_GetPickupID(0) == c.IV.BareHands_ID;
}

bool char_script_Human::Item_CanEquipSelected() // FUNCTION: SHH 0x10af0f60
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (!c.IV.IsEquipped && c.IV.Selected_PickupID != -1)
		return true;
	return false;
}

bool char_script_Human::Item_Is1HTempInHand() // FUNCTION: SHH 0x10af3660
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk3 = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(unk3) == 5;
}

bool char_script_Human::Item_Is2HTempInHand() // FUNCTION: SHH 0x10af36a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk3 = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(unk3) == 6;
}

bool char_script_Human::Item_Is1HMeleeInHand() // FUNCTION: SHH 0x10af36e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int bUnk = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(bUnk) == 1;
}

bool char_script_Human::Item_Is2HMeleeInHand() // FUNCTION: SHH 0x10af3720
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk3 = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(unk3) == 2;
}

bool char_script_Human::Item_Is1HRangedInHand() // FUNCTION: SHH 0x10af3760
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk3 = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(unk3) == 3;
}

bool char_script_Human::Item_Is2HRangedInHand() // FUNCTION: SHH 0x10af37a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk3 = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(unk3) == 4;
}

void char_script_Human::Ranged_Reset() // FUNCTION: SHH 0x10aed7e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	c.lastAimZ = 0.0f;
	c.lastAimX = 0.0f;
}

bool char_script_Human::Interact_IsActionTypeSet() // FUNCTION: SHH 0x10afa8d0
{
	return bInteract_Pickup || bInteract_Investigation || bInteract_IMS || bInteract_Trigger || bInteract_DropTemporary;
}

bool char_script_Human::Item_IsReloading() // FUNCTION: SHH 0x10af3500
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	return c.IsLayeredSequencePlaying(1, false, sq_idx_Pistol_Reload_3rd) || c.IsLayeredSequencePlaying(1, false, sq_idx_Pistol_Reload_1st);
}

bool char_script_Human::Item_IsAiming() // FUNCTION: SHH 0x10af3410
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	return c.IV.IsEquipped && !c.IV.Firing && c.IV.FireTimer == 0 && !c.IV.Equipping && !c.IV.Packing && !c.SlotIsTweening(0) && !c.SlotIsTweening(1) && !c.SlotIsTweening(7);
}

bool char_script_Human::Item_IsFiring() // FUNCTION: SHH 0x10af34b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	return c.IsSqCat(_sqcat_recoil, -1) || c.IsSqCat(_sqcat_recoil, 1);
}

bool char_script_Human::Item_Is1HTempSelected() // FUNCTION: SHH 0x10af35e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk3 = c.IV.Selected_PickupID;
	return c.IV.pMe->Weapon_GetEquipType(unk3) == 5;
}

bool char_script_Human::Item_Is2HTempSelected() // FUNCTION: SHH 0x10af3620
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk3 = c.IV.Selected_PickupID;
	return c.IV.pMe->Weapon_GetEquipType(unk3) == 6;
}

bool char_script_Human::Item_IsFullAutoInHand() // FUNCTION: SHH 0x10af3810
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	return c.Weapon_CanInHandAutoFire();
}

void char_script_Human::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10addfc0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.Melee_AttackValid())
		c.Melee_OfferAttacks();
	if (c.Melee_DefenseValid())
		c.Melee_OfferDefenses();
}

void char_script_Human::Item_ProcessControls() // FUNCTION: SHH 0x10af1160
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	c.Item_UpdateEquipmentStatus();
	c.Item_UpdateTarget();
	c.Ranged_UpdateReticule();
	c.Ranged_UpdateAccuracy();
	c.Item_UpdateWeaponState();
}

bool char_script_Human::Ranged_HandleWeaponFire() // FUNCTION: SHH 0x10aefab0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	bool bFired = false;
	if (c.Item_IsFullAutoInHand())
		bFired = c.Ranged_HandleAutomaticFire();
	else if (c.IV.IncrementRecoil)
	{
		c.Ranged_FireWithPlayerEffects();
		c.IV.IncrementRecoil = false;
		bFired = true;
	}
	return bFired;
}

void char_script_Human::Ranged_IncrementInaccuracy(int& rAccuracyMod, int iIncrement) // STUB: SHH 0x10aef3c0 // retail inlines MMax(int) as if/else (dead jmp); StdMathTrig.h has the ternary
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	rAccuracyMod = MClamp(rAccuracyMod + iIncrement, 0, 10);
}

void char_script_Human::Item_SwitchToBareHands() // FUNCTION: SHH 0x10af29b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	c.RestoreOverriddenSequence(sq_idx_Pistol_Equip);
	c.RestoreOverriddenSequence(sq_idx_Pistol_Pack);
	c.RestoreOverriddenSequence(c.sOmni_Stalk);
	c.RestoreOverriddenSequence(c.sTurnL_Stalk);
	c.RestoreOverriddenSequence(c.sTurnR_Stalk);
	c.Item_UpdateWeaponOverrides(5);
}

void char_script_Human::Ranged_Reload() // FUNCTION: SHH 0x10aefa20
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	c.IV.State = STATE_Reloading;
	c.IV.Reloading = true;
	c.IV.ForceReload = false;
	c.IV.AutoFireCounter = 0;
	if (c.PrecisionMode)
		c.BlendLayer(sq_idx_Pistol_Reload_1st, 1, 0, 10, 10, false);
	else
		c.BlendLayer(sq_idx_Pistol_Reload_3rd, 1, 0, 10, 10, false);
}

void char_script_Human::Ranged_HandleShotgunFire(float rCenterSpread, float rWildSpread) // FUNCTION: SHH 0x10aefb10
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	c.SetInaccuracy(rCenterSpread);
	for (int i = 0; i < 10; i++)
		c.Ranged_FireWithPlayerEffects();
	c.SetInaccuracy(rWildSpread);
	for (int j = 0; j < 5; j++)
		c.Ranged_FireWithPlayerEffects();
}

void char_script_Human::Melee_ResetAimBlendData() // FUNCTION: SHH 0x10aed3a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	c.tTargetBoneTimer = 0;
	c.iNearBoneNum = -1;
	c.bDoFastAimBlend = true;
	c.vMy_LastPos.Set(0.0f, 0.0f, 0.0f);
	c.vTarget_LastPos.Set(0.0f, 0.0f, 0.0f);
}

void char_script_Human::IMS_LadderSpeedScaler(const float rBonusSpeedMax) // STUB: SHH 0x10ae6e50 // lock-free SAME; awaiting a match run
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int iHalfLength = (int)(c.Sequence_GetLength(0) * 0.5f);
	int iCurTick = c.Sequence_GetTick(0);
	if (iCurTick > iHalfLength)
		iCurTick = iHalfLength - (iCurTick - iHalfLength);
	float rProgress = (float)iCurTick / (float)iHalfLength;
	c.Anim_SetSpeed(rProgress * rBonusSpeedMax + 1.0, 0);
}

void char_script_Human::PlayBreathingSounds() // FUNCTION: SHH 0x10af3e80
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.Sequence_GetTick(0) >= 52 && c.Player_Controlled() && c.GetID() == c.GetPlayerID() && c.nav_State == RUNNING && !c.SoundIsPlaying(c.sfxAlexBreath_Run))
		c.SoundPlay(c.sfxAlexBreath_Run, 0.2f);
}

bool char_script_Human::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // STUB: SHH 0x10ade020 // lock-free SAME; awaiting a match run
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	switch (action)
	{
	break; // The generated action switch places a break before its first case.
	case ACTIONTYPE_AttackExposed:
	{
		bool bInRange = c.AI_GetBrain().Get_DistanceToEnemy() <= c.AI_GetAttributes().Get_OuterAttackZoneRadius();
		if (bInRange)
			return false;
		return true;
	}
	}
	return parent::CheckActionPreconditions(action, Brain);
}

void char_script_Human::Item_UnequipSelected(bool bPlayAnimation) // FUNCTION: SHH 0x10af10c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (!bPlayAnimation && c.Item_IsAnythingInHand())
	{
		if (c.Item_IsTempInHand())
		{
			c.Inventory_Drop(false, -1, false);
			c.IV.SetTemporary(-1, false);
		}
		else
			c.Inventory_Pack(-1, false);
	}
	c.IV.ForcePack = bPlayAnimation;
}

bool char_script_Human::Ranged_Fire() // FUNCTION: SHH 0x10aef890
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.IV.Aiming && c.IV.AimTimer == 0)
	{
		c.IV.State = STATE_Firing;
		c.IV.Firing = true;
		c.IV.ForceFire = false;
		c.IV.IncrementRecoil = true;
		c.BlendLayer(sq_idx_Pistol_Fire, 7, 0, 0, 0, false);
		if (!c.Item_IsFullAutoInHand() && c.Ranged_HandleWeaponFire())
			c.Ranged_IncrementInaccuracy(c.IV.RecoilTimer, 3);
		return true;
	}
	return false;
}

bool char_script_Human::Item_IsPacking() // FUNCTION: SHH 0x10af3360
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	bool bPacking = c.IsCurSequence(c.IV.PackPtr);
	if (!bPacking)
	{
		bPacking = c.IsLayeredSeqPtrPlaying(1, true, c.IV.PackPtr);
		if (c.IV.PackTweenOut)
		{
			if (bPacking && (c.IV.ReEquip_InPrecision || c.IV.ReEquip_InStalk))
			{
				c.StopLayeredSequence(1, 1);
				bPacking = false;
			}
			if (!bPacking)
				c.IV.PackTweenOut = false;
		}
	}
	return bPacking;
}

void char_script_Human::UpdateSmokeReaction() // FUNCTION: SHH 0x10ae62c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (!c.IsSqCat(_sqcat_reaction, -1))
	{
		if (c.rEnemyGrapplePower >= 8.0f)
			c.Blend(sq_idx_Human_Cough_React, 0, 10, false);
		else if (c.rEnemyGrapplePower > 0.0f)
			c.tTicksUntilSmogPwrCountsDown++;
		if (c.tTicksUntilSmogPwrCountsDown >= 60)
		{
			c.tTicksUntilSmogPwrCountsDown = 0;
			c.rEnemyGrapplePower -= 1.0f;
		}
	}
}

void char_script_Human::Interact_DetectActionDoubleTap() // FUNCTION: SHH 0x10aefcd0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	bool bActionTapped = c.gbCommand_WasOn(34, 0, 0, 2);
	bool bTimerAtZero = c.tActionTapTimer == 0;
	if (bActionTapped)
		c.tActionTapTimer = 35;
	if (c.tActionTapTimer > 0)
	{
		c.tActionTapTimer--;
		if (bActionTapped && !bTimerAtZero)
			c.bActionDoubleTap = true;
	}
	else
	{
		c.bActionDoubleTap = false;
		c.tActionTapTimer = 0;
	}
}

bool char_script_Human::Nav_DefenseValid() // FUNCTION: SHH 0x10ae6460
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	return !c.IV.IsBusy() && c.tCoughTimer.time == 0.0f && !c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0) && c.tDefenseDelayTimer <= 0;
}

bool char_script_Human::Nav_HurtStateNeeded() // FUNCTION: SHH 0x10ae6390
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.Dialogue_IsActive())
		return false;
	return (c.Health_GetPercentage() < 25.0 || c.IsInInfoBound(3, 0, 0, 0)) && !c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0);
}

void char_script_Human::Item_UpdateEquipmentStatus() // FUNCTION: SHH 0x10af11b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	c.IV.InMeleeSqCat = c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0);
	c.IV.TryingToFire = false;
	c.IV.TryingToReload = false;
	c.IV.Equipping = c.Item_IsEquipping();
	c.IV.Packing = c.Item_IsPacking();
	c.IV.Aiming = c.Item_IsAiming();
	c.IV.Firing = c.Item_IsFiring();
	c.IV.Reloading = c.Item_IsReloading();
	c.IV.UpdateAvailabilties();
}

void char_script_Human::Ranged_FireWithPlayerEffects() // FUNCTION: SHH 0x10aef940
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.Weapon_IsNewWeapon())
		c.Fire(0, 0, 1);
	else
		c.Fire(1);
	if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
	{
		if (c.PrecisionMode == 0)
			c.FX_ScreenShake(0, 0.1f, 0.5f, 15.0f, 0.2f);
		if (!c.Weapon_HasAmmo() && c.Weapon_IsAbleToReload())
			c.IV.ForceReload = true;
	}
}

void char_script_Human::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10ae4cc0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.bImmunityOn && c.IsSqCat(_sqcat_block, -1))
		damageType = TIDStringLiteral("defend");
	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}

void char_script_Human::Melee_DefenseRotateScaled(bool bDodgeRoll) // FUNCTION: SHH 0x10ae87a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.stalkTarget == 0)
		return;
	float rTick = (float)c.Sequence_GetTick(0);
	float rSeqLength = (float)c.Sequence_GetLength(0);
	float rProgress = rTick / rSeqLength;
	if (bDodgeRoll)
		rProgress = rProgress * rProgress * rProgress * rProgress * rProgress;
	float rRotateSpeed = c.Stalk_TurnSpeed_Min + (c.Stalk_TurnSpeed_Max - c.Stalk_TurnSpeed_Min) * rProgress;
	if (!bDodgeRoll || c.giCommand_On(7, 0) > 0)
		c.Rotate_FaceTarget(c.stalkTarget, rRotateSpeed, 0, 0.0f);
}

void char_script_Human::Item_UpdateTarget() // FUNCTION: SHH 0x10af1440
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	TVector vTargetLoc(0.0f, 0.0f, 0.0f);
	if (c.stalkTarget)
		vTargetLoc = c.GetBonePosByIndex(c.GetTargetingBoneIndex(c.stalkTarget), c.stalkTarget);
	else if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID())
		c.AI_GetPositionOfTarget(vTargetLoc);
	else
		vTargetLoc = c.Camera_Position() + c.Camera_LookDirection() * 500.0f;
	c.SetWeaponTarget(vTargetLoc);
}

bool char_script_Human::Melee_ValidateCharacterDefense() // FUNCTION: SHH 0x10aea720
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	bool bReturn = false;
	bool bIsAttacking = c.Target_IsSqCat(TBitField<96>(_sqcat_openerAttack, _sqcat_dodgeAttack), -1);
	bool bInWindow = c.Target_Sequence_GetTick(c.stalkTarget, 0) <= 20;
	int iRandomNumber = c.giRandom(0, 100);
	bool bChanceToDefend = iRandomNumber >= 15;
	bool bOffering = false;
	scripting::TScriptCharacter* pTarget = GetScriptCharacter(c.stalkTarget);
	if (bIsAttacking && pTarget)
	{
		char_script_BaseCharacter* pBase = rtti_cast<char_script_BaseCharacter>(pTarget);
		if (pBase)
			bOffering = pBase->bOfferingPerfectDefense;
	}
	bReturn = bIsAttacking && ((bInWindow && bChanceToDefend) || bOffering);
	return bReturn;
}

void char_script_Human::Ranged_UpdateReticule() // FUNCTION: SHH 0x10aeec80
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && c.IV.ReticuleEnabled)
	{
		if (c.IV.ReticuleState != 2)
		{
			c.IV.ReticuleState = 2;
			c.SetReticuleColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
		}
		if (c.IV.TargetState == 2)
			c.SetReticuleColor(TRGBA(1.0f, 1.0f, 0.039f, 0.0f));
		else if (c.IV.TargetState == 0)
			c.SetReticuleColor(TRGBA(1.0f, 0.0f, 0.2f, 1.0f));
		else
			c.SetReticuleColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
	}
}

bool char_script_Human::Melee_ValidatePipeOrderDefense() // FUNCTION: SHH 0x10aea830
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	bool bReturnValue = false;
	if (c.IsCharacterPipeOrder())
	{
		bool bIsAttacking = c.Target_IsSqCat(TBitField<96>(_sqcat_openerAttack, _sqcat_dodgeAttack), -1);
		bool bInWindow = c.Target_Sequence_GetTick(c.stalkTarget, 0) <= 20;
		int iRandomNumber = c.giRandom(0, 100);
		bool bChanceToDefend = iRandomNumber >= 50;
		bool bOffering = false;
		scripting::TScriptCharacter* pTarget = GetScriptCharacter(c.stalkTarget);
		if (bIsAttacking && pTarget)
		{
			char_script_BaseCharacter* pBase = rtti_cast<char_script_BaseCharacter>(pTarget);
			if (pBase)
				bOffering = pBase->bOfferingPerfectDefense;
		}
		bReturnValue = bIsAttacking && ((bInWindow && bChanceToDefend) || bOffering);
	}
	return bReturnValue;
}

void char_script_Human::Ally_RegenerateHealth() // FUNCTION: SHH 0x10ae6d10
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.IsSqCat(TBitField<96>(_sqcat_reaction, _sqcat_grabreact), 0))
		c.tAlly_RegenerationTimer = 300;
	else if (c.tAlly_RegenerationTimer > 0)
		c.tAlly_RegenerationTimer--;
	else if (c.tAlly_RegenerationTimer < 0)
		c.tAlly_RegenerationTimer = 0;
	else
	{
		float rHealth = c.Health_GetPoints();
		float rMaxHealth = c.Health_GetMax();
		if (rHealth < rMaxHealth)
		{
			float rMissing = rMaxHealth - rHealth;
			if (rMissing < 0.025f)
				c.Health_RestorePoints(rMissing);
			else
				c.Health_RestorePoints(0.025f);
		}
	}
}

bool char_script_Human::Ranged_HandleAutomaticFire() // STUB: SHH 0x10aefb90 // retail stores giCommand_On(24, 0) > 0 with test/setg and no xor ecx,ecx; every bool spelling tried emits the xor
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	bool bFired = false;
	bool bTriggerHeld = c.giCommand_On(24, 0) > 0;
	bool bHasAmmo = c.Weapon_HasAmmo();
	bool bFiring = bTriggerHeld && bHasAmmo && !(c.giCommand_On(10, 0) > 0);
	if (!bTriggerHeld || c.IV.Reloading || c.IV.Packing || c.IV.Equipping)
		c.IV.AutoFireCounter = 0;
	else
		c.IV.AutoFireCounter++;
	if (bFiring && (!c.Item_IsFullAutoInHand() || c.IV.AutoFireCounter % c.IV.AutomaticFireRate == 1))
	{
		c.Ranged_FireWithPlayerEffects();
		bFired = true;
	}
	else if (!bFiring && c.Item_IsFiring())
	{
		c.IV.AutoFireCounter = 0;
		c.StopLayeredSequence(1, 0);
	}
	return bFired;
}

void char_script_Human::Item_SwitchEquipTypeImmediate(int iPickupID) // FUNCTION: SHH 0x10af1c80
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (iPickupID == -1)
		return;
	if (c.IV.Current_PickupID != iPickupID)
	{
		c.Inventory_EquipID(iPickupID, true, 0, false);
		c.IV.Current_PickupID = iPickupID;
	}
	c.IV.SetEquipped(false);
	if (c.IV.Pickup_IsRanged(iPickupID))
	{
		c.IV.SetRanged(iPickupID, true);
		c.IV.SelectSlot(2);
	}
	else if (c.IV.Pickup_IsMelee(iPickupID))
	{
		c.IV.SetMelee(iPickupID, true);
		c.IV.SelectSlot(1);
	}
	else
	{
		c.IV.SetTemporary(iPickupID, true);
		c.IV.SelectSlot(3);
	}
	c.IV.SetEquipped(true);
	c.IV.Current_EquipType = -1;
	c.Item_SwitchEquipType(false);
	c.IV.ResetEquipData();
}

void char_script_Human::Melee_UpdateAttackDelay() // FUNCTION: SHH 0x10ae7970
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.IsCharacterPipeOrder())
	{
		if (c.Target_IsSqCat(_sqcat_attack, -1))
		{
			c.bMelee_OfferAttack = false;
			c.tMelee_AttackTimer = 10;
		}
		else if (c.IsSqCat(_sqcat_attack, -1))
			c.tMelee_AttackTimer = 0;
		else if (c.tMelee_AttackTimer == 0)
		{
			c.bMelee_OfferAttack = !c.bMelee_OfferAttack;
			if (c.bMelee_OfferAttack)
				c.tMelee_AttackTimer = 10;
			else
				c.tMelee_AttackTimer = c.giRandom(50, 100);
		}
		else if (c.tMelee_AttackTimer > 0)
			c.tMelee_AttackTimer--;
		else
			c.tMelee_AttackTimer = 0;
	}
}

void char_script_Human::InitCollision() // FUNCTION: SHH 0x10adab80
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	m_capsule_Dbind_hips = DefineCollisionCapsule("Dbind_hips", 0x8010);
	m_capsule_Dbind_rightUpLeg = DefineCollisionCapsule("Dbind_rightUpLeg", 0x10010);
	m_capsule_Dbind_rightLeg = DefineCollisionCapsule("Dbind_rightLeg", 0x20020);
	m_capsule_Dbind_rightFoot = DefineCollisionCapsule("Dbind_rightFoot", 0x40020);
	m_capsule_Dbind_leftUpLeg = DefineCollisionCapsule("Dbind_leftUpLeg", 0x100010);
	m_capsule_Dbind_leftLeg = DefineCollisionCapsule("Dbind_leftLeg", 0x200020);
	m_capsule_Dbind_leftFoot = DefineCollisionCapsule("Dbind_leftFoot", 0x400020);
	m_capsule_Dbind_spine3 = DefineCollisionCapsule("Dbind_spine3", 0xf010);
	m_capsule_Dbind_neck1 = DefineCollisionCapsule("Dbind_neck1", 0xc0);
	m_capsule_Dbind_leftArm = DefineCollisionCapsule("Dbind_leftArm", 0x20000010);
	m_capsule_Dbind_leftForearm = DefineCollisionCapsule("Dbind_leftForearm", 0x10000010);
	m_capsule_Dbind_leftHand = DefineCollisionCapsule("Dbind_leftHand", 0x40000010);
	m_capsule_Dbind_rightArm = DefineCollisionCapsule("Dbind_rightArm", 0x2000010);
	m_capsule_Dbind_rightForearm = DefineCollisionCapsule("Dbind_rightForearm", 0x1000010);
	m_capsule_Dbind_rightHand = DefineCollisionCapsule("Dbind_rightHand", 0x4000010);
}

bool char_script_Human::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // STUB: SHH 0x10adde60
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);
	if (moveCondition & 0x1)
		pass &= Health_Critical();
	if (moveCondition & 0x2000)
		pass &= c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max;
	if (moveCondition & 0x200000)
		pass &= !c.Target_CurSequence_IsCategory(_sqcat_sawHeld, -1, c.stalkTarget) && !c.Target_CurSequence_IsCategory(_sqcat_blockBreaker, -1, c.stalkTarget);
	if (moveCondition & 0x100000)
		pass &= c.tImmuneToSmogProj > 0;
	if (moveCondition & 0x1000000)
		pass &= c.tShotgunHitTimer > 0.2f;
	return pass;
}

void char_script_Human::Melee_DefenseHandleExit() // STUB: SHH 0x10aea150 // retail tests bInPerfectDefense with jne body; jmp next (shape not found yet)
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	bool bDirTrans = c.bDirTransFromOmniDodge;
	c.bDirTransFromOmniDodge = false;
	if (bDirTrans)
		return;
	if (c.bInPerfectDefense)
		c.bInPerfectDefense = false;
	if (c.bImmunityOn)
	{
		c.bImmunityOn = false;
		c.ClearImmunity(0);
	}
	if (c.bTutorial_IsTipOn)
	{
		c.bTutorial_IsTipOn = false;
		c.Hud_UntriggerTextMessage(TIDStringLiteral("IDS_COMBAT_COUNTER"));
	}
}

void char_script_Human::Ranged_CalculateStickInaccuracyMod(float& rAccuracyMod, float rStickSpeed) // STUB: SHH 0x10aef420 // draft: local slot order differs
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	float rDiff = rAccuracyMod - rStickSpeed;
	float rAbsDiff = MAbs(rDiff);
	if (rAccuracyMod > rStickSpeed)
	{
		if (rAbsDiff < 0.1f)
			rAccuracyMod = rStickSpeed;
		else
			rAccuracyMod -= 0.1f;
	}
	else
	{
		if (rAbsDiff < 0.05f)
			rAccuracyMod = rStickSpeed;
		else
			rAccuracyMod += 0.05f;
	}
	rAccuracyMod = MClamp(rAccuracyMod, 0.0f, 0.4f);
}
