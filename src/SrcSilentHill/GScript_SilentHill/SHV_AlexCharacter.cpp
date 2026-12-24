// include: c:\slayer\PC
#include "Slayer\Standard\StdBitField.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"
#include "CameraPriorityNames.h"
#include "ScriptCharacter.h"
#include "StdDynArray.hpp"
#include "SHV_SepulcherCharacter.h"
#include "StdRtti.h"
#include "SHV_AlexCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "SHV_HumanState_Wade.h"
#include "SHV_AlexState_Lookat.h"
#include "SHV_AlexState_Investigation.h"
#include "SHV_HumanState_Stalk.h"
#include "SHV_HumanState_Precision.h"
#include "SHV_ScriptMessage.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"
#include "../../SrcCore/GCore/VariableDefinition.h"
#include "AutoGenCharSeq.h"
#include "CameraDebugModes.h"
struct TScrWatch;
struct TRTTI;
static TIDString Variable_elevatorBrokenL = TIDStringLiteral("ElevatorBrokenL");
static TIDString Variable_elevatorBrokenR = TIDStringLiteral("ElevatorBrokenR");
static TIDString Variable_elevatorBrokenF = TIDStringLiteral("ElevatorBrokenF");

static scripting::TScriptCharacterDefImpl<char_script_Alex> tmp_cs_Alex_("Alex");
bool char_script_Alex::m_unDeadStripped;





// Sets up the data that belongs to Alex as a character type: the human attack, reaction and dodge tables plus
// his own attack table, his bone groups, and the parts of the face and spine used for expressions and head
// tracking.
SCRIPT_CHARACTER_CLASS_INFO(char_script_Alex) // FUNCTION: SHH 0x108c2e70 // FUNCTION: SHH 0x108c2ef0
	m_classInfo->m_attackTable.Add("a_Human");
	m_classInfo->m_reactionTable.Add("r_Human");
	m_classInfo->m_reactionTable.Add("r_projectile");
	m_classInfo->m_dodgeTable.Add("d_Human");
	m_classInfo->m_bodyTable = "b_Human";
	m_classInfo->m_soundTable = "s_Human";
	m_classInfo->m_attackTable.Add("a_Alex");
	m_classInfo->m_charType2 = "Alex";
	m_classInfo->m_categories.Add("HumanMale");
	RegisterBoneGroup(1, "upperBody");
	RegisterBoneGroup(2, "lowerBody");
	RegisterBoneGroup(14, "face_head");
	RegisterBoneGroup(3, "lArm");
	RegisterBoneGroup(4, "rArm");
	RegisterBoneGroup(5, "lHand");
	RegisterBoneGroup(6, "rHand");
	RegisterBoneGroup(7, "fullBody");
	RegisterBoneGroup(10, "face_eyeballs");
	RegisterBoneGroup(11, "face_brows");
	RegisterBoneGroup(12, "face_eyelids");
	RegisterBoneGroup(13, "face_mouth");
	RegisterBoneGroup(22, "inv_arm");
	FacialAnimation_Setup("Alex_MeshAnim_EyeBalls", "Alex_MeshAnim_EyeBrows", "Alex_MeshAnim_Eyes", "Alex_MeshAnim_Mouth", "Alex_MeshAnim_Head");
	FacialAnimation_SetupHeadTracking("bind_spine4", "bind_head", "bind_leftShoulder", "bind_rightShoulder");
}



















// Adds Alex's states on top of the human ones: wading in water, looking around in first person, stalking an
// enemy, precise aiming and investigating.
void char_script_Alex::AddStates() // FUNCTION: SHH 0x108c30e0
{

	SCRIPT_CHARACTER_CONTEXT(char_script_Alex); parent::AddStates();

	TScriptState_wade_nav<char_script_Alex>* new_state_wade_nav = new TScriptState_wade_nav<char_script_Alex>(this); AddState(new_state_wade_nav);
	TScriptState_lookat<char_script_Alex>* new_state_lookat = new TScriptState_lookat<char_script_Alex>(this); AddState(new_state_lookat);
	TScriptState_stalk<char_script_Alex>* new_state_stalk = new TScriptState_stalk<char_script_Alex>(this); AddState(new_state_stalk);
	TScriptState_precision<char_script_Alex>* new_state_precision = new TScriptState_precision<char_script_Alex>(this); AddState(new_state_precision);
	TScriptState_investigation<char_script_Alex>* new_state_investigation = new TScriptState_investigation<char_script_Alex>(this); AddState(new_state_investigation);

}

// Loads ahead of time only what every human character needs. The calls for Alex's own sounds, of the radio
// switch, the flashlight and the torture chair, do nothing.
void char_script_Alex::PreCache() // FUNCTION: SHH 0x108c33e0
{
	parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Alex);
	c.SoundPreCache("radio_switch");
	c.SoundPreCache("flashlight_click");
	c.SoundPreCache("drill_struggle1_lp");
	c.SoundPreCache("drill_struggle2_lp");

}
void char_script_Alex::PreCacheLevelSpecific() // FUNCTION: SHH 0x108c3430
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);

	if (c.IsMap("M13_Church"))
	{
		c.PreCacheTertiaryModel("alexorder");
	}

}

// Prepares Alex's script: caches his switch sounds, sets his health, opens debug and unlock settings to the
// console, and listens for level variables such as a broken elevator side or a forced knife.
void char_script_Alex::InitScript() // FUNCTION: SHH 0x108c3470
{
	char_script_Human::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);

	c.sfxRadioSwitch = c.SoundCache("radio_switch", -1);
	c.FV.SwitchSound = c.SoundCache("flashlight_click", -1);

	c.ConsoleAddVariable("precisionmode", &PrecisionMode, 0);
	c.ConsoleAddVariable("intendedfacing", &IntendedFacing, 0);
	c.ConsoleAddVariable("targetdebug", &TargetDebug, 0);
	c.ConsoleAddVariable("flashdebug", &FlashDebug, 0);
	c.ConsoleAddVariable("wallhitdebug", &WallHitDebug, 0);
	c.ConsoleAddVariable("bumpdebug", &BumpDebug, 0);
	c.ConsoleAddVariable("bumppollrate", &BumpPollRate, 0);
	c.ConsoleAddVariable("tutorial", &TutorialActive, 0);
	c.ConsoleAddVariable("controlscheme", &ControlScheme, 0);

	c.ConsoleAddVariable("knife_heavy", &Knife_Heavy, 0);
	c.ConsoleAddVariable("knife_combo", &Knife_Combo, 0);
	c.ConsoleAddVariable("knife_stun", &Knife_Stun, 0);
	c.ConsoleAddVariable("knife_finisher", &Knife_Finisher, 0);
	c.ConsoleAddVariable("knife_defense", &Knife_Defense, 0);
	c.ConsoleAddVariable("knife_perfectdefense", &Knife_PerfectDefense, 0);
	c.ConsoleAddVariable("knife_counterattack", &Knife_CounterAttack, 0);
	c.ConsoleAddVariable("knife_counterstun", &Knife_CounterStun, 0);
	c.ConsoleAddVariable("knife_instantfinisher", &Knife_InstantFinisher, 0);

	c.ConsoleAddVariable("pipe_heavy", &Pipe_Heavy, 0);
	c.ConsoleAddVariable("pipe_combo", &Pipe_Combo, 0);
	c.ConsoleAddVariable("pipe_stun", &Pipe_Stun, 0);
	c.ConsoleAddVariable("pipe_finisher", &Pipe_Finisher, 0);
	c.ConsoleAddVariable("pipe_defense", &Pipe_Defense, 0);
	c.ConsoleAddVariable("pipe_perfectdefense", &Pipe_PerfectDefense, 0);
	c.ConsoleAddVariable("pipe_counterattack", &Pipe_CounterAttack, 0);
	c.ConsoleAddVariable("pipe_counterstun", &Pipe_CounterStun, 0);
	c.ConsoleAddVariable("pipe_instantfinisher", &Pipe_InstantFinisher, 0);

	c.ConsoleAddVariable("axe_heavy", &Axe_Heavy, 0);
	c.ConsoleAddVariable("axe_combo", &Axe_Combo, 0);
	c.ConsoleAddVariable("axe_stun", &Axe_Stun, 0);
	c.ConsoleAddVariable("axe_finisher", &Axe_Finisher, 0);
	c.ConsoleAddVariable("axe_defense", &Axe_Defense, 0);
	c.ConsoleAddVariable("axe_perfectdefense", &Axe_PerfectDefense, 0);
	c.ConsoleAddVariable("axe_counterattack", &Axe_CounterAttack, 0);
	c.ConsoleAddVariable("axe_counterstun", &Axe_CounterStun, 0);
	c.ConsoleAddVariable("axe_instantfinisher", &Axe_InstantFinisher, 0);

	c.ConsoleAddVariable("saw_heavy", &Saw_Heavy, 0);
	c.ConsoleAddVariable("saw_combo", &Saw_Combo, 0);
	c.ConsoleAddVariable("saw_stun", &Saw_Stun, 0);
	c.ConsoleAddVariable("saw_finisher", &Saw_Finisher, 0);
	c.ConsoleAddVariable("saw_defense", &Saw_Defense, 0);
	c.ConsoleAddVariable("saw_perfectdefense", &Saw_PerfectDefense, 0);
	c.ConsoleAddVariable("saw_counterattack", &Saw_CounterAttack, 0);
	c.ConsoleAddVariable("saw_counterstun", &Saw_CounterStun, 0);
	c.ConsoleAddVariable("saw_instantfinisher", &Saw_InstantFinisher, 0);

	c.VariableListen(Variable_elevatorBrokenL, TIDStringLiteral("ElevatorBroken_Changed"));
	c.VariableListen(Variable_elevatorBrokenR, TIDStringLiteral("ElevatorBroken_Changed"));
	c.VariableListen(Variable_elevatorBrokenF, TIDStringLiteral("ElevatorBroken_Changed"));
	c.VariableListen(TIDStringLiteral("UseSepulCam"), TIDStringLiteral("SepulcherCameraTrigger"));
	c.VariableListen(TIDStringLiteral("EquipKnifeNow"), TIDStringLiteral("EquipKnifeNow"));

	c.vPrevCFacing = TVector4(0.0f, -1.0f, 0.0f, 0.0f);
	SetupHealth();

	c.iCurrentWatch = 5;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rHumanGrapplePowerPool, "rHumanGrapplePowerPool", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rEnemyGrapplePower, "rEnemyGrapplePower", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, tTicksUntilSmogPwrCountsDown, "tTicksUntilSmogPwrCountsDown", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, tImmuneToSmogProj, "tImmuneToSmogProj", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;

	InitCharacterSpecific();
}





































































// Prepares Alex for the level that was just loaded: creates the extra collision bounds on his arm and hand that
// are used while he aims a gun, sets up his health and caches the sounds of the radio, the flashlight and the
// torture chair. In the church (M13_Church) it also loads his third model, "alexorder".
void char_script_Alex::InitLevelSpecific() // FUNCTION: SHH 0x108c4070
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);



	precisionGunBound = c.CreateBoundToBoneCharacterProxyBoundSphere(true, 16.0f, TIDStringLiteral("bind_leftForearmRoll"), TVector::ZERO);
	precisionRifleBound = c.CreateBoundToBoneCharacterProxyBoundSphere(true, 20.0f, TIDStringLiteral("bind_rightHandIndex3"), TVector(-1.0f, -5.0f, 0.0f));

	c.baseGrowingBoundSet = c.GrowingBound_Create(c.CharacterBound_GetRadius() * 1.5, 0.0f, 6, 0.0f);


	if (c.IsMap("M13_Church"))
	{
		c.LoadTertiaryModel("alexorder");
	}

	SetupHealth();

	c.bCharacterShouldDetectLedges = true;




	c.sfxRadioSwitch = c.SoundCache("radio_switch", -1);
	c.sfxTortureChairDrilling = c.SoundCache("drill_struggle1_lpv2", -1);
	c.sfxTortureChairStanding = c.SoundCache("drill_struggle2_lpv2", -1);

	c.FV.SwitchSound = c.SoundCache("flashlight_click", -1);



}


// Sets up the flashlight when Alex enters a level, unless that has already happened since the last map unload.
void char_script_Alex::InitInLevel() // FUNCTION: SHH 0x108c4270
{
	parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Alex);


	if (!c.FV.HasBeenSetUp)
	{
		c.Flashlight_Init();
		c.FV.SetInitialStatus();
	}



}


// Starts no effects of its own.
void char_script_Alex::StartFX() // FUNCTION: SHH 0x108c42b0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Alex); }



// Has no effects of its own to stop.
void char_script_Alex::StopFX() // FUNCTION: SHH 0x108c42d0
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Alex); }


// While the aiming reticle is on screen, notes how the character in the line of fire feels about Alex. It tries
// the exact body capsules first and falls back to the simple collision shape.
void char_script_Alex::TickScript(float elapsed) // FUNCTION: SHH 0x108c42f0
{
	parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Alex);

	c.IV.ReticuleEnabled = c.IsTargetingReticleEnabled();

	if (c.IV.ReticuleEnabled)
	{
		c.IV.TargetState = c.Weapon_RangedGetTargetType(true);
		if (c.IV.TargetState == -1)
			c.IV.TargetState = c.Weapon_RangedGetTargetType(false);
	}

}



// Has no move conditions of its own; the human ones decide.
bool char_script_Alex::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x108c4380
{ SCRIPT_CHARACTER_CONTEXT(char_script_Alex); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }










// Offers the moves that Alex can make in any state: the last blow to a beaten Asphyxia, finishers on the other
// bosses, and pulling a bug off his body with the dodge button. The rest comes from the human moves.
void char_script_Alex::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x108c43d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);
	if (IsAsphyxiaInTargetList() && c.bFinishAsphyxia)
	{
		if (c.gbCommand_WasOn(4, 0, 0, 2))
		{
			c.Hud_UntriggerStrugglePrompt();
			c.bFinishAsphyxia = false;
			c.Asphyxia_TriggerCine();
		}
	}


	if (IsBloodBossInTargetList() || IsAmnionInTargetList() || c.GetCharacterClass(c.stalkTarget) == 21)
	{
		c.Melee_OfferFinishers();
	}


	if (!c.IV.IsBusy() && c.tCoughTimer.time == 0.0 && c.giCommand_On(10, 0) <= 0 && c.Swarm_IsAnyAttachmentPointOccupied())
	{
		int attachmentID = Swarm_GetNextOccupiedAttachment(-1);
		int swarmID = Swarm_GetBugOnAttachment(attachmentID);

		if (scripting::TSequence* seq = c.FindSequence(c.Swarm_GetDetachSequence(attachmentID)))
		{
			c.AI_Blend(c.gbCommand_WasOn(6, 8, 0, 2), seq->GetSeqIndex(), 0, 0, false, 24);
		}
	}

	parent::ExecuteCommonMoves(elapsed);
}




























































// Adds no rules of its own for AI actions; the human ones decide whether an action may start.
bool char_script_Alex::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x108c4550
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }




}
void char_script_Alex::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x108c4580
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);
	switch (action)
	{
	case ACTIONTYPE_INVALID: switch (event) { default: break; } break;
	default: parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted); break;
	}
}


// Has no wound rules of its own; unless the hit is already handled, the human ones decide the damage type.
void char_script_Alex::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x108c45e0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Alex); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }
// Has no wound effects of its own; unless the hit is already handled, the human ones apply it.
void char_script_Alex::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x108c4630
{ SCRIPT_CHARACTER_CONTEXT(char_script_Alex); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }

// Runs a named command that the level, the UI or another object sends to Alex: switching the flashlight,
// restoring or removing weapons, saving the held item during an investigation, being hit by the Sepulcher's
// glass, or a cinematic that starts or stops. Unknown names go to the human script. Returns true if the name
// was known.
bool char_script_Alex::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x108c4680
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);

	if (ScriptName == TIDStringLiteral("SwapOrderMesh"))
	{
		c.SwapForTertiaryModel();
		return true;
	}
	else if (ScriptName == TIDStringLiteral("ElevatorBroken_Changed"))
	{
		TScriptData_VarChange* gamemessage = (TScriptData_VarChange*)__pOptionalData;
		if (gamemessage && gamemessage->pNewVar->m_bValue == true && !gamemessage->pOldVar->m_bValue)
		{
			if (gamemessage->pNewVar->m_name == Variable_elevatorBrokenL)
			{
				c.elevatorBrokenFlags |= 2;
			}
			else if (gamemessage->pNewVar->m_name == Variable_elevatorBrokenR)
			{
				c.elevatorBrokenFlags |= 1;
			}
			else if (gamemessage->pNewVar->m_name == Variable_elevatorBrokenF)
			{
				c.elevatorBrokenFlags |= 4;
			}
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("SepulcherCameraTrigger"))
	{
		TScriptData_VarChange* gamemessage = (TScriptData_VarChange*)__pOptionalData;
		if (gamemessage)
		{
			c.bUseSepulCam = gamemessage->pNewVar->m_bValue;
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("EquipKnifeNow"))
	{
		TScriptData_VarChange* gamemessage = (TScriptData_VarChange*)__pOptionalData;
		if (gamemessage && gamemessage->pNewVar->m_bValue)
		{
			c.Inventory_EquipID(c.Weapon_GetID("largeknife"), true, 0, 0);
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("SwitchToIdle"))
	{
		c.Tween(c.sIdle, 0, 13, true);
		c.SwitchState(0, false);
		c.Phys_SetWorldCollision(true, true);
		c.Phys_ScaleMyGravity(1.0f);
		c.SendMessageToCamera(SCRIPT_MESSAGE_CHANGE_NAV_CAM_RESET_PITCH, 0);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Radio_ToggleOnOffState"))
	{
		c.SoundPlay(c.sfxRadioSwitch, 1.0f);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Flashlight_ToggleOnOffState"))
	{
		if (!c.FV.PlayerInputBlocked)
		{
			c.FV.UpdateStatus(true);
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Flashlight_BlockPlayerInput"))
	{
		c.FV.PlayerInputBlocked = true;
		c.FV.PreBlockState = c.FV.IsOn;
		c.Flashlight_Enable(c.FV.IsOn);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Flashlight_RestorePlayerInput"))
	{
		if (c.FV.PlayerInputBlocked)
		{
			c.FV.PlayerInputBlocked = false;
			c.FV.IsOn = c.FV.PreBlockState;
		}
		c.Flashlight_Enable(c.FV.IsOn);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Flashlight_TurnOn"))
	{
		c.FV.IsOn = true;
		c.Flashlight_Enable(c.FV.IsOn);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Flashlight_TurnOff"))
	{
		c.FV.IsOn = false;
		c.Flashlight_Enable(c.FV.IsOn);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Flashlight_IsPlayerInputAllowed"))
	{
		TSlongMessage* gamemessage = (TSlongMessage*)__pOptionalData;
		if (!c.FV.PlayerInputBlocked)
			gamemessage->m_Value = 1;
		else
			gamemessage->m_Value = 0;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Investigation_SetTempHeldItem"))
	{
		const char** gamemessage = (const char**)__pOptionalData;
		sInvestigation_HeldItem = (const char*)gamemessage;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Investigation_SaveHeldItem"))
	{
		iInvestigation_SavedPickupID = c.IV.Current_PickupID;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Investigation_RestoreOriginalHeldItem"))
	{
		c.sInvestigation_HeldItem = "";
		if (iInvestigation_SavedPickupID >= 0)
			c.Inventory_EquipID(iInvestigation_SavedPickupID, true, 0, 0);
		else
			c.Inventory_Pack(c.Inventory_GetPickupID(0), true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("M06_RestoreInventory"))
	{
		c.Inventory_Restore();
		return true;
	}
	else if (ScriptName == TIDStringLiteral("RestoreKnife"))
	{
		c.InventoryItem_Restore("largeknife");
		return true;
	}
	else if (ScriptName == TIDStringLiteral("RestorePipe"))
	{
		c.InventoryItem_Restore("pipe");
		return true;
	}
	else if (ScriptName == TIDStringLiteral("RestoreAxe"))
	{
		c.InventoryItem_Restore("axe");
		return true;
	}
	else if (ScriptName == TIDStringLiteral("RestorePistol"))
	{
		c.InventoryItem_Restore("pistol");
		return true;
	}
	else if (ScriptName == TIDStringLiteral("RestoreShotgun"))
	{
		c.InventoryItem_Restore("shotgun");
		return true;
	}
	else if (ScriptName == TIDStringLiteral("RestoreRifle"))
	{
		c.InventoryItem_Restore("rifle");
		return true;
	}
	else if (ScriptName == TIDStringLiteral("RestoreLaser"))
	{
		c.InventoryItem_Restore("laser");
		return true;
	}
	else if (ScriptName == TIDStringLiteral("RestoreSaw"))
	{
		c.InventoryItem_Restore("saw");
		return true;
	}
	else if (ScriptName == TIDStringLiteral("RemoveAllWeapons"))
	{
		c.Inventory_Delete("largeknife");
		c.Inventory_Delete("axe");
		c.Inventory_Delete("pipe");
		c.Inventory_Delete("pistol");
		c.Inventory_Delete("shotgun");
		c.Inventory_Delete("rifle");
		c.Inventory_Delete("saw");
		c.Inventory_Delete("laser");
		return true;
	}
	else if (ScriptName == TIDStringLiteral("HitByGlass"))
	{
		c.Blend(sq_idx_R3_Hit_High_Front_Up, 0, 10, false);
		c.Damage(20.0f, 0);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("CinematicStart"))
	{
		if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 5)
		{
			c.SwitchState(0, true);
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("CinematicStop"))
	{
		if (c.IV.WeaponToRestore_ID != 0)
		{
			c.Inventory_EquipID(c.IV.WeaponToRestore_ID, true, 0, 0);
			c.IV.WeaponToRestore_ID = 0;
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("GrappleStart"))
	{
		if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 5)
		{
			c.bLookAtCameraOn = false;
		}
		return true;
	}
	else
	{
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
	}






























































































































}







// Never reacts to the navigation results: always returns false.
bool char_script_Alex::ScriptReactToNavigationResults() // FUNCTION: SHH 0x108c6820
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);
	return false;


}



// Returns false while Alex reacts to a hit or is held in a grapple and is not attacking at the same time; true
// in all other cases. It sets up no tests, although the name says so.
bool char_script_Alex::SetNavigationTestsFromScriptRequests() // FUNCTION: SHH 0x108c6840
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);

	if (c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grabreact), -1))
	{


		if (c.IsSqCat(_sqcat_attack, -1))
			return true;



		return false;
	}




	const bool bCharIsPlayer = c.Player_Controlled();
	const bool bCharIsAlive = c.Health_GetPoints() > 0.0f;











	return true;
}


// Updates the variables, then picks and runs the current state. The first-tick script runs after the first
// state update that follows the set-up of the script or a map unload. The conditional scripts run on every
// tick.
void char_script_Alex::TickStateManager(float elapsed) // FUNCTION: SHH 0x108c68e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);

	c.UpdateVariables(elapsed);
















	parent::TickStateManager(elapsed);

	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);

	c.ExecuteConditionalScripts(elapsed);
}

// Blocks the dodge button for a moment after leaving an investigation. While the player controls Alex, it also
// copies the console settings into the script's variables, and works out whether perfect defense is unlocked
// for the held weapon and whether Alex is free to fight.
void char_script_Alex::UpdateVariables(float elapsed) // FUNCTION: SHH 0x108c6960
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);

	if (c.tExitInvestigationTimer > 0)
	{
		c.tExitInvestigationTimer--;
		c.EatButtonInput(6);
	}

	parent::UpdateVariables(elapsed);



	if (c.Player_Controlled())
	{

		c.bFacingDisplayed = c.IntendedFacing != 0;
		c.bTargetDisplayed = c.TargetDebug != 0;
		c.bFlashDisplayed = c.FlashDebug != 0;
		c.bWallHitDisplayed = c.WallHitDebug != 0;

		c.bBumpDisplayed = c.BumpDebug != 0;
		c.iBumpPollRate = c.BumpPollRate;

		c.bTutorial_IsActive = c.TutorialActive != 0;

		c.Unlockable_OverrideStatus(bKnife_Heavy, Knife_Heavy);
		c.Unlockable_OverrideStatus(bKnife_Combo, Knife_Combo);
		c.Unlockable_OverrideStatus(bKnife_Stun, Knife_Stun);
		c.Unlockable_OverrideStatus(bKnife_Finisher, Knife_Finisher);
		c.Unlockable_OverrideStatus(bKnife_Defense, Knife_Defense);
		c.Unlockable_OverrideStatus(bKnife_PerfectDefense, Knife_PerfectDefense);
		c.Unlockable_OverrideStatus(bKnife_CounterAttack, Knife_CounterAttack);
		c.Unlockable_OverrideStatus(bKnife_CounterStun, Knife_CounterStun);
		c.Unlockable_OverrideStatus(bKnife_InstantFinisher, Knife_InstantFinisher);

		c.Unlockable_OverrideStatus(bPipe_Heavy, Pipe_Heavy);
		c.Unlockable_OverrideStatus(bPipe_Combo, Pipe_Combo);
		c.Unlockable_OverrideStatus(bPipe_Stun, Pipe_Stun);
		c.Unlockable_OverrideStatus(bPipe_Finisher, Pipe_Finisher);
		c.Unlockable_OverrideStatus(bPipe_Defense, Pipe_Defense);
		c.Unlockable_OverrideStatus(bPipe_PerfectDefense, Pipe_PerfectDefense);
		c.Unlockable_OverrideStatus(bPipe_CounterAttack, Pipe_CounterAttack);
		c.Unlockable_OverrideStatus(bPipe_CounterStun, Pipe_CounterStun);
		c.Unlockable_OverrideStatus(bPipe_InstantFinisher, Pipe_InstantFinisher);

		c.Unlockable_OverrideStatus(bAxe_Heavy, Axe_Heavy);
		c.Unlockable_OverrideStatus(bAxe_Combo, Axe_Combo);
		c.Unlockable_OverrideStatus(bAxe_Stun, Axe_Stun);
		c.Unlockable_OverrideStatus(bAxe_Finisher, Axe_Finisher);
		c.Unlockable_OverrideStatus(bAxe_Defense, Axe_Defense);
		c.Unlockable_OverrideStatus(bAxe_PerfectDefense, Axe_PerfectDefense);
		c.Unlockable_OverrideStatus(bAxe_CounterAttack, Axe_CounterAttack);
		c.Unlockable_OverrideStatus(bAxe_CounterStun, Axe_CounterStun);
		c.Unlockable_OverrideStatus(bAxe_InstantFinisher, Axe_InstantFinisher);

		c.Unlockable_OverrideStatus(bSaw_Heavy, Saw_Heavy);
		c.Unlockable_OverrideStatus(bSaw_Combo, Saw_Combo);
		c.Unlockable_OverrideStatus(bSaw_Stun, Saw_Stun);
		c.Unlockable_OverrideStatus(bSaw_Finisher, Saw_Finisher);
		c.Unlockable_OverrideStatus(bSaw_Defense, Saw_Defense);
		c.Unlockable_OverrideStatus(bSaw_PerfectDefense, Saw_PerfectDefense);
		c.Unlockable_OverrideStatus(bSaw_CounterAttack, Saw_CounterAttack);
		c.Unlockable_OverrideStatus(bSaw_CounterStun, Saw_CounterStun);
		c.Unlockable_OverrideStatus(bSaw_InstantFinisher, Saw_InstantFinisher);






		c.bPlayer_PerfecDefenseIsUnlocked = (c.Item_IsWeaponInHand(2, -1) && c.Melee_IsMoveUnlocked(2, 6)) || (c.Item_IsWeaponInHand(4, -1) && c.Melee_IsMoveUnlocked(4, 6)) || (c.Item_IsWeaponInHand(5, -1) && c.Melee_IsMoveUnlocked(5, 6)) || (c.Item_IsWeaponInHand(6, -1) && c.Melee_IsMoveUnlocked(6, 6)) || (c.Item_IsWeaponInHand(7, -1) && c.Melee_IsMoveUnlocked(5, 6));


		c.bPlayer_IsReadyForCombat = c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8 && !c.IV.IsBusy() && !c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0) && c.tCoughTimer.time == 0.0;

		c.iControlScheme = c.ControlScheme;
	}
}

// Gives Alex bare hands and a pistol as his loadout, if he owns them, and takes back every console override of
// the unlockable melee moves; a move that an override has locked stays locked. Runs on his first tick and again
// after each map unload.
void char_script_Alex::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x108c6fd0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);


	c.IV.SetLoadout(c.IV.BareHands_Owned ? c.IV.BareHands_ID : -1, c.IV.Pistol_Owned ? c.IV.Pistol_ID : -1, -1, 1, true);
	c.IV.EquipMelee = false; c.IV.IsEquipped = true;

	c.iBumpPollRate = 30;
	c.BumpPollRate = 30;


	c.Knife_Heavy = -1;
	c.Knife_Combo = -1;
	c.Knife_Stun = -1;
	c.Knife_Finisher = -1;
	c.Knife_Defense = -1;
	c.Knife_PerfectDefense = -1;
	c.Knife_CounterAttack = -1;
	c.Knife_CounterStun = -1;
	c.Knife_InstantFinisher = -1;

	c.Pipe_Heavy = -1;
	c.Pipe_Combo = -1;
	c.Pipe_Stun = -1;
	c.Pipe_Finisher = -1;
	c.Pipe_Defense = -1;
	c.Pipe_PerfectDefense = -1;
	c.Pipe_CounterAttack = -1;
	c.Pipe_CounterStun = -1;
	c.Pipe_InstantFinisher = -1;

	c.Axe_Heavy = -1;
	c.Axe_Combo = -1;
	c.Axe_Stun = -1;
	c.Axe_Finisher = -1;
	c.Axe_Defense = -1;
	c.Axe_PerfectDefense = -1;
	c.Axe_CounterAttack = -1;
	c.Axe_CounterStun = -1;
	c.Axe_InstantFinisher = -1;

	c.Saw_Heavy = -1;
	c.Saw_Combo = -1;
	c.Saw_Stun = -1;
	c.Saw_Finisher = -1;
	c.Saw_Defense = -1;
	c.Saw_PerfectDefense = -1;
	c.Saw_CounterAttack = -1;
	c.Saw_CounterStun = -1;
	c.Saw_InstantFinisher = -1;

	c.iControlScheme = 0;



	c.Item_UpdateWeaponOverrides(0);


	parent::ExecuteFirstScriptTick(elapsed);
}



// Puts Alex back into a clean state when the map is unloaded: script variables reset, navigation camera, idle
// animation, flashlight to be set up again, health set up again, death screen and struggle prompt gone.
void char_script_Alex::OnMapUnload() // FUNCTION: SHH 0x108c7270
{
	parent::OnMapUnload(); SCRIPT_CHARACTER_CONTEXT(char_script_Alex);

	c.InitLocals();

	c.TriggerCamera("Navigation", true, false);

	c.FV.HasBeenSetUp = false;
	c.FV.PlayerInputBlocked = false;

	c.Trans(c.sIdle, 0, 0, 0.0f, false);


	c.bTriggeredDeathScreen = false;


	RecoverFromDeath();


	c.Hud_UntriggerStrugglePrompt();
	c.iButtonPressID = -1;
}




// Fills up Alex's hit points: 100 on normal and 50 on hard difficulty, plus a tenth for each health upgrade
// that he has found. 10 or less counts as critical. He gets no hit points while he is dead or dying.
void char_script_Alex::SetupHealth() // FUNCTION: SHH 0x108c7310
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);

	if (c.GetCurrentDifficulty() == 1)
	{
		c.Health_InitialSetup(50.0f, 50.0f);
		c.Health_SetCritical(10.0f);
	}
	else
	{
		c.Health_InitialSetup(100.0f, 100.0f);
		c.Health_SetCritical(10.0f);
	}
}



// Takes down the death screen and the health bar, turns the AI back on, sets up Alex's health again and
// reapplies his current look. One extra state update with only idling allowed then brings him to rest.
void char_script_Alex::RecoverFromDeath() // FUNCTION: SHH 0x108c7390
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);




	c.Hud_DeactivateHealthBar();
	c.Hud_UntriggerDeathScreen();


	c.AI_Enable(true);


	SetupHealth();


	c.SetCharacterVariation(c.GetCharacterVariationName(-1), -1);


	bIdleOnly = true;
	TickStateManager(0.016f);
	bIdleOnly = false;
}

// Runs the checks that Alex needs on every tick: flashlight, hidden meshes, rotation lock and camera. With the
// sword in hand, it also slows each new attack down to 75 percent speed. Once he has no health left, only the
// camera is still updated.
void char_script_Alex::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x108c7470
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);


	parent::ExecuteConditionalScripts(elapsed);





	if (c.Health_GetPoints() > 0.0f)
	{
		const bool bInvestigating = c.GetCurrentState() && c.GetCurrentState()->GetScore() == 9;
		const bool bInteracting = c.GetCurrentState() && c.GetCurrentState()->GetScore() == 10;


		if (!bInvestigating && !c.FV.PlayerInputBlocked)
			c.FV.UpdateStatus(false);


		c.Mesh_UpdateHiddenStatus();


		c.Camera_UpdateRotationLock();









		if (c.Item_IsWeaponInHand(7, -1))
		{
			const short iCurSeq = c.CurSequence_GetIndex();
			const bool bInAttack = c.IsSqCat(_sqcat_attack, -1) && !c.IsSqCat(TBitField<96>(_sqcat_grab, _sqcat_grabreact), 0) && !c.IsSqCat(_sqcat_dodge, -1);

			const bool bSpeedModified = c.rSword_AnimSpeedMax != 0.0;
			const bool bAttackChanged = bInAttack && iCurSeq != c.sSword_LastSequence;

			if (bInAttack && (!bSpeedModified || bAttackChanged))
			{
				c.sSword_LastSequence = iCurSeq;
				c.rSword_AnimSpeedMax = c.Anim_GetSpeed(0) * 0.75;
				c.Anim_SetSpeed(c.rSword_AnimSpeedMax, 0);
			}

			else if (!bInAttack && bSpeedModified)
			{
				c.sSword_LastSequence = 0;
				c.rSword_AnimSpeedMax = 0.0f;
			}
		}
	}














	Camera_UpdateMode();
}


// Applies a console override to one unlockable move: 1 unlocks it, -1 leaves it as it is, and any other value
// locks it. No other code changes these flags. All moves start unlocked, and the last override stays in force
// when the value goes back to -1.
void char_script_Alex::Unlockable_OverrideStatus(bool& bUnlockableFlag, int& iDebugFlag) // FUNCTION: SHH 0x108c7770
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);
	if (iDebugFlag != -1)
		bUnlockableFlag = (iDebugFlag == 1);

}



// Hides the walkie-talkie on Alex's model during precise aiming and shows it again afterwards. Also fades out
// the held item while that is his bare hands, and fades the held item in once it is something else.
void char_script_Alex::Mesh_UpdateHiddenStatus() // FUNCTION: SHH 0x108c77a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);

	if (c.IsRadioVisible())
	{
		const bool bInPrecision = c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6;
		if (bInPrecision && !c.IV.WalkieTalkie_MeshHidden)
		{
			c.IV.WalkieTalkie_MeshHidden = true;
			c.Mesh_Hide("WalkieTalkie_01:polySurface8");
		}
		else if (!bInPrecision && c.IV.WalkieTalkie_MeshHidden)
		{
			c.IV.WalkieTalkie_MeshHidden = false;
			c.Mesh_Show("WalkieTalkie_01:polySurface8");
		}
	}

	if (c.Item_IsWeaponInHand(1, -1))
	{
		c.IV.LargeKnife_MeshHidden = true;
		c.Inventory_FadeDown(-1.0f);
	}
	else if (c.IV.LargeKnife_MeshHidden)
	{
		c.IV.LargeKnife_MeshHidden = false;
		c.Inventory_FadeUp(-1.0f);
	}
}
























// Ends the animated camera of a finisher, cuts back to the navigation camera behind Alex and drops his current
// enemy as target.
void char_script_Alex::AnimCam_StopFinisherCam() // FUNCTION: SHH 0x108c7910
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);

	c.AnimCam_Stop();
	c.TriggerCamera("Navigation", true, false);
	c.ResetCamera(0.0f);
	c.bNavCameraOn = true;
	c.bCombatCameraOn = false;
	c.bPrecisionCameraOn = false;
	c.StopHoming();
	c.stalkTarget = 0;
}

// Picks the camera that fits what Alex is doing: Sepulcher boss, elevator, precise aiming, first person, combat
// or navigation. For navigation it also picks the settings for idling, walking or running, with separate ones
// for medium and small spaces and for when swarm bugs are around.
void char_script_Alex::Camera_UpdateMode() // FUNCTION: SHH 0x108c7980
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);

	if (!c.bIsIntialPitchReset)
	{
		if (c.tInitialPitchResetTimer > 0)
			c.tInitialPitchResetTimer--;
		else
		{
			c.bIsIntialPitchReset = true;
			c.SendMessageToCamera(SCRIPT_MESSAGE_CHANGE_NAV_CAM_RESET_PITCH, 0);
		}
	}

	if (c.bUseSepulCam && (!c.GetCurrentState() || c.GetCurrentState()->GetScore() != 6))
	{
		if (!c.bSepulCamOn)
		{
			c.TriggerCamera("SepulcherBossCam", true, true);
			c.bSepulCamOn = true;
		}
		if (char_script_BaseCharacter::bUseStageTwoSepulCam)
		{
			TVectorMessage vMessage(SCRIPT_MESSAGE_SEPULCHER_CAM_SET_CENTER, TVector(-1104.0f, 60.0f, -1754.0f));
			c.SendMessageFromEnemyToCamera(SCRIPT_MESSAGE_SEPULCHER_CAM_SET_CENTER, &vMessage);
			TDualFloatMessage FOV(0, 35.0f, 35.0f);
			c.SendMessageFromEnemyToCamera(0, &FOV);
			char_script_BaseCharacter::bUseStageTwoSepulCam = false;
		}
		c.bPrecisionCameraOn = false;
		return;
	}

	if (c.IsInInfoBound(0x19, 0, 0, 0) || c.IsInInfoBound(0x18, 0, 0, 0))
		c.iCameraEnvironment = 0;

	const char* sCombatCamera = "Combat";

	if (c.tSwarmAttachmentTimer > 0)
	{
		c.iCameraState = 3;
		c.sCam_Idle = "Swarm_Idle";
		c.sCam_Walk = "Swarm_Walk";
		c.sCam_Run = "Swarm_Run";
		c.tSwarmAttachmentTimer--;
	}
	else if (c.IsInInfoBound(0x18, 0, 0, 0) || c.iCameraEnvironment == 1)
	{
		if (c.iCameraState != 1)
		{
			c.iCameraState = 1;
			c.sCam_Idle = "Idle_Medium";
			c.sCam_Walk = "Walk_Medium";
			c.sCam_Run = "Run_Medium";
		}
	}
	else if (c.IsInInfoBound(0x19, 0, 0, 0) || c.iCameraEnvironment == 2)
	{
		if (c.iCameraState != 2)
		{
			c.iCameraState = 2;
			c.sCam_Idle = "Idle_Small";
			c.sCam_Walk = "Walk_Small";
			c.sCam_Run = "Run_Small";
		}
	}
	else
	{
		if (c.iCameraState != 0)
		{
			c.iCameraState = 0;
			c.sCam_Idle = "Idle";
			c.sCam_Walk = "Walk";
			c.sCam_Run = "Run";
		}
	}

	if (c.Swarm_IsAnyAttachmentPointClaimed() || c.IsSwarmInTargetList())
		c.tSwarmAttachmentTimer = 120;

	bool bNeedCombatCamera = false;
	if (c.stalkTarget && c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8)
	{
		const bool bInWedgeDist = c.bCombatCameraOn ? c.Target_DistanceWithin(550.0f, c.stalkTarget) : c.Target_DistanceWithin(500.0f, c.stalkTarget);
		const bool bInWedgeAngle = c.bCombatCameraOn ? c.TargetInFOV(155.0f, 0, false, c.stalkTarget) : c.TargetInFOV(135.0f, 0, false, c.stalkTarget);
		bNeedCombatCamera = !c.IsInInfoBound(0xd, 0, 0, 0) && bInWedgeDist && bInWedgeAngle;
	}

	if (c.IsInInfoBound(0x21, 0, 0, 0) && c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6)
	{
		c.bNavCameraOn = false;
		c.bCombatCameraOn = false;
		c.bPrecisionCameraOn = true;
		c.TriggerCamera("Precision", true, true);
	}
	else if (c.IsInInfoBound(0x21, 0, 0, 0))
	{
		c.bNavCameraOn = false;
		c.bCombatCameraOn = false;
		c.bPrecisionCameraOn = false;
		c.Ranged_UpdateAimBlend();
		c.TriggerCamera("elevator", true, true);
	}
	else if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 9)
	{
		c.bNavCameraOn = false;
		c.bCombatCameraOn = false;
		c.bPrecisionCameraOn = false;
	}
	else if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6)
	{
		if (!c.bPrecisionCameraOn)
		{
			c.TriggerCamera("Precision", true, true);
			TFloatMessage message(SCRIPT_MESSAGE_UPDATE_PRECISION_CAM_LOCATION, c.rAimDirection);
			c.SendMessageToCamera(0, &message);
			if (c.bUseSepulCam)
			{
				TBoolMessage message(SCRIPT_MESSAGE_SET_PERCESION_CAM_ROTATE_PLAYER_TO_FACE_CAMERA, true);
				c.SendMessageFromEnemyToCamera(SCRIPT_MESSAGE_SET_PERCESION_CAM_ROTATE_PLAYER_TO_FACE_CAMERA, &message);
			}
		}
		c.bNavCameraOn = false;
		c.bCombatCameraOn = false;
		c.bSepulCamOn = false;
		c.bPrecisionCameraOn = true;
	}
	else if (c.bLookAtCameraOn && !c.IsSqCat(TBitField<96>(_sqcat_reaction, _sqcat_grabreact), 0))
	{
		c.TriggerCamera("FirstPerson", true, true);
		c.bNavCameraOn = false;
		c.bCombatCameraOn = false;
		c.bPrecisionCameraOn = false;
	}
	else if (bNeedCombatCamera && !char_script_BaseCharacter::bDisallowCombatCam)
	{
		if (!c.bCombatCameraOn)
		{
			c.TriggerCamera(sCombatCamera, true, true);
		}
		c.bNavCameraOn = false;
		c.bCombatCameraOn = true;
		c.bPrecisionCameraOn = false;
	}
	else if (!c.bNavCameraOn)
	{
		if (c.bCombatCameraOn)
		{
			c.SendMessageToCamera(SCRIPT_MESSAGE_CHANGE_NAV_CAM_RESET_PITCH, 0);
		}
		c.bNavCameraOn = true;
		c.bCombatCameraOn = false;
		c.bPrecisionCameraOn = false;
		c.TriggerCamera("Navigation", true, true);
		c.tInitialPitchResetTimer = 10;
		c.bIsIntialPitchReset = false;
	}

	if (c.bNavCameraOn)
	{
		TNavCamMessage Message;
		if (c.IsSqCat(TBitField<96>(_sqcat_knockdown, _sqcat_knockedfacedown), -1))
		{
			Message.m_SettingsName = TIDStringLiteral("On_Ground");
		}
		else if (!c.bForceDodgeCamOff)
		{
			Message.m_SettingsName = TIDStringLiteral("Dodge_Roll");
		}
		else if ((c.GetCurrentState() && c.GetCurrentState()->GetScore() == 1) ||
		         (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 4) ||
		         (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8))
		{
			if (c.nav_State == RUNNING || (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8))
			{
				Message.m_SettingsName = TIDStringLiteral(c.sCam_Run);
			}
			else if (c.nav_State == IDLING)
			{
				Message.m_SettingsName = TIDStringLiteral(c.sCam_Idle);
			}
			else
			{
				Message.m_SettingsName = TIDStringLiteral(c.sCam_Walk);
			}
		}
		else
		{
			Message.m_SettingsName = TIDStringLiteral(c.sCam_Idle);
		}
		c.SendMessageToCamera(0, &Message);
	}






























































}


// Stops Alex from turning while the camera input is locked, and lets him turn again afterwards. Only undoes a
// block that it has set itself.
void char_script_Alex::Camera_UpdateRotationLock() // FUNCTION: SHH 0x108c8ce0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);

	if (c.IsCameraInputLocked())
	{
		if (!c.bQuickSelect_RotationOff)
			{ c.bDisableAllRotation = true; c.bQuickSelect_RotationOff = true; }
	}
	else if (c.bQuickSelect_RotationOff)
		{ c.bDisableAllRotation = false; c.bQuickSelect_RotationOff = false; }
}




// Decides what the flashlight points at: straight ahead, the point he aims at, a bone of the enemy he fights or
// grapples, or simply where its joint on his body faces, as in scripted moves, hit reactions and falls. If the
// camera jumps by more than 15 degrees in a tick, the beam jumps along instead of swinging over.
void char_script_Alex::Item_UpdateTarget() // FUNCTION: SHH 0x108c8d50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);

	int iMode = 0;

	bool bInKnockDown = c.CurSequence_IsCategories(TBitField<96>(_sqcat_knockdown, _sqcat_knockedfacedown), -1);

	if (!c.IsInGrapple() && !c.FV.bInGrappleKeepOnTargBone)
	{
		c.FV.bInGrappleKeepOnTargBone = true;
	}

	if (c.IsInGrapple() && c.stalkTarget)
	{
		if (c.FV.bInGrappleKeepOnTargBone)
			iMode = 3;
		else
			iMode = 4;
	}
	else if (c.IsLDCamera() || c.IMS_IsUsingIMS(0) || (c.IsSqCat(TBitField<96>(_sqcat_reaction, _sqcat_grabreact), 0) && (!c.GetCurrentState() || c.GetCurrentState()->GetScore() != 8)) || bInKnockDown)
	{
		iMode = 4;
	}
	else if (c.stalkTarget && c.bCombatCameraOn)
	{
		iMode = 3;
	}
	else if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6)
	{
		iMode = 2;
		TVector vTargetLoc(0.0f, 0.0f, 0.0f);
		if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID())
		{
			c.AI_GetPositionOfTarget(vTargetLoc);
		}
		else
		{
			vTargetLoc = c.Camera_Position() + c.Camera_LookDirection() * 500.0f;
		}
		c.SetWeaponTarget(vTargetLoc);
	}
	else
	{
		iMode = 1;
	}

	if (iMode != c.FV.TargetState || iMode == 3)
	{
		switch (iMode)
		{
		case 1:
			c.Flashlight_SetSourceAndTargetToDefault();
			break;
		case 2:
			c.Flashlight_SetTargetPrecision();
			break;
		case 3:
			if (c.stalkTarget)
			{
				int iBoneID = c.GetTargetingBoneIndex(c.stalkTarget);
				if (c.GetCharacterClass(c.stalkTarget) == 23)
				{
					if (c.iNearBoneNum == c.BossTargetBoneOne)
					{
						iBoneID = c.GetBoneIndex("bind_leftLeg", c.stalkTarget);
					}
					else if (c.iNearBoneNum == c.BossTargetBoneFour)
					{
						iBoneID = c.GetBoneIndex("bind_rightLeg", c.stalkTarget);
					}
				}
				if (c.stalkTarget != c.FV.iCurStalkTargID || iBoneID != c.FV.iCurFLTargBoneID)
				{
					c.FV.iCurStalkTargID = c.stalkTarget;
					c.FV.iCurFLTargBoneID = iBoneID;
					c.Flashlight_TargetLockRelativeToEnemyJoint_Interp(c.stalkTarget, c.FV.iCurFLTargBoneID);
				}
			}
			break;
		case 4:
			c.Flashlight_SetTargetBoneFacing();
			break;
		default:
			c.Flashlight_SetSourceAndTargetToDefault();
			break;
		}

		if (iMode != 3 && c.FV.TargetState == 3)
		{
			c.FV.iCurFLTargBoneID = 0;
			c.FV.iCurStalkTargID = 0;
		}

		c.FV.TargetState = iMode;
	}

	TVector4 vCFacing;
	vCFacing.SetZeroed(c.Camera_LookDirection());
	vCFacing.Normalize();
	float ang = MACos(vPrevCFacing ^ vCFacing) * 57.295780181884766;
	bCamHasSnapped = false;
	if (ang > 15.0)
		bCamHasSnapped = true;
	vPrevCFacing = vCFacing;
	if (bCamHasSnapped)
		c.Flashlight_Snap();
}


























































// Offers the attacks that depend on the enemy before the normal human ones: finishers, a stomp on a swarm bug
// (class 15) and low strikes at the tail of Asphyxia (class 24).
void char_script_Alex::Melee_OfferAttacks() // FUNCTION: SHH 0x108c94c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);

	c.Melee_OfferFinishers();




	if (c.Item_IsWeaponInHand(2, -1))
	{



		if (c.GetCharacterClass(c.GetStalkTarget(false)) == 15)
			c.AI_Blend(c.bLightAttack || c.bHeavyAttack, sq_idx_Knife_GroundStomp, 0, 10, false, 1);




		if (c.GetCharacterClass(c.GetStalkTarget(false)) == 24)
		{
			c.AI_Blend(c.bLightAttack, sq_idx_Knife_Tail_Slash, 0, 10, false, 8);
			c.AI_Blend(c.bHeavyAttack, sq_idx_Knife_Tail_Slash_Heavy, 0, 10, false, 8);
		}




	}




	else if (c.Item_IsWeaponInHand(4, -1))
	{



		if (c.GetCharacterClass(c.GetStalkTarget(false)) == 15)
			c.AI_Blend(c.bLightAttack || c.bHeavyAttack, sq_idx_Pipe_GroundStomp, 0, 10, false, 1);




		if (c.GetCharacterClass(c.GetStalkTarget(false)) == 24)
		{
			c.AI_Blend(c.bLightAttack, sq_idx_Pipe_Tail_QuickSmash, 0, 10, false, 8);
			c.AI_Blend(c.bHeavyAttack, sq_idx_Pipe_Tail_QuickSmash_Heavy, 0, 10, false, 8);
		}




	}




	else if (c.Item_IsWeaponInHand(5, -1) || c.Item_IsWeaponInHand(7, -1))
	{



		if (c.GetCharacterClass(c.GetStalkTarget(false)) == 15)
			c.AI_Blend(c.bLightAttack || c.bHeavyAttack, sq_idx_Pipe_GroundStomp, 0, 10, false, 1);




		if (c.GetCharacterClass(c.GetStalkTarget(false)) == 24)
		{
			c.AI_Blend(c.bLightAttack, sq_idx_Axe_Tail_QuickChop, 0, 10, false, 8);
			c.AI_Blend(c.bHeavyAttack, sq_idx_Axe_Tail_QuickChop, 0, 10, false, 8);
		}




	}




	else if (c.Item_IsWeaponInHand(6, -1))
	{



		if (c.GetCharacterClass(c.GetStalkTarget(false)) == 15)
			c.AI_Blend(c.bLightAttack || c.bHeavyAttack, sq_idx_Saw_GroundStomp, 0, 10, false, 1);
	}






	parent::Melee_OfferAttacks();
}

// Offers a finisher on the current enemy with the heavy attack button; on Curtis the light attack works as
// well. Stunned bosses have their own; other enemies need the finisher move unlocked for the held weapon.
// Because of missing breaks, the choice for a Needler also offers the finishers for the Siam and the Nurse, and
// the one for a Siam that for the Nurse.
void char_script_Alex::Melee_OfferFinishers() // FUNCTION: SHH 0x108c9810
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);

	if (c.GetCharacterClass(c.stalkTarget) == 21 && c.Target_CurSequence_Named("Sepul_Upr_Finishable", c.stalkTarget))
	{
		c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Sepulcher_Finisher_Attempt, 0, 0, false, 8);
		if (c.bHeavyAttack)
		{
			if (c.Hud_IsStrugglePromptActive())
				c.Hud_UntriggerStrugglePrompt();

			scripting::TScriptCharacter* pTargScriptChar = GetScriptCharacter(c.stalkTarget);
			if (pTargScriptChar)
			{
				char_script_Sepulcher* pTargSepul = rtti_cast<char_script_Sepulcher>(pTargScriptChar);
				if (pTargSepul)
					c.SoundStop(pTargSepul->sfxSepulStunLoop);
			}
		}
	}
	else if (c.GetCharacterClass(c.stalkTarget) == 23 && (c.Target_CurSequence_Named("BloodBoss_Bi_Stunned", c.stalkTarget) || c.Target_CurSequence_Named("BloodBoss_Quad_Stunned", c.stalkTarget)))
	{
		if (c.bBipedCanPry)
			c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Pipe_BiPry_Into_GA, 0, 0, false, 8);
		else if (c.Target_CurSequence_Named("BloodBoss_Quad_Stunned", c.stalkTarget))
			c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Pipe_QuadStunStab_GA, 0, 0, false, 8);
	}
	else if (c.GetCharacterClass(c.stalkTarget) == 25 && c.Target_CurSequence_Named("Amnion_BF_Stunned", c.stalkTarget))
	{
		c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_AmnionFinisherStart, 0, 0, false, 8);
	}
	else if (c.Item_IsWeaponInHand(2, -1))
	{
		if (c.Melee_IsMoveUnlocked(2, 4))
		{
			switch (c.GetCharacterClass(c.stalkTarget))
			{
			case 13: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Knife_Finish_Axehead_Attempt, 0, 10, false, 8); break;
			case 12: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Knife_Finish_Feral_Attempt, 0, 10, false, 8); break;
			case 17: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Knife_Finish_Needler_Attempt, 0, 10, false, 8);
			case 19: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Knife_Finish_Siam_Attempt, 0, 10, false, 8);
			case 18: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Knife_Finish_Nurse_Attempt, 0, 10, false, 8); break;
			case 16: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Knife_Finish_Smog_Attempt, 0, 10, false, 8); break;
			case 11: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Knife_Finish_Order_Attempt, 0, 10, false, 8); break;
			case 5:
				c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Knife_Finish_Order_Attempt, 0, 10, false, 8);
				c.AI_Blend(c.bLightAttack, sq_idx_Alex_Knife_Finish_Order_Attempt, 0, 10, false, 8);
				break;
			}
		}
	}
	else if (c.Item_IsWeaponInHand(4, -1))
	{
		if (c.Melee_IsMoveUnlocked(4, 4))
		{
			switch (c.GetCharacterClass(c.stalkTarget))
			{
			case 13: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Pipe_Finish_Axehead_Attempt, 0, 10, false, 8); break;
			case 12: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Pipe_Finish_Feral_Attempt, 0, 10, false, 8); break;
			case 17: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Pipe_Finish_Needler_Attempt, 0, 10, false, 8);
			case 19: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Pipe_Finish_Siam_Attempt, 0, 10, false, 8);
			case 18: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Pipe_Finish_Nurse_Attempt, 0, 10, false, 8); break;
			case 16: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Pipe_Finish_Smog_Attempt, 0, 10, false, 8); break;
			case 11: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Pipe_Finish_Order_Attempt, 0, 10, false, 8); break;
			case 5:
				c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Pipe_Finish_Order_Attempt, 0, 10, false, 8);
				c.AI_Blend(c.bLightAttack, sq_idx_Alex_Pipe_Finish_Order_Attempt, 0, 10, false, 8);
				break;
			}
		}
	}
	else if (c.Item_IsWeaponInHand(5, -1) || c.Item_IsWeaponInHand(7, -1))
	{
		if (c.Melee_IsMoveUnlocked(5, 4))
		{
			switch (c.GetCharacterClass(c.stalkTarget))
			{
			case 13: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Axe_Finish_Axehead_Attempt, 0, 10, false, 8); break;
			case 12: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Axe_Finish_Feral_Attempt, 0, 10, false, 8); break;
			case 17: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Axe_Finish_Needler_Attempt, 0, 10, false, 8);
			case 19: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Axe_Finish_Siam_Attempt, 0, 10, false, 8);
			case 18: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Axe_Finish_Nurse_Attempt, 0, 10, false, 8); break;
			case 16: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Axe_Finish_Smog_Attempt, 0, 10, false, 8); break;
			case 11: c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Axe_Finish_Order_Attempt, 0, 10, false, 8); break;
			case 5:
				c.AI_Blend(c.bHeavyAttack, sq_idx_Alex_Axe_Finish_Order_Attempt, 0, 10, false, 8);
				c.AI_Blend(c.bLightAttack, sq_idx_Alex_Axe_Finish_Order_Attempt, 0, 10, false, 8);
				break;
			}
		}
	}
	else if (c.Item_IsWeaponInHand(6, -1))
	{
		if (c.Melee_IsMoveUnlocked(6, 4))
		{
			switch (c.GetCharacterClass(c.stalkTarget))
			{
			case 5:
				c.AI_Blend(c.bHeavyAttack, sq_idx_Saw_HeavyEnder_Attempt, 0, 10, false, 8);
				c.AI_Blend(c.bLightAttack, sq_idx_Saw_HeavyEnder_Attempt, 0, 10, false, 8);
				break;
			}
		}
	}
}
















































































// Offers no dodges or counters of its own: the check for each weapon is empty, and the human script offers its
// moves for all of them.
void char_script_Alex::Melee_OfferDefenses() // FUNCTION: SHH 0x108ca090
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);




	if (c.Item_IsWeaponInHand(2, -1))
	{
	}
	else if (c.Item_IsWeaponInHand(4, -1))
	{
	}
	else if (c.Item_IsWeaponInHand(5, -1) || c.Item_IsWeaponInHand(7, -1))
	{
	}
	else if (c.Item_IsWeaponInHand(6, -1))
	{
	}

	parent::Melee_OfferDefenses();
}















// Compiler-generated in this object:
// FUNCTION: SHH 0x108cbf10 ??0TScriptState@scripting@@QAE@PBDIH@Z
// FUNCTION: SHH 0x108cbfe0 ??_ETScriptState@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x108cc0a0 ??1TNavCamMessage@@QAE@XZ
// FUNCTION: SHH 0x108cc300 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Alex@@@scripting@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x108cc330 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Alex@@@scripting@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x108cc3b0 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Alex@@@scripting@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x108cc3e0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Alex@@@scripting@@UAEPBDXZ


// FUNCTION: SHH 0x108cc120 ?Init@?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108cc140 ?Enter@?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108cc190 ?Exit@?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108cc1c0 ?SetAnim@?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108cc200 ?ScoreControl@?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAE_NXZ

// frame wall: retail keeps c at [ebp-4] and sTargetSequence at [ebp-8]; ours swaps the two slots
// FUNCTION: SHH 0x108cc240 ?ExecuteNavigation@?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAEXM@Z

// FUNCTION: SHH 0x108cc2c0 ?ExecuteMoves@?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAEXM@Z

// FUNCTION: SHH 0x108cc2e0 ?DuringCommitted@?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAEXM@Z

// FUNCTION: SHH 0x108cf1c0 ??_G?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAEPAXI@Z

// FUNCTION: SHH 0x108cc400 ?Init@?$TScriptState_lookat@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108cc420 ?Enter@?$TScriptState_lookat@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108cc490 ?Exit@?$TScriptState_lookat@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108cc4f0 ?SetAnim@?$TScriptState_lookat@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108cc530 ?ScoreControl@?$TScriptState_lookat@Uchar_script_Alex@@@@UAE_NXZ

// FUNCTION: SHH 0x108cc680 ?ExecuteNavigation@?$TScriptState_lookat@Uchar_script_Alex@@@@UAEXM@Z

// FUNCTION: SHH 0x108cc6a0 ?ExecuteMoves@?$TScriptState_lookat@Uchar_script_Alex@@@@UAEXM@Z

// FUNCTION: SHH 0x108cc6c0 ?DuringCommitted@?$TScriptState_lookat@Uchar_script_Alex@@@@UAEXM@Z

// FUNCTION: SHH 0x108cf200 ??_G?$TScriptState_lookat@Uchar_script_Alex@@@@UAEPAXI@Z

// FUNCTION: SHH 0x108cc6e0 ?Init@?$TScriptState_stalk@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108cc700 ?Enter@?$TScriptState_stalk@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108cc810 ?Exit@?$TScriptState_stalk@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108cce10 ?ExecuteNavigation@?$TScriptState_stalk@Uchar_script_Alex@@@@UAEXM@Z

// FUNCTION: SHH 0x108cd410 ?DuringCommitted@?$TScriptState_stalk@Uchar_script_Alex@@@@UAEXM@Z

// FUNCTION: SHH 0x108cf240 ??_G?$TScriptState_stalk@Uchar_script_Alex@@@@UAEPAXI@Z

// FUNCTION: SHH 0x108cd450 ?Init@?$TScriptState_precision@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108cd470 ?Enter@?$TScriptState_precision@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108cd5e0 ?Exit@?$TScriptState_precision@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108cd730 ?SetAnim@?$TScriptState_precision@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108cdef0 ?DuringCommitted@?$TScriptState_precision@Uchar_script_Alex@@@@UAEXM@Z

// FUNCTION: SHH 0x108cded0 ?ExecuteMoves@?$TScriptState_precision@Uchar_script_Alex@@@@UAEXM@Z

// FUNCTION: SHH 0x108cf280 ??_G?$TScriptState_precision@Uchar_script_Alex@@@@UAEPAXI@Z

// FUNCTION: SHH 0x108cdfa0 ?Init@?$TScriptState_investigation@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108cdfc0 ?Enter@?$TScriptState_investigation@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108ce0a0 ?Exit@?$TScriptState_investigation@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108ce180 ?SetAnim@?$TScriptState_investigation@Uchar_script_Alex@@@@UAEXXZ

// FUNCTION: SHH 0x108ce250 ?ScoreControl@?$TScriptState_investigation@Uchar_script_Alex@@@@UAE_NXZ

// FUNCTION: SHH 0x108ce270 ?ExecuteNavigation@?$TScriptState_investigation@Uchar_script_Alex@@@@UAEXM@Z

// FUNCTION: SHH 0x108ce290 ?ExecuteMoves@?$TScriptState_investigation@Uchar_script_Alex@@@@UAEXM@Z

// FUNCTION: SHH 0x108ce2b0 ?DuringCommitted@?$TScriptState_investigation@Uchar_script_Alex@@@@UAEXM@Z

// FUNCTION: SHH 0x108cf2c0 ??_G?$TScriptState_investigation@Uchar_script_Alex@@@@UAEPAXI@Z

// FUNCTION: SHH 0x108cf300 ??_E?$TScriptStateImpl@Uchar_script_Alex@@@scripting@@UAEPAXI@Z

// FUNCTION: SHH 0x108d2540 ??_Echar_script_BaseCharacter@@UAEPAXI@Z
// FUNCTION: SHH 0x108d25c0 ??1char_script_BaseCharacter@@UAE@XZ
// FUNCTION: SHH 0x108d3ec0 ??_Echar_script_Human@@UAEPAXI@Z
// FUNCTION: SHH 0x108d3f60 ??1char_script_Human@@UAE@XZ
// FUNCTION: SHH 0x108d4920 ??_Echar_script_Alex@@UAEPAXI@Z
// FUNCTION: SHH 0x108d4960 ??1char_script_Alex@@UAE@XZ

// FUNCTION: SHH 0x108cfa70 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Alex@@@scripting@@UAEPAUTScriptCharacter@2@XZ

// FUNCTION: SHH 0x108cf340 ?Add@?$TArray@UTScrWatch@@@@QAEHABUTScrWatch@@@Z
// FUNCTION: SHH 0x108cf4c0 ??$rtti_cast@Uchar_script_Sepulcher@@@@YAPAUchar_script_Sepulcher@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x108cf530 ?Expand@?$TArray@UTScrWatch@@@@AAEXH@Z
// FUNCTION: SHH 0x108cf5d0 ?MoveToNewBuffer@?$TArray@UTScrWatch@@@@AAEXXZ
// FUNCTION: SHH 0x108cf6c0 ?SetAllocLength@?$TArray@UTScrWatch@@@@QAEXH@Z
// FUNCTION: SHH 0x108cf910 ?Allocate@?$TArray@UTScrWatch@@@@CAPAUTScrWatch@@H@Z
// FUNCTION: SHH 0x108cf960 ?Erase@?$TArray@UTScrWatch@@@@QAEXPAUTScrWatch@@0@Z








// FUNCTION: SHH 0x108cdb50 ?ExecuteNavigation@?$TScriptState_precision@Uchar_script_Alex@@@@UAEXM@Z

// FUNCTION: SHH 0x108ccf30 ?ExecuteMoves@?$TScriptState_stalk@Uchar_script_Alex@@@@UAEXM@Z



// FUNCTION: SHH 0x108d41c0 ??0ScriptTimer@@QAE@H@Z





// X360 home scriptcharacter.h:515. char_script_BaseCharacter::InitLocals calls it out of line; the PC map gives its copy to this object.
inline void scripting::TScriptCharacter::InitLocals() // FUNCTION: SHH 0x108d2410
{
	damageScale = 1.0f;
	stalkTarget = 0;
	animControlSpeed = 0.0f;
	turnPercent = 0.0f;
	impactSpeed = -1.0f;
	bOnSolidGround = false;
	bOnSlopingGround = false;
	isStunned = false;
	isDead = false;
	fallingMode = 1;
	iSkipTicks = 0;
	wallSplat = 0;
	imsReturnSeq = -1;
}

// X360 home shv_humanrecordplayerims.h:53. char_script_Human::InitLocals calls it out of line; the PC map gives its copy to this object.
inline void RecordPlayerVariables::Init(char_script_BaseCharacter* pChar) // FUNCTION: SHH 0x108d3840
{
	pMe = pChar;
	Input_CurrAngle = 1.0e38f;
	Input_LastAngle = 1.0e38f;
	Input_AngleDiff = 0.0f;
	Input_RotateDir = 0;
	Input_PollTimer = 0;
	Input_Speed = 33.0f;
	Playback_Speed = 33.0f;
	AtStart = false;
	AtEnd = false;
}

// X360 home shv_humaninventory.h:143. char_script_Human::InitLocals calls it out of line; the PC map gives its copy to this object.
inline void HumanInventoryVariables::Init(char_script_BaseCharacter* pChar) // FUNCTION: SHH 0x108d3900
{
	pMe = pChar;
	State = STATE_Ready;
	TicksUntilNextPoll = 0;
	FrameRate = 0.0f;
	AutomaticFireRate = 1;
	LStick_Accuracy = 1.0f;
	RStick_Accuracy = 1.0f;
	Recoil_Accuracy = 1.0f;
	InMeleeSqCat = false;
	IsEquipped = false;
	InEquipSwitch = false;
	ReEquip_InPrecision = false;
	ReEquip_InStalk = false;
	TryingToFire = false;
	TryingToReload = false;
	AimTimer = 0;
	FireTimer = 0;
	RecoilTimer = 0;
	AutoFireCounter = 0;
	IncrementRecoil = false;
	ReticuleEnabled = false;
	ReticuleState = 1;
	TargetState = -1;
	Aiming = false;
	Firing = false;
	Reloading = false;
	Equipping = false;
	Packing = false;
	PackTweenOut = false;
	PackPtr = 0;
	WeaponToRestore_ID = 0;
	BareHands_ID = 0;
	LargeKnife_ID = 0;
	Dagger_ID = 0;
	Pipe_ID = 0;
	Branch_ID = 0;
	Axe_ID = 0;
	Saw_ID = 0;
	Scalpel_ID = 0;
	BarbedPipe_ID = 0;
	Sword_ID = 0;
	Pistol_ID = 0;
	Shotgun_ID = 0;
	Rifle_ID = 0;
	Laser_ID = 0;
	BareHands_Owned = false;
	LargeKnife_Owned = false;
	Dagger_Owned = false;
	Pipe_Owned = false;
	Branch_Owned = false;
	Axe_Owned = false;
	Saw_Owned = false;
	Scalpel_Owned = false;
	BarbedPipe_Owned = false;
	Sword_Owned = false;
	Pistol_Owned = false;
	Shotgun_Owned = false;
	Rifle_Owned = false;
	Laser_Owned = false;
	WalkieTalkie_MeshHidden = false;
	LargeKnife_MeshHidden = false;
	Inventory_MeleeTotal = 1;
	Inventory_RangedTotal = 11;
	InventoryTimer = 23;
	Inventory_Ranged = 11;
	Inventory_Melee = 1;
	Inventory_RangedID = -1;
	Inventory_MeleeID = -1;
	GUI_View_ObjectID = 0;
	GUI_Equip_PickupID = -1;
	GUI_Use_PickupID = -1;
	Pickup_TipTriggered = false;
	ResetEquipData();
	ResetGrabData();
	SetLoadout(-1, -1, -1, 1, false);
}

// X360 home shv_basecharacter.h:1021. A declined inline: char_script_Human::InitLocals reserves its frame and calls it out of line.
inline void char_script_BaseCharacter::InitLocals() // FUNCTION: SHH 0x108d07d0
{
	parent::InitLocals();
	bUseRStickCombatControl = false;
	bBlockAttackTranslation = false;
	_________________________ = 0;
	bLastWatchWasSeparator = false;
	iCurrentWatch = 1;
	iWatchSeparator = -1;
	bInRagdollDeath = false;
	tDeathParticleTimer = 0;
	iDeathParticleStage = 0;
	iOverrideDeathTicks = 0;
	iSeqCatVariant = 0;
	tDeathScreenTimer = 0;
	tDeathVelocityTimer = 0;
	bCombatCameraOn = false;
	bLookAtCameraOn = false;
	bBump_DetectionAllowed = false;
	bBump_AllowNav = true;
	bBump_AtWall = false;
	bBump_AtLedge = false;
	bBump_LedgeBlockedNav = false;
	iSuperArmorValue = 0;
	iBump_PowerLevel = 0;
	tTimeUntilArmorRestored = 0;
	tTimeInIdle = 0;
	tImmuneToShotgunTime = 0;
	tImmuneToSmogProj = 0;
	tBlockTappedRecently = 0;
	tPhantomHitBuddyRecently = 0;
	rDeferredDmgValue = 0.0f;
	tTimeInReaction = 0;
	rBump_WallDistOverride = -1.0f;
	rBump_TestDirection = 1.0e38f;
	rBump_TestDirection_Override = 1.0e38f;
	rBump_HarmonicDampener = 1.0f;
	bNudgedLastFrame = false;
	vLastNudgeDir = TVector(0.0f, 0.0f, 0.0f);
	rBump_TestHeight = 0.0f;
	tNavBump_PollTimer = 0;
	tReactBump_PollTimer = 0;
	bProcessUse_Success = false;
	bCanSelectNewTarget = false;
	bFacingNewTarget = true;
	dpad = false;
	replicatedControls.lc = false;
	replicatedControls.rc = false;
	replicatedControls.uc = false;
	replicatedControls.dc = false;
	replicatedControls.ctrlX = 0.0f;
	replicatedControls.ctrlZ = 0.0f;
	replicatedControls.ctrlSpeed = 0.0f;
	replicatedControls.ctrlAveSpeed = 0.0f;
	replicatedControls.ctrlAngle = 0.0f;
	rCylinderRadius = 0.0f;
	rCylinderHeight = 0.0f;
	bPermanentStun = false;
	bFirstScriptTick = true;
	bCharacterIsHuman = false;
	bCharacterIsAlex = false;
	bCharacterIsNightmare = false;
	bJumpInAir = false;
	bVulnerable = false;
	tReactionBuffer = 0;
	unkC60 = 60;
	nLastCameraPath = -1;
	nLastCameraID = -1;
	bReadyToUseIMS = false;
	bInAutoIMSBound = false;
	bAlignToIMS = false;
	rHorizontalDistToIMS = 0.0f;
	rAngleToIMS = 0.0f;
	rFullSpeedDistIMS = 20.0f;
	rFullSpeedAngleIMS = 5.0f;
	idIMS = -1;
	bIMS_AttemptingToAttach = false;
	tIMS_AttachmentTicks = 0;
	bHasIMSReq = false;
	bHasIMSFailSeq = false;
	bDoNotPlayDeathDialog = false;
	bDoNotSetDeathAnimation = false;
	bPlayOnGroundDeath = false;
	bIsDeathStateAllowed = true;
	bDeathCollisionDisabled = false;
	bUseImmunityDuringIMS = false;
	rDeathFloatSpeed = 0.0f;
	bOnSlopingGround = false;
	bOnSolidGround = true;
	bCylinderIsInverted = false;
	bCharacterShouldDetectLedges = false;
	bInWater_WalkBound = false;
	bInWater_WadeBound = false;
	bInBlood_WalkBound = false;
	bIsCharging = false;
	bInitialSeqValues = true;
	rRawNavX = 0.0f;
	rRawNavZ = 0.0f;
	rCurNavX = 0.0f;
	rCurNavZ = 0.0f;
	rLastNavX = 0.0f;
	rLastNavZ = 0.0f;
	turnScale = 0.0f;
	iNextStateScore = 0;
	iPrevStateScore = 0;
	sIdle = 0;
	sIdle_Look = 0;
	sIdle_ToStalk = 0;
	sIdle_FromStalk = 0;
	sIdleFidget1 = 0;
	sIdleFidget2 = 0;
	sIdle_KnifeDuck = 0;
	sIdle_PipeDuck = 0;
	sOmni_NavF = 0;
	sOmni_NavB = 0;
	sOmni_Walk = 0;
	sOmni_Run = 0;
	sTurnL = 0;
	sTurnR = 0;
	sTurnL180 = 0;
	sTurnR180 = 0;
	sIdle_Hurt = 0;
	sIdle_Look_Hurt = 0;
	sIdle_ToStalk_Hurt = 0;
	sIdle_FromStalk_Hurt = 0;
	sOmni_NavF_Hurt = 0;
	sOmni_NavB_Hurt = 0;
	sTurnL_Hurt = 0;
	sTurnR_Hurt = 0;
	sOmni_Wade = 0;
	sTurnL_Wade = 0;
	sTurnR_Wade = 0;
	sOmni_Tread = 0;
	sTurnL_Tread = 0;
	sTurnR_Tread = 0;
	sOmni_Stalk = 0;
	sTurnL_Stalk = 0;
	sTurnR_Stalk = 0;
	sOmni_Precision = 0;
	sTurnL_Precision = 0;
	sTurnR_Precision = 0;
	sDeath = 0;
	sStun = 0;
	bOnSolidGround = true;
	rDistanceToGround = 0.0f;
	bCharacterShouldDetectLedges = false;
	rWorldPosX = 0.0f;
	rWorldPosY = 0.0f;
	rWorldPosZ = 0.0f;
	rTargetWorldPosX = 0.0f;
	rTargetWorldPosY = 0.0f;
	rTargetWorldPosZ = 0.0f;
	rTargetHeightDiff = 0.0f;
	lastVelocity = 0.0f;
	nav_State = WALKING;
	Default_Stick_Min = 0.05f;
	Default_Stick_Max = 1.0f;
	Turn_Duration = 0;
	Turn_AnimSpeed_Min = 0.5f;
	Turn_AnimSpeed_Max = 1.25f;
	bHeadTracking = false;
	bDisableAllRotation = false;
	bIdle_FirstTime = false;
	bIdle_ForceLook = false;
	Idle_TurnSpeed_Min = 100.0f;
	Idle_TurnSpeed_Max = 700.0f;
	Splash_Anim_Speed_Min = 0.5f;
	Splash_Anim_Speed_Max = 1.5f;
	Wade_Anim_Speed_Min = 0.45f;
	Wade_Anim_Speed_Max = 0.85f;
	Hurt_Anim_Speed_Min = 0.5f;
	Hurt_Anim_Speed_Max = 1.0f;
	Hurt_TurnSpeed_Min = 100.0f;
	Hurt_TurnSpeed_Max = 600.0f;
	bWalk_SharpTurn_InPlace = true;
	Walk_Anim_Start_Frame = 0;
	Walk_Stick_Min = Default_Stick_Min;
	Walk_Stick_Max = 0.8f;
	Walk_Anim_Speed_Min = 0.5f;
	Walk_Anim_Speed_Max = 1.0f;
	Walk_TurnSpeed_Min = 100.0f;
	Walk_TurnSpeed_Max = 600.0f;
	Walk_Accel_Inc = 0.05f;
	Walk_Decel_Inc = 0.05f;
	IntendedBlendRatio = 0.0f;
	ActualBlendRatio = 0.0f;
	bRun_SharpTurn_InPlace = true;
	Run_Anim_Start_Frame = 0;
	Run_Stick_Min = Walk_Stick_Max;
	Run_Stick_Max = Default_Stick_Max;
	Run_Anim_Speed_Min = 0.65f;
	Run_Anim_Speed_Max = 1.0f;
	Run_TurnSpeed_Min = 100.0f;
	Run_TurnSpeed_Max = 1000.0f;
	Run_Accel_Inc = 0.05f;
	Run_Decel_Inc = 0.05f;
	Stalk_Anim_Start_Frame = 0;
	Stalk_Anim_Speed_Min = 0.5f;
	Stalk_Anim_Speed_Max = 1.0f;
	Stalk_TurnSpeed_Min = 0.0f;
	Stalk_TurnSpeed_Max = 700.0f;
	Stalk_Accel_Inc = 0.05f;
	Stalk_Decel_Inc = 0.05f;
	Stalk_InnerRadius = 0.7f;
	Stalk_Distance = 500.0f;
	Stalk_DistanceSquared = Stalk_Distance * Stalk_Distance;
	stalkTargetIsFar = false;
	bIdleStalkTransition = false;
	Precision_TurnSpeed_Min = 0.0f;
	Precision_TurnSpeed_Max = 200.0f;
	Precision_Anim_Speed_Min = 0.5f;
	Precision_Anim_Speed_Max = 1.0f;
	Precision_Accel_Inc = 0.05f;
	Precision_Decel_Inc = 0.05f;
	PrecisionMode = 0;
	eAINavMode = SCRIPTNAV_Normal;
	rStoredPreStunAnimSpeed = -1.0f;
	rEnemyGrapplePower = 0.0f;
	tNavSwitchTimer = 0;
	tRunningTimer = 0;
	iTimeSpentInSeq = 0;
	tTicksSpentInSeq = 0;
	tHitStunTimer = 0;
	fxDeathPeelHead = 0;
	fxDeathPeelCore = 0;
	fxDeathPeelHips = 0;
	fxScreenSplatSmall = 0;
	fxScreenSplatLarge = 0;
	fxGroundEffect = 0;
	bMarkerBob_Dir = true;
	rMarkerBob_Height = 0.0f;
	bMarkerColor_Dir = true;
	rMarkerColor_Scaler = 0.0f;
	bKnockedDown = false;
	bInPerfectDefense = false;
	bOfferingPerfectDefense = false;
	bTutorial_IsTipOn = false;
	tDefenseDelayTimer = 0;
	tDefenseHeldTimer = 0;
	tBoundDelayTimer = 0;
	tTimeInIMSTimer = 0;
	tShotgunHitTimer = 0;
	iHitCount = 0;
	bHit_1 = false;
	bHit_2 = false;
	bHit_3 = false;
	bHit_4 = false;
	bHit_5 = false;
	vHitTo_1.Set(0.0f, 0.0f, 0.0f);
	vHitFrom_1.Set(0.0f, 0.0f, 0.0f);
	vHitTo_2.Set(0.0f, 0.0f, 0.0f);
	vHitFrom_2.Set(0.0f, 0.0f, 0.0f);
	vHitTo_3.Set(0.0f, 0.0f, 0.0f);
	vHitFrom_3.Set(0.0f, 0.0f, 0.0f);
	vHitTo_4.Set(0.0f, 0.0f, 0.0f);
	vHitFrom_4.Set(0.0f, 0.0f, 0.0f);
	vHitTo_5.Set(0.0f, 0.0f, 0.0f);
	vHitFrom_5.Set(0.0f, 0.0f, 0.0f);
	rDodgeNavAngle = 0.0f;
	bNeedStateEquipTrans = false;
	bAllowNormalDefense = true;
	bDirTransFromOmniDodge = false;
	iPerfectDodgeDirs = 0;
	bDisableScriptSnapToGround = false;
	bInCoughLayer = true;
	rSword_AnimSpeedMax = 0.0f;
	sSword_LastSequence = 0;
	rangedTarget = 0;
	fHorizStickVelocity = 0.0f;
	fHorizPrevInput = 0.0f;
	fStickyTimer = 0.0f;
	baseGrowingBoundSet = -1;
	sfxSplashDodge = 0;
	sfxSplashWeapon = 0;
}

// X360 home shv_humancharacter.h:380. char_script_Alex::InitLocals calls it out of line; the PC map gives its copy to this object.
inline void char_script_Human::InitLocals() // FUNCTION: SHH 0x108d2830
{
	parent::InitLocals();
	RV.Init(this);
	IV.Init(this);
	tPitchResetTimer = 0;
	tPitchRestoreTimer = 0;
	bCharacterIsHuman = true;
	rCylinderRadius = 1.25f;
	rCylinderHeight = 1.15f;
	sIdle = sq_idx_Idle;
	sIdle_Look = sq_idx_Idle_Look;
	sIdle_ToStalk = sq_idx_Idle_ToStalk;
	sIdle_FromStalk = sq_idx_Idle_FromStalk;
	sIdle_KnifeDuck = sq_idx_Knife_Dodge_Duck;
	sIdle_PipeDuck = sq_idx_Pipe_Dodge_Duck;
	sOmni_NavF = sq_idx_Omni_NavigationF;
	sOmni_NavB = sq_idx_Omni_NavigationB;
	sTurnL = sq_idx_TurnL;
	sTurnR = sq_idx_TurnR;
	sIdle_Hurt = sq_idx_Hurt_Idle;
	sIdle_Look_Hurt = sq_idx_Hurt_Idle_Look;
	sIdle_ToStalk_Hurt = sq_idx_Hurt_Idle_ToStalk;
	sIdle_FromStalk_Hurt = sq_idx_Hurt_Idle_FromStalk;
	sOmni_NavF_Hurt = sq_idx_Hurt_Omni_NavigationF;
	sOmni_NavB_Hurt = sq_idx_Hurt_Omni_NavigationB;
	sTurnL_Hurt = sq_idx_Hurt_TurnL;
	sTurnR_Hurt = sq_idx_Hurt_TurnR;
	sOmni_Wade = sq_idx_Omni_Wade;
	sTurnL_Wade = sq_idx_TurnL_Wade;
	sTurnR_Wade = sq_idx_TurnR_Wade;
	sOmni_Tread = sq_idx_Omni_Tread;
	sTurnL_Tread = sq_idx_TurnL_Tread;
	sTurnR_Tread = sq_idx_TurnR_Tread;
	sOmni_Stalk = sq_idx_Omni_Stalk;
	sTurnL_Stalk = sq_idx_TurnL_Stalk;
	sTurnR_Stalk = sq_idx_TurnR_Stalk;
	sOmni_Precision = sq_idx_Pistol_Aim_OmniNav;
	sTurnL_Precision = sq_idx_Pistol_Aim_TurnL;
	sTurnR_Precision = sq_idx_Pistol_Aim_TurnR;
	sDeath = sq_idx_Death;
	Run_Anim_Speed_Min = 0.5f;
	Run_Anim_Speed_Max = 1.9f;
	Stalk_Anim_Speed_Min = 0.65f;
	Stalk_Anim_Speed_Max = 1.5f;
	Stalk_TurnSpeed_Min = 50.0f;
	Stalk_TurnSpeed_Max = 1500.0f;
	Ranged_Reset();
	bInteract_Pickup = false;
	bInteract_Investigation = false;
	bInteract_IMS = false;
	bInteract_Trigger = false;
	bInteract_DropTemporary = false;
	bIMS_BridgeFail_1 = false;
	bIMS_BridgeFail_2 = false;
	bIMS_BridgeFail_3 = false;
	bIMS_BridgeSucceed_1 = false;
	bIMS_BridgeSucceed_2 = false;
	bIMS_BridgeSucceed_3 = false;
	bIMS_StruggleDoor_Success = false;
	iIMS_ButtonTapCounter = 0;
	bIMS_DoorShoveOpen = false;
	bIMS_ActionReleased = false;
	bIMS_ForceDoubleTap = false;
	bIMS_RunningWhileEngaged = false;
	bAllowBlockingDuckTest = true;
	bSawIdleFXStarted = false;
	bSawMotorIsOn = false;
	bSawCollisionWasOn = false;
	bSawInHeavyAttack = false;
	bSawIdleSoundOn = false;
	bSawHeavySoundOn = false;
	bHumanCharIsCurtis = false;
	tSawSoundFXTimer = 0;
	unk12C4 = 0;
	iSawMotorFXTimer = 0;
	rSawMotorStamina = 100.0f;
	rHumanGrapplePowerPool = 0.0f;
	rIntendedGrappleSpeed = 0.5f;
	tTicksUntilNextSeqEvent = 0;
	tTicksUntilSmogPwrCountsDown = 0;
	sfxElleAngry01 = 0;
	sfxElleAngry02 = 0;
	sfxElleAngry03 = 0;
	sfxShotgunReload = 0;
	sfxSentinelSolvedEnter = 0;
	sfxSentinelStruggleLoop = 0;
	sfxDoorUnlock = 0;
	sfxSawStart = 0;
	sfxSawIdleLoop = 0;
	sfxSawThrustLoop = 0;
	sfxSawFleshLoop = 0;
	sfxSawSlash = 0;
	sfxSawStall = 0;
	sfxAlexBreath_Run = 0;
	sfxAlexBreath_Walk = 0;
	sfxEquip_Knife = 0;
	sfxEquip_Pipe = 0;
	sfxEquip_Axe = 0;
	sfxEquip_Saw = 0;
	sfxEquip_Pistol = 0;
	sfxEquip_Shotgun = 0;
	sfxEquip_Rifle = 0;
	sfxEquip_Laser = 0;
	sfxEquip_PistolUpg = 0;
	sfxEquip_ShotgunUpg = 0;
	sfxEquip_RifleUpg = 0;
	sfxFleshWall_Idle = 0;
	sfxBrick_Struggle = 0;
	sfxSewer_Door_CrankF = 0;
	sfxSewer_Door_CrankB = 0;
	sfxSewer_Door_Open = 0;
	sfxSewer_Door_Close = 0;
	sfxLair_Gate_Open = 0;
	sfxLair_Gate_Close = 0;
	fxBodyFallDust = 0;
	fxDodgeRollDust = 0;
	fxWallImpactSpark = 0;
	fxSawGrappleBlood = 0;
	bTrackingTarget = false;
	vMeleeAimPos.Set(0.0f, 0.0f, 0.0f);
	vMeleeAimOldPos.Set(0.0f, 0.0f, 0.0f);
	iMeleeAimTimerMax = 0;
	tMeleeAimTimer = 0;
	BossTargetBoneOne = -1;
	BossTargetBoneTwo = -1;
	BossTargetBoneThree = -1;
	BossTargetBoneFour = -1;
	BossTargetBoneFive = -1;
	BossTargetBoneSix = -1;
	BossTargetBoneSeven = -1;
	BossTargetBoneEight = -1;
	BossTargetBoneNine = -1;
	BossTargetBoneTen = -1;
	rAimDirection = 0.0f;
	bLightAttack = false;
	bHeavyAttack = false;
	bFinisherAttack = false;
	bAnyAttack = false;
	bDefense = false;
	bStickUp = false;
	bStickDown = false;
	bStickLeft = false;
	bStickRight = false;
	bStickNeutral = false;
	bDodgeBeingOffered = false;
	bImmunityOn = false;
	rLastAIFootstepTrigger = 0.0f;
	iGetHealth = Health_GetPoints();
	iGrappleTimer = 0;
	iKickCounter = 0;
	bDucking = false;
	tFireDelayTimer = 0;
	tFireHoldTimer = 0;
	iShotCounter = 0;
	bUsingHurtNav = false;
	bUsingAutoDodge = false;
	tCoughTimer = 0;
	bDisablePackEquipAnims = true;
	bForceDodgeCamOff = true;
	bLockFlashlightAlexRel = false;
	bGetUp_InputInvalid = false;
	rGetUp_AnimSpeed = 1.0f;
	bActionDoubleTap = false;
	tActionTapTimer = 0;
	bMelee_OfferAttack = true;
	tMelee_AttackTimer = 0;
	iNearBoneNum = -1;
	tTargetBoneTimer = 0;
	bDoFastAimBlend = false;
	vMy_LastPos.Set(0.0f, 0.0f, 0.0f);
	vTarget_LastPos.Set(0.0f, 0.0f, 0.0f);
	dTargetBoneList.Clear();
	fPrevVertInput = 0.0f;
	fVertStickVelocity = 0.0f;
	swarmAttachID = 0;
	swarmID = 0;
	precisionGunBound = 0;
	precisionRifleBound = 0;
	humanGrowingBoundSet = -1;
	bIdleOnly = false;
}

// FUNCTION: SHH 0x108cca40 ?ScoreControl@?$TScriptState_stalk@Uchar_script_Alex@@@@UAE_NXZ

// FUNCTION: SHH 0x108cd770 ?ScoreControl@?$TScriptState_precision@Uchar_script_Alex@@@@UAE_NXZ

// FUNCTION: SHH 0x108cc8b0 ?SetAnim@?$TScriptState_stalk@Uchar_script_Alex@@@@UAEXXZ

