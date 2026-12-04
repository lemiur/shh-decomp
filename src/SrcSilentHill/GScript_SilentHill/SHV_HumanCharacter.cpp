#include "SHV_BloodBossCharacter.h"
#include "StdRTTI.h"
#include "SHV_HumanCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"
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
