// SHV_Nurse_ActionHandlers.cpp
#include "SHV_NurseCharacter.h"
#include "AIBrain.h"
#include "../../Slayer/Standard/StdMathTrig.h"
// Turns the nurse's AI actions into input: rushing, approaching, going to a disturbance and melee attacks.
void char_script_Nurse::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x10a1ac50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);

	switch (action)
	{
	case ACTIONTYPE_INVALID:
		switch (event)
		{
		}
		break;

	case ACTIONTYPE_Idle:
		switch (event)
		{
		break;
		case SE_ActionStart:
			break;
		case SE_ActionTick:
		{
			float targetConfidence = Brain.Get_TargetVisibilityConfidence();
			if (targetConfidence > 0.0)
				c.bIdleInLight = true;
			else
				c.bIdleInLight = false;
			break;
		}
		case SE_ActionEnd:
			c.bIdleInLight = false;
			break;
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
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), c.UrgencyToMagnitude(Brain.Get_MoveUrgency()), false);
			break;
		}
		break;

	case ACTIONTYPE_FaceTarget:
		switch (event)
		{
		break;
		case SE_ActionStart:
		{
			int enemyID = Brain.Get_TargetObject();
			c.Rotate_FaceTarget(enemyID, 90.0f, 0, 0.0f);
			break;
		}
		}
		break;

	case ACTIONTYPE_GotoDisturbance:
		switch (event)
		{
		break;
		case SE_ActionStart:
			c.bDisturbanceReached = false;
			break;
		case SE_ActionTick:
		{
			int iDistancetoDestination = (int)Brain.Get_DistanceToDest();
			float urgency;
			if (timeInAction < 1.0)
				urgency = 0.3f;
			else
				urgency = 1.0f;
			if ((float)iDistancetoDestination < 20.0)
				c.bDisturbanceReached = true;
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), urgency, false);
			break;
		}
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
		{
			TVector vFacing;
			c.AI_GetFacingToTarget(vFacing);
			float fAngle = c.AI_GetAngleToFacing(vFacing);
			if (MAbs(fAngle) > 30.0)
			{
				if (fAngle < 0.0)
					c.AI_PressMovementLocal(TVector(-1.0f, 0.0f, 0.0f), 1.0f, false);
				else
					c.AI_PressMovementLocal(TVector(1.0f, 0.0f, 0.0f), 1.0f, false);
			}
			if (c.AI_IsInFormation())
			{
				const bool bRunDist = c.Target_DistanceBeyond(120.0f, c.stalkTarget);
				const bool bWalkDist = c.Target_DistanceBetween(80.0f, 120.0f, c.stalkTarget);
				const float rStickSpeed = bRunDist ? 1.0f : 0.5f;
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), rStickSpeed, false);
			}
			else
			{
				c.Stalk_UpdateAIInput(Brain);
			}
			break;
		}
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
		{
			TVector vFacing;
			c.AI_GetFacingToTarget(vFacing);
			float fAngle = c.AI_GetAngleToFacing(vFacing);
			if (MAbs(fAngle) > 30.0)
			{
				if (fAngle < 0.0)
					c.AI_PressMovementLocal(TVector(-1.0f, 0.0f, 0.0f), 1.0f, false);
				else
					c.AI_PressMovementLocal(TVector(1.0f, 0.0f, 0.0f), 1.0f, false);
			}
			if (c.AI_IsInFormation())
			{
				const bool bRunDist = c.Target_DistanceBeyond(120.0f, c.stalkTarget);
				const bool bWalkDist = c.Target_DistanceBetween(80.0f, 120.0f, c.stalkTarget);
				const float rStickSpeed = bRunDist ? 1.0f : 0.5f;
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), rStickSpeed, false);
			}
			else
			{
				c.Stalk_UpdateAIInput(Brain);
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
