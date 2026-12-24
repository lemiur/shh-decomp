#include "SHV_NightmareCharacter.h"
#include "SHV_AlexCharacter.h"
#include "SHV_NightmareState_Idle.h"
#include "SHV_NightmareState_Nav.h"
#include "SHV_NightmareState_Stalk.h"
#include "SHV_NightmareState_Death.h"
#include "StdDynArray.hpp"
#include "../../Slayer/Standard/StdColor.h"
#include "AIBrain.h"
#include "../GGame_SilentHill/SHV_AIEnumValues.h"
#include "../../Slayer/Standard/StdMathTrig.h"
static scripting::TScriptCharacterDefImpl<char_script_Nightmare> tmp_cs_Nightmare_("Nightmare"); bool char_script_Nightmare::m_unDeadStripped; SCRIPT_CHARACTER_CLASS_INFO(char_script_Nightmare) // FUNCTION: SHH 0x10bc3850 // FUNCTION: SHH 0x10bc38d0

	m_classInfo->m_attackTable.Add("a_Human");
	m_classInfo->m_reactionTable.Add("r_Human");
	m_classInfo->m_reactionTable.Add("r_projectile");





	m_classInfo->m_categories.Add("Nightmare");
}
void char_script_Nightmare::AddStates() // FUNCTION: SHH 0x10bc3960
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nightmare);
	parent::AddStates();

	TScriptState_nightmare_idle<char_script_Nightmare>* new_state_nightmare_idle = new TScriptState_nightmare_idle<char_script_Nightmare>(this); AddState(new_state_nightmare_idle);
	TScriptState_nightmare_navigation<char_script_Nightmare>* new_state_nightmare_navigation = new TScriptState_nightmare_navigation<char_script_Nightmare>(this); AddState(new_state_nightmare_navigation);
	TScriptState_nightmare_stalk<char_script_Nightmare>* new_state_nightmare_stalk = new TScriptState_nightmare_stalk<char_script_Nightmare>(this); AddState(new_state_nightmare_stalk);
	TScriptState_nightmare_death<char_script_Nightmare>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_Nightmare>(this); AddState(new_state_nightmare_death);

}
void char_script_Nightmare::PreCache() // FUNCTION: SHH 0x10bc3bd0
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Nightmare); }
// Adds the walk/run blend ratios, the stick input and the smoothed navigation input to the debug watch list.
void char_script_Nightmare::InitScript() // FUNCTION: SHH 0x10bc3bf0
{
	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_Nightmare);
	c.iCurrentWatch = 2;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator)
	{
		TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList);
		c.bLastWatchWasSeparator = true;
	}
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, IntendedBlendRatio, "IntendedBlendRatio", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, ActualBlendRatio, "ActualBlendRatio", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator)
	{
		TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList);
		c.bLastWatchWasSeparator = true;
	}
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, replicatedControls.ctrlX, "replicatedControls.ctrlX", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, replicatedControls.ctrlZ, "replicatedControls.ctrlZ", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator)
	{
		TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList);
		c.bLastWatchWasSeparator = true;
	}
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rRawNavX, "rRawNavX", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rRawNavZ, "rRawNavZ", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator)
	{
		TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList);
		c.bLastWatchWasSeparator = true;
	}
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rCurNavX, "rCurNavX", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rCurNavZ, "rCurNavZ", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator)
	{
		TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList);
		c.bLastWatchWasSeparator = true;
	}
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rLastNavX, "rLastNavX", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rLastNavZ, "rLastNavZ", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
}
void char_script_Nightmare::InitInLevel() // FUNCTION: SHH 0x10bc4300
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Nightmare); }
// Adds nothing to the base class, which has no effects to start.
void char_script_Nightmare::StartFX() // FUNCTION: SHH 0x10bc4320
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Nightmare); }
// Adds nothing to the base class, which has no effects to stop.
void char_script_Nightmare::StopFX() // FUNCTION: SHH 0x10bc4340
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Nightmare); }
// Adds nothing to the base class's tick.
void char_script_Nightmare::TickScript(float elapsed) // FUNCTION: SHH 0x10bc4360
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Nightmare); }
// Tests the conditions of a move. Adds condition 1, critically low health, to those of the base class.
bool char_script_Nightmare::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10bc4390
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nightmare);
	bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);
	if (moveCondition & 1)
		pass &= Health_Critical();
	return pass;
}
void char_script_Nightmare::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10bc4400
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nightmare);
	int iTrash1;
	int iTrash2 = 0;
	float rTrash = 0.0f;
	if (!c.SlotIsTweening(0))
		c.ProcessUse(c.gbCommand_WasOn(0x22, 10, 0, 2) || c.giCommand_On(0x22, 0) > 0, iTrash1, iTrash2, rTrash, false, 500.0f, false);
}
bool char_script_Nightmare::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10bc44a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nightmare);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }
}
void char_script_Nightmare::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x10bc44d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nightmare);
	float turnMag = 0.0f;
	float urgency;
	TVector facingDir;
	float turnAngleDeg;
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
	case ACTIONTYPE_GotoObject:
		switch (event)
		{
		break;
		case SE_ActionTick:
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), false);
			break;
		}
		break;
	case ACTIONTYPE_DestroyBreakables:
		switch (event)
		{
		break;
		case SE_ActionTick:
		{
			int enemyID = Brain.Get_TargetObject();
		}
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
			Brain.Set_IgnoreQuadrantToAttack(true);
			break;
		case SE_ActionTick:
			c.PressButton(7);
			switch (Brain.Get_StalkMode())
			{
			case STALK_Left:
				c.AI_PressMovementLocal(TVector(-1.0f, 0.0f, 0.0f), 1.0f, false);
				break;
			case STALK_Right:
				c.AI_PressMovementLocal(TVector(1.0f, 0.0f, 0.0f), 1.0f, false);
				break;
			case STALK_Approach:
				c.AI_PressMovementLocal(TVector(0.0f, 0.0f, 1.0f), 1.0f, false);
				break;
			case STALK_Retreat:
				c.AI_PressMovementLocal(TVector(0.0f, 0.0f, -1.0f), 1.0f, false);
				break;
			}
			break;
		}
		break;
	case ACTIONTYPE_AttackMelee:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_IgnoreQuadrantToAttack(true);
			break;
		case SE_ActionTick:
			c.Stalk_UpdateAIInput(Brain);
			break;
		}
		break;
	case ACTIONTYPE_RushEnemy:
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
			if (!c.Stalk_UpdateAIInput(Brain))
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), false);
			break;
		}
		break;
	case ACTIONTYPE_Idle:
		switch (event)
		{
		default:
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
			urgency = c.UrgencyToMagnitude(Brain.Get_MoveUrgency());
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), urgency, !c.AI_IsSuppressed(0.0f));
			break;
		}
		break;
	case ACTIONTYPE_UseCharacterGoto:
		switch (event)
		{
		break;
		break;
		case SE_ActionTick:
			if (c.AI_GetFacingDirWorld(facingDir, &turnAngleDeg) && MAbs(turnAngleDeg) > 10.0)
			{
				c.Rotate_TowardsFacing(facingDir, 200.0f, false, false);
				turnMag = (float)(MAbs(turnAngleDeg) / 90.0);
				if (turnAngleDeg > 0.0)
					c.AI_PressMovementLocal(TVector(1.0f, 0.0f, 0.0f), MathMax(turnMag, 0.2f), false);
				else
					c.AI_PressMovementLocal(TVector(-1.0f, 0.0f, 0.0f), MathMax(turnMag, 0.2f), false);
			}
			else if (c.AI_HintTasksComplete())
				c.AI_NotifyActionComplete();
			break;
		}
		break;
	case ACTIONTYPE_UseContainmentRegion:
		switch (event)
		{
		break;
		break;
		case SE_ActionTick:
			if (c.AI_GetFacingDirWorld(facingDir, &turnAngleDeg) && MAbs(turnAngleDeg) > 10.0)
			{
				c.Rotate_TowardsFacing(facingDir, 200.0f, false, false);
				turnMag = (float)(MAbs(turnAngleDeg) / 90.0);
				if (turnAngleDeg > 0.0)
					c.AI_PressMovementLocal(TVector(1.0f, 0.0f, 0.0f), MathMax(turnMag, 0.2f), false);
				else
					c.AI_PressMovementLocal(TVector(-1.0f, 0.0f, 0.0f), MathMax(turnMag, 0.2f), false);
			}
			else if (c.AI_HintTasksComplete())
				c.AI_NotifyActionComplete();
			break;
		}
		break;
	case ACTIONTYPE_UsePatrolNode:
		switch (event)
		{
		break;
		break;
		case SE_ActionTick:
			if (c.AI_GetFacingDirWorld(facingDir, &turnAngleDeg) && MAbs(turnAngleDeg) > 10.0)
			{
				c.Rotate_TowardsFacing(facingDir, 200.0f, false, false);
				turnMag = (float)(MAbs(turnAngleDeg) / 90.0);
				if (turnAngleDeg > 0.0)
					c.AI_PressMovementLocal(TVector(1.0f, 0.0f, 0.0f), MathMax(turnMag, 0.2f), false);
				else
					c.AI_PressMovementLocal(TVector(-1.0f, 0.0f, 0.0f), MathMax(turnMag, 0.2f), false);
			}
			else if (c.AI_HintTasksComplete())
				c.AI_NotifyActionComplete();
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
			c.bIsUsingGoto = true;
			break;
		case SE_ActionTick:
			if (c.IMS_CheckDisengage())
				return;
			urgency = UrgencyToMagnitude(Brain.Get_MoveUrgency());
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), urgency, !c.AI_IsSuppressed(0.0f));
			break;
		case SE_ActionEnd:
			c.eAINavMode = SCRIPTNAV_Normal;
			c.bIsUsingGoto = false;
			break;
		}
		break;
	case ACTIONTYPE_GotoContainmentRegion:
		switch (event)
		{
		break;
		case SE_ActionStart:
			c.eAINavMode = SCRIPTNAV_Normal;
			break;
		case SE_ActionTick:
			if (c.IMS_CheckDisengage())
				return;
			urgency = UrgencyToMagnitude(Brain.Get_MoveUrgency());
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), urgency, !c.AI_IsSuppressed(0.0f));
			break;
		case SE_ActionEnd:
			c.eAINavMode = SCRIPTNAV_Normal;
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
			urgency = UrgencyToMagnitude(Brain.Get_MoveUrgency());
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), urgency, !c.AI_IsSuppressed(0.0f));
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
			urgency = UrgencyToMagnitude(Brain.Get_MoveUrgency());
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), urgency, !c.AI_IsSuppressed(0.0f));
			break;
		}
		break;
	case ACTIONTYPE_UseInterestPoint:
		switch (event)
		{
		break;
		case SE_ActionTick:
			if (c.AI_GetFacingDirWorld(facingDir, &turnAngleDeg) && MAbs(turnAngleDeg) > 10.0)
			{
				c.Rotate_TowardsFacing(facingDir, 800.0f, false, false);
				return;
			}
			c.AI_NotifyActionComplete();
			break;
		}
		break;
	case ACTIONTYPE_UseHint:
		switch (event)
		{
		break;
		case SE_ActionTick:
			if (c.AI_GetFacingDirWorld(facingDir, &turnAngleDeg) && MAbs(turnAngleDeg) > 10.0)
			{
				c.Rotate_TowardsFacing(facingDir, 800.0f, false, false);
				return;
			}
			c.AI_NotifyActionComplete();
			break;
		}
		break;
	default:
		parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted);
		break;
	}
}
bool char_script_Nightmare::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x10bc59b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nightmare);
	return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}
void char_script_Nightmare::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10bc59e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nightmare);
	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
void char_script_Nightmare::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10bc5a30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nightmare);
	if (!bHandled)
		parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
void char_script_Nightmare::TickStateManager(float elapsed) // FUNCTION: SHH 0x10bc5a80
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nightmare);
	parent::TickStateManager(elapsed);
}
void char_script_Nightmare::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10bc5ab0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nightmare);
	parent::UpdateVariables(elapsed);
	if (c.Player_Controlled())
	{
		if (c.IsCameraLocked() || c.IsLDCamera())
		{
			c.Idle_TurnSpeed_Min = 100.0f;
			c.Idle_TurnSpeed_Max = 700.0f;
			c.Walk_TurnSpeed_Min = 100.0f;
			c.Walk_TurnSpeed_Max = 600.0f;
			c.Run_TurnSpeed_Min = 100.0f;
			c.Run_TurnSpeed_Max = 1000.0f;
			c.Stalk_TurnSpeed_Min = 0.0f;
			c.Stalk_TurnSpeed_Max = 700.0f;
		}
		else
		{
			c.Idle_TurnSpeed_Min = 0.0f;
			c.Idle_TurnSpeed_Max = 175.0f;
			c.Walk_TurnSpeed_Min = 0.0f;
			c.Walk_TurnSpeed_Max = 150.0f;
			c.Run_TurnSpeed_Min = 0.0f;
			c.Run_TurnSpeed_Max = 200.0f;
			c.Stalk_TurnSpeed_Min = 0.0f;
			c.Stalk_TurnSpeed_Max = 175.0f;
		}
	}
	else
	{
		c.Idle_TurnSpeed_Min = 200.0f;
		c.Idle_TurnSpeed_Max = 1000.0f;
		c.Walk_TurnSpeed_Min = 300.0f;
		c.Walk_TurnSpeed_Max = 1000.0f;
		c.Run_TurnSpeed_Min = 400.0f;
		c.Run_TurnSpeed_Max = 1000.0f;
		c.Stalk_TurnSpeed_Min = 0.0f;
		c.Stalk_TurnSpeed_Max = 700.0f;
	}
}
void char_script_Nightmare::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x10bc5ce0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nightmare);
	parent::ExecuteConditionalScripts(elapsed);
	if (c.Health_GetPoints() > 0.0f)
	{
		scripting::TScriptCharacter* pChar = GetScriptCharacter(c.Get_PlayerID());
		if (pChar)
		{
			char_script_Alex* pAlex = rtti_cast<char_script_Alex>(pChar);
			if (pAlex)
			{
				if (pAlex->GetCurrentState() && pAlex->GetCurrentState()->GetScore() == 8 && pAlex->stalkTarget && pAlex->stalkTarget != c.GetMyID())
				{
					if (c.fTargetTint > 0.0f)
						c.fTargetTint -= elapsed * 2.0;
					if (c.fTargetTint < 0.0f)
						c.fTargetTint = 0.0f;
				}
				else
				{
					if (c.fTargetTint < 1.0f)
						c.fTargetTint += elapsed * 2.0;
					if (c.fTargetTint > 1.0f)
						c.fTargetTint = 1.0f;
				}
				if (c.fTargetTint < 1.0f && c.GetCharacterClass(0) != CHARCLASS_Swarm && c.GetCharacterClass(0) != CHARCLASS_Meatsack)
				{
					c.SetTint(-1, 1.0f, TRGBA(1.0f, (float)(c.fTargetTint * 0.5 + 0.5), (float)(c.fTargetTint * 0.5 + 0.5), (float)(c.fTargetTint * 0.5 + 0.5)), TRGBA(0.0f, 0.0f, 0.0f, 0.0f), false);
				}
			}
		}
	}
}

// Header-owned and compiler-generated in this object:
// FUNCTION: SHH 0x10bc69e0 ?Init@?$TScriptState_nightmare_idle@Uchar_script_Nightmare@@@@UAEXXZ
// FUNCTION: SHH 0x10bc6a00 ?Enter@?$TScriptState_nightmare_idle@Uchar_script_Nightmare@@@@UAEXXZ
// FUNCTION: SHH 0x10bc6a40 ?Exit@?$TScriptState_nightmare_idle@Uchar_script_Nightmare@@@@UAEXXZ
// FUNCTION: SHH 0x10bc6a60 ?SetAnim@?$TScriptState_nightmare_idle@Uchar_script_Nightmare@@@@UAEXXZ
// FUNCTION: SHH 0x10bc6aa0 ?ScoreControl@?$TScriptState_nightmare_idle@Uchar_script_Nightmare@@@@UAE_NXZ
// FUNCTION: SHH 0x10bc6ac0 ?ExecuteNavigation@?$TScriptState_nightmare_idle@Uchar_script_Nightmare@@@@UAEXM@Z
// FUNCTION: SHH 0x10bc6af0 ?ExecuteMoves@?$TScriptState_nightmare_idle@Uchar_script_Nightmare@@@@UAEXM@Z
// FUNCTION: SHH 0x10bc6b10 ?DuringCommitted@?$TScriptState_nightmare_idle@Uchar_script_Nightmare@@@@UAEXM@Z
// FUNCTION: SHH 0x10bc6b30 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Nightmare@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10bc6b60 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Nightmare@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10bc6be0 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Nightmare@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10bc6c10 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Nightmare@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x10bc6c30 ?Init@?$TScriptState_nightmare_navigation@Uchar_script_Nightmare@@@@UAEXXZ
// FUNCTION: SHH 0x10bc6c50 ?Enter@?$TScriptState_nightmare_navigation@Uchar_script_Nightmare@@@@UAEXXZ
// FUNCTION: SHH 0x10bc6c80 ?Exit@?$TScriptState_nightmare_navigation@Uchar_script_Nightmare@@@@UAEXXZ
// FUNCTION: SHH 0x10bc6cb0 ?SetAnim@?$TScriptState_nightmare_navigation@Uchar_script_Nightmare@@@@UAEXXZ
// FUNCTION: SHH 0x10bc6d50 ?ScoreControl@?$TScriptState_nightmare_navigation@Uchar_script_Nightmare@@@@UAE_NXZ
// FUNCTION: SHH 0x10bc6fc0 ?ExecuteNavigation@?$TScriptState_nightmare_navigation@Uchar_script_Nightmare@@@@UAEXM@Z
// FUNCTION: SHH 0x10bc71b0 ?ExecuteMoves@?$TScriptState_nightmare_navigation@Uchar_script_Nightmare@@@@UAEXM@Z
// FUNCTION: SHH 0x10bc71d0 ?DuringCommitted@?$TScriptState_nightmare_navigation@Uchar_script_Nightmare@@@@UAEXM@Z
// FUNCTION: SHH 0x10bc71f0 ?Init@?$TScriptState_nightmare_stalk@Uchar_script_Nightmare@@@@UAEXXZ
// FUNCTION: SHH 0x10bc7210 ?Enter@?$TScriptState_nightmare_stalk@Uchar_script_Nightmare@@@@UAEXXZ
// FUNCTION: SHH 0x10bc7250 ?Exit@?$TScriptState_nightmare_stalk@Uchar_script_Nightmare@@@@UAEXXZ
// FUNCTION: SHH 0x10bc7280 ?SetAnim@?$TScriptState_nightmare_stalk@Uchar_script_Nightmare@@@@UAEXXZ
// FUNCTION: SHH 0x10bc72c0 ?ScoreControl@?$TScriptState_nightmare_stalk@Uchar_script_Nightmare@@@@UAE_NXZ
// FUNCTION: SHH 0x10bc7440 ?ExecuteNavigation@?$TScriptState_nightmare_stalk@Uchar_script_Nightmare@@@@UAEXM@Z
// FUNCTION: SHH 0x10bc7480 ?ExecuteMoves@?$TScriptState_nightmare_stalk@Uchar_script_Nightmare@@@@UAEXM@Z
// FUNCTION: SHH 0x10bc74a0 ?DuringCommitted@?$TScriptState_nightmare_stalk@Uchar_script_Nightmare@@@@UAEXM@Z
// FUNCTION: SHH 0x10bc74e0 ?Init@?$TScriptState_nightmare_death@Uchar_script_Nightmare@@@@UAEXXZ
// FUNCTION: SHH 0x10bc7500 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Nightmare@@@@UAEXXZ
// FUNCTION: SHH 0x10bc7530 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Nightmare@@@@UAEXXZ
// FUNCTION: SHH 0x10bc7560 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Nightmare@@@@UAEXXZ
// FUNCTION: SHH 0x10bc7590 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Nightmare@@@@UAE_NXZ
// FUNCTION: SHH 0x10bc7610 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Nightmare@@@@UAEXM@Z
// FUNCTION: SHH 0x10bc7630 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Nightmare@@@@UAEXM@Z
// FUNCTION: SHH 0x10bc7660 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Nightmare@@@@UAEXM@Z
// FUNCTION: SHH 0x10bc7690 ??_E?$TScriptState_nightmare_idle@Uchar_script_Nightmare@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bc76d0 ??_E?$TScriptState_nightmare_navigation@Uchar_script_Nightmare@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bc7710 ??_E?$TScriptState_nightmare_stalk@Uchar_script_Nightmare@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bc7750 ??_E?$TScriptState_nightmare_death@Uchar_script_Nightmare@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bc7790 ??_E?$TScriptStateImpl@Uchar_script_Nightmare@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x10bc77d0 ??$rtti_cast@Uchar_script_Alex@@@@YAPAUchar_script_Alex@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10bc7840 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Nightmare@@@scripting@@UAEPAUTScriptCharacter@2@XZ
