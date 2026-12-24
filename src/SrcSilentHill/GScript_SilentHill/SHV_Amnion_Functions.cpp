// SHV_Amnion_Functions.cpp -- Amnion movement and effects
#include "SHV_AmnionCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../SrcCore/GCore/GObjects/IObject.h"
#include "../../SrcCore/GCore/GObjects/IWoundManager.h"
#include "StdMathTrig.h"





// Changes the Amnion to its second, belly-forward form. Sets the health for this form with a big reaction at
// every quarter of it, removes the collision of the back legs, and swaps the idle and walk animations. The
// player now aims at the spine.
void char_script_Amnion::SwitchToAmnBellyForward() // FUNCTION: SHH 0x10a87680
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	bAmnIsHF = false;
	c.Health_SetAmount(rBFHealthStart);
	c.rHealthDeltaBigR = rBFHealthStart / 4.0;
	c.rHealthDoBigReaction = static_cast<double>(rBFHealthStart) - rHealthDeltaBigR;
	c.RemoveBoundFromWorld(m_HFBackLULeg);
	c.RemoveBoundFromWorld(m_HFBackLDLeg);
	c.RemoveBoundFromWorld(m_HFBackRULeg);
	c.RemoveBoundFromWorld(m_HFBackRDLeg);
	c.sIdle = sq_idx_Amnion_BF_Idle;
	c.sIdle_ToStalkB = sq_idx_Amnion_BF_IdleToWalkB;
	c.sIdle_ToStalk = sq_idx_Amnion_BF_IdleToWalkF;
	c.sOmni_NavB = sq_idx_Amnion_BF_WalkB;
	c.sOmni_NavF = sq_idx_Amnion_BF_WalkF;
	c.SetTargetingBone("spine", -1);










}







// Turns the Amnion toward the player with 90 or 180 degree turn animations, and corrects the rotation so that
// it ends up facing him. A turn starts only when he is at least 45 degrees off. Returns true while a turn is
// running.
bool char_script_Amnion::UpdateAmnionFacing() // FUNCTION: SHH 0x10a877b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	if (c.AI_IsDisabled())
		return false;
	TVector vToTarget;
	c.AI_GetFacingToObjectByID(TGO::GetPlayer()->GetID(), vToTarget);
	float fDegsToFacing = c.AI_GetAngleToFacing(vToTarget);
	float fDegsToFacingAbs = MAbs(fDegsToFacing);
	if (!bAmnDoingTurn)
	{
		if (fDegsToFacingAbs < 45.0)
			return false;
		short sTargSeq;
		if (fDegsToFacing > 0.0)
		{
			if (fDegsToFacing > 155.0)
			{
				if (c.bAmnIsHF)
					c.sTurnR = sq_idx_Amnion_HF_TurnR180;
				else
					c.sTurnR = sq_idx_Amnion_BF_TurnR180;
				rTurnAmount = 180.0f;
			}
			else
			{
				if (c.bAmnIsHF)
					c.sTurnR = sq_idx_Amnion_HF_TurnR90;
				else
					c.sTurnR = sq_idx_Amnion_BF_TurnR90;
				rTurnAmount = 90.0f;
			}
			sTargSeq = c.sTurnR;
			rMult = -1.0f;
		}
		else
		{
			if (fDegsToFacing < -155.0)
			{
				if (c.bAmnIsHF)
					c.sTurnL = sq_idx_Amnion_HF_TurnL180;
				else
					c.sTurnL = sq_idx_Amnion_BF_TurnL180;
				rTurnAmount = 180.0f;
			}
			else
			{
				if (c.bAmnIsHF)
					c.sTurnL = sq_idx_Amnion_HF_TurnL90;
				else
					c.sTurnL = sq_idx_Amnion_BF_TurnL90;
				rTurnAmount = 90.0f;
			}
			sTargSeq = c.sTurnL;
			rMult = 1.0f;
		}
		c.Blend(sTargSeq, 0, 5, false);
		vOriginalFacing = c.grCharFacingDir(0);
		bAmnDoingTurn = true;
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
			if (MAbs(fStartToDesAngle) < 80.0)
				return bAmnDoingTurn;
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
			c.Blend(c.sIdle, 0, 10, false);
			bAmnDoingTurn = false;
		}
	}
	return bAmnDoingTurn;
}
























































// Counts hits on the armored legs of the first form, with stronger weapons counting more (knife 1, rifle 5). At
// 15 points the armor breaks: the Amnion plays its big head reaction and its health drops to the next
// threshold. Otherwise it recovers from the hit. Does nothing in the second form.
void char_script_Amnion::CheckForLegArmorBreakThrough() // FUNCTION: SHH 0x10a87f00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	if (c.bAmnIsHF)
	{
		if (c.Item_IsWeaponInHand(2, c.stalkTarget)) { c.iHFArmorBrokenCtr += 1; }
		else if (c.Item_IsWeaponInHand(4, c.stalkTarget) || c.Item_IsWeaponInHand(8, c.stalkTarget)) { c.iHFArmorBrokenCtr += 2; }
		else if (c.Item_IsWeaponInHand(5, c.stalkTarget)) { c.iHFArmorBrokenCtr += 3; }
		else if (c.Item_IsWeaponInHand(10, c.stalkTarget) || c.Item_IsWeaponInHand(9, c.stalkTarget)) { c.iHFArmorBrokenCtr += 5; }
		if (c.iHFArmorBrokenCtr >= 15)
		{
			c.bDoHFImpale = true;
			c.iHFArmorBrokenCtr = 0;
			c.Blend(sq_idx_Amnion_HF_R3_HeadHit, 0, 10, false);
			c.Health_SetAmount(c.rHealthDoBigReaction);
			c.rHealthDoBigReaction = static_cast<double>(c.rHealthDoBigReaction) - c.rHealthDeltaBigR;
		}
		else { c.BlendFromCommittedState(-1, -1); }
	}






















}






// Updates the Amnion's drool and acid drips. It drools from the mouth only in the first form, and not while
// attacking or reacting to a hit. Every few seconds acid drips from a random arm.
void char_script_Amnion::UpdateAmnionAmbientFX() // FUNCTION: SHH 0x10a880b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	if (c.bAmnIsHF)
	{
		if (!c.bAmnMouthDroolOn)
		{
			if (!c.CurSequence_IsCategories(TBitField<96>(7, 2), -1))
			{
				c.FX_SpawnTransient(c.fxAmnMouthDrool, TIDStringLiteral("IDS_FX_AMN_DROOL"));
				c.FX_AttachBone(c.fxAmnMouthDrool, TIDStringLiteral("ambilicalUpperBase"), false, 0);
				c.FX_SendEvent(c.fxAmnMouthDrool, PEM_TRIGGER);
				c.bAmnMouthDroolOn = true;
			}
		}
		else if (c.CurSequence_IsCategories(TBitField<96>(7, 2), -1))
		{
			c.FX_SendEvent(c.fxAmnMouthDrool, PEM_UNTRIGGER);
			c.bAmnMouthDroolOn = false;
		}
	}
	else if (c.bAmnMouthDroolOn)
	{
		c.FX_SendEvent(c.fxAmnMouthDrool, PEM_UNTRIGGER);
		c.bAmnMouthDroolOn = false;
	}
	float rTime = TGO::GetTotalElapsedGameTime();
	if (rTime > c.rAcidDripFXLastSpawn + c.rAcidDripFXNextSpawnTime)
	{
		int iBonePart = c.giRandom(0, 11);
		switch (iBonePart)
		{
		case 0:
			GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("AcidDrip"), TIDStringLiteral("leftTopHand_puller1"));
			break;
		case 1:
			GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("AcidDrip"), TIDStringLiteral("leftTopForearm1"));
			break;
		case 2:
			GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("AcidDrip"), TIDStringLiteral("leftCenterHand_puller1"));
			break;
		case 3:
			GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("AcidDrip"), TIDStringLiteral("leftCenterForearm1"));
			break;
		case 4:
			GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("AcidDrip"), TIDStringLiteral("leftBottomHand_puller1"));
			break;
		case 5:
			GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("AcidDrip"), TIDStringLiteral("leftBottomForearm1"));
			break;
		case 6:
			GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("AcidDrip"), TIDStringLiteral("rightTopHand_puller1"));
			break;
		case 7:
			GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("AcidDrip"), TIDStringLiteral("rightTopForearm1"));
			break;
		case 8:
			GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("AcidDrip"), TIDStringLiteral("rightCenterHand_puller1"));
			break;
		case 9:
			GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("AcidDrip"), TIDStringLiteral("rightCenterForearm1"));
			break;
		case 10:
			GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("AcidDrip"), TIDStringLiteral("rightBottomHand_puller1"));
			break;
		case 11:
			GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("AcidDrip"), TIDStringLiteral("rightBottomForearm1"));
			break;
		default:
			GetWoundManager()->WoundCharacter(c.GetOwner(), 0x40000000, TIDStringLiteral("AcidDrip"), TIDStringLiteral("leftTopHand_puller1"));
			break;
		}
		c.rAcidDripFXLastSpawn = rTime;
		c.rAcidDripFXNextSpawnTime = (float)c.giRandom(1, 5);
	}
}
