// flags: /D GCORE_IMPORT
#include "SHV_SiamCharacter.h"
#include "SHV_SiamState_Idle.h"
#include "SHV_SiamState_Nav.h"
#include "SHV_BaseState_Interaction.h"
#include "SHV_NightmareState_Stalk.h"
#include "SHV_NightmareState_Death.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "GO.h"
#include "IObject.h"
#include "SHV_SequenceCategories.h"



// FUNCTION: SHH 0x10a43580 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Siam@@@scripting@@UAEPAUTScriptCharacter@2@XZ
static scripting::TScriptCharacterDefImpl<char_script_Siam> tmp_cs_Siam_("Siam"); bool char_script_Siam::m_unDeadStripped; SCRIPT_CHARACTER_CLASS_INFO(char_script_Siam) // FUNCTION: SHH 0x10a3e0d0 // FUNCTION: SHH 0x10a3e150
	m_classInfo->m_attackTable.Add("a_Siam");
	m_classInfo->m_reactionTable.Add("r_Siam");
	m_classInfo->m_bodyTable = "b_Siam";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Siam";
	m_classInfo->m_categories.Add("Siam");





}
void char_script_Siam::AddStates() // FUNCTION: SHH 0x10a3e1f0
{

	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);
	TScriptState_siam_idle<char_script_Siam>* new_state_siam_idle = new TScriptState_siam_idle<char_script_Siam>(this); AddState(new_state_siam_idle);
	TScriptState_siam_nav<char_script_Siam>* new_state_siam_nav = new TScriptState_siam_nav<char_script_Siam>(this); AddState(new_state_siam_nav);
	TScriptState_interaction<char_script_Siam>* new_state_interaction = new TScriptState_interaction<char_script_Siam>(this); AddState(new_state_interaction);
	TScriptState_nightmare_stalk<char_script_Siam>* new_state_nightmare_stalk = new TScriptState_nightmare_stalk<char_script_Siam>(this); AddState(new_state_nightmare_stalk);
	TScriptState_nightmare_death<char_script_Siam>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_Siam>(this); AddState(new_state_nightmare_death);
}
void char_script_Siam::InitCollision() // FUNCTION: SHH 0x10a3e4e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);
	m_capsule_Dbind_leftUpLeg = DefineCollisionCapsule("Dbind_leftUpLeg", 0x100000);
	m_capsule_Dbind_leftLeg = DefineCollisionCapsule("Dbind_leftLeg", 0x200000);
	m_capsule_Dbind_rightUpLeg = DefineCollisionCapsule("Dbind_rightUpLeg", 0x10000);
	m_capsule_Dbind_rightLeg = DefineCollisionCapsule("Dbind_rightLeg", 0x20000);
	m_capsule_Dbind_spine3 = DefineCollisionCapsule("Dbind_spine3", 0xf000);
	m_capsule_Dbind_femLeftForearm = DefineCollisionCapsule("Dbind_femLeftForearm", 0x4000);
	m_capsule_Dbind_femSpine2 = DefineCollisionCapsule("Dbind_femSpine2", 0x10);
	m_capsule_Dbind_femLeftUpLeg = DefineCollisionCapsule("Dbind_femLeftUpLeg", 0x8000);
	m_capsule_Dbind_femLeftLeg = DefineCollisionCapsule("Dbind_femLeftLeg", 0x400000);
	m_capsule_Dbind_femRightUpLeg = DefineCollisionCapsule("Dbind_femRightUpLeg", 0x8000);
	m_capsule_Dbind_femRightLeg = DefineCollisionCapsule("Dbind_femRightLeg", 0x40000);
	m_capsule_Dbind_leftArmRoll1 = DefineCollisionCapsule("Dbind_leftArmRoll1", 0x20000000);
	m_capsule_Dbind_leftForearm = DefineCollisionCapsule("Dbind_leftForearm", 0x10000000);
	m_capsule_Dbind_jaw = DefineCollisionCapsule("Dbind_jaw", 0x80);
	m_capsule_Dbind_rightArmRoll1 = DefineCollisionCapsule("Dbind_rightArmRoll1", 0x2000000);
	m_capsule_Dbind_rightForearm = DefineCollisionCapsule("Dbind_rightForearm", 0x1000000);
}
void char_script_Siam::PreCache() // FUNCTION: SHH 0x10a3e6a0
{
	parent::PreCache();
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);
	c.FX_PreCache(TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_PUMMEL"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_BLOOD_SIAM_ARM_CRUSH"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_BLOOD_SIAM_ARM_KNOCK"));
	c.SoundPreCache("siam");
}
void char_script_Siam::InitScript() // FUNCTION: SHH 0x10a3e7e0
{
	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);
	c.SoundCache("siam", -1);
	if (c.GetCurrentDifficulty() == 1)
	{
		c.Health_InitialSetup(150.0f, 150.0f);
		c.Health_SetCritical(10.0f);
		c.Stun_Setup(150.0f, 150.0f);
		c.Stun_SetRegenRate(2.0f);
	}
	else
	{
		c.Health_InitialSetup(100.0f, 100.0f);
		c.Health_SetCritical(10.0f);
		c.Stun_Setup(100.0f, 100.0f);
		c.Stun_SetRegenRate(1.5f);
	}
	c.RemoveCharacterBoundFromWorld();
	m_basicBoundHandle = c.CreateBoundToOffsetCharacterProxyBoundCapsule(true, 33.5f, TVector(0.0f, 33.5f, 0.0f), TVector(0.0f, 38.0f, 0.0f), TVector::ZERO);
	m_combatBoundHandle = c.CreateBoundToOffsetCharacterProxyBoundCylinder(false, 35.0f, TVector(0.0f, 0.0f, 10.0f), TVector(0.0f, 70.0f, 10.0f), TVector::ZERO);
	m_leftArmBoundHandle = c.CreateBoundToBoneCharacterProxyBoundSphere(true, 12.0f, TIDStringLiteral("bind_leftForearm"), TVector(0.0f, 35.0f, 0.0f));
	m_rightArmBoundHandle = c.CreateBoundToBoneCharacterProxyBoundSphere(true, 12.0f, TIDStringLiteral("bind_rightForearm"), TVector(0.0f, -35.0f, 0.0f));
	c.AddBoundToWorld(m_basicBoundHandle);
	c.AddBoundToWorld(m_combatBoundHandle);
	c.AddBoundToWorld(m_leftArmBoundHandle);
	c.AddBoundToWorld(m_rightArmBoundHandle);
	c.iCurrentWatch = 5;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, bRetreatingToResetArmor, "bRetreatingToResetArmor", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, bIsSiamDoingTurn, "bIsSiamDoingTurn", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rDegToRetreatFacing, "rDegToRetreatFacing", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rDestAngleDelta, "rDestAngleDelta", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, tSiamChargingTime, "tSiamChargingTime", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
}
void char_script_Siam::InitInLevel() // FUNCTION: SHH 0x10a3eed0
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Siam); }

void char_script_Siam::StartFX() // FUNCTION: SHH 0x10a3eef0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Siam); }

void char_script_Siam::StopFX() // FUNCTION: SHH 0x10a3ef10
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Siam); }

void char_script_Siam::TickScript(float elapsed) // FUNCTION: SHH 0x10a3ef30
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Siam); }

bool char_script_Siam::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10a3ef60
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);
	bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);
	if (moveCondition & 0x100000)
		pass &= (c.bRetreatingToResetArmor || c.bTurnAttackIsArmored || c.bLowStanceIsArmored);
	if (moveCondition & 0x800000)
		pass &= (tSiamRecentReaction > 0 && c.GetCharacterClass(c.stalkTarget) == 1 && c.TargetInFOV(120.0f, 4, false, c.stalkTarget));
	if (moveCondition & 0x400000)
		pass &= (c.GetCharacterClass(c.stalkTarget) == 1 && c.TargetInFOV(120.0f, 4, false, c.stalkTarget));
	if (moveCondition & 0x200000)
		pass &= (c.iSuperArmorValue > 0);
	if (moveCondition & 0x1000000)
		pass &= (c.tImmuneToShotgunTime > 0);
	return pass;
}
void char_script_Siam::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10a3f120
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);
	parent::ExecuteCommonMoves(elapsed);
	int iAttkBlendTicks = 10;
	if (c.bNMareInTurnSeq)
		iAttkBlendTicks = 30;
	if (!c.bRetreatingToResetArmor)
	{
		c.AI_Blend(c.gbCommand_WasOn(5, 0, 0, 2), sq_idx_SAM_GroundPummel, 0, iAttkBlendTicks, false, 24);
		if (c.tSiamChargingTime < 70)
			c.AI_Blend(c.gbCommand_WasOn(5, 0, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f), sq_idx_SAM_SuperPunch, 0, iAttkBlendTicks, false, 24);
		c.AI_Blend(c.gbCommand_WasOn(5, 0, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f), sq_idx_SAM_LeftHook, 0, iAttkBlendTicks, false, 24);
		c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f), sq_idx_SAM_Backhand_Right, 0, iAttkBlendTicks, false, 24);
	}
}
bool char_script_Siam::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10a3f440
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_Siam::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x10a3f470
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);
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
		case SE_ActionTick:
			if (c.bRetreatingToResetArmor && c.tSiamRetreatTime > 0 && !c.IsSqCat(_sqcat_fullycommitted, -1) && c.Siam_CanRetreat(60.0f))
				c.AI_PressMovementWorld(c.Siam_GetRetreatDir(), 1.0f, false);
			break;
		}
		break;
	default:
		parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted);
		break;
	}
}
bool char_script_Siam::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x10a3f570
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);
	if (ScriptName == TIDStringLiteral("IsSiam"))
	{
		c.IMS_ScriptOverride(true);
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
	}
	if (ScriptName == TIDStringLiteral("IsInCombat"))
	{
		bool* gamemessage = (bool*)__pOptionalData;
		*gamemessage = c.stalkTarget != 0;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("R1_FrontReactVariant"))
	{
		if (c.bUseHitReactVariant)
		{
			c.Blend(sq_idx_SAM_R1_HighFU, 0, 10, false);
			c.bUseHitReactVariant = false;
		}
		else
		{
			c.Blend(sq_idx_SAM_R1_HighFD, 0, 10, false);
			c.bUseHitReactVariant = true;
		}
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
	}
	if (ScriptName == TIDStringLiteral("R2_FrontReactVariant"))
	{
		if (c.bUseHitReactVariant)
		{
			c.Blend(sq_idx_SAM_R2_HighFU, 0, 10, false);
			c.bUseHitReactVariant = false;
		}
		else
		{
			c.Blend(sq_idx_SAM_R2_HighFD, 0, 10, false);
			c.bUseHitReactVariant = true;
		}
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
	}
	if (ScriptName == TIDStringLiteral("AvoidCharacters"))
	{
		c.tPhantomHitBuddyRecently = 10;
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
	}
	return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}
void char_script_Siam::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a3fa90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);
	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
void char_script_Siam::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a3fae0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);
	if (!bHandled)
		parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}




void char_script_Siam::TickStateManager(float elapsed) // FUNCTION: SHH 0x10a3fb30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);

	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);

	c.ExecuteConditionalScripts(elapsed);
}




void char_script_Siam::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10a3fbb0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);
	parent::UpdateVariables(elapsed);
	TVector vToTarget;
	c.AI_GetFacingToObjectByID(TGO::GetPlayer()->GetID(), vToTarget);
	float rDegsToFacing = c.AI_GetAngleToFacing(vToTarget);
	c.rDegToPlayerFacing = MAbs(rDegsToFacing);
	TVector vIntendedFacing;
	TVector vIntendedFacingDebug(vIntendedFacing.x, vIntendedFacing.y + 2.0, vIntendedFacing.z + 50.0);
	if (c.bRetreatingToResetArmor && c.Siam_CanRetreat(60.0f))
	{
		vIntendedFacing = c.Siam_GetRetreatDir();
		c.ScriptDebug_Line(vIntendedFacing, vIntendedFacingDebug, 1.0f, TRGBA(TRGB(1.0f, 1.0f, 0.0f)));
	}
	float rDegsToDesFacing = c.AI_GetAngleToFacing(vIntendedFacing);
	c.rDegToRetreatFacing = MAbs(rDegsToDesFacing);
	if (c.IsCurSequence(c.sOmni_Run) && !c.IsSqCat(_sqcat_fullycommitted, -1))
		c.tSiamChargingTime++;
	if (c.IsSqCat(_sqcat_reaction, -1))
		c.tSiamRecentReaction = 60;
	if (c.tSiamRecentReaction > 0)
		c.tSiamRecentReaction--;
	if (c.tPhantomHitBuddyRecently > 0)
		c.tPhantomHitBuddyRecently--;
	if (c.bNMareInTurnSeq && c.tHitStunTimer <= 0)
	{
		bool bSiamTurnAttack = c.IsSqCat(_sqcat_attack, -1);
		int iTurnAnimSpeed = (int)c.Anim_GetSpeed(0);
		if (bSiamTurnAttack && (float)iTurnAnimSpeed < 0.75)
			c.Anim_SetSpeed(0.75f, 0);
		else if ((float)iTurnAnimSpeed < 1.0)
			c.Anim_SetSpeed(1.0f, 0);
	}
	if (c.iSuperArmorValue <= 0)
	{
		if (c.tTimeUntilArmorRestored <= 0)
		{
			c.bRetreatingToResetArmor = false;
			if (c.Health_GetPoints() > 0.0f && c.rDegToPlayerFacing < 15.0)
				c.Blend(sq_idx_SAM_Taunt_Pound, 0, 10, false);
		}
		else
		{
			c.bRetreatingToResetArmor = true;
			c.tTimeUntilArmorRestored = c.tSiamRetreatTime;
		}
	}
}




void char_script_Siam::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10a400e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam); parent::ExecuteFirstScriptTick(elapsed);


}





void char_script_Siam::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x10a40110
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);
	parent::ExecuteConditionalScripts(elapsed);
	if (c.Health_GetPoints() > 0.0f)
	{
		if (c.IsSqCat(_sqcat_low, -1))
			c.sDeath = sq_idx_SAM_Death_Kneeling;
		else if (c.IsCurSequence(sq_idx_GR_SAM_Knife_Finish))
			c.sDeath = sq_idx_SAM_Death_KnifeFinisher;
		else if (c.IsCurSequence(sq_idx_GR_SAM_Pipe_Finish))
			c.sDeath = sq_idx_SAM_Death_PipeFinisher;
		else if (c.IsCurSequence(sq_idx_GR_SAM_Axe_Finish))
			c.sDeath = sq_idx_SAM_Death_AxeFinisher;
		else
			c.sDeath = sq_idx_SAM_Death;
	}
	else
	{
		c.RemoveBoundFromWorld(c.m_leftArmBoundHandle);
		c.RemoveBoundFromWorld(c.m_rightArmBoundHandle);
		c.iTimePassedSinceDeath++;
		if (c.iTimePassedSinceDeath > 15)
			c.Phys_ScaleMyGravity(0.0f);
	}
}








void char_script_Siam::UpdateSiamFacing() // STUB: SHH 0x10a40260
{



	// statement


	// statement



	// statement


	// statement

	// statement


	// statement
	// statement
	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement













	// statement




	// statement









	// statement

	// statement

	// statement

	// statement
	// statement
	// statement
	// statement

	// statement

	// statement
	// statement
	// statement
	// statement

	// statement
	// statement

	// statement

	// statement

	// statement
	// statement
	// statement
	// statement

	// statement

	// statement
	// statement
	// statement
	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	// statement



	// statement


	// statement

	// statement

	// statement

	// statement

	// statement

	// statement


	// statement

	// statement

	// statement

	// statement







	// statement


	// statement


	// statement



	// statement


	// statement

	// statement


	// statement

	// statement



	// statement
	// statement

	// statement


	// statement
	// statement




	// statement
	// statement
	// statement

}








void char_script_Siam::PlayerSiamFacingUpdate() // STUB: SHH 0x10a40cb0
{



	// statement
	// statement






	// statement



	// statement



	// statement

	// statement

	// statement
	// statement

	// statement


	// statement


	// statement

	// statement

	// statement
	// statement


	// statement
	// statement
	// statement

	// statement





	// statement

	// statement

	// statement
	// statement

	// statement
	// statement
	// statement

	// statement
	// statement





	// statement

	// statement
	// statement

	// statement

	// statement


	// statement
	// statement




	// statement


	// statement
	// statement
}


// Header-owned and compiler-generated in this object:
// FUNCTION: SHH 0x10a42350 ?Init@?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42370 ?Enter@?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a423a0 ?Exit@?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a423c0 ?SetAnim@?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42400 ?ScoreControl@?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAE_NXZ
// FUNCTION: SHH 0x10a42420 ?ExecuteNavigation@?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a424a0 ?ExecuteMoves@?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a424c0 ?DuringCommitted@?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a424e0 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Siam@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a42510 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Siam@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10a42590 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Siam@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a425c0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Siam@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x10a425e0 ?Init@?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42600 ?Enter@?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42640 ?Exit@?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42680 ?SetAnim@?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAEXXZ
// STUB: SHH 0x10a426e0 ?ScoreControl@?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAE_NXZ
// FUNCTION: SHH 0x10a42a20 ?ExecuteNavigation@?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a42cd0 ?ExecuteMoves@?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a42cf0 ?DuringCommitted@?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a42d10 ?Init@?$TScriptState_interaction@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42d30 ?Enter@?$TScriptState_interaction@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42da0 ?Exit@?$TScriptState_interaction@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42e00 ?SetAnim@?$TScriptState_interaction@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42e20 ?ScoreControl@?$TScriptState_interaction@Uchar_script_Siam@@@@UAE_NXZ
// FUNCTION: SHH 0x10a42e40 ?ExecuteNavigation@?$TScriptState_interaction@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a42ec0 ?ExecuteMoves@?$TScriptState_interaction@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a42ee0 ?DuringCommitted@?$TScriptState_interaction@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a42f60 ?Init@?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42f80 ?Enter@?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42fc0 ?Exit@?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42ff0 ?SetAnim@?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a43030 ?ScoreControl@?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAE_NXZ
// FUNCTION: SHH 0x10a431b0 ?ExecuteNavigation@?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a431f0 ?ExecuteMoves@?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a43210 ?DuringCommitted@?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a43250 ?Init@?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a43270 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a432a0 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a432d0 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a43300 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAE_NXZ
// FUNCTION: SHH 0x10a43380 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a433a0 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a433d0 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a43400 ??_E?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a43440 ??_G?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a43480 ??_G?$TScriptState_interaction@Uchar_script_Siam@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a434c0 ??_E?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a43500 ??_E?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a43540 ??_G?$TScriptStateImpl@Uchar_script_Siam@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x10a43b30 ??_Echar_script_Siam@@UAEPAXI@Z
