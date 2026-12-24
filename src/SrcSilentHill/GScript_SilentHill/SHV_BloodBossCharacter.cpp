#include "SHV_BloodBossCharacter.h"
#include "SHV_BaseState_Interaction.h"
#include "SHV_BloodBossState_Idle.h"
#include "SHV_BloodBossState_Nav.h"
#include "SHV_BloodBossState_Stalk.h"
#include "SHV_BloodBossState_Stun.h"
#include "SHV_NightmareState_Death.h"
#include "StdDynArray.hpp"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "SHV_SequenceCategories.h"
#include "GO.h"
#include "AIBrain.h"
#include "../../SrcCore/GCore/GObjects/IWoundManager.h"
// flags: /D GCORE_IMPORT
// FUNCTION: SHH 0x10942d40 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_BloodBoss@@@scripting@@UAEPAUTScriptCharacter@2@XZ
static scripting::TScriptCharacterDefImpl<char_script_BloodBoss> tmp_cs_BloodBoss_("BloodBoss");
bool char_script_BloodBoss::m_unDeadStripped;





// Names the boss's tables for attacks, reactions, body and sounds, and sets up its two bone groups: the whole
// body, and the heart, which has an animation of its own.
SCRIPT_CHARACTER_CLASS_INFO(char_script_BloodBoss) // FUNCTION: SHH 0x1093a8a0 // FUNCTION: SHH 0x1093a920
	m_classInfo->m_attackTable.Add("a_BloodBoss");
	m_classInfo->m_reactionTable.Add("r_BloodBoss");
	m_classInfo->m_bodyTable = "b_BloodBoss";
	m_classInfo->m_soundTable = "s_BloodBoss";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "BloodBoss";
	m_classInfo->m_categories.Add("BloodBoss");
	RegisterBoneGroup(7, "fullBody");
	RegisterBoneGroup(26, "heart");








}
void char_script_BloodBoss::AddStates() // FUNCTION: SHH 0x1093a9f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	TScriptState_interaction<char_script_BloodBoss>* new_state_interaction = new TScriptState_interaction<char_script_BloodBoss>(this); AddState(new_state_interaction);
	TScriptState_bloodboss_idle<char_script_BloodBoss>* new_state_bloodboss_idle = new TScriptState_bloodboss_idle<char_script_BloodBoss>(this); AddState(new_state_bloodboss_idle);
	TScriptState_bloodboss_nav<char_script_BloodBoss>* new_state_bloodboss_nav = new TScriptState_bloodboss_nav<char_script_BloodBoss>(this); AddState(new_state_bloodboss_nav);
	TScriptState_bloodboss_stalk<char_script_BloodBoss>* new_state_bloodboss_stalk = new TScriptState_bloodboss_stalk<char_script_BloodBoss>(this); AddState(new_state_bloodboss_stalk);
	TScriptState_bloodboss_stun<char_script_BloodBoss>* new_state_bloodboss_stun = new TScriptState_bloodboss_stun<char_script_BloodBoss>(this); AddState(new_state_bloodboss_stun);
	TScriptState_nightmare_death<char_script_BloodBoss>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_BloodBoss>(this); AddState(new_state_nightmare_death);

}
void char_script_BloodBoss::InitCollision() // FUNCTION: SHH 0x1093ad60
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	m_capsule_Dbind_spine1 = DefineCollisionCapsule("Dbind_spine1", 0x1010);
	m_capsule_Dbind_hips = DefineCollisionCapsule("Dbind_hips", 0x8010);
	m_capsule_Dbind_leftUpLeg = DefineCollisionCapsule("Dbind_leftUpLeg", 0x100000);
	m_capsule_Dbind_leftleg = DefineCollisionCapsule("Dbind_leftleg", 0x200000);
	m_capsule_Dbind_rightUpLeg = DefineCollisionCapsule("Dbind_rightUpLeg", 0x10000);
	m_capsule_Dbind_rightleg = DefineCollisionCapsule("Dbind_rightleg", 0x20000);
	m_capsule_Dbind_leftArm = DefineCollisionCapsule("Dbind_leftArm", 0x20000000);
	m_capsule_Dbind_leftForearm = DefineCollisionCapsule("Dbind_leftForearm", 0x10000000);
	m_capsule_Dbind_leftHand = DefineCollisionCapsule("Dbind_leftHand", 0x40000000);
	m_capsule_Dbind_neck = DefineCollisionCapsule("Dbind_neck", 0x80);
	m_capsule_Dbind_head = DefineCollisionCapsule("Dbind_head", 0x80);
	m_capsule_Dbind_jaw = DefineCollisionCapsule("Dbind_jaw", 0x80);
	m_capsule_Dbind_rightArm = DefineCollisionCapsule("Dbind_rightArm", 0x2000000);
	m_capsule_Dbind_rightForearm = DefineCollisionCapsule("Dbind_rightForearm", 0x1000000);
	m_capsule_Dbind_rightHand = DefineCollisionCapsule("Dbind_rightHand", 0x4000000);
}
void char_script_BloodBoss::PreCache() // FUNCTION: SHH 0x1093af10
{
	parent::PreCache();
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	c.AnimCam_PreCache("CAM_BB_Biped_TransToStun");
	c.AnimCam_PreCache("CAM_ALX_Pipe_BB_Pry");
	c.AnimCam_PreCache("CAM_ALX_Pipe_BB_Pry_Fail");
	c.AnimCam_PreCache("CAM_ALX_Pipe_BB_SemiFin_Att");
	c.AnimCam_PreCache("CAM_BB_Struggle_Into");
	c.AnimCam_PreCache("CAM_BB_OnTopStruggle");
	c.AnimCam_PreCache("CAM_BB_Struggle_Fail");
	c.AnimCam_PreCache("CAM_BB_Struggle_Suc");
	c.FX_PreCache(TIDStringLiteral("IDS_FX_BB_GROUNDPOUND"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_BB_CEILGRABDUST"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_BB_MOUTHBLOODDRIP"));
	c.SoundPreCache("bloodboss");
}
void char_script_BloodBoss::InitScript() // FUNCTION: SHH 0x1093b080
{
	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	c.SoundCache("bloodboss", -1);
	c.sfxCeilingBloodDrip = c.SoundCache("Scarlet_Blood_Drip", -1);
	c.sfxStruggleGrunt = c.SoundCache("Scarlet_Grapple", -1);
	c.sfxBipedIdleToWalk1 = c.SoundCache("Scarlet_Start_Walk1", -1);
	c.sfxBipedIdleToWalk2 = c.SoundCache("Scarlet_Start_Walk2", -1);
	c.sfxBipedTurn1 = c.SoundCache("Scarlet_Turn1", -1);
	c.sfxBipedTurn2 = c.SoundCache("Scarlet_Turn2", -1);
	c.Health_InitialSetup(c.rMaxHealth, c.rMaxHealth);
	c.Health_SetCritical(rQuadHealthStart);
	c.RemoveCharacterBoundFromWorld();
	c.RemoveCombatBoundFromWorld();
	m_BiGroundWBoundHandle = c.CreateBoundToOffsetCharacterProxyBoundSphere(true, 60.0f, TVector(0.0f, 60.0f, 0.0f));
	m_BiNormCBoundHandle = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 18.0f, TVector(0.0f, 100.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f), TIDStringLiteral("origin"), TVector::ZERO);
	m_BiStunnedCBoundHandle = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 28.0f, TVector(0.0f, 50.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f), TIDStringLiteral("origin"), TVector::ZERO);
	m_BiLeftLegCBoundHandle = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 0.5f, TVector(0.0f, 50.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f), TIDStringLiteral("bind_leftLeg"), TVector::ZERO);
	m_BiRightLegCBoundHandle = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 0.5f, TVector(0.0f, -50.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f), TIDStringLiteral("bind_rightLeg"), TVector::ZERO);
	m_QuadGroundWBoundHandle = c.CreateBoundToOffsetCharacterProxyBoundSphere(true, 60.0f, TVector(0.0f, 60.0f, 0.0f));
	m_QuadCeilingWBoundHandle = c.CreateBoundToOffsetCharacterProxyBoundSphere(true, 20.0f, TVector(0.0f, -20.0f, 0.0f));
	m_QuadGroundCBoundHandle = c.CreateBoundToOffsetCharacterProxyBoundCylinder(false, 40.0f, TVector(0.0f, 0.0f, 0.0f), TVector(0.0f, 50.0f, 0.0f), TVector::ZERO);
	m_QuadStunnedCBoundHandle = c.CreateBoundToOffsetCharacterProxyBoundCylinder(false, 30.0f, TVector(0.0f, 0.0f, 0.0f), TVector(0.0f, 50.0f, 0.0f), TVector::ZERO);
	c.AddBoundToWorld(m_BiGroundWBoundHandle);
	c.AddBoundToWorld(m_BiNormCBoundHandle);
	c.AddBoundToWorld(m_BiLeftLegCBoundHandle);
	c.AddBoundToWorld(m_BiRightLegCBoundHandle);
	c.AnimCam_Load("CAM_BB_Biped_TransToStun");
	c.AnimCam_Load("CAM_ALX_Pipe_BB_Pry");
	c.AnimCam_Load("CAM_ALX_Pipe_BB_Pry_Fail");
	c.AnimCam_Load("CAM_ALX_Pipe_BB_SemiFin_Att");
	c.AnimCam_Load("CAM_BB_Struggle_Into");
	c.AnimCam_Load("CAM_BB_OnTopStruggle");
	c.AnimCam_Load("CAM_BB_Struggle_Fail");
	c.AnimCam_Load("CAM_BB_Struggle_Suc");
	Bi_TransToStunShowBack_CAM = c.AnimCam_GetId("CAM_BB_Biped_TransToStun");
	GA_ALX_Pipe_BiPry_Into_CAM = c.AnimCam_GetId("CAM_ALX_Pipe_BB_Pry");
	GA_ALX_Pipe_BiPry_Fail_CAM = c.AnimCam_GetId("CAM_ALX_Pipe_BB_Pry_Fail");
	GA_ALX_Pipe_QuadHeartStab_CAM = c.AnimCam_GetId("CAM_ALX_Pipe_BB_SemiFin_Att");
	GA_BB_StruggleInto_CAM = c.AnimCam_GetId("CAM_BB_Struggle_Into");
	GA_BB_OnTopStruggle_CAM = c.AnimCam_GetId("CAM_BB_OnTopStruggle");
	GA_BB_StruggleFail_CAM = c.AnimCam_GetId("CAM_BB_Struggle_Fail");
	GA_BB_StruggleSuc_CAM = c.AnimCam_GetId("CAM_BB_Struggle_Suc");
	c.baseGrowingBoundSet = c.GrowingBound_Create(20.0f, 0.0f, 4, 0.0f);
}
void char_script_BloodBoss::InitInLevel() // FUNCTION: SHH 0x1093b9f0
{
	parent::InitInLevel();
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	c.Trans(sq_idx_BloodBoss_Bi_TransFromStun, 0, 0, 0.0f, false);
	c.PlayLayeredSequence(sq_idx_BloodBoss_HeartBeatStop_Layer, 26, 0, 0, 0, 0.0f, false);
}
void char_script_BloodBoss::StartFX() // FUNCTION: SHH 0x1093ba50
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss); }
// Does nothing: neither the boss nor its parent classes have effects to stop here.
void char_script_BloodBoss::StopFX() // FUNCTION: SHH 0x1093ba70
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss); }
// Stuns the boss at set points of the fight, and starts the stage on all fours once the player's pry succeeds.
void char_script_BloodBoss::TickScript(float elapsed) // FUNCTION: SHH 0x1093ba90
{
	parent::TickScript(elapsed);
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	if (!c.bFirstTickHappened)
	{
		c.bFirstTickHappened = true;
		c.SetOldMeleeWeaponCollisionFlag(true);
	}
	if (c.bIsBiped)
	{
		if (c.Health_GetPoints() <= c.rQuadHealthStart)
			c.Health_SetAmount(c.rQuadHealthStart + 10.0);
		if (c.bBiStunTwoPast || c.Health_GetPoints() < c.rQuadHealthStart)
		{
			c.SwitchToBBQuadStance();
			c.BloodBoss_TriggerCine(1);
			c.Health_SetAmount(c.rQuadHealthStart);
			c.TriggerAppropriateGoto();
		}
		else if (!c.GetCurrentState() || c.GetCurrentState()->GetScore() != 11)
		{
			int iLegCtr = 0;
			for (int i = 0; i < 4; i++)
				if (BiBodyPartsBroken[i])
					iLegCtr++;
			if (!bBiStunOnePast && (iLegCtr == 4 || c.bChestFBroke))
			{
				if (!bBiEnteredStunOne)
				{
					bBiEnteredStunOne = true;
					c.SwitchState(11, true);
					c.bStayStunned = true;
				}
				else
				{
					float rHealth = c.Health_GetPoints();
					if (c.rQuadHealthStart + 10.0 >= rHealth)
					{
						c.SwitchState(11, true);
						c.bStayStunned = true;
					}
				}
			}
		}
	}
	else
	{
		if ((!c.GetCurrentState() || c.GetCurrentState()->GetScore() != 11) && (!c.GetCurrentState() || c.GetCurrentState()->GetScore() != 13))
		{
			c.BBQuadSetLevelSide();
			float rHealth = c.Health_GetPoints();
			if (!bQuadStunOnePast)
			{
				if (rHealth <= c.rHealthQuadStunOne)
				{
					c.SwitchState(11, true);
					c.bStayStunned = true;
				}
			}
			else if (!bQuadStunTwoPast)
			{
				if (rHealth <= c.rHealthQuadStunTwo)
				{
					c.SwitchState(11, true);
					c.bStayStunned = true;
				}
			}
			else if (rHealth <= c.rQuadFinalStunHealth)
			{
				c.SwitchState(11, true);
				c.bStayStunned = true;
			}
		}
	}
}
bool char_script_BloodBoss::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x1093bea0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);
	if (moveCondition & 0x4000)
		pass &= c.bIsBiped;
	if (moveCondition & 0x1000000)
	{
		bool bLegsBroke = true;
		for (int ctr = 0; ctr <= 3; ctr++)
			if (!BiBodyPartsBroken[ctr])
				bLegsBroke = false;
		if (c.Target_IsSqCat(_sqcat_dodgeAttack, -1))
			bLegsBroke = false;
		pass &= bLegsBroke;
	}
	if (moveCondition & 0x8000)
		pass &= (c.IsCurSequence(sq_idx_BloodBoss_Quad_IMS_WallCharge_Loop) || c.IsCurSequence(sq_idx_BloodBoss_Quad_IMS_WallCharge_Out));
	if (moveCondition & 0x10000)
		pass &= c.bOnCeiling;
	return pass;
}
void char_script_BloodBoss::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x1093bfe0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	parent::ExecuteCommonMoves(elapsed);
	const bool bLightAttack = c.gbCommand_WasOn(5, 10, 0, 2);
	const bool bBackAttack = bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f);
	const bool bLeftAttack = bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 90.0f);
	const bool bRightAttack = bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f);
	const bool bFrontAttack = bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f);
	const bool bHeavyAttack = c.gbCommand_WasOn(4, 10, 0, 2);
	const bool bGrab = bHeavyAttack && bLightAttack;
	if (c.bIsBiped)
	{
		if (c.bForceTaunt)
		{
			c.AI_Blend(bHeavyAttack, sq_idx_BloodBoss_Bi_TauntAfterKnockDown, 0, 10, false, 24);
		}
		else
		{
			c.AI_Blend(bLightAttack, sq_idx_BloodBoss_Bi_SwingLArm, 0, 10, false, 24);
			c.AI_Blend(bLightAttack, sq_idx_BloodBoss_Bi_SwingRArm, 0, 10, false, 24);
			c.AI_Blend(bRightAttack, sq_idx_BloodBoss_Bi_BackhandLArm, 0, 10, false, 24);
			c.AI_Blend(bLeftAttack, sq_idx_BloodBoss_Bi_BackhandRArm, 0, 10, false, 24);
			c.AI_Blend(bHeavyAttack && bRightAttack, sq_idx_BloodBoss_Bi_LungeSwingLArm, 0, 10, false, 24);
			c.AI_Blend(bHeavyAttack && bRightAttack, sq_idx_BloodBoss_Bi_LungeSwingRArm, 0, 10, false, 24);
			int ctr = 0;
			for (int i = 0; i < 9; i++)
				if (BiBodyPartsBroken[i])
					ctr++;
			if (ctr > 1)
			{
				c.AI_Blend(bHeavyAttack, sq_idx_BloodBoss_Bi_OverheadSwing, 0, 10, false, 24);
				c.AI_Blend(bHeavyAttack, sq_idx_BloodBoss_Bi_Taunt, 0, 10, false, 24);
			}
		}
	}
	else if (!c.bOnCeiling)
	{
		if (c.bForceTaunt)
		{
			c.bForceTaunt = false;
			c.Blend(sq_idx_BloodBoss_Quad_TauntThree, 0, 10, false);
		}
		else
		{
			int iCurAction = c.AI_GetCurrentActionID(0);
			if (iCurAction != ACTIONTYPE_GotoCharacterGoto && iCurAction != ACTIONTYPE_UseCharacterGoto)
			{
				bool bDoingTurn = c.IsCurSequence(sq_idx_BloodBoss_Quad_StrafeHopL) || c.IsCurSequence(sq_idx_BloodBoss_Quad_StrafeHopR);
				int iCurFrame = c.Anim_GetTick(0);
				if (!bDoingTurn || iCurFrame >= 50)
				{
					c.AI_Blend(bHeavyAttack, sq_idx_BloodBoss_Quad_SpinFierceAttack, 0, 10, false, 24);
					c.AI_Blend(bHeavyAttack, sq_idx_BloodBoss_Quad_SwipeLArm, 0, 10, false, 24);
					c.AI_Blend(bHeavyAttack, sq_idx_BloodBoss_Quad_SwipeRArm, 0, 10, false, 24);
				}
			}
			else if (iCurAction == ACTIONTYPE_UseCharacterGoto)
			{
				c.AI_Blend(bHeavyAttack, sq_idx_BloodBoss_Quad_PushBackAttack, 0, 10, false, 24);
				if (TGO::GetTotalElapsedGameTime() - c.rUseHintStartTimer > 9.0)
				{
					c.rStartStalkTime = TGO::GetTotalElapsedGameTime();
					c.AI_NotifyActionComplete();
				}
			}
		}
	}
}
bool char_script_BloodBoss::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x1093c630
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_BloodBoss::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x1093c660
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	switch (action)
	{
	case ACTIONTYPE_INVALID:
		switch (event) { default: break; }
		break;
	case ACTIONTYPE_AttackMelee:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_IgnoreQuadrantToAttack(true);
			break;
		case SE_ActionTick:
			if (!c.bIsBiped && c.bOnCeiling)
				c.Blend(sq_idx_BloodBoss_Quad_CeilingGrab_Dive, 50, 10, false);
			c.Stalk_UpdateAIInput(Brain);
			break;
		}
		break;
	case ACTIONTYPE_GotoCharacterGoto:
		switch (event)
		{
		break;
		case SE_ActionStart:
		case SE_ActionTick:
		{
			if (c.IMS_CheckDisengage())
				return;
			float urgency = UrgencyToMagnitude(Brain.Get_MoveUrgency());
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), urgency, !c.AI_IsSuppressed(0.0f));
			break;
		}
		case SE_ActionEnd:
			c.eAINavMode = SCRIPTNAV_Normal;
			break;
		}
		break;
	case ACTIONTYPE_UseCharacterGoto:
		switch (event)
		{
		break;
		case SE_ActionStart:
			if (!c.bClimbWall)
				c.Blend(sq_idx_BloodBoss_Quad_Turn180, 0, 5, false);
			c.rUseHintStartTimer = TGO::GetTotalElapsedGameTime();
			break;
		case SE_ActionTick:
		{
			bool bIsHackFixSeq = c.IsCurSequence(sq_idx_BloodBoss_Quad_StrafeHopL) || c.IsCurSequence(sq_idx_BloodBoss_Quad_StrafeHopR);
			bool bIsAttack = c.IsSqCat(_sqcat_attack, -1) && !bIsHackFixSeq;
			if (bIsAttack || c.bOnCeiling || (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 11))
			{
				c.AI_NotifyActionComplete();
				return;
			}
			if (!c.IMS_IsUsingIMS(0))
			{
				bool bDoingTaunt = c.IsCurSequence(sq_idx_BloodBoss_Quad_TauntOne) || c.IsCurSequence(sq_idx_BloodBoss_Quad_TauntTwo) || c.IsCurSequence(sq_idx_BloodBoss_Quad_TauntThree);
				bool bDoingTurn = c.IsCurSequence(sq_idx_BloodBoss_Quad_Turn180);
				if (!bDoingTurn)
				{
					TVector vIntendedFacing;
					c.AI_GetFacingToTarget(vIntendedFacing);
					c.Rotate_TowardsFacing(vIntendedFacing, 800.0f, false, false);
				}
				if (!bDoingTaunt && !bDoingTurn)
					c.BBQuadStrafeBehavior();
			}
			break;
		}
		}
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
			float rUrgencySpeed = c.UrgencyToMagnitude(Brain.Get_MoveUrgency());
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), rUrgencySpeed, false);
			break;
		}
		case SE_ActionEnd:
			c.eAINavMode = SCRIPTNAV_Normal;
			break;
		}
		break;
	default:
		parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted);
		break;
	}
}
bool char_script_BloodBoss::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x1093cb40 // MATCH-PENDING: R17, two code-free statements (line 427, DoBBWallCharge branch) at X360 _d lines 526-531 (no code there; owner ruling 2026-12-11)
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	if (ScriptName == TIDStringLiteral("DoBBWallCharge"))
	{ if (0) {} if (0) {}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("KilledEnemy"))
	{
		static int deathCounter = 0;
		deathCounter++;
		if (deathCounter % 2)
			c.Hud_SetLoadingScreenTip("ScarletTip_1");
		else
			c.Hud_SetLoadingScreenTip("ScarletTip_2");
		return true;
	}
	else
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}
// Counts the hits on each limb, the hips and the chest, breaks parts that had enough, and names the wound.
void char_script_BloodBoss::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x1093ccf0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	if (damageType == TIDStringLiteral("Undetermined"))
	{
		if (!weaponName.IsEmpty() || attackerCharacterClass == CHARCLASS_INVALID)
		{
			if (damageType == TIDStringLiteral("Undetermined"))
			{
				bool bShot = (weaponName == TIDStringLiteral("Shotgun_Shell") || weaponName == TIDStringLiteral("Rifle_Bullet") || weaponName == TIDStringLiteral("Laser_Blast"));
				if (weaponName == TIDStringLiteral("largeknife"))
				{
					if (c.bIsBiped)
						damageType = TIDStringLiteral("defend");
				}
				else if (weaponName == TIDStringLiteral("Pipe") || weaponName == TIDStringLiteral("Axe") || weaponName == TIDStringLiteral("Shotgun") || weaponName == TIDStringLiteral("Rifle") || weaponName == TIDStringLiteral("Pistol") || weaponName == TIDStringLiteral("Laser") || attackerCharacterClass == CHARCLASS_INVALID)
				{
					if (c.bIsBiped)
					{
						if (c.IsSqCat(_sqcat_stunned, -1))
						{
							if ((hitLocation & 0x200) || (hitLocation & 0x70000000))
							{
								if (!c.BiBodyPartsBroken[4])
								{
									hitLocation = 0x20000000;
									if (bShot && c.iBiLUArmHits <= 3)
										c.iBiLUArmHits = 3;
									else
										c.iBiLUArmHits++;
									if (iBiLUArmHits >= 3)
									{
										c.BiBodyPartsBroken[4] = true;
										damageType = TIDStringLiteral("PipeDamage");
									}
									else
										damageType = TIDStringLiteral("BulletNoBlood");
								}
								else if (!c.BiBodyPartsBroken[5])
								{
									hitLocation = 0x10000000;
									if (bShot && c.iBiLLArmHits <= 3)
										c.iBiLLArmHits = 3;
									else
										c.iBiLLArmHits++;
									if (iBiLLArmHits >= 3)
									{
										c.BiBodyPartsBroken[5] = true;
										damageType = TIDStringLiteral("PipeDamage");
									}
									else
										damageType = TIDStringLiteral("BulletNoBlood");
								}
								else
									damageType = TIDStringLiteral("BloodOnly");
							}
							else if ((hitLocation & 0x400) || (hitLocation & 0x7000000))
							{
								if (!c.BiBodyPartsBroken[6])
								{
									hitLocation = 0x2000000;
									if (bShot && c.iBiRUArmHits <= 3)
										c.iBiRUArmHits = 3;
									else
										c.iBiRUArmHits++;
									if (iBiRUArmHits >= 3)
									{
										c.BiBodyPartsBroken[6] = true;
										damageType = TIDStringLiteral("PipeDamage");
									}
									else
										damageType = TIDStringLiteral("BulletNoBlood");
								}
								else if (!c.BiBodyPartsBroken[7])
								{
									hitLocation = 0x1000000;
									if (bShot && iBiRLArmHits <= 3)
										c.iBiRLArmHits = 3;
									else
										c.iBiRLArmHits++;
									if (iBiRLArmHits >= 3)
									{
										c.BiBodyPartsBroken[7] = true;
										damageType = TIDStringLiteral("PipeDamage");
									}
									else
										damageType = TIDStringLiteral("BulletNoBlood");
								}
								else
									damageType = TIDStringLiteral("BloodOnly");
							}
							else if (hitLocation & 0x80)
							{
								damageType = TIDStringLiteral("PipeDamage");
							}
							else if (hitLocation & 0x8000)
							{
								if (!c.BiBodyPartsBroken[8])
								{
									damageType = TIDStringLiteral("PipeDamage");
									c.BiBodyPartsBroken[8] = true;
								}
								else
									damageType = TIDStringLiteral("BloodOnly");
							}
							else if (hitLocation & 0xf000)
							{
								damageType = TIDStringLiteral("BulletNoBlood");
							}
						}
						else
						{
							if ((hitLocation & 0x100000) && !c.BiBodyPartsBroken[0])
							{
								c.iBiLULegHits++;
								if (bShot && c.iBiLULegHits <= 3)
									c.iBiLULegHits = 4;
								else if (powerLevel == 4 && c.iBiLULegHits <= 3)
									c.iBiLULegHits++;
								if (c.iBiLULegHits == 4)
								{
									c.BiBodyPartsBroken[0] = true;
									c.Trans(sq_idx_BloodBoss_Bi_R1_LLegL, 0, 0, 0.0f, false);
									damageType = TIDStringLiteral("PipeDamage");
								}
								else if (c.iBiLULegHits < 4)
									damageType = TIDStringLiteral("BulletNoBlood");
							}
							else if ((hitLocation & 0x200000) || ((hitLocation & 0x100000) && c.BiBodyPartsBroken[0]))
							{
								hitLocation = 0x200000;
								c.iBiLLLegHits++;
								if (bShot && c.iBiLLLegHits <= 3)
									c.iBiLLLegHits = 4;
								else if (powerLevel == 4 && c.iBiLLLegHits <= 3)
									c.iBiLLLegHits++;
								if (c.iBiLLLegHits == 4)
								{
									c.BiBodyPartsBroken[1] = true;
									c.Trans(sq_idx_BloodBoss_Bi_R1_LLegL, 0, 0, 0.0f, false);
									damageType = TIDStringLiteral("PipeDamage");
								}
								else if (c.iBiLLLegHits < 4)
									damageType = TIDStringLiteral("BulletNoBlood");
							}
							else if ((hitLocation & 0x10000) && !c.BiBodyPartsBroken[2])
							{
								c.iBiRULegHits++;
								if (bShot && c.iBiRULegHits <= 3)
									c.iBiRULegHits = 4;
								else if (powerLevel == 4 && c.iBiRULegHits <= 3)
									c.iBiRULegHits++;
								if (c.iBiRULegHits == 4)
								{
									c.BiBodyPartsBroken[2] = true;
									c.Trans(sq_idx_BloodBoss_Bi_R1_RLegR, 0, 0, 0.0f, false);
									damageType = TIDStringLiteral("PipeDamage");
								}
								else if (c.iBiRULegHits < 4)
									damageType = TIDStringLiteral("BulletNoBlood");
							}
							else if ((hitLocation & 0x20000) || ((hitLocation & 0x10000) && c.BiBodyPartsBroken[2]))
							{
								hitLocation = 0x20000;
								c.iBiRLLegHits++;
								if (bShot && c.iBiRLLegHits <= 3)
									c.iBiRLLegHits = 4;
								else if (powerLevel == 4 && c.iBiRLLegHits <= 3)
									c.iBiRLLegHits++;
								if (c.iBiRLLegHits == 4)
								{
									c.BiBodyPartsBroken[3] = true;
									c.Trans(sq_idx_BloodBoss_Bi_R1_RLegR, 0, 0, 0.0f, false);
									damageType = TIDStringLiteral("PipeDamage");
								}
								else if (c.iBiRLLegHits < 4)
									damageType = TIDStringLiteral("BulletNoBlood");
							}
							else if (hitLocation & 0x20000000)
							{
								c.iBiLUArmHits++;
								if (bShot && c.iBiLUArmHits <= 3)
									c.iBiLUArmHits = 3;
								else if (powerLevel == 4 && c.iBiLUArmHits <= 2)
									c.iBiLUArmHits++;
								if (c.iBiLUArmHits == 3)
								{
									c.BiBodyPartsBroken[4] = true;
									if (!c.IsSqCat(_sqcat_stunned, -1))
										c.Trans(sq_idx_BloodBoss_Bi_R1_LLegL, 0, 0, 0.0f, false);
									damageType = TIDStringLiteral("PipeDamage");
								}
								else if (c.iBiLUArmHits < 3)
									damageType = TIDStringLiteral("BulletNoBlood");
							}
							else if (hitLocation & 0x10000000)
							{
								c.iBiLLArmHits++;
								if (bShot && c.iBiLLArmHits <= 2)
									c.iBiLLArmHits = 3;
								else if (powerLevel == 4 && c.iBiLLArmHits <= 2)
									c.iBiLLArmHits++;
								if (c.iBiLLArmHits == 3)
								{
									c.BiBodyPartsBroken[5] = true;
									if (!c.IsSqCat(_sqcat_stunned, -1))
										c.Trans(sq_idx_BloodBoss_Bi_R1_LLegL, 0, 0, 0.0f, false);
									damageType = TIDStringLiteral("PipeDamage");
								}
								else if (c.iBiLLArmHits < 3)
									damageType = TIDStringLiteral("BulletNoBlood");
							}
							else if (hitLocation & 0x70000000)
							{
								if (!c.BiBodyPartsBroken[4])
								{
									c.iBiLUArmHits++;
									if (bShot && c.iBiLUArmHits <= 2)
										c.iBiLUArmHits = 3;
									else if (powerLevel == 4 && c.iBiLUArmHits <= 2)
										c.iBiLUArmHits++;
									hitLocation = 0x20000000;
									if (c.iBiLUArmHits == 3)
									{
										c.BiBodyPartsBroken[4] = true;
										if (!c.IsSqCat(_sqcat_stunned, -1))
											c.Trans(sq_idx_BloodBoss_Bi_R1_LLegL, 0, 0, 0.0f, false);
										damageType = TIDStringLiteral("PipeDamage");
									}
									else if (c.iBiLUArmHits < 3)
										damageType = TIDStringLiteral("BulletNoBlood");
								}
								else if (!c.BiBodyPartsBroken[5])
								{
									c.iBiLLArmHits++;
									if (bShot && c.iBiLLArmHits <= 2)
										c.iBiLLArmHits = 3;
									else if (powerLevel == 4 && c.iBiLLArmHits <= 2)
										c.iBiLLArmHits++;
									hitLocation = 0x10000000;
									if (c.iBiLLArmHits == 3)
									{
										c.BiBodyPartsBroken[5] = true;
										if (!c.IsSqCat(_sqcat_stunned, -1))
											c.Trans(sq_idx_BloodBoss_Bi_R1_LLegL, 0, 0, 0.0f, false);
										damageType = TIDStringLiteral("PipeDamage");
									}
									else if (c.iBiLLArmHits < 3)
										damageType = TIDStringLiteral("BulletNoBlood");
								}
							}
							else if (hitLocation & 0x2000000)
							{
								c.iBiRUArmHits++;
								if (bShot && c.iBiRUArmHits <= 2)
									c.iBiRUArmHits = 3;
								else if (powerLevel == 4 && c.iBiRUArmHits <= 2)
									c.iBiRUArmHits++;
								if (c.iBiRUArmHits == 3)
								{
									c.BiBodyPartsBroken[6] = true;
									if (!c.IsSqCat(_sqcat_stunned, -1))
										c.Trans(sq_idx_BloodBoss_Bi_R1_RLegR, 0, 0, 0.0f, false);
									damageType = TIDStringLiteral("PipeDamage");
								}
								else if (c.iBiRUArmHits < 3)
									damageType = TIDStringLiteral("BulletNoBlood");
							}
							else if (hitLocation & 0x1000000)
							{
								c.iBiRLArmHits++;
								if (bShot && c.iBiRLArmHits <= 2)
									c.iBiRLArmHits = 3;
								else if (powerLevel == 4 && c.iBiRLArmHits <= 2)
									c.iBiRLArmHits++;
								if (c.iBiRLArmHits == 3)
								{
									c.BiBodyPartsBroken[7] = true;
									if (!c.IsSqCat(_sqcat_stunned, -1))
										c.Trans(sq_idx_BloodBoss_Bi_R1_RLegR, 0, 0, 0.0f, false);
									damageType = TIDStringLiteral("PipeDamage");
								}
								else if (c.iBiRLArmHits < 3)
									damageType = TIDStringLiteral("BulletNoBlood");
							}
							else if (hitLocation & 0x7000000)
							{
								if (!c.BiBodyPartsBroken[6])
								{
									c.iBiRUArmHits++;
									if (bShot && c.iBiRUArmHits <= 2)
										c.iBiRUArmHits = 3;
									else if (powerLevel == 4 && c.iBiRUArmHits <= 2)
										c.iBiRUArmHits++;
									hitLocation = 0x2000000;
									if (c.iBiRUArmHits == 3)
									{
										c.BiBodyPartsBroken[6] = true;
										if (!c.IsSqCat(_sqcat_stunned, -1))
											c.Trans(sq_idx_BloodBoss_Bi_R1_RLegR, 0, 0, 0.0f, false);
										damageType = TIDStringLiteral("PipeDamage");
									}
									else if (c.iBiRUArmHits < 3)
										damageType = TIDStringLiteral("BulletNoBlood");
								}
								else if (!c.BiBodyPartsBroken[7])
								{
									c.iBiRLArmHits++;
									if (bShot && c.iBiRLArmHits <= 2)
										c.iBiRLArmHits = 3;
									else if (powerLevel == 4 && c.iBiRLArmHits <= 2)
										c.iBiRLArmHits++;
									hitLocation = 0x1000000;
									if (c.iBiRLArmHits == 3)
									{
										c.BiBodyPartsBroken[7] = true;
										if (!c.IsSqCat(_sqcat_stunned, -1))
											c.Trans(sq_idx_BloodBoss_Bi_R1_RLegR, 0, 0, 0.0f, false);
										damageType = TIDStringLiteral("PipeDamage");
									}
									else if (c.iBiRLArmHits < 3)
										damageType = TIDStringLiteral("BulletNoBlood");
								}
							}
							else if (hitLocation & 0x80)
							{
								damageType = TIDStringLiteral("PipeDamage");
							}
							else if (hitLocation & 0x8000)
							{
								if (!c.BiBodyPartsBroken[8])
								{
									damageType = TIDStringLiteral("PipeDamage");
									c.BiBodyPartsBroken[8] = true;
								}
								else
									damageType = TIDStringLiteral("BloodOnly");
							}
							else if (hitLocation & 0x1000)
							{
								float rMaxDmg = 9.0f;
								if (!c.bChestFBroke)
								{
									float rDmgCtr = 0.2f;
									if (!bHandled && weaponName == TIDStringLiteral("Pistol_Bullet"))
										rDmgCtr = 0.5f;
									if (!bHandled && weaponName == TIDStringLiteral("Rifle_Bullet"))
										rDmgCtr = 1.0f;
									if (!bHandled && weaponName == TIDStringLiteral("Shotgun_Shell"))
										rDmgCtr = 0.4f;
									if (!bHandled && weaponName == TIDStringLiteral("Laser_Blast"))
										rDmgCtr = 9.0f;
									c.rChestFDmgCtr += rDmgCtr;
									int iCtr = 0;
									for (int i = 0; i < 4; i++)
									{
										if (c.BiBodyPartsBroken[i])
											iCtr++;
									}
									switch (iCtr)
									{
									case 0: rMaxDmg = 8.0f; break;
									case 1: rMaxDmg = 5.0f; break;
									case 2: rMaxDmg = 2.5f; break;
									case 3: rMaxDmg = 1.1f; break;
									case 4: rMaxDmg = 1.0f; break;
									}
								}
								if (!c.bChestFBroke && c.rChestFDmgCtr >= rMaxDmg)
								{
									damageType = TIDStringLiteral("PipeDamage");
									c.bChestFBroke = true;
								}
								else if (c.bChestFBroke)
									damageType = TIDStringLiteral("BloodOnly");
								else
									damageType = TIDStringLiteral("BulletNoBlood");
							}
						}

						if (damageType == TIDStringLiteral("Undetermined"))
							damageType = TIDStringLiteral("BloodOnly");
					}
					else
						damageType = TIDStringLiteral("BloodOnly");
				}
			}
		}
	}

	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
// Puts the wound on the body if its type is known and nothing else has dealt with the hit yet.
void char_script_BloodBoss::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x1093fb80
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	if (damageType != TIDStringLiteral("Undetermined"))
	{
		if (!bHandled)
		{
			bHandled = true;
			GetWoundManager()->WoundCharacter(c.m_owner, hitLocation, damageType, boneIndex, impactPos, impactNormal);
		}
	}
	if (!bHandled)
		parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}





// Refreshes the script variables, runs the boss's states, and then does the work that every state needs.
void char_script_BloodBoss::TickStateManager(float elapsed) // FUNCTION: SHH 0x1093fcd0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);

	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);

	c.ExecuteConditionalScripts(elapsed);
}


// On all fours the boss is aimed at by its heart, except while it hangs from the ceiling. Also keeps the stun
// points full, so that the ordinary stun never happens, and updates the dripping blood.
void char_script_BloodBoss::UpdateVariables(float elapsed) // FUNCTION: SHH 0x1093fd50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);

	parent::UpdateVariables(elapsed);




	if (!c.bIsBiped)
	{
		if (CurSequence_IsCategory(_sqcat_ceiling, -1))
			c.ResetTargetingBone(-1);
		else
			c.SetTargetingBone("bind_torsoHeart", -1);
	}
	c.UpdateBBAmbientFX();


	c.Stun_Change(1000.0f);





}



// The boss does nothing special on its first script tick.
void char_script_BloodBoss::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x1093fdd0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss); parent::ExecuteFirstScriptTick(elapsed);


}


// Decides which limbs of the living boss can be hit. The hands never can. On two legs, and unless the player
// holds a gun, the legs cannot be hit during the stun, and outside it neither the arms nor, once both are
// broken, the lower legs.
void char_script_BloodBoss::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x1093fe00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	parent::ExecuteConditionalScripts(elapsed);
	if (c.Health_GetPoints() > 0.0f)
	{
		c.Coll_EnableDefensive(c.m_capsule_Dbind_leftHand, false);
		c.Coll_EnableDefensive(c.m_capsule_Dbind_rightHand, false);
		if (c.bIsBiped)
		{
			if (!c.GetCurrentState() || c.GetCurrentState()->GetScore() != 11)
			{
				if (!c.Item_IsRangedInHand(c.GetPlayerID()))
				{
					c.Coll_EnableDefensive(c.m_capsule_Dbind_leftArm, false);
					c.Coll_EnableDefensive(c.m_capsule_Dbind_leftForearm, false);
					c.Coll_EnableDefensive(c.m_capsule_Dbind_rightArm, false);
					c.Coll_EnableDefensive(c.m_capsule_Dbind_rightForearm, false);
					if (BiBodyPartsBroken[1] && BiBodyPartsBroken[3])
					{
						c.Coll_EnableDefensive(c.m_capsule_Dbind_leftleg, false);
						c.Coll_EnableDefensive(c.m_capsule_Dbind_rightleg, false);
					}
				}
			}
			else
			{
				if (!c.Item_IsRangedInHand(c.GetPlayerID()))
				{
					c.Coll_EnableDefensive(c.m_capsule_Dbind_leftUpLeg, false);
					c.Coll_EnableDefensive(c.m_capsule_Dbind_leftleg, false);
					c.Coll_EnableDefensive(c.m_capsule_Dbind_rightUpLeg, false);
					c.Coll_EnableDefensive(c.m_capsule_Dbind_rightleg, false);
				}
			}
		}
	}
}


// Header-owned state and base methods in this object:
// FUNCTION: SHH 0x109415f0 ?Init@?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941610 ?Enter@?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941680 ?Exit@?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x109416e0 ?SetAnim@?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941700 ?ScoreControl@?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAE_NXZ
// FUNCTION: SHH 0x10941720 ?ExecuteNavigation@?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x109417a0 ?ExecuteMoves@?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x109417c0 ?DuringCommitted@?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10941840 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_BloodBoss@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10941870 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_BloodBoss@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x109418f0 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_BloodBoss@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10941920 ?GetTypeName@?$TScriptStateImpl@Uchar_script_BloodBoss@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x10941940 ?Init@?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941960 ?Enter@?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941990 ?Exit@?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x109419b0 ?SetAnim@?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941a20 ?ScoreControl@?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAE_NXZ
// FUNCTION: SHH 0x10941a40 ?ExecuteNavigation@?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10941af0 ?ExecuteMoves@?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10941b10 ?DuringCommitted@?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10941b30 ?Init@?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941b50 ?Enter@?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941b70 ?Exit@?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941b90 ?SetAnim@?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941c70 ?ScoreControl@?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAE_NXZ
// FUNCTION: SHH 0x10941e90 ?ExecuteNavigation@?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x109420b0 ?ExecuteMoves@?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x109420d0 ?DuringCommitted@?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x109420f0 ?Init@?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942110 ?Enter@?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942150 ?Exit@?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942190 ?SetAnim@?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x109421d0 ?ScoreControl@?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAE_NXZ
// FUNCTION: SHH 0x109422d0 ?ExecuteNavigation@?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10942300 ?ExecuteMoves@?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10942320 ?DuringCommitted@?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10942360 ?Init@?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942380 ?Enter@?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942510 ?Exit@?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x109425d0 ?SetAnim@?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942690 ?ScoreControl@?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAE_NXZ
// FUNCTION: SHH 0x109426e0 ?ExecuteNavigation@?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10942700 ?ExecuteMoves@?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10942720 ?DuringCommitted@?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x109429d0 ?Init@?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x109429f0 ?Enter@?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942a20 ?Exit@?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942a50 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942a80 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAE_NXZ
// FUNCTION: SHH 0x10942b00 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10942b20 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10942b50 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAEXM@Z








// Compiler-generated in this object:
// FUNCTION: SHH 0x10942b80 ??_E?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10942bc0 ??_E?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10942c00 ??_E?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10942c40 ??_E?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10942c80 ??_G?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10942cc0 ??_G?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10942d00 ??_E?$TScriptStateImpl@Uchar_script_BloodBoss@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x10943080 ??_Echar_script_Nightmare@@UAEPAXI@Z
// FUNCTION: SHH 0x109436f0 ??_Gchar_script_BloodBoss@@UAEPAXI@Z
