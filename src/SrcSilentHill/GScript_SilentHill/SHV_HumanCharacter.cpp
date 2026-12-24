// flags: /D GCORE_IMPORT
#include "SHV_BloodBossCharacter.h"
#include "StdRtti.h"
#include "SHV_HumanCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "AIBrain.h"
#include "../GGame_SilentHill/SHV_AIEnumValues.h"
#include "../../SrcCore/GCore/AIAttributes.h"
#include "SHV_HumanState_Idle.h"
#include "SHV_HumanState_Death.h"
#include "SHV_HumanState_Nav.h"
#include "SHV_HumanState_Hurt.h"
#include "GO.h"
#include "SHV_SepulcherCharacter.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "SHV_ScriptMessage.h"
struct TRTTI;

















































// Class information shared by all human characters: they answer to the character type "Human".
SCRIPT_CHARACTER_CLASS_INFO(char_script_Human) // FUNCTION: SHH 0x10ada850 // FUNCTION: SHH 0x10ada8d0

	m_classInfo->m_charType1 = "Human";
}



// Adds the states of a human on top of the base states: idle, moving about, moving while hurt, and death.
void char_script_Human::AddStates() // FUNCTION: SHH 0x10ada910
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	parent::AddStates();
	TScriptState_idle<char_script_Human>* new_state_idle = new TScriptState_idle<char_script_Human>(this); AddState(new_state_idle);
	TScriptState_navigation<char_script_Human>* new_state_navigation = new TScriptState_navigation<char_script_Human>(this); AddState(new_state_navigation);
	TScriptState_hurt_nav<char_script_Human>* new_state_hurt_nav = new TScriptState_hurt_nav<char_script_Human>(this); AddState(new_state_hurt_nav);
	TScriptState_death<char_script_Human>* new_state_death = new TScriptState_death<char_script_Human>(this); AddState(new_state_death);
}












static scripting::TScriptCharacterDefImpl<char_script_Human> tmp_cs_Human_("Human"); bool char_script_Human::m_unDeadStripped;
// Defines the capsules that take hits on the hips, legs, feet, spine, neck, arms and hands.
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
// Loads effects in advance that every human may need: dust, blood, smoke, sparks. The sound calls do nothing.
void char_script_Human::PreCache() // FUNCTION: SHH 0x10adad30
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	c.SoundPreCache("ELE100");
	c.SoundPreCache("ELE102");
	c.SoundPreCache("ELE106");
	c.SoundPreCache("knife_equip");
	c.SoundPreCache("pipe_equip");
	c.SoundPreCache("equip_axe");
	c.SoundPreCache("Gun_shotgun_reload");
	c.SoundPreCache("equip_handgun");
	c.SoundPreCache("equip_shotgun");
	c.SoundPreCache("equip_rifle");
	c.SoundPreCache("Equip_laser_upgrade");
	c.SoundPreCache("Equip_handgun_upgrade");
	c.SoundPreCache("Equip_shotgun_upgrade");
	c.SoundPreCache("Equip_rifle_upgrade");
	c.SoundPreCache("saw_start");
	c.SoundPreCache("saw_idle_LP");
	c.SoundPreCache("saw_thrust_LP");
	c.SoundPreCache("saw_slash");
	c.SoundPreCache("saw_stall");
	c.SoundPreCache("CagedCreature_Success");
	c.SoundPreCache("CagedCreature_FailLoop");
	c.SoundPreCache("ims_crank_forward");
	c.SoundPreCache("ims_crank_backward");
	c.SoundPreCache("sewer_door_open");
	c.SoundPreCache("sewer_door_close");
	c.SoundPreCache("lair_gate_open");
	c.SoundPreCache("lair_gate_close");
	c.SoundPreCache("Alex_Walk_Breath");
	c.SoundPreCache("Alex_Run_Breath");
	c.SoundPreCache("use_serum");
	c.SoundPreCache("use_health");
	c.SoundPreCache("fleshwall_idle_knife");
	c.FX_PreCache(TIDStringLiteral("IDS_FX_DUST_HUMAN_BODY_FALL"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_DUST_HUMAN_DODGE_ROLL"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_HUMAN_COUGH"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_BLOOD_DRIPPING09"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_WALL_IMPACT_SPARK"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_BLOOD_SPRAY_CHAINSAW"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_SMOKE_SAW"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_SPARKS_SAW01"));
}
































// Returns true if the character already has something to do with the nearby object: pick it up, look at it, use
// it for an animated interaction, set off its trigger, or put down a temporary weapon.
inline bool char_script_Human::Interact_IsActionTypeSet() // FUNCTION: SHH 0x10afa8d0
{
	return bInteract_Pickup || bInteract_Investigation || bInteract_IMS || bInteract_Trigger || bInteract_DropTemporary;
}
// Lists the watch variables of debug pages 2 to 4, then runs the set-up of the particular character.
void char_script_Human::InitScript() // FUNCTION: SHH 0x10adb140
{
	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	c.iCurrentWatch = 2;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, tRunningTimer, "tRunningTimer", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IntendedBlendRatio, "IntendedBlendRatio", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, ActualBlendRatio, "ActualBlendRatio", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, replicatedControls.ctrlX, "replicatedControls.ctrlX", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, replicatedControls.ctrlZ, "replicatedControls.ctrlZ", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rCurNavX, "rCurNavX", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rCurNavZ, "rCurNavZ", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rLastNavX, "rLastNavX", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rLastNavZ, "rLastNavZ", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	c.iCurrentWatch = 3;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.InMeleeSqCat, "IV.InMeleeSqCat", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.FrameRate, "IV.FrameRate", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.AutomaticFireRate, "IV.AutomaticFireRate", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.LStick_Accuracy, "IV.LStick_Accuracy", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.RStick_Accuracy, "IV.RStick_Accuracy", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Recoil_Accuracy, "IV.Recoil_Accuracy", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.IncrementRecoil, "IV.IncrementRecoil", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.RecoilTimer, "IV.RecoilTimer", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.AutoFireCounter, "IV.AutoFireCounter", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.ReticuleEnabled, "IV.ReticuleEnabled", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.ReticuleState, "IV.ReticuleState", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.AimTimer, "IV.AimTimer", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.FireTimer, "IV.FireTimer", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.RecoilTimer, "IV.RecoilTimer", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.AutoFireCounter, "IV.AutoFireCounter", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Inventory_MeleeTotal, "IV.Inventory_MeleeTotal", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.BareHands_Owned, "IV.BareHands_Owned", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.LargeKnife_Owned, "IV.LargeKnife_Owned", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Pipe_Owned, "IV.Pipe_Owned", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.BarbedPipe_Owned, "IV.BarbedPipe_Owned", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Axe_Owned, "IV.Axe_Owned", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Saw_Owned, "IV.Saw_Owned", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Scalpel_Owned, "IV.Scalpel_Owned", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Sword_Owned, "IV.Sword_Owned", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Inventory_RangedTotal, "IV.Inventory_RangedTotal", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Pistol_Owned, "IV.Pistol_Owned", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Shotgun_Owned, "IV.Shotgun_Owned", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Rifle_Owned, "IV.Rifle_Owned", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Laser_Owned, "IV.Laser_Owned", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	c.iCurrentWatch = 4;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.IsEquipped, "IV.IsEquipped", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.ReEquip_InPrecision, "IV.ReEquip_InPrecision", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.ReEquip_InStalk, "IV.ReEquip_InStalk", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.EquipMelee, "IV.EquipMelee", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.EquipRanged, "IV.EquipRanged", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.EquipTemporary, "IV.EquipTemporary", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.ForceGrab, "IV.ForceGrab", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.ForceEquip, "IV.ForceEquip", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.ForcePack, "IV.ForcePack", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.ForceMelee, "IV.ForceMelee", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.ForceRanged, "IV.ForceRanged", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.ForceTemporary, "IV.ForceTemporary", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Equipping, "IV.Equipping", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Packing, "IV.Packing", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.PackTweenOut, "IV.PackTweenOut", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Melee_PickupID, "IV.Melee_PickupID", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Ranged_PickupID, "IV.Ranged_PickupID", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Temporary_PickupID, "IV.Temporary_PickupID", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Selected_Slot, "IV.Selected_Slot", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Selected_LastSlot, "IV.Selected_LastSlot", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Selected_PickupID, "IV.Selected_PickupID", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Selected_EquipType, "IV.Selected_EquipType", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Current_PickupID, "IV.Current_PickupID", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IV.Current_EquipType, "IV.Current_EquipType", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	InitCharacterSpecific();
}
















































































































































// Looks up the sounds and the weapon IDs of the human script once the character is in the level. The weapon IDs
// in IV (the inventory variables) are compared with the item in the character's hand from then on.
void char_script_Human::InitInLevel() // FUNCTION: SHH 0x10add940
{
	parent::InitInLevel();
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	c.sfxElleAngry01 = c.SoundCache("ELE100", -1);
	c.sfxElleAngry02 = c.SoundCache("ELE102", -1);
	c.sfxElleAngry03 = c.SoundCache("ELE106", -1);
	c.sfxEquip_Knife = c.SoundCache("knife_equip", -1);
	c.sfxEquip_Pipe = c.SoundCache("pipe_equip", -1);
	c.sfxEquip_Axe = c.SoundCache("equip_axe", -1);
	c.sfxEquip_Saw = c.SoundCache("saw_start", -1);
	c.sfxEquip_Pistol = c.SoundCache("equip_handgun", -1);
	c.sfxEquip_Shotgun = c.SoundCache("equip_shotgun", -1);
	c.sfxEquip_Rifle = c.SoundCache("equip_rifle", -1);
	c.sfxEquip_Laser = c.SoundCache("Equip_laser_upgrade", -1);
	c.sfxEquip_PistolUpg = c.SoundCache("Equip_handgun_upgrade", -1);
	c.sfxEquip_ShotgunUpg = c.SoundCache("Equip_shotgun_upgrade", -1);
	c.sfxEquip_RifleUpg = c.SoundCache("Equip_rifle_upgrade", -1);
	c.sfxSentinelStruggleLoop = c.SoundCache("CagedCreature_FailLoop", -1);
	c.sfxSentinelSolvedEnter = c.SoundCache("CagedCreature_Success", -1);
	c.sfxShotgunReload = c.SoundCache("Gun_shotgun_reload", -1);
	c.sfxDoorUnlock = c.SoundCache("door_unlock_01", -1);
	c.sfxSawStart = c.SoundCache("saw_start", -1);
	c.sfxSawIdleLoop = c.SoundCache("saw_idle_LP", -1);
	c.sfxSawThrustLoop = c.SoundCache("saw_thrust_LP", -1);
	c.sfxSawFleshLoop = c.SoundCache("saw_flesh_lp", -1);
	c.sfxSawSlash = c.SoundCache("saw_slash", -1);
	c.sfxSawStall = c.SoundCache("saw_stall", -1);
	c.sfxAlexBreath_Run = c.SoundCache("Alex_Run_Breath", -1);
	c.sfxAlexBreath_Walk = c.SoundCache("Alex_Walk_Breath", -1);
	c.sfxUseSerum = c.SoundCache("use_serum", -1);
	c.sfxUseHealth = c.SoundCache("use_health", -1);
	c.sfxFleshWall_Idle = c.SoundCache("fleshwall_idle_knife", -1);
	c.sfxBrick_Struggle = c.SoundCache("ims_brick_struggle_lp", -1);
	c.sfxSewer_Door_CrankF = c.SoundCache("ims_crank_forward", -1);
	c.sfxSewer_Door_CrankB = c.SoundCache("ims_crank_backward", -1);
	c.sfxSewer_Door_Open = c.SoundCache("sewer_door_open", -1);
	c.sfxSewer_Door_Close = c.SoundCache("sewer_door_close", -1);
	c.sfxLair_Gate_Open = c.SoundCache("lair_gate_open", -1);
	c.sfxLair_Gate_Close = c.SoundCache("lair_gate_close", -1);
	c.IV.Laser_ID = c.Weapon_GetID("laser");
	c.IV.BareHands_ID = c.Weapon_GetID("barehands");
	c.IV.LargeKnife_ID = c.Weapon_GetID("largeknife");
	c.IV.Dagger_ID = c.Weapon_GetID("dagger");
	c.IV.Pipe_ID = c.Weapon_GetID("pipe");
	c.IV.BarbedPipe_ID = c.Weapon_GetID("barbedpipe");
	c.IV.Axe_ID = c.Weapon_GetID("axe");
	c.IV.Saw_ID = c.Weapon_GetID("saw");
	c.IV.Scalpel_ID = c.Weapon_GetID("scalpel");
	c.IV.Branch_ID = c.Weapon_GetID("branch");
	c.IV.Sword_ID = c.Weapon_GetID("sword");
	c.IV.Pistol_ID = c.Weapon_GetID("pistol");
	c.IV.Shotgun_ID = c.Weapon_GetID("shotgun");
	c.IV.Rifle_ID = c.Weapon_GetID("rifle");
}




















































// Humans have no effects of their own to start here; the base class has none either.
void char_script_Human::StartFX() // FUNCTION: SHH 0x10adddf0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Human); }
// Humans have no effects of their own to stop here; the base class has none either.
void char_script_Human::StopFX() // FUNCTION: SHH 0x10adde10
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Human); }
// Adds nothing to the tick of the base class, which updates the state manager.
void char_script_Human::TickScript(float elapsed) // FUNCTION: SHH 0x10adde30
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Human); }
// Adds human conditions of an attack or reaction to the base ones, for example critical health or running.
bool char_script_Human::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10adde60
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

// Offers the melee attacks and defenses that are possible at the moment to the move selection.
void char_script_Human::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10addfc0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.Melee_AttackValid())
		c.Melee_OfferAttacks();
	if (c.Melee_DefenseValid())
		c.Melee_OfferDefenses();
}






















// Adds one rule to the base ones: no exposed attack while the enemy is inside the outer attack zone.
bool char_script_Human::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10ade020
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

// Turns the AI's current action into stick and button input, as if a player controlled the human.
void char_script_Human::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x10ade0d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	switch (action)
	{
	case ACTIONTYPE_INVALID:
		switch (event)
		{
		default:
			break;
		}
		break;
	case ACTIONTYPE_FindSquadTarget:
		switch (event)
		{
		break;
		case SE_ActionTick:
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), false);
			break;
		}
		break;
	case ACTIONTYPE_Search:
		switch (event)
		{
		break;
		case SE_ActionTick:
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), false);
			break;
		}
		break;
	case ACTIONTYPE_GotoDisturbance:
		switch (event)
		{
		break;
		case SE_ActionTick:
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), false);
			break;
		}
		break;
	case ACTIONTYPE_LookAtDisturbance:
		switch (event)
		{
		break;
		case SE_ActionTick:
		{
			TVector facingDir;
			float turnAngleDeg;
			if (c.AI_GetFacingDirWorld(facingDir, &turnAngleDeg) && MAbs(turnAngleDeg) > 10.0)
				c.Rotate_TowardsFacing(facingDir, 800.0f, false, false);
			else
				c.AI_NotifyActionComplete();
		}
		break;
		}
		break;
	case ACTIONTYPE_Attack:
		switch (event)
		{
		break;
		case SE_ActionTick:
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), false);
			break;
		}
		break;
	case ACTIONTYPE_AttackMeleeWait:
		switch (event)
		{
		break;
		case SE_ActionStart:
		case SE_ActionTick:
			if (!c.Item_IsAnythingInHand())
			{
				c.Item_SwitchEquipTypeImmediate(c.IV.Pipe_ID);
				c.Item_SwitchEquipTypeImmediate(c.IV.Pistol_ID);
				c.Item_SwitchEquipTypeImmediate(c.IV.Shotgun_ID);
			}
			Brain.Set_IgnoreQuadrantToAttack(true);
			if (c.Item_IsRangedInHand())
				c.Ranged_UpdateAIInput(Brain);
			else
				c.Stalk_UpdateAIInput(Brain);
			break;
		}
		break;
	case ACTIONTYPE_AttackMelee:
		switch (event)
		{
		break;
		case SE_ActionStart:
		case SE_ActionTick:
			if (!c.Item_IsAnythingInHand() && c.GetCharacterClass(0) == CHARCLASS_Sheriff)
			{
				c.Item_SwitchEquipTypeImmediate(c.IV.Pipe_ID);
				c.Item_SwitchEquipTypeImmediate(c.IV.Pistol_ID);
				c.Item_SwitchEquipTypeImmediate(c.IV.Shotgun_ID);
			}
			Brain.Set_IgnoreQuadrantToAttack(true);
			if (c.Item_IsRangedInHand())
				c.Ranged_UpdateAIInput(Brain);
			else
			{
				if (!c.bSawMotorIsOn && (c.IsCharacterSawOrder() || c.bHumanCharIsCurtis))
					c.PressButton(4);
				c.Stalk_UpdateAIInput(Brain);
			}
			break;
		}
		break;
	case ACTIONTYPE_RushEnemy:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_MovementRigidity(10.0f);
			break;
		case SE_ActionTick:
			if (c.Item_IsRangedInHand())
				c.Ranged_UpdateAIInput(Brain);
			else
				c.Idle_UpdateAIInput(Brain, 1.0f);
			break;
		}
		break;
	case ACTIONTYPE_ApproachEnemy:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_IgnoreQuadrantToAttack(true);
			Brain.Set_MovementRigidity(10.0f);
			break;
		case SE_ActionTick:
			c.Idle_UpdateAIInput(Brain, 1.0f);
			break;
		}
		break;
	case ACTIONTYPE_StalkEnemy:
		switch (event)
		{
		break;
		case SE_ActionTick:
			if (c.Item_IsRangedInHand())
				c.Ranged_UpdateAIInput(Brain);
			else if (!c.Stalk_UpdateAIInput(Brain))
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), false);
			break;
		}
		break;
	case ACTIONTYPE_Idle:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_MovementRigidity(5.0f);
			break;
		case SE_ActionTick:
			c.Idle_UpdateAIInput(Brain, 0.4f);
			break;
		}
		break;
	case ACTIONTYPE_GotoHint:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_MovementRigidity(5.0f);
			break;
		case SE_ActionTick:
			if (c.IMS_CheckDisengage())
				return;
			if (Brain.Get_DistanceToDest() < 36.0)
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), 0.4f, !c.AI_IsSuppressed(0.0f));
			else
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), !c.AI_IsSuppressed(0.0f));
			break;
		}
		break;
	case ACTIONTYPE_GotoFleeToRegion:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_MovementRigidity(5.0f);
			break;
		case SE_ActionTick:
			if (c.IMS_CheckDisengage())
				return;
			if (Brain.Get_DistanceToDest() < 36.0)
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), 0.4f, !c.AI_IsSuppressed(0.0f));
			else
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), !c.AI_IsSuppressed(0.0f));
			break;
		}
		break;
	case ACTIONTYPE_UseFleeToRegion:
		switch (event)
		{
		break;
		break;
		case SE_ActionTick:
		{
			TVector facingDir;
			float turnAngleDeg;
			if (c.AI_GetFacingDirWorld(facingDir, &turnAngleDeg) && MAbs(turnAngleDeg) > 10.0)
				c.Rotate_TowardsFacing(facingDir, 200.0f, false, false);
		}
		break;
		}
		break;
	case ACTIONTYPE_UseCharacterGoto:
		switch (event)
		{
		break;
		break;
		case SE_ActionTick:
		{
			TVector facingDir;
			float turnAngleDeg;
			if (c.AI_GetFacingDirWorld(facingDir, &turnAngleDeg) && MAbs(turnAngleDeg) > 10.0)
			{
				if (turnAngleDeg > 0.0)
					c.AI_PressMovementLocal(TVector(1.0f, 0.0f, 0.0f), 0.5f, false);
				else
					c.AI_PressMovementLocal(TVector(-1.0f, 0.0f, 0.0f), 0.5f, false);
			}
			else if (c.AI_HintTasksComplete())
				c.AI_NotifyActionComplete();
		}
		break;
		}
		break;
	case ACTIONTYPE_UsePatrolNode:
		switch (event)
		{
		break;
		break;
		case SE_ActionTick:
		{
			TVector facingDir;
			float turnAngleDeg;
			if (c.AI_GetFacingDirWorld(facingDir, &turnAngleDeg) && MAbs(turnAngleDeg) > 10.0)
			{
				c.Rotate_TowardsFacing(facingDir, 200.0f, false, false);
				float turnMag = (float)(MAbs(turnAngleDeg) / 90.0);
				if (turnAngleDeg > 0.0)
					c.AI_PressMovementLocal(TVector(1.0f, 0.0f, 0.0f), MathMax(turnMag, 0.2f), false);
				else
					c.AI_PressMovementLocal(TVector(-1.0f, 0.0f, 0.0f), MathMax(turnMag, 0.2f), false);
			}
			else if (c.AI_HintTasksComplete())
				c.AI_NotifyActionComplete();
		}
		break;
		}
		break;
	case ACTIONTYPE_GotoCharacterGoto:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_MovementRigidity(10.0f);
			c.eAINavMode = SCRIPTNAV_Normal;
			break;
		case SE_ActionTick:
			if (c.IMS_CheckDisengage())
				return;
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), !c.AI_IsSuppressed(0.0f));
			break;
		case SE_ActionEnd:
			c.eAINavMode = SCRIPTNAV_Normal;
			break;
		}
		break;
	case ACTIONTYPE_GotoObject:
		switch (event)
		{
		break;
		case SE_ActionTick:
			if (c.IMS_CheckDisengage())
				return;
			c.stalkTarget = 0;
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), !c.AI_IsSuppressed(0.0f));
			break;
		}
		break;
	case ACTIONTYPE_UseObject:
		switch (event)
		{
		break;
		case SE_ActionStart:
		{
			TVector facingDir;
			float turnAngleDeg;
			if (c.AI_GetFacingDirWorld(facingDir, &turnAngleDeg) && MAbs(turnAngleDeg) > 10.0)
			{
				c.Rotate_TowardsFacing(facingDir, 800.0f, false, false);
				return;
			}
			c.PressButton(0x22);
		}
		break;
		}
		break;
	case ACTIONTYPE_PickupWeapon:
		switch (event)
		{
		break;
		case SE_ActionStart:
		{
			TVector facingDir;
			float turnAngleDeg;
			if (c.AI_GetFacingDirWorld(facingDir, &turnAngleDeg) && MAbs(turnAngleDeg) > 10.0)
			{
				c.Rotate_TowardsFacing(facingDir, 800.0f, false, false);
				return;
			}
		}
		break;
		case SE_ActionTick:
			c.PressButton(0x22);
			break;
		}
		break;
	case ACTIONTYPE_GotoPatrolNode:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_MovementRigidity(10.0f);
			c.eAINavMode = SCRIPTNAV_Normal;
			break;
		case SE_ActionTick:
			if (c.IMS_CheckDisengage())
				return;
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), !c.AI_IsSuppressed(0.0f));
			break;
		case SE_ActionEnd:
			c.eAINavMode = SCRIPTNAV_Normal;
			break;
		}
		break;
	case ACTIONTYPE_GotoInterestPoint:
		switch (event)
		{
		break;
		case SE_ActionTick:
			if (c.IMS_CheckDisengage())
				return;
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), !c.AI_IsSuppressed(0.0f));
			break;
		}
		break;
	case ACTIONTYPE_UseInterestPoint:
		switch (event)
		{
		break;
		case SE_ActionTick:
		{
			TVector facingDir;
			float turnAngleDeg;
			if (c.AI_GetFacingDirWorld(facingDir, &turnAngleDeg) && MAbs(turnAngleDeg) > 10.0)
			{
				if (turnAngleDeg > 0.0)
					c.AI_PressMovementLocal(TVector(1.0f, 0.0f, 0.0f), 0.5f, false);
				else
					c.AI_PressMovementLocal(TVector(-1.0f, 0.0f, 0.0f), 0.5f, false);
				return;
			}
			c.AI_NotifyActionComplete();
		}
		break;
		}
		break;
	case ACTIONTYPE_UseContainmentRegion:
		switch (event)
		{
		break;
		case SE_ActionStart:
		case SE_ActionTick:
		{
			bool bInIMS = IMS_IsUsingIMS(0);
			TVector facingDir;
			float turnAngleDeg;
			if (!bInIMS && c.AI_GetFacingDirWorld(facingDir, &turnAngleDeg) && MAbs(turnAngleDeg) > 10.0)
				c.Rotate_TowardsFacing(facingDir, 200.0f, false, false);
			else if (c.AI_HintTasksComplete())
				c.AI_NotifyActionComplete();
		}
		break;
		}
		break;
	case ACTIONTYPE_GotoContainmentRegion:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_MovementRigidity(10.0f);
			break;
		case SE_ActionTick:
			if (c.IMS_CheckDisengage())
				return;
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), false);
			break;
		}
		break;
	case ACTIONTYPE_UseHint:
		switch (event)
		{
		break;
		case SE_ActionTick:
		{
			TVector facingDir;
			float turnAngleDeg;
			if (c.AI_GetFacingDirWorld(facingDir, &turnAngleDeg) && MAbs(turnAngleDeg) > 10.0)
			{
				if (turnAngleDeg > 0.0)
					c.AI_PressMovementLocal(TVector::UNITX, 0.5f, false);
				else
					c.AI_PressMovementLocal(-TVector::UNITX, 0.5f, false);
				return;
			}
			c.AI_NotifyActionComplete();
		}
		break;
		}
		break;
	case ACTIONTYPE_AttackExposed:
		switch (event)
		{
		break;
		case SE_ActionTick:
			if (!c.AI_SafeToShoot())
			{
				TVector toTarget;
				c.AI_GetFacingToTarget(toTarget);
				if (!IMS_IsUsingIMS(0) && toTarget.IsNonZero())
				{
					if (MAbs(c.AI_GetAngleToFacing(toTarget)) > 15.0)
						c.Rotate_TowardsFacing(toTarget, 200.0f, false, false);
				}
				return;
			}
			c.stalkTarget = Brain.Get_TargetObject();
			if (c.Item_IsRangedInHand())
				c.Ranged_UpdateAIInput(Brain);
			else
				c.Idle_UpdateAIInput(Brain, 1.0f);
			break;
		}
		break;
	case ACTIONTYPE_ArmWeapon:
		switch (event)
		{
		break;
		case SE_ActionStart:
			c.Item_SwitchEquipTypeImmediate(c.IV.Pistol_ID);
			c.Item_SwitchEquipTypeImmediate(c.IV.Shotgun_ID);
			break;
		case SE_ActionTick:
			if (c.Weapon_HasRangedComponent())
				c.AI_NotifyActionComplete();
			break;
		}
		break;
	case ACTIONTYPE_LoadWeapon:
		switch (event)
		{
		break;
		case SE_ActionTick:
			c.PressButton(0x3f);
			if (c.Weapon_HasAmmo())
				c.AI_NotifyActionComplete();
			break;
		}
		break;
	case ACTIONTYPE_DodgeStrafe:
		switch (event)
		{
		break;
		case SE_ActionTick:
			c.stalkTarget = Brain.Get_TargetObject();
			if (c.Item_IsRangedInHand())
				c.Ranged_UpdateAIInput(Brain);
			else
				c.Idle_UpdateAIInput(Brain, 1.0f);
			break;
		}
		break;
	case ACTIONTYPE_EvadeBackpedal:
		switch (event)
		{
		break;
		case SE_ActionTick:
			c.stalkTarget = Brain.Get_TargetObject();
			if (c.Item_IsRangedInHand())
				c.Ranged_UpdateAIInput(Brain);
			else
				c.Idle_UpdateAIInput(Brain, 1.0f);
			break;
		}
		break;
	case ACTIONTYPE_GotoEnemyVisiblePosition:
		switch (event)
		{
		break;
		case SE_ActionTick:
			c.stalkTarget = Brain.Get_TargetObject();
			if (c.Item_IsRangedInHand())
				c.Ranged_UpdateAIInput(Brain);
			else
				c.Idle_UpdateAIInput(Brain, 1.0f);
			break;
		}
		break;
	case ACTIONTYPE_RushPosition:
		switch (event)
		{
		break;
		case SE_ActionTick:
			c.stalkTarget = 0;
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), false);
			break;
		}
		break;
	default:
		parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted);
		break;
	}
}






































































































// Carries out a script command that the engine, the game or a level sends by name: use and pick up items,
// weapon and ammo upgrades, equipping, dialogue trees, hit effects, perfect dodges and weapons bouncing off
// walls. The commands that ask a question ("Is...") answer yes by setting the script override. Returns false
// for an unknown command or a wall hit outside the stalk state.
bool char_script_Human::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x10adfd80
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (ScriptName == TIDStringLiteral("PickupWorldItem"))
	{
		int* gamemessage = (int*)__pOptionalData;
		c.IV.ForceGrab = true;
		c.IV.Grab_ObjectID = *gamemessage;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("IMS_EquipEvent"))
	{
		int iIMS_Equip_PickupID = c.IMS_GetEquipEventPickupID();
		if (c.IV.Current_PickupID != iIMS_Equip_PickupID)
			c.Item_SwitchEquipTypeImmediate(iIMS_Equip_PickupID);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("GUI_EquipEvent"))
	{
		TSlongMessage* gamemessage = (TSlongMessage*)__pOptionalData;
		if (c.IV.Current_PickupID != gamemessage->m_Value)
			c.IV.GUI_Equip_PickupID = gamemessage->m_Value;
		else
			gamemessage->m_Value = -1;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("GUI_Use_PillBottle"))
	{
		c.SoundPlay(c.sfxUseHealth, 1.0f);
		c.Health_RestorePercent_UpToMax(20.0f);
		TUsePickupMessage* gamemessage = (TUsePickupMessage*)__pOptionalData;
		gamemessage->m_bSuccessful = true;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("GUI_Use_SutureKit"))
	{
		c.SoundPlay(c.sfxUseHealth, 1.0f);
		c.Health_RestorePercent_UpToMax(100.0f);
		TUsePickupMessage* gamemessage = (TUsePickupMessage*)__pOptionalData;
		gamemessage->m_bSuccessful = true;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("GUI_PreEnterDialogueTree"))
	{
		c.AI_ClearCurrentTransList();
		c.Blend(c.sIdle, 0, 10, false);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("GUI_EnterDialogueTree"))
	{
		c.Item_UnequipSelected(false);
		c.SwitchState(0, false);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("GUI_ExitDialogueTree"))
	{
		c.Item_EquipSelected(false);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Use_HealthDrink"))
	{
		TUsePickupMessage* gamemessage = (TUsePickupMessage*)__pOptionalData;
		if (c.Health_GetMax() == c.Health_GetPoints())
			gamemessage->m_bSuccessful = false;
		else
		{
			c.SoundPlay(c.sfxUseHealth, 1.0f);
			if (c.GetCurrentDifficulty() == 1)
				c.Health_RestorePoints(25.0f);
			else
				c.Health_RestorePoints(50.0f);
			gamemessage->m_bSuccessful = true;
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Use_FirstAidKit"))
	{
		TUsePickupMessage* gamemessage = (TUsePickupMessage*)__pOptionalData;
		if (c.Health_GetMax() == c.Health_GetPoints())
			gamemessage->m_bSuccessful = false;
		else
		{
			c.SoundPlay(c.sfxUseHealth, 1.0f);
			if (c.GetCurrentDifficulty() == 1)
				c.Health_RestorePoints(50.0f);
			else
				c.Health_RestorePoints(100.0f);
			gamemessage->m_bSuccessful = true;
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Use_Serum"))
	{
		c.Hud_IncreaseMaxHealth();
		c.SoundPlay(c.sfxUseSerum, 1.0f);
		if (c.GetCurrentDifficulty() == 1)
			c.Health_InitialSetup(50.0f, 50.0f);
		else
			c.Health_InitialSetup(100.0f, 100.0f);
		TUsePickupMessage* gamemessage = (TUsePickupMessage*)__pOptionalData;
		gamemessage->m_bSuccessful = true;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Serum_Achievements"))
	{
		TGrabPickupMessage* gamemessage = (TGrabPickupMessage*)__pOptionalData;
		if (!gamemessage->m_bTestOnly)
		{
			c.SetAchievement(31);
			c.IncreaseMaxHealthPickedUp();
		}
		gamemessage->m_bSuccessful = true;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Picture_Achievements"))
	{
		TGrabPickupMessage* gamemessage = (TGrabPickupMessage*)__pOptionalData;
		if (!gamemessage->m_bTestOnly)
			c.IncreasePicturePickups();
		gamemessage->m_bSuccessful = true;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Pickup_CeremonialDagger"))
	{
		TGrabPickupMessage* gamemessage = (TGrabPickupMessage*)__pOptionalData;
		c.Weapon_Upgrade("largeknife", "ceremonialdagger");
		gamemessage->m_bSuccessful = true;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Pickup_Crowbar"))
	{
		TGrabPickupMessage* gamemessage = (TGrabPickupMessage*)__pOptionalData;
		c.Weapon_Upgrade("pipe", "crowbar");
		gamemessage->m_bSuccessful = true;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Pickup_RomanPolanskiAxe"))
	{
		TGrabPickupMessage* gamemessage = (TGrabPickupMessage*)__pOptionalData;
		c.Weapon_Upgrade("axe", "pulaskiaxe");
		gamemessage->m_bSuccessful = true;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Pickup_Pistol"))
	{
		TGrabPickupMessage* gamemessage = (TGrabPickupMessage*)__pOptionalData;
		if (gamemessage->m_bTestOnly)
		{
			gamemessage->m_bSuccessful = true;
			gamemessage->m_bDelete = false;
		}
		else
		{
			if (c.GetCurrentDifficulty() == 1)
				c.Weapon_UpgradeClipSize("pistol", 5);
			int maxClipAmmo;
			int maxUnloadedAmmo;
			c.Weapon_GetMaxAmmo("pistol", maxClipAmmo, maxUnloadedAmmo);
			while (c.Inventory_Contains("ammo_pistol"))
			{
				c.Inventory_Delete("ammo_pistol");
				c.Weapon_AddAmmo(maxClipAmmo, "pistol");
			}
			gamemessage->m_bSuccessful = true;
			gamemessage->m_bDelete = false;
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Pickup_Pistol_Ammo"))
	{
		TGrabPickupMessage* gamemessage = (TGrabPickupMessage*)__pOptionalData;
		if (!c.Inventory_Contains("pistol"))
		{
			gamemessage->m_bSuccessful = true;
			gamemessage->m_bDelete = false;
		}
		else
		{
			int maxClipAmmo;
			int maxUnloadedAmmo;
			c.Weapon_GetMaxAmmo("pistol", maxClipAmmo, maxUnloadedAmmo);
			if (gamemessage->m_bTestOnly)
			{
				int clipAmmo;
				int unloadedAmmo;
				c.Weapon_GetCurrentAmmo("pistol", clipAmmo, unloadedAmmo);
				if (unloadedAmmo >= maxUnloadedAmmo)
					gamemessage->m_bSuccessful = false;
				else
					gamemessage->m_bSuccessful = true;
			}
			else
			{
				c.Weapon_AddAmmo(maxClipAmmo, "pistol");
				gamemessage->m_bSuccessful = true;
				gamemessage->m_bDelete = true;
			}
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Pickup_Pistol_Upgrade"))
	{
		TGrabPickupMessage* gamemessage = (TGrabPickupMessage*)__pOptionalData;
		if (gamemessage->m_bTestOnly)
			gamemessage->m_bSuccessful = true;
		else
		{
			c.Weapon_Upgrade("pistol", "upgrade_pistol");
			if (c.GetCurrentDifficulty() == 1)
				c.Weapon_UpgradeClipSize("pistol", 7);
			else
				c.Weapon_UpgradeClipSize("pistol", 12);
			gamemessage->m_bSuccessful = true;
			gamemessage->m_bDelete = false;
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Pickup_Shotgun"))
	{
		TGrabPickupMessage* gamemessage = (TGrabPickupMessage*)__pOptionalData;
		if (gamemessage->m_bTestOnly)
		{
			gamemessage->m_bSuccessful = true;
			gamemessage->m_bDelete = false;
		}
		else
		{
			if (c.GetCurrentDifficulty() == 1)
				c.Weapon_UpgradeClipSize("shotgun", 3);
			int maxClipAmmo;
			int maxUnloadedAmmo;
			c.Weapon_GetMaxAmmo("shotgun", maxClipAmmo, maxUnloadedAmmo);
			while (c.Inventory_Contains("ammo_shotgun"))
			{
				c.Inventory_Delete("ammo_shotgun");
				c.Weapon_AddAmmo(maxClipAmmo, "shotgun");
			}
			gamemessage->m_bSuccessful = true;
			gamemessage->m_bDelete = false;
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Pickup_Shotgun_Ammo"))
	{
		TGrabPickupMessage* gamemessage = (TGrabPickupMessage*)__pOptionalData;
		if (!c.Inventory_Contains("shotgun"))
		{
			gamemessage->m_bSuccessful = true;
			gamemessage->m_bDelete = false;
		}
		else
		{
			int maxClipAmmo;
			int maxUnloadedAmmo;
			c.Weapon_GetMaxAmmo("shotgun", maxClipAmmo, maxUnloadedAmmo);
			if (gamemessage->m_bTestOnly)
			{
				int clipAmmo;
				int unloadedAmmo;
				c.Weapon_GetCurrentAmmo("shotgun", clipAmmo, unloadedAmmo);
				if (unloadedAmmo >= maxUnloadedAmmo)
					gamemessage->m_bSuccessful = false;
				else
					gamemessage->m_bSuccessful = true;
			}
			else
			{
				c.Weapon_AddAmmo(maxClipAmmo, "shotgun");
				gamemessage->m_bSuccessful = true;
				gamemessage->m_bDelete = true;
			}
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Pickup_Shotgun_Upgrade"))
	{
		TGrabPickupMessage* gamemessage = (TGrabPickupMessage*)__pOptionalData;
		if (gamemessage->m_bTestOnly)
			gamemessage->m_bSuccessful = true;
		else
		{
			c.Weapon_Upgrade("shotgun", "upgrade_shotgun");
			if (c.GetCurrentDifficulty() == 1)
				c.Weapon_UpgradeClipSize("shotgun", 4);
			else
				c.Weapon_UpgradeClipSize("shotgun", 5);
			gamemessage->m_bSuccessful = true;
			gamemessage->m_bDelete = false;
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Pickup_Rifle"))
	{
		TGrabPickupMessage* gamemessage = (TGrabPickupMessage*)__pOptionalData;
		if (gamemessage->m_bTestOnly)
		{
			gamemessage->m_bSuccessful = true;
			gamemessage->m_bDelete = false;
		}
		else if (gamemessage->m_bTestOnly) // Original duplicate check
		{
			gamemessage->m_bSuccessful = true;
			gamemessage->m_bDelete = false;
		}
		else
		{
			if (c.GetCurrentDifficulty() == 1)
				c.Weapon_UpgradeClipSize("rifle", 4);
			int maxClipAmmo;
			int maxUnloadedAmmo;
			c.Weapon_GetMaxAmmo("rifle", maxClipAmmo, maxUnloadedAmmo);
			while (c.Inventory_Contains("ammo_rifle"))
			{
				c.Inventory_Delete("ammo_rifle");
				c.Weapon_AddAmmo(maxClipAmmo, "rifle");
			}
			gamemessage->m_bSuccessful = true;
			gamemessage->m_bDelete = false;
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Pickup_Rifle_Ammo"))
	{
		TGrabPickupMessage* gamemessage = (TGrabPickupMessage*)__pOptionalData;
		if (!c.Inventory_Contains("rifle"))
		{
			gamemessage->m_bSuccessful = true;
			gamemessage->m_bDelete = false;
		}
		else
		{
			int maxClipAmmo;
			int maxUnloadedAmmo;
			c.Weapon_GetMaxAmmo("rifle", maxClipAmmo, maxUnloadedAmmo);
			if (gamemessage->m_bTestOnly)
			{
				int clipAmmo;
				int unloadedAmmo;
				c.Weapon_GetCurrentAmmo("rifle", clipAmmo, unloadedAmmo);
				if (unloadedAmmo >= maxUnloadedAmmo)
					gamemessage->m_bSuccessful = false;
				else
					gamemessage->m_bSuccessful = true;
			}
			else
			{
				c.Weapon_AddAmmo(maxClipAmmo, "rifle");
				gamemessage->m_bSuccessful = true;
				gamemessage->m_bDelete = true;
			}
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Pickup_Rifle_Upgrade"))
	{
		TGrabPickupMessage* gamemessage = (TGrabPickupMessage*)__pOptionalData;
		if (gamemessage->m_bTestOnly)
			gamemessage->m_bSuccessful = true;
		else
		{
			if (!c.Inventory_Contains("rifle"))
				c.Inventory_Load("rifle");
			c.Weapon_Upgrade("rifle", "upgrade_rifle");
			if (c.GetCurrentDifficulty() == 1)
				c.Weapon_UpgradeClipSize("rifle", 6);
			else
				c.Weapon_UpgradeClipSize("rifle", 7);
			gamemessage->m_bSuccessful = true;
			gamemessage->m_bDelete = false;
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("RecordPlayerUse"))
	{
		if (c.gbCommand_WasOn(34, 0, 0, 2))
			c.IMS_ScriptOverride(true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("StruggleDoorSuccess"))
	{
		if (c.bIMS_StruggleDoor_Success)
			c.IMS_ScriptOverride(true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("StruggleDoorFailure"))
	{
		if (!c.bIMS_StruggleDoor_Success)
			c.IMS_ScriptOverride(true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("OnHit_ScreenShake"))
	{
		if (c.IsSqCat(_sqcat_lightAttack, -1) || c.IsSqCat(_sqcat_dodgeAttack, -1))
		{
			c.FX_ScreenShake_directional(0.2f, 4.0f, 8.0f, 0.2f, c.grCharFacingDir(0), TVector(1.0f, 1.0f, 1.0f));
			c.PlayRumble("FallLite", 0.125f, 0.0f, 0.0f, false, 60.0f);
		}
		else if (c.IsSqCat(_sqcat_heavyAttack, -1))
		{
			c.FX_ScreenShake(0, 0.3f, 6.0f, 10.0f, 0.2f);
			c.PlayRumble("FallHeavy", 0.175f, 0.0f, 0.0f, false, 60.0f);
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("OnAxeHit_ScreenShake"))
	{
		if (c.IsSqCat(_sqcat_lightAttack, -1) || c.IsSqCat(_sqcat_dodgeAttack, -1))
		{
			c.FX_ScreenShake_directional(0.2f, 4.0f, 8.0f, 0.2f, c.grCharFacingDir(0), TVector(1.0f, 1.0f, 1.0f));
			c.PlayRumble("FallLite", 0.15f, 0.0f, 0.0f, false, 60.0f);
		}
		else if (c.IsSqCat(_sqcat_heavyAttack, -1))
		{
			c.FX_ScreenShake(0, 0.3f, 5.0f, 10.0f, 0.2f);
			c.PlayRumble("FallHeavy", 0.2f, 0.0f, 0.0f, false, 60.0f);
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("OnHit_TimeFreeze"))
	{
		if (c.IsSqCat(_sqcat_lightAttack, -1))
			c.SetGameSpeed(0.5f, 1, 2, 1);
		else if (c.IsSqCat(_sqcat_heavyAttack, -1))
			c.SetGameSpeed(0.5f, 3, 3, 3);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("IsNotHoldingKnife"))
	{
		if (!c.Item_IsWeaponInHand(2, -1))
			c.IMS_ScriptOverride(true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("IsCharacterShoving"))
	{
		if (c.bIMS_DoorShoveOpen)
			c.IMS_ScriptOverride(true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("IsCharacterHumanFemale"))
	{
		if (c.GetCharacterClass(0) == CHARCLASS_Elle || c.GetCharacterClass(0) == CHARCLASS_Mayor || c.GetCharacterClass(0) == CHARCLASS_Judge || c.GetCharacterClass(0) == CHARCLASS_Lillian)
			c.IMS_ScriptOverride(true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("IsCharacterElle"))
	{
		if (c.GetCharacterClass(0) == CHARCLASS_Elle)
			c.IMS_ScriptOverride(true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("IsCharacterWheeler"))
	{
		if (c.GetCharacterClass(0) == CHARCLASS_Sheriff)
			c.IMS_ScriptOverride(true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PerfectDefense"))
	{
		c.Melee_ValidatePerfectDefense(0, 0, 0, 0, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PerfectDodge_F"))
	{
		c.Melee_ValidatePerfectDefense(1, 0, 0, 0, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PerfectDodge_B"))
	{
		c.Melee_ValidatePerfectDefense(2, 0, 0, 0, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PerfectDodge_L"))
	{
		c.Melee_ValidatePerfectDefense(3, 0, 0, 0, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PerfectDodge_R"))
	{
		c.Melee_ValidatePerfectDefense(4, 0, 0, 0, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PerfectDodge_FB"))
	{
		c.Melee_ValidatePerfectDefense(1, 2, 0, 0, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PerfectDodge_FL"))
	{
		c.Melee_ValidatePerfectDefense(1, 3, 0, 0, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PerfectDodge_FR"))
	{
		c.Melee_ValidatePerfectDefense(1, 4, 0, 0, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PerfectDodge_BL"))
	{
		c.Melee_ValidatePerfectDefense(2, 3, 0, 0, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PerfectDodge_BR"))
	{
		c.Melee_ValidatePerfectDefense(2, 4, 0, 0, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PerfectDodge_LR"))
	{
		c.Melee_ValidatePerfectDefense(3, 4, 0, 0, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PerfectDodge_FBL"))
	{
		c.Melee_ValidatePerfectDefense(1, 2, 3, 0, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PerfectDodge_FBR"))
	{
		c.Melee_ValidatePerfectDefense(1, 2, 4, 0, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PerfectDodge_FLR"))
	{
		c.Melee_ValidatePerfectDefense(1, 3, 4, 0, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PerfectDodge_BLR"))
	{
		c.Melee_ValidatePerfectDefense(2, 3, 4, 0, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PerfectDodge_FBLR"))
	{
		c.Melee_ValidatePerfectDefense(1, 2, 3, 4, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PerfectDodge_BLR_NoStalk"))
	{
		c.Melee_ValidatePerfectDefense(2, 3, 4, 0, false);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("ValidateEnvironmentalAttack"))
	{
		if (!(c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8))
			return false;
		TWallRecoilMessage* gamemessage = (TWallRecoilMessage*)__pOptionalData;
		TVector vSurfaceNormal = gamemessage->m_Normal;
		if (bWallHitDisplayed)
		{
			TVector vFrom = gamemessage->m_ContactPoint;
			TVector vTo = vFrom + vSurfaceNormal * 10.0f;
			c.Melee_WallHitDebug_Set(vFrom, vTo);
		}
		const bool bNormalIsValid = (MAbs(vSurfaceNormal.y) < 0.15f);
		if (bNormalIsValid)
		{
			float rRecoilArea_Offset = 22.0f;
			float rRecoilArea_Radius = 625.0f;
			if (c.Item_IsWeaponInHand(2, -1))
			{
				rRecoilArea_Offset = 15.0f;
				rRecoilArea_Radius = 625.0f;
			}
			TVector vOffsetWorldPos = c.GetOffsetWorldPos(0.0f, 0.0f, rRecoilArea_Offset);
			TVector vContactOnGround(gamemessage->m_ContactPoint.x, vOffsetWorldPos.y, gamemessage->m_ContactPoint.z);
			TVector vDeltaVector = vOffsetWorldPos - vContactOnGround;
			const float rDistanceSquared = vDeltaVector.LengthHorizSquared();
			const bool bContactIsValid = (rDistanceSquared < rRecoilArea_Radius);
			if (bContactIsValid)
			{
				c.Nav_Reset();
				short sTargetSequence = 0;
				int iStartFrame = 3;
				if (c.Item_IsWeaponInHand(2, -1))
				{
					iStartFrame = 0;
					if (c.IsSqCat(_sqcat_rightAttack, -1))
						sTargetSequence = sq_idx_Knife_WallRecoil_L;
					else
						sTargetSequence = sq_idx_Knife_WallRecoil_R;
				}
				else if (c.Item_IsWeaponInHand(4, -1))
				{
					if (c.IsSqCat(_sqcat_rightAttack, -1))
						sTargetSequence = sq_idx_Pipe_WallRecoil_L;
					else
						sTargetSequence = sq_idx_Pipe_WallRecoil_R;
				}
				else if (c.Item_IsWeaponInHand(5, -1) || c.Item_IsWeaponInHand(7, -1))
				{
					if (c.IsSqCat(_sqcat_rightAttack, -1) && !c.IsCurSequence(sq_idx_Axe_Light_1))
						sTargetSequence = sq_idx_Axe_WallRecoil_L;
					else
						sTargetSequence = sq_idx_Axe_WallRecoil_R;
				}
				else
				{
					if (c.IsSqCat(_sqcat_rightAttack, -1))
						sTargetSequence = sq_idx_Saw_WallRecoil_L;
					else
						sTargetSequence = sq_idx_Saw_WallRecoil_R;
				}
				c.Tween(sTargetSequence, iStartFrame, 2, false);
				c.FX_SpawnTransient(c.fxWallImpactSpark, TIDStringLiteral("IDS_FX_WALL_IMPACT_SPARK"));
				c.FX_AttachBone(c.fxWallImpactSpark, TIDStringLiteral("bind_rightHandIndex3"), false, 0);
				c.FX_SendEvent(c.fxWallImpactSpark, PEM_TRIGGER);
			}
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("IsKnifeOrPistol"))
	{
		if (c.Item_IsWeaponInHand(2, -1) || c.Item_IsWeaponInHand(8, -1) || c.Item_IsWeaponInHand(11, -1))
			c.IMS_ScriptOverride(true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("IsPipeOrAxe"))
	{
		if (c.Item_IsWeaponInHand(4, -1) || c.Item_IsWeaponInHand(5, -1))
			c.IMS_ScriptOverride(true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("IsShotgunOrRifle"))
	{
		if (c.Item_IsWeaponInHand(9, -1) || c.Item_IsWeaponInHand(10, -1))
			c.IMS_ScriptOverride(true);
		return true;
	}
	else
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}






















































































































































































































































































































































// Lets the base class name the wound. The "defend" set here for an immune block never has any effect.
void char_script_Human::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10ae4cc0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.bImmunityOn && c.IsSqCat(_sqcat_block, -1))
		damageType = TIDStringLiteral("defend");
	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
// Leaves out the wound of an "Order" hit while the target plays the heavy saw ender.
void char_script_Human::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10ae4d90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (damageType != TIDStringLiteral("Undetermined"))
	{
		if (!bHandled && damageType == TIDStringLiteral("Order"))
		{
			if (c.Target_CurSequence_IsSeqIndex(sq_idx_Saw_HeavyEnder_GA, 0))
				bHandled = true;
		}
	}
	if (!bHandled)
		parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
// Passes the tick on to the base class unchanged.
void char_script_Human::TickStateManager(float elapsed) // FUNCTION: SHH 0x10ae4f80
{ SCRIPT_CHARACTER_CONTEXT(char_script_Human); parent::TickStateManager(elapsed); }





// Updates the variables of the human script every tick: turn speeds of a player (faster with a locked camera),
// smog reaction, inventory, unlimited ammo while the player holds the laser, attack and dodge input, defense
// timers and running time. For an AI it also updates the pause between attacks.
void char_script_Human::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10ae4fb0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	parent::UpdateVariables(elapsed);
	bool bPlayerControlled = c.Player_Controlled();
	if (bPlayerControlled)
	{
		if (c.IsCameraLocked() || c.IsLDCamera())
		{
			c.Idle_TurnSpeed_Min = 100.0f;
			c.Idle_TurnSpeed_Max = 700.0f;
			c.Walk_TurnSpeed_Min = 100.0f;
			c.Walk_TurnSpeed_Max = 600.0f;
			c.Run_TurnSpeed_Min = 100.0f;
			c.Run_TurnSpeed_Max = 1000.0f;
		}
		else
		{
			c.Idle_TurnSpeed_Min = 0.0f;
			c.Idle_TurnSpeed_Max = 140.0f;
			c.Walk_TurnSpeed_Min = 0.0f;
			c.Walk_TurnSpeed_Max = 140.0f;
			c.Run_TurnSpeed_Min = 0.0f;
			c.Run_TurnSpeed_Max = 140.0f;
		}
	}
	UpdateSmokeReaction();
	c.IV.Current_PickupID = c.Inventory_GetPickupID(0);
	c.IV.UpdateAvailabilties();
	if (c.IV.InventoryTimer > 10)
		c.IV.InventoryTimer--;
	else if (c.IV.InventoryTimer > 0)
		c.IV.InventoryTimer = 0;
	if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
	{
		if (c.IsSqCat(_sqcat_laserHeld, -1))
			c.SetUnlimitedAmmo(true);
		else
			c.SetUnlimitedAmmo(false);
	}
	c.Melee_StoreInput();
	if (c.tBlockTappedRecently > 0)
		c.tBlockTappedRecently--;
	if (c.tDefenseDelayTimer > 0)
		c.tDefenseDelayTimer--;
	else if (c.tDefenseDelayTimer != 0)
		c.tDefenseDelayTimer = 0;
	if (c.bInPerfectDefense)
		c.CurSequence_SetCategory(_sqcat_perfectDefense, true, -1);
	else
		c.CurSequence_SetCategory(_sqcat_perfectDefense, false, -1);
	if (c.nav_State == RUNNING)
	{
		if (c.tRunningTimer < 920)
			c.tRunningTimer++;
		else
			c.tRunningTimer = 920;
	}
	else if (c.tRunningTimer > 0)
		c.tRunningTimer--;
	else
		c.tRunningTimer = 0;
	c.unk12C4++;
	if (!bPlayerControlled)
		c.Melee_UpdateAttackDelay();
}






















































// Passes the first script tick on to the base class unchanged.
void char_script_Human::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10ae5320
{ SCRIPT_CHARACTER_CONTEXT(char_script_Human); parent::ExecuteFirstScriptTick(elapsed); }






// Updates what depends on the situation while the human is alive: interactions, item controls, the switch to
// the interaction state, the aim layer of melee attacks, the category for the weapon in hand, the footstep
// noise that the AI can hear, and the slow healing of Elle and Wheeler. The head tracking never runs. For a
// dead human it only turns off the saw's engine effect and sound.
void char_script_Human::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x10ae5350
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	parent::ExecuteConditionalScripts(elapsed);
	float rGameTime = TGO::GetTotalElapsedGameTime(); // original dead store kept by /Od
	if (c.Health_GetPoints() > 0.0f)
	{
		c.Interact_DetectActionDoubleTap();
		c.Interact_ProcessAction();
		c.Item_ProcessControls();
		if (c.HV.Enabled)
		{
			const bool bPauseTracking = c.IsCurSequence(c.sIdle_Look)
				|| c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0)
				|| (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 9)
				|| (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 10);
			if (bPauseTracking && c.HV.Tracking)
				c.HV.Tracking = false;
			else if (!c.HV.Tracking && !bPauseTracking && !c.SlotIsTweening(0))
				c.HV.Tracking = true;
			if (c.HV.Tracking)
				c.Head_UpdateTracking();
		}
		if ((!c.GetCurrentState() || c.GetCurrentState()->GetScore() != 10) && c.IMS_IsUsingIMS(0))
			c.SwitchState(10, false);
		if (!c.GetCurrentState() || c.GetCurrentState()->GetScore() != 8)
		{
			if (c.IsSqCat(_sqcat_attack, -1) && !c.IsSqCat(TBitField<96>(_sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_dodge, _sqcat_counter, _sqcat_groundAttack), -1))
				c.BlendLayer(sq_idx_Melee_AimBlend, 7, 0, 10, 10, false);
			else if (c.IsLayeredSequencePlaying(7, true, sq_idx_Melee_AimBlend))
				c.StopLayeredSequence(7, 15);
		}
		if (!c.Item_IsAnythingInHand())
		{
			c.CurSequence_SetCategory(_sqcat_knifeHeld, false, -1);
			c.CurSequence_SetCategory(_sqcat_pipeHeld, false, -1);
			c.CurSequence_SetCategory(_sqcat_axeHeld, false, -1);
			c.CurSequence_SetCategory(_sqcat_sawHeld, false, -1);
			c.CurSequence_SetCategory(_sqcat_pistolHeld, false, -1);
			c.CurSequence_SetCategory(_sqcat_shotgunHeld, false, -1);
			c.CurSequence_SetCategory(_sqcat_rifleHeld, false, -1);
			c.CurSequence_SetCategory(_sqcat_laserHeld, false, -1);
		}
		else if (c.Item_IsWeaponInHand(2, -1))
			c.CurSequence_SetCategory(_sqcat_knifeHeld, true, -1);
		else if (c.Item_IsWeaponInHand(4, -1))
			c.CurSequence_SetCategory(_sqcat_pipeHeld, true, -1);
		else if (c.Item_IsWeaponInHand(5, -1) || c.Item_IsWeaponInHand(7, -1))
			c.CurSequence_SetCategory(_sqcat_axeHeld, true, -1);
		else if (c.Item_IsWeaponInHand(6, -1))
			c.CurSequence_SetCategory(_sqcat_sawHeld, true, -1);
		else if (c.Item_IsWeaponInHand(8, -1))
			c.CurSequence_SetCategory(_sqcat_pistolHeld, true, -1);
		else if (c.Item_IsWeaponInHand(9, -1))
			c.CurSequence_SetCategory(_sqcat_shotgunHeld, true, -1);
		else if (c.Item_IsWeaponInHand(10, -1))
			c.CurSequence_SetCategory(_sqcat_rifleHeld, true, -1);
		else if (c.Item_IsWeaponInHand(11, -1))
			c.CurSequence_SetCategory(_sqcat_laserHeld, true, -1);
		if (c.IsCurSequence(c.sOmni_NavF) || c.IsCurSequence(c.sOmni_NavB)
			|| c.IsCurSequence(c.sOmni_NavF_Hurt) || c.IsCurSequence(c.sOmni_NavB_Hurt)
			|| (c.IsCurSequence(c.sOmni_Wade) && !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min))
			|| c.IsCurSequence(c.sTurnL_Precision) || c.IsCurSequence(c.sTurnR_Precision)
			|| c.IsCurSequence(c.sTurnL_Stalk) || c.IsCurSequence(c.sTurnR_Stalk)
			|| c.IsCurSequence(c.sTurnL_Hurt) || c.IsCurSequence(c.sTurnR_Hurt)
			|| c.IsCurSequence(c.sTurnL_Wade) || c.IsCurSequence(c.sTurnR_Wade)
			|| c.IsCurSequence(c.sTurnL) || c.IsCurSequence(c.sTurnR))
		{
			int iSound = 4;
			if (c.nav_State == RUNNING)
				iSound = 8;
			c.AI_NotifySound(iSound, 1.0f, false, 0, 0, false);
			c.rLastAIFootstepTrigger = TGO::GetTotalElapsedGameTime();
		}
		if (c.tCoughTimer > 0)
			c.tCoughTimer--;
		else
			c.tCoughTimer = 0;
		if (c.IsSqCat(TBitField<96>(_sqcat_reaction, _sqcat_grabreact), 0))
		{
			if (c.IsLayeredSequencePlaying(1, true, -1))
				c.StopLayeredSequence(1, 3);
			if (c.IsLayeredSequencePlaying(7, true, -1))
				c.StopLayeredSequence(7, 3);
		}
		if (c.IsCharacterType(1, -1))
			c.Ally_RegenerateHealth();
	}
	else if (c.Item_IsWeaponInHand(6, -1))
	{
		c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER);
		c.SoundStop(c.sfxSawIdleLoop);
	}
}
































































// Does nothing: humans keep their collision bounds as they are.
void char_script_Human::Bounds_Update() // FUNCTION: SHH 0x10ae5d00
{ SCRIPT_CHARACTER_CONTEXT(char_script_Human); }











































































// Turns the head with the camera stick (player) or the movement input (AI), or to a stalk target within about
// 79 degrees of straight ahead while the camera stick is at rest. While walking, running or stalking, it turns
// at most half as far to the side. Never runs, because nothing sets HV.Enabled; only Alex's head could move.
void char_script_Human::Head_UpdateTracking() // FUNCTION: SHH 0x10ae5d20
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	bool bPlayerControlled = c.Player_Controlled();
	float rNewX = bPlayerControlled ? c.replicatedControls.ctrlCameraX : c.replicatedControls.ctrlX;
	float rNewZ = bPlayerControlled ? MClamp(c.replicatedControls.ctrlCameraY, -0.5f, 1.0f) : 0.0f;
	if (c.stalkTarget != 0 && c.replicatedControls.ctrlCameraSpeed == 0.0f)
	{
		float rTargetAngle = c.Target_Angle(c.stalkTarget);
		if (MAbs(rTargetAngle) <= 78.75f)
			rNewX = MClamp(rTargetAngle / 45.0f, -1.0f, 1.0f);
		rNewZ = MAbs(rNewX) * -0.25f;
	}
	if ((c.GetCurrentState() && c.GetCurrentState()->GetScore() == 1) || (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8))
		rNewX = MClamp(rNewX, -0.5f, 0.5f);
	if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6)
		rNewZ = 0.5f;
	c.HV.Update(rNewX, rNewZ, c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6);
	c.HeadTrackingAdditionalRotation(c.HV.LastX, c.HV.LastZ, 0.5f);
	c.bHeadTracking = c.HV.LastX != 0.0f || c.HV.LastZ != 0.0f;
}














// Starts the coughing reaction when smog clouds have hit the human often enough (a count of 8). Below that, the
// count goes down by one every 60 ticks. Does nothing during another reaction.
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











// Returns true if the human should move as if hurt: below 25 percent health or inside a fire bound, but not
// during a dialogue or while fighting (an attack, reaction, grab, block or counter).
bool char_script_Human::Nav_HurtStateNeeded() // FUNCTION: SHH 0x10ae6390
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.Dialogue_IsActive())
		return false;
	return (c.Health_GetPercentage() < 25.0 || c.IsInInfoBound(3, 0, 0, 0)) && !c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0);
}






// Returns true if the human is free to dodge: not busy with the inventory, coughing, fighting or waiting after
// the last defense.
bool char_script_Human::Nav_DefenseValid() // FUNCTION: SHH 0x10ae6460
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	return !c.IV.IsBusy() && c.tCoughTimer.time == 0.0f && !c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0) && c.tDefenseDelayTimer <= 0;
}


// Lets the player steer Alex with the left stick during a dodge roll, at 75 degrees per second. The input is
// turned to suit the direction of the roll. A stick held roughly along the roll changes nothing, and neither
// does one held to the opposite side of a roll to the left, right or back.
void char_script_Human::Nav_DodgeRollControl() // FUNCTION: SHH 0x10ae6540
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && c.AI_GetCharClass() == 1 && !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min))
	{
		const bool bUseRightStick = false;
		const float rRotSpeed = 75.0f;
		const bool bStickIsNeutral = bUseRightStick ? (c.replicatedControls.ctrlCameraSpeed <= 0.1f) : (c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min);
		const float rCtrlAngle = bUseRightStick ? c.replicatedControls.ctrlCameraAngle : c.replicatedControls.ctrlAngle;
		const float rCtrlX = bUseRightStick ? c.replicatedControls.ctrlCameraX : c.replicatedControls.ctrlX;
		const float rCtrlZ = bUseRightStick ? c.replicatedControls.ctrlCameraY : c.replicatedControls.ctrlZ;
		TVector vDodgeControlDir = c.grCtrlFacingDir_CamRel(rCtrlX, rCtrlZ);
		bool bValidControl = !bStickIsNeutral;
		if (c.IsSqCat(_sqcat_upAttack, -1))
		{
			bValidControl &= (MAbs(rCtrlAngle) > 25.0);
		}
		else if (c.IsSqCat(_sqcat_rightAttack, -1))
		{
			bValidControl &= ((rCtrlAngle >= 0.0 && rCtrlAngle < 65.0) || rCtrlAngle > 115.0);
			vDodgeControlDir.RotateAroundVector(TVector(0.0f, 1.0f, 0.0f), -1.5707964f);
		}
		else if (c.IsSqCat(_sqcat_leftAttack, -1))
		{
			bValidControl &= ((rCtrlAngle < 0.0 && rCtrlAngle > -65.0) || rCtrlAngle < -115.0);
			vDodgeControlDir.RotateAroundVector(TVector(0.0f, 1.0f, 0.0f), 1.5707964f);
		}
		else
		{
			bValidControl &= (MAbs(rCtrlAngle) > 90.0 && MAbs(rCtrlAngle) < 155.0);
			vDodgeControlDir.RotateAroundVector(TVector(0.0f, 1.0f, 0.0f), ((rCtrlAngle > 0.0) ? -180.0f : 180.0f) * 0.017453292f);
		}
		if (bValidControl)
		{
			c.SetIntendedFacingDir(vDodgeControlDir);
			c.Rotate_TowardsFacing(c.IntendedFacingDir(), rRotSpeed, false, false);
			if (bFacingDisplayed)
			{
				TVector vFrom; vFrom = c.GetCharacterPosition(-1);
				vFrom.y += 5.0;
				TVector vTo; vTo = vFrom + (c.IntendedFacingDir() * 100.0f);
				c.ScriptDebug_Line(vFrom, vTo, 0.25f, TRGB(1.0f, 0.0f, 1.0f));
			}
		}
	}
}












// Restores 0.025 hit points per tick, up to full health, once 300 ticks have passed since this character's last
// reaction or grab. Runs only for the allies Elle and Wheeler.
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
















// Speeds up a ladder clip towards its middle and slows it down again to normal speed at its end. rBonusSpeedMax
// is the extra speed at the middle: 0.5 means one and a half times normal speed.
void char_script_Human::IMS_LadderSpeedScaler(const float rBonusSpeedMax) // FUNCTION: SHH 0x10ae6e50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int iHalfLength = (int)(c.Sequence_GetLength(0) * 0.5f);
	int iCurTick = c.Sequence_GetTick(0);
	if (iCurTick > iHalfLength)
		iCurTick = iHalfLength - (iCurTick - iHalfLength);
	float rProgress = (float)iCurTick / (float)iHalfLength;
	c.Anim_SetSpeed(rProgress * rBonusSpeedMax + 1.0, 0);
}














// Walks and turns the human to the start position of an interactive mesh by replacing the stick input, then
// starts using the mesh. Gives up on the exact position after 60 ticks (20 when running) and starts from where
// the human is. A dead human never starts.
void char_script_Human::IMS_HandleAttachAttempt() // FUNCTION: SHH 0x10ae6f00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	c.IMS_ClearPath();
	float rMaxAttachDist = c.bIMS_RunningWhileEngaged ? 25.0f : 10.0f;
	float rAngleThreshold = c.bIMS_RunningWhileEngaged ? 15.0f : 10.0f;
	int iTimeout = c.bIMS_RunningWhileEngaged ? 20 : 60;
	bool bAdjustAngle = MAbs(c.IMSControls.ctrlCameraAngle) > rAngleThreshold ? true : false;
	bool bMoving = MAbs(c.rHorizontalDistToIMS) > rMaxAttachDist ? true : false;
	bool bTimeout = c.tIMS_AttachmentTicks++ > iTimeout;
	if (!bMoving)
	{
		c.IMSControls.ctrlAngle = 0.0f;
		c.IMSControls.ctrlSpeed = 0.0f;
		c.IMSControls.ctrlX = 0.0f;
		c.IMSControls.ctrlZ = 0.0f;
	}
	else
		c.IMSControls.ctrlSpeed = MClamp(c.IMSControls.ctrlSpeed, 0.3f, 1.0f);
	if (!bAdjustAngle)
	{
		c.IMSControls.ctrlCameraAngle = 0.0f;
		c.IMSControls.ctrlCameraSpeed = 0.0f;
		c.IMSControls.ctrlCameraX = 0.0f;
		c.IMSControls.ctrlCameraY = 0.0f;
	}
	else
	{
		c.IMSControls.ctrlCameraSpeed = MClamp(c.IMSControls.ctrlCameraSpeed, 0.3f, 1.0f);
		if (c.IMSControls.ctrlCameraX > 0.0f)
			c.IMSControls.ctrlCameraX = MClamp(c.IMSControls.ctrlCameraX, 0.4f, 1.0f);
		else
			c.IMSControls.ctrlCameraX = MClamp(c.IMSControls.ctrlCameraX, -1.0f, -0.4f);
		if (c.IMSControls.ctrlCameraAngle > 0.0f)
			c.IMSControls.ctrlCameraAngle = MClamp(c.IMSControls.ctrlCameraAngle, 50.0f, 90.0f);
		else
			c.IMSControls.ctrlCameraAngle = MClamp(c.IMSControls.ctrlCameraAngle, -90.0f, -50.0f);
	}
	if (bTimeout || (!bAdjustAngle && !bMoving))
	{
		if (c.Health_GetPoints() > 0.0f)
		{
			c.IMS_Use(c.idIMS, 0);
			c.bIMS_AttemptingToAttach = false;
			c.tIMS_AttachmentTicks = 0;
		}
	}
	else
		c.replicatedControls = c.IMSControls;
}



































// Stores the melee input for this tick: attack buttons pressed in the last 10 ticks, the defense button in the
// last 15, and the direction of the stick. Buttons do not count while the combat wheel button is held, nor the
// defense button during an interaction.
void char_script_Human::Melee_StoreInput() // FUNCTION: SHH 0x10ae74d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	c.bLightAttack = c.gbCommand_WasOn(5, 10, 0, 2) && !(c.giCommand_On(10, 0) > 0);
	c.bHeavyAttack = c.gbCommand_WasOn(4, 10, 0, 2) && !(c.giCommand_On(10, 0) > 0);
	c.bFinisherAttack = c.bLightAttack && c.bHeavyAttack;
	c.bAnyAttack = c.bLightAttack || c.bHeavyAttack;
	c.bDefense = c.gbCommand_WasOn(6, 15, 0, 2) && !(c.giCommand_On(10, 0) > 0) && !c.bIMS_AttemptingToAttach && !c.IMS_IsUsingIMS(0);
	c.bStickUp = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f);
	c.bStickDown = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f);
	c.bStickLeft = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 90.0f);
	c.bStickRight = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f);
	c.bStickNeutral = !c.bStickUp && !c.bStickDown && !c.bStickLeft && !c.bStickRight;
	c.bDodgeBeingOffered = c.AI_IsDodgeActive();
}








// Makes an Order soldier with a pipe attack in short bursts: 10 ticks in which attacks are allowed, then a
// pause of 50 to 100 ticks. No attacks are allowed while the target attacks. Does nothing for other characters.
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









// Returns true if a melee attack may start: a weapon in hand, not busy, coughing or in a pause between attacks,
// and in the stalk state, or in the precision aiming state with a gun. The player's Alex cannot attack while an
// interaction is on offer.
bool char_script_Human::Melee_AttackValid() // FUNCTION: SHH 0x10ae7ab0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && c.AI_GetCharClass() == CHARCLASS_Alex && c.bReadyToUseIMS)
		return false;
	if (!c.Item_IsAnythingInHand() || c.IV.IsBusy() || c.tCoughTimer.time != 0.0f || !c.bMelee_OfferAttack)
		return false;
	bool bGunUser = c.GetCharacterClass(0) == CHARCLASS_Sheriff || c.GetCharacterClass(0) == CHARCLASS_Order || c.GetCharacterClass(0) == CHARCLASS_Alex ? true : false;
	bool bGunInHand = c.Item_IsWeaponInHand(11, -1) || c.Item_IsWeaponInHand(8, -1) || c.Item_IsWeaponInHand(9, -1) || c.Item_IsWeaponInHand(10, -1) ? true : false;
	bool bShooting = bGunUser && bGunInHand ? true : false;
	if (!bShooting ? !(c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8) : !(c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6))
		return false;
	return true;
}








// Returns true if a dodge may start: in the stalk state with a melee or temporary weapon in hand, not busy,
// coughing or still waiting after the last defense. An AI may dodge only while its target attacks.
bool char_script_Human::Melee_DefenseValid() // FUNCTION: SHH 0x10ae7d80
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	bool bTargetAttacking = c.Target_IsSqCat(_sqcat_attack, -1) && !c.Target_IsSqCat(TBitField<96>(_sqcat_dodge, _sqcat_block), -1) ? true : false;
	if (!c.Player_Controlled() && !bTargetAttacking)
		return false;
	if (!((c.Item_IsMeleeInHand() || c.Item_IsTempInHand()) && !c.IV.IsBusy() && c.tCoughTimer.time == 0.0f && c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8 && (!c.bDodgeBeingOffered || c.bAllowNormalDefense)) || c.tDefenseDelayTimer > 0)
		return false;
	return true;
}






// Returns true if a kind of melee move is unlocked for a weapon. Moves: 1 heavy, 2 combo, 3 stun, 4 finisher, 5
// defense, 6 perfect defense, 7 counterattack, 8 counter stun, 9 instant finisher. Only the player's Alex can
// have locked moves.
bool char_script_Human::Melee_IsMoveUnlocked(int iWeaponType, int iMove) // FUNCTION: SHH 0x10ae7f50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	bool bAlexPlayer = c.GetCharacterClass(0) == CHARCLASS_Alex && c.Player_Controlled() ? true : false;
	if (!bAlexPlayer)
		return true;
	switch (iWeaponType)
	{
	case 2:
		if (iMove == 1)
			return bKnife_Heavy;
		else if (iMove == 2)
			return bKnife_Combo;
		else if (iMove == 3)
			return bKnife_Stun;
		else if (iMove == 4)
			return bKnife_Finisher;
		else if (iMove == 5)
			return bKnife_Defense;
		else if (iMove == 6)
			return bKnife_PerfectDefense;
		else if (iMove == 7)
			return bKnife_CounterAttack;
		else if (iMove == 8)
			return bKnife_CounterStun;
		else if (iMove == 9)
			return bKnife_InstantFinisher;
		break;
	case 4:
		if (iMove == 1)
			return bPipe_Heavy;
		else if (iMove == 2)
			return bPipe_Combo;
		else if (iMove == 3)
			return bPipe_Stun;
		else if (iMove == 4)
			return bPipe_Finisher;
		else if (iMove == 5)
			return bPipe_Defense;
		else if (iMove == 6)
			return bPipe_PerfectDefense;
		else if (iMove == 7)
			return bPipe_CounterAttack;
		else if (iMove == 8)
			return bPipe_CounterStun;
		else if (iMove == 9)
			return bPipe_InstantFinisher;
		break;
	case 5:
	case 7:
		if (iMove == 1)
			return bAxe_Heavy;
		else if (iMove == 2)
			return bAxe_Combo;
		else if (iMove == 3)
			return bAxe_Stun;
		else if (iMove == 4)
			return bAxe_Finisher;
		else if (iMove == 5)
			return bAxe_Defense;
		else if (iMove == 6)
			return bAxe_PerfectDefense;
		else if (iMove == 7)
			return bAxe_CounterAttack;
		else if (iMove == 8)
			return bAxe_CounterStun;
		else if (iMove == 9)
			return bAxe_InstantFinisher;
		break;
	case 6:
		if (iMove == 1)
			return bSaw_Heavy;
		else if (iMove == 2)
			return bSaw_Combo;
		else if (iMove == 3)
			return bSaw_Stun;
		else if (iMove == 4)
			return bSaw_Finisher;
		else if (iMove == 5)
			return bSaw_Defense;
		else if (iMove == 6)
			return bSaw_PerfectDefense;
		else if (iMove == 7)
			return bSaw_CounterAttack;
		else if (iMove == 8)
			return bSaw_CounterStun;
		else if (iMove == 9)
			return bSaw_InstantFinisher;
		break;
	}
	return true;
}















// Offers the opening attacks of the weapon in hand to the move selection: light and heavy for the knife, pipe,
// axe and saw, and a blow with the gun on the heavy attack button. Heavy attacks must be unlocked, except with
// a gun.
void char_script_Human::Melee_OfferAttacks() // FUNCTION: SHH 0x10ae8260
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.Item_IsWeaponInHand(9, -1) || c.Item_IsWeaponInHand(10, -1))
	{
		int iRandomAttack = 0;
		iRandomAttack = c.giRandom(0, 1);
		switch (iRandomAttack)
		{
		case 0:
			c.AI_Blend(c.bHeavyAttack, sq_idx_Shotgun_Butt, 0, 10, false, 24);
			break;
		case 1:
			c.AI_Blend(c.bHeavyAttack, sq_idx_Shotgun_Hook, 0, 10, false, 24);
			break;
		}
	}
	if (c.Item_IsWeaponInHand(11, -1) || c.Item_IsWeaponInHand(8, -1))
		c.AI_Blend(c.bHeavyAttack, sq_idx_Pistol_Whip, 0, 10, false, 24);
	if (c.Item_IsWeaponInHand(2, -1))
	{
		c.Melee_OfferGroundAttacks();
		c.AI_Blend(c.bLightAttack, sq_idx_Knife_Opener, 0, 10, false, 24);
		if (c.Melee_IsMoveUnlocked(2, 1))
			c.AI_Blend(c.bHeavyAttack, sq_idx_Knife_Ender1, 0, 10, false, 24);
	}
	else if (c.Item_IsWeaponInHand(4, -1))
	{
		c.Melee_OfferGroundAttacks();
		c.AI_Blend(c.bLightAttack, sq_idx_Pipe_Opener, 0, 10, false, 24);
		if (c.Melee_IsMoveUnlocked(4, 1))
			c.AI_Blend(c.bHeavyAttack, sq_idx_Pipe_Heavy1, 0, 10, false, 24);
	}
	else if (c.Item_IsWeaponInHand(5, -1) || c.Item_IsWeaponInHand(7, -1))
	{
		c.Melee_OfferGroundAttacks();
		c.AI_Blend(c.bLightAttack, sq_idx_Axe_Light_1, 0, 10, false, 24);
		if (c.Melee_IsMoveUnlocked(5, 1))
			c.AI_Blend(c.bHeavyAttack, sq_idx_Axe_Heavy_1, 0, 10, false, 24);
	}
	else if (c.Item_IsWeaponInHand(6, -1))
	{
		c.Melee_OfferGroundAttacks();
		c.AI_Blend(c.bLightAttack, sq_idx_Saw_Swipe_OpenerL, 0, 10, false, 24);
		if (c.Melee_IsMoveUnlocked(6, 1))
		{
			if (c.AI_GetTargetCharClass() == CHARCLASS_Lurker || AI_GetTargetCharClass() == CHARCLASS_Feral)
				c.AI_Blend(c.bHeavyAttack, sq_idx_Saw_HeavyEnder_Attempt_Low, 0, 10, false, 24);
			else
				c.AI_Blend(c.bHeavyAttack, sq_idx_Saw_HeavyEnder_Attempt, 0, 10, false, 24);
		}
	}
}





















































































// Offers the light and heavy attacks against an enemy on the ground for the knife, pipe and axe. The saw has
// none here.
void char_script_Human::Melee_OfferGroundAttacks() // FUNCTION: SHH 0x10ae85f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.Item_IsWeaponInHand(2, -1))
	{
		c.AI_Blend(c.bLightAttack, sq_idx_Knife_Ground_Slash, 0, 10, false, 8);
		if (c.Melee_IsMoveUnlocked(2, 1))
			c.AI_Blend(c.bHeavyAttack, sq_idx_Knife_Ground_Slash_Heavy, 0, 10, false, 8);
	}
	else if (c.Item_IsWeaponInHand(4, -1))
	{
		c.AI_Blend(c.bLightAttack, sq_idx_Pipe_Ground_QuickSmash, 0, 10, false, 8);
		if (c.Melee_IsMoveUnlocked(4, 1))
			c.AI_Blend(c.bHeavyAttack, sq_idx_Pipe_Ground_QuickSmash_Heavy, 0, 10, false, 8);
	}
	else if (c.Item_IsWeaponInHand(5, -1) || c.Item_IsWeaponInHand(7, -1))
	{
		c.AI_Blend(c.bLightAttack, sq_idx_Axe_Ground_QuickChop, 0, 10, false, 8);
		if (c.Melee_IsMoveUnlocked(5, 1))
			c.AI_Blend(c.bHeavyAttack, sq_idx_Axe_Ground_QuickChop_Heavy, 0, 10, false, 8);
	}
	else if (c.Item_IsWeaponInHand(6, -1))
	{
		// RULE-EXCEPTION: R17, retail calls Item_IsWeaponInHand(6, -1) for the saw and discards the result: an empty branch
	}
}



























// Turns the human towards the stalk target during a dodge, faster and faster as the clip goes on. In a dodge
// roll the turn picks up speed much later and needs the stalk button to be held.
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











// Offers the dodges of the weapon in hand to the move selection: left, right, back and forward with the stick,
// or a duck. Only Alex and Order soldiers with a pipe have them. With an obstacle or ledge in the way only the
// duck is offered, and out of an attack the dodge blends in more slowly.
void char_script_Human::Melee_OfferDefenses() // FUNCTION: SHH 0x10ae88c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	const bool bBumpAllowNav = c.bBump_DetectionAllowed ? c.bBump_AllowNav : 1;
	const bool bCharIsAlex = c.GetCharacterClass(0) == 1;
	const bool bCharIsOrder = c.IsCharacterPipeOrder();
	if (!bCharIsAlex && !bCharIsOrder)
		return;
	if (bCharIsOrder && !c.Melee_ValidatePipeOrderDefense())
		return;
	else if (bCharIsOrder && c.tTimeInReaction.ticks < 1)
		c.tTimeInReaction = 600;
	if (c.Item_IsWeaponInHand(2, -1))
	{
		if (!c.Melee_IsMoveUnlocked(2, 5))
			return;
		if (c.IsSqCat(_sqcat_attack, -1))
		{
			if (bBumpAllowNav)
			{
				c.AI_Blend(c.bDefense && c.bStickLeft, sq_idx_Knife_Dodge_Left, 0, 15, false, 24);
				c.AI_Blend(c.bDefense && c.bStickRight, sq_idx_Knife_Dodge_Right, 0, 15, false, 24);
				c.AI_Blend(c.bDefense && c.bStickDown, sq_idx_Knife_Dodge_Back, 0, 15, false, 24);
				c.AI_Blend(c.bDefense && c.bStickUp, sq_idx_Knife_Dodge_Forward, 0, 15, false, 24);
			}
			c.AI_Blend(c.bDefense && c.tBlockTappedRecently <= 0, sq_idx_Knife_Dodge_Duck, 0, 15, false, 24);
		}
		else
		{
			if (bBumpAllowNav)
			{
				c.AI_Tween(c.bDefense && c.bStickLeft, sq_idx_Knife_Dodge_Left, 0, 3, false, 24);
				c.AI_Tween(c.bDefense && c.bStickRight, sq_idx_Knife_Dodge_Right, 0, 3, false, 24);
				c.AI_Tween(c.bDefense && c.bStickDown, sq_idx_Knife_Dodge_Back, 0, 3, false, 24);
				c.AI_Tween(c.bDefense && c.bStickUp, sq_idx_Knife_Dodge_Forward, 0, 3, false, 24);
			}
			c.AI_Tween(c.bDefense && c.tBlockTappedRecently <= 0, sq_idx_Knife_Dodge_Duck, 0, 3, false, 24);
		}
	}
	else if (c.Item_IsWeaponInHand(4, -1))
	{
		if (!c.Melee_IsMoveUnlocked(4, 5))
			return;
		if (c.IsSqCat(_sqcat_attack, -1))
		{
			if (bBumpAllowNav)
			{
				c.AI_Blend(c.bDefense && c.bStickLeft, sq_idx_Pipe_Dodge_Left, 0, 15, false, 24);
				c.AI_Blend(c.bDefense && c.bStickRight, sq_idx_Pipe_Dodge_Right, 0, 15, false, 24);
				c.AI_Blend(c.bDefense && c.bStickDown, sq_idx_Pipe_Dodge_Back, 0, 15, false, 24);
				c.AI_Blend(c.bDefense && c.bStickUp, sq_idx_Pipe_Dodge_Forward, 0, 15, false, 24);
			}
			c.AI_Blend(c.bDefense && c.tBlockTappedRecently <= 0, sq_idx_Pipe_Dodge_Duck, 0, 15, false, 24);
		}
		else
		{
			if (bBumpAllowNav)
			{
				c.AI_Tween(c.bDefense && c.bStickLeft, sq_idx_Pipe_Dodge_Left, 0, 3, false, 24);
				c.AI_Tween(c.bDefense && c.bStickRight, sq_idx_Pipe_Dodge_Right, 0, 3, false, 24);
				c.AI_Tween(c.bDefense && c.bStickDown, sq_idx_Pipe_Dodge_Back, 0, 3, false, 24);
				c.AI_Tween(c.bDefense && c.bStickUp, sq_idx_Pipe_Dodge_Forward, 0, 3, false, 24);
			}
			c.AI_Tween(c.bDefense && c.tBlockTappedRecently <= 0, sq_idx_Pipe_Dodge_Duck, 0, 3, false, 24);
		}
	}
	else if (c.Item_IsWeaponInHand(5, -1) || c.Item_IsWeaponInHand(7, -1))
	{
		if (!c.Melee_IsMoveUnlocked(5, 5))
			return;
		if (c.IsSqCat(_sqcat_attack, -1))
		{
			if (bBumpAllowNav)
			{
				c.AI_Blend(c.bDefense && c.bStickLeft, sq_idx_Axe_Dodge_Left, 0, 15, false, 24);
				c.AI_Blend(c.bDefense && c.bStickRight, sq_idx_Axe_Dodge_Right, 0, 15, false, 24);
				c.AI_Blend(c.bDefense && c.bStickDown, sq_idx_Axe_Dodge_Back, 0, 15, false, 24);
				c.AI_Blend(c.bDefense && c.bStickUp, sq_idx_Axe_Dodge_Forward, 0, 15, false, 24);
			}
			c.AI_Blend(c.bDefense && c.tBlockTappedRecently <= 0, sq_idx_Axe_Dodge_Duck, 0, 15, false, 24);
		}
		else
		{
			if (bBumpAllowNav)
			{
				c.AI_Tween(c.bDefense && c.bStickLeft, sq_idx_Axe_Dodge_Left, 0, 3, false, 24);
				c.AI_Tween(c.bDefense && c.bStickRight, sq_idx_Axe_Dodge_Right, 0, 3, false, 24);
				c.AI_Tween(c.bDefense && c.bStickDown, sq_idx_Axe_Dodge_Back, 0, 3, false, 24);
				c.AI_Tween(c.bDefense && c.bStickUp, sq_idx_Axe_Dodge_Forward, 0, 3, false, 24);
			}
			c.AI_Tween(c.bDefense && c.tBlockTappedRecently <= 0, sq_idx_Axe_Dodge_Duck, 0, 3, false, 24);
		}
	}
	else if (c.Item_IsWeaponInHand(6, -1))
	{
		if (!c.Melee_IsMoveUnlocked(6, 5))
			return;
		if (c.IsSqCat(_sqcat_attack, -1))
		{
			if (bBumpAllowNav)
			{
				c.AI_Blend(c.bDefense && c.bStickLeft, sq_idx_Saw_Dodge_Left, 0, 15, false, 24);
				c.AI_Blend(c.bDefense && c.bStickRight, sq_idx_Saw_Dodge_Right, 0, 15, false, 24);
				c.AI_Blend(c.bDefense && c.bStickDown, sq_idx_Saw_Dodge_Back, 0, 15, false, 24);
				c.AI_Blend(c.bDefense && c.bStickUp, sq_idx_Saw_Dodge_Forward, 0, 15, false, 24);
			}
			c.AI_Blend(c.bDefense && c.tBlockTappedRecently <= 0, sq_idx_Saw_Dodge_Duck, 0, 15, false, 24);
		}
		else
		{
			if (bBumpAllowNav)
			{
				c.AI_Tween(c.bDefense && c.bStickLeft, sq_idx_Saw_Dodge_Left, 0, 3, false, 24);
				c.AI_Tween(c.bDefense && c.bStickRight, sq_idx_Saw_Dodge_Right, 0, 3, false, 24);
				c.AI_Tween(c.bDefense && c.bStickDown, sq_idx_Saw_Dodge_Back, 0, 3, false, 24);
				c.AI_Tween(c.bDefense && c.bStickUp, sq_idx_Saw_Dodge_Forward, 0, 3, false, 24);
			}
			c.AI_Tween(c.bDefense && c.tBlockTappedRecently <= 0, sq_idx_Saw_Dodge_Duck, 0, 3, false, 24);
		}
	}
}



























// Offers finishers, ground attacks and the counterattack during a window of the dodge clip, while the stalk
// button is held. The counter depends on the side of the dodge and must be unlocked. After a perfect defense
// the human is also immune up to iImmunityLevel until 10 ticks after the window. During the tutorial it shows
// the tip on countering.
void char_script_Human::Melee_DefenseOfferAttacks(int iWindowStart, int iWindowEnd, int iImmunityLevel) // FUNCTION: SHH 0x10ae95e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	const int iSequenceTick = c.Sequence_GetTick(0);
	bool bOrderPerformCounter = false;
	if ((!c.Player_Controlled() || c.GetID() != c.GetPlayerID()) && iSequenceTick >= iWindowStart && iSequenceTick < iWindowStart + 1 && c.tTimeInReaction.ticks > 0)
		bOrderPerformCounter = true;
	if ((!c.Player_Controlled() || c.GetID() != c.GetPlayerID()) && c.Target_IsSqCat(_sqcat_knifeHeld, -1))
		iWindowEnd -= 25;
	const bool bBeforeWindow = iSequenceTick < iWindowStart;
	const bool bAfterWindow = iSequenceTick > iWindowEnd;
	const bool bInWindow = !bBeforeWindow && !bAfterWindow;
	const bool bPressedLight = c.gbCommand_WasOn(5, 25, 0, 2) && !(c.giCommand_On(10, 0) > 0);
	const bool bPressedHeavy = c.gbCommand_WasOn(4, 25, 0, 2) && !(c.giCommand_On(10, 0) > 0) && !c.Target_IsSqCat(_sqcat_stunned, -1);
	const bool bAfterImmunity = iSequenceTick > iWindowEnd + 10;
	bool bCounterUnlocked = false;
	if (!bAfterImmunity && c.bInPerfectDefense)
	{
		c.bImmunityOn = true;
		c.Immunity(iImmunityLevel, 0.0f, 0.0f, 0, false, 0x20000000);
	}
	else if (c.bImmunityOn)
	{
		c.bImmunityOn = false;
		c.ClearImmunity(0);
	}
	if (bInWindow && c.giCommand_On(7, 0) > 0)
	{
		c.Melee_OfferFinishers();
		c.Melee_OfferGroundAttacks();
		bool bUp = false;
		bool bDown = false;
		bool bLeft = false;
		bool bRight = false;
		if (bPressedLight || bPressedHeavy || bOrderPerformCounter)
		{
			bUp = c.IsSqCat(_sqcat_upAttack, -1);
			bDown = c.IsSqCat(_sqcat_downAttack, -1);
			bLeft = c.IsSqCat(_sqcat_rightAttack, -1);
			bRight = c.IsSqCat(_sqcat_leftAttack, -1);
		}
		const float rTickDelta = (float)(iWindowEnd - iSequenceTick);
		const float rTickRange = (float)(iWindowEnd - iWindowStart);
		const float rTickScale = rTickDelta / rTickRange;
		const int iVarStartTick = 7 - (int)(rTickScale * 7.0);
		const int iStartTick = iVarStartTick;
		if (c.Item_IsWeaponInHand(2, -1))
		{
			bCounterUnlocked = c.Melee_IsMoveUnlocked(2, 7);
			if (bCounterUnlocked)
			{
				if (bUp)
					c.AI_Blend(true, sq_idx_Knife_Counter_Up, iStartTick, 10, false, 24);
				else if (bDown)
					c.AI_Blend(true, sq_idx_Knife_Counter_Down, iStartTick, 10, false, 24);
				else if (bLeft)
					c.AI_Blend(true, sq_idx_Knife_Counter_Left, iStartTick, 10, false, 24);
				else if (bRight)
				{
					if (c.GetCharacterClass(c.stalkTarget) == 24)
					{
						c.AI_Blend(c.bLightAttack, sq_idx_Knife_Tail_Slash, 0, 10, false, 8);
						c.AI_Blend(c.bHeavyAttack, sq_idx_Knife_Tail_Slash_Heavy, 0, 10, false, 8);
						c.AI_Blend(true, sq_idx_Knife_Counter_Right, iStartTick, 10, false, 24);
					}
					else
						c.AI_Blend(true, sq_idx_Knife_Counter_Right, iStartTick, 10, false, 24);
				}
			}
		}
		else if (c.Item_IsWeaponInHand(4, -1))
		{
			bCounterUnlocked = c.Melee_IsMoveUnlocked(4, 7);
			if (bCounterUnlocked)
			{
				if (bUp)
					c.AI_Blend(true, sq_idx_Pipe_Counter_Up, iStartTick, 10, false, 24);
				else if (bDown)
					c.AI_Blend(true, sq_idx_Pipe_Counter_Down, iStartTick, 10, false, 24);
				else if (bLeft)
					c.AI_Blend(true, sq_idx_Pipe_Counter_Left, iStartTick, 10, false, 24);
				else if (bRight)
				{
					if (c.GetCharacterClass(c.stalkTarget) == 24)
					{
						c.AI_Blend(c.bLightAttack, sq_idx_Pipe_Tail_QuickSmash, 0, 10, false, 8);
						c.AI_Blend(c.bHeavyAttack, sq_idx_Pipe_Tail_QuickSmash_Heavy, 0, 10, false, 8);
						c.AI_Blend(true, sq_idx_Pipe_Counter_Right, iStartTick, 10, false, 24);
					}
					else
						c.AI_Blend(true, sq_idx_Pipe_Counter_Right, iStartTick, 10, false, 24);
				}
			}
		}
		else if (c.Item_IsWeaponInHand(5, -1) || c.Item_IsWeaponInHand(7, -1))
		{
			bCounterUnlocked = c.Melee_IsMoveUnlocked(5, 7);
			if (bCounterUnlocked)
			{
				if (bUp)
					c.AI_Blend(true, sq_idx_Pipe_Counter_Up, iStartTick, 10, false, 24);
				else if (bDown)
					c.AI_Blend(true, sq_idx_Pipe_Counter_Down, iStartTick, 10, false, 24);
				else if (bLeft)
					c.AI_Blend(true, sq_idx_Pipe_Counter_Left, iStartTick, 10, false, 24);
				else if (bRight)
				{
					if (c.GetCharacterClass(c.stalkTarget) == 24)
					{
						c.AI_Blend(c.bLightAttack, sq_idx_Pipe_Tail_QuickSmash, 0, 10, false, 8);
						c.AI_Blend(c.bHeavyAttack, sq_idx_Pipe_Tail_QuickSmash_Heavy, 0, 10, false, 8);
						c.AI_Blend(true, sq_idx_Pipe_Counter_Right, iStartTick, 10, false, 24);
					}
					else
						c.AI_Blend(true, sq_idx_Pipe_Counter_Right, iStartTick, 10, false, 24);
				}
			}
		}
		else if (c.Item_IsWeaponInHand(6, -1))
		{
			bCounterUnlocked = c.Melee_IsMoveUnlocked(6, 7);
			if (bCounterUnlocked)
			{
				if (bUp)
					c.AI_Blend(true, sq_idx_Saw_Counter_Up, iStartTick, 10, false, 24);
				else if (bDown)
					c.AI_Blend(true, sq_idx_Saw_Counter_Down, iStartTick, 20, false, 24);
				else if (bLeft)
					c.AI_Blend(true, sq_idx_Saw_Counter_Left, iStartTick, 10, false, 24);
				else if (bRight)
					c.AI_Blend(true, sq_idx_Saw_Counter_Right, iStartTick, 10, false, 24);
			}
		}
	}
	if (bTutorial_IsActive)
	{
		const int iTipStart = iWindowStart - 5;
		const bool bInTipWindow = iSequenceTick >= iTipStart && !bAfterWindow;
		if (!c.bTutorial_IsTipOn && bInTipWindow && !bPressedLight && !bPressedHeavy && bCounterUnlocked)
		{
			c.bTutorial_IsTipOn = true;
			c.Hud_TriggerTextMessage(TIDStringLiteral("IDS_COMBAT_COUNTER"), -1.0f);
		}
		else if (c.bTutorial_IsTipOn && (bPressedLight || bPressedHeavy || !bInTipWindow))
		{
			c.bTutorial_IsTipOn = false;
			c.Hud_UntriggerTextMessage(TIDStringLiteral("IDS_COMBAT_COUNTER"));
		}
	}
}




















































// Lets most input, such as movement, camera, attack or stalk, cut a dodge short from iExitOverride on (below 0:
// tick 75 for a roll, 35 for other dodges). Unless it was a perfect defense, a press of the defense button in
// the last 10 ticks prevents this, and the next defense has to wait for the time that was cut.
void char_script_Human::Melee_DefenseOfferEarlyExit(int iExitOverride) // FUNCTION: SHH 0x10ae9f30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	bool bDodgeRoll = c.IsCurSequence(sq_idx_DodgeRoll_Forward) || c.IsCurSequence(sq_idx_DodgeRoll_Backward) || c.IsCurSequence(sq_idx_DodgeRoll_Left) || c.IsCurSequence(sq_idx_DodgeRoll_Right) || c.IsCurSequence(sq_idx_DodgeRoll_Omni) ? true : false;
	int iExitFrame = iExitOverride;
	if (iExitFrame < 0)
		iExitFrame = bDodgeRoll ? 75 : 35;
	int iCurTick = c.Sequence_GetTick(0);
	if (iCurTick >= iExitFrame)
	{
		bool bExit = c.giCommand_On(34, 0) > 0 || c.giCommand_On(6, 0) > 0 || c.giCommand_On(5, 0) > 0 || c.giCommand_On(4, 0) > 0 || c.giCommand_On(24, 0) > 0 || c.giCommand_On(63, 0) > 0 || c.giCommand_On(7, 0) > 0 || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || !(c.replicatedControls.ctrlCameraSpeed <= 0.1f);
		if (!c.bInPerfectDefense)
			bExit &= !c.gbCommand_WasOn(6, 10, 0, 2);
		if (bExit)
		{
			c.tDefenseDelayTimer = c.bInPerfectDefense ? 0 : c.Sequence_GetLength(0) - iCurTick;
			c.BlendFromCommittedState(-1, 15);
		}
	}
}








// Cleans up when a dodge ends: the perfect defense, its immunity and the tutorial tip on countering. Skips this
// once when an omni dodge goes over into a dodge in one direction.
void char_script_Human::Melee_DefenseHandleExit() // FUNCTION: SHH 0x10aea150
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	bool bDirTrans = c.bDirTransFromOmniDodge;
	c.bDirTransFromOmniDodge = false;
	if (bDirTrans)
		return;
	if (!c.bInPerfectDefense)
	{
		// RULE-EXCEPTION: R17, retail tests the flag and jumps over an empty then-branch (jne else; jmp next)
	}
	else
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



















// Starts a perfect defense if the defense button was pressed in the last 10 ticks, and returns true if so. The
// directions (1 front, 2 back, 3 left, 4 right, 0 none) are stored as the ones that dodge the attack. Fails
// during a dodge, a reaction or the wait after a defense, and outside the stalk state if bStalkNeeded is set.
// Curtis with the saw and pipe soldiers can also react by chance; Elle and Wheeler always succeed against Alex.
bool char_script_Human::Melee_ValidatePerfectDefense(int iDir1, int iDir2, int iDir3, int iDir4, bool bStalkNeeded) // FUNCTION: SHH 0x10aea250
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	bool bFront = iDir1 == 1 || iDir2 == 1 || iDir3 == 1 || iDir4 == 1 ? true : false;
	bool bBack = iDir1 == 2 || iDir2 == 2 || iDir3 == 2 || iDir4 == 2 ? true : false;
	bool bLeft = iDir1 == 3 || iDir2 == 3 || iDir3 == 3 || iDir4 == 3 ? true : false;
	bool bRight = iDir1 == 4 || iDir2 == 4 || iDir3 == 4 || iDir4 == 4 ? true : false;
	if (bFront && bBack && bLeft && bRight)
		c.iPerfectDodgeDirs = 20;
	else if (bBack && bLeft && bRight)
		c.iPerfectDodgeDirs = 19;
	else if (bFront && bLeft && bRight)
		c.iPerfectDodgeDirs = 18;
	else if (bFront && bBack && bRight)
		c.iPerfectDodgeDirs = 17;
	else if (bFront && bBack && bLeft)
		c.iPerfectDodgeDirs = 16;
	else if (bLeft && bRight)
		c.iPerfectDodgeDirs = 15;
	else if (bBack && bRight)
		c.iPerfectDodgeDirs = 14;
	else if (bBack && bLeft)
		c.iPerfectDodgeDirs = 13;
	else if (bFront && bRight)
		c.iPerfectDodgeDirs = 12;
	else if (bFront && bLeft)
		c.iPerfectDodgeDirs = 11;
	else if (bFront && bBack)
		c.iPerfectDodgeDirs = 10;
	else if (bRight)
		c.iPerfectDodgeDirs = 9;
	else if (bLeft)
		c.iPerfectDodgeDirs = 8;
	else if (bBack)
		c.iPerfectDodgeDirs = 7;
	else if (bFront)
		c.iPerfectDodgeDirs = 6;
	bool bArmedBoss = c.IsCharacterSawCurtis() || c.IsCharacterPipeOrder() ? true : false;
	bool bIsFriendly = c.GetCharacterClass(0) == CHARCLASS_Elle || c.GetCharacterClass(0) == CHARCLASS_Sheriff ? true : false;
	bool bCanDefend = bArmedBoss && c.Melee_ValidateCharacterDefense() ? true : false;
	bool bInputValid = bCanDefend ? 1 : c.gbCommand_WasOn(6, 10, 0, 2);
	bool bStateDefense = (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8) || !bStalkNeeded ? true : false;
	bool bDodging = c.IsSqCat(_sqcat_dodge, -1) && !c.bInPerfectDefense ? true : false;
	bool bInReactionSeq = c.IsSqCat(_sqcat_reaction, -1);
	bool bBusyNow = bDodging || bInReactionSeq ? true : false;
	if ((bInputValid && bStateDefense && !bBusyNow && !c.tDefenseDelayTimer) || (bIsFriendly && c.AI_GetTargetCharClass() == CHARCLASS_Alex))
	{
		c.bAllowNormalDefense = false;
		c.bInPerfectDefense = true;
		c.AI_Accept_Dodge();
		return true;
	}
	c.bAllowNormalDefense = !bArmedBoss;
	return false;
}






































// Decides whether an AI reacts to an opener or dodge attack of its target: with a chance of about 85 percent in
// the first 20 ticks of the attack, and always when the target offers a perfect defense.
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










// Decides whether an Order soldier with a pipe dodges an opener or dodge attack of his target: with a chance of
// about 50 percent in the first 20 ticks, and always when the target offers a perfect defense. False for
// others.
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











// Returns true if a dodge in this direction (1 front, 2 back, 3 left, 4 right) avoids the current attack.
bool char_script_Human::Melee_IsDodgeDirectionPerfect(int iTestDirection) // FUNCTION: SHH 0x10aea950
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.iPerfectDodgeDirs == 20)
		return true;
	if (iTestDirection == 1 && (c.iPerfectDodgeDirs == 6 || c.iPerfectDodgeDirs == 10 || c.iPerfectDodgeDirs == 11 || c.iPerfectDodgeDirs == 12 || c.iPerfectDodgeDirs == 16 || c.iPerfectDodgeDirs == 17 || c.iPerfectDodgeDirs == 18))
		return true;
	else if (iTestDirection == 2 && (c.iPerfectDodgeDirs == 7 || c.iPerfectDodgeDirs == 10 || c.iPerfectDodgeDirs == 13 || c.iPerfectDodgeDirs == 14 || c.iPerfectDodgeDirs == 16 || c.iPerfectDodgeDirs == 17 || c.iPerfectDodgeDirs == 19))
		return true;
	else if (iTestDirection == 3 && (c.iPerfectDodgeDirs == 8 || c.iPerfectDodgeDirs == 11 || c.iPerfectDodgeDirs == 13 || c.iPerfectDodgeDirs == 15 || c.iPerfectDodgeDirs == 16 || c.iPerfectDodgeDirs == 18 || c.iPerfectDodgeDirs == 19))
		return true;
	else if (iTestDirection == 4 && (c.iPerfectDodgeDirs == 9 || c.iPerfectDodgeDirs == 12 || c.iPerfectDodgeDirs == 14 || c.iPerfectDodgeDirs == 15 || c.iPerfectDodgeDirs == 17 || c.iPerfectDodgeDirs == 18 || c.iPerfectDodgeDirs == 19))
		return true;
	return false;
}
















// Chooses the direction of a perfect dodge: 1 front, 2 back, 3 left or 4 right. Follows the stick if that
// direction avoids the attack, otherwise takes one of the good directions at random.
int char_script_Human::Melee_SelectDodgeDirection() // FUNCTION: SHH 0x10aeab10
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int iDodgeDir = 0;
	if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min))
	{
		if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f) && c.Melee_IsDodgeDirectionPerfect(1))
			iDodgeDir = 1;
		else if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f) && c.Melee_IsDodgeDirectionPerfect(2))
			iDodgeDir = 2;
		else if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 90.0f) && c.Melee_IsDodgeDirectionPerfect(3))
			iDodgeDir = 3;
		else if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f) && c.Melee_IsDodgeDirectionPerfect(4))
			iDodgeDir = 4;
		if (iDodgeDir != 0)
			return iDodgeDir;
	}
	int iRand = 0;
	if (c.iPerfectDodgeDirs == 6)
		iDodgeDir = 1;
	else if (c.iPerfectDodgeDirs == 7)
		iDodgeDir = 2;
	else if (c.iPerfectDodgeDirs == 8)
		iDodgeDir = 3;
	else if (c.iPerfectDodgeDirs == 9)
		iDodgeDir = 4;
	else if (c.iPerfectDodgeDirs == 10)
		iDodgeDir = c.giRandom(0, 1) ? 1 : 2;
	else if (c.iPerfectDodgeDirs == 11)
		iDodgeDir = c.giRandom(0, 1) ? 1 : 3;
	else if (c.iPerfectDodgeDirs == 12)
		iDodgeDir = c.giRandom(0, 1) ? 1 : 4;
	else if (c.iPerfectDodgeDirs == 13)
		iDodgeDir = c.giRandom(0, 1) ? 2 : 3;
	else if (c.iPerfectDodgeDirs == 14)
		iDodgeDir = c.giRandom(0, 1) ? 2 : 4;
	else if (c.iPerfectDodgeDirs == 15)
		iDodgeDir = c.giRandom(0, 1) ? 3 : 4;
	else if (c.iPerfectDodgeDirs == 16)
	{
		iRand = c.giRandom(0, 2);
		if (iRand == 0)
			iDodgeDir = 1;
		else if (iRand == 1)
			iDodgeDir = 2;
		else
			iDodgeDir = 3;
	}
	else if (c.iPerfectDodgeDirs == 17)
	{
		iRand = c.giRandom(0, 2);
		if (iRand == 0)
			iDodgeDir = 1;
		else if (iRand == 1)
			iDodgeDir = 2;
		else
			iDodgeDir = 4;
	}
	else if (c.iPerfectDodgeDirs == 18)
	{
		iRand = c.giRandom(0, 2);
		if (iRand == 0)
			iDodgeDir = 1;
		else if (iRand == 1)
			iDodgeDir = 3;
		else
			iDodgeDir = 4;
	}
	else if (c.iPerfectDodgeDirs == 19)
	{
		iRand = c.giRandom(0, 2);
		if (iRand == 0)
			iDodgeDir = 2;
		else if (iRand == 1)
			iDodgeDir = 3;
		else
			iDodgeDir = 4;
	}
	else
	{
		iRand = c.giRandom(0, 3);
		if (iRand == 0)
			iDodgeDir = 1;
		else if (iRand == 1)
			iDodgeDir = 2;
		else if (iRand == 2)
			iDodgeDir = 3;
		else
			iDodgeDir = 4;
	}
	return iDodgeDir;
}





















































































































































// Targets the bone from dTargetBoneList horizontally closest to vSourcePos. Writes its position to vTargetPos
// if the choice is new, but not when none was selected before and the first in the list wins. Nothing changes
// during an attack, without the stalk button, for 30 ticks after a change, or, once a bone is selected, while
// nobody moves. Without bAllowAnyBone only neighboring indices are allowed. Always empties the list.
void char_script_Human::Melee_SelectTargetBone(TVector& vSourcePos, TVector& vTargetPos, bool bAllowAnyBone) // FUNCTION: SHH 0x10aeb0d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	TVector vMyOriginPos = c.GetCharacterPosition(-1);
	TVector vTargetOriginPos = c.GetCharacterPosition(c.stalkTarget);
	TVector vMyDiff = vMyOriginPos - c.vMy_LastPos;
	TVector vTargetDiff = vTargetOriginPos - c.vTarget_LastPos;
	c.vMy_LastPos = vMyOriginPos;
	c.vTarget_LastPos = vTargetOriginPos;
	const bool bSomeoneMoved = vMyDiff.LengthHorizSquared() > 0.0 || vTargetDiff.LengthHorizSquared() > 0.0;
	const bool bNoBoneSelected = (c.iNearBoneNum == -1);
	const bool bInAttack = c.IsSqCat(_sqcat_attack, -1) || c.IsSqCat(TBitField<96>(_sqcat_grab, _sqcat_grabreact), 0);
	const bool bUpdateBone = !bInAttack && (bSomeoneMoved || bNoBoneSelected) && (c.giCommand_On(7, 0) > 0);
	if (c.tTargetBoneTimer > 0)
		c.tTargetBoneTimer--;
	else if (c.tTargetBoneTimer != 0)
		c.tTargetBoneTimer = 0;
	else if (bUpdateBone)
	{
		int iPrevBone = c.iNearBoneNum;
		if (bNoBoneSelected)
			c.iNearBoneNum = c.dTargetBoneList[0];
		TVector vSelectedPos = vTargetPos;
		TVector vTestPos = c.GetBonePosByIndex(c.iNearBoneNum, c.stalkTarget);
		TVector vDiff = vSourcePos - vTestPos;
		float rBestDistSq = vDiff.LengthHorizSquared();
		for (int i = 0; i < c.dTargetBoneList.Length(); i++)
		{
			int iBoneDiff = MAbs(iPrevBone - c.dTargetBoneList[i]);
			if (!bAllowAnyBone && iPrevBone != -1 && iBoneDiff > 1)
				continue;
			vTestPos = c.GetBonePosByIndex(c.dTargetBoneList[i], c.stalkTarget);
			vDiff = vSourcePos - vTestPos;
			float rTestDistSq = vDiff.LengthHorizSquared();
			if (rBestDistSq > rTestDistSq)
			{
				c.iNearBoneNum = c.dTargetBoneList[i];
				vSelectedPos = vTestPos;
				rBestDistSq = rTestDistSq;
			}
		}
		if (iPrevBone != c.iNearBoneNum)
		{
			c.tTargetBoneTimer = 30;
			c.SetTargetingBone(c.iNearBoneNum, c.stalkTarget);
			vTargetPos = vSelectedPos;
		}
	}
	if (bTargetDisplayed)
	{
		for (int i = 0; i < c.dTargetBoneList.Length(); i++)
		{
			TVector vDebugPos;
			c.ScriptDebug_Barbell(vSourcePos, vDebugPos = c.GetBonePosByIndex(c.dTargetBoneList[i], c.stalkTarget), 0.1f, TRGB(0.0f, 0.0f, 1.0f), TRGB(1.0f, 0.0f, 0.0f), (c.dTargetBoneList[i] == c.iNearBoneNum) ? TRGB(1.0f, 1.0f, 0.0f) : TRGB(1.0f, 0.0f, 1.0f));

		}
	}
	c.dTargetBoneList.Clear();
}































// Bends the upper body up or down towards the targeted bone of a living stalk target. The blood boss has its
// own set of bones for each stage of the fight, a hanging Sepulcher is hit in the spine, and a Feral 20 units
// lower. Changes in height of up to 20 units are ignored. Can also draw the target and its marker for
// debugging.
void char_script_Human::Melee_UpdateAimBlend() // FUNCTION: SHH 0x10aebb30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.stalkTarget && c.TargetHealth_GetPoints(c.stalkTarget) > 0.0f)
	{
		static TIDString boneID = TIDStringLiteral("bind_head");
		TVector vOffsetWorldPos = c.GetOffsetWorldPos(0.0f, 0.0f, -20.0f);
		TVector vSourcePos(vOffsetWorldPos.x, c.GetBonePos(boneID).y, vOffsetWorldPos.z);
		TVector vTargetPos = c.GetBonePosByIndex(c.GetTargetingBoneIndex(c.stalkTarget), c.stalkTarget);
		if (c.GetCharacterClass(c.stalkTarget) == CHARCLASS_BloodBoss)
		{
			scripting::TScriptCharacter* pTargScriptChar = GetScriptCharacter(c.stalkTarget);
			if (pTargScriptChar)
			{
				char_script_BloodBoss* pTargBBChar = rtti_cast<char_script_BloodBoss>(pTargScriptChar);
				if (pTargBBChar)
				{
					int iTargBoneSet = pTargBBChar->GetBBTargBoneSet();
					switch (iTargBoneSet)
					{
					case 0:
						c.dTargetBoneList.Add(c.GetBoneIndex("bind_leftLeg", c.stalkTarget));
						c.dTargetBoneList.Add(c.GetBoneIndex("bind_rightFoot", c.stalkTarget));
						break;
					case 1:
						c.dTargetBoneList.Add(c.GetBoneIndex("bind_leftUpLeg", c.stalkTarget));
						c.dTargetBoneList.Add(c.GetBoneIndex("bind_rightUpLeg", c.stalkTarget));
						break;
					case 2:
						c.dTargetBoneList.Add(c.GetBoneIndex("bind_leftForearm", c.stalkTarget));
						c.dTargetBoneList.Add(c.GetBoneIndex("bind_rightForearm", c.stalkTarget));
						break;
					case 3:
						c.dTargetBoneList.Add(c.GetBoneIndex("bind_torsoPry3", c.stalkTarget));
						break;
					case 4:
						c.dTargetBoneList.Add(c.GetBoneIndex("bind_hips", c.stalkTarget));
						break;
					}
					c.iNearBoneNum = -1;
					c.Melee_SelectTargetBone(vSourcePos, vTargetPos, false);
					c.dTargetBoneList.Clear();

					if (c.BossTargetBoneOne == -1)
					{
						c.BossTargetBoneOne = c.GetBoneIndex("bind_leftfoot", c.stalkTarget);
						c.BossTargetBoneTwo = c.GetBoneIndex("bind_leftLeg", c.stalkTarget);
						c.BossTargetBoneThree = c.GetBoneIndex("bind_leftUpLeg", c.stalkTarget);
						c.BossTargetBoneFour = c.GetBoneIndex("bind_rightfoot", c.stalkTarget);
						c.BossTargetBoneFive = c.GetBoneIndex("bind_rightLeg", c.stalkTarget);
						c.BossTargetBoneSix = c.GetBoneIndex("bind_rightUpLeg", c.stalkTarget);
						c.BossTargetBoneSeven = c.GetBoneIndex("bind_leftForearm", c.stalkTarget);
						c.BossTargetBoneEight = c.GetBoneIndex("bind_rightForearm", c.stalkTarget);
						c.BossTargetBoneNine = c.GetBoneIndex("bind_torsoPry3", c.stalkTarget);
						c.BossTargetBoneTen = c.GetBoneIndex("bind_hips", c.stalkTarget);
					}

					int iTargBone = c.GetTargetingBoneIndex(c.stalkTarget);
					int iBoneOne;
					int iBoneTwo;
					if (iTargBone == c.BossTargetBoneTwo)
					{
						iBoneOne = c.BossTargetBoneOne;
						iBoneTwo = c.BossTargetBoneTwo;
					}
					else if (iTargBone == c.BossTargetBoneThree)
					{
						iBoneOne = c.BossTargetBoneTwo;
						iBoneTwo = c.BossTargetBoneThree;
					}
					else if (iTargBone == c.BossTargetBoneFour)
					{
						iBoneOne = c.BossTargetBoneFour;
						iBoneTwo = c.BossTargetBoneFive;
					}
					else if (iTargBone == c.BossTargetBoneSix)
					{
						iBoneOne = c.BossTargetBoneFive;
						iBoneTwo = c.BossTargetBoneSix;
					}
					else if (iTargBone == c.BossTargetBoneSeven)
					{
						iBoneOne = iBoneTwo = c.BossTargetBoneSeven;
					}
					else if (iTargBone == c.BossTargetBoneEight)
					{
						iBoneOne = iBoneTwo = c.BossTargetBoneEight;
					}
					else if (iTargBone == c.BossTargetBoneNine)
					{
						iBoneOne = iBoneTwo = c.BossTargetBoneNine;
					}
					else
					{
						iBoneOne = iBoneTwo = c.BossTargetBoneTen;
					}

					vTargetPos = c.GetBonePosByIndex(iBoneOne, c.stalkTarget);
					TVector vTargetPos2 = c.GetBonePosByIndex(iBoneTwo, c.stalkTarget);
					if (iTargBone == c.BossTargetBoneTen)
						vTargetPos2.y -= 40.0;
					if (iTargBone == c.BossTargetBoneTwo || iTargBone == c.BossTargetBoneFive)
					{
						TVector v1; v1 = TVector(vTargetPos2.x - vTargetPos.x, vTargetPos2.y - vTargetPos.y, vTargetPos2.z - vTargetPos.z);
						v1 *= 0.6f;


						vTargetPos = TVector(vTargetPos.x + v1.x, vTargetPos.y + v1.y, vTargetPos.z + v1.z);
					}
					else
					{
						vTargetPos = TVector(vTargetPos.x + vTargetPos2.x, vTargetPos.y + vTargetPos2.y, vTargetPos.z + vTargetPos2.z) / 2.0f;
					}
				}
			}
		}
		else if (c.GetCharacterClass(c.stalkTarget) == CHARCLASS_Sepulcher)
		{
			scripting::TScriptCharacter* pTargScriptChar = GetScriptCharacter(c.stalkTarget);
			if (pTargScriptChar)
			{
				char_script_Sepulcher* pTargSepul = rtti_cast<char_script_Sepulcher>(pTargScriptChar);
				if (pTargSepul && pTargSepul->bIsSuspended)
				{
					c.dTargetBoneList.Add(c.GetBoneIndex("bind_spine1", c.stalkTarget));
					c.Melee_SelectTargetBone(vSourcePos, vTargetPos, true);
				}
			}
		}
		else if (c.GetCharacterClass(c.stalkTarget) == CHARCLASS_Amnion)
		{
		}
		else if (c.GetCharacterClass(c.stalkTarget) == CHARCLASS_Feral)
		{
			vTargetPos.y -= 20.0;
		}

		if (bTargetDisplayed)
		{
			c.ScriptDebug_Barbell(vSourcePos, vTargetPos, 0.2f, TRGB(0.0f, 0.0f, 1.0f), TRGB(1.0f, 0.0f, 0.0f), TRGB(0.0f, 1.0f, 0.0f));
			float rSpherePosOffset = (c.GetCharacterClass(c.stalkTarget) == CHARCLASS_Feral) ? 30.0f : 60.0f;
			c.rMarkerBob_Height += c.bMarkerBob_Dir ? 0.575f : -0.575f;
			c.rMarkerBob_Height = MClamp(c.rMarkerBob_Height, 0.0f, 10.0f);
			if (c.rMarkerBob_Height == 0.0)
				c.bMarkerBob_Dir = true;
			else if (c.rMarkerBob_Height == 10.0)
				c.bMarkerBob_Dir = false;
			rSpherePosOffset += c.rMarkerBob_Height;
			TVector vSpherePos(c.rTargetWorldPosX, c.rTargetWorldPosY + rSpherePosOffset, c.rTargetWorldPosZ);
			TVector vLineBottomPos(vSpherePos.x, vSpherePos.y + 2.5, vSpherePos.z);
			TVector vLineTopPos(vLineBottomPos.x, vLineBottomPos.y + 10.0, vLineBottomPos.z);
			TRGB color(1.0f, 1.0f, 1.0f);
			if (c.AI_IsDisabled())
			{
				color = TRGB(0.5f, 0.5f, 0.5f);
			}
			else
			{
				c.rMarkerColor_Scaler += c.bMarkerColor_Dir ? 0.02f : -0.02f;
				c.rMarkerColor_Scaler = MClamp(c.rMarkerColor_Scaler, 0.0f, 1.0f);
				if (c.rMarkerColor_Scaler == 0.0)
					c.bMarkerColor_Dir = true;
				else if (c.rMarkerColor_Scaler == 1.0)
					c.bMarkerColor_Dir = false;
				color = TRGB(c.rMarkerColor_Scaler, 1.0 - c.rMarkerColor_Scaler, 0.0f);
			}
			c.ScriptDebug_Line(vLineBottomPos, vLineTopPos, 1.0f, color);
			c.ScriptDebug_Sphere(vSpherePos, 1.0f, color);
		}

		if (MAbs(vTargetPos.y - c.vMeleeAimPos.y) <= 20.0)
			vTargetPos.y = c.vMeleeAimPos.y;
		else
			c.vMeleeAimPos = vTargetPos;

		const bool bFastUpdate = (c.IsCurSequence(c.sIdle_ToStalk) || c.IsCurSequence(c.sIdle_ToStalk_Hurt) || c.IsCurSequence(c.sIdle_FromStalk) || c.IsCurSequence(c.sIdle_FromStalk_Hurt) || c.IsSqCat(_sqcat_attack, -1)) ? true : false;
		float rUpdateRate = bFastUpdate ? 0.075f : 0.05f;
		if (c.bDoFastAimBlend)
		{
			rUpdateRate = 100.0f;
			c.bDoFastAimBlend = false;
		}
		c.Setup2PoseBlend(vTargetPos, c.lastAimZ, rUpdateRate, 30.0f, vSourcePos, 1.0f);
		c.UpdateBlendRatio(7, 1.0f);
	}
}















































































































// Forgets the targeted bone and the last positions, so that the next aim blend picks a new bone and turns to it
// at once.
void char_script_Human::Melee_ResetAimBlendData() // FUNCTION: SHH 0x10aed3a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	c.tTargetBoneTimer = 0;
	c.iNearBoneNum = -1;
	c.bDoFastAimBlend = true;
	c.vMy_LastPos.Set(0.0f, 0.0f, 0.0f);
	c.vTarget_LastPos.Set(0.0f, 0.0f, 0.0f);
}











// Lets the player get up faster by pressing buttons: the clip speeds up with each press, to at most 1.5 times
// normal speed, and slowly falls back to normal speed without presses.
void char_script_Human::Melee_HandleGetUpSpeed() // FUNCTION: SHH 0x10aed460
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (!c.Player_Controlled())
		return;
	c.rGetUp_AnimSpeed += c.gbCommand_WasOn(34, 1, 0, 2) || c.gbCommand_WasOn(6, 1, 0, 2) || c.gbCommand_WasOn(5, 1, 0, 2) || c.gbCommand_WasOn(4, 1, 0, 2) || c.gbCommand_WasOn(24, 1, 0, 2) || c.gbCommand_WasOn(63, 1, 0, 2) || c.gbCommand_WasOn(7, 1, 0, 2) ? 0.035f : -0.0025f;
	c.rGetUp_AnimSpeed = MClamp(c.rGetUp_AnimSpeed, 1.0f, 1.5f);
	if (c.Anim_GetSpeed(0) != c.rGetUp_AnimSpeed)
		c.Anim_SetSpeed(c.rGetUp_AnimSpeed, 0);
}










// Like Melee_HandleGetUpSpeed, but for getting up against the Siam: the speed ranges from 0.4 to 1.25 and falls
// faster without presses.
void char_script_Human::Melee_HandleGetUpSpeedVsSiam() // FUNCTION: SHH 0x10aed620
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (!c.Player_Controlled())
		return;
	c.rGetUp_AnimSpeed += c.gbCommand_WasOn(34, 1, 0, 2) || c.gbCommand_WasOn(6, 1, 0, 2) || c.gbCommand_WasOn(5, 1, 0, 2) || c.gbCommand_WasOn(4, 1, 0, 2) || c.gbCommand_WasOn(24, 1, 0, 2) || c.gbCommand_WasOn(63, 1, 0, 2) || c.gbCommand_WasOn(7, 1, 0, 2) ? 0.04f : -0.0075f;
	c.rGetUp_AnimSpeed = MClamp(c.rGetUp_AnimSpeed, 0.4f, 1.25f);
	if (c.Anim_GetSpeed(0) != c.rGetUp_AnimSpeed)
		c.Anim_SetSpeed(c.rGetUp_AnimSpeed, 0);
}












// Sets the last aim angles to 0, so that aiming at a target starts from straight ahead.
void char_script_Human::Ranged_Reset() // FUNCTION: SHH 0x10aed7e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	c.lastAimZ = 0.0f;
	c.lastAimX = 0.0f;
}

// Aims the gun up or down. The player moves the aim by up to 45 degrees with the camera stick or the mouse;
// with the stick it slows down over a target. For anyone else it follows the targeted bone of a living stalk
// target.
void char_script_Human::Ranged_UpdateAimBlend() // FUNCTION: SHH 0x10aed820
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
	{
		float blendWeight;
		if (c.IsCameraInputLocked())
		{
			c.rAimDirection = 0.0f;
			c.fPrevVertInput = 0.0f;
			c.fVertStickVelocity = 0.0f;
		}
		else if (MAbs(c.replicatedControls.ctrlCameraY) > 0.1f || (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()))
		{
			float rotationScale;
			if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
				rotationScale = c.replicatedControls.ctrlCameraY;
			else
				rotationScale = MMax(c.replicatedControls.ctrlCameraY * c.replicatedControls.ctrlCameraY, 0.05f);
			float targetScale = 1.0f;
			if (c.rangedTarget && (IStandard->base.pIF->pDynamicParams->inputstream && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()))
			{
				float distance = c.Target_Distance(c.rangedTarget, 0.0f, 0.0f, 0.0f);
				if (distance > 200.0f)
					c.fStickyTimer = MMax(0.25f - (distance / 800.0f) * 0.15f, 0.1f);
				else
					c.fStickyTimer = 0.25f;
			}
			if (c.fStickyTimer > 0.0f && (IStandard->base.pIF->pDynamicParams->inputstream && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()))
			{
				if (c.rangedTarget)
				{
					float distance = c.Target_Distance(c.rangedTarget, 0.0f, 0.0f, 0.0f);
					if (distance > 200.0f)
						targetScale = MMax(0.5f - (distance / 800.0f) * 0.2f, 0.3f);
					else
						targetScale = 0.5f;
				}
				else
					targetScale = 0.5f;
			}
			if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
			{
				static float s_fMousePitchScale = 0.52359879f;
				if (c.Hud_IsPrecisionCameraVerticallyInverted())
					c.rAimDirection += c.replicatedControls.ctrlCameraY * -s_fMousePitchScale;
				else
					c.rAimDirection += c.replicatedControls.ctrlCameraY * s_fMousePitchScale;
			}
			else
			{
				c.fPrevVertInput = c.SmoothInput(c.fPrevVertInput * targetScale, rotationScale * targetScale, c.fVertStickVelocity, 0.3f, rotationScale * targetScale);
				if (c.Hud_IsPrecisionCameraVerticallyInverted())
					c.fPrevVertInput *= -1.0f;
				c.rAimDirection += c.GetElapsed() * c.fPrevVertInput * ((c.replicatedControls.ctrlCameraY > 0.0f) ? 0.78539819f : -0.78539819f);
			}
			c.rAimDirection = MClamp(c.rAimDirection, -0.78539819f, 0.78539819f);
			TFloatMessage message(10, c.rAimDirection);
			c.SendMessageToCamera(0, &message);
		}
		else
		{
			c.fPrevVertInput = 0.0f;
			c.fVertStickVelocity = 0.0f;
		}
		if (c.Item_Is1HRangedInHand())
		{
			blendWeight = c.rAimDirection * 0.9f;
			if (blendWeight > 0.0f)
				blendWeight *= 0.9f;
		}
		else
		{
			blendWeight = c.rAimDirection * 0.85f;
		}
		c.SetParams2Pose(blendWeight);
		c.UpdateBlendRatio(1, 1.0f);
	}
	else if (c.stalkTarget && c.TargetHealth_GetPoints(c.stalkTarget) > 0.0f)
	{
		static TIDString boneID = TIDStringLiteral("bind_head");
		TVector vOffsetWorldPos = c.GetOffsetWorldPos(0.0f, 0.0f, -20.0f);
		TVector vSourcePos(vOffsetWorldPos.x, c.GetBonePos(boneID).y, vOffsetWorldPos.z);
		TVector vTargetPos = c.GetBonePosByIndex(c.GetTargetingBoneIndex(c.stalkTarget), c.stalkTarget);
		c.Setup2PoseBlend(vTargetPos, c.lastAimZ, 0.0175f, 50.0f, vSourcePos, 1.0f);
		c.UpdateBlendRatio(1, 1.0f);
	}
}














// Presses the buttons of an AI with a gun: aims when it sees the target, fires with pauses when the target is
// within 10 degrees of straight ahead, and circles or closes in as the stalk mode says. Shotgun and pistol
// pause longer after each series of shots. Returns true in the precision aiming state.
bool char_script_Human::Ranged_UpdateAIInput(TAIBrain& Brain) // FUNCTION: SHH 0x10aee2d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	const bool bTargetIsClose = c.Target_DistanceWithin(200.0f, -1);

	if (Brain.Get_TargetVisibleFromEye() && c.AI_AllowAttackMovement() && !c.Item_IsReloading())
	{
		c.PressButton(7);
		if (Brain.Get_TargetVisibleFromWeapon() && MAbs(c.Target_Angle(c.stalkTarget)) < 10.0)
		{
			if (c.tFireHoldTimer > 0)
			{
				c.tFireHoldTimer--;
				c.PressButton(24);
			}
			else if (c.tFireDelayTimer > 0)
			{
				c.tFireDelayTimer--;
			}
			else if (c.iShotCounter < 1 || c.iShotCounter > 7)
			{
				c.iShotCounter = c.giRandom(3, 7);
			}
			else
			{
				c.iShotCounter--;
				if (c.Item_IsWeaponInHand(9, -1))
				{
					c.tFireHoldTimer = 5;
					c.tFireDelayTimer = (c.iShotCounter > 0) ? 60 : 150;
				}
				else if (c.Item_IsWeaponInHand(10, -1))
				{
					c.tFireHoldTimer = 5;
					c.tFireDelayTimer = c.giRandom(120, 200);
				}
				else
				{
					c.tFireHoldTimer = 5;
					c.tFireDelayTimer = (c.iShotCounter > 0) ? 20 : 100;
				}
			}
		}
	}
	else
	{
		c.tFireDelayTimer = 15;
		c.tFireHoldTimer = 0;
		c.iShotCounter = 0;
	}

	TVector vApproachDir = c.Target_Dir(c.stalkTarget);
	TVector vRetreatDir = -vApproachDir;
	const int iStalkMode = Brain.Get_StalkMode();
	switch (iStalkMode)
	{
	case 1:
		c.AI_PressMovementLocal(TVector(-1.0f, 0.0f, 0.0f), 1.0f, false);
		break;
	case 2:
		c.AI_PressMovementLocal(TVector(1.0f, 0.0f, 0.0f), 1.0f, false);
		break;
	case 3:
	case 4:
		if (c.Target_DistanceBeyond(500.0f, -1))
			c.AI_PressMovementLocal(TVector(0.0f, 0.0f, 1.0f), 1.0f, false);
		else if (c.Target_DistanceBeyond(350.0f, -1))
			c.AI_PressMovementLocal(TVector(0.0f, 0.0f, 1.0f), 0.5f, false);
		break;
	default:
		c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), false);
		break;
	}

	if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6)
		return true;

	return false;
}























// Counts down the aim, fire and recoil timers, then reloads or fires if the input asks for it. Reloading comes
// first. Returns true if either was asked for, even when the shot could not be fired.
bool char_script_Human::Ranged_ProcessControls() // FUNCTION: SHH 0x10aee9b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	bool bFullAuto = c.Item_IsFullAutoInHand();
	c.IV.TryingToFire = c.Ranged_IsTryingToFire();
	c.IV.TryingToReload = c.Ranged_IsTryingToReload();
	if (!c.IV.TryingToFire && bFullAuto && c.IV.AutoFireCounter != 0)
		c.IV.AutoFireCounter = 0;
	if (c.IV.AimTimer != 0)
		c.IV.AimTimer--;
	if (c.IV.FireTimer != 0)
		c.IV.FireTimer--;
	else if (c.IV.RecoilTimer != 0 && (bFullAuto ? c.IV.AutoFireCounter == 0 : true))
		c.IV.RecoilTimer--;
	if (c.IV.TryingToReload || c.IV.TryingToFire)
	{
		if (c.IV.TryingToReload)
			c.Ranged_Reload();
		else if (c.Ranged_Fire() && bFullAuto && c.Ranged_HandleWeaponFire())
			c.Ranged_IncrementInaccuracy(c.IV.RecoilTimer, 1);
		return true;
	}
	return false;
}
























// Works out every 11 ticks how many ticks lie between two shots of a fully automatic gun: 2 to 5, more at a
// higher frame rate. Other guns get 1.
void char_script_Human::Ranged_UpdateAutomaticFireRate() // FUNCTION: SHH 0x10aeeb30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.IV.TicksUntilNextPoll == 0)
	{
		c.IV.TicksUntilNextPoll = 10;
		c.IV.FrameRate = MClamp(1.0f / c.GetElapsed(), 10.0f, 60.0f);
		c.IV.AutomaticFireRate = 1;
		if (c.Item_IsFullAutoInHand())
		{
			c.IV.AutomaticFireRate = (int)(c.IV.FrameRate / 60.0f * 4.0f);
			c.IV.AutomaticFireRate = MClamp(c.IV.AutomaticFireRate + 1, 2, 6);
		}
	}
	else
		c.IV.TicksUntilNextPoll--;
}









// Colors the player's aiming reticle: red for an enemy in the line of fire, blue for a friend, white for
// anything else.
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





// Sets how accurately a gun shoots. The player loses accuracy by moving, turning the camera and recoil. Wheeler
// always gets full accuracy as an AI; other AIs get 0.8, or 0.5 when the shooter or the target moves more than
// about 3 units in a tick, or the target is fighting, dodging or over 400 units away.
void char_script_Human::Ranged_UpdateAccuracy() // FUNCTION: SHH 0x10aeee10
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (!c.Item_IsRangedInHand())
		return;
	if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID())
	{
		float rAccuracy = 1.0f;
		if (c.GetCharacterClass(0) != CHARCLASS_Sheriff)
		{
			rAccuracy = 0.8f;
			TVector vMyOriginPos = c.GetCharacterPosition(-1);
			TVector vTargetOriginPos = c.GetCharacterPosition(c.stalkTarget);
			TVector vMyDelta = vMyOriginPos - c.vMy_LastPos;
			TVector vTargetDelta = vTargetOriginPos - c.vTarget_LastPos;
			c.vMy_LastPos = vMyOriginPos;
			c.vTarget_LastPos = vTargetOriginPos;
			bool bMoving = vMyDelta.LengthHorizSquared() > 10.0f || vTargetDelta.LengthHorizSquared() > 10.0f;
			bool bTargetBusy = c.Target_IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0);
			bool bTargetDodging = c.Target_IsSqCat(_sqcat_dodge, -1);
			bool bTargetFar = c.Target_Distance(-1, 0.0f, 0.0f, 0.0f) > 200.0f;
			bool bTargetVeryFar = c.Target_Distance(-1, 0.0f, 0.0f, 0.0f) > 400.0f;
			if (bMoving || bTargetBusy || bTargetDodging || bTargetVeryFar)
				rAccuracy = 0.5f;
			else
				rAccuracy = 0.8f;
		}
		c.SetAccuracy(rAccuracy);
	}
	else if (c.IsTargetingReticleEnabled())
	{
		float rInaccuracy = 0.0f;
		c.Ranged_CalculateStickInaccuracyMod(c.IV.LStick_Accuracy, c.replicatedControls.ctrlSpeed);
		float rCameraSpeed = c.IsCameraInputLocked() ? 0.0f : c.replicatedControls.ctrlCameraSpeed;
		c.Ranged_CalculateStickInaccuracyMod(c.IV.RStick_Accuracy, rCameraSpeed);
		float rStickInaccuracy = c.IV.LStick_Accuracy * 0.5f + c.IV.RStick_Accuracy * 0.5f;
		c.IV.Recoil_Accuracy = MClamp(c.IV.RecoilTimer, 0, 10) * 0.05f;
		rInaccuracy = MMax(rStickInaccuracy, c.IV.Recoil_Accuracy);
		c.SetInaccuracy(rInaccuracy);
	}
}



























// Adds to the recoil timer that lowers the player's accuracy, and keeps it between 0 and 10.
void char_script_Human::Ranged_IncrementInaccuracy(int& rAccuracyMod, int iIncrement) // FUNCTION: SHH 0x10aef3c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	rAccuracyMod = MClamp(rAccuracyMod + iIncrement, 0, 10);
}



// Moves the inaccuracy caused by a stick towards the speed of the stick: up by 0.05 per tick, down by 0.1, at
// most to 0.4.
void char_script_Human::Ranged_CalculateStickInaccuracyMod(float& rAccuracyMod, float rStickSpeed) // FUNCTION: SHH 0x10aef420
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	float rDelta = MAbs(rAccuracyMod - rStickSpeed);

	if (rAccuracyMod > rStickSpeed)
	{
		if (rDelta < 0.1f)
			rAccuracyMod = rStickSpeed;
		else
			rAccuracyMod -= 0.1f;
	}
	else
	{
		if (rDelta < 0.05f)
			rAccuracyMod = rStickSpeed;
		else
			rAccuracyMod += 0.05f;
	}
	rAccuracyMod = MClamp(rAccuracyMod, 0.0f, 0.4f);
}







// Returns true if the character wants to fire and may: in the precision aiming state with a gun that is ready,
// not busy or coughing, with the combat wheel button released and no friend in the line of fire. Only fully
// automatic guns keep firing while the button is held.
bool char_script_Human::Ranged_IsTryingToFire() // FUNCTION: SHH 0x10aef590
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	const bool bNoTarget = c.IV.TargetState == 0;
	if (bNoTarget || !c.IV.IsEquipped || c.IV.IsBusy() || c.Item_IsMeleeInHand())
		return false;
	if (c.tCoughTimer.time != 0.0f || !c.GetCurrentState() || c.GetCurrentState()->GetScore() != 6)
		return false;
	bool bCanFire = c.Weapon_FireReady(0, 0);
	bool bAutoHeld = c.Item_IsFullAutoInHand() && c.giCommand_On(24, 0) > 0 ? true : false;
	bool bTryingToFire = bCanFire && !(c.giCommand_On(10, 0) > 0) && (bAutoHeld || c.IV.ForceFire || c.gbCommand_WasOn(24, 10, 0, 2)) ? true : false;
	return bTryingToFire;
}








// Returns true if the character wants to reload and the gun allows it. For the player, pulling the trigger of
// an empty gun counts as well. False while busy or coughing, with a melee weapon, or while the combat wheel
// button is held.
bool char_script_Human::Ranged_IsTryingToReload() // FUNCTION: SHH 0x10aef740
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (!c.IV.IsEquipped || c.IV.IsBusy() || c.tCoughTimer.time != 0.0f || c.Item_IsMeleeInHand())
		return false;
	bool bHasAmmo = c.Weapon_HasAmmo();
	bool bFirePressed = (c.gbCommand_WasOn(24, 10, 0, 2) || c.giCommand_On(24, 0) > 0 || c.IV.ForceFire) && !bHasAmmo && c.Player_Controlled() ? true : false;
	bool bReloadPressed = (bFirePressed || c.gbCommand_WasOn(63, 10, 0, 2) || c.giCommand_On(63, 0) > 0 || c.IV.ForceReload) && c.Weapon_IsAbleToReload() && !(c.giCommand_On(10, 0) > 0) ? true : false;
	return bReloadPressed;
}









// Fires if the gun is raised and the aim timer has run out: plays the firing clip and, for a gun that is not
// fully automatic, shoots at once. Returns false if the gun is not ready yet.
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








// Fires one shot. For the player it also asks for a reload when the magazine is empty, and shakes the screen a
// little while PrecisionMode is 0 (the aiming state sets it to 1).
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











// Starts reloading with the clip for the first-person or the third-person view and stops automatic fire.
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






// Shoots if a shot is due and returns true if one was fired. A gun that is not fully automatic fires once per
// pull of the trigger.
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
















// Fires a shotgun blast as 15 shots: 10 with the center spread, then 5 with the wild spread. Leaves the
// inaccuracy at the wild spread. Nothing calls this.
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





// Fires a fully automatic gun while the trigger is held, one shot every AutomaticFireRate ticks. Returns true
// if it fired. When the trigger is released, the ammo runs out or the combat wheel is open, it stops the
// sequence on layer 1; the firing clip plays on layer 7, so it is not cut short.
bool char_script_Human::Ranged_HandleAutomaticFire() // FUNCTION: SHH 0x10aefb90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	bool bFired = false;
	const bool bTriggerHeld = c.giCommand_On(24, 0) > 0;
	bool bHasAmmo = c.Weapon_HasAmmo();
	bool bFiring = bTriggerHeld && bHasAmmo && !(c.giCommand_On(10, 0) > 0) ? true : false;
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














// Sets bActionDoubleTap when the action button is pressed twice within 35 ticks. The flag stays set until 35
// ticks have passed since the last press.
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




// Returns true if the character may interact now: the action button was pressed in the last 15 ticks (or a grab
// is forced), and it is not busy, fighting, coughing, investigating or using a mesh, nor is the combat wheel
// button held.
bool char_script_Human::Interact_ValidateStatusAndInput() // FUNCTION: SHH 0x10aefd90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.IV.IsBusy())
		return false;
	if (c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0) || c.tCoughTimer.time != 0.0f)
		return false;
	if (c.giCommand_On(10, 0) > 0)
		return false;
	if ((c.GetCurrentState() && c.GetCurrentState()->GetScore() == 9) || (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 10))
		return false;
	if (!c.gbCommand_WasOn(34, 15, 0, 2) && !c.IV.ForceGrab)
		return false;
	return true;
}




















// Chooses what the action button does, in this order: pick up an object, investigate (only the player's Alex),
// use an interactive mesh, use a trigger, drop a temporary weapon. Returns false if there is nothing to do.
bool char_script_Human::Interact_DetermineActionType() // FUNCTION: SHH 0x10aeff80
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (!c.Interact_IsActionTypeSet())
		c.bInteract_Pickup = (c.IV.ForceGrab || c.bProcessUse_Success) && c.IV.Grab_ObjectID != 0;
	if (!c.Interact_IsActionTypeSet() && c.Player_Controlled() && c.GetID() == c.GetPlayerID() && c.AI_GetCharClass() == CHARCLASS_Alex)
		c.bInteract_Investigation = c.InvestigationInvitationActive();
	if (!c.Interact_IsActionTypeSet())
		c.bInteract_IMS = c.bReadyToUseIMS;
	if (!c.Interact_IsActionTypeSet())
		c.bInteract_Trigger = c.bProcessUse_Success;
	if (!c.Interact_IsActionTypeSet())
		c.bInteract_DropTemporary = c.Item_Is1HTempInHand() || c.Item_Is2HTempInHand();
	if (!c.IV.ForceGrab)
		c.IV.ResetGrabData();
	return c.Interact_IsActionTypeSet();
}

































// Looks each tick for something to interact with and carries out the action when the button is pressed. For the
// player's Alex it also shows or hides the "take" prompt, and turns interactive meshes off while he aims,
// fights or stalks a target.
void char_script_Human::Interact_ProcessAction() // FUNCTION: SHH 0x10af0130
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	const bool bIsPlayerAlex = c.Player_Controlled() && c.GetID() == c.GetPlayerID() && c.AI_GetCharClass() == 1;
	c.bInteract_Pickup = c.bInteract_Investigation = c.bInteract_IMS = c.bInteract_Trigger = c.bInteract_DropTemporary = false;
	if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8 && c.stalkTarget != 0)
		c.bProcessUse_Success = false;
	else
		c.bProcessUse_Success = c.IV.ForceGrab || c.ProcessUse(true, c.IV.Grab_ObjectID, c.IV.Grab_PickupID, c.IV.Grab_VerticalDist, true, 50.0f, false);
	if (c.bIMS_AttemptingToAttach)
		c.bReadyToUseIMS = c.IMS_AttemptNav(c.idIMS, c.bInAutoIMSBound, c.bAlignToIMS, c.rHorizontalDistToIMS, c.rAngleToIMS, c.IMSControls, c.bHasIMSReq, c.bHasIMSFailSeq, c.rFullSpeedDistIMS, c.rFullSpeedAngleIMS);
	else
	{
		c.bIMS_RunningWhileEngaged = (c.nav_State == RUNNING);
		c.bReadyToUseIMS = c.IMS_ReadyToUse(c.idIMS, c.bInAutoIMSBound, c.bAlignToIMS, c.rHorizontalDistToIMS, c.rAngleToIMS, c.IMSControls, c.bHasIMSReq, c.bHasIMSFailSeq, c.rFullSpeedDistIMS, c.rFullSpeedAngleIMS);
	}
	if (bIsPlayerAlex)
	{
		const bool bValidPickup = c.bProcessUse_Success && c.IV.Grab_ObjectID != 0;
		if (!c.IV.Pickup_TipTriggered && !c.IV.ForceGrab && bValidPickup)
		{
			c.Hud_TriggerTextMessage(TIDStringLiteral("IDS_PICKUP_TAKE"), -1.0f);
			c.IV.Pickup_TipTriggered = true;
		}
		else if (c.IV.Pickup_TipTriggered && (c.IV.ForceGrab || !bValidPickup))
		{
			c.Hud_UntriggerTextMessage(TIDStringLiteral("IDS_PICKUP_TAKE"));
			c.IV.Pickup_TipTriggered = false;
		}
		if (!c.bInAutoIMSBound)
		{
			if ((c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6) || (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 5) || c.IsSqCat(TBitField<96>(_sqcat_knockdown, _sqcat_knockedfacedown, _sqcat_reaction, _sqcat_attack), -1) || (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8 && c.stalkTarget != 0))
				c.IMS_EnableCharacter(false);
			else
				c.IMS_EnableCharacter(true);
		}
	}
	if (!c.Interact_ValidateStatusAndInput() || !c.Interact_DetermineActionType())
		return;
	if (c.bInteract_Investigation && (c.IsCurSequence(c.sIdle) || c.IsCurSequence(c.sIdle_Hurt)) && c.IsCameraActive("Navigation"))
	{
		c.SwitchState(9, true);
		c.InvestigationAction();
	}



	else if (c.bInteract_IMS)
	{
		if (c.bReadyToUseIMS)
		{
			if (c.bAlignToIMS && (c.bHasIMSReq || c.bHasIMSFailSeq))
				c.bIMS_AttemptingToAttach = true;
			else
				c.IMS_Use(c.idIMS, 0);
		}
	}
	else if (c.bInteract_DropTemporary)
	{
		c.IV.SetEquipped(false);
		c.Item_SwitchEquipType(true);
		c.IV.ForceEquip = true;
		c.IV.SelectSlot(c.IV.Selected_LastSlot);
	}
	else if (c.IV.ForceGrab || (c.IV.Grab_ObjectID == 0 && c.ProcessUse(c.bInteract_Pickup || c.bInteract_Trigger, c.IV.Grab_ObjectID, c.IV.Grab_PickupID, c.IV.Grab_VerticalDist, false, 50.0f, false)))
	{
		c.Interact_CheckReachForPickup();
	}
}























// Picks up the object in reach. The player first sees it in the pickup view; when the view has closed, an item
// that is equipped on pickup goes into the inventory. If the item cannot be taken, the player gets a message
// instead. Anyone else takes it at once.
void char_script_Human::Interact_CheckReachForPickup() // FUNCTION: SHH 0x10af0990
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.IV.Grab_ObjectID == 0)
	{
		c.IV.ResetGrabData();
		return;
	}
	if (c.Inventory_IsObjectWaitingForDeletion(c.IV.Grab_ObjectID))
		return;
	c.IV.Grab_EquipType = c.IV.GetEquipType(c.IV.Grab_PickupID);
	if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
	{
		if (!c.Inventory_CanPickup(c.IV.Grab_ObjectID))
		{
			c.Hud_UntriggerTextMessage(TIDStringLiteral("IDS_PICKUP_TAKE"));
			c.Inventory_ShowCantPickupMessage(c.IV.Grab_ObjectID);
			c.IV.ForceGrab = false;
			return;
		}
		if (c.IV.GUI_View_ObjectID == 0)
		{
			c.IV.ForceGrab = true;
			c.IV.GUI_View_ObjectID = c.IV.Grab_ObjectID;
			c.Inventory_ViewPickup(c.IV.GUI_View_ObjectID, true);
			return;
		}
		else if (c.Inventory_IsViewingPickup())
			return;
		if (c.IV.Grab_PickupID != -1 && c.IV.Pickup_EquipOnPickup(c.IV.Grab_PickupID))
		{
			int iObjectID = c.IV.Grab_ObjectID;
			if (iObjectID <= 0)
				iObjectID = c.IV.GUI_View_ObjectID;
			c.Inventory_PackObject(iObjectID);
		}
	}
	else
		c.Interact_EquipPickupFromWorld();
	c.IV.GUI_View_ObjectID = 0;
	c.IV.ForceGrab = false;
	c.IV.ResetGrabData();
}
























































// Takes the object from the world into the inventory and, if it is to be used at once, into the hand and its
// weapon slot. If that fails, the character goes back to the weapon it had before.
void char_script_Human::Interact_EquipPickupFromWorld() // FUNCTION: SHH 0x10af0c50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	bool bSuccess = false;
	if (c.Inventory_GrabPickup(c.IV.Grab_ObjectID, true, false))
	{
		if (!c.IV.Pickup_EquipOnPickup(c.IV.Grab_PickupID))
		{
			bSuccess = true;
		}
		else if (c.IV.Grab_PickupID == c.Inventory_GetPickupID(0))
		{
			bSuccess = true;
			switch (c.IV.Grab_EquipType)
			{
			default:
				ASSERTMSG(0, TString("The equip type of the Pickup being grabbed is invalid."));
				break;
			case 1:
			case 2:
				c.IV.SetMelee(c.IV.Grab_PickupID, false);
				c.IV.SelectSlot(1);
				break;
			case 5:
			case 6:
				c.IV.SetTemporary(c.IV.Grab_PickupID, false);
				c.IV.SelectSlot(3);
				break;
			case 3:
			case 4:
				c.IV.SetRanged(c.IV.Grab_PickupID, false);
				c.IV.SelectSlot(2);
				break;
			}
			c.IV.SetEquipped(true);
			c.Item_SwitchEquipType(false);
		}
		else
		{
			c.Inventory_Drop(false, -1, false);
		}
	}
	if (!bSuccess)
	{
		c.BlendFromCommittedState(-1, -1);
		c.IV.ResetForceData();
		c.IV.Equipping = false;
		c.IV.SelectSlot(c.IV.Selected_LastSlot);
		c.IV.ForceEquip = true;
	}
	c.IV.ResetGrabData();
}































// Returns true if nothing is equipped and an item is selected that could be taken into the hand.
bool char_script_Human::Item_CanEquipSelected() // FUNCTION: SHH 0x10af0f60
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (!c.IV.IsEquipped && c.IV.Selected_PickupID != -1)
		return true;
	return false;
}




// Takes the selected item into the hand. With bPlayAnimation it only asks for it, and the equip controls play
// the clip later. Without it, the item is in the hand at once, but a temporary weapon is not equipped this way.
void char_script_Human::Item_EquipSelected(bool bPlayAnimation) // FUNCTION: SHH 0x10af0fa0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (!bPlayAnimation && !c.Item_IsSelectedInHand())
	{
		c.IV.ReEquip_InStalk = false;
		c.IV.ReEquip_InPrecision = false;
		c.IV.EquipTemporary = false;
		c.IV.EquipRanged = false;
		c.IV.EquipMelee = false;
		if (c.Item_IsTempSelected())
		{
			// RULE-EXCEPTION: R17, retail tests the inline result and jumps over an empty then-branch (je else; jmp next)
		}
		else
		{
			c.Inventory_EquipID(c.IV.Selected_PickupID, true, 0, 0);
			if (c.IsCurSequence(sq_idx_Knife_Idle_ToStalk) || c.IsCurSequence(sq_idx_Pipe_Idle_ToStalk) || c.IsCurSequence(sq_idx_Saw_Idle_ToStalk))
				c.Blend(c.sIdle_ToStalk, 1, 10, true);
		}
	}
	c.IV.ForceEquip = bPlayAnimation;
}




// Puts away the item in the hand. For a temporary weapon it only empties the temporary slot: the drop has no
// effect, because it is requested without overrideCanDrop. With bPlayAnimation it only asks for it, and the
// equip controls play the clip later.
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






// Updates everything about the item in the hand for this tick: status, target, reticle, accuracy and weapon
// state.
void char_script_Human::Item_ProcessControls() // FUNCTION: SHH 0x10af1160
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	c.Item_UpdateEquipmentStatus();
	c.Item_UpdateTarget();
	c.Ranged_UpdateReticule();
	c.Ranged_UpdateAccuracy();
	c.Item_UpdateWeaponState();
}












// Refreshes the flags that say whether the character is fighting, equipping, packing, aiming, firing or
// reloading, and which weapons it owns.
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









// Runs the weapon through its states: ready, firing, reloading and equipping. Only the ready state takes new
// input, and not during fully committed sequences. Reloading and equipping also lower the accuracy. Does
// nothing during a dialogue.
void char_script_Human::Item_UpdateWeaponState() // FUNCTION: SHH 0x10af12a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.Dialogue_IsActive())
		return;
	c.Ranged_UpdateAutomaticFireRate();
	switch (c.IV.State)
	{
	case STATE_Ready:
		if (!c.IsSqCat(1, -1) || (!c.Item_IsRangedInHand() && c.IsCurSequence(c.sIdle_ToStalk)))
		{
			c.Item_ProcessEquipControls();
			c.Ranged_ProcessControls();
		}
		break;
	case STATE_Firing:
		c.IV.FireTimer = c.IV.Selected_FireDelay;
		if (c.Ranged_HandleWeaponFire())
		{
			int iRecoil = c.Item_IsFullAutoInHand() ? 1 : 3;
			c.Ranged_IncrementInaccuracy(c.IV.RecoilTimer, iRecoil);
		}
		if (!c.IV.Firing)
			c.IV.State = STATE_Ready;
		break;
	case STATE_Reloading:
		c.Ranged_IncrementInaccuracy(c.IV.RecoilTimer, 4);
		if (!c.IV.Reloading)
			c.IV.State = STATE_Ready;
		break;
	case STATE_Equipping:
		c.Ranged_IncrementInaccuracy(c.IV.RecoilTimer, 2);
		if (!c.IV.Equipping && !c.IV.Packing)
			c.IV.State = STATE_Ready;
		break;
	}
}

























// Sets the point that the weapon aims at: the targeted bone of the stalk target. Without one it is the place
// where the AI last saw its target, or for the player a point 500 units in front of the camera.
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










// Changes the weapon when the combat wheel or the script asks for it. A weapon in the hand is packed first, and
// it is remembered whether to equip the next one again in the stalk or aiming state. Without a request, it
// makes sure that the selected weapon matches the one in the hand.
void char_script_Human::Item_ProcessEquipControls() // FUNCTION: SHH 0x10af1580
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.AI_GetCharClass() == CHARCLASS_Alex && c.Player_Controlled() && !c.IV.IsBusy() && c.tCoughTimer.time == 0.0f)
	{
		bool bEquipPickup = false;
		if (c.IV.GUI_Use_PickupID != -1)
		{
			c.Inventory_UsePackedItem(c.IV.GUI_Use_PickupID);
			c.IV.GUI_Use_PickupID = -1;
		}
		else if (c.IV.Pickup_IsEquippable(c.IV.GUI_Equip_PickupID))
		{
			bEquipPickup = true;
			if (c.IV.Pickup_IsMelee(c.IV.GUI_Equip_PickupID))
				c.IV.GUI_SetMelee();
			else
				c.IV.GUI_SetRanged();
			c.IV.GUI_Equip_PickupID = -1;
		}
		if (bEquipPickup)
		{
			c.IV.ForcePack = true;
			c.IV.UpdateIDsToInventory();
		}
	}
	bool bMeleeSelected = (c.IV.EquipMelee || c.IV.ForceMelee) && c.IV.CanSelectSlot(1) ? true : false;
	bool bRangedSelected = (c.IV.EquipRanged || c.IV.ForceRanged) && c.IV.CanSelectSlot(2) ? true : false;
	bool bTempSelected = (c.IV.EquipTemporary || c.IV.ForceTemporary) && c.IV.CanSelectSlot(3) ? true : false;
	bool bChangeSlot = bMeleeSelected || bRangedSelected || bTempSelected ? true : false;
	bool bIsUnequipped = !c.IV.IsEquipped && bChangeSlot ? true : false;
	bool bWantsEquip = !c.IV.IsEquipped && (bChangeSlot || c.IV.ReEquip_InPrecision || c.IV.ReEquip_InStalk || c.IV.ForceEquip) && !c.IV.ForceGrab ? true : false;
	bool bPack = c.IV.IsEquipped && c.IV.ForcePack ? true : false;
	bool bSwitchRequested = c.IV.IsEquipped && (bChangeSlot || (bPack && ((c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8) || (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6) || c.IV.Selected_Slot == 3))) ? true : false;
	if (bWantsEquip || bPack || bSwitchRequested)
	{
		c.IV.State = STATE_Equipping;
		c.IV.SetEquipped(bWantsEquip);
		if (bWantsEquip)
			c.IV.ForceFire = bRangedSelected && c.gbCommand_WasOn(24, 10, 0, 2) && !(c.giCommand_On(10, 0) > 0);
		else if (bSwitchRequested)
		{
			c.IV.ReEquip_InPrecision = c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6;
			c.IV.ReEquip_InStalk = c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8;
		}
		if (!bIsUnequipped)
		{
			c.Item_SwitchEquipType(true);
			if (!c.IV.IsEquipped)
				return;
		}
		if (bMeleeSelected)
			c.IV.SelectSlot(1);
		else if (bRangedSelected)
			c.IV.SelectSlot(2);
		else if (bTempSelected)
			c.IV.SelectSlot(3);
		if (bIsUnequipped)
			c.Item_SwitchEquipType(true);
	}
	else if (!c.IV.InEquipSwitch && !c.IV.IsBusy() && c.tCoughTimer.time == 0.0f && c.IV.Current_PickupID != c.IV.Selected_PickupID)
		c.Item_SwitchEquipTypeImmediate(c.IV.Current_PickupID);
}









































































// Puts a weapon into the hand at once, without a clip, and selects its slot: ranged, melee or temporary. An ID
// of -1 does nothing.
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








// Carries out a change between equipped and not equipped. With bPlayAnimation it plays the clip that packs the
// old weapon, the drop clip of a temporary one, or the clip that draws the new one. The animations of moving
// and aiming are changed to suit the weapon in both cases.
void char_script_Human::Item_SwitchEquipType(bool bPlayAnimation) // FUNCTION: SHH 0x10af1dd0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (!c.IV.IsEquipped)
	{
		if (bPlayAnimation)
		{
			c.IV.InEquipSwitch = true;
			c.IV.ForcePack = false;
			if (c.IV.Selected_Slot == 3)
			{
				if (c.IV.Selected_EquipType == 5)
					c.Blend(sq_idx_One_Handed_Drop, 0, 10, false);
				else
					c.Blend(sq_idx_Two_Handed_Drop, 0, 10, false);
				c.IV.PackPtr = c.GetSeqPtrAtSlot(0);
			}
			else
			{
				if (c.IsLayeredSequencePlaying(1, true, -1))
					c.StopLayeredSequence(1, 10);
				if (c.Item_IsWeaponInHand(1, -1) || c.bDisablePackEquipAnims)
					c.Item_UnequipSelected(false);
				else
				{
					c.TweenLayer(sq_idx_Pistol_Pack, 1, 0, 10, 20, false);
					c.IV.PackPtr = c.GetSeqPtrAtSlot(1);
				}
			}
		}
		if (c.IV.Current_EquipType != 0)
		{
			c.IV.Current_EquipType = 0;
			c.Item_SwitchToBareHands();
		}
	}
	else
	{
		c.IV.UpdateSelectedToInventory();
		if (c.IV.Current_EquipType != c.IV.Selected_EquipType)
		{
			c.IV.Current_EquipType = c.IV.Selected_EquipType;
			switch (c.IV.Selected_EquipType)
			{
			case 1:
			case 2:
			case 5:
			case 6:
				c.Item_SwitchToMelee();
				break;
			case 3:
			case 4:
				c.Item_SwitchToRanged();
				break;
			}
			if (bPlayAnimation && !c.Item_IsSelectedInHand())
			{
				c.IV.InEquipSwitch = false;
				c.IV.ForceEquip = false;
				if (c.IV.Selected_PickupID == c.IV.BareHands_ID || c.bDisablePackEquipAnims)
					c.Item_EquipSelected(false);
				else
				{
					if (c.IsLayeredSequencePlaying(1, true, -1))
						c.StopLayeredSequence(1, 10);
					c.TweenLayer(sq_idx_Pistol_Equip, 1, 0, 10, 10, false);
				}
			}
			c.Item_PlayEquipSFX();
		}
	}
}





















// Plays the equip sound of the weapon in the hand, and starts the idling engine of the saw or stops it if the
// saw is not held. Upgraded guns have their own sound. Does nothing in the first quarter of a second of game
// time.
void char_script_Human::Item_PlayEquipSFX() // FUNCTION: SHH 0x10af2080
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.IsFirstFrame())
		return;
	if (!c.Item_IsWeaponInHand(6, -1))
	{
		c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER);
		c.SoundStop(c.sfxSawIdleLoop);
		c.bSawIdleFXStarted = false;
	}
	c.SoundStop(c.sfxEquip_Knife);
	c.SoundStop(c.sfxEquip_Pipe);
	c.SoundStop(c.sfxEquip_Axe);
	c.SoundStop(c.sfxEquip_Saw);
	c.SoundStop(c.sfxEquip_PistolUpg);
	c.SoundStop(c.sfxEquip_Pistol);
	c.SoundStop(c.sfxEquip_ShotgunUpg);
	c.SoundStop(c.sfxEquip_Shotgun);
	c.SoundStop(c.sfxEquip_RifleUpg);
	c.SoundStop(c.sfxEquip_Rifle);
	c.SoundStop(c.sfxEquip_Laser);
	if (c.Item_IsWeaponInHand(2, -1))
		c.SoundPlay(c.sfxEquip_Knife, 1.0f);
	else if (c.Item_IsWeaponInHand(4, -1))
		c.SoundPlay(c.sfxEquip_Pipe, 1.0f);
	else if (c.Item_IsWeaponInHand(5, -1) || c.Item_IsWeaponInHand(7, -1))
		c.SoundPlay(c.sfxEquip_Axe, 1.0f);
	else if (c.Item_IsWeaponInHand(6, -1))
	{
		c.SoundPlay(c.sfxEquip_Saw, 1.0f);
		if (c.Item_IsWeaponInHand(6, -1))
			c.SoundPlay(c.sfxSawIdleLoop, 1.0f);
		c.bSawIdleFXStarted = true;
		if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
			c.PlayRumble("SawEquip", 0.0f, 0.0f, 0.0f, false, 60.0f);
	}
	else if (c.Item_IsWeaponInHand(8, -1))
	{
		if (c.Inventory_IsHeldWeaponUpgraded(0))
			c.SoundPlay(c.sfxEquip_PistolUpg, 1.0f);
		else
			c.SoundPlay(c.sfxEquip_Pistol, 1.0f);
	}
	else if (c.Item_IsWeaponInHand(9, -1))
	{
		if (c.Inventory_IsHeldWeaponUpgraded(0))
			c.SoundPlay(c.sfxEquip_ShotgunUpg, 1.0f);
		else
			c.SoundPlay(c.sfxEquip_Shotgun, 1.0f);
	}
	else if (c.Item_IsWeaponInHand(10, -1))
	{
		if (c.Inventory_IsHeldWeaponUpgraded(0))
			c.SoundPlay(c.sfxEquip_RifleUpg, 1.0f);
		else
			c.SoundPlay(c.sfxEquip_Rifle, 1.0f);
	}
	else if (c.Item_IsWeaponInHand(11, -1))
		c.SoundPlay(c.sfxEquip_Laser, 1.0f);
}















// Replaces the aiming, firing, equip and reload clips by those of the selected gun. The rifle shares most of
// them with the shotgun; any other gun uses the pistol clips.
void char_script_Human::Item_SwitchToRanged() // FUNCTION: SHH 0x10af24a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.IV.Selected_PickupID == c.IV.Shotgun_ID)
	{
		c.OverrideSequence(c.sOmni_Precision, sq_idx_Shotgun_Aim_OmniNav);
		c.OverrideSequence(c.sTurnL_Precision, sq_idx_Shotgun_Aim_TurnL);
		c.OverrideSequence(c.sTurnR_Precision, sq_idx_Shotgun_Aim_TurnR);
		c.OverrideSequence(sq_idx_Pistol_Fire, sq_idx_Shotgun_Fire);
		c.OverrideSequence(sq_idx_Pistol_AimBlend, sq_idx_Shotgun_AimBlend);
		c.OverrideSequence(sq_idx_Pistol_Equip, sq_idx_Shotgun_Equip);
		c.OverrideSequence(sq_idx_Pistol_Pack, sq_idx_Shotgun_Pack);
		c.OverrideSequence(sq_idx_Pistol_Reload_1st, sq_idx_Shotgun_Reload_1st);
		c.OverrideSequence(sq_idx_Pistol_Reload_3rd, sq_idx_Shotgun_Reload_3rd);
	}
	else if (c.IV.Selected_PickupID == c.IV.Rifle_ID)
	{
		c.OverrideSequence(c.sOmni_Precision, sq_idx_Shotgun_Aim_OmniNav);
		c.OverrideSequence(c.sTurnL_Precision, sq_idx_Shotgun_Aim_TurnL);
		c.OverrideSequence(c.sTurnR_Precision, sq_idx_Shotgun_Aim_TurnR);
		c.OverrideSequence(sq_idx_Pistol_Fire, sq_idx_Rifle_Fire);
		c.OverrideSequence(sq_idx_Pistol_AimBlend, sq_idx_Shotgun_AimBlend);
		c.OverrideSequence(sq_idx_Pistol_Equip, sq_idx_Shotgun_Equip);
		c.OverrideSequence(sq_idx_Pistol_Pack, sq_idx_Shotgun_Pack);
		c.OverrideSequence(sq_idx_Pistol_Reload_1st, sq_idx_Rifle_Reload_1st);
		c.OverrideSequence(sq_idx_Pistol_Reload_3rd, sq_idx_Rifle_Reload_3rd);
	}
	else
	{
		c.RestoreOverriddenSequence(c.sOmni_Precision);
		c.RestoreOverriddenSequence(c.sTurnL_Precision);
		c.RestoreOverriddenSequence(c.sTurnR_Precision);
		c.RestoreOverriddenSequence(sq_idx_Pistol_Fire);
		c.RestoreOverriddenSequence(sq_idx_Pistol_AimBlend);
		c.RestoreOverriddenSequence(sq_idx_Pistol_Equip);
		c.RestoreOverriddenSequence(sq_idx_Pistol_Pack);
		c.RestoreOverriddenSequence(sq_idx_Pistol_Reload_1st);
		c.RestoreOverriddenSequence(sq_idx_Pistol_Reload_3rd);
	}
	c.Item_UpdateWeaponOverrides(5);
}















// Replaces the equip, pack and stalking clips by those of the selected melee weapon. Axe and sword use the pipe
// clips. Any other item gets the bare-hands equip and pack clips and leaves the stalking clips alone.
void char_script_Human::Item_SwitchToMelee() // FUNCTION: SHH 0x10af2750
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.IV.Selected_PickupID == c.IV.LargeKnife_ID || c.IV.Selected_PickupID == c.IV.Dagger_ID)
	{
		c.OverrideSequence(sq_idx_Pistol_Equip, sq_idx_Knife_Equip);
		c.OverrideSequence(sq_idx_Pistol_Pack, sq_idx_Knife_Pack);
		c.OverrideSequence(c.sOmni_Stalk, sq_idx_Knife_Omni_Stalk);
		c.OverrideSequence(c.sTurnL_Stalk, sq_idx_Knife_TurnL_Stalk);
		c.OverrideSequence(c.sTurnR_Stalk, sq_idx_Knife_TurnR_Stalk);
	}
	else if (c.IV.Selected_PickupID == c.IV.Saw_ID)
	{
		c.OverrideSequence(sq_idx_Pistol_Equip, sq_idx_Saw_Equip);
		c.OverrideSequence(sq_idx_Pistol_Pack, sq_idx_Saw_Pack);
		c.OverrideSequence(c.sOmni_Stalk, sq_idx_Saw_Omni_Stalk);
		c.OverrideSequence(c.sTurnL_Stalk, sq_idx_Saw_TurnL_Stalk);
		c.OverrideSequence(c.sTurnR_Stalk, sq_idx_Saw_TurnR_Stalk);
	}
	else if (c.IV.Selected_PickupID == c.IV.Pipe_ID || c.IV.Selected_PickupID == c.IV.Axe_ID || c.IV.Selected_PickupID == c.IV.Sword_ID)
	{
		c.OverrideSequence(sq_idx_Pistol_Equip, sq_idx_Pipe_Equip);
		c.OverrideSequence(sq_idx_Pistol_Pack, sq_idx_Pipe_Pack);
		c.OverrideSequence(c.sOmni_Stalk, sq_idx_Pipe_Omni_Stalk);
		c.OverrideSequence(c.sTurnL_Stalk, sq_idx_Pipe_TurnL_Stalk);
		c.OverrideSequence(c.sTurnR_Stalk, sq_idx_Pipe_TurnR_Stalk);
	}
	else
	{
		c.OverrideSequence(sq_idx_Pistol_Equip, sq_idx_BareHands_Equip);
		c.OverrideSequence(sq_idx_Pistol_Pack, sq_idx_BareHands_Pack);
	}
	c.Item_UpdateWeaponOverrides(5);
}





















// Restores the original equip, pack and stalking clips when no weapon is in the hand.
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









// Swaps the idle, look, walk and turn animations for the set that fits the equipped weapon, or restores the
// unarmed set. Then blends to the new version of the current animation over iTweenFrames, or, when pack and
// equip animations are disabled, only sets a flag and leaves the blend to the current state (idle, walking,
// stalking or aiming).
void char_script_Human::Item_UpdateWeaponOverrides(int iTweenFrames) // FUNCTION: SHH 0x10af2a30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	short sBaseSeq = c.GetBaseSeqIndex();
	switch (c.IV.Current_EquipType)
	{
	case 0:
		c.RestoreOverriddenSequence(c.sIdle);
		c.RestoreOverriddenSequence(c.sIdle_Look);
		c.RestoreOverriddenSequence(c.sOmni_NavF);
		c.RestoreOverriddenSequence(c.sOmni_NavB);
		c.RestoreOverriddenSequence(c.sTurnL);
		c.RestoreOverriddenSequence(c.sTurnR);
		break;
	case 1:
	case 5:
		c.OverrideSequence(c.sIdle, sq_idx_Knife_Idle);
		c.OverrideSequence(c.sIdle_Look, sq_idx_Knife_Idle_Look);
		c.OverrideSequence(c.sIdle_ToStalk, sq_idx_Knife_Idle_ToStalk);
		c.OverrideSequence(c.sIdle_FromStalk, sq_idx_Knife_Idle_FromStalk);
		c.OverrideSequence(c.sOmni_NavF, sq_idx_Knife_OmniNavF);
		c.OverrideSequence(c.sOmni_NavB, sq_idx_Knife_OmniNavB);
		c.OverrideSequence(c.sTurnL, sq_idx_Knife_TurnL);
		c.OverrideSequence(c.sTurnR, sq_idx_Knife_TurnR);
		break;
	case 2:
	case 6:
		if (c.IV.Selected_PickupID == c.IV.Saw_ID)
		{
			c.OverrideSequence(c.sIdle, sq_idx_Saw_Idle);
			c.OverrideSequence(c.sIdle_Look, sq_idx_Saw_Idle_Look);
			c.OverrideSequence(c.sIdle_ToStalk, sq_idx_Saw_Idle_ToStalk);
			c.OverrideSequence(c.sIdle_FromStalk, sq_idx_Saw_Idle_FromStalk);
			c.OverrideSequence(c.sOmni_NavF, sq_idx_Saw_OmniNavF);
			c.OverrideSequence(c.sOmni_NavB, sq_idx_Saw_OmniNavB);
			c.OverrideSequence(c.sTurnL, sq_idx_Saw_TurnL);
			c.OverrideSequence(c.sTurnR, sq_idx_Saw_TurnR);
		}
		else if (c.IV.Selected_PickupID == c.IV.Sword_ID)
		{
			c.OverrideSequence(c.sIdle, sq_idx_Knife_Idle);
			c.OverrideSequence(c.sIdle_Look, sq_idx_Knife_Idle_Look);
			c.OverrideSequence(c.sIdle_ToStalk, sq_idx_Pipe_Idle_ToStalk);
			c.OverrideSequence(c.sIdle_FromStalk, sq_idx_Pipe_Idle_FromStalk);
			c.OverrideSequence(c.sOmni_NavF, sq_idx_Knife_OmniNavF);
			c.OverrideSequence(c.sOmni_NavB, sq_idx_Knife_OmniNavB);
			c.OverrideSequence(c.sTurnL, sq_idx_Knife_TurnL);
			c.OverrideSequence(c.sTurnR, sq_idx_Knife_TurnR);
		}
		else
		{
			c.OverrideSequence(c.sIdle, sq_idx_Pipe_Idle);
			c.OverrideSequence(c.sIdle_Look, sq_idx_Pipe_Idle_Look);
			c.OverrideSequence(c.sIdle_ToStalk, sq_idx_Pipe_Idle_ToStalk);
			c.OverrideSequence(c.sIdle_FromStalk, sq_idx_Pipe_Idle_FromStalk);
			c.OverrideSequence(c.sOmni_NavF, sq_idx_Pipe_OmniNavF);
			c.OverrideSequence(c.sOmni_NavB, sq_idx_Pipe_OmniNavB);
			c.OverrideSequence(c.sTurnL, sq_idx_Pipe_TurnL);
			c.OverrideSequence(c.sTurnR, sq_idx_Pipe_TurnR);
		}
		break;
	case 3:
		c.OverrideSequence(c.sIdle, sq_idx_Pistol_Idle);
		c.OverrideSequence(c.sIdle_Look, sq_idx_Pistol_Idle_Look);
		c.OverrideSequence(c.sIdle_ToStalk, sq_idx_Pistol_Idle_ToStalk);
		c.OverrideSequence(c.sIdle_FromStalk, sq_idx_Pistol_Idle_FromStalk);
		c.OverrideSequence(c.sOmni_NavF, sq_idx_Pistol_OmniNavF);
		c.OverrideSequence(c.sOmni_NavB, sq_idx_Pistol_OmniNavB);
		c.OverrideSequence(c.sTurnL, sq_idx_Pistol_TurnL);
		c.OverrideSequence(c.sTurnR, sq_idx_Pistol_TurnR);
		break;
	case 4:
		if (c.IV.Selected_PickupID == c.IV.Shotgun_ID || c.IV.Selected_PickupID == c.IV.Rifle_ID)
		{
			c.OverrideSequence(c.sIdle, sq_idx_Shotgun_Idle);
			c.OverrideSequence(c.sIdle_Look, sq_idx_Shotgun_Idle_Look);
			c.OverrideSequence(c.sIdle_ToStalk, sq_idx_Shotgun_Idle_ToStalk);
			c.OverrideSequence(c.sIdle_FromStalk, sq_idx_Shotgun_Idle_FromStalk);
			c.OverrideSequence(c.sOmni_NavF, sq_idx_Shotgun_OmniNavF);
			c.OverrideSequence(c.sOmni_NavB, sq_idx_Shotgun_OmniNavB);
			c.OverrideSequence(c.sTurnL, sq_idx_Shotgun_TurnL);
			c.OverrideSequence(c.sTurnR, sq_idx_Shotgun_TurnR);
		}
	}
	if (c.bDisablePackEquipAnims)
		c.bNeedStateEquipTrans = true;
	else
	{
		int iCurrentTick = c.Sequence_GetTick(0);
		c.Blend(sBaseSeq, iCurrentTick, iTweenFrames, true);
	}
}


















































// Returns true while a weapon is being drawn on layer 1, or while one of the six pickup animations plays. The
// other weapons' equip animations replace Pistol_Equip, so testing that one is enough.
bool char_script_Human::Item_IsEquipping() // FUNCTION: SHH 0x10af30d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	const bool bEquippingFromInventory = c.IsLayeredSequencePlaying(1, false, sq_idx_Pistol_Equip);
	const bool bEquippingFromWorld = c.IsCurSequence(c.GetSeqPtr(sq_idx_One_Handed_Pickup_High)) || c.IsCurSequence(c.GetSeqPtr(sq_idx_One_Handed_Pickup_Table)) || c.IsCurSequence(c.GetSeqPtr(sq_idx_One_Handed_Pickup_Ground)) || c.IsCurSequence(c.GetSeqPtr(sq_idx_Two_Handed_Pickup_High)) || c.IsCurSequence(c.GetSeqPtr(sq_idx_Two_Handed_Pickup_Table)) || c.IsCurSequence(c.GetSeqPtr(sq_idx_Two_Handed_Pickup_Ground));
	return bEquippingFromInventory || bEquippingFromWorld;
}









// Returns true while the pack animation plays, as the main sequence or on layer 1. Has a side effect: with
// PackTweenOut set, a pack on layer 1 is cut short when a weapon is due to be equipped again.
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






// Returns true if an equipped weapon is ready to fire: no shot, equip or pack in progress, the fire timer at 0
// and no blending on animation slots 0, 1 and 7. Whether the character really aims is not checked.
bool char_script_Human::Item_IsAiming() // FUNCTION: SHH 0x10af3410
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	return c.IV.IsEquipped && !c.IV.Firing && c.IV.FireTimer == 0 && !c.IV.Equipping && !c.IV.Packing && !c.SlotIsTweening(0) && !c.SlotIsTweening(1) && !c.SlotIsTweening(7);
}




// Returns true while a recoil animation plays in any animation slot, such as layer 7, where Ranged_Fire starts
// the firing clip. The second test, for layer 1 alone, adds nothing.
bool char_script_Human::Item_IsFiring() // FUNCTION: SHH 0x10af34b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	return c.IsSqCat(_sqcat_recoil, -1) || c.IsSqCat(_sqcat_recoil, 1);
}




// Returns true while a reload animation, third-person or first-person, plays on layer 1.
bool char_script_Human::Item_IsReloading() // FUNCTION: SHH 0x10af3500
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	return c.IsLayeredSequencePlaying(1, false, sq_idx_Pistol_Reload_3rd) || c.IsLayeredSequencePlaying(1, false, sq_idx_Pistol_Reload_1st);
}






// Returns true if the character holds any item. The bare-hands pickup counts as an item here.
bool char_script_Human::Item_IsAnythingInHand() // FUNCTION: SHH 0x10af3560
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	return c.Inventory_GetPickupID(0) != -1 || c.Inventory_GetPickupID(0) == c.IV.BareHands_ID;
}




// Returns true if the item in hand is the one that is selected in the inventory.
bool char_script_Human::Item_IsSelectedInHand() // FUNCTION: SHH 0x10af35b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	return c.Inventory_GetPickupID(0) == c.IV.Selected_PickupID;
}





// Returns true if the selected item is a one-handed temporary weapon (equip type 5).
bool char_script_Human::Item_Is1HTempSelected() // FUNCTION: SHH 0x10af35e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk3 = c.IV.Selected_PickupID;
	return c.IV.pMe->Weapon_GetEquipType(unk3) == 5;
}



// Returns true if the selected item is a two-handed temporary weapon (equip type 6).
bool char_script_Human::Item_Is2HTempSelected() // FUNCTION: SHH 0x10af3620
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk3 = c.IV.Selected_PickupID;
	return c.IV.pMe->Weapon_GetEquipType(unk3) == 6;
}




// Returns true if the item in hand is a one-handed temporary weapon (equip type 5).
bool char_script_Human::Item_Is1HTempInHand() // FUNCTION: SHH 0x10af3660
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk3 = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(unk3) == 5;
}



// Returns true if the item in hand is a two-handed temporary weapon (equip type 6).
bool char_script_Human::Item_Is2HTempInHand() // FUNCTION: SHH 0x10af36a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk3 = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(unk3) == 6;
}




// Returns true if the item in hand is a one-handed melee weapon (equip type 1).
bool char_script_Human::Item_Is1HMeleeInHand() // FUNCTION: SHH 0x10af36e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int bUnk = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(bUnk) == 1;
}



// Returns true if the item in hand is a two-handed melee weapon (equip type 2).
bool char_script_Human::Item_Is2HMeleeInHand() // FUNCTION: SHH 0x10af3720
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk3 = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(unk3) == 2;
}




// Returns true if the item in hand is a one-handed firearm (equip type 3).
bool char_script_Human::Item_Is1HRangedInHand() // FUNCTION: SHH 0x10af3760
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk3 = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(unk3) == 3;
}



// Returns true if the item in hand is a two-handed firearm (equip type 4).
bool char_script_Human::Item_Is2HRangedInHand() // FUNCTION: SHH 0x10af37a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	int unk3 = c.Inventory_GetPickupID(0);
	return c.IV.pMe->Weapon_GetEquipType(unk3) == 4;
}




// Returns true if the item in hand is the shotgun. The rifle does not count.
bool char_script_Human::Item_IsShotgunInHand() // FUNCTION: SHH 0x10af37e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	return c.Inventory_GetPickupID(0) == c.IV.Shotgun_ID;
}




// Returns true if the weapon in hand can fire automatically.
bool char_script_Human::Item_IsFullAutoInHand() // FUNCTION: SHH 0x10af3810
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	return c.Weapon_CanInHandAutoFire();
}



// Returns true if a character holds the given weapon: 1 bare hands, 2 large knife, 3 dagger, 4 pipe, 5 axe, 6
// saw, 7 sword, 8 pistol, 9 shotgun, 10 rifle, 11 laser. An iTarget of -1 means this character, a positive one
// is another character's ID, and 0 always gives false.
bool char_script_Human::Item_IsWeaponInHand(int iWeaponType, int iTarget) // FUNCTION: SHH 0x10af3830
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	const bool bOtherTarget = iTarget > 0;
	if (iTarget == 0 || (bOtherTarget ? !c.Weapon_IsAnythingHeld(iTarget) : !c.Weapon_IsAnythingHeld(-1)))
		return false;
	bool bWeaponInHand = false;
	int iHeldPickupID = bOtherTarget ? c.Inventory_GetPickupID(iTarget) : c.Inventory_GetPickupID(0);
	switch (iWeaponType)
	{
	case 1:
		bWeaponInHand = iHeldPickupID == c.IV.BareHands_ID;
		break;
	case 2:
		bWeaponInHand = iHeldPickupID == c.IV.LargeKnife_ID;
		break;
	case 3:
		bWeaponInHand = iHeldPickupID == c.IV.Dagger_ID;
		break;
	case 4:
		bWeaponInHand = iHeldPickupID == c.IV.Pipe_ID;
		break;
	case 5:
		bWeaponInHand = iHeldPickupID == c.IV.Axe_ID;
		break;
	case 6:
		bWeaponInHand = iHeldPickupID == c.IV.Saw_ID;
		break;
	case 7:
		bWeaponInHand = iHeldPickupID == c.IV.Sword_ID;
		break;
	case 8:
		bWeaponInHand = iHeldPickupID == c.IV.Pistol_ID;
		break;
	case 9:
		bWeaponInHand = iHeldPickupID == c.IV.Shotgun_ID;
		break;
	case 10:
		bWeaponInHand = iHeldPickupID == c.IV.Rifle_ID;
		break;
	case 11:
		bWeaponInHand = iHeldPickupID == c.IV.Laser_ID;
		break;
	}
	return bWeaponInHand;
}
// Turns a valve by button mashing. Without presses the turn stops, then valve and gate run backwards.
void char_script_Human::Valve_TurnStruggle() // FUNCTION: SHH 0x10af3a20
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	float rSpeed = c.Anim_GetSpeed(0);
	if (!c.gbCommand_WasOn(5, 10, 0, 2))
		rSpeed -= 0.35f;
	else if (c.gbCommand_WasOn(5, 0, 0, 2))
		rSpeed += 0.15f;
	if (rSpeed < 0.0f)
		rSpeed = 0.0f;
	if (rSpeed >= 0.0f)
		c.Anim_SetSpeed(rSpeed, 0);
	if (c.Anim_GetSpeed(0) <= 0.0f)
	{
		if (c.IsCurSequence(sq_idx_ValveTurnMash_Rotate))
		{
			c.Trans(sq_idx_ValveTurnMash_RotateReverse, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
			c.IMS_NotifyTrans(sq_idx_ValveTurnMash_RotateReverse);
			c.IMS_LinkedMeshAnimation("LargeMetalGate", true);
		}
		else if (c.IsCurSequence(sq_idx_ValveTurnMash_Rotate2))
		{
			c.Trans(sq_idx_ValveTurnMash_Rotate2Reverse, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
			c.IMS_NotifyTrans(sq_idx_ValveTurnMash_Rotate2Reverse);
			c.IMS_LinkedMeshAnimation("LargeMetalGate", true);
		}
		else
		{
			c.Trans(sq_idx_ValveTurnMash_Rotate3Reverse, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
			c.IMS_NotifyTrans(sq_idx_ValveTurnMash_Rotate3Reverse);
			c.IMS_LinkedMeshAnimation("LargeMetalGate", true);
		}
	}
	if (c.gbCommand_WasOn(6, 5, 0, 2))
	{
		c.IMS_Interrupt();
		c.Blend(sq_idx_ValveTurnMash_Out, 0, 10, false);
	}
}




// Button mashing while the valve spins back: presses slow it down until it stops and turns forward again.
// Without presses it spins back ever faster. The dodge button (command 6) ends the interaction.
void char_script_Human::Valve_TurnStruggleReverse() // FUNCTION: SHH 0x10af3c50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	float rSpeed = c.Anim_GetSpeed(0);
	if (!c.gbCommand_WasOn(5, 10, 0, 2))
		rSpeed += 0.35f;
	else if (c.gbCommand_WasOn(5, 0, 0, 2))
		rSpeed -= 0.25f;
	if (rSpeed < 0.0f)
		rSpeed = 0.0f;
	if (rSpeed >= 0.0f)
		c.Anim_SetSpeed(rSpeed, 0);
	if (c.Anim_GetSpeed(0) <= 0.0f)
	{
		if (c.IsCurSequence(sq_idx_ValveTurnMash_RotateReverse))
		{
			c.Trans(sq_idx_ValveTurnMash_Rotate, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
			c.IMS_NotifyTrans(sq_idx_ValveTurnMash_Rotate);
			c.IMS_LinkedMeshAnimation("LargeMetalGate", false);
		}
		else if (c.IsCurSequence(sq_idx_ValveTurnMash_Rotate2Reverse))
		{
			c.Trans(sq_idx_ValveTurnMash_Rotate2, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
			c.IMS_NotifyTrans(sq_idx_ValveTurnMash_Rotate2);
			c.IMS_LinkedMeshAnimation("LargeMetalGate", false);
		}
		else
		{
			c.Trans(sq_idx_ValveTurnMash_Rotate3, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
			c.IMS_NotifyTrans(sq_idx_ValveTurnMash_Rotate3);
			c.IMS_LinkedMeshAnimation("LargeMetalGate", false);
		}
	}
	if (c.gbCommand_WasOn(6, 5, 0, 2))
	{
		c.IMS_Interrupt();
		c.Blend(sq_idx_ValveTurnMash_Out, 0, 10, false);
	}
}









// Starts the out-of-breath sound for the player's character while he runs, once the current animation has
// played for 52 ticks. Does nothing while the sound is still playing.
void char_script_Human::PlayBreathingSounds() // FUNCTION: SHH 0x10af3e80
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Human);
	if (c.Sequence_GetTick(0) >= 52 && c.Player_Controlled() && c.GetID() == c.GetPlayerID() && c.nav_State == RUNNING && !c.SoundIsPlaying(c.sfxAlexBreath_Run))
		c.SoundPlay(c.sfxAlexBreath_Run, 0.2f);
}


// FUNCTION: SHH 0x10afaae0 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Human@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10afab10 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Human@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10afab90 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Human@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10afabc0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Human@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x10afd100 ??_G?$TScriptStateImpl@Uchar_script_Human@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x10afd140 ??$rtti_cast@Uchar_script_BloodBoss@@@@YAPAUchar_script_BloodBoss@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10afd1b0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Human@@@scripting@@UAEPAUTScriptCharacter@2@XZ
// FUNCTION: SHH 0x10afa950 ?Init@?$TScriptState_idle@Uchar_script_Human@@@@UAEXXZ
// FUNCTION: SHH 0x10afa970 ?Enter@?$TScriptState_idle@Uchar_script_Human@@@@UAEXXZ
// FUNCTION: SHH 0x10afa9d0 ?Exit@?$TScriptState_idle@Uchar_script_Human@@@@UAEXXZ
// FUNCTION: SHH 0x10afa9f0 ?SetAnim@?$TScriptState_idle@Uchar_script_Human@@@@UAEXXZ
// FUNCTION: SHH 0x10afaa40 ?ScoreControl@?$TScriptState_idle@Uchar_script_Human@@@@UAE_NXZ
// FUNCTION: SHH 0x10afaa60 ?ExecuteNavigation@?$TScriptState_idle@Uchar_script_Human@@@@UAEXM@Z
// FUNCTION: SHH 0x10afaaa0 ?ExecuteMoves@?$TScriptState_idle@Uchar_script_Human@@@@UAEXM@Z
// FUNCTION: SHH 0x10afaac0 ?DuringCommitted@?$TScriptState_idle@Uchar_script_Human@@@@UAEXM@Z
// FUNCTION: SHH 0x10afd000 ??_G?$TScriptState_idle@Uchar_script_Human@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10afce50 ?Init@?$TScriptState_death@Uchar_script_Human@@@@UAEXXZ
// FUNCTION: SHH 0x10afce70 ?Enter@?$TScriptState_death@Uchar_script_Human@@@@UAEXXZ
// FUNCTION: SHH 0x10afcec0 ?Exit@?$TScriptState_death@Uchar_script_Human@@@@UAEXXZ
// FUNCTION: SHH 0x10afcef0 ?SetAnim@?$TScriptState_death@Uchar_script_Human@@@@UAEXXZ
// FUNCTION: SHH 0x10afcf20 ?ScoreControl@?$TScriptState_death@Uchar_script_Human@@@@UAE_NXZ
// FUNCTION: SHH 0x10afcf80 ?ExecuteNavigation@?$TScriptState_death@Uchar_script_Human@@@@UAEXM@Z
// FUNCTION: SHH 0x10afcfa0 ?ExecuteMoves@?$TScriptState_death@Uchar_script_Human@@@@UAEXM@Z
// FUNCTION: SHH 0x10afcfd0 ?DuringCommitted@?$TScriptState_death@Uchar_script_Human@@@@UAEXM@Z
// FUNCTION: SHH 0x10afd0c0 ??_G?$TScriptState_death@Uchar_script_Human@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10afabe0 ?Init@?$TScriptState_navigation@Uchar_script_Human@@@@UAEXXZ
// FUNCTION: SHH 0x10afac00 ?Enter@?$TScriptState_navigation@Uchar_script_Human@@@@UAEXXZ
// FUNCTION: SHH 0x10afac60 ?Exit@?$TScriptState_navigation@Uchar_script_Human@@@@UAEXXZ
// FUNCTION: SHH 0x10afbd20 ?ExecuteMoves@?$TScriptState_navigation@Uchar_script_Human@@@@UAEXM@Z
// FUNCTION: SHH 0x10afbd40 ?DuringCommitted@?$TScriptState_navigation@Uchar_script_Human@@@@UAEXM@Z
// FUNCTION: SHH 0x10afb0c0 ?ScoreControl@?$TScriptState_navigation@Uchar_script_Human@@@@UAE_NXZ
// FUNCTION: SHH 0x10afacf0 ?SetAnim@?$TScriptState_navigation@Uchar_script_Human@@@@UAEXXZ
// FUNCTION: SHH 0x10afd040 ??_G?$TScriptState_navigation@Uchar_script_Human@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10afbdf0 ?Init@?$TScriptState_hurt_nav@Uchar_script_Human@@@@UAEXXZ
// FUNCTION: SHH 0x10afbe10 ?Enter@?$TScriptState_hurt_nav@Uchar_script_Human@@@@UAEXXZ
// FUNCTION: SHH 0x10afbe80 ?Exit@?$TScriptState_hurt_nav@Uchar_script_Human@@@@UAEXXZ
// FUNCTION: SHH 0x10afc240 ?ScoreControl@?$TScriptState_hurt_nav@Uchar_script_Human@@@@UAE_NXZ
// FUNCTION: SHH 0x10afcd80 ?ExecuteMoves@?$TScriptState_hurt_nav@Uchar_script_Human@@@@UAEXM@Z
// FUNCTION: SHH 0x10afcda0 ?DuringCommitted@?$TScriptState_hurt_nav@Uchar_script_Human@@@@UAEXM@Z
// FUNCTION: SHH 0x10afbf00 ?SetAnim@?$TScriptState_hurt_nav@Uchar_script_Human@@@@UAEXXZ
// FUNCTION: SHH 0x10afd080 ??_G?$TScriptState_hurt_nav@Uchar_script_Human@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10afb360 ?ExecuteNavigation@?$TScriptState_navigation@Uchar_script_Human@@@@UAEXM@Z
// FUNCTION: SHH 0x10afc290 ?ExecuteNavigation@?$TScriptState_hurt_nav@Uchar_script_Human@@@@UAEXM@Z // code exact; frame 0xec vs 0xe8: the declined-inline reserve above the temps is 0x5c against 0x58
