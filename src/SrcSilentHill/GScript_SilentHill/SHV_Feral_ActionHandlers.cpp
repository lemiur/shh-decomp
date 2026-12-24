// SHV_Feral_ActionHandlers.cpp
#include "SHV_FeralCharacter.h"
#include "AIBrain.h"
// Turns the AI's attack, wait, approach and face-target actions into input. Other actions go to the parent.
void char_script_Feral::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x1095d120
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Feral);
	static TVector vRetreatDir;
	switch (action)
	{
	case ACTIONTYPE_INVALID:
		switch (event)
		{
		}
		break;
	case ACTIONTYPE_AttackMelee:
		switch (event)
		{
		break;
		case SE_ActionStart:
			c.bStalkLeft = false;
			c.bStalkRight = false;
			Brain.Set_IgnoreQuadrantToAttack(true);
			Brain.Set_MovementRigidity(10.0f);
			break;
		case SE_ActionTick:
			if ((c.GetCurrentState() && c.GetCurrentState()->GetScore() == 1)
				|| (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8))
			{
				if (c.bRetreating)
					c.bWasRetreating = true;
				else if (c.bWasRetreating)
				{
					c.bWasRetreating = false;
					if (c.Target_Angle(0) >= 0.0f)
					{
						Brain.Set_PreferredStalkDirection(STALK_Left);
						c.bStalkLeft = true;
						c.bStalkRight = false;
					}
					else
					{
						Brain.Set_PreferredStalkDirection(STALK_Right);
						c.bStalkLeft = false;
						c.bStalkRight = true;
					}
				}
			}
			c.rDistanceToTarget = Brain.Get_DistanceToDest();
			c.Action_UpdateAttackAIInput(Brain.Get_StalkMode(), vRetreatDir);
			break;
		case SE_ActionEnd:
			c.bStalkLeft = false;
			c.bStalkRight = false;
			c.eAINavMode = SCRIPTNAV_Normal;
			break;
		}
		break;
	case ACTIONTYPE_AttackMeleeWait:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_IgnoreQuadrantToAttack(true);
			Brain.Set_MovementRigidity(10.0f);
			break;
		case SE_ActionTick:
			c.rDistanceToTarget = Brain.Get_DistanceToDest();
			c.Action_UpdateAttackAIInput(Brain.Get_StalkMode(), vRetreatDir);
			break;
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
			Brain.Set_IgnoreQuadrantToAttack(true);
			Brain.Set_MovementRigidity(10.0f);
			break;
		case SE_ActionTick:
			c.PressButton(7);
			c.rDistanceToTarget = Brain.Get_DistanceToDest();
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), c.UrgencyToMagnitude(Brain.Get_MoveUrgency()), false);
			break;
		case SE_ActionEnd:
			c.eAINavMode = SCRIPTNAV_Normal;
			break;
		}
		break;
	case ACTIONTYPE_FaceTarget:
		switch (event)
		{
		break;
		case SE_ActionStart:
		case SE_ActionTick:
		{
			c.PressButton(7);
			bool bTurned = false;
			TVector vFacingToTarget = TVector::ZERO;
			c.AI_GetFacingToTarget(vFacingToTarget);
			if (vFacingToTarget.IsNonZero())
			{
				float fAngleMag = MAbs(c.AI_GetAngleToFacing(vFacingToTarget));
				if (fAngleMag > 22.5)
				{
					c.AI_PressMovementWorld(vFacingToTarget, 1.0f, false);
					bTurned = true;
				}
			}
			if (!bTurned)
				c.AI_NotifyActionComplete();
			break;
		}
		}
		break;
	default:
		parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted);
		break;
	}
}
