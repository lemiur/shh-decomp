#include "StdDynArray.hpp"
#include "SHV_NurseCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"
#include "StdMathTrig.h"


// Runs the nurse's per-frame script: variables, then state machine, first-tick setup and conditional scripts.
void char_script_Nurse::TickStateManager(float elapsed) // FUNCTION: SHH 0x10a1b760
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	c.UpdateVariables(elapsed);
	parent::TickStateManager(elapsed);
	if (c.bFirstScriptTick)
	{
		c.ExecuteFirstScriptTick(elapsed);
	}
	c.ExecuteConditionalScripts(elapsed);


}



// Adds nothing to the variables that the nightmare base class updates.
void char_script_Nurse::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10a1b7e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	parent::UpdateVariables(elapsed);
}





// Puts the nurse's knife in her hand on the first script tick. The request is made twice; the second one is
// redundant.
void char_script_Nurse::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10a1b810
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	// The generated script requests the same item twice.
	c.Inventory_EquipID(c.Weapon_GetID("nurseknife"), true, 0, 0);
	c.Inventory_EquipID(c.Weapon_GetID("nurseknife"), true, 0, 0);
	parent::ExecuteFirstScriptTick(elapsed);


}



// Adds nothing to the scripts that the nightmare base class runs each tick.
void char_script_Nurse::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x10a1b870
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	parent::ExecuteConditionalScripts(elapsed);
	if (c.Health_GetPoints() > 0.0f) { /* No character-specific script in this branch. */ }


























































}

// About half the time, asks an ally at either side to lunge, unless the target is dodging perfectly. Called at
// the end of the R1 to R3 reactions to high hits.
void char_script_Nurse::Random_BuddyTrans() // FUNCTION: SHH 0x10a1b8b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	const int iRandomBuddy = c.giRandom(0, 10);
	if (iRandomBuddy <= 5 && !c.Target_IsSqCat(_sqcat_perfectDefense, -1))
	{
		c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f);
		c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f);
	}







}


// Picks the next forward walk clip. The three clips take turns, and all nurses share the same counter, so
// nurses that start to walk together get different clips.
void char_script_Nurse::Nav_SelectWalkSequence(short& sTargetSequence, int& iStartFrame, int& iBlendFrames) // FUNCTION: SHH 0x10a1b960
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	if (iRandomWalk == 0)
	{
		sTargetSequence = sq_idx_Nurse_WalkF_1;
		iRandomWalk = 1;
	}
	else if (iRandomWalk == 1)
	{
		sTargetSequence = sq_idx_Nurse_WalkF_2;
		iRandomWalk = 2;
	}
	else if (iRandomWalk == 2)
	{
		sTargetSequence = sq_idx_Nurse_WalkF_3;
		iRandomWalk = 0;
	}
	iStartFrame = 0;
	iBlendFrames = 10;


}

// Picks one of the three ordinary idle clips (not a frozen pose) at random. The first two start at frame 0 or
// at one of two later frames, also at random.
void char_script_Nurse::Nav_SelectIdleSequence(short& sTargetSequence, int& iStartFrame, int& iBlendFrames) // FUNCTION: SHH 0x10a1b9f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	{
		const int iRandomIdle = c.giRandom(0, 2);
		const int iRandomStart = c.giRandom(0, 2);
		if (iRandomIdle == 1)
		{
			sTargetSequence = sq_idx_Nurse_Idle;
			if (iRandomStart == 1) { iStartFrame = 60; iBlendFrames = 20; }
			else if (iRandomStart == 2) { iStartFrame = 146; iBlendFrames = 20; }
			else { iStartFrame = 0; iBlendFrames = 20; }
		}
		else if (iRandomIdle == 2)
		{
			sTargetSequence = sq_idx_Nurse_Idle1;
			if (iRandomStart == 1) { iStartFrame = 159; iBlendFrames = 20; }
			else if (iRandomStart == 2) { iStartFrame = 256; iBlendFrames = 20; }
			else { iStartFrame = 0; iBlendFrames = 20; }
		}
		else
		{
			sTargetSequence = sq_idx_Nurse_Idle2;
			iStartFrame = 0;
			iBlendFrames = 20;
		}
	}
}

// Picks one of five clips that calm the nurse down into a frozen pose, and makes that pose her idle. The poses
// take turns. Returns false, with nothing changed, while she is in a sequence that must finish.
bool char_script_Nurse::Idle_SelectCooldown(short& sequence, int& iStartFrame, int& iBlendFrames) // FUNCTION: SHH 0x10a1bb00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	const short oldsequence = sequence;
	if (!c.IsSqCat(1, -1))
	{
		if (iRandomCooldown == 0) { sequence = sq_idx_Nurse_Pose1_Cooldown; c.sIdle = sq_idx_Nurse_Pose1; iRandomCooldown = 1; }
		else if (iRandomCooldown == 1) { sequence = sq_idx_Nurse_Pose2_Cooldown; c.sIdle = sq_idx_Nurse_Pose2; iRandomCooldown = 2; }
		else if (iRandomCooldown == 2) { sequence = sq_idx_Nurse_Pose3_Cooldown; c.sIdle = sq_idx_Nurse_Pose3; iRandomCooldown = 3; }
		else if (iRandomCooldown == 3) { sequence = sq_idx_Nurse_Pose4_Cooldown; c.sIdle = sq_idx_Nurse_Pose4; iRandomCooldown = 4; }
		else { sequence = sq_idx_Nurse_Pose5_Cooldown; c.sIdle = sq_idx_Nurse_Pose5; iRandomCooldown = 0; }
	}
	return sequence != oldsequence;










































}

// Gives a nurse her first frozen pose. The five poses take turns among all nurses. Sets only her idle: the
// output is left unchanged and the result is always true.
bool char_script_Nurse::Idle_SelectStartupPose(short& sequence) // FUNCTION: SHH 0x10a1bc40
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	if (!c.IsSqCat(1, -1) && c.bStartupPose)
	{
		if (iRandomPose == 0) { c.sIdle = sq_idx_Nurse_Pose1; c.bStartupPose = false; iRandomPose = 1; }
		else if (iRandomPose == 1) { c.sIdle = sq_idx_Nurse_Pose2; c.bStartupPose = false; iRandomPose = 2; }
		else if (iRandomPose == 2) { c.sIdle = sq_idx_Nurse_Pose3; c.bStartupPose = false; iRandomPose = 3; }
		else if (iRandomPose == 3) { c.sIdle = sq_idx_Nurse_Pose4; c.bStartupPose = false; iRandomPose = 4; }
		else { c.sIdle = sq_idx_Nurse_Pose5; c.bStartupPose = false; iRandomPose = 0; }
	}
	return true;































}


































// Makes a nurse in a frozen pose twitch without leaving the pose. Does nothing while she is in a sequence that
// must finish. Always returns true.
bool char_script_Nurse::Idle_SelectTwitch() // FUNCTION: SHH 0x10a1bd70
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	if (!c.IsSqCat(1, -1))
	{
		if (c.bPose1) { c.Tween(sq_idx_Nurse_Pose1_Twitch, 0, 0, false); }
		else if (c.bPose2) { c.Tween(sq_idx_Nurse_Pose2_Twitch, 0, 0, false); }
		else if (c.bPose3) { c.Tween(sq_idx_Nurse_Pose3_Twitch, 0, 0, false); }
		else if (c.bPose4) { c.Tween(sq_idx_Nurse_Pose4_Twitch, 0, 0, false); }
		else { c.Tween(sq_idx_Nurse_Pose5_Twitch, 0, 0, false); }
	}
	return true;
















}


// Wakes a nurse from her frozen pose with the matching clip. Does nothing while she is in a sequence that must
// finish. Always returns true.
bool char_script_Nurse::Idle_SelectAlert() // FUNCTION: SHH 0x10a1be50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	if (!c.IsSqCat(1, -1))
	{
		if (c.bPose1) { c.Blend(sq_idx_Nurse_Pose1_Alert, 0, 0, false); }
		else if (c.bPose2) { c.Blend(sq_idx_Nurse_Pose2_Alert, 0, 0, false); }
		else if (c.bPose3) { c.Blend(sq_idx_Nurse_Pose3_Alert, 0, 0, false); }
		else if (c.bPose4) { c.Blend(sq_idx_Nurse_Pose4_Alert, 0, 0, false); }
		else { c.Blend(sq_idx_Nurse_Pose5_Alert, 0, 0, false); }
	}
	return true;
















}


































// Moves the nurse while she stalks a target. Does nothing during melee clips or while she uses an interactive
// mesh, and leaves the stalk clips when the target is more than 45 degrees to one side. The tests for the
// direction are constants, so she always sidesteps to the left when she moves at all.
void char_script_Nurse::Stalk_UpdateState() // FUNCTION: SHH 0x10a1bf30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	int iStartFrame = 0;
	int iBlendFrames = 10;
	if (IMS_IsUsingIMS(0))
		return;
	c.Anim_Translate(false, false, true);
	const bool bInMeleeCombat = c.IsSqCat(TBitField<96>(7, 2, 15, 16, 4, 19), 0);
	const bool bFacingTarget = MAbs(c.Target_Angle(0)) <= 45.0;
	short sTargetSequence = sq_idx_Nurse_Idle;
	if (bInMeleeCombat || !bFacingTarget)
	{
		if (!bInMeleeCombat)
		{
			if (!bFacingTarget)
				c.BlendFromCommittedState(-1, -1);
			else
				c.Anim_SetSpeed(1.0f, 0);
		}
		return;
	}
	if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min))
	{
		// Original shipped bug: constant bitmask values tested instead of direction flags.
		if (1)
			sTargetSequence = sq_idx_Nurse_WalkL;
		else if (2)
			sTargetSequence = sq_idx_Nurse_WalkR;
		else if (4)
			sTargetSequence = sq_idx_Nurse_WalkB;
		else
			c.Nav_SelectWalkSequence(sTargetSequence, iStartFrame, iBlendFrames);
	}
	if (!c.IsCurSequence(sTargetSequence))
		c.Blend(sTargetSequence, iStartFrame, iBlendFrames, false);
	c.Nav_UpdateStickControl();
}

















#include "AIBrain.h"

// Picks a quarter or half turn on the spot from the angle to the target or the AI's move direction, or from
// camera or stick. Returns false if none is needed, or in a frozen pose unless the AI goes to a hint.
bool char_script_Nurse::Nurse_Idle_SelectTurnSequence(short& sequence) // FUNCTION: SHH 0x10a1c130
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);

	// A pose can only be left when the AI has a destination hint to turn towards.
	if ((c.IsCurSequence(sq_idx_Nurse_Pose1) || c.IsCurSequence(sq_idx_Nurse_Pose2)
			|| c.IsCurSequence(sq_idx_Nurse_Pose3) || c.IsCurSequence(sq_idx_Nurse_Pose4)
			|| c.IsCurSequence(sq_idx_Nurse_Pose5)) && !c.AI_GetDestinationHint())
		return false;

	float rTurnAngle = 0.0f;
	// rThrowScale is computed and never read here: the turn code only needs the angle. The dead stores are
	// the original's (R36 quirk); removing them changes the frame.
	float rThrowScale = 1.0f;
	bool bStayInTurn = false;
	bool bAllowTurnAnim = true;
	bool bTurnLeft180 = false;
	bool bTurnRight180 = false;
	bool bTurnLeft = false;
	bool bTurnRight = false;
	const bool bCameraLocked = c.IsCameraLocked() || c.IsLDCamera();

	if (c.stalkTarget != 0 && (c.nav_State == STALKING || c.nav_State == IDLING
			|| (!c.Player_Controlled() && c.nav_State == PRECISION)))
	{
		if (c.AI_GetBrain().Get_MoveDir().IsZero())
			rTurnAngle = c.Target_Angle(c.stalkTarget);
		else
			rTurnAngle = c.AI_GetAngleToFacing(c.AI_GetBrain().Get_MoveDir());
		rThrowScale = 1.0f;
		bTurnLeft = rTurnAngle < -45.0f;
		bTurnRight = rTurnAngle > 45.0f;
		rTurnAngle = MAbs(rTurnAngle);
	}
	else if (c.Player_Controlled() && !bCameraLocked)
	{
		rTurnAngle = MAbs(c.replicatedControls.ctrlCameraAngle);
		rThrowScale = c.replicatedControls.ctrlCameraSpeed / c.Run_Stick_Max;
		bAllowTurnAnim = c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min
				&& rTurnAngle > 20.0f && rTurnAngle <= 160.0f;
		bTurnLeft = STICK_IS_ACTIVE(c, false) && c.Control_DetermineStickInput(false, -90.0f, 180.0f);
		bTurnRight = STICK_IS_ACTIVE(c, false) && c.Control_DetermineStickInput(false, 90.0f, 180.0f);
	}
	else
	{
		rTurnAngle = MAbs(c.replicatedControls.ctrlAngle);
		rThrowScale = c.replicatedControls.ctrlSpeed / c.Run_Stick_Max;
		bAllowTurnAnim = !(STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f));
		bTurnLeft = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 180.0f);
		bTurnRight = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 180.0f);
		bTurnLeft180 = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 180.0f)
				&& STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 180.0f);
		bTurnRight180 = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 180.0f)
				&& STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 180.0f);
	}

	bool bSelectedTurnSequence = false;
	if (bAllowTurnAnim)
	{
		if (bTurnLeft || bTurnRight || bTurnLeft180 || bTurnRight180)
		{
			bStayInTurn = c.IsCurSequence(sq_idx_Nurse_TurnR) || c.IsCurSequence(sq_idx_Nurse_TurnL)
					|| c.IsCurSequence(sq_idx_Nurse_TurnR_180) || c.IsCurSequence(sq_idx_Nurse_TurnL_180);
			if (!bStayInTurn)
			{
				if (bTurnLeft180)
					sequence = sq_idx_Nurse_TurnL_180;
				else if (bTurnRight180)
					sequence = sq_idx_Nurse_TurnR_180;
				else if (bTurnLeft)
					sequence = sq_idx_Nurse_TurnL;
				else
					sequence = sq_idx_Nurse_TurnR;
			}
			else
			{
				sequence = c.CurSequence_GetIndex();
			}
			bSelectedTurnSequence = true;
		}
	}

	c.Anim_EnableRotation(c.IsCurSequence(sq_idx_Nurse_TurnR) || c.IsCurSequence(sq_idx_Nurse_TurnL)
			|| c.IsCurSequence(sq_idx_Nurse_TurnR_180) || c.IsCurSequence(sq_idx_Nurse_TurnL_180)
			|| c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact,
					_sqcat_block, _sqcat_counter), 0));

	return bSelectedTurnSequence;
}
