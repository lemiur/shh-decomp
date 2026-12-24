// SHV_Needler_Functions.cpp
#include "SHV_NeedlerCharacter.h"
#include "AutoGenCharSeq.h"
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/GObjects/IObject.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../Slayer/Standard/StdMathTrig.h"
// flags: /D GCORE_IMPORT
#include "AIBrain.h"
void char_script_Needler::TickStateManager(float elapsed) // FUNCTION: SHH 0x109f2870
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	c.UpdateVariables(elapsed);
	parent::TickStateManager(elapsed);
	if (c.bFirstScriptTick)
	{
		c.ExecuteFirstScriptTick(elapsed);
	}
	c.ExecuteConditionalScripts(elapsed);


}



// The ceiling and damage branches agree. The inline state checks leave a four-byte stack-frame difference.
void char_script_Needler::UpdateVariables(float elapsed) // FUNCTION: SHH 0x109f28f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	parent::UpdateVariables(elapsed);


























	c.bIsUsingCeilingNav = c.IsSqCat(_sqcat_ceiling, -1);
	c.bInTransToCeilingSeq = c.IsCurSequence(sq_idx_Needler_Ceil_Loop);
	c.rDistanceToCeiling = c.DistToCeiling(false, 0);

	if ((!c.GetCurrentState() || c.GetCurrentState()->GetScore() != 10) && c.rDeferredDmgValue > 0.0)
	{



		if (c.bIsUsingCeilingNav && !c.IsCurSequence(sq_idx_NDL_Ceil_Release))
		{
			c.Blend(sq_idx_NDL_Ceil_Death_Release, 0, 10, false);
		}
		else if (!c.bIsUsingCeilingNav && c.rDistanceToCeiling < 40.0)
		{
			c.Damage(c.rDeferredDmgValue, 0);

			c.rDeferredDmgValue = 0.0f;
		}
	}






























	if (c.bNDLSwitchBetwStunSeqs && !c.CurSequence_IsCategory(_sqcat_stunned, -1))
		c.bNDLSwitchBetwStunSeqs = false;

}





// Only runs the parent's first-tick step.
void char_script_Needler::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x109f2ab0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	parent::ExecuteFirstScriptTick(elapsed);

}


// Picks the death clip that fits the Needler's pose, starts a pending taunt from the ceiling, and lets dust
// fall from the right blade every 300 to 600 ticks while it is up there. Once the Needler is dead, takes the
// bounds of the two blades out of the world.
void char_script_Needler::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x109f2ae0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	parent::ExecuteConditionalScripts(elapsed);

	if (c.Health_GetPoints() > 0.0f)
	{
		if (c.IsSqCat(_sqcat_knockdown, -1))
		{
			if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 12)
				c.sDeath = sq_idx_NDL_FallLand_OnBack;
			else
				c.sDeath = sq_idx_NDL_OnBack_Loop;
		}
		else if (c.IsSqCat(_sqcat_knockedfacedown, -1))
		{
			if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 12)
				c.sDeath = sq_idx_NDL_Ceil_Death_Land;
			else
				c.sDeath = sq_idx_NDL_OnFront_Loop;
		}
		else if (c.IsCurSequence(sq_idx_GR_NDL_Axe_Finish) || c.IsCurSequence(sq_idx_GR_NDL_Knife_Finish))
			c.sDeath = sq_idx_NDL_OnBack_Loop;
		else
			c.sDeath = sq_idx_NDL_Death;

		if (c.bReadyForCeilingTaunt)
			c.TauntFromCeiling();

		if (c.bIsUsingCeilingNav)
		{
			if (c.tCeilingFXTimer <= 0)
			{
				float rNDLGroundCheckForFX = c.DistToGroundOffset(0.0f, 0.0f, -10.0f, 400.0f, false, 0);
				if (rNDLGroundCheckForFX > 252.0)
				{
					c.FX_SpawnTransient(c.fxNDLCeilDustFall, TIDStringLiteral("IDS_FX_NEEDLER_DUST_24FT"));
					c.FX_AttachBone(c.fxNDLCeilDustFall, TIDStringLiteral("bind_rightBlade_end"), false, 0);
					c.FX_SendEvent(c.fxNDLCeilDustFall, PEM_TRIGGER);
				}
				else if (rNDLGroundCheckForFX > 180.0)
				{
					c.FX_SpawnTransient(c.fxNDLCeilDustFall, TIDStringLiteral("IDS_FX_NEEDLER_DUST_18FT"));
					c.FX_AttachBone(c.fxNDLCeilDustFall, TIDStringLiteral("bind_rightBlade_end"), false, 0);
					c.FX_SendEvent(c.fxNDLCeilDustFall, PEM_TRIGGER);
				}
				else
					c.FX_SpawnTransient(c.fxNDLCeilDustFall, TIDStringLiteral("IDS_FX_NEEDLER_DUST_12FT"));
				c.FX_AttachBone(c.fxNDLCeilDustFall, TIDStringLiteral("bind_rightBlade_end"), false, 0);
				c.FX_SendEvent(c.fxNDLCeilDustFall, PEM_TRIGGER);
				int iRandomCeilDirtTime = c.giRandom(3, 6);
				c.tCeilingFXTimer = iRandomCeilDirtTime * 100;
			}
			else
				c.tCeilingFXTimer--;
		}
	}
	else
	{
		c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle);
		c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle);
	}
}





// Switches the Needler between its ground and ceiling form, but only while a sequence allows it. A Needler that
// is set to start on the ceiling is moved up there on the first call. The change is made when it is 50 units or
// more above the ground, or back when the ceiling is 40 to 400 units away.
void char_script_Needler::Bounds_Update() // FUNCTION: SHH 0x109f3080
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	if (c.bAllowCeilingBoundToggle)
		c.tBoundUpdateTimer = 0;

	if (c.Needler_StartOnCeiling() && !c.bNeedlerStartedOnCeiling)
	{
		c.tBoundUpdateTimer = 10;
		c.Bounds_SetEndPoints(true);
		c.bNeedlerStartedOnCeiling = true;
		c.bCylinderIsInverted = true;
		c.bCeilingNavIntended = true;
		c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle);
		c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle);
		c.HandleNeedlerNavSeqs();
		c.Needler_SnapToCeiling(400.0f);
		c.bCharBoundInitialized = true;
		c.EnableInvertedGravity(false);
	}

	if (c.tBoundUpdateTimer > 0)
	{
		c.tBoundUpdateTimer--;
	}
	else
	{
		c.tBoundUpdateTimer = 10;
		if (c.bAllowCeilingBoundToggle)
		{
			if (c.bIsInvertedOnIMSFinish || (!c.bCylinderIsInverted && c.rNDLDistanceToGround >= 50.0))
			{
				c.Bounds_SetEndPoints(true);
				c.bIsInvertedOnIMSFinish = false;
				c.bCylinderIsInverted = true;
			}
			else if (c.bCylinderIsInverted && c.rDistanceToCeiling >= 40.0 && c.rDistanceToCeiling <= 400.0)
			{
				c.Bounds_SetEndPoints(false);
				c.bCylinderIsInverted = false;
				c.CurSequence_SetCategory(_sqcat_ceiling, false, -1);
			}
			c.HandleNeedlerNavSeqs();
		}
		else if (!c.bCharBoundInitialized)
		{
			c.Bounds_SetEndPoints(false);
			c.bCharBoundInitialized = true;
		}
	}
}









































































// Puts the bound for the ceiling (true) or for the ground (false) into the world and takes the other one out.
// The bound used for drawing is shifted too on the ceiling.
void char_script_Needler::Bounds_SetEndPoints(bool bInvertedYValue) // FUNCTION: SHH 0x109f32a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	if (bInvertedYValue)
	{
		c.RenderBound_SetOffset(-TVector::UNITY * 40.0f);
		c.RemoveBoundFromWorld(m_onGroundBoundHandle);
		c.AddBoundToWorld(m_onCeilingBoundHandle);
	}
	else
	{
		c.RenderBound_Reset();
		c.RemoveBoundFromWorld(m_onCeilingBoundHandle);
		c.AddBoundToWorld(m_onGroundBoundHandle);
	}









































}




// Chooses the idle, walk, run, turn and stalk clips for the ceiling or the ground, whichever the Needler is on.
void char_script_Needler::HandleNeedlerNavSeqs() // FUNCTION: SHH 0x109f33b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	if (c.bCylinderIsInverted)
	{
		sIdle = sq_idx_Needler_Ceil_Idle;
		sOmni_Walk = sq_idx_Needler_Ceil_WalkF;
		sOmni_Run = sq_idx_Needler_Ceil_RunF;
		sTurnL = sq_idx_Needler_Ceil_TurnL;
		sTurnR = sq_idx_Needler_Ceil_TurnR;
		sOmni_Stalk = sq_idx_Needler_Ceil_Omni_Stalk;
		sTurnL_Stalk = sq_idx_Needler_Ceil_TurnL;
		sTurnR_Stalk = sq_idx_Needler_Ceil_TurnR;
	}
	else
	{
		sIdle = sq_idx_Needler_Idle;
		sOmni_Walk = sq_idx_Needler_WalkF;
		sOmni_Run = sq_idx_Needler_RunF;
		sTurnL = sq_idx_Needler_TurnL;
		sTurnR = sq_idx_Needler_TurnR;
		sOmni_Stalk = sq_idx_Needler_Omni_Stalk;
		sTurnL_Stalk = sq_idx_Needler_TurnL;
		sTurnR_Stalk = sq_idx_Needler_TurnR;
	}



}


// Plays the ceiling taunt once the Needler faces the player within 25 degrees. If it does not and has left the
// ceiling, the taunt is given up.
void char_script_Needler::TauntFromCeiling() // FUNCTION: SHH 0x109f34f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	IObject* pPlayer = TGO::GetPlayer();
	TVector vFacing;
	c.AI_GetFacingToObjectByID(pPlayer->GetID(), vFacing);
	float rAngle = MAbs(c.AI_GetAngleToFacing(vFacing));
	if (rAngle < 25.0f)
		c.Blend(sq_idx_Needler_Ceil_Taunt, 0, 10, false);
	else if (!c.bIsUsingCeilingNav)
		c.bReadyForCeilingTaunt = false;
}








// Returns true while the Needler is in its ceiling form.
bool char_script_Needler::Nav_IsOnCeiling() // FUNCTION: SHH 0x109f35d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	return c.bCylinderIsInverted;

}

// Returns true if the Needler wants to be on the ceiling. It goes up at aggression level 0 when its enemy is
// more than 144 units away. It comes down when the enemy is within 100 units, aims at its flesh sack, or shines
// the flashlight on it with no attack in 10 seconds.
bool char_script_Needler::Nav_PrefersCeiling() // FUNCTION: SHH 0x109f35f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
		return c.giCommand_On(34, 0) > 0;
	if (!Nav_IsOnCeiling())
	{
		if (c.AI_GetBrain().Get_DistanceToEnemy() > 144.0f && c.AI_GetBrain().Get_AggressionLevel() == 0)
			return true;
		return false;
	}
	else
	{
		if (c.AI_GetBrain().Get_DistanceToEnemy() < 100.0f)
			return false;
		float rRecentTime = TGO::GetTotalElapsedGameTime() - 10.0f;
		bool bInCombat = c.AI_GetBrain().Get_LastAttackTimeMelee() > rRecentTime || c.AI_GetBrain().Get_LastTimeAttacked() > rRecentTime;
		if (!bInCombat && c.AI_IsInFlashlight())
			return false;
		if (c.Needler_TargetIsAimingAtMyFleshSack())
			return false;
		return true;
	}
}
































// Only notes that the Needler should leave the ceiling. Nav_HandleCeilingTransition() starts the drop.
void char_script_Needler::Nav_DropFromCeiling() // FUNCTION: SHH 0x109f3790
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	c.bCeilingNavIntended = false;

}



// Only notes that the Needler should go to the ceiling. Nav_HandleCeilingTransition() starts the leap.
void char_script_Needler::Nav_JumpToCeiling() // FUNCTION: SHH 0x109f37b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	c.bCeilingNavIntended = true;

}

// Starts the leap to the ceiling or the attack from there when an AI Needler wants to change place. A leap
// needs a ceiling 171 to 400 units away and an enemy more than 144 units off. Returns true during a change,
// always false for a player.
bool char_script_Needler::Nav_HandleCeilingTransition() // FUNCTION: SHH 0x109f37d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	if (!Player_Controlled())
	{
		if (!c.Nav_IsOnCeiling() && c.Nav_PrefersCeiling())
			c.Nav_JumpToCeiling();
		else if (c.Nav_IsOnCeiling() && !c.Nav_PrefersCeiling())
			c.Nav_DropFromCeiling();
	}
	else
		return false;
	short sTransitionSeq = 0;
	if (c.bCylinderIsInverted)
	{
		if (!c.bCeilingNavIntended)
			sTransitionSeq = sq_idx_Needler_Ceil_Attk;
	}
	else if (c.bCeilingNavIntended && c.bCharBoundInitialized && !c.bIsUsingGoto && c.AI_GetBrain().Get_DistanceToEnemy() > 144.0f)
	{
		bool bOutsideBound = !c.IsInInfoBound(10, 0, 0, 0);
		if (bOutsideBound && c.rDistanceToCeiling >= 171.0f && c.rDistanceToCeiling <= 400.0f)
			sTransitionSeq = sq_idx_Needler_Ceil_Leap;
	}
	if (sTransitionSeq > 0)
	{
		c.PressButton(34);
		if (!c.IsCurSequence(sTransitionSeq) && !c.IsSqCat(1, -1))
			c.Blend(sTransitionSeq, 0, 15, false);
		return true;
	}
	return false;
}













































// Turns an AI Needler on the spot toward its path or, without one, its target. It starts a turn clip if it is
// off by 30 degrees or more, rotates in step with the clip and then returns to idle. The start direction is
// kept in static variables, so two Needlers that turn at the same time disturb each other.
void char_script_Needler::UpdateNeedlerFacing() // FUNCTION: SHH 0x109f3990
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	if (c.bDisableAllRotation)
		return;
	static TVector vOriginalFacing;
	static float rMult = 0.0f;
	static float rTurnAmount = 0.0f;
	TVector vToTarget;
	c.AI_GetFacingToTarget(vToTarget);
	TVector vRetreatDir;
	c.AI_GetMovementDirection(vRetreatDir);
	float fDegsToFacing = 0.0f;
	float fDegsToFacingAbs = 0.0f;
	bool bNavigationSet = c.AI_GetBrain().Get_NavStatus() == NAV_Set;
	bool bHasTarget = c.AI_GetTargetCharClass() != -1;
	if (c.bIsNDLRetreating)
		fDegsToFacing = c.AI_GetAngleToFacing(vRetreatDir);
	else if (bNavigationSet)
		fDegsToFacing = c.AI_GetAngleToFacing(vRetreatDir);
	else if (bHasTarget)
		fDegsToFacing = c.AI_GetAngleToFacing(vToTarget);
	fDegsToFacingAbs = MAbs(fDegsToFacing);
	if (!c.bIsNDLDoingTurn)
	{
		if (c.Player_Controlled() || fDegsToFacingAbs < 30.0)
			return;
		short sTargSeq;
		if (fDegsToFacing > 0.0)
		{
			if (fDegsToFacing >= 30.0)
				rTurnAmount = 90.0f;
			sTargSeq = c.sTurnR;
			rMult = -1.0f;
		}
		else
		{
			if (fDegsToFacing < -30.0)
				rTurnAmount = 90.0f;
			sTargSeq = c.sTurnL;
			rMult = 1.0f;
		}
		c.Blend(sTargSeq, 0, 10, false);
		vOriginalFacing = c.grCharFacingDir(0);
		c.bIsNDLDoingTurn = true;
	}
	else
	{
		bool bTurningSameDir = true;
		float fStartToCurAngle = c.AI_GetAngleBetweenFacings(vOriginalFacing, c.grCharFacingDir(0));
		float fStartToDesAngle = 0.0f;
		if (c.bIsNDLRetreating || bNavigationSet)
			fStartToDesAngle = c.AI_GetAngleBetweenFacings(vOriginalFacing, vRetreatDir);
		else if (bHasTarget)
			fStartToDesAngle = c.AI_GetAngleBetweenFacings(vOriginalFacing, vToTarget);
		if (c.IsCurSequence(c.sTurnR) && fStartToDesAngle < 0.0)
			fStartToDesAngle += 360.0;
		else if (c.IsCurSequence(c.sTurnL) && fStartToDesAngle > 0.0)
			fStartToDesAngle += -360.0;
		if (MAbs(fStartToCurAngle) >= MAbs(fStartToDesAngle))
			bTurningSameDir = false;
		if (c.bNMareInTurnSeq && bTurningSameDir)
		{
			float fActualAngle = fStartToDesAngle;
			if (rMult == -1.0 && fStartToDesAngle < 0.0)
				fActualAngle = fStartToDesAngle + 360.0;
			else if (rMult == 1.0 && fStartToDesAngle > 0.0)
				fActualAngle = fStartToDesAngle + -360.0;
			float rPerc = c.GetRotationAnimAmountComplete(rTurnAmount);
			float rAmtToRot = fActualAngle * rPerc;
			TVector vUp(0.0f, 1.0f, 0.0f);
			TVector vFacing(vOriginalFacing);
			vFacing.RotateAroundVector(vUp, rAmtToRot * 0.017453292f);
			c.Rotate_TowardsFacing(vFacing, 800.0f, false, false);
		}
		else
		{
			c.Blend(c.sIdle, 0, 15, false);
			c.bIsNDLDoingTurn = false;
		}
	}
}
