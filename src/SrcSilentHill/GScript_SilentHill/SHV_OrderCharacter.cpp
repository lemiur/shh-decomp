#include "SHV_OrderCharacter.h"
#include "StdDynArray.hpp"
#include "AutoGenCharSeq.h"
static scripting::TScriptCharacterDefImpl<char_script_Order> tmp_cs_Order_("Order");
bool char_script_Order::m_unDeadStripped;
#include "SHV_HumanState_Wade.h"
#include "SHV_HumanState_Stalk.h"
#include "SHV_HumanState_Precision.h"
SCRIPT_CHARACTER_CLASS_INFO(char_script_Order) // FUNCTION: SHH 0x108f9220 // FUNCTION: SHH 0x108f92a0

	m_classInfo->m_attackTable.Add("a_Human");
	m_classInfo->m_reactionTable.Add("r_Human");
	m_classInfo->m_reactionTable.Add("r_projectile");
	m_classInfo->m_dodgeTable.Add("d_Human");
	m_classInfo->m_bodyTable = "b_Human";
	m_classInfo->m_soundTable = "s_Human";

	m_classInfo->m_charType2 = "Order";

	m_classInfo->m_categories.Add("HumanMale");








	c.RegisterBoneGroup(1, "upperBody");
	c.RegisterBoneGroup(2, "lowerBody");
	c.RegisterBoneGroup(14, "face_head");
	c.RegisterBoneGroup(3, "lArm");
	c.RegisterBoneGroup(4, "rArm");
	c.RegisterBoneGroup(5, "lHand");
	c.RegisterBoneGroup(6, "rHand");
	c.RegisterBoneGroup(7, "fullBody");



}


// Adds the Order soldier's own states for wading, stalking and aiming to those that every human character has.
void char_script_Order::AddStates() // FUNCTION: SHH 0x108f93f0
{

	SCRIPT_CHARACTER_CONTEXT(char_script_Order); parent::AddStates();

	TScriptState_wade_nav<char_script_Order>* new_state_wade_nav = new TScriptState_wade_nav<char_script_Order>(this); AddState(new_state_wade_nav);
	TScriptState_stalk<char_script_Order>* new_state_stalk = new TScriptState_stalk<char_script_Order>(this); AddState(new_state_stalk);
	TScriptState_precision<char_script_Order>* new_state_precision = new TScriptState_precision<char_script_Order>(this); AddState(new_state_precision);

}


// Preloads nothing beyond what the Human class needs.
void char_script_Order::PreCache() // FUNCTION: SHH 0x108f95d0
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Order); }

// Sets up health and stun points (more on hard difficulty), accuracy, debug watches and the growing bound.
void char_script_Order::InitScript() // FUNCTION: SHH 0x108f95f0
{
	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_Order);
	if (c.GetCurrentDifficulty() == 1)
	{
		c.Health_InitialSetup(150.0f, 150.0f);
		c.Health_SetCritical(10.0f);
		c.Stun_Setup(97.0f, 97.0f);
		c.Stun_SetRegenRate(0.0f);
	}
	else
	{
		c.Health_InitialSetup(100.0f, 100.0f);
		c.Health_SetCritical(10.0f);
		c.Stun_Setup(65.0f, 65.0f);
		c.Stun_SetRegenRate(0.0f);
	}
	c.AI_GetAttributes().Set_Accuracy(1.0f);
	c.iCurrentWatch = 5;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator)
	{
		TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList);
		c.bLastWatchWasSeparator = true;
	}
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, c.tFireHoldTimer, "c.tFireHoldTimer", m_watchList);
	c.iWatchSeparator = c.iCurrentWatch;
	c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, c.tFireDelayTimer, "c.tFireDelayTimer", m_watchList);
	c.iWatchSeparator = c.iCurrentWatch;
	c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, c.iShotCounter, "c.iShotCounter", m_watchList);
	c.iWatchSeparator = c.iCurrentWatch;
	c.bLastWatchWasSeparator = false;
	c.baseGrowingBoundSet = c.GrowingBound_Create(c.CharacterBound_GetRadius() * 3.0, 0.0f, 6, 0.0f);














}


// Does nothing beyond the Human setup when the level starts.
void char_script_Order::InitInLevel() // FUNCTION: SHH 0x108f98b0
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Order); }


// Starts no effects of its own.
void char_script_Order::StartFX() // FUNCTION: SHH 0x108f98d0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Order); }

// Stops no effects of its own.
void char_script_Order::StopFX() // FUNCTION: SHH 0x108f98f0
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Order); }


// Does nothing beyond the parent's tick.
void char_script_Order::TickScript(float elapsed) // FUNCTION: SHH 0x108f9910
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Order); }


// Adds no move conditions of its own; the Human class decides.
bool char_script_Order::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x108f9940
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Order);
	bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);
	return pass;
}

// Offers the human attacks and defenses. A soldier with a pipe who has been reacting to hits for 1.5 seconds or
// more is offered the defenses without the usual check in Melee_DefenseValid(). For a soldier without one that
// second offer does nothing.
void char_script_Order::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x108f9990
{

	SCRIPT_CHARACTER_CONTEXT(char_script_Order);
	parent::ExecuteCommonMoves(elapsed);

	if (c.InReactionForAmountOfTime(1.5f))
		c.Melee_OfferDefenses();
}

// Decides whether the AI may plan an action. Strafing dodges, attacks in the open and moving to a spot with a
// view of the enemy need a rifle. Attacking in the open and reloading are only allowed outside the outer attack
// zone, and backpedaling only without a melee weapon in hand.
bool char_script_Order::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x108f99e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Order);
	switch (action)
	{
	break; // The generated action switch places a break before its first case.
	case ACTIONTYPE_GotoEnemyVisiblePosition:
		if (!c.Order_WeaponIsRifle())
			return false;
		return true;
		break;
	case ACTIONTYPE_DodgeStrafe:
		if (!c.Order_WeaponIsRifle())
			return false;
		return true;
		break;
	case ACTIONTYPE_AttackExposed:
		if (!c.Order_WeaponIsRifle())
			return false;
		{
			bool unk1 = c.AI_GetBrain().Get_DistanceToEnemy() <= c.AI_GetAttributes().Get_OuterAttackZoneRadius();
			if (unk1)
				return false;
			return true;
		}
		break;
	case ACTIONTYPE_LoadWeapon:
		{
			bool unk2 = c.AI_GetBrain().Get_DistanceToEnemy() <= c.AI_GetAttributes().Get_OuterAttackZoneRadius();
			if (unk2)
				return false;
			return true;
		}
		break;
	case ACTIONTYPE_ArmWeapon:
		return true;
		break;
	case ACTIONTYPE_EvadeBackpedal:
		if (c.Item_IsMeleeInHand())
			return false;
		break;
	}
	return parent::CheckActionPreconditions(action, Brain);








}

// Carries out the AI's actions. Arming counts as done at once. In a melee attack a saw carrier also presses the
// heavy attack. Loading presses reload until the rifle has ammo. The rest goes to Human.
void char_script_Order::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x108f9bf0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Order);
	switch (action)
	{
	case ACTIONTYPE_INVALID:
		switch (event) { default: break; }
		break;
	case ACTIONTYPE_ArmWeapon:
		switch (event)
		{
		break; // The generated event switch places two breaks before its first case here.
		break;
		case SE_ActionTick:
			c.AI_NotifyActionComplete();
			break;
		}
		break;
	case ACTIONTYPE_AttackMelee:
		switch (event)
		{
		break; // The generated event switch places a break before its first case.
		case SE_ActionStart:
		case SE_ActionTick:
			Brain.Set_IgnoreQuadrantToAttack(true);
			if (!c.bSawMotorIsOn && (c.IsCharacterSawOrder() || c.bHumanCharIsCurtis))
				c.PressButton(4);
			c.Stalk_UpdateAIInput(Brain);
			break;
		}
		break;
	case ACTIONTYPE_LoadWeapon:
		switch (event)
		{
		break; // The generated event switch places a break before its first case.
		case SE_ActionStart:
		case SE_ActionTick:
			if (!Order_WeaponIsRifle())
				c.AI_NotifyActionComplete();
			c.PressButton(63);
			if (c.Weapon_HasAmmo())
				c.AI_NotifyActionComplete();
			break;
		}
		break;
	default:
		parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted);
		break;
	}













































































































}



// Adds no wound types for the Order soldier. The Human class chooses one unless that has been done already.
void char_script_Order::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x108f9d60
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Order);
	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
void char_script_Order::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x108f9db0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Order);
	if (!bHandled)
		parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}


// Runs a named script. "OrderFear" makes the soldier look for a target, turn to it and play a frightened
// reaction; every other name goes to the Human class.
bool char_script_Order::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x108f9e00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Order);
	if (ScriptName == TIDStringLiteral("OrderFear"))
	{
		c.Target_FindProspects();
		c.Target_FindCharacterProspects();
		c.stalkTarget = c.GetCharacterTarget(false);
		c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f);
		c.Blend(sq_idx_Human_R3_Fear_In, 0, 10, false);
		return true;
	}
	else
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);


}






// Updates the variables, ticks the states and runs the conditional scripts. On the first tick it also runs the
// one-time script that arms the soldier.
void char_script_Order::TickStateManager(float elapsed) // FUNCTION: SHH 0x108f9f30
{


	SCRIPT_CHARACTER_CONTEXT(char_script_Order);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);
	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);
	c.ExecuteConditionalScripts(elapsed);
}



// Updates the Human variables and adds none of its own.
void char_script_Order::UpdateVariables(float elapsed) // FUNCTION: SHH 0x108f9fb0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Order);
	parent::UpdateVariables(elapsed);
}






// Arms the soldier on the first tick with a pipe or a rifle, as set in the editor, or with one of the two at
// random when the setting is neither of them nor "None". The ammo never runs out.
void char_script_Order::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x108f9fe0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Order);
	int iMelee = -1;
	int iRanged = -1;
	int iSlot = -1;
	int iWeapon = -1;
	if (c.Order_WeaponIsPipe())
		iWeapon = 0;
	else if (c.Order_WeaponIsRifle())
		iWeapon = 1;
	else if (!c.Order_WeaponIsNone())
		iWeapon = c.giRandom(0, 1);
	switch (iWeapon)
	{
	case 0:
		iSlot = 1;
		iMelee = c.IV.Pipe_ID;
		Order_SetWeapon("Pipe");
		break;
	case 1:
		iSlot = 2;
		iRanged = c.IV.Rifle_ID;
		Order_SetWeapon("Rifle");
		break;
	}
	c.IV.SetLoadout(iMelee, iRanged, -1, iSlot, true);
	c.SetUnlimitedAmmo(true);
	parent::ExecuteFirstScriptTick(elapsed);











}




// Runs the parent's per-tick script and adds nothing.
void char_script_Order::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x108fa0f0
{



	SCRIPT_CHARACTER_CONTEXT(char_script_Order);





	parent::ExecuteConditionalScripts(elapsed);

	if (c.Health_GetPoints() > 0.0f) { /* No character-specific script in this branch. */ }













}


// Compiler-generated in this object:




// FUNCTION: SHH 0x108fc420 ??_Echar_script_Order@@UAEPAXI@Z
// FUNCTION: SHH 0x108fc190 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Order@@@scripting@@UAEPAUTScriptCharacter@2@XZ
// Sets the starting values of the script variables, with the human stunned animation for the stun.
inline void char_script_Order::InitLocals() // FUNCTION: SHH 0x108fc3f0
{
	parent::InitLocals();
	sStun = sq_idx_Human_Stunned_Base;
}

// FUNCTION: SHH 0x108fa4f0 ?Init@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXXZ

// FUNCTION: SHH 0x108fa510 ?Enter@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXXZ

// FUNCTION: SHH 0x108fa560 ?Exit@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXXZ

// FUNCTION: SHH 0x108fa590 ?SetAnim@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXXZ

// FUNCTION: SHH 0x108fa5d0 ?ScoreControl@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAE_NXZ

// FUNCTION: SHH 0x108fa610 ?ExecuteNavigation@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXM@Z

// FUNCTION: SHH 0x108fa690 ?ExecuteMoves@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXM@Z

// FUNCTION: SHH 0x108fa6b0 ?DuringCommitted@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXM@Z

// FUNCTION: SHH 0x108fc090 ??_G?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEPAXI@Z

// FUNCTION: SHH 0x108fa6d0 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Order@@@scripting@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x108fa700 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Order@@@scripting@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x108fa780 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Order@@@scripting@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x108fa7b0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Order@@@scripting@@UAEPBDXZ

// FUNCTION: SHH 0x108fc150 ??_G?$TScriptStateImpl@Uchar_script_Order@@@scripting@@UAEPAXI@Z

// FUNCTION: SHH 0x108fa7d0 ?Init@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXXZ

// FUNCTION: SHH 0x108fa7f0 ?Enter@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXXZ

// FUNCTION: SHH 0x108fa900 ?Exit@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXXZ

// FUNCTION: SHH 0x108fa9a0 ?SetAnim@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXXZ

// FUNCTION: SHH 0x108fab30 ?ScoreControl@?$TScriptState_stalk@Uchar_script_Order@@@@UAE_NXZ

// FUNCTION: SHH 0x108faf00 ?ExecuteNavigation@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXM@Z

// FUNCTION: SHH 0x108fb020 ?ExecuteMoves@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXM@Z

// FUNCTION: SHH 0x108fb500 ?DuringCommitted@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXM@Z

// FUNCTION: SHH 0x108fc0d0 ??_G?$TScriptState_stalk@Uchar_script_Order@@@@UAEPAXI@Z

// FUNCTION: SHH 0x108fb540 ?Init@?$TScriptState_precision@Uchar_script_Order@@@@UAEXXZ

// FUNCTION: SHH 0x108fb560 ?Enter@?$TScriptState_precision@Uchar_script_Order@@@@UAEXXZ

// FUNCTION: SHH 0x108fb6d0 ?Exit@?$TScriptState_precision@Uchar_script_Order@@@@UAEXXZ

// FUNCTION: SHH 0x108fb820 ?SetAnim@?$TScriptState_precision@Uchar_script_Order@@@@UAEXXZ

// FUNCTION: SHH 0x108fb860 ?ScoreControl@?$TScriptState_precision@Uchar_script_Order@@@@UAE_NXZ

// FUNCTION: SHH 0x108fbc40 ?ExecuteNavigation@?$TScriptState_precision@Uchar_script_Order@@@@UAEXM@Z

// FUNCTION: SHH 0x108fbfc0 ?ExecuteMoves@?$TScriptState_precision@Uchar_script_Order@@@@UAEXM@Z

// FUNCTION: SHH 0x108fbfe0 ?DuringCommitted@?$TScriptState_precision@Uchar_script_Order@@@@UAEXM@Z

// FUNCTION: SHH 0x108fc110 ??_G?$TScriptState_precision@Uchar_script_Order@@@@UAEPAXI@Z

