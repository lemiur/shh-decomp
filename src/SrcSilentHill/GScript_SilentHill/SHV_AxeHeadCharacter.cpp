#include "SHV_AxeHeadCharacter.h"
#include "SHV_BaseState_Interaction.h"
#include "SHV_AxeHeadState_Idle.h"
#include "SHV_AxeHeadState_Nav.h"
#include "SHV_AxeHeadState_Stalk.h"
#include "SHV_NightmareState_Death.h"
#include "StdDynArray.hpp"
// FUNCTION: SHH 0x10992e80 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_AxeHead@@@scripting@@UAEPAUTScriptCharacter@2@XZ
static scripting::TScriptCharacterDefImpl<char_script_AxeHead> tmp_cs_AxeHead_("AxeHead"); bool char_script_AxeHead::m_unDeadStripped; SCRIPT_CHARACTER_CLASS_INFO(char_script_AxeHead) // FUNCTION: SHH 0x1098fa40 // FUNCTION: SHH 0x1098fac0
	m_classInfo->m_attackTable.Add("a_Axehead");
	m_classInfo->m_reactionTable.Add("r_Axehead");
	m_classInfo->m_bodyTable = "b_Axehead";
	m_classInfo->m_soundTable = "s_AxeHead";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "AxeHead";
	m_classInfo->m_categories.Add("AxeHead");
	RegisterBoneGroup(1, "upperBody");
	RegisterBoneGroup(2, "lowerBody");
	RegisterBoneGroup(14, "head");
	RegisterBoneGroup(3, "lArm");
	RegisterBoneGroup(4, "rArm");
	RegisterBoneGroup(5, "lHand");
	RegisterBoneGroup(6, "rHand");
	RegisterBoneGroup(7, "fullBody");
	RegisterBoneGroup(10, "face_eyeballs");
	RegisterBoneGroup(11, "face_brows");
	RegisterBoneGroup(12, "face_eyelids");
	RegisterBoneGroup(13, "face_mouth");
	RegisterBoneGroup(14, "face_head");
	FacialAnimation_Setup("", "", "", "", "");







}
void char_script_AxeHead::AddStates() // FUNCTION: SHH 0x1098fc50
{

	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead);
	TScriptState_interaction<char_script_AxeHead>* new_state_interaction = new TScriptState_interaction<char_script_AxeHead>(this); AddState(new_state_interaction);
	TScriptState_axehead_idle<char_script_AxeHead>* new_state_axehead_idle = new TScriptState_axehead_idle<char_script_AxeHead>(this); AddState(new_state_axehead_idle);
	TScriptState_axehead_navigation<char_script_AxeHead>* new_state_axehead_navigation = new TScriptState_axehead_navigation<char_script_AxeHead>(this); AddState(new_state_axehead_navigation);
	TScriptState_axehead_stalk<char_script_AxeHead>* new_state_axehead_stalk = new TScriptState_axehead_stalk<char_script_AxeHead>(this); AddState(new_state_axehead_stalk);
	TScriptState_nightmare_death<char_script_AxeHead>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_AxeHead>(this); AddState(new_state_nightmare_death);
}
void char_script_AxeHead::InitCollision() // FUNCTION: SHH 0x1098ff50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead);
	m_capsule_Dbind_hips = DefineCollisionCapsule("Dbind_hips", 0x8000);


	m_capsule_Dbind_rightupleg = DefineCollisionCapsule("Dbind_rightupleg", 0x10000);
	m_capsule_Dbind_rightleg = DefineCollisionCapsule("Dbind_rightleg", 0x20000);
	m_capsule_Dbind_rightfoot = DefineCollisionCapsule("Dbind_rightfoot", 0x40000);


	m_capsule_Dbind_leftupleg = DefineCollisionCapsule("Dbind_leftupleg", 0x100000);
	m_capsule_Dbind_leftleg = DefineCollisionCapsule("Dbind_leftleg", 0x200000);
	m_capsule_Dbind_leftfoot = DefineCollisionCapsule("Dbind_leftfoot", 0x400000);


	m_capsule_Dbind_spine3 = DefineCollisionCapsule("Dbind_spine3", 0xf000);


	m_capsule_Dbind_head = DefineCollisionCapsule("Dbind_head", 0x1000);

	m_capsule_Dbind_leftaxe2 = DefineCollisionCapsule("Dbind_leftaxe2", 0x5000);
	m_capsule_Dbind_rightaxe2 = DefineCollisionCapsule("Dbind_rightaxe2", 0x3000);


	m_capsule_Dbind_leftarm = DefineCollisionCapsule("Dbind_leftarm", 0x20000000);
	m_capsule_Dbind_leftforearm = DefineCollisionCapsule("Dbind_leftforearm", 0x10000000);
	m_capsule_Dbind_lefthand = DefineCollisionCapsule("Dbind_lefthand", 0x40000000);


	m_capsule_Dbind_rightarm = DefineCollisionCapsule("Dbind_rightarm", 0x2000000);
	m_capsule_Dbind_rightforearm = DefineCollisionCapsule("Dbind_rightforearm", 0x1000000);
	m_capsule_Dbind_rightforearm1 = DefineCollisionCapsule("Dbind_rightforearm1", 0x1000000);
	m_capsule_Dbind_righthand = DefineCollisionCapsule("Dbind_righthand", 0x4000000);

}
void char_script_AxeHead::PreCache() // FUNCTION: SHH 0x10990150
{
	parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead);
	c.SoundPreCache("axehead");
	c.SoundPreCache("axehead_slurp13");
	c.SoundPreCache("axehead_breath_long1");
	c.FX_PreCache(TIDStringLiteral("IDS_FX_AXEHEADSMASH"));
}
void char_script_AxeHead::InitScript() // FUNCTION: SHH 0x109901f0
{
	parent::InitScript(); SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead);
	c.SoundCache("axehead", -1);
	c.sfxSlurp = c.SoundCache("axehead_slurp13", -1);
	c.sfxBreathLong = c.SoundCache("axehead_breath_long1", -1);



	if (c.GetCurrentDifficulty() == 1)
	{
		c.Health_InitialSetup(165.0f, 165.0f);
		c.Health_SetCritical(10.0f);
		c.Stun_Setup(165.0f, 165.0f);
		c.Stun_SetRegenRate(0.5f);
	}
	else
	{
		c.Health_InitialSetup(110.0f, 110.0f);
		c.Health_SetCritical(10.0f);
		c.Stun_Setup(110.0f, 110.0f);
		c.Stun_SetRegenRate(0.5f);
	}

	c.Mesh_Hide("AxeHead_Decap_body");



	c.SetFrontHitAngle(60.0f);


	c.baseGrowingBoundSet = c.GrowingBound_Create(c.CharacterBound_GetRadius() * 3.0, 0.0f, 6, 0.0f);








	c.iCurrentWatch = 5;

	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, tConsecTimeSpentReacting, "tConsecTimeSpentReacting", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, tBufferForRecentReaction, "tBufferForRecentReaction", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;



}
void char_script_AxeHead::InitInLevel() // FUNCTION: SHH 0x10990430
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); }
#include "AIBrain.h"
void char_script_AxeHead::StartFX() // FUNCTION: SHH 0x10990450
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); }
#include "../GGame_SilentHill/SHV_AIEnumValues.h"
void char_script_AxeHead::StopFX() // FUNCTION: SHH 0x10990470
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); }
// Does nothing beyond the parent's tick.
void char_script_AxeHead::TickScript(float elapsed) // FUNCTION: SHH 0x10990490
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); }
// Adds one condition to the parent's: flag 0x100000 holds only during the desperation attack.
bool char_script_AxeHead::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x109904c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);
	if (moveCondition & 0x100000)
		pass &= c.IsCurSequence(sq_idx_AxeHead_Desperation);


	return pass;
}
void char_script_AxeHead::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10990530
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead);
	parent::ExecuteCommonMoves(elapsed);

	const bool bLightAttack = c.gbCommand_WasOn(5, 10, 0, 2);
	const bool bBackAttack = bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f);
	const bool bLeftAttack = bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 90.0f);
	const bool bRightAttack = bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f);
	const bool bFrontAttack = bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f);
	const bool bHeavyAttack = c.gbCommand_WasOn(4, 10, 0, 2);
	const bool bGrab = bHeavyAttack && bLightAttack && (c.AI_GetTargetCharClass() == 1);

	c.iGetHealth = (int)c.Health_GetPoints();




	if (c.CurSequence_GetIndex() != sq_idx_AxeHead_Crouch_Idle)
	{
		if (!c.IsInInfoBound(13, 0, 0, 0) && c.rTargetHeightDiff <= 15.0)
			c.AI_Blend(bGrab, sq_idx_AxeHead_GrappleAttempt, 0, 10, true, 24);

		if (c.iGetHealth <= 60)
		{
			c.AI_Blend(bHeavyAttack, sq_idx_AxeHead_Desperation, 0, 10, false, 24);
			c.AI_Blend(bRightAttack, sq_idx_AxeHead_SliceRight, 0, 10, false, 24);
		}


		c.AI_Blend(bBackAttack, sq_idx_AxeHead_ClawSwipe, 0, 10, false, 24);
		c.AI_Blend(bRightAttack, sq_idx_AxeHead_SliceRight, 0, 10, false, 24);
		c.AI_Blend(bLeftAttack, sq_idx_AxeHead_SliceLeft, 0, 10, false, 24);

		if (c.Target_IsSqCat(_sqcat_stalk, -1))
			c.AI_Blend(bFrontAttack, sq_idx_AxeHead_SliceUp, 0, 10, false, 24);

		if (c.InReactionForAmountOfTime(3.0f))
		{
			c.AI_Blend(true, sq_idx_AxeHead_SliceLeft, 0, 10, false, 24);
			c.AI_Blend(true, sq_idx_AxeHead_SliceRight, 0, 10, false, 24);
		}
	}
	else
	{





		c.AI_Blend(true, sq_idx_AxeHead_Crouch_Attack, 0, 10, false, 24);
	}



}
bool char_script_AxeHead::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10990a20
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_AxeHead::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x10990a50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead);
	switch (action)
	{
	case ACTIONTYPE_INVALID:
		switch (event) { default: break; }
		break;
	case ACTIONTYPE_RushEnemy:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_MovementRigidity(10.0f);
			c.eAINavMode = SCRIPTNAV_CombatRush;
			break;
		case SE_ActionTick:
		{
			c.rBrainDistToEnemy = Brain.Get_DistanceToDest();
			float rUrgencySpeed = c.UrgencyToMagnitude(Brain.Get_MoveUrgency());
			if (c.nav_State == RUNNING)
				rUrgencySpeed = 1.0f;
			else if (c.nav_State == WALKING)
				rUrgencySpeed = 0.5f;
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), rUrgencySpeed, false);
			break;
		}
		case SE_ActionEnd:
			c.eAINavMode = SCRIPTNAV_Normal;
			break;
		}
		break;
	case ACTIONTYPE_ApproachEnemy:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_MovementRigidity(10.0f);
			break;
		case SE_ActionTick:
			c.PressButton(7);
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), c.UrgencyToMagnitude(Brain.Get_MoveUrgency()), false);
			break;
		}
		break;
	case ACTIONTYPE_DestroyBreakables:
		switch (event)
		{
		break;
		case SE_ActionStart:
			c.Blend(sq_idx_AxeHead_DoorChop, 0, 10, false);
			break;
		case SE_ActionTick:
		{
			int enemyID = Brain.Get_TargetObject(); // original dead store kept under /Od
			c.Blend(sq_idx_AxeHead_DoorChop, 0, 10, false);
			break;
		}
		}
		break;
	case ACTIONTYPE_FaceTarget:
		switch (event)
		{
		break;
		break;
		case SE_ActionTick:
		{
			TVector vFacing;
			c.AI_GetFacingToTarget(vFacing);
			float fAngle = c.AI_GetAngleToFacing(vFacing);
			if (MAbs(fAngle) > 15.0)
			{
				if (fAngle < 0.0)
					c.AI_PressMovementLocal(TVector(-1.0f, 0.0f, 0.0f), 1.0f, false);
				else
					c.AI_PressMovementLocal(TVector(1.0f, 0.0f, 0.0f), 1.0f, false);
			}
			break;
		}
		}
		break;
	default:
		parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted);
		break;
	}



}
bool char_script_AxeHead::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x10990e40
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead);
	if (ScriptName == TIDStringLiteral("IsAxehead"))
	{
		c.IMS_ScriptOverride(true);
		return true;
	}
	else
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}
// Adds no wound types for the AxeHead. The parent chooses one unless that has been done already.
void char_script_AxeHead::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10990f20
{ SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }
// Adds no wound effects for the AxeHead. The parent takes care of the wound unless that has been done already.
void char_script_AxeHead::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10990f70
{ SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }


// Updates the variables and ticks the states. Then runs the conditional scripts, and on the first tick the
// one-time script before them.
void char_script_AxeHead::TickStateManager(float elapsed) // FUNCTION: SHH 0x10990fc0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);

	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);

	c.ExecuteConditionalScripts(elapsed);
}


// Counts up the time since the last taunt and picks the death animation: one for lying on the back, one for
// lying on the front, and otherwise a fall away from the target.
void char_script_AxeHead::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10991040
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead);
	parent::UpdateVariables(elapsed);
	c.tTauntTimer++;
	if (c.IsSqCat(_sqcat_knockdown, -1))
		c.sDeath = sq_idx_AxeHead_OnBack_Death;
	else if (c.IsSqCat(_sqcat_knockedfacedown, -1))
		c.sDeath = sq_idx_AxeHead_OnFront_Death;
	else if (MAbs(c.Target_Angle(c.stalkTarget)) > 90.0)
		c.sDeath = sq_idx_AxeHead_Death_FallForward;
	else
		c.sDeath = sq_idx_AxeHead_Death_FallBackward;




}



// Runs the parent's first-tick script and adds nothing.
void char_script_AxeHead::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10991140
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); parent::ExecuteFirstScriptTick(elapsed);


}


// Tracks how long the AxeHead has been reacting to hits without being stunned. The count rises by one per tick,
// and falls again once 12 ticks have passed without a reaction. The up and left slices speed up when it is
// high.
void char_script_AxeHead::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x10991170
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead);
	parent::ExecuteConditionalScripts(elapsed);
	if (c.Health_GetPoints() > 0.0f)
	{
		if (c.IsSqCat(_sqcat_reaction, -1) && !c.IsSqCat(_sqcat_stunned, -1))
		{
			c.tConsecTimeSpentReacting++;
			c.tBufferForRecentReaction = 12;
		}
		else if (c.tBufferForRecentReaction > 0)
			c.tBufferForRecentReaction--;
		else if (c.tConsecTimeSpentReacting > 0)
			c.tConsecTimeSpentReacting--;
	}























}




// Does nothing. The AxeHead keeps its bounds as they are.
void char_script_AxeHead::Bounds_Update() // FUNCTION: SHH 0x10991260
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); // NOTE: original declares c and never uses it




































}



// Picks one of the four forward walks at random. Returns false and leaves the sequence alone when the stick
// speed is outside the walking range.
bool char_script_AxeHead::Nav_SelectWalkSequence(short& sequence) // FUNCTION: SHH 0x10991280
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead);
	if (!(c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Min && c.replicatedControls.ctrlSpeed < c.Walk_Stick_Max))
		return false;

	const int iRandomWalk = c.giRandom(0, 3);
	sequence = sq_idx_AxeHead_WalkF_1;
	if (iRandomWalk == 0)
		sequence = sq_idx_AxeHead_WalkF_2;
	else if (iRandomWalk == 1)
		sequence = sq_idx_AxeHead_WalkF_3;
	else if (iRandomWalk == 2)
		sequence = sq_idx_AxeHead_WalkF_4;

	return true;
}


// Header-owned and compiler-generated in this object:
// FUNCTION: SHH 0x10991970 ?Init@?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991990 ?Enter@?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991a00 ?Exit@?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991a60 ?SetAnim@?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991a80 ?ScoreControl@?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAE_NXZ
// FUNCTION: SHH 0x10991aa0 ?ExecuteNavigation@?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10991b20 ?ExecuteMoves@?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10991b40 ?DuringCommitted@?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10991bc0 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_AxeHead@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10991bf0 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_AxeHead@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10991c70 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_AxeHead@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10991ca0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_AxeHead@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x10991cc0 ?Init@?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991ce0 ?Enter@?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991d20 ?Exit@?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991d40 ?SetAnim@?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991d80 ?ScoreControl@?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAE_NXZ
// FUNCTION: SHH 0x10991da0 ?ExecuteNavigation@?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10991e30 ?ExecuteMoves@?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10991e50 ?DuringCommitted@?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10991e70 ?Init@?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991e90 ?Enter@?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991f10 ?Exit@?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991f80 ?SetAnim@?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10992010 ?ScoreControl@?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAE_NXZ
// FUNCTION: SHH 0x109923e0 ?ExecuteNavigation@?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x109927f0 ?ExecuteMoves@?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10992810 ?DuringCommitted@?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10992830 ?Init@?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10992850 ?Enter@?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x109928d0 ?Exit@?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10992940 ?SetAnim@?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10992980 ?ScoreControl@?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAE_NXZ
// FUNCTION: SHH 0x10992a20 ?ExecuteNavigation@?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10992a60 ?ExecuteMoves@?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10992b10 ?DuringCommitted@?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10992b50 ?Init@?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10992b70 ?Enter@?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10992ba0 ?Exit@?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10992bd0 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10992c00 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAE_NXZ
// FUNCTION: SHH 0x10992c80 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10992ca0 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10992cd0 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10992d00 ??_G?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10992d40 ??_G?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10992d80 ??_E?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10992dc0 ??_G?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10992e00 ??_G?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10992e40 ??_G?$TScriptStateImpl@Uchar_script_AxeHead@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x10993370 ??_Echar_script_AxeHead@@UAEPAXI@Z
