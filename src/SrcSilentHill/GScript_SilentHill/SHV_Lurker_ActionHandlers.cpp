// flags: /D GCORE_IMPORT
// SHV_Lurker_ActionHandlers.cpp
#include "SHV_LurkerCharacter.h"
#include "AIBrain.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../Slayer/Standard/StdTime.h"
#include "../../Slayer/Standard/StdMathTrig.h"
bool char_script_Lurker::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x109a9fb0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Lurker); switch (action) { default: return parent::CheckActionPreconditions(action, Brain); } }
// Rushes the target, but in water waits for it to come near, walk away or stand still. Also turns and taunts.
void char_script_Lurker::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x109a9fe0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);
	int iWaitingTicks = 0;

	switch (action)
	{
	case ACTIONTYPE_INVALID:
		switch (event)
		{
		}
		break;

	case ACTIONTYPE_RushEnemy:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_MovementRigidity(10.0f);
			c.eAINavMode = SCRIPTNAV_CombatRush;
			c.vEnemyLastPosition = c.AI_GetBrain().Get_TargetPosition();
			c.vEnemyCurrPosition = c.AI_GetBrain().Get_TargetPosition();
			c.iTicksSpentTargetStopped = 0;
			c.iTicksSpentTargetMoving = 0;
			break;
		case SE_ActionTick:
		{
			c.rBrainDistToEnemy = Brain.Get_DistanceToEnemy();
			float rUrgencySpeed = 0.0f;
			if (c.InShallowLiquid())
			{
				if (c.rBrainDistToEnemy > 200.0)
				{
					TVector vEnemyCurrPosition = c.AI_GetBrain().Get_TargetPosition();
					float fDiffSq = (vEnemyCurrPosition - this->vEnemyLastPosition).LengthSquared();
					if (fDiffSq > 0.01f)
					{
						c.iTicksSpentTargetMoving++;
						c.iTicksSpentTargetStopped = 0;
					}
					else
					{
						c.iTicksSpentTargetStopped++;
						c.iTicksSpentTargetMoving = 0;
					}

					if (c.iTicksSpentTargetMoving >= 30)
					{
						TVector vEnemyPositionDelta = (vEnemyCurrPosition - this->vEnemyLastPosition).Normal();
						TVector vToEnemy = (vEnemyCurrPosition - c.GetCharacterPosition(-1)).Normal();
						float fDot = vEnemyPositionDelta ^ vToEnemy;
						float fAngle = MACos(fDot) * 57.29578f;
						if (fAngle < 45.0)
						{
							rUrgencySpeed = c.UrgencyToMagnitude(Brain.Get_MoveUrgency());
							c.AI_PressMovementWorld(Brain.Get_MovementDir(), 0.4f, false);
						}
					}
					else if (c.iTicksSpentTargetStopped >= 270)
					{
						rUrgencySpeed = c.UrgencyToMagnitude(Brain.Get_MoveUrgency());
						c.AI_PressMovementWorld(Brain.Get_MovementDir(), rUrgencySpeed, false);
					}
				}
				else
				{
					c.bLurkerStealthing = false;
				}
			}
			else
			{
				c.bLurkerStealthing = false;
			}

			if (!c.bLurkerStealthing)
			{
				rUrgencySpeed = c.UrgencyToMagnitude(Brain.Get_MoveUrgency());
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), 0.4f, false);
			}
			this->vEnemyLastPosition = c.AI_GetBrain().Get_TargetPosition();
			break;
		}
		case SE_ActionEnd:
			c.eAINavMode = SCRIPTNAV_Normal;
			break;
		}
		break;

	case ACTIONTYPE_UseInterestPoint:
		switch (event)
		{
		break;
		case SE_ActionTick:
		{
			TVector facingDir;
			c.AI_GetFacingDirWorld(facingDir, NULL);
			if (facingDir.IsNonZero())
			{
				float turnAngleDeg = c.AI_GetAngleToFacing(facingDir);
				c.UpdateLurkerFacing(turnAngleDeg);
				c.AI_NotifyActionComplete();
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
			break;
		case SE_ActionTick:
		{
			TVector facingDir;
			c.AI_GetFacingToTarget(facingDir);
			if (facingDir.IsNonZero())
			{
				float turnAngleDeg = c.AI_GetAngleToFacing(facingDir);
				c.UpdateLurkerFacing(turnAngleDeg);
			}
			if (!c.bLurkerTurning)
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), 0.4f, false);
			if (!c.IsSqCat(_sqcat_fullycommitted, -1))
			{
				bool bChanceTaunt = (c.giRandom(1, 4) == 1);
				bool bTauntInterval = (TTickTime::TimeToTicks(TGO::GetTotalElapsedGameTime()) % 53 == 0);
				if (bChanceTaunt && bTauntInterval)
					c.LurkerTauntAttempt();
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
