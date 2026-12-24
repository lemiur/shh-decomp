// SHV_BloodBoss_Functions.cpp -- BloodBoss state and targeting helpers
#include "SHV_BloodBossCharacter.h"
#include "AutoGenCharSeq.h"
#include "StdDynArray.hpp"

// The score declared by TScriptState_bloodboss_stun.
static const int kBloodBossStunScore = 11;

#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../SrcCore/GCore/AIAttributes.h"
// flags: /D GCORE_IMPORT
#include "../../SrcCore/GCore/GObjects/IWoundManager.h"
#include "../../SrcCore/GCore/GObjects/IObject.h"
#include "StdMathTrig.h"


// Changes the boss from two legs to all fours: other collision bounds, other idle, run and strafe sequences and
// other attack ranges, and its heart as the point to aim at.
void char_script_BloodBoss::SwitchToBBQuadStance() // FUNCTION: SHH 0x10937c90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	c.bIsBiped = false;
	c.rWallCimbTimer = TGO::GetTotalElapsedGameTime();
	c.RemoveBoundFromWorld(m_BiGroundWBoundHandle);
	c.AddBoundToWorld(m_QuadGroundWBoundHandle);
	c.RemoveBoundFromWorld(m_BiNormCBoundHandle);
	c.RemoveBoundFromWorld(m_BiStunnedCBoundHandle);
	c.AddBoundToWorld(m_QuadGroundCBoundHandle);
	c.sIdle = sq_idx_BloodBoss_Quad_Idle;
	c.sOmni_Walk = sq_idx_BloodBoss_Quad_RunF;
	c.sTurnL = sq_idx_BloodBoss_Quad_StrafeL;
	c.sTurnR = sq_idx_BloodBoss_Quad_StrafeR;
	c.AI_GetAttributes().Set_OuterAttackZoneRadius(150.0f);
	c.AI_GetAttributes().Set_InnerAttackZoneRadius(100.0f);
	c.SetTargetingBone("bind_torsoHeart", -1);
	c.rStartStalkTime = TGO::GetTotalElapsedGameTime() - 20.0f;
}
























// Sends the boss on all fours to the opposite side of the arena when the player enters the side that it is on,
// but only if the boss is nearer to that other side than the player.
void char_script_BloodBoss::BBQuadSetLevelSide() // FUNCTION: SHH 0x10937dc0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	if (!c.bIsBiped)
	{
		int iPlayerID = TGO::GetPlayer()->GetID();
		if (c.TargetInInfoBound(iPlayerID, 0x15, 0, 0, 0))
		{
			if (c.iCurIBoundID == 0x15)
			{
				int iID = c.AI_GetObjectIDByName(TIDStringLiteral("ICharacterGoto_SideBGoto"));
				TVector vGotoPos, vPlayerPos, vBBPos;
				c.AI_GetPositionOfObjectByID(iID, vGotoPos);
				c.AI_GetPositionOfTarget(vPlayerPos);
				c.AI_GetPositionOfObjectByID(c.Self(), vBBPos);
				if ((vPlayerPos - vGotoPos).Length() > (vBBPos - vGotoPos).Length())
				{
					c.iCurIBoundID = 0x14;
					c.AI_TriggerHint(iID, c.Self());
				}
			}
		}
		else if (c.TargetInInfoBound(iPlayerID, 0x14, 0, 0, 0))
		{
			if (c.iCurIBoundID == 0x14)
			{
				int iID = c.AI_GetObjectIDByName(TIDStringLiteral("ICharacterGoto_SideAGoto"));
				TVector vGotoPos, vPlayerPos, vBBPos;
				c.AI_GetPositionOfObjectByID(iID, vGotoPos);
				c.AI_GetPositionOfTarget(vPlayerPos);
				c.AI_GetPositionOfObjectByID(c.Self(), vBBPos);
				if ((vPlayerPos - vGotoPos).Length() > (vBBPos - vGotoPos).Length())
				{
					c.iCurIBoundID = 0x15;
					c.AI_TriggerHint(iID, c.Self());
				}
			}
		}
	}
}











// Turns the boss on two legs towards the player once he is 45 degrees or more off to one side, with a quarter
// turn or, beyond 155 degrees, a half turn. The rotation is fitted to the animation, so that the boss ends up
// facing him. Does nothing while the AI is off.
void char_script_BloodBoss::UpdateBBFacing() // FUNCTION: SHH 0x10938300
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	if (c.AI_IsDisabled())
		return;
	static TVector vOriginalFacing;
	static float rMult = 0.0f;
	static float rTurnAmount = 0.0f;
	TVector vToTarget;
	c.AI_GetFacingToObjectByID(TGO::GetPlayer()->GetID(), vToTarget);
	float fDegsToFacing = c.AI_GetAngleToFacing(vToTarget);
	float fDegsToFacingAbs = MAbs(fDegsToFacing);
	if (!bBBDoingTurn)
	{
		if (fDegsToFacingAbs < 45.0)
			return;
		short sTargSeq;
		if (fDegsToFacing > 0.0)
		{
			if (fDegsToFacing > 155.0)
			{
				c.OverrideSequence(c.sTurnR, sq_idx_BloodBoss_Bi_TurnR180);
				rTurnAmount = 180.0f;
			}
			else
			{
				c.RestoreOverriddenSequence(c.sTurnR);
				rTurnAmount = 90.0f;
			}
			sTargSeq = c.sTurnR;
			rMult = -1.0f;
		}
		else
		{
			if (fDegsToFacing < -155.0)
			{
				c.OverrideSequence(c.sTurnL, sq_idx_BloodBoss_Bi_TurnL180);
				rTurnAmount = 180.0f;
			}
			else
			{
				c.RestoreOverriddenSequence(c.sTurnL);
				rTurnAmount = 90.0f;
			}
			sTargSeq = c.sTurnL;
			rMult = 1.0f;
		}
		c.Blend(sTargSeq, 0, 5, false);
		vOriginalFacing = c.grCharFacingDir(0);
		bBBDoingTurn = true;
	}
	else
	{
		bool bTurningSameDir = true;
		float fStartToCurAngle = c.AI_GetAngleBetweenFacings(vOriginalFacing, c.grCharFacingDir(0));
		float fStartToDesAngle = c.AI_GetAngleBetweenFacings(vOriginalFacing, vToTarget);
		if (c.IsCurSequence(c.sTurnR) && fStartToDesAngle < 0.0)
			fStartToDesAngle += 360.0;
		else if (c.IsCurSequence(c.sTurnL) && fStartToDesAngle > 0.0)
			fStartToDesAngle += -360.0;
		if (MAbs(fStartToCurAngle) >= MAbs(fStartToDesAngle))
			bTurningSameDir = false;
		bool bInTurnSeq = c.IsCurSequence(c.sTurnL) || c.IsCurSequence(c.sTurnR);
		if (bTurningSameDir && bInTurnSeq)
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
			c.Blend(c.sIdle, 0, 0, false);
			bBBDoingTurn = false;
		}
	}
}












































// Keeps the boss side-stepping while it faces its target, walking or hopping at random. It changes direction
// when the way is blocked within 100 units, and picks a side at random to begin with.
void char_script_BloodBoss::BBQuadStrafeBehavior() // FUNCTION: SHH 0x109388c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	TVector vFacing;
	c.AI_GetFacingToTarget(vFacing);
	c.Rotate_TowardsFacing(vFacing, 400.0f, false, false);
	TVector vRight(1.0f, 0.0f, 0.0f);
	float rCheckDist = 100.0f;
	bool bStrafingLeft = c.IsCurSequence(sq_idx_BloodBoss_Quad_StrafeL) || c.IsCurSequence(sq_idx_BloodBoss_Quad_StrafeL_Alt) || c.IsCurSequence(sq_idx_BloodBoss_Quad_StrafeHopL);
	bool bStrafingRight = c.IsCurSequence(sq_idx_BloodBoss_Quad_StrafeR) || c.IsCurSequence(sq_idx_BloodBoss_Quad_StrafeR_Alt) || c.IsCurSequence(sq_idx_BloodBoss_Quad_StrafeHopR);
	int iWalk = c.giRandom(0, 1);
	if (bStrafingLeft && !c.AI_CanMoveInDirectionCharRel(-vRight, rCheckDist))
		iWalk ? c.Blend(sq_idx_BloodBoss_Quad_StrafeR, 0, 10, false) : c.Blend(sq_idx_BloodBoss_Quad_StrafeHopR, 0, 10, false);
	else if (bStrafingRight && !c.AI_CanMoveInDirectionCharRel(vRight, rCheckDist))
		iWalk ? c.Blend(sq_idx_BloodBoss_Quad_StrafeL, 0, 10, false) : c.Blend(sq_idx_BloodBoss_Quad_StrafeHopL, 0, 10, false);
	else if (!bStrafingLeft && !bStrafingRight)
	{
		int iSide = c.giRandom(0, 1);
		if (iSide == 0)
		{
			if (c.AI_CanMoveInDirectionCharRel(vRight, rCheckDist))
				iWalk ? c.Blend(sq_idx_BloodBoss_Quad_StrafeR, 0, 10, false) : c.Blend(sq_idx_BloodBoss_Quad_StrafeHopR, 0, 10, false);
			else
				iWalk ? c.Blend(sq_idx_BloodBoss_Quad_StrafeL, 0, 10, false) : c.Blend(sq_idx_BloodBoss_Quad_StrafeHopL, 0, 10, false);
		}
		else
		{
			if (c.AI_CanMoveInDirectionCharRel(-vRight, rCheckDist))
				iWalk ? c.Blend(sq_idx_BloodBoss_Quad_StrafeL, 0, 10, false) : c.Blend(sq_idx_BloodBoss_Quad_StrafeHopL, 0, 10, false);
			else
				iWalk ? c.Blend(sq_idx_BloodBoss_Quad_StrafeR, 0, 10, false) : c.Blend(sq_idx_BloodBoss_Quad_StrafeHopR, 0, 10, false);
		}
	}
}


























// Puts the boss on the ceiling or back on the floor. This sets its gravity, collision bound, attack ranges, and
// idle and run sequences.
void char_script_BloodBoss::SetQuadOnCeiling(bool bOnCeiling) // FUNCTION: SHH 0x10938de0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	if (bOnCeiling)
	{
		c.EnableInvertedGravity(false);
		c.RemoveBoundFromWorld(m_QuadGroundWBoundHandle);
		c.AddBoundToWorld(m_QuadCeilingWBoundHandle);
		RenderBound_SetUpsideDown();
		c.AI_GetAttributes().Set_OuterAttackZoneRadius(50.0f);
		c.AI_GetAttributes().Set_InnerAttackZoneRadius(0.0f);
		c.sIdle = sq_idx_BloodBoss_Quad_Ceiling_Idle;
		c.sOmni_Walk = sq_idx_BloodBoss_Quad_Ceiling_RunF;
		c.bOnCeiling = true;
	}
	else
	{
		c.EnableNormalGravity(true);
		c.RemoveBoundFromWorld(m_QuadCeilingWBoundHandle);
		c.AddBoundToWorld(m_QuadGroundWBoundHandle);
		RenderBound_Reset();
		c.AI_GetAttributes().Set_OuterAttackZoneRadius(150.0f);
		c.AI_GetAttributes().Set_InnerAttackZoneRadius(100.0f);
		c.sIdle = sq_idx_BloodBoss_Quad_Idle;
		c.sOmni_Walk = sq_idx_BloodBoss_Quad_RunF;
		c.bDisallowCombatCam = false;
		c.bOnCeiling = false;
	}
}








































// Sends the boss to its next place in the arena, if at least 20 seconds have passed since rStartStalkTime. It
// climbs a wall if its last move was not a climb and rWallCimbTimer is over 35 seconds old, and otherwise with
// a chance of one in four. If it does not climb, it goes to the side that is farther from the player.
void char_script_BloodBoss::TriggerAppropriateGoto() // FUNCTION: SHH 0x10938f50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	float rHealth = c.Health_GetPoints();
	float rTime = TGO::GetTotalElapsedGameTime();
	if (rTime - c.rStartStalkTime < 20.0)
		return;
	if (!c.bClimbWall)
	{
		if (rTime - c.rWallCimbTimer > 35.0)
		{
			c.bClimbWall = true;
			c.rWallCimbTimer = rTime;
		}
	}
	else
	{
		c.bClimbWall = false;
		c.rWallCimbTimer = rTime;
	}
	if (c.bClimbWall || c.giRandom(0, 3) == 0 || rHealth == 298.0 || rHealth == 299.0)
	{
		int iID = c.giRandom(0, 1) ? c.AI_GetObjectIDByName(TIDStringLiteral("ICharacterGoto_SideAWallClimb")) : c.AI_GetObjectIDByName(TIDStringLiteral("ICharacterGoto_SideBWallClimb"));
		c.AI_TriggerHint(iID, c.Self());
		c.bClimbWall = true;
	}
	else
	{
		int iID = c.AI_GetObjectIDByName(TIDStringLiteral("ICharacterGoto_SideAGoto"));
		TVector vGotoPos, vPlayerPos;
		c.AI_GetPositionOfObjectByID(iID, vGotoPos);
		c.AI_GetPositionOfTarget(vPlayerPos);
		float rLength = (vGotoPos - vPlayerPos).Length();
		iID = c.AI_GetObjectIDByName(TIDStringLiteral("ICharacterGoto_SideBGoto"));
		c.AI_GetPositionOfObjectByID(iID, vGotoPos);
		if ((vGotoPos - vPlayerPos).Length() > rLength)
		{
			c.iCurIBoundID = 0x14;
			c.AI_TriggerHint(c.AI_GetObjectIDByName(TIDStringLiteral("ICharacterGoto_SideBGoto")), c.Self());
		}
		else
		{
			c.iCurIBoundID = 0x15;
			c.AI_TriggerHint(c.AI_GetObjectIDByName(TIDStringLiteral("ICharacterGoto_SideAGoto")), c.Self());
		}
	}
}





























// Makes others aim at the part of the boss that should be broken next: on two legs the feet, then the thighs,
// and during a stun the forearms. On all fours it is the neck, or the torso during a stun. Nothing calls it.
void char_script_BloodBoss::SetBBTargetBone() // FUNCTION: SHH 0x10939580
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	if (!c.GetCurrentState() || c.GetCurrentState()->GetScore() != kBloodBossStunScore)
	{
		if (!c.bIsBiped) c.SetTargetingBone("bind_neck", -1);
		else if (!BiBodyPartsBroken[1]) c.SetTargetingBone("bind_leftfoot", -1);
		else if (!BiBodyPartsBroken[3]) c.SetTargetingBone("bind_rightfoot", -1);
		else if (!BiBodyPartsBroken[0]) c.SetTargetingBone("bind_leftUpLeg", -1);
		else if (!BiBodyPartsBroken[2]) c.SetTargetingBone("bind_rightUpLeg", -1);
		else c.ResetTargetingBone(-1);
	}
	else if (c.bIsBiped)
	{
		if (!BiBodyPartsBroken[5] || !BiBodyPartsBroken[4]) c.SetTargetingBone("bind_leftForearm", -1);
		else if (!BiBodyPartsBroken[7] || !BiBodyPartsBroken[6]) c.SetTargetingBone("bind_rightForearm", -1);
	}
	else
	{
		c.SetTargetingBone("bind_torsoPry3", -1);
	}








































}










// Returns which bones of the boss Alex should aim his melee attacks at: 0 lower legs, 1 thighs, 2 forearms, 3
// torso. Depends on the stage of the fight, the parts that are already broken, and whether the boss is stunned.
int char_script_BloodBoss::GetBBTargBoneSet() // FUNCTION: SHH 0x10939740
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	int iTargBoneSet = -1;
	if (!c.GetCurrentState() || c.GetCurrentState()->GetScore() != kBloodBossStunScore
		|| c.IsCurSequence(sq_idx_BloodBoss_Bi_TransFromStun) || c.IsCurSequence(sq_idx_BloodBoss_Bi_TransFromStun_Two))
	{
		if (!c.bIsBiped) iTargBoneSet = 3;
		else if (!BiBodyPartsBroken[1] || !BiBodyPartsBroken[3]) iTargBoneSet = 0;
		else if (!BiBodyPartsBroken[0] || !BiBodyPartsBroken[2]) iTargBoneSet = 1;
		else iTargBoneSet = 1; // The script uses the same set when both upper legs are broken.
	}
	else if (c.bIsBiped)
	{
		if (BiBodyPartsBroken[5] && BiBodyPartsBroken[4] && BiBodyPartsBroken[7] && BiBodyPartsBroken[6])
			iTargBoneSet = 3;
		else
			iTargBoneSet = 2;
	}
	else
	{
		iTargBoneSet = 3;
	}
	return iTargBoneSet;





























}






// Lets blood drip from a random body part every 1 to 5 seconds. On two legs only the parts that are already
// broken can bleed; on all fours any part can.
void char_script_BloodBoss::UpdateBBAmbientFX() // FUNCTION: SHH 0x109398d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	float rTime = TGO::GetTotalElapsedGameTime();
	if (rTime > c.rBloodDripFXLastSpawn + c.rBloodDripFXNextSpawnTime)
	{
		int iBodyPart[9];
		int iPartsBroken = 0;
		if (c.bIsBiped)
		{
			for (int i = 0; i < 9; i++)
			{
				if (c.BiBodyPartsBroken[i])
				{
					iBodyPart[iPartsBroken] = i;
					iPartsBroken++;
				}
			}
		}
		else
		{
			for (int i = 0; i < 9; i++)
			{
				iBodyPart[iPartsBroken] = i;
				iPartsBroken++;
			}
		}
		if (iPartsBroken > 0)
		{
			int iBonePart = iBodyPart[c.giRandom(0, iPartsBroken - 1)];
			switch (iBonePart)
			{
			case 0:
			case 1:
				GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("RandomBloodDrip"), TIDStringLiteral("bind_leftleg"));
				break;
			case 2:
			case 3:
				GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("RandomBloodDrip"), TIDStringLiteral("bind_rightleg"));
				break;
			case 4:
			case 5:
				GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("RandomBloodDrip"), TIDStringLiteral("bind_leftForearm"));
				break;
			case 6:
			case 7:
				GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("RandomBloodDrip"), TIDStringLiteral("bind_rightForearm"));
				break;
			case 8:
				GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("RandomBloodDrip"), TIDStringLiteral("bind_hips"));
				break;
			default:
				GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("RandomBloodDrip"), TIDStringLiteral("bind_teeth"));
				break;
			}
		}
		c.rBloodDripFXLastSpawn = rTime;
		c.rBloodDripFXNextSpawnTime = (float)c.giRandom(1, 5);
	}
}
