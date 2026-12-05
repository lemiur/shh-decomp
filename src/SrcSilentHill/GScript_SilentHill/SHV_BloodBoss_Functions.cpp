// SHV_BloodBoss_Functions.cpp -- BloodBoss state and targeting helpers
#include "SHV_BloodBossCharacter.h"
#include "AutoGenCharSeq.h"
#include "../../Slayer/Standard/StdDynArray.hpp"

// The score declared by TScriptState_bloodboss_stun.
static const int kBloodBossStunScore = 11;

#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../SrcCore/GCore/AIAttributes.h"
// flags: /D GCORE_IMPORT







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


























// STUB: SHH 0x10937dc0 ?BBQuadSetLevelSide@char_script_BloodBoss@@QAEXXZ
// BBQuadSetLevelSide - The ceiling orientation and vector helper calls still need reconstruction.





















































// STUB: SHH 0x10938300 ?UpdateBBFacing@char_script_BloodBoss@@QAEXXZ
// UpdateBBFacing - The facing calculations and turn sequence transitions still need reconstruction.

































































































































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











































// STUB: SHH 0x10938f50 ?TriggerAppropriateGoto@char_script_BloodBoss@@QAEXXZ
// TriggerAppropriateGoto - The position tests and scripted destination selection still need reconstruction.














































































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








// STUB: SHH 0x109398d0 ?UpdateBBAmbientFX@char_script_BloodBoss@@QAEXXZ
// UpdateBBAmbientFX - The particle timing, bone transforms and effect dispatch still need reconstruction.
