#include "StdDynArray.hpp"
#include "SHV_BaseCharacter.h"
#include "StdRTTI.h"
#include "SHV_SmogCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "SHV_NightmareState_Death.h"
#include "SHV_SmogState_Idle.h"
#include "SHV_SmogState_Nav.h"

// FUNCTION: SHH 0x109db930 ?Init@?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_nightmare_death<char_script_Smog>::Init();
// FUNCTION: SHH 0x109db950 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_nightmare_death<char_script_Smog>::Enter();
// FUNCTION: SHH 0x109db980 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_nightmare_death<char_script_Smog>::Exit();
// FUNCTION: SHH 0x109db9b0 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_nightmare_death<char_script_Smog>::SetAnim();
// FUNCTION: SHH 0x109db9e0 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAE_NXZ
template bool TScriptState_nightmare_death<char_script_Smog>::ScoreControl();
// FUNCTION: SHH 0x109dba60 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAEXM@Z
template void TScriptState_nightmare_death<char_script_Smog>::ExecuteNavigation(float);
// FUNCTION: SHH 0x109dba80 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAEXM@Z
template void TScriptState_nightmare_death<char_script_Smog>::ExecuteMoves(float);
// FUNCTION: SHH 0x109dbab0 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAEXM@Z
template void TScriptState_nightmare_death<char_script_Smog>::DuringCommitted(float);

#include "../../SrcCore/GCore/AIBrain.h"
namespace scripting { struct TScriptCharacter; }
static scripting::TScriptCharacterDefImpl<char_script_Smog> tmp_cs_Smog_("Smog"); bool char_script_Smog::m_unDeadStripped;
SCRIPT_CHARACTER_CLASS_INFO(char_script_Smog) // FUNCTION: SHH 0x109d8830 // FUNCTION: SHH 0x109d88b0
	m_classInfo->m_attackTable.Add("a_Smog");
	m_classInfo->m_reactionTable.Add("r_Smog");
	m_classInfo->m_bodyTable = "b_smog";
	m_classInfo->m_soundTable = "s_Smog";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Smog";
	m_classInfo->m_categories.Add("Smog");
	RegisterBoneGroup(14, "head");
	RegisterBoneGroup(5, "lHand");
	RegisterBoneGroup(6, "rHand");
	RegisterBoneGroup(3, "lArm");
	RegisterBoneGroup(4, "rArm");
	RegisterBoneGroup(1, "upperBody");
	RegisterBoneGroup(2, "lowerBody");
	RegisterBoneGroup(7, "fullBody");
	RegisterBoneGroup(23, "lumpsNBumps");
}












void char_script_Smog::AddStates() // FUNCTION: SHH 0x109d89e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog);
	TScriptState_smog_idle<char_script_Smog>* new_state_smog_idle = new TScriptState_smog_idle<char_script_Smog>(this); AddState(new_state_smog_idle);
	TScriptState_smog_nav<char_script_Smog>* new_state_smog_nav = new TScriptState_smog_nav<char_script_Smog>(this); AddState(new_state_smog_nav);
	TScriptState_nightmare_death<char_script_Smog>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_Smog>(this); AddState(new_state_nightmare_death);
}




void char_script_Smog::InitCollision() // FUNCTION: SHH 0x109d8bb0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog);
	m_capsule_Dbind_leftUpLeg = DefineCollisionCapsule("Dbind_leftUpLeg", 0x700020);
	m_capsule_Dbind_leftLeg = DefineCollisionCapsule("Dbind_leftLeg", 0x700020);
	m_capsule_Dbind_rightUpLeg = DefineCollisionCapsule("Dbind_rightUpLeg", 0x70020);
	m_capsule_Dbind_rightLeg = DefineCollisionCapsule("Dbind_rightLeg", 0x70020);
	m_capsule_Dbind_spine = DefineCollisionCapsule("Dbind_spine", 0x8010);

	m_capsule_Dbind_leftLRib1 = DefineCollisionCapsule("Dbind_leftLRib1", 0x10000010);
	m_capsule_Dbind_leftMRib1 = DefineCollisionCapsule("Dbind_leftMRib1", 0x10000010);
	m_capsule_Dbind_leftForearm = DefineCollisionCapsule("Dbind_leftForearm", 0x20000040);
	m_capsule_Dbind_LLungPivot = DefineCollisionCapsule("Dbind_LLungPivot", 0x1000);
	m_capsule_Dbind_LLung = DefineCollisionCapsule("Dbind_LLung", 0x1000);

	m_capsule_Dbind_rightLRib1 = DefineCollisionCapsule("Dbind_rightLRib1", 0x1000010);
	m_capsule_Dbind_rightMRib1 = DefineCollisionCapsule("Dbind_rightMRib1", 0x1000010);
	m_capsule_Dbind_rightForearm = DefineCollisionCapsule("Dbind_rightForearm", 0x2000040);
	m_capsule_Dbind_RLungPivot = DefineCollisionCapsule("Dbind_RLungPivot", 0x1000);
	m_capsule_Dbind_RLung = DefineCollisionCapsule("Dbind_RLung", 0x1000);
}




void char_script_Smog::PreCache() // FUNCTION: SHH 0x109d8d60
{
	parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Smog);
	c.FX_PreCache(TIDStringLiteral("IDS_FX_AMN_HF_ACID"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_SMOG_CLEAROUT"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_SMOG_CLOUD"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_SMOG_SPEW"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_SMOG_SUCK"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_SMOG_BELLOW"));
	c.SoundPreCache("smog");
	c.SoundPreCache("Smog_Vocal18");
}



void char_script_Smog::InitScript() // FUNCTION: SHH 0x109d8f40
{
	parent::InitScript(); SCRIPT_CHARACTER_CONTEXT(char_script_Smog);
	c.SoundCache("smog", -1);
	c.SoundCache("Smog_Vocal18", -1);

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

	c.baseGrowingBoundSet = c.GrowingBound_Create(c.CharacterBound_GetRadius() * 1.5, 0.0f, 5, 0.0f);
	c.RemoveCharacterBoundFromWorld();
	m_basicBoundHandle = c.CreateBoundToOffsetCharacterProxyBoundCapsule(true, 17.0f, TVector(0.0f, 17.0f, 0.0f), TVector(0.0f, 55.0f, 0.0f), TVector::ZERO);
	m_headBoundHandle = c.CreateBoundToBoneCharacterProxyBoundSphere(true, 20.0f, TIDStringLiteral("bind_spine2Front"), TVector(0.0f, 0.0f, 0.0f));
	c.AddBoundToWorld(m_basicBoundHandle);

	c.iCurrentWatch = 5;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, bLungsExposed, "bLungsExposed", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, tSmokeDeathShutoffTimer, "tSmokeDeathShutoffTimer", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, bSmokeBurstOn, "bSmokeBurstOn", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, tSmogSpewTimer, "tSmogSpewTimer", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, bSmokeSpewOn, "bSmokeSpewOn", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
}



void char_script_Smog::InitInLevel() // FUNCTION: SHH 0x109d94f0
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Smog); }





void char_script_Smog::StartFX() // FUNCTION: SHH 0x109d9510
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Smog); }




void char_script_Smog::StopFX() // FUNCTION: SHH 0x109d9530
{
	parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Smog);
	if (c.fxSmog_Suck && !c.bTest_DisableSmogEffects)
		c.FX_SendEvent(c.fxSmog_Suck, PEM_UNTRIGGER);
	if (c.fxSmog_Bellow && !c.bTest_DisableSmogEffects)
		c.FX_SendEvent(c.fxSmog_Bellow, PEM_UNTRIGGER);
	if (c.fxSmog_Cloud)
		c.FX_SendEvent(c.fxSmog_Cloud, PEM_UNTRIGGER);
	if (c.fxSmog_Spew)
		c.FX_SendEvent(c.fxSmog_Spew, PEM_UNTRIGGER);
}




void char_script_Smog::TickScript(float elapsed) // FUNCTION: SHH 0x109d95f0
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Smog); }





bool char_script_Smog::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x109d9620
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);
	if (moveCondition & 0x1000000) pass &= c.tImmuneToShotgunTime > 0;
	return pass;
}



void char_script_Smog::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x109d9690
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog); parent::ExecuteCommonMoves(elapsed);
	if (c.Target_IsSqCat(_sqcat_stunned, -1))
	{
		c.AI_Blend(c.gbCommand_WasOn(4, 5, 0, 2), sq_idx_Smog_RibAttack, 0, 10, false, 24);
		c.AI_Blend(c.gbCommand_WasOn(5, 5, 0, 2), sq_idx_Smog_Taunt_Vomit, 0, 10, false, 24);
	}
	else
	{
		if (!c.Target_IsSqCat(_sqcat_knockdown, -1) && !c.Target_IsSqCat(_sqcat_knockedfacedown, -1))
		{
			if (c.Target_DistanceWithin(135.0f, -1) && c.TargetInFOV(90.0f, 0, false, c.stalkTarget))
				c.tTargetIsCloseRange++;
			else
				c.tTargetIsCloseRange = 0;
		}
		else
			c.tTargetIsCloseRange = 0;

		if (c.tTargetIsCloseRange >= 150)
			c.AI_Blend(c.gbCommand_WasOn(5, 5, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f), sq_idx_Smog_RibAttack, 0, 10, false, 24);
		c.AI_Blend(c.gbCommand_WasOn(4, 5, 0, 2), sq_idx_Smog_SmokeBurst, 0, 10, false, 24);
		c.AI_Blend(c.gbCommand_WasOn(5, 5, 0, 2), sq_idx_Smog_BellowAttack_In, 0, 10, false, 24);
	}
}




bool char_script_Smog::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x109d9910
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }




}
void char_script_Smog::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x109d9940
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog);
	switch (action)
	{
	case ACTIONTYPE_INVALID:
		switch (event)
		{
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
			if (Brain.Get_MovementDir().IsNonZero())
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), c.UrgencyToMagnitude(Brain.Get_MoveUrgency()), false);
			else
				c.Action_UpdateFaceTarget(Brain);
			break;
		}
		break;
	case ACTIONTYPE_AttackMelee:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_MovementRigidity(10.0f);
			break;
		case SE_ActionTick:
			c.Action_UpdateFaceTarget(Brain);
			break;
		}
		break;
	case ACTIONTYPE_AttackMeleeWait:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_MovementRigidity(10.0f);
			break;
		case SE_ActionTick:
			c.Action_UpdateFaceTarget(Brain);
			break;
		}
		break;
	case ACTIONTYPE_FaceTarget:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_MovementRigidity(10.0f);
			break;
		case SE_ActionTick:
			c.Action_UpdateFaceTarget(Brain);
			break;
		}
		break;
	default:
		parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted);
		break;
	}
}




void char_script_Smog::Action_UpdateFaceTarget(TAIBrain& Brain) // FUNCTION: SHH 0x109d9b90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog);
	const bool bTargetIsFar = c.Target_DistanceBeyond(300.0f, -1);
	const bool bTargetIsNear = c.Target_DistanceWithin(100.0f, -1);
	const float rMoveUrgency = bTargetIsNear ? 0.4f : (!bTargetIsFar ? 0.7f : 1.0f);
	float rDeltaAngle = c.grFacingAngle(c.Target_Dir(c.stalkTarget)) - c.grFacingAngle(grCharFacingDir(0));
	if (!bTargetIsNear || MAbs(rDeltaAngle) > 22.5)
		c.AI_PressMovementWorld(c.Target_Dir(c.stalkTarget), rMoveUrgency, false);
}




bool char_script_Smog::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x109d9d00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog);
	if (ScriptName == TIDStringLiteral("IsSmog"))
	{
		if (c.GetCharacterClass(0) == 16)
			c.IMS_ScriptOverride(true);
		return true;
	}
	else
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}




void char_script_Smog::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x109d9df0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Smog); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }





















void char_script_Smog::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x109d9e40
{ SCRIPT_CHARACTER_CONTEXT(char_script_Smog); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }




void char_script_Smog::TickStateManager(float elapsed) // FUNCTION: SHH 0x109d9e90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);

	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);

	c.ExecuteConditionalScripts(elapsed);
}




void char_script_Smog::UpdateVariables(float elapsed) // FUNCTION: SHH 0x109d9f10
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog);
	parent::UpdateVariables(elapsed);
	if (c.tSmokeResidualTimer > 0)
		c.tSmokeResidualTimer--;
	if (c.CurSequence_IsCategory(_sqcat_stunned, -1) || (c.CurSequence_IsCategory(_sqcat_attack, -1) && c.tSmokeResidualTimer <= 0) || (!(c.Health_GetPoints() > 0.0f) && c.tSmokeDeathShutoffTimer <= 0))
		c.bSmokeBurstOn = false;
	else if (!c.bSmokeBurstOn)
		c.bSmokeBurstOn = true;
}




void char_script_Smog::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x109d9ff0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog); parent::ExecuteFirstScriptTick(elapsed);


}






void char_script_Smog::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x109da020
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog);
	parent::ExecuteConditionalScripts(elapsed);
	if (c.Health_GetPoints() > 0.0f)
	{
		if (c.CurSequence_IsCategory(66, -1))
			c.bLungsExposed = true;
		else if (c.bLungsExposed)
			c.bLungsExposed = false;

		if (c.bLungsExposed)
		{
			c.Coll_EnableDefensive(c.m_capsule_Dbind_LLungPivot, false);
			c.Coll_EnableDefensive(c.m_capsule_Dbind_RLungPivot, false);
			c.Coll_EnableDefensive(c.m_capsule_Dbind_LLung, true);
			c.Coll_EnableDefensive(c.m_capsule_Dbind_RLung, true);
			c.Stun_SetDamageMultiplier(0.25f);
		}
		else
		{
			c.Coll_EnableDefensive(c.m_capsule_Dbind_LLung, false);
			c.Coll_EnableDefensive(c.m_capsule_Dbind_RLung, false);
			c.Coll_EnableDefensive(c.m_capsule_Dbind_LLungPivot, true);
			c.Coll_EnableDefensive(c.m_capsule_Dbind_RLungPivot, true);
			c.Stun_SetDamageMultiplier(1.5f);
		}
	}
	else
	{
		if (c.tSmokeDeathShutoffTimer > 0)
			c.tSmokeDeathShutoffTimer--;
		else
			c.FX_SendEvent(c.fxSmog_Cloud, PEM_UNTRIGGER);
	}
	if (elapsed != 0.0)
		c.Effects_UpdateSmokeCloud();
	c.Anim_UpdateBlisters();
}





void char_script_Smog::Bounds_Update() // FUNCTION: SHH 0x109da1d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog); // NOTE: original declares c and never uses it





































}




void char_script_Smog::Anim_UpdateBlisters() // FUNCTION: SHH 0x109da1f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog);
	const bool bIsDead = !(c.Health_GetPoints() > 0.0f);
	const bool bNeedBlisterLayer = !c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_grab), -1);
	const bool bBlisterLayerOn = c.IsLayeredSequencePlaying(23, true, -1);
	if (bIsDead)
	{
		if (c.iDeathLayerLoops == -1)
			c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer_Death, 23, 10, 10, 0, 0.0f, false);
	}
	else if (bNeedBlisterLayer && !bBlisterLayerOn)
		c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer, 23, 10, 10, 0, 0.0f, false);
	else if (!bNeedBlisterLayer && bBlisterLayerOn)
		c.StopLayeredSequence(23, 10);
}







void char_script_Smog::Effects_UpdateSmokeCloud() // FUNCTION: SHH 0x109da300
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog);
	const bool bNeedSmokeSpew = c.bSmokeBurstOn;
	const bool bToggleSpew = (bNeedSmokeSpew && !c.bSmokeSpewOn) || (!bNeedSmokeSpew && c.bSmokeSpewOn);
	if (bToggleSpew)
	{
		c.bSmokeSpewOn = !c.bSmokeSpewOn;
		if (c.bSmokeSpewOn)
		{
			c.tSmogSpewTimer = 3;
			if (!c.bTest_DisableSmogEffects)
			{
				c.FX_SpawnTransient(c.fxSmog_Spew, TIDStringLiteral("IDS_FX_SMOG_SPEW"));
				c.FX_AttachBone(c.fxSmog_Spew, TIDStringLiteral("bind_jaw"), true, 0);
				c.FX_SendEvent(c.fxSmog_Spew, PEM_TRIGGER);
			}
		}
		else
		{
			c.tSmogSpewTimer = 0;
			c.FX_SendEvent(c.fxSmog_Spew, PEM_UNTRIGGER);
		}
	}

	const bool bNeedSmokeCloud = c.bSmokeSpewOn && c.tSmogSpewTimer == 0;
	const bool bToggleCloud = (bNeedSmokeCloud && !c.bSmokeCloudOn) || (!bNeedSmokeCloud && c.bSmokeCloudOn);
	if (bToggleCloud)
	{
		c.bSmokeCloudOn = !c.bSmokeCloudOn;
		if (c.bSmokeCloudOn)
		{
			if (!c.bTest_DisableSmogEffects)
			{
				c.FX_SpawnTransient(c.fxSmog_Cloud, TIDStringLiteral("IDS_FX_SMOG_CLOUD"));
				c.FX_AttachBone(c.fxSmog_Cloud, TIDStringLiteral("bind_jaw"), false, 0);
				c.FX_SendEvent(c.fxSmog_Cloud, PEM_TRIGGER);
			}
		}
		else
		{
			c.FX_SendEvent(c.fxSmog_Cloud, PEM_UNTRIGGER);
		}
	}

	if (c.tSmogSpewTimer > 0)
		c.tSmogSpewTimer--;
	else
		c.tSmogSpewTimer = 0;

	if (c.bSmokeCloudOn)
	{
		if (c.tSmokeDamageTimer > 0)
			c.tSmokeDamageTimer--;
		else
		{
			c.tSmokeDamageTimer = 10;
			c.Damage_AreaEffect(1.0f, 120.0f);
		}
	}
	else if (c.tSmokeDamageTimer.time != 0.0)
		c.tSmokeDamageTimer = 0;
}





bool char_script_Smog::Damage_AreaEffect(float rAmount, float rRadius) // FUNCTION: SHH 0x109da750
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog);
	bool bDamagedACharacter = false;
	if (c.bTest_DisableSmogAreaDamage)
		return bDamagedACharacter;

	TArray<scripting::TScriptCharacter*> dCharacters;
	dCharacters.SetAllocLength(100);
	c.List_GetNearCharacters(dCharacters, rRadius);

	for (int i = 0, Count = dCharacters.Length(); i < Count; ++i)
	{
		char_script_BaseCharacter* pChar = rtti_cast<char_script_BaseCharacter>(dCharacters[i]);
		if (!pChar->IsCharacterType(2, -1) || pChar->Health_GetPoints() <= 0.0f)
			continue;

		bDamagedACharacter = true;
		pChar->Damage(rAmount, 0);

		const bool bCharIsPlayer = pChar->GetID() == c.GetPlayerID();
		const bool bCharIsGod = bCharIsPlayer && c.Player_InGodMode();
		if (bCharIsGod)
			continue;
	}

	return bDamagedACharacter;
}


// FUNCTION: SHH 0x109db300 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Smog@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Smog>::GetTypeInfo() const;
// FUNCTION: SHH 0x109db330 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Smog@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
template bool scripting::TScriptStateImpl<char_script_Smog>::IsTypeOf(TTypeInfoPrim) const;
// FUNCTION: SHH 0x109db3b0 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Smog@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Smog>::GetParentTypeInfo() const;
// FUNCTION: SHH 0x109db3e0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Smog@@@scripting@@UAEPBDXZ
template const char* scripting::TScriptStateImpl<char_script_Smog>::GetTypeName();

// Compiler-generated in this object:
// FUNCTION: SHH 0x109db0e0 ?Init@?$TScriptState_smog_idle@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_smog_idle<char_script_Smog>::Init();
// FUNCTION: SHH 0x109db100 ?Enter@?$TScriptState_smog_idle@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_smog_idle<char_script_Smog>::Enter();
// FUNCTION: SHH 0x109db140 ?Exit@?$TScriptState_smog_idle@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_smog_idle<char_script_Smog>::Exit();
// FUNCTION: SHH 0x109db160 ?SetAnim@?$TScriptState_smog_idle@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_smog_idle<char_script_Smog>::SetAnim();
// FUNCTION: SHH 0x109db1c0 ?ScoreControl@?$TScriptState_smog_idle@Uchar_script_Smog@@@@UAE_NXZ
template bool TScriptState_smog_idle<char_script_Smog>::ScoreControl();
// FUNCTION: SHH 0x109db1e0 ?ExecuteNavigation@?$TScriptState_smog_idle@Uchar_script_Smog@@@@UAEXM@Z
template void TScriptState_smog_idle<char_script_Smog>::ExecuteNavigation(float);
// FUNCTION: SHH 0x109db2c0 ?ExecuteMoves@?$TScriptState_smog_idle@Uchar_script_Smog@@@@UAEXM@Z
template void TScriptState_smog_idle<char_script_Smog>::ExecuteMoves(float);
// FUNCTION: SHH 0x109db2e0 ?DuringCommitted@?$TScriptState_smog_idle@Uchar_script_Smog@@@@UAEXM@Z
template void TScriptState_smog_idle<char_script_Smog>::DuringCommitted(float);
// FUNCTION: SHH 0x109dbae0 ??_G?$TScriptState_smog_idle@Uchar_script_Smog@@@@UAEPAXI@Z
template TScriptState_smog_idle<char_script_Smog>::TScriptState_smog_idle(char_script_Smog*);
// FUNCTION: SHH 0x109db400 ?Init@?$TScriptState_smog_nav@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_smog_nav<char_script_Smog>::Init();
// FUNCTION: SHH 0x109db420 ?Enter@?$TScriptState_smog_nav@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_smog_nav<char_script_Smog>::Enter();
// FUNCTION: SHH 0x109db460 ?Exit@?$TScriptState_smog_nav@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_smog_nav<char_script_Smog>::Exit();
// FUNCTION: SHH 0x109db4a0 ?SetAnim@?$TScriptState_smog_nav@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_smog_nav<char_script_Smog>::SetAnim();
// FUNCTION: SHH 0x109db4e0 ?ScoreControl@?$TScriptState_smog_nav@Uchar_script_Smog@@@@UAE_NXZ
template bool TScriptState_smog_nav<char_script_Smog>::ScoreControl();
// FUNCTION: SHH 0x109db8b0 ?ExecuteNavigation@?$TScriptState_smog_nav@Uchar_script_Smog@@@@UAEXM@Z
template void TScriptState_smog_nav<char_script_Smog>::ExecuteNavigation(float);
// FUNCTION: SHH 0x109db8f0 ?ExecuteMoves@?$TScriptState_smog_nav@Uchar_script_Smog@@@@UAEXM@Z
template void TScriptState_smog_nav<char_script_Smog>::ExecuteMoves(float);
// FUNCTION: SHH 0x109db910 ?DuringCommitted@?$TScriptState_smog_nav@Uchar_script_Smog@@@@UAEXM@Z
template void TScriptState_smog_nav<char_script_Smog>::DuringCommitted(float);
// FUNCTION: SHH 0x109dbb20 ??_G?$TScriptState_smog_nav@Uchar_script_Smog@@@@UAEPAXI@Z
template TScriptState_smog_nav<char_script_Smog>::TScriptState_smog_nav(char_script_Smog*);
// FUNCTION: SHH 0x109dbb60 ??_G?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAEPAXI@Z
// FUNCTION: SHH 0x109dbba0 ??_G?$TScriptStateImpl@Uchar_script_Smog@@@scripting@@UAEPAXI@Z
template scripting::TScriptStateImpl<char_script_Smog>::TScriptStateImpl(char_script_Smog*, const char*, unsigned int, int);
// FUNCTION: SHH 0x109dc070 ??_E?$TArray@PAUTScriptCharacter@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x109dc840 ??_Gchar_script_Smog@@UAEPAXI@Z

struct TRTTI;

// FUNCTION: SHH 0x109dbbe0 ??0?$TArray@PAUTScriptCharacter@scripting@@@@QAE@XZ
// FUNCTION: SHH 0x109dbc60 ??1?$TArray@PAUTScriptCharacter@scripting@@@@UAE@XZ
// FUNCTION: SHH 0x109dbd50 ?OnHeapSwitch@?$TArray@PAUTScriptCharacter@scripting@@@@UAEXXZ
// FUNCTION: SHH 0x109dbd90 ?OnHeapReset@?$TArray@PAUTScriptCharacter@scripting@@@@UAEXXZ
// FUNCTION: SHH 0x109dbe50 ?SetAllocLength@?$TArray@PAUTScriptCharacter@scripting@@@@QAEXH@Z
// FUNCTION: SHH 0x109dc000 ??$rtti_cast@Uchar_script_BaseCharacter@@@@YAPAUchar_script_BaseCharacter@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x109dc0b0 ?At@?$TArray@PAUTScriptCharacter@scripting@@@@QAEAAPAUTScriptCharacter@scripting@@H@Z
// FUNCTION: SHH 0x109dc1a0 ?Erase@?$TArray@PAUTScriptCharacter@scripting@@@@QAEXPAPAUTScriptCharacter@scripting@@0@Z
// FUNCTION: SHH 0x109dc280 ?Allocate@?$TArray@PAUTScriptCharacter@scripting@@@@CAPAPAUTScriptCharacter@scripting@@H@Z

template TArray<scripting::TScriptCharacter*>::TArray();
template TArray<scripting::TScriptCharacter*>::~TArray();
template void TArray<scripting::TScriptCharacter*>::OnHeapSwitch();
template void TArray<scripting::TScriptCharacter*>::OnHeapReset();
template void TArray<scripting::TScriptCharacter*>::SetAllocLength(int);
template char_script_BaseCharacter* rtti_cast<char_script_BaseCharacter>(TRTTI*);
template scripting::TScriptCharacter*& TArray<scripting::TScriptCharacter*>::At(int);
template void TArray<scripting::TScriptCharacter*>::Erase(scripting::TScriptCharacter**, scripting::TScriptCharacter**);
template scripting::TScriptCharacter** TArray<scripting::TScriptCharacter*>::Allocate(int);

// FUNCTION: SHH 0x109dc2d0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Smog@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Smog>::Construct();
template TScriptState_nightmare_death<char_script_Smog>::TScriptState_nightmare_death(char_script_Smog*);
