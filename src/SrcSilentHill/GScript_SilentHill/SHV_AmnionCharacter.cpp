// flags: /D GCORE_IMPORT
#include "SHV_AmnionCharacter.h"
#include "SHV_AmnionState_Idle.h"
#include "SHV_AmnionState_Nav.h"
#include "SHV_NightmareState_Death.h"
#include "AIBrain.h"
#include "StdDynArray.hpp"
#include "SHV_SequenceCategories.h"
#include "GO.h"
// Registers the Amnion script and names its attack, reaction, body and sound tables.
static scripting::TScriptCharacterDefImpl<char_script_Amnion> tmp_cs_Amnion_("Amnion"); bool char_script_Amnion::m_unDeadStripped; SCRIPT_CHARACTER_CLASS_INFO(char_script_Amnion) // FUNCTION: SHH 0x10a89580 // FUNCTION: SHH 0x10a89600
	m_classInfo->m_attackTable.Add("a_Amnion");
	m_classInfo->m_reactionTable.Add("r_Amnion");
	m_classInfo->m_bodyTable = "b_Amnion";
	m_classInfo->m_soundTable = "s_Amnion";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Amnion";
	m_classInfo->m_categories.Add("Amnion");
}
// Gives the Amnion its three states: idle, moving and death.
void char_script_Amnion::AddStates() // FUNCTION: SHH 0x10a896b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	TScriptState_amnion_idle<char_script_Amnion>* new_state_amnion_idle = new TScriptState_amnion_idle<char_script_Amnion>(this); AddState(new_state_amnion_idle);
	TScriptState_amnion_nav<char_script_Amnion>* new_state_amnion_nav = new TScriptState_amnion_nav<char_script_Amnion>(this); AddState(new_state_amnion_nav);
	TScriptState_nightmare_death<char_script_Amnion>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_Amnion>(this); AddState(new_state_nightmare_death);
}
// Defines the hit capsules of the head, body, legs and six arms, each with its hit location.
void char_script_Amnion::InitCollision() // FUNCTION: SHH 0x10a89880
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	m_capsule_Dhead = DefineCollisionCapsule("Dhead", 0x80);
	m_capsule_DupperChair = DefineCollisionCapsule("DupperChair", 0x800);
	m_capsule_Dspine = DefineCollisionCapsule("Dspine", 0x80);
	m_capsule_Dspine2 = DefineCollisionCapsule("Dspine2", 0x80);
	m_capsule_DleftTopHand = DefineCollisionCapsule("DleftTopHand", 0x40000000);
	m_capsule_DleftTopForearm2 = DefineCollisionCapsule("DleftTopForearm2", 0x40000000);
	m_capsule_DleftTopForearm1 = DefineCollisionCapsule("DleftTopForearm1", 0x100000);
	m_capsule_DleftTopArm = DefineCollisionCapsule("DleftTopArm", 0x100000);
	m_capsule_DleftCenterHand = DefineCollisionCapsule("DleftCenterHand", 0x20000000);
	m_capsule_DleftCenterForearm2 = DefineCollisionCapsule("DleftCenterForearm2", 0x20000000);
	m_capsule_DleftCenterForearm1 = DefineCollisionCapsule("DleftCenterForearm1", 0x20000000);
	m_capsule_DleftCenterArm = DefineCollisionCapsule("DleftCenterArm", 0x20000000);
	m_capsule_DleftBottomHand = DefineCollisionCapsule("DleftBottomHand", 0x10000000);
	m_capsule_DleftBottomForearm2 = DefineCollisionCapsule("DleftBottomForearm2", 0x10000000);
	m_capsule_DleftBottomForearm1 = DefineCollisionCapsule("DleftBottomForearm1", 0x10000000);
	m_capsule_DleftBottomArm = DefineCollisionCapsule("DleftBottomArm", 0x10000000);
	m_capsule_DleftLeg = DefineCollisionCapsule("DleftLeg", 0x80);
	m_capsule_DleftUpLeg = DefineCollisionCapsule("DleftUpLeg", 0x80);
	m_capsule_DrightTopHand = DefineCollisionCapsule("DrightTopHand", 0x4000000);
	m_capsule_DrightTopForearm2 = DefineCollisionCapsule("DrightTopForearm2", 0x4000000);
	m_capsule_DrightTopForearm1 = DefineCollisionCapsule("DrightTopForearm1", 0x10000);
	m_capsule_DrightTopArm = DefineCollisionCapsule("DrightTopArm", 0x10000);
	m_capsule_DrightCenterHand = DefineCollisionCapsule("DrightCenterHand", 0x2000000);
	m_capsule_DrightCenterForearm2 = DefineCollisionCapsule("DrightCenterForearm2", 0x2000000);
	m_capsule_DrightCenterForearm1 = DefineCollisionCapsule("DrightCenterForearm1", 0x2000000);
	m_capsule_DrightCenterArm = DefineCollisionCapsule("DrightCenterArm", 0x2000000);
	m_capsule_DrightBottomHand = DefineCollisionCapsule("DrightBottomHand", 0x1000000);
	m_capsule_DrightBottomForearm2 = DefineCollisionCapsule("DrightBottomForearm2", 0x1000000);
	m_capsule_DrightBottomForearm1 = DefineCollisionCapsule("DrightBottomForearm1", 0x1000000);
	m_capsule_DrightBottomArm = DefineCollisionCapsule("DrightBottomArm", 0x1000000);
	m_capsule_DrightLeg = DefineCollisionCapsule("DrightLeg", 0x80);
	m_capsule_DrightUpLeg = DefineCollisionCapsule("DrightUpLeg", 0x80);
}
// Loads the Amnion's effects and throw camera in advance. The call for its sounds does nothing.
void char_script_Amnion::PreCache() // FUNCTION: SHH 0x10a89c00
{
	parent::PreCache();
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	c.SoundPreCache("amnion");
	c.AnimCam_PreCache("CAM_AMN_BF_Throw");
	c.FX_PreCache(TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_AMN_HF_ACIDTELL"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_AMN_HF_ACID"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_AMN_ARMIMPALE_IMPACT"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_AMN_HF_BODYLANDIMPACT"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_AMN_BF_ACID"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_BLOOD_IMPACT01"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_AMN_ARMIMPALE_PULLOUT"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_AMN_DROOL"));
}
// Sets the health and replaces the default collision shape with separate ones for its legs and body.
void char_script_Amnion::InitScript() // FUNCTION: SHH 0x10a89f40
{
	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	c.SoundCache("amnion", -1);
	c.Health_InitialSetup(c.rHFHealthStart, c.rHFHealthStart);
	c.Health_SetCritical(50.0f);
	c.iCurrentWatch = 5;
	m_HFFrontLULeg = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 0.5f, TVector(0.0f, -70.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f), TIDStringLiteral("leftTopForearm1"), TVector::ZERO);
	m_HFFrontLDLeg = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 0.5f, TVector(0.0f, -30.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f), TIDStringLiteral("leftTopForearm2"), TVector::ZERO);
	m_HFFrontRULeg = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 0.5f, TVector(0.0f, 70.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f), TIDStringLiteral("rightTopForearm1"), TVector::ZERO);
	m_HFFrontRDLeg = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 0.5f, TVector(0.0f, 30.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f), TIDStringLiteral("rightTopForearm2"), TVector::ZERO);
	m_HFMidLULeg = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 0.5f, TVector(0.0f, -70.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f), TIDStringLiteral("leftCenterForearm1"), TVector::ZERO);
	m_HFMidLDLeg = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 0.5f, TVector(0.0f, -40.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f), TIDStringLiteral("leftCenterForearm2"), TVector::ZERO);
	m_HFMidRULeg = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 0.5f, TVector(0.0f, 70.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f), TIDStringLiteral("rightCenterForearm1"), TVector::ZERO);
	m_HFMidRDLeg = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 0.5f, TVector(0.0f, 40.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f), TIDStringLiteral("rightCenterForearm2"), TVector::ZERO);
	m_HFBackLULeg = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 0.5f, TVector(0.0f, -50.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f), TIDStringLiteral("leftBottomForearm1"), TVector::ZERO);
	m_HFBackLDLeg = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 0.5f, TVector(0.0f, -50.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f), TIDStringLiteral("leftBottomForearm2"), TVector::ZERO);
	m_HFBackRULeg = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 0.5f, TVector(0.0f, 50.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f), TIDStringLiteral("rightBottomForearm1"), TVector::ZERO);
	m_HFBackRDLeg = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 0.5f, TVector(0.0f, 50.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f), TIDStringLiteral("rightBottomForearm2"), TVector::ZERO);
	m_WBoundHandle = c.CreateBoundToOffsetCharacterProxyBoundSphere(true, 90.0f, TVector(0.0f, 90.0f, 0.0f));
	m_BodyBound = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 10.0f, TVector(0.0f, -25.0f, 0.0f), TVector(0.0f, 25.0f, 0.0f), TIDStringLiteral("spine"), TVector::ZERO);
	m_OriginBound = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 0.5f, TVector(0.0f, 0.0f, 0.0f), TVector(0.0f, 50.0f, 0.0f), TIDStringLiteral("origin"), TVector::ZERO);
	c.RemoveCharacterBoundFromWorld();
	c.AddBoundToWorld(m_HFFrontLULeg);
	c.AddBoundToWorld(m_HFFrontLDLeg);
	c.AddBoundToWorld(m_HFFrontRULeg);
	c.AddBoundToWorld(m_HFFrontRDLeg);
	c.AddBoundToWorld(m_HFMidLULeg);
	c.AddBoundToWorld(m_HFMidLDLeg);
	c.AddBoundToWorld(m_HFMidRULeg);
	c.AddBoundToWorld(m_HFMidRDLeg);
	c.AddBoundToWorld(m_HFBackLULeg);
	c.AddBoundToWorld(m_HFBackLDLeg);
	c.AddBoundToWorld(m_HFBackRULeg);
	c.AddBoundToWorld(m_HFBackRDLeg);
	c.AddBoundToWorld(m_WBoundHandle);
	c.AddBoundToWorld(m_BodyBound);
	c.AnimCam_Load("CAM_AMN_BF_Throw");
	GA_AMN_BFThrow_CAM = c.AnimCam_GetId("CAM_AMN_BF_Throw");
}
// Starts the fight with a taunt and lets the AI use melee attacks.
void char_script_Amnion::InitInLevel() // FUNCTION: SHH 0x10a8af10
{
	parent::InitInLevel();
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	c.Tween(sq_idx_Amnion_HF_Taunt, 0, 0, false);
	c.AI_GetBrain().Set_CanAttackMelee(true);
}
// Does nothing: neither the Amnion nor the classes it derives from have effects to start here.
void char_script_Amnion::StartFX() // FUNCTION: SHH 0x10a8af60
{
	parent::StartFX();
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
}
// Does nothing: neither the Amnion nor the classes it derives from have effects to stop here.
void char_script_Amnion::StopFX() // FUNCTION: SHH 0x10a8af80
{
	parent::StopFX();
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
}
// Forces a big reaction at set health levels, and changes to the belly-forward form below 350 health.
void char_script_Amnion::TickScript(float elapsed) // FUNCTION: SHH 0x10a8afa0
{
	parent::TickScript(elapsed);
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	if (!c.bFirstTickHappened)
	{
		c.bFirstTickHappened = true;
		c.SetOldMeleeWeaponCollisionFlag(true);
	}
	if (c.bAmnIsHF)
	{
		float rHealth = c.Health_GetPoints();
		if (rHealth < c.rBFHealthStart && !c.IsSqCat(_sqcat_stunned, -1) && !c.IsSqCat(_sqcat_reaction, -1))
		{
			c.SwitchToAmnBellyForward();
			c.Amnion_TriggerCine();
		}
		else if (rHealth <= c.rHealthDoBigReaction && rHealth >= c.rBFHealthStart)
		{
			c.bDoHFImpale = true;
			c.rHealthDoBigReaction = rHealth - c.rHealthDeltaBigR;
			c.Trans(sq_idx_Amnion_HF_R3_HeadHit, 10, 0, 0.0f, false);
		}
	}
	else
	{
		float rHealth = c.Health_GetPoints();
		if (rHealth <= c.rHealthDoBigReaction && !c.Health_Critical() && !c.IsSqCat(_sqcat_stunned, -1))
		{
			c.bDoBFImpale = true;
			c.Health_SetAmount(c.rHealthDoBigReaction);
			c.rHealthDoBigReaction = rHealth - c.rHealthDeltaBigR;
			c.Trans(sq_idx_Amnion_BF_R3_StomachHit, 10, 0, 0.0f, false);
		}
	}
}
// Tests the Amnion's own move conditions, such as its form, its projectile immunity and low health.
bool char_script_Amnion::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10a8b170
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);
	if (moveCondition & 0x400000)
		pass &= c.bAmnIsHF;
	if (moveCondition & 0x200000)
		pass &= c.bProjImmune;
	if (moveCondition & 0x800000)
		pass &= (c.IsCurSequence(sq_idx_Amnion_BF_Stunned) || c.IsCurSequence(sq_idx_Amnion_BF_R1_StunnedStomach));
	if (moveCondition & 0x8000)
		pass &= (c.Health_GetPoints() <= c.Health_GetCriticalPoints());
	if (moveCondition & 0x10000)
		pass &= (c.Health_GetPoints() <= 75.0);
	return pass;
}
// Offers the attacks of its current form to the AI. The inputs count only if a player controls it.
void char_script_Amnion::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10a8b2c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	parent::ExecuteCommonMoves(elapsed);
	const bool bLightAttack = c.gbCommand_WasOn(5, 10, 0, 2);
	const bool bBackAttack = bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f);
	const bool bLeftAttack = bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 90.0f);
	const bool bRightAttack = bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f);
	const bool bFrontAttack = bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f);
	const bool bHeavyAttack = c.gbCommand_WasOn(4, 10, 0, 2);
	const bool bGrab = bHeavyAttack && bLightAttack;
	if (c.bAmnIsHF)
	{
		if (TGO::GetTotalElapsedGameTime() > c.rAttackTimer)
		{
			c.AI_Blend(bLeftAttack, sq_idx_Amnion_HF_LArmSwipe, 0, 10, false, 24);
			c.AI_Blend(bRightAttack, sq_idx_Amnion_HF_RArmSwipe, 0, 10, false, 24);
			c.AI_Blend(bFrontAttack, sq_idx_Amnion_HF_GroundAttack, 0, 10, false, 24);
			c.AI_Blend(bGrab, sq_idx_Amnion_HF_ClearOut, 0, 10, false, 24);
			c.AI_Blend(bHeavyAttack, sq_idx_Amnion_HF_AcidSpit, 0, 10, false, 24);
		}
		if (c.bDoHFImpale)
		{
			c.AI_Blend(bHeavyAttack && bBackAttack, sq_idx_Amnion_HF_GroundPoundStarter, 0, 10, false, 24);
		}
	}
	else
	{
		if (c.bDoBFSmashOnly)
		{
			c.AI_Blend(bHeavyAttack && bBackAttack, sq_idx_Amnion_BF_TwoArmSmash, 0, 10, false, 24);
			if (TGO::GetTotalElapsedGameTime() > c.rDoBFSmashOnlyTimer + 10.0)
				c.bDoBFSmashOnly = false;
		}
		else
		{
			if (TGO::GetTotalElapsedGameTime() > c.rAttackTimer)
			{
				c.AI_Blend(bLeftAttack, sq_idx_Amnion_BF_LArmSwipe, 0, 10, false, 24);
				c.AI_Blend(bRightAttack, sq_idx_Amnion_BF_RArmSwipe, 0, 10, false, 24);
				c.AI_Blend(bBackAttack && bLeftAttack, sq_idx_Amnion_BF_LArmSnap, 0, 10, false, 24);
				c.AI_Blend(bBackAttack && bRightAttack, sq_idx_Amnion_BF_RArmSnap, 0, 10, false, 24);
				c.AI_Blend(bHeavyAttack, sq_idx_Amnion_BF_AcidSpit, 0, 10, false, 24);
			}
			if (TGO::GetTotalElapsedGameTime() > c.rBFThrowHappenedTimer)
			{
				c.AI_Blend(bGrab, sq_idx_Amnion_BF_ThrowAttempt, 0, 10, false, 24);
				c.AI_Blend(bGrab && bBackAttack, sq_idx_Amnion_BF_GroundThrowAttempt, 0, 10, false, 24);
			}
			if (c.bDoBFImpale)
			{
				if (TGO::GetTotalElapsedGameTime() > c.rBFImpaleHappenedTimer)
					c.AI_Blend(bHeavyAttack && bBackAttack, sq_idx_Amnion_BF_TwoArmSmash, 0, 10, false, 24);
				c.AI_Blend(bHeavyAttack && bBackAttack, sq_idx_Amnion_BF_GroundTwoArmSmash, 0, 10, false, 24);
			}
		}
	}
}
// Adds no conditions of its own; the base class decides about every action.
bool char_script_Amnion::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10a8b940
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }
}
// Runs the Amnion's script events: landed hits, hits taken with stuck arms, laser hits, a tip after a kill.
bool char_script_Amnion::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x10a8b970
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	if (ScriptName == TIDStringLiteral("AmnionHasHit"))
	{
		if (c.Target_IsSqCat(_sqcat_reaction, -1))
		{
			if (c.bAmnIsHF)
				c.bHFImpaleHit = true;
			else
				c.bBFImpaleHit = true;
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("AmnBFStuckReaction"))
	{
		if (c.Health_GetPoints() <= c.rBFStuckMinHealth)
		{
			c.Blend(sq_idx_Amnion_BF_TwoArmsStuckToIdle, 0, 10, false);
			c.Health_SetAmount(c.rBFStuckMinHealth);
		}
		else if (c.Target_IsSqCat(_sqcat_downAttack, -1))
		{
			c.Blend(sq_idx_Amnion_BF_R1_TwoArmsStuckStomachD, 0, 10, false);
		}
		else
		{
			c.Blend(sq_idx_Amnion_BF_R1_TwoArmsStuckStomach, 0, 10, false);
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("AmnionBFLaserHit"))
	{
		float rCurHealth = c.Health_GetPoints();
		float rDmg = 250.0f;
		if (rCurHealth <= rDmg)
			c.Health_SetAmount(c.Health_GetCriticalPoints());
		else
			c.Health_SetAmount(rCurHealth - rDmg);
		c.Blend(sq_idx_Amnion_BF_R3_StomachHit, 0, 10, false);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("KilledEnemy"))
	{
		static int deathCounter = 0;
		deathCounter++;
		if (deathCounter % 2)
			c.Hud_SetLoadingScreenTip("AmnionTip_1");
		else
			c.Hud_SetLoadingScreenTip("AmnionTip_2");
		return true;
	}
	else
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}
// Leaves the choice of damage type to the base class, unless it has already been made.
void char_script_Amnion::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a8be00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
// Leaves the effects of a wound to the base class, unless they have already been handled.
void char_script_Amnion::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a8be50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	if (!bHandled)
		parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
// Updates the variables before the states run, then the first-tick and conditional scripts.
void char_script_Amnion::TickStateManager(float elapsed) // FUNCTION: SHH 0x10a8bea0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	c.UpdateVariables(elapsed);
	parent::TickStateManager(elapsed);
	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);
	c.ExecuteConditionalScripts(elapsed);
}
// Stuns the Amnion near death, shows the finisher prompt, and makes it projectile-proof after 3 quick hits.
void char_script_Amnion::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10a8bf20
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	parent::UpdateVariables(elapsed);
	bool bTriggerButtonPrompt = false;
	if (!c.bAmnIsHF)
	{
		if (!c.bAmnNearDeath && c.Health_GetPoints() <= c.Health_GetCriticalPoints())
			c.Health_SetAmount(c.Health_GetCriticalPoints());
		if (c.Health_Critical() && !c.bAmnNearDeath)
		{
			if (!c.IsSqCat(_sqcat_stunned, -1))
				c.Blend(sq_idx_Amnion_BF_IdleToStun, 0, 20, false);
			else
				c.Blend(sq_idx_Amnion_BF_IdleToStun, 0, 10, false);
		}
		else if (c.IsCurSequence(sq_idx_Amnion_BF_Stunned) && c.Target_DistanceWithin(120.0f, -1))
		{
			c.Hud_TriggerStrugglePrompt(4);
			bTriggerButtonPrompt = true;
		}
	}
	if (!bTriggerButtonPrompt)
		c.Hud_UntriggerStrugglePrompt();
	c.UpdateAmnionAmbientFX();
	if (!c.bProjImmune)
	{
		if (TGO::GetTotalElapsedGameTime() < c.rProjHitTimer)
		{
			if (c.iProjHitCtr >= 3)
			{
				c.bProjImmune = true;
				c.rProjHitTimer = TGO::GetTotalElapsedGameTime() + 3.5;
				c.iProjHitCtr = 0;
			}
		}
		else if (c.iProjHitCtr > 0)
		{
			c.iProjHitCtr = 0;
		}
	}
	else if (TGO::GetTotalElapsedGameTime() > c.rProjHitTimer)
	{
		c.bProjImmune = false;
	}
	c.Stun_Change(1000.0f);
}
// Makes the Amnion the target of the player as soon as its script runs.
void char_script_Amnion::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10a8c100
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	parent::ExecuteFirstScriptTick(elapsed);
	scripting::TScriptCharacter* pPlayer = c.GetScriptCharacter(c.Get_PlayerID());
	if (pPlayer)
	{
		pPlayer->Target_FindProspects();
		pPlayer->Target_FindCharacterProspects();
		pPlayer->stalkTarget = c.GetMyID();
	}
}
// Lets hits pass through its arms when the player is close without a gun, or during a first-form stun.
void char_script_Amnion::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x10a8c160
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	parent::ExecuteConditionalScripts(elapsed);
	if (c.Health_GetPoints() > 0.0f)
	{
		if (c.IsSqCat(_sqcat_stunned, -1))
		{
			if (c.bAmnIsHF)
			{
				c.Coll_EnableDefensive(c.m_capsule_DleftTopArm, false);
				c.Coll_EnableDefensive(c.m_capsule_DleftCenterArm, false);
				c.Coll_EnableDefensive(c.m_capsule_DleftBottomArm, false);
				c.Coll_EnableDefensive(c.m_capsule_DrightTopArm, false);
				c.Coll_EnableDefensive(c.m_capsule_DrightCenterArm, false);
				c.Coll_EnableDefensive(c.m_capsule_DrightBottomArm, false);
			}
			else
			{
				float rDist = c.Target_Distance(c.GetPlayerID(), 0.0f, 0.0f, 0.0f);
				if (rDist < 100.0 && !c.Item_IsRangedInHand(c.GetPlayerID()))
				{
					c.Coll_EnableDefensive(c.m_capsule_DleftTopHand, false);
					c.Coll_EnableDefensive(c.m_capsule_DleftTopArm, false);
					c.Coll_EnableDefensive(c.m_capsule_DleftTopForearm2, false);
					c.Coll_EnableDefensive(c.m_capsule_DleftTopForearm1, false);
					c.Coll_EnableDefensive(c.m_capsule_DleftCenterHand, false);
					c.Coll_EnableDefensive(c.m_capsule_DleftCenterArm, false);
					c.Coll_EnableDefensive(c.m_capsule_DleftCenterForearm2, false);
					c.Coll_EnableDefensive(c.m_capsule_DleftCenterForearm1, false);
					c.Coll_EnableDefensive(c.m_capsule_DleftBottomHand, false);
					c.Coll_EnableDefensive(c.m_capsule_DleftBottomArm, false);
					c.Coll_EnableDefensive(c.m_capsule_DleftBottomForearm2, false);
					c.Coll_EnableDefensive(c.m_capsule_DleftBottomForearm1, false);
					c.Coll_EnableDefensive(c.m_capsule_DleftTopHand, false);
					c.Coll_EnableDefensive(c.m_capsule_DrightTopArm, false);
					c.Coll_EnableDefensive(c.m_capsule_DrightTopForearm2, false);
					c.Coll_EnableDefensive(c.m_capsule_DrightTopForearm1, false);
					c.Coll_EnableDefensive(c.m_capsule_DrightCenterHand, false);
					c.Coll_EnableDefensive(c.m_capsule_DrightCenterArm, false);
					c.Coll_EnableDefensive(c.m_capsule_DrightCenterForearm2, false);
					c.Coll_EnableDefensive(c.m_capsule_DrightCenterForearm1, false);
					c.Coll_EnableDefensive(c.m_capsule_DrightBottomHand, false);
					c.Coll_EnableDefensive(c.m_capsule_DrightBottomArm, false);
					c.Coll_EnableDefensive(c.m_capsule_DrightBottomForearm2, false);
					c.Coll_EnableDefensive(c.m_capsule_DrightBottomForearm1, false);
				}
			}
		}
		else
		{
			float rDist = c.Target_Distance(c.GetPlayerID(), 0.0f, 0.0f, 0.0f);
			if (rDist < 90.0 && !c.Item_IsRangedInHand(c.GetPlayerID()))
			{
				c.Coll_EnableDefensive(c.m_capsule_DleftTopHand, false);
				c.Coll_EnableDefensive(c.m_capsule_DleftTopArm, false);
				c.Coll_EnableDefensive(c.m_capsule_DleftTopForearm2, false);
				c.Coll_EnableDefensive(c.m_capsule_DleftTopForearm1, false);
				c.Coll_EnableDefensive(c.m_capsule_DleftCenterHand, false);
				c.Coll_EnableDefensive(c.m_capsule_DleftCenterArm, false);
				c.Coll_EnableDefensive(c.m_capsule_DleftCenterForearm2, false);
				c.Coll_EnableDefensive(c.m_capsule_DleftCenterForearm1, false);
				c.Coll_EnableDefensive(c.m_capsule_DleftBottomHand, false);
				c.Coll_EnableDefensive(c.m_capsule_DleftBottomArm, false);
				c.Coll_EnableDefensive(c.m_capsule_DleftBottomForearm2, false);
				c.Coll_EnableDefensive(c.m_capsule_DleftBottomForearm1, false);
				c.Coll_EnableDefensive(c.m_capsule_DrightTopHand, false);
				c.Coll_EnableDefensive(c.m_capsule_DrightTopArm, false);
				c.Coll_EnableDefensive(c.m_capsule_DrightTopForearm2, false);
				c.Coll_EnableDefensive(c.m_capsule_DrightTopForearm1, false);
				c.Coll_EnableDefensive(c.m_capsule_DrightCenterHand, false);
				c.Coll_EnableDefensive(c.m_capsule_DrightCenterArm, false);
				c.Coll_EnableDefensive(c.m_capsule_DrightCenterForearm2, false);
				c.Coll_EnableDefensive(c.m_capsule_DrightCenterForearm1, false);
				c.Coll_EnableDefensive(c.m_capsule_DrightBottomHand, false);
				c.Coll_EnableDefensive(c.m_capsule_DrightBottomArm, false);
				c.Coll_EnableDefensive(c.m_capsule_DrightBottomForearm2, false);
				c.Coll_EnableDefensive(c.m_capsule_DrightBottomForearm1, false);
			}
		}
	}
}

// Header-owned and compiler-generated in this object:
// FUNCTION: SHH 0x10a8d300 ?Init@?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8d320 ?Enter@?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8d350 ?Exit@?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8d370 ?SetAnim@?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8d3b0 ?ScoreControl@?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAE_NXZ
// FUNCTION: SHH 0x10a8d3d0 ?ExecuteNavigation@?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8d450 ?ExecuteMoves@?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8d470 ?DuringCommitted@?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8d490 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Amnion@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a8d4c0 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Amnion@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10a8d540 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Amnion@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a8d570 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Amnion@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x10a8d590 ?Init@?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8d5b0 ?Enter@?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8d5d0 ?Exit@?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8d5f0 ?SetAnim@?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8d710 ?ScoreControl@?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAE_NXZ
// FUNCTION: SHH 0x10a8d8c0 ?ExecuteNavigation@?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8db40 ?ExecuteMoves@?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8db60 ?DuringCommitted@?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8db80 ?Init@?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8dba0 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8dbd0 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8dc00 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8dc30 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAE_NXZ
// FUNCTION: SHH 0x10a8dcb0 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8dcd0 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8dd00 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8dd30 ??_E?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a8dd70 ??_E?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a8ddb0 ??_E?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a8ddf0 ??_E?$TScriptStateImpl@Uchar_script_Amnion@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x10a8de30 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Amnion@@@scripting@@UAEPAUTScriptCharacter@2@XZ
// FUNCTION: SHH 0x10a8e3f0 ??_Gchar_script_Amnion@@UAEPAXI@Z
