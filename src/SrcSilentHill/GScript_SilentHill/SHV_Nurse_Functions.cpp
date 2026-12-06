#include "StdDynArray.hpp"
#include "SHV_NurseCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"
#include "StdMathTrig.h"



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




void char_script_Nurse::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10a1b7e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	parent::UpdateVariables(elapsed);
}







void char_script_Nurse::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10a1b810
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	// The generated script requests the same item twice.
	c.Inventory_EquipID(c.Weapon_GetID("nurseknife"), true, 0, 0);
	c.Inventory_EquipID(c.Weapon_GetID("nurseknife"), true, 0, 0);
	parent::ExecuteFirstScriptTick(elapsed);


}




void char_script_Nurse::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x10a1b870
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	parent::ExecuteConditionalScripts(elapsed);
	if (c.Health_GetPoints() > 0.0f) { /* No character-specific script in this branch. */ }


























































}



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

















// STUB: SHH 0x10a1c130 ?Nurse_Idle_SelectTurnSequence@char_script_Nurse@@QAE_NAAF@Z
// Nurse_Idle_SelectTurnSequence - The turn-angle thresholds and pose-specific sequence selection remain open.
