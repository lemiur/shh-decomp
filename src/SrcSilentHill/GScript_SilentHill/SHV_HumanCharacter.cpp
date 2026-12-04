#include "SHV_BloodBossCharacter.h"
#include "StdRTTI.h"
#include "SHV_HumanCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "AutoGenCharSeq.h"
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

bool char_script_Human::Item_Is1HTempInHand() // STUB: SHH 0x10af3660 // frame: retail keeps c at [ebp-4]; this unit places it at [ebp-8]
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk1 = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(unk1) == 5;
}

bool char_script_Human::Item_Is2HTempInHand() // STUB: SHH 0x10af36a0 // frame: retail keeps c at [ebp-4]; this unit places it at [ebp-8]
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk1 = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(unk1) == 6;
}

bool char_script_Human::Item_Is1HMeleeInHand() // FUNCTION: SHH 0x10af36e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int bUnk = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(bUnk) == 1;
}

bool char_script_Human::Item_Is2HMeleeInHand() // STUB: SHH 0x10af3720 // frame: retail keeps c at [ebp-4]; this unit places it at [ebp-8]
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk1 = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(unk1) == 2;
}

bool char_script_Human::Item_Is1HRangedInHand() // STUB: SHH 0x10af3760 // frame: retail keeps c at [ebp-4]; this unit places it at [ebp-8]
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk1 = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(unk1) == 3;
}

bool char_script_Human::Item_Is2HRangedInHand() // STUB: SHH 0x10af37a0 // frame: retail keeps c at [ebp-4]; this unit places it at [ebp-8]
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk1 = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(unk1) == 4;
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
