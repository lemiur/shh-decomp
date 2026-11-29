// SHV_Amnion_Functions.cpp -- Amnion movement and effects
#include "SHV_AmnionCharacter.h"
#include "AutoGenCharSeq.h"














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










// STUB: SHH 0x10a877b0 ?UpdateAmnionFacing@char_script_Amnion@@QAE_NXZ
// UpdateAmnionFacing - Calls TGO::GetPlayer through the game import table. The turn branches also need reconstruction.


































	// statement




	// statement


	// statement
	// statement



	// statement












































































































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








// STUB: SHH 0x10a880b0 ?UpdateAmnionAmbientFX@char_script_Amnion@@QAEXXZ
// UpdateAmnionAmbientFX - Calls TGO::GetTotalElapsedGameTime through the game import table. Effect timing and joint lookup remain open.
