// SHV_Feral_Functions.cpp
// flags: /D GCORE_IMPORT
#include "SHV_FeralCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
#include "IWoundManager.h"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "StdDynArray.hpp"



// Runs the Feral's state machine for one tick. Updates its variables before it, and runs the first-tick script
// (on the first tick only) and the conditional scripts after it.
void char_script_Feral::TickStateManager(float elapsed) // FUNCTION: SHH 0x1095d990
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Feral);
	c.UpdateVariables(elapsed);
	parent::TickStateManager(elapsed);
	if (c.bFirstScriptTick)
	{
		c.ExecuteFirstScriptTick(elapsed);
	}
	c.ExecuteConditionalScripts(elapsed);


}

// Notes whether the current sequence is a change between the front, left and right stances (bInTransition) or a
// turn (bInTurn). Stalk_UpdateState() leaves both kinds alone.
void char_script_Feral::UpdateVariables(float elapsed) // FUNCTION: SHH 0x1095da10
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Feral);
	parent::UpdateVariables(elapsed);
	c.bInTransition = c.IsCurSequence(sq_idx_Feral_IdleL_Trans_IdleF)
		|| c.IsCurSequence(sq_idx_Feral_IdleL_Trans_IdleR)
		|| c.IsCurSequence(sq_idx_Feral_IdleL_Turn_IdleR)
		|| c.IsCurSequence(sq_idx_Feral_IdleR_Trans_IdleF)
		|| c.IsCurSequence(sq_idx_Feral_IdleR_Trans_RunF)
		|| c.IsCurSequence(sq_idx_Feral_IdleR_Trans_IdleL)
		|| c.IsCurSequence(sq_idx_Feral_IdleR_Turn_IdleL)
		|| c.IsCurSequence(sq_idx_Feral_IdleF_Trans_IdleR)
		|| c.IsCurSequence(sq_idx_Feral_IdleF_Trans_IdleL)
		|| c.IsCurSequence(sq_idx_Feral_IdleF_Turn_IdleR)
		|| c.IsCurSequence(sq_idx_Feral_IdleF_Turn_IdleL)
		|| c.IsCurSequence(sq_idx_Feral_IdleF_Trans_RunF)
		|| c.IsCurSequence(sq_idx_Feral_IdleL_Trans_RunF);
	c.bInTurn = c.IsCurSequence(sq_idx_Feral_TurnL)
		|| c.IsCurSequence(sq_idx_Feral_TurnR)
		|| c.IsCurSequence(sq_idx_Feral_TurnL_Stalk)
		|| c.IsCurSequence(sq_idx_Feral_IdleF_Turn_IdleR)
		|| c.IsCurSequence(sq_idx_Feral_IdleF_Turn_IdleL)
		|| c.IsCurSequence(sq_idx_Feral_Run_TurnL90)
		|| c.IsCurSequence(sq_idx_Feral_Run_TurnR90)
		|| c.IsCurSequence(sq_idx_Feral_TurnL_180)
		|| c.IsCurSequence(sq_idx_Feral_TurnR_180)
		|| c.IsCurSequence(sq_idx_Feral_TurnL_180_Hop)
		|| c.IsCurSequence(sq_idx_Feral_TurnR_180_Hop)
		|| c.IsCurSequence(sq_idx_Feral_TurnL_90_Hop)
		|| c.IsCurSequence(sq_idx_Feral_TurnR_Stalk)
		|| c.IsCurSequence(sq_idx_Feral_TurnL_Stalk)
		|| c.IsCurSequence(sq_idx_Feral_TurnR_180_Nav)
		|| c.IsCurSequence(sq_idx_Feral_TurnL_180_Nav)
		|| c.IsCurSequence(sq_idx_Feral_TurnR_90_Hop);


















}





// Adds nothing to the parent's setup on the first script tick.
void char_script_Feral::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x1095dd80
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Feral);
	parent::ExecuteFirstScriptTick(elapsed);

}



// Lets drool drip from the jaw of a living Feral each time it has moved at least 25 units, except during an
// attack.
void char_script_Feral::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x1095ddb0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Feral);
	parent::ExecuteConditionalScripts(elapsed);
	if (c.Health_GetPoints() > 0.0f)
	{
		TVector vCurrPos = c.GetCharacterPosition(-1);
		float fDistTraveled = (vCurrPos - c.vLastKnownPosition).LengthHoriz();
		if (fDistTraveled >= 25.0 && !c.CurSequence_IsCategory(_sqcat_attack, -1))
		{
			GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("DroolDrip"), TIDStringLiteral("jaw"));
			c.vLastKnownPosition = vCurrPos;
		}
	}
}





































// Picks the Feral's stalk animation: a turn if the target is 70 degrees or more to the side, else a side step,
// run or retreat by the stick input. Leaves attacks, reactions, stance changes and turns alone. The two cases
// for standing still in a side stance at the end can never be reached.
void char_script_Feral::Stalk_UpdateState() // FUNCTION: SHH 0x1095e050
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Feral);
	if (IMS_IsUsingIMS(0))
		return;
	c.Anim_Translate(false, false, true);
	const bool bInMeleeCombat = c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0);
	const bool bFacingTarget = MAbs(c.Target_Angle(0)) <= 180.0;
	short sTargetSequence = sq_idx_Feral_Stalk_Idle;
	float fDegsToFacing = 0.0f;
	TVector vToTarget;
	if (c.AI_GetTargetCharClass() != -1)
	{
		c.AI_GetFacingToTarget(vToTarget);
		fDegsToFacing = c.AI_GetAngleToFacing(vToTarget);
	}
	if (bInMeleeCombat || c.bInTransition || c.bInTurn)
	{
		if (!bInMeleeCombat)
			c.Anim_SetSpeed(1.0f, 0);
		return;
	}
	else if (fDegsToFacing >= 70.0 && fDegsToFacing <= 130.0)
	{
		sTargetSequence = sq_idx_Feral_TurnL_Stalk;
	}
	else if (fDegsToFacing >= 131.0 && fDegsToFacing <= 180.0)
	{
		sTargetSequence = sq_idx_Feral_TurnR_180;
		c.Turn_AnimSpeed_Min = 0.4f;
		c.Turn_AnimSpeed_Max = 0.4f;
	}
	else if (fDegsToFacing <= -70.0 && fDegsToFacing >= -130.0)
	{
		sTargetSequence = sq_idx_Feral_TurnR_Stalk;
	}
	else if (fDegsToFacing <= -131.0 && fDegsToFacing >= -180.0)
	{
		sTargetSequence = sq_idx_Feral_TurnL_180;
		c.Turn_AnimSpeed_Min = 0.4f;
		c.Turn_AnimSpeed_Max = 0.4f;
	}
	else if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min))
	{
		if (c.IsCurSequence(sq_idx_Feral_StalkR) || c.IsCurSequence(sq_idx_Feral_IdleL) || c.IsCurSequence(sq_idx_Feral_IdleF_Turn_IdleL))
		{
			if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f))
				sTargetSequence = sq_idx_Feral_IdleL_Turn_IdleR;
			else if (!(STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 90.0f)))
				sTargetSequence = sq_idx_Feral_IdleL_Trans_RunF;
			else
				sTargetSequence = sq_idx_Feral_StalkR;
		}
		else if (c.IsCurSequence(sq_idx_Feral_StalkL) || c.IsCurSequence(sq_idx_Feral_IdleR) || c.IsCurSequence(sq_idx_Feral_IdleF_Turn_IdleR))
		{
			if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 90.0f))
				sTargetSequence = sq_idx_Feral_IdleR_Turn_IdleL;
			else if (!(STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f)))
				sTargetSequence = sq_idx_Feral_IdleR_Trans_RunF;
			else
				sTargetSequence = sq_idx_Feral_StalkL;
		}
		else if (c.IsCurSequence(sq_idx_Feral_RunF) || c.IsCurSequence(sq_idx_Feral_StalkB) || c.IsCurSequence(sq_idx_Feral_Stalk_Idle))
		{
			if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 90.0f))
				sTargetSequence = sq_idx_Feral_IdleF_Trans_IdleL;
			else if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f))
				sTargetSequence = sq_idx_Feral_IdleF_Trans_IdleR;
			else if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f))
				sTargetSequence = sq_idx_Feral_RunF;
			else
				sTargetSequence = sq_idx_Feral_StalkB;
		}
	}
	else if (c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min)
	{
		if (c.IsCurSequence(sq_idx_Feral_RunF))
			sTargetSequence = sq_idx_Feral_RunF_Attack;
	}
	else if (c.IsCurSequence(sq_idx_Feral_StalkR) || c.IsCurSequence(sq_idx_Feral_IdleL))
	{
		sTargetSequence = sq_idx_Feral_IdleL;
	}
	else if (c.IsCurSequence(sq_idx_Feral_StalkL) || c.IsCurSequence(sq_idx_Feral_IdleR))
	{
		sTargetSequence = sq_idx_Feral_IdleR;
	}
	if (!c.IsCurSequence(sTargetSequence))
		c.Blend(sTargetSequence, 0, 10, false);
	c.Nav_UpdateStickControl();
}

































































































// Presses button 7 and turns the AI's stalk mode into stick input relative to the Feral: left, right, forward
// to approach, or back to retreat, where the animation may play at 1.5 times normal speed. Any other mode
// presses no direction. vRetreatDir is not used.
void char_script_Feral::Action_UpdateAttackAIInput(int iStalkMode, TVector& vRetreatDir) // FUNCTION: SHH 0x1095eb30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Feral);
	c.bRetreating = false;
	c.PressButton(7);
	// The original evaluates the target direction before choosing its movement.
	TVector vTargetDir = c.Target_Dir(c.stalkTarget);
	switch (iStalkMode)
	{
	case STALK_Left:
		c.AI_PressMovementLocal(TVector(-1.0f, 0.0f, 0.0f), 1.0f, false);
		Stalk_Anim_Speed_Max = 1.0f;
		break;
	case STALK_Right:
		c.AI_PressMovementLocal(TVector(1.0f, 0.0f, 0.0f), 1.0f, false);
		Stalk_Anim_Speed_Max = 1.0f;
		break;
	case STALK_Approach:
		c.AI_PressMovementLocal(TVector(0.0f, 0.0f, 1.0f), 1.0f, false);
		Stalk_Anim_Speed_Max = 1.0f;
		break;
	case STALK_Retreat:
		c.AI_PressMovementLocal(TVector(0.0f, 0.0f, -1.0f), 1.0f, false);
		Stalk_Anim_Speed_Max = 1.5f;
		break;
	}




}































// Turns the Feral's collision bounds sideways when it starts to stalk to the left or right, and back again when
// it stops. The change is made at once: the 10-tick timer is reset whenever one is needed.
void char_script_Feral::Bounds_Update() // FUNCTION: SHH 0x1095ed10
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Feral);
	const bool bSideStalkSqCat = c.IsSqCat(TBitField<96>(_sqcat_Stalk_Left, _sqcat_Stalk_Right), -1);
	const bool bStraighteningUp = !bSideStalkSqCat && c.bSideStalking;
	const bool bTurningSideways = bSideStalkSqCat && !c.bSideStalking;
	const bool bNeedRotateUpdate = bTurningSideways || bStraighteningUp;
	if (bNeedRotateUpdate) c.tBoundUpdateTimer = 0;
	if (c.tBoundUpdateTimer > 0) { c.tBoundUpdateTimer--; }
	else
	{
		c.tBoundUpdateTimer = 10;
		if (bNeedRotateUpdate)
		{
			c.bSideStalking = !c.bSideStalking;
			c.Bounds_SetEndPoints(bTurningSideways);
		}
	}













}


// Lays the character bound across the Feral's body (bPerpendicular) or along it, and puts the matching combat
// bound into the world. The combat bound gets the same end points, although its own height was looked up.
void char_script_Feral::Bounds_SetEndPoints(bool bPerpendicular) // FUNCTION: SHH 0x1095ee50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Feral);
	TVector vBoundBottomPoint;
	TVector vBoundTopPoint;
	float rBoundRadius = c.CharacterBound_GetRadius();
	float rBoundHeight = c.CharacterBound_GetHeight();
	if (bPerpendicular)
	{
		vBoundBottomPoint = TVector(rBoundHeight * -0.5 + rBoundRadius, rBoundRadius, 0.0f);
		vBoundTopPoint = TVector(rBoundHeight * 0.5 - rBoundRadius, rBoundRadius, 0.0f);
	}
	else
	{
		vBoundBottomPoint = TVector(0.0f, rBoundRadius, rBoundHeight * -0.5 + rBoundRadius);
		vBoundTopPoint = TVector(0.0f, rBoundRadius, rBoundHeight * 0.5 - rBoundRadius);
	}
	c.CharacterBound_SetParams(vBoundBottomPoint, vBoundTopPoint, rBoundRadius, false);
	rBoundRadius = c.CombatBound_GetRadius();
	// The two bound endpoints come from the character bound dimensions.
	rBoundHeight = c.CombatBound_GetHeight();
	if (bPerpendicular)
	{
		c.RemoveBoundFromWorld(combatBound);
		c.AddBoundToWorld(combatBoundStalk);
	}
	else
	{
		c.RemoveBoundFromWorld(combatBoundStalk);
		c.AddBoundToWorld(combatBound);
	}
	c.CombatBound_SetParams(vBoundBottomPoint, vBoundTopPoint, rBoundRadius);







}
