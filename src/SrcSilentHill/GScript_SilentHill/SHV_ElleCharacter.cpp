// flags: /D GCORE_IMPORT
#include "SHV_ElleCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "SHV_BaseState_Interaction.h"
#include "SHV_HumanState_Death.h"
#include "SHV_ElleState_Idle.h"
#include "SHV_ElleState_Nav.h"
#include "AutoGenCharSeq.h"
#include "../../SrcCore/GCore/AIBrain.h"
#include "../GGame_SilentHill/SHV_AIEnumValues.h"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "GO.h"
#include "../../SrcCore/GCore/GObjects/IObject.h"
// FUNCTION: SHH 0x1090eda0 ?Init@?$TScriptState_interaction@Uchar_script_Elle@@@@UAEXXZ
template void TScriptState_interaction<char_script_Elle>::Init();
// FUNCTION: SHH 0x1090edc0 ?Enter@?$TScriptState_interaction@Uchar_script_Elle@@@@UAEXXZ
template void TScriptState_interaction<char_script_Elle>::Enter();
// FUNCTION: SHH 0x1090ee30 ?Exit@?$TScriptState_interaction@Uchar_script_Elle@@@@UAEXXZ
template void TScriptState_interaction<char_script_Elle>::Exit();
// FUNCTION: SHH 0x1090ee90 ?SetAnim@?$TScriptState_interaction@Uchar_script_Elle@@@@UAEXXZ
template void TScriptState_interaction<char_script_Elle>::SetAnim();
// FUNCTION: SHH 0x1090eeb0 ?ScoreControl@?$TScriptState_interaction@Uchar_script_Elle@@@@UAE_NXZ
template bool TScriptState_interaction<char_script_Elle>::ScoreControl();
// FUNCTION: SHH 0x1090eed0 ?ExecuteNavigation@?$TScriptState_interaction@Uchar_script_Elle@@@@UAEXM@Z
template void TScriptState_interaction<char_script_Elle>::ExecuteNavigation(float);
// FUNCTION: SHH 0x1090ef50 ?ExecuteMoves@?$TScriptState_interaction@Uchar_script_Elle@@@@UAEXM@Z
template void TScriptState_interaction<char_script_Elle>::ExecuteMoves(float);
// FUNCTION: SHH 0x1090ef70 ?DuringCommitted@?$TScriptState_interaction@Uchar_script_Elle@@@@UAEXM@Z
template void TScriptState_interaction<char_script_Elle>::DuringCommitted(float);
// FUNCTION: SHH 0x10911a00 ?Init@?$TScriptState_death@Uchar_script_Elle@@@@UAEXXZ
template void TScriptState_death<char_script_Elle>::Init();
// FUNCTION: SHH 0x10911a20 ?Enter@?$TScriptState_death@Uchar_script_Elle@@@@UAEXXZ
template void TScriptState_death<char_script_Elle>::Enter();
// FUNCTION: SHH 0x10911a70 ?Exit@?$TScriptState_death@Uchar_script_Elle@@@@UAEXXZ
template void TScriptState_death<char_script_Elle>::Exit();
// FUNCTION: SHH 0x10911aa0 ?SetAnim@?$TScriptState_death@Uchar_script_Elle@@@@UAEXXZ
template void TScriptState_death<char_script_Elle>::SetAnim();
// FUNCTION: SHH 0x10911ad0 ?ScoreControl@?$TScriptState_death@Uchar_script_Elle@@@@UAE_NXZ
template bool TScriptState_death<char_script_Elle>::ScoreControl();
// FUNCTION: SHH 0x10911b30 ?ExecuteNavigation@?$TScriptState_death@Uchar_script_Elle@@@@UAEXM@Z
template void TScriptState_death<char_script_Elle>::ExecuteNavigation(float);
// FUNCTION: SHH 0x10911b50 ?ExecuteMoves@?$TScriptState_death@Uchar_script_Elle@@@@UAEXM@Z
template void TScriptState_death<char_script_Elle>::ExecuteMoves(float);
// FUNCTION: SHH 0x10911b80 ?DuringCommitted@?$TScriptState_death@Uchar_script_Elle@@@@UAEXM@Z
template void TScriptState_death<char_script_Elle>::DuringCommitted(float);
#include "../../Slayer/Standard/StdDynArray.hpp"

// FUNCTION: SHH 0x10911cf0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Elle@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Elle>::Construct();
static scripting::TScriptCharacterDefImpl<char_script_Elle> tmp_cs_Elle_("Elle");
bool char_script_Elle::m_unDeadStripped;

SCRIPT_CHARACTER_CLASS_INFO(char_script_Elle) // FUNCTION: SHH 0x1090d2e0 // FUNCTION: SHH 0x1090d360
	m_classInfo->m_reactionTable.Add("r_projectile");
	m_classInfo->m_bodyTable = "b_HumanFemale";
	m_classInfo->m_soundTable = "s_HumanFemale";
	m_classInfo->m_charType2 = "Elle";
	m_classInfo->m_categories.Add("HumanFemale");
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
	FacialAnimation_Setup("elle_meshanim_eyeballs", "elle_meshanim_eyebrows", "elle_meshanim_eyes", "elle_meshanim_mouth", "elle_MeshAnim_Head");
	FacialAnimation_SetupHeadTracking("bind_spine2", "bind_head", "", "");
}


















void char_script_Elle::AddStates() // FUNCTION: SHH 0x1090d4e0
{

	SCRIPT_CHARACTER_CONTEXT(char_script_Elle); TScriptState_interaction<char_script_Elle>* new_state_interaction = new TScriptState_interaction<char_script_Elle>(this); AddState(new_state_interaction);
	TScriptState_elle_idle<char_script_Elle>* new_state_elle_idle = new TScriptState_elle_idle<char_script_Elle>(this); AddState(new_state_elle_idle);
	TScriptState_elle_navigation<char_script_Elle>* new_state_elle_navigation = new TScriptState_elle_navigation<char_script_Elle>(this); AddState(new_state_elle_navigation);
	TScriptState_death<char_script_Elle>* new_state_death = new TScriptState_death<char_script_Elle>(this); AddState(new_state_death);

}
void char_script_Elle::InitCollision() // FUNCTION: SHH 0x1090d740
{
	parent::InitCollision(); SCRIPT_CHARACTER_CONTEXT(char_script_Elle);
	m_capsule_Dbind_hips = DefineCollisionCapsule("Dbind_hips", 0x8000);


	m_capsule_Dbind_leftupleg = DefineCollisionCapsule("Dbind_leftupleg", 0x100000);
	m_capsule_Dbind_leftleg = DefineCollisionCapsule("Dbind_leftleg", 0x200000);


	m_capsule_Dbind_rightupleg = DefineCollisionCapsule("Dbind_rightupleg", 0x10000);
	m_capsule_Dbind_rightleg = DefineCollisionCapsule("Dbind_rightleg", 0x20000);


	m_capsule_Dbind_spine2 = DefineCollisionCapsule("Dbind_spine2", 0x1000);



	m_capsule_Dbind_leftarm = DefineCollisionCapsule("Dbind_leftarm", 0x20000000);
	m_capsule_Dbind_leftforearm = DefineCollisionCapsule("Dbind_leftforearm", 0x10000000);


	m_capsule_Dbind_rightarm = DefineCollisionCapsule("Dbind_rightarm", 0x2000000);
	m_capsule_Dbind_rightforearm = DefineCollisionCapsule("Dbind_rightforearm", 0x1000000);


	m_capsule_Dbind_head = DefineCollisionCapsule("Dbind_head", 0x80);

}


void char_script_Elle::PreCache() // FUNCTION: SHH 0x1090d890
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Elle); }





void char_script_Elle::InitScript() // FUNCTION: SHH 0x1090d8b0
{
	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_Elle);
	c.Health_InitialSetup(125.0f, 125.0f);
	c.Health_SetCritical(10.0f);
	c.iCurrentWatch = 5;
	if (c.IsMap("m06_SGTown3b") || c.IsMap("ellefollowtest"))
	{
		c.sIdle = sq_idx_Elle_Scared_Idle;
		c.sIdle_Look = sq_idx_Elle_Scared_Look;
		c.sIdleFidget1 = sq_idx_Elle_Scared_Fidget1;
		c.sIdleFidget2 = sq_idx_Elle_Scared_Fidget2;
	}
	else
	{
		c.sIdle = sq_idx_Female_Idle;
		c.sIdle_Look = sq_idx_Female_Look;
	}
	c.sOmni_NavF = sq_idx_Female_Omni_NavF;
	c.sOmni_NavB = sq_idx_Female_Omni_NavB;
	c.sTurnL = sq_idx_Female_TurnL;
	c.sTurnR = sq_idx_Female_TurnR;
	c.sIdle_Hurt = sq_idx_Female_Idle;
	c.sIdle_Look_Hurt = sq_idx_Female_Look;
	c.sOmni_NavF_Hurt = sq_idx_Female_Omni_NavF;
	c.sOmni_NavB_Hurt = sq_idx_Female_Omni_NavB;
	c.sTurnL_Hurt = sq_idx_Female_TurnL;
	c.sTurnR_Hurt = sq_idx_Female_TurnR;
	c.sStun = sq_idx_Female_Idle;
	c.sDeath = sq_idx_Female_Death;
























}



void char_script_Elle::InitInLevel() // FUNCTION: SHH 0x1090da60
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Elle); }





void char_script_Elle::StartFX() // FUNCTION: SHH 0x1090da80
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Elle); }




void char_script_Elle::StopFX() // FUNCTION: SHH 0x1090daa0
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Elle); }





void char_script_Elle::TickScript(float elapsed) // FUNCTION: SHH 0x1090dac0
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Elle); }





bool char_script_Elle::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x1090daf0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Elle); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }



void char_script_Elle::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x1090db40
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Elle); parent::ExecuteCommonMoves(elapsed);
}






bool char_script_Elle::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x1090db70
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Elle);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }




}
void char_script_Elle::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x1090dba0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Elle);
	static TVector vMoveDir;
	static float rSlowDownOnHint = 0.0f;
	static float rFollowAlexSpeed = 0.0f;
	float turnMag = 0.0f;
	switch (action)
	{
	case ACTIONTYPE_INVALID:
		switch (event)
		{
		default:
			break;
		}
		break;
	case ACTIONTYPE_Idle:
		switch (event)
		{
		break;
		case SE_ActionStart:
			iTurnTimer = 0;
			break;
		case SE_ActionTick:
			if (Brain.Get_MovementDir().IsNonZero())
			{
				if (Brain.Get_DistanceToDest() < 120.0)
					c.AI_PressMovementWorld(Brain.Get_MovementDir(), 1.0f, false);
				else
					c.AI_PressMovementWorld(Brain.Get_MovementDir(), 0.6f, false);
				return;
			}
			{
				const int iPlayerID = TGO::GetPlayer()->GetID();
				TVector vPlayerDir;
				c.AI_GetFacingToObjectByID(iPlayerID, vPlayerDir);
				float fAngle = c.AI_GetAngleToFacing(vPlayerDir);
				if (MAbs(fAngle) > 20.0)
				{
					c.AI_PressRightStickWorld(vPlayerDir, 1.0f, false);
					iTurnTimer++;
				}
				else if (iTurnTimer > 0)
				{
					if (MAbs(fAngle) > 5.0)
					{
						c.AI_PressRightStickWorld(vPlayerDir, 1.0f, false);
						iTurnTimer++;
					}
					else
						iTurnTimer = 0;
				}
				else
					c.Rotate_FacePlayer(25.0f, 0, 0.0f);
			}
			break;
		}
		break;
	case ACTIONTYPE_ObeyMoveOrder:
		switch (event)
		{
		break;
		case SE_ActionTick:
			if (Brain.Get_DistanceToDest() < 120.0)
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), 1.0f, false);
			else
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), 0.6f, false);
			break;
		}
		break;
	case ACTIONTYPE_Follow:
		switch (event)
		{
		break;
		case SE_ActionStart:
			rFollowAlexSpeed = (float)Brain.Get_MoveUrgency();
			break;
		case SE_ActionTick:
			if (Brain.Get_DistanceToDest() < 120.0)
			{
				rFollowAlexSpeed -= 0.05f;
				if (rFollowAlexSpeed < 0.7f)
					rFollowAlexSpeed = 0.7f;
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), rFollowAlexSpeed, false);
			}
			else
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), 1.0f, false);
			{
				const int iPlayerID = TGO::GetPlayer()->GetID();
				TVector vPlayerDir;
				c.AI_GetFacingToObjectByID(iPlayerID, vPlayerDir);
				float fAngle = c.AI_GetAngleToFacing(vPlayerDir);
				if (MAbs(fAngle) > 15.0)
					c.AI_PressRightStickWorld(vPlayerDir, 0.25f, false);
			}
			break;
		}
		break;
	case ACTIONTYPE_GotoCharacterGoto:
		switch (event)
		{
		break;
		case SE_ActionStart:
			rSlowDownOnHint = 0.0f;
			Brain.Set_MovementRigidity(10.0f);
			c.eAINavMode = SCRIPTNAV_Normal;
			break;
		case SE_ActionTick:
		{
			if (c.IMS_CheckDisengage())
				return;
			float fMagnitude = UrgencyToMagnitude(Brain.Get_MoveUrgency());
			if (fMagnitude == 0.0)
				return;
			bool bFaceAlex = false;
			const float fSlowdownDistanceThresholdSq = 20736.0f;
			if (c.AI_ElleIsFollowingAlex() && c.AI_ElleGetDistanceToAlexSq() < fSlowdownDistanceThresholdSq)
			{
				fMagnitude -= 0.05f;
				if (fMagnitude < 0.7f)
					fMagnitude = 0.7f;
				bFaceAlex = true;
				rSlowDownOnHint = fMagnitude;
				vMoveDir = Brain.Get_MovementDir();
			}
			else if (c.AI_ElleIsFollowingAlex() && c.AI_ElleGetDistanceToAlexSq() > fSlowdownDistanceThresholdSq)
			{
				fMagnitude += 0.05f;
				if (fMagnitude > 1.0)
					fMagnitude = 1.0f;
				rSlowDownOnHint = fMagnitude;
				vMoveDir = Brain.Get_MovementDir();
			}
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), fMagnitude, true);
			if (bFaceAlex)
			{
				TVector vFacingToAlex;
				c.AI_GetFacingToObjectByID(c.GetPlayerID(), vFacingToAlex);
				c.Rotate_TowardsFacing(vFacingToAlex, 200.0f, false, false);
			}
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
			Brain.Set_MovementRigidity(10.0f);
			c.eAINavMode = SCRIPTNAV_Normal;
			break;
		case SE_ActionTick:
			if (rSlowDownOnHint > 0.0)
			{
				c.AI_PressMovementWorld(vMoveDir, rSlowDownOnHint, true);
				rSlowDownOnHint -= 0.75;
				if (rSlowDownOnHint < 0.0)
					rSlowDownOnHint = 0.0f;
			}
			else
			{
				TVector facingDir;
				float turnAngleDeg;
				if (c.AI_GetFacingDirWorld(facingDir, &turnAngleDeg) && MAbs(turnAngleDeg) > 10.0)
					c.Rotate_TowardsFacing(facingDir, 200.0f, false, false);
				else if (c.AI_HintTasksComplete())
					c.AI_NotifyActionComplete();
			}
			break;
		}
		break;
	case ACTIONTYPE_UseFleeToRegion:
		switch (event)
		{
		break;
		case SE_ActionStart:
			c.Blend(sq_idx_Female_Cine_Cower_In, 0, 10, false);
			break;
		case SE_ActionEnd:
			c.Blend(sq_idx_Female_Cine_Cower_Out, 0, 10, false);
			break;
		}
		break;
	default:
		parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted);
		break;
	}
}
bool char_script_Elle::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x1090e660
{ SCRIPT_CHARACTER_CONTEXT(char_script_Elle);
	return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}



void char_script_Elle::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x1090e690
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Elle);
	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
void char_script_Elle::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x1090e6e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Elle);
	if (!bHandled)
		parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}








void char_script_Elle::TickStateManager(float elapsed) // FUNCTION: SHH 0x1090e730
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Elle);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);

	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);

	c.ExecuteConditionalScripts(elapsed);
}




void char_script_Elle::UpdateVariables(float elapsed) // FUNCTION: SHH 0x1090e7b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Elle); parent::UpdateVariables(elapsed);

}







void char_script_Elle::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x1090e7e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Elle); parent::ExecuteFirstScriptTick(elapsed);


}





void char_script_Elle::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x1090e810
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Elle);


	parent::ExecuteConditionalScripts(elapsed);





	if (c.Health_GetPoints() > 0.0f) { /* No character-specific script in this branch. */ }















}


// FUNCTION: SHH 0x1090eff0 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Elle@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Elle>::GetTypeInfo() const;
// FUNCTION: SHH 0x1090f020 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Elle@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
template bool scripting::TScriptStateImpl<char_script_Elle>::IsTypeOf(TTypeInfoPrim) const;
// FUNCTION: SHH 0x1090f0a0 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Elle@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Elle>::GetParentTypeInfo() const;
// FUNCTION: SHH 0x1090f0d0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Elle@@@scripting@@UAEPBDXZ
template const char* scripting::TScriptStateImpl<char_script_Elle>::GetTypeName();

// Compiler-generated in this object:
// FUNCTION: SHH 0x10911bb0 ??_G?$TScriptState_interaction@Uchar_script_Elle@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1090f0f0 ?Init@?$TScriptState_elle_idle@Uchar_script_Elle@@@@UAEXXZ
template void TScriptState_elle_idle<char_script_Elle>::Init();
// FUNCTION: SHH 0x1090f110 ?Enter@?$TScriptState_elle_idle@Uchar_script_Elle@@@@UAEXXZ
template void TScriptState_elle_idle<char_script_Elle>::Enter();
// FUNCTION: SHH 0x1090f150 ?Exit@?$TScriptState_elle_idle@Uchar_script_Elle@@@@UAEXXZ
template void TScriptState_elle_idle<char_script_Elle>::Exit();
// FUNCTION: SHH 0x1090f170 ?SetAnim@?$TScriptState_elle_idle@Uchar_script_Elle@@@@UAEXXZ
template void TScriptState_elle_idle<char_script_Elle>::SetAnim();
// FUNCTION: SHH 0x1090f1b0 ?ScoreControl@?$TScriptState_elle_idle@Uchar_script_Elle@@@@UAE_NXZ
template bool TScriptState_elle_idle<char_script_Elle>::ScoreControl();
// FUNCTION: SHH 0x109102c0 ?ExecuteMoves@?$TScriptState_elle_idle@Uchar_script_Elle@@@@UAEXM@Z
template void TScriptState_elle_idle<char_script_Elle>::ExecuteMoves(float);
// FUNCTION: SHH 0x109102e0 ?DuringCommitted@?$TScriptState_elle_idle@Uchar_script_Elle@@@@UAEXM@Z
template void TScriptState_elle_idle<char_script_Elle>::DuringCommitted(float);
// FUNCTION: SHH 0x10911bf0 ??_G?$TScriptState_elle_idle@Uchar_script_Elle@@@@UAEPAXI@Z
template TScriptState_elle_idle<char_script_Elle>::TScriptState_elle_idle(char_script_Elle*);
// FUNCTION: SHH 0x10910300 ?Init@?$TScriptState_elle_navigation@Uchar_script_Elle@@@@UAEXXZ
template void TScriptState_elle_navigation<char_script_Elle>::Init();
// FUNCTION: SHH 0x10910320 ?Enter@?$TScriptState_elle_navigation@Uchar_script_Elle@@@@UAEXXZ
template void TScriptState_elle_navigation<char_script_Elle>::Enter();
// FUNCTION: SHH 0x10910350 ?Exit@?$TScriptState_elle_navigation@Uchar_script_Elle@@@@UAEXXZ
template void TScriptState_elle_navigation<char_script_Elle>::Exit();
// FUNCTION: SHH 0x109103b0 ?SetAnim@?@Uchar_script_Elle@@@@UAEXXZ
template void TScriptState_elle_navigation<char_script_Elle>::SetAnim();
// FUNCTION: SHH 0x10910680 ?ScoreControl@?@Uchar_script_Elle@@@@UAE_NXZ
template bool TScriptState_elle_navigation<char_script_Elle>::ScoreControl();
// FUNCTION: SHH 0x109119c0 ?ExecuteMoves@?$TScriptState_elle_navigation@Uchar_script_Elle@@@@UAEXM@Z
template void TScriptState_elle_navigation<char_script_Elle>::ExecuteMoves(float);
// FUNCTION: SHH 0x109119e0 ?DuringCommitted@?$TScriptState_elle_navigation@Uchar_script_Elle@@@@UAEXM@Z
template void TScriptState_elle_navigation<char_script_Elle>::DuringCommitted(float);
// FUNCTION: SHH 0x10911c30 ??_G?$TScriptState_elle_navigation@Uchar_script_Elle@@@@UAEPAXI@Z
template TScriptState_elle_navigation<char_script_Elle>::TScriptState_elle_navigation(char_script_Elle*);
// FUNCTION: SHH 0x10911c70 ??_G?$TScriptState_death@Uchar_script_Elle@@@@UAEPAXI@Z
template TScriptState_death<char_script_Elle>::TScriptState_death(char_script_Elle*);
// FUNCTION: SHH 0x10911cb0 ??_E?$TScriptStateImpl@Uchar_script_Elle@@@scripting@@UAEPAXI@Z
template scripting::TScriptStateImpl<char_script_Elle>::TScriptStateImpl(char_script_Elle*, const char*, unsigned int, int);
template TScriptState_interaction<char_script_Elle>::TScriptState_interaction(char_script_Elle*);
inline void char_script_Elle::InitLocals() // FUNCTION: SHH 0x10911f50
{
	parent::InitLocals();
	sOmni_NavF = sq_idx_Female_Omni_NavF;
	sOmni_NavB = sq_idx_Female_Omni_NavB;
	sTurnL = sq_idx_Female_TurnL;
	sTurnR = sq_idx_Female_TurnR;
	iTurnTimer = 0;
}

// FUNCTION: SHH 0x10911fd0 ??_Echar_script_Elle@@UAEPAXI@Z
// FUNCTION: SHH 0x1090f1d0 ?ExecuteNavigation@?$TScriptState_elle_idle@Uchar_script_Elle@@@@UAEXM@Z
template void TScriptState_elle_idle<char_script_Elle>::ExecuteNavigation(float);
// FUNCTION: SHH 0x10910910 ?ExecuteNavigation@?$TScriptState_elle_navigation@Uchar_script_Elle@@@@UAEXM@Z
template void TScriptState_elle_navigation<char_script_Elle>::ExecuteNavigation(float);
