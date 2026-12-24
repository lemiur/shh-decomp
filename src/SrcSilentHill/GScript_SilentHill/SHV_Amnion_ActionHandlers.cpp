// SHV_Amnion_ActionHandlers.cpp
#include "SHV_AmnionCharacter.h"
#include "AIBrain.h"




// Carries out the AI's current action. To approach an enemy, the Amnion first turns toward the player and walks
// forward once no turn is needed; it does nothing while committed to an animation. For melee it may attack from
// any side. The base class does all other actions.
void char_script_Amnion::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x10a874d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	switch (action)
	{
	case ACTIONTYPE_INVALID:
		switch (event) { default: break; }
		break;
	case ACTIONTYPE_ApproachEnemy:
		switch (event)
		{
		break; // The generated event switch places breaks before its first case.
		break;
		case SE_ActionTick:
		{
			if (c.IsSqCat(_sqcat_fullycommitted, -1))
				return;
			TVector vFacing;
			c.AI_GetFacingToTarget(vFacing);
			float fAngle = c.AI_GetAngleToFacing(vFacing); // original dead store kept under /Od
			if (!UpdateAmnionFacing())
				c.AI_PressMovementLocal(TVector(0.0f, 0.0f, 1.0f), 1.0f, false);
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
			c.Stalk_UpdateAIInput(Brain);
			break;
		}
		break;
	default:
		parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted);
		break;
	}
}
