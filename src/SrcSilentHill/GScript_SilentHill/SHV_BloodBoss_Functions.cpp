// SHV_BloodBoss_Functions.cpp -- BloodBoss state and targeting helpers
#include "SHV_BloodBossCharacter.h"
#include "AutoGenCharSeq.h"
#include "../../Slayer/Standard/StdDynArray.hpp"

// The score declared by TScriptState_bloodboss_stun.
static const int kBloodBossStunScore = 11;











// STUB: SHH 0x10937c90 ?SwitchToBBQuadStance@char_script_BloodBoss@@QAEXXZ
// SwitchToBBQuadStance - Requires the game import for elapsed time and the TAI attribute layout.











































// STUB: SHH 0x10937dc0 ?BBQuadSetLevelSide@char_script_BloodBoss@@QAEXXZ
// BBQuadSetLevelSide - The ceiling orientation and vector helper calls still need reconstruction.





















































// STUB: SHH 0x10938300 ?UpdateBBFacing@char_script_BloodBoss@@QAEXXZ
// UpdateBBFacing - The facing calculations and turn sequence transitions still need reconstruction.

































































































































// STUB: SHH 0x109388c0 ?BBQuadStrafeBehavior@char_script_BloodBoss@@QAEXXZ
// BBQuadStrafeBehavior - The strafe eligibility and target movement inputs still need reconstruction.




























































// STUB: SHH 0x10938de0 ?SetQuadOnCeiling@char_script_BloodBoss@@QAEX_N@Z
// SetQuadOnCeiling - Requires the TAI attributes used to update navigation ranges.






































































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
