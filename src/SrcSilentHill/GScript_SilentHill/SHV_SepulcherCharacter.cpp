#include "SHV_SepulcherCharacter.h"
#include "SHV_SepulcherState_Idle.h"
#include "SHV_SepulcherState_Nav.h"
#include "SHV_NightmareState_Death.h"
#include "StdDynArray.hpp"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"
#include "SHV_SequenceCategories.h"
// Names the Sepulcher's attack, reaction and body tables. For the sound table it borrows the AxeHead's.
static scripting::TScriptCharacterDefImpl<char_script_Sepulcher> tmp_cs_Sepulcher_("Sepulcher"); bool char_script_Sepulcher::m_unDeadStripped; SCRIPT_CHARACTER_CLASS_INFO(char_script_Sepulcher) // FUNCTION: SHH 0x10a666d0 // FUNCTION: SHH 0x10a66750
	m_classInfo->m_attackTable.Add("a_Sepulcher");
	m_classInfo->m_reactionTable.Add("r_Sepulcher");
	m_classInfo->m_bodyTable = "b_Sepulcher";
	m_classInfo->m_soundTable = "s_AxeHead";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Sepulcher";
	m_classInfo->m_categories.Add("Sepulcher");
}
// Adds the Sepulcher's three states: idle, navigation and the common Nightmare death.
void char_script_Sepulcher::AddStates() // FUNCTION: SHH 0x10a66800
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	TScriptState_sepulcher_idle<char_script_Sepulcher>* new_state_sepulcher_idle = new TScriptState_sepulcher_idle<char_script_Sepulcher>(this); AddState(new_state_sepulcher_idle);
	TScriptState_sepulcher_navigation<char_script_Sepulcher>* new_state_sepulcher_navigation = new TScriptState_sepulcher_navigation<char_script_Sepulcher>(this); AddState(new_state_sepulcher_navigation);
	TScriptState_nightmare_death<char_script_Sepulcher>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_Sepulcher>(this); AddState(new_state_nightmare_death);
}
// Defines the collision capsules for the neck, spine, legs, tail and both arms.
void char_script_Sepulcher::InitCollision() // FUNCTION: SHH 0x10a669d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	m_capsule_Dbind_neck = DefineCollisionCapsule("Dbind_neck", 0x10);
	m_capsule_Dbind_thigh = DefineCollisionCapsule("Dbind_thigh", 0x10);
	m_capsule_Dbind_knee = DefineCollisionCapsule("Dbind_knee", 0x10);
	m_capsule_Dbind_tail_1 = DefineCollisionCapsule("Dbind_tail_1", 0x10);
	m_capsule_Dbind_tail_2 = DefineCollisionCapsule("Dbind_tail_2", 0x10);
	m_capsule_Dbind_spine = DefineCollisionCapsule("Dbind_spine", 0x10);
	m_capsule_Dbind_spine2 = DefineCollisionCapsule("Dbind_spine2", 0x10);
	m_capsule_Dbind_leftArm = DefineCollisionCapsule("Dbind_leftArm", 0x10);
	m_capsule_Dbind_leftForearm = DefineCollisionCapsule("Dbind_leftForearm", 0x77000000);
	m_capsule_Dbind_leftForearmRoll1 = DefineCollisionCapsule("Dbind_leftForearmRoll1", 0x77000000);
	m_capsule_Dbind_leftHand = DefineCollisionCapsule("Dbind_leftHand", 0x77000000);
	m_capsule_Dbind_leftHandIndex1 = DefineCollisionCapsule("Dbind_leftHandIndex1", 0x77000000);
	m_capsule_Dbind_rightArm = DefineCollisionCapsule("Dbind_rightArm", 0x10);
	m_capsule_Dbind_rightForearm = DefineCollisionCapsule("Dbind_rightForearm", 0x77000000);
	m_capsule_Dbind_rightForearmRoll1 = DefineCollisionCapsule("Dbind_rightForearmRoll1", 0x77000000);
	m_capsule_Dbind_rightHand = DefineCollisionCapsule("Dbind_rightHand", 0x77000000);
	m_capsule_Dbind_rightHandIndex1 = DefineCollisionCapsule("Dbind_rightHandIndex1", 0x77000000);
}
// Preloads the cameras of the Sepulcher's grapple and two dust effects. The sound preload has no effect.
void char_script_Sepulcher::PreCache() // FUNCTION: SHH 0x10a66ba0
{
	parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	c.SoundPreCache("sepulcher");
	c.AnimCam_PreCache("GA_SP_GrappleLift_CAM");
	c.AnimCam_PreCache("GA_SP_GrappleStruggleLoop_CAM");
	c.AnimCam_PreCache("GA_SP_GrappleFinisher_CAM");
	c.AnimCam_PreCache("GA_SP_GrappleRelease_CAM");
	c.FX_PreCache(TIDStringLiteral("IDS_FX_SEPUL_DUST_01"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_SEPUL_DUST_02"));
}
// Loads sounds and grapple cameras, sets 200 health and the hanging moves, and creates the body's bounds.
void char_script_Sepulcher::InitScript() // FUNCTION: SHH 0x10a66ca0
{
	parent::InitScript(); SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	c.SoundCache("sepulcher", -1);
	c.sfxSepulVocal01 = c.SoundCache("Sepulcher_Vocal01", -1);
	c.sfxSepulVocal06 = c.SoundCache("Sepulcher_Vocal06", -1);
	c.sfxSepulVocal16 = c.SoundCache("Sepulcher_Vocal16", -1);
	c.sfxSepulVocal18 = c.SoundCache("Sepulcher_Vocal18", -1);
	c.sfxSepulVocal20 = c.SoundCache("Sepulcher_Vocal20", -1);
	c.sfxSepulStunLoop = c.SoundCache("Sepulcher_Stun_lp", -1);
	c.sfxSepulStunTail = c.SoundCache("Sepulcher_Stun_tail", -1);
	c.sfxSepulcherGlass = c.SoundCache("Glass_Impact", c.GetPlayerID());

	c.Health_InitialSetup(200.0f, 200.0f);
	c.sIdle = sq_idx_Sepul_Susp_Idle;
	c.sTurnL = sq_idx_Sepul_Susp_RotateL;
	c.sTurnR = sq_idx_Sepul_Susp_RotateR;
	c.sDeath = sq_idx_Sepul_Upr_Temp_Death;

	headBound = c.CreateBoundToBoneCharacterProxyBoundCapsule(false, 18.0f, TVector(3.5f, -14.5f, 0.0f), TVector(3.5f, 0.4f, 0.0f), TIDStringLiteral("bind_head"), TVector::ZERO);
	tailBound = c.CreateBoundToBoneCharacterProxyBoundCapsule(false, 20.0f, TVector(0.0f, -20.0f, -12.0f), TVector(0.0f, 92.5f, -12.0f), TIDStringLiteral("bind_knee"), TVector::ZERO);
	lUpperArmBound = c.CreateBoundToBoneCharacterProxyBoundCapsule(false, 6.0f, TVector(0.0f, 0.0f, 0.0f), TVector(0.0f, 90.0f, 0.0f), TIDStringLiteral("bind_leftArm"), TVector::ZERO);
	lArmBound = c.CreateBoundToBoneCharacterProxyBoundCapsule(false, 6.0f, TVector(0.0f, -50.0f, 0.0f), TVector(0.0f, 50.0f, 0.0f), TIDStringLiteral("bind_leftForearmRoll1"), TVector::ZERO);
	rArmBound = c.CreateBoundToBoneCharacterProxyBoundCapsule(false, 6.0f, TVector(0.0f, 50.0f, 0.0f), TVector(0.0f, -50.0f, 0.0f), TIDStringLiteral("bind_rightForearmRoll1"), TVector::ZERO);
	rHandBound = c.CreateBoundToBoneCharacterProxyBoundSphere(false, 14.0f, TIDStringLiteral("bind_rightHand"), TVector::ZERO);
	lHandBound = c.CreateBoundToBoneCharacterProxyBoundSphere(false, 14.0f, TIDStringLiteral("bind_leftHand"), TVector::ZERO);

	c.AnimCam_Load("GA_SP_GrappleLift_CAM");
	c.AnimCam_Load("GA_SP_GrappleStruggleLoop_CAM");
	c.AnimCam_Load("GA_SP_GrappleFinisher_CAM");
	c.AnimCam_Load("GA_SP_GrappleRelease_CAM");
	c.GA_SP_GrappleLift_CAM = c.AnimCam_GetId("GA_SP_GrappleLift_CAM");
	c.GA_SP_GrappleStruggleLoop_CAM = c.AnimCam_GetId("GA_SP_GrappleStruggleLoop_CAM");
	c.GA_SP_GrappleFinisher_CAM = c.AnimCam_GetId("GA_SP_GrappleFinisher_CAM");
	c.GA_SP_GrappleRelease_CAM = c.AnimCam_GetId("GA_SP_GrappleRelease_CAM");
}
// Does nothing beyond the parent's setup when the level starts.
void char_script_Sepulcher::InitInLevel() // FUNCTION: SHH 0x10a674b0
{
	parent::InitInLevel();
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
}
// Starts no effects of its own.
void char_script_Sepulcher::StartFX() // FUNCTION: SHH 0x10a674d0
{
	parent::StartFX();
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
}
// Stops no effects of its own.
void char_script_Sepulcher::StopFX() // FUNCTION: SHH 0x10a674f0
{
	parent::StopFX();
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
}
// Drops the boss to the floor at 100 health or less: kills the meat sacks and changes to the upright moves.
void char_script_Sepulcher::TickScript(float elapsed) // FUNCTION: SHH 0x10a67510
{
	parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	if (c.Health_GetPoints() <= 100.0 || !c.bIsSuspended)
	{
		if (c.bIsSuspended)
		{
			c.bIsSuspended = false;
			c.Sepulcher_DestroyAllBreakables();
			c.Sepulcher_PwnMeatSacks(300.0f);
			c.SendTriggerEvent(0, false);
			c.Blend(sq_idx_Sepul_Upr_Idle, 0, 0, false);
			c.AddBoundToWorld(c.tailBound);
			c.AddBoundToWorld(c.lUpperArmBound);
			c.AddBoundToWorld(c.rArmBound);
			c.AddBoundToWorld(c.lArmBound);
			c.AddBoundToWorld(c.rHandBound);
			c.AddBoundToWorld(c.lHandBound);
			bUseStageTwoSepulCam = true;
		}
		c.sIdle = sq_idx_Sepul_Upr_Idle;
		c.sTurnL = sq_idx_Sepul_Upr_RotateL;
		c.sTurnR = sq_idx_Sepul_Upr_RotateR;
	}
}
// Adds conditions for the slam or smash in progress, and for whether the boss still hangs or stands upright.
bool char_script_Sepulcher::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10a67660
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);
	if (moveCondition & 0x20000)
		pass &= c.IsCurSequence(sq_idx_Sepul_Upr_LeftSlam);
	if (moveCondition & 0x40000)
		pass &= c.IsCurSequence(sq_idx_Sepul_Upr_RightSlam);
	if (moveCondition & 0x4000)
		pass &= c.IsCurSequence(sq_idx_Sepul_Upr_LeftSmash);
	if (moveCondition & 0x8000)
		pass &= c.IsCurSequence(sq_idx_Sepul_Upr_RightSmash);
	if (moveCondition & 0x10000)
		pass &= c.bIsSuspended;
	if (moveCondition & 0x400000)
		pass &= !c.bIsSuspended;
	return pass;
}
// Offers hanging or upright attacks by tAttackTimer, which not every attack resets. An AI ignores the stick.
void char_script_Sepulcher::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10a67780
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	parent::ExecuteCommonMoves(elapsed);

	const bool bLightAttack = c.gbCommand_WasOn(5, 10, 0, 2);
	const bool bBackAttack = bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f);
	const bool bLeftAttack = bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 90.0f);
	const bool bRightAttack = bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f);
	const bool bFrontAttack = bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f);

	if (c.bIsSuspended)
	{
		if (c.tAttackTimer.time > 2.5)
		{
			c.AI_Blend(bBackAttack, sq_idx_Sepul_Susp_RightPunch, 0, 10, false, 24);
			c.AI_Blend(bRightAttack, sq_idx_Sepul_Susp_LeftPunch, 0, 10, false, 24);
			c.AI_Blend(bLightAttack, sq_idx_Sepul_Susp_GlassAttack, 0, 10, false, 24);
		}
		if (c.tAttackTimer.time > 0.0)
		{
			c.AI_Blend(bLeftAttack, sq_idx_Sepul_Susp_RightBackhand, 0, 10, false, 24);
			c.AI_Blend(bFrontAttack, sq_idx_Sepul_Susp_LeftBackhand, 0, 10, false, 24);
		}
		c.AI_Blend(bLightAttack, sq_idx_Sepul_Susp_ClearAttack, 0, 10, false, 24);
	}
	else
	{
		if (c.tAttackTimer.time > (double)2.2f)
		{
			c.AI_Blend(bBackAttack, sq_idx_Sepul_Upr_RightPunch, 0, 10, false, 24);
			c.AI_Blend(bRightAttack, sq_idx_Sepul_Upr_LeftPunch, 0, 10, false, 24);
			c.AI_Blend(bLightAttack, sq_idx_Sepul_Upr_RightSwipe, 0, 10, false, 24);
		}
		if (c.tAttackTimer.time > 1.5)
		{
			c.AI_Blend(bLightAttack, sq_idx_Sepul_Grapple_Attempt, 0, 10, false, 24);
			c.AI_Blend(bLightAttack, sq_idx_Sepul_Upr_LeftSlam, 0, 10, false, 24);
			c.AI_Blend(bLightAttack, sq_idx_Sepul_Upr_RightSlam, 0, 10, false, 24);
		}
		if (c.tAttackTimer.time > 1.0)
		{
			c.AI_Blend(bLeftAttack, sq_idx_Sepul_Upr_RightBackhand, 0, 10, false, 24);
			c.AI_Blend(bFrontAttack, sq_idx_Sepul_Upr_LeftBackhand, 0, 10, false, 24);
			c.AI_Blend(bLightAttack, sq_idx_Sepul_Upr_LeftSmash, 0, 10, false, 24);
			c.AI_Blend(bLightAttack, sq_idx_Sepul_Upr_RightSmash, 0, 10, false, 24);
		}
	}
}
// Adds no conditions of its own; the parent decides about every action.
bool char_script_Sepulcher::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10a67cc0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }
}
// Reacts to messages about sack hits, broken scenery, landed attacks, the death blow and a killed opponent.
bool char_script_Sepulcher::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x10a67cf0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	if (ScriptName == TIDStringLiteral("HitInTheSack"))
	{
		TSackData* gamemessage = (TSackData*)__pOptionalData;
		bool bDoReaction = true;
		if (c.Target_IsSqCat(_sqcat_openerAttack, -1))
		{
			if (c.tMeatSackHitTimer < 1.25f)
				bDoReaction = false;
			c.tMeatSackHitTimer = 0.0f;
		}
		if (bDoReaction && !c.IsSqCat(_sqcat_attack, -1) && !c.IsCurSequence(sq_idx_Sepul_Susp_RotateL) && !c.IsCurSequence(sq_idx_Sepul_Susp_RotateR) && !c.IsCurSequence(sq_idx_Sepul_Susp_Punch_Recovery))
		{
			if (gamemessage->facing == 2)
				c.Blend(sq_idx_Sepul_Susp_R1_Right, 0, 10, false);
			else if (gamemessage->facing == 6)
				c.Blend(sq_idx_Sepul_Susp_R1_Left, 0, 10, false);
			else
				c.Blend(sq_idx_Sepul_Susp_R1_Front, 0, 10, false);
		}
		if (gamemessage->health <= 0.0)
			c.nNumSacksLeft--;
		if (c.nNumSacksLeft == 0)
		{
			c.Sepulcher_DestroyAllBreakables();
			c.Health_SetAmount(99.0f);
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("HitBossBreakable"))
	{
		if (bIsSuspended)
		{
			TBossBreakableData* gamemessage = (TBossBreakableData*)__pOptionalData;
			c.FX_ScreenShake(0, 0.5f, 10.0f, 30.0f, 0.4f);
			const short iCurSeq = c.CurSequence_GetIndex();
			if (iCurSeq == sq_idx_Sepul_Susp_RightPunch)
				c.Tween(sq_idx_Sepul_Susp_RecoilRightPunch, 0, 2, false);
			else if (iCurSeq == sq_idx_Sepul_Susp_LeftPunch)
				c.Tween(sq_idx_Sepul_Susp_RecoilLeftPunch, 0, 2, false);
			else if (iCurSeq == sq_idx_Sepul_Susp_RightBackhand)
				c.Tween(sq_idx_Sepul_Susp_RecoilRightBackhand, 0, 2, false);
			else if (iCurSeq == sq_idx_Sepul_Susp_LeftBackhand)
				c.Tween(sq_idx_Sepul_Susp_RecoilLeftBackhand, 0, 2, false);
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("HitWithPunch"))
	{
		c.bHitWithPunch = true;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("HitWithSlam"))
	{
		c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false);
		c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false);
		c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false);
		c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false);
		c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false);
		c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("HitWithArmStuck"))
	{
		c.bHitWhileArmStuck = true;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("SepulcherDeathBlow"))
	{
		bIsFinishable = true;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("KilledEnemy"))
	{
		static int deathCounter = 0;
		deathCounter++;
		if (deathCounter % 2)
			c.Hud_SetLoadingScreenTip("SepulcherTip_1");
		else
			c.Hud_SetLoadingScreenTip("SepulcherTip_2");
		return true;
	}
	else
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}
// Adds no wound types for the Sepulcher. The parent chooses one unless that has been done already.
void char_script_Sepulcher::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a68620
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
// Adds no wound effects for the Sepulcher. The parent takes care of the wound unless that is already done.
void char_script_Sepulcher::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a68670
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	if (!bHandled)
		parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
// Updates the variables, ticks the states and runs the per-tick scripts, with a one-time one on the first tick.
void char_script_Sepulcher::TickStateManager(float elapsed) // FUNCTION: SHH 0x10a686c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	c.UpdateVariables(elapsed);
	parent::TickStateManager(elapsed);
	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);
	c.ExecuteConditionalScripts(elapsed);
}
// Counts the attack timers, refills the stun points and, once upright, picks the bones attackers home in on.
void char_script_Sepulcher::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10a68740
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	parent::UpdateVariables(elapsed);
	if (!c.bIsSuspended)
	{
		if (c.IsCurSequence(sq_idx_Sepul_Upr_LeftSlam) || c.IsCurSequence(sq_idx_Sepul_Upr_RightSlam) || c.IsCurSequence(sq_idx_Sepul_Upr_LeftSmash) || c.IsCurSequence(sq_idx_Sepul_Upr_RightSmash))
		{
			c.AddHomingBone(TIDStringLiteral("bind_leftForearmRoll1"));
			c.AddHomingBone(TIDStringLiteral("bind_rightForearmRoll1"));
		}
		else if (c.IsSqCat(_sqcat_stunned, -1) || c.IsCurSequence(sq_idx_Sepul_Upr_Finishable))
		{
			c.AddHomingBone(TIDStringLiteral("bind_head"));
		}
		else
		{
			c.AddHomingBone(TIDStringLiteral("bind_spine2"));
		}
	}
	c.tAttackTimer++;
	c.tMeatSackHitTimer++;
	c.Stun_Change(1000.0f);
}
// Runs the parent's first-tick script and adds nothing.
void char_script_Sepulcher::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10a689e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	parent::ExecuteFirstScriptTick(elapsed);
}
// Runs the parent's per-tick script and adds nothing, dead or alive.
void char_script_Sepulcher::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x10a68a10
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	parent::ExecuteConditionalScripts(elapsed);
	if (c.Health_GetPoints() > 0.0f) {}
}
// Makes the AI press left or right when its target is over 35 degrees off, except in attacks and recoveries.
void char_script_Sepulcher::HandleSepulRotation() // FUNCTION: SHH 0x10a68a50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	if (!c.IsSqCat(_sqcat_attack, -1) && !c.IsCurSequence(sq_idx_Sepul_Susp_Punch_Recovery))
	{
		TVector vFacing;
		c.AI_GetFacingToTarget(vFacing);
		float fAngle = c.AI_GetAngleToFacing(vFacing);
		if (MAbs(fAngle) > 35.0)
		{
			if (fAngle < 0.0)
				c.AI_PressMovementLocal(TVector(-1.0f, 0.0f, 0.0f), 1.0f, false);
			else
				c.AI_PressMovementLocal(TVector(1.0f, 0.0f, 0.0f), 1.0f, false);
		}
	}
}

// Header-owned and compiler-generated in this object:
// FUNCTION: SHH 0x10a694d0 ?Init@?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a694f0 ?Enter@?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69520 ?Exit@?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69540 ?SetAnim@?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69580 ?ScoreControl@?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAE_NXZ
// FUNCTION: SHH 0x10a695a0 ?ExecuteNavigation@?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a697c0 ?ExecuteMoves@?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a697e0 ?DuringCommitted@?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a69800 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Sepulcher@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a69830 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Sepulcher@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10a698b0 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Sepulcher@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a698e0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Sepulcher@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x10a69900 ?Init@?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69920 ?Enter@?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69940 ?Exit@?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69960 ?SetAnim@?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69980 ?ScoreControl@?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAE_NXZ
// FUNCTION: SHH 0x10a699a0 ?ExecuteNavigation@?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a699c0 ?ExecuteMoves@?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a699e0 ?DuringCommitted@?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a69a00 ?Init@?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69a20 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69a50 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69a80 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69ab0 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAE_NXZ
// FUNCTION: SHH 0x10a69b30 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a69b50 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a69b80 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a69bb0 ??_E?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a69bf0 ??_E?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a69c30 ??_E?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a69c70 ??_G?$TScriptStateImpl@Uchar_script_Sepulcher@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x10a69cb0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Sepulcher@@@scripting@@UAEPAUTScriptCharacter@2@XZ
// FUNCTION: SHH 0x10a6a170 ??_Echar_script_Sepulcher@@UAEPAXI@Z
