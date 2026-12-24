// SHV_Asphyxia_ActionHandlers.cpp
#include "SHV_AsphyxiaCharacter.h"
#include "AIBrain.h"
// Walks or turns toward the target to approach or face it; the attack action only walks, mostly backward.
void char_script_Asphyxia::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x10a798b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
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
		break;
		case SE_ActionTick:
			if (!c.IsSqCat(_sqcat_stunned, -1) && !c.IsCurSequence(c.GetSeqPtr(sq_idx_Asph_R2_Tail)) && !c.IsCurSequence(c.GetSeqPtr(sq_idx_Asph_Stunned_Loop)))
			{
				TVector vFacing;
				c.AI_GetFacingToTarget(vFacing);
				float fAngle = c.AI_GetAngleToFacing(vFacing);
				if (MAbs(fAngle) > 45.0 && !c.IsSqCat(_sqcat_fullycommitted, -1))
				{
					if (fAngle < 0.0)
						c.Blend(sq_idx_Asph_TurnL, 0, 10, false);
					else
						c.Blend(sq_idx_Asph_TurnR, 0, 10, false);
				}
				else
				{
					c.AI_PressMovementLocal(TVector(0.0f, 0.0f, 1.0f), 1.0f, false);
					c.Rotate_FacePlayer(100.0f, 0, 0.0f);
				}
			}
			break;
		}
		break;
	case ACTIONTYPE_FaceTarget:
		switch (event)
		{
		break;
		case SE_ActionTick:
		{
			TVector vFacing;
			c.AI_GetFacingToTarget(vFacing);
			float fAngle = c.AI_GetAngleToFacing(vFacing);
			if (!c.IsSqCat(_sqcat_fullycommitted, -1))
			{
				if (fAngle < -45.0)
					c.Blend(sq_idx_Asph_TurnL, 0, 10, false);
				else if (fAngle > 45.0)
					c.Blend(sq_idx_Asph_TurnR, 0, 10, false);
			}
			break;
		}
		}
		break;
	case ACTIONTYPE_AttackMelee:
		switch (event)
		{
		break;
		case SE_ActionTick:
			if (!c.IsSqCat(_sqcat_attack, -1) && !c.IsSqCat(_sqcat_fullycommitted, -1))
			{
				TVector vFacing;
				c.AI_GetFacingToTarget(vFacing);
				float fAngle = c.AI_GetAngleToFacing(vFacing);
				if (c.Target_DistanceBeyond(120.0f, -1) && !c.IsSqCat(_sqcat_fullycommitted, -1))
				{
					c.PressButton(7);
					c.AI_PressMovementLocal(TVector(0.0f, 0.0f, 1.0f), 1.0f, false);
				}
				if (MAbs(fAngle) > 25.0)
				{
					c.PressButton(7);
					c.AI_PressMovementLocal(TVector(0.0f, 0.0f, -1.0f), 1.0f, false);
				}
				else if (fAngle > 0.0)
					c.AI_PressMovementLocal(TVector(1.0f, 0.0f, -1.0f), 1.0f, false);
				else if (fAngle < 0.0)
					c.AI_PressMovementLocal(TVector(-1.0f, 0.0f, -1.0f), 1.0f, false);
			}
			break;
		}
		break;
	default:
		parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted);
		break;
	}
}
