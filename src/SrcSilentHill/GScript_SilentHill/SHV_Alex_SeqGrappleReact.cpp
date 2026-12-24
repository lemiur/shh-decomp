// SHV_Alex_SeqGrappleReact.cpp
#include "SHV_AlexCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "GO.h"

// The blood boss grabs Alex and pulls him into the struggle. Stores the time at which the grab ended.
short sq_idx_BloodBoss_Quad_CeilingGrab_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_CeilingGrab_GR, char_script_Alex, "BloodBoss_Quad_CeilingGrab_GR", sq_idx_BloodBoss_Quad_CeilingGrab_GR) // FUNCTION: SHH 0x108f1ff0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_CeilingGrab_GR) // FUNCTION: SHH 0x108f2040
	m_ScriptBinds.Add(TString("charBloodBoss"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_BB_Struggle_Into";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_CeilingGrab_GR) // FUNCTION: SHH 0x108f20e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GR, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f21a0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 0.05f);) // FUNCTION: SHH 0x108f21c0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iGrappleTimer = (int)TGO::GetTotalElapsedGameTime(); c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x108f2200





	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GR, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f2240
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_CeilingGrab_GR, char_script_Alex) // FUNCTION: SHH 0x108f2260

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_CeilingGrab_GR)
short sq_idx_BloodBoss_Quad_Struggle_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Struggle_GR, char_script_Alex, "BloodBoss_Quad_Struggle_GR", sq_idx_BloodBoss_Quad_Struggle_GR) // FUNCTION: SHH 0x108f2290
// The boss is on top. The clip speeds up by itself and light attack slows it; its end is Alex's death.
SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Struggle_GR) // FUNCTION: SHH 0x108f22e0
	m_ScriptBinds.Add(TString("charBloodBoss"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_speed = 0.6f;
	m_animName = "GR_BB_OnTopStruggle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Struggle_GR) // FUNCTION: SHH 0x108f2390
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GR, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f2450
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x108f2470


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x108f2490


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GR, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f24b0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Struggle_GR, char_script_Alex) // FUNCTION: SHH 0x108f24d0
	float t = TGO::GetTotalElapsedGameTime();
	if (t - c.iGrappleTimer < 2.7f)
		return;
	if (c.gbCommand_WasOn(5, 2, 0, 2))
		c.iButtonPressCounter++;
	float rSpeed = c.Anim_GetSpeed(0) + 0.03f;
	if (c.iButtonPressCounter > 0)
		rSpeed -= 0.15f;
	if (rSpeed < 0.3f)
		rSpeed = 0.3f;
	else if (rSpeed > 1.0f)
		rSpeed = 1.0f;
	if (rSpeed >= 0.0f)
		c.Anim_SetSpeed(rSpeed, 0);
	c.iButtonPressCounter = 0;















SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Struggle_GR)
short sq_idx_BloodBoss_Quad_ReverseStruggle_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_ReverseStruggle_GR, char_script_Alex, "BloodBoss_Quad_ReverseStruggle_GR", sq_idx_BloodBoss_Quad_ReverseStruggle_GR) // FUNCTION: SHH 0x108f25f0
// The struggle clip runs backward: light attack speeds it up, and reaching the start frees Alex.
SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_ReverseStruggle_GR) // FUNCTION: SHH 0x108f2640
	m_ScriptBinds.Add(TString("charBloodBoss"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_speed = 0.6f;
	m_animName = "GR_BB_OnTopStruggle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_ReverseStruggle_GR) // FUNCTION: SHH 0x108f26f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GR, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f27b0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x108f27d0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x108f27f0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GR, char_script_Alex, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x108f2810
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_ReverseStruggle_GR, char_script_Alex) // FUNCTION: SHH 0x108f2830
	if (c.gbCommand_WasOn(5, 0, 0, 2))
		c.iButtonPressCounter++;
	float rSpeed = c.Anim_GetSpeed(0) - 0.03f;
	if (c.iButtonPressCounter > 0)
	{
		float rPerc = (float)(c.Sequence_GetTick(0) / c.Sequence_GetLength(0));
		if (rPerc < 0.4f)
			rPerc = 0.4f;
		rSpeed += rPerc * 0.2f;
	}
	if (rSpeed < 0.3f)
		rSpeed = 0.3f;
	else if (rSpeed > 1.0f)
		rSpeed = 1.0f;
	if (rSpeed >= 0.0f)
		c.Anim_SetSpeed(rSpeed, 0);
	c.iButtonPressCounter = 0;












SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_ReverseStruggle_GR)
short sq_idx_BloodBoss_Quad_StruggleFail_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, "BloodBoss_Quad_StruggleFail_GR", sq_idx_BloodBoss_Quad_StruggleFail_GR) // FUNCTION: SHH 0x108f2970
// Alex loses the struggle: the boss tears off his head, with a wound to suit his costume, and he dies.
SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StruggleFail_GR) // FUNCTION: SHH 0x108f29c0
	m_ScriptBinds.Add(TString("charBloodBoss"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_BB_Struggle_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StruggleFail_GR) // FUNCTION: SHH 0x108f2a60
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f2c70
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Decapitate"), TIDStringLiteral("bind_head"));) // FUNCTION: SHH 0x108f2c90


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Death_KillCharacter(false);) // FUNCTION: SHH 0x108f2d80


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, TFrameRangeCondition condition(0, 50, -1), ) // FUNCTION: SHH 0x108f2da0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, TFrameRangeCondition condition(51, 51, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NeckBloodSpurt"), TIDStringLiteral("bind_neck2"));) // FUNCTION: SHH 0x108f2dc0

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, TFrameRangeCondition condition(52, 67, -1), ) // FUNCTION: SHH 0x108f2eb0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, TFrameRangeCondition condition(68, 68, 0), int iCostumeIndex = c.GetAlexCostumeIndex(); switch (iCostumeIndex) { case 0: GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Dismember"), TIDStringLiteral("bind_head")); break; case 1: GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("YoungAlex_Dismember"), TIDStringLiteral("bind_head")); break; case 2: GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SheriffAlex_Dismember"), TIDStringLiteral("bind_head")); break; case 3: GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("TruckerAlex_Dismember"), TIDStringLiteral("bind_head")); break; case 4: GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NurseAlex_Dismember"), TIDStringLiteral("bind_head")); break; case 5: GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("OrderAlex_Dismember"), TIDStringLiteral("bind_head")); break; case 6: GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("PyramidHeadAlex_Dismember"), TIDStringLiteral("bind_head")); break; default: GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Dismember"), TIDStringLiteral("bind_head")); break; }) // FUNCTION: SHH 0x108f2ed0































	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, TFrameRangeCondition condition(69, -1, -1), ) // FUNCTION: SHH 0x108f3690
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex) // FUNCTION: SHH 0x108f36b0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StruggleFail_GR)
short sq_idx_BloodBoss_Quad_StruggleSucceed_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StruggleSucceed_GR, char_script_Alex, "BloodBoss_Quad_StruggleSucceed_GR", sq_idx_BloodBoss_Quad_StruggleSucceed_GR) // FUNCTION: SHH 0x108f36e0
// Alex wins the struggle, gets away from the blood boss and returns to normal control.
SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StruggleSucceed_GR) // FUNCTION: SHH 0x108f3730
	m_ScriptBinds.Add(TString("charBloodBoss"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_BB_Struggle_Suc";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StruggleSucceed_GR) // FUNCTION: SHH 0x108f37d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GR, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f3890
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AnimCam_Stop();) // FUNCTION: SHH 0x108f38b0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108f38d0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GR, char_script_Alex, TFrameRangeCondition condition(0, 95, -1), ) // FUNCTION: SHH 0x108f3900
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StruggleSucceed_GR, char_script_Alex) // FUNCTION: SHH 0x108f3920

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StruggleSucceed_GR)

// First half of the struggle in Asphyxia's grip; the second half follows. It counts presses of the prompted
// button, but the count is cleared when Asphyxia goes on to its own second half.
short sq_idx_GR_Asph_Grapple;
SCRIPT_SEQUENCE(seq_GR_Asph_Grapple, char_script_Alex, "GR_Asph_Grapple", sq_idx_GR_Asph_Grapple) // FUNCTION: SHH 0x108f3950

SCRIPT_SEQUENCE_INIT(seq_GR_Asph_Grapple) // FUNCTION: SHH 0x108f39a0
	m_ScriptBinds.Add(TString("charAsphyxia"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "GR_Asph_Strug";

SCRIPT_SEQUENCE_EVENTS(seq_GR_Asph_Grapple) // FUNCTION: SHH 0x108f3a50
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Grapple, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f3b10
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Grapple, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x108f3b30


	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Grapple, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Trans(sq_idx_GR_Asph_GrappleP2, 0, 0, 0.0f, false);

		c.Target_Trans("GA_Asph_GrappleP2", 0, 0, false, 0, 0.0f, false, 0);) SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Grapple, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f3b50 // FUNCTION: SHH 0x108f3bb0
SCRIPT_SEQUENCE_TICK(seq_GR_Asph_Grapple, char_script_Alex) // FUNCTION: SHH 0x108f3bd0
	if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }


SCRIPT_SEQUENCE_INSTANCE(seq_GR_Asph_Grapple)

// Second half of the Asphyxia struggle, without gravity. More than 7 presses in this half win; fewer mean
// death. The presses of the first half do not count, as Asphyxia's sequence has cleared the shared counter.
short sq_idx_GR_Asph_GrappleP2;
SCRIPT_SEQUENCE(seq_GR_Asph_GrappleP2, char_script_Alex, "GR_Asph_GrappleP2", sq_idx_GR_Asph_GrappleP2) // FUNCTION: SHH 0x108f3c30

SCRIPT_SEQUENCE_INIT(seq_GR_Asph_GrappleP2) // FUNCTION: SHH 0x108f3c80
	m_ScriptBinds.Add(TString("charAsphyxia"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "GR_Asph_Strug_P2";


SCRIPT_SEQUENCE_EVENTS(seq_GR_Asph_GrappleP2) // FUNCTION: SHH 0x108f3d30
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_GrappleP2, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f3e10
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_GrappleP2, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_ScaleMyGravity(0.0f);) // FUNCTION: SHH 0x108f3e30

	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_GrappleP2, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f);) // FUNCTION: SHH 0x108f3e60

	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_GrappleP2, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.iButtonPressCounter > 7) { c.Trans(sq_idx_GR_Asph_Strug_Win, 0, 0, 0.0f, false); c.Target_Trans("GA_Asph_Strug_Win", 0, 0, false, 0, 0.0f, false, 0); } else { c.Trans(sq_idx_GR_Asph_Strug_Lose, 0, 0, 0.0f, false); c.Target_Trans("GA_Asph_Strug_Lose", 0, 0, false, 0, 0.0f, false, 0); }) // FUNCTION: SHH 0x108f3e90











	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_GrappleP2, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f3f30
SCRIPT_SEQUENCE_TICK(seq_GR_Asph_GrappleP2, char_script_Alex) // FUNCTION: SHH 0x108f3f50
	if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }


SCRIPT_SEQUENCE_INSTANCE(seq_GR_Asph_GrappleP2)


// Alex breaks free of Asphyxia. At frame 29 he is released, gravity returns and normal control resumes, before
// the clip has ended.
short sq_idx_GR_Asph_Strug_Win;
SCRIPT_SEQUENCE(seq_GR_Asph_Strug_Win, char_script_Alex, "GR_Asph_Strug_Win", sq_idx_GR_Asph_Strug_Win) // FUNCTION: SHH 0x108f3fb0

SCRIPT_SEQUENCE_INIT(seq_GR_Asph_Strug_Win) // FUNCTION: SHH 0x108f4000
	m_ScriptBinds.Add(TString("charAsphyxia"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "GR_Asph_Strug_Win";


SCRIPT_SEQUENCE_EVENTS(seq_GR_Asph_Strug_Win) // FUNCTION: SHH 0x108f40b0
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Win, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f4230
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Win, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_ScaleMyGravity(0.0f);) // FUNCTION: SHH 0x108f4250

	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Win, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f);) // FUNCTION: SHH 0x108f4280


	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Win, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108f42b0
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Win, char_script_Alex, TFrameRangeCondition condition(0, 28, -1), ) // FUNCTION: SHH 0x108f42e0
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Win, char_script_Alex, TFrameRangeCondition condition(29, 29, 0), c.BlendFromCommittedState(-1, -1); c.Phys_ScaleMyGravity(1.0f); c.Grapple_Release();) // FUNCTION: SHH 0x108f4300




	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Win, char_script_Alex, TFrameRangeCondition condition(30, -1, -1), ) // FUNCTION: SHH 0x108f4340
SCRIPT_SEQUENCE_TICK(seq_GR_Asph_Strug_Win, char_script_Alex) // FUNCTION: SHH 0x108f4360
SCRIPT_SEQUENCE_INSTANCE(seq_GR_Asph_Strug_Win)


// Asphyxia wins the struggle: Alex's health drops to 1 at frame 30 and he dies when the clip ends.
short sq_idx_GR_Asph_Strug_Lose;
SCRIPT_SEQUENCE(seq_GR_Asph_Strug_Lose, char_script_Alex, "GR_Asph_Strug_Lose", sq_idx_GR_Asph_Strug_Lose) // FUNCTION: SHH 0x108f4390

SCRIPT_SEQUENCE_INIT(seq_GR_Asph_Strug_Lose) // FUNCTION: SHH 0x108f43e0
	m_ScriptBinds.Add(TString("charAsphyxia"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "GR_Asph_Strug_Lose";


SCRIPT_SEQUENCE_EVENTS(seq_GR_Asph_Strug_Lose) // FUNCTION: SHH 0x108f4490
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Lose, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f4610
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Lose, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_ScaleMyGravity(0.0f);) // FUNCTION: SHH 0x108f4630

	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Lose, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f);) // FUNCTION: SHH 0x108f4660

	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Lose, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x108f4690
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Lose, char_script_Alex, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x108f46c0
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Lose, char_script_Alex, TFrameRangeCondition condition(30, 30, 0), c.Health_SetAmount(1.0f);) // FUNCTION: SHH 0x108f46e0

	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Lose, char_script_Alex, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x108f4710
SCRIPT_SEQUENCE_TICK(seq_GR_Asph_Strug_Lose, char_script_Alex) // FUNCTION: SHH 0x108f4730
SCRIPT_SEQUENCE_INSTANCE(seq_GR_Asph_Strug_Lose)



// The Sepulcher lifts Alex up. After tick 58 the struggle prompt appears and each press of light or heavy
// attack counts. Leads to the struggle itself.
short sq_idx_GA_Sepul_GrappleLift;
SCRIPT_SEQUENCE(seq_GA_Sepul_GrappleLift, char_script_Alex, "GA_Sepul_GrappleLift", sq_idx_GA_Sepul_GrappleLift) // FUNCTION: SHH 0x108f4760

SCRIPT_SEQUENCE_INIT(seq_GA_Sepul_GrappleLift) // FUNCTION: SHH 0x108f47b0
	m_ScriptBinds.Add(TString("charSepulcher"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_SP_GrappleLift";

SCRIPT_SEQUENCE_EVENTS(seq_GA_Sepul_GrappleLift) // FUNCTION: SHH 0x108f4850
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleLift, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f49b0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleLift, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.TriggerCamera("Navigation", true, false); c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x108f49d0



	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleLift, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Trans(sq_idx_GA_Sepul_GrappleStruggleLoop, 0, 0, 0.0f, false);

		c.Target_Trans("GR_Sepul_GrappleStruggleLoop", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x108f4a10
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleLift, char_script_Alex, TFrameRangeCondition condition(0, 58, -1), ) // FUNCTION: SHH 0x108f4a70
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleLift, char_script_Alex, TFrameRangeCondition condition(59, 59, 0), c.Hud_TriggerStrugglePrompt(5);) // FUNCTION: SHH 0x108f4a90

	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleLift, char_script_Alex, TFrameRangeCondition condition(60, -1, -1), ) // FUNCTION: SHH 0x108f4ab0
SCRIPT_SEQUENCE_TICK(seq_GA_Sepul_GrappleLift, char_script_Alex) // FUNCTION: SHH 0x108f4ad0
	if (c.Anim_GetTick(0) > 58 && (c.gbCommand_WasOn(5, 0, 0, 2) || c.gbCommand_WasOn(4, 0, 0, 2)))
	{
		c.iButtonPressCounter = c.iButtonPressCounter + 1;
	}
SCRIPT_SEQUENCE_INSTANCE(seq_GA_Sepul_GrappleLift)

// Struggle in the Sepulcher's grip; the clip plays once. More than 7 presses since the lift free Alex,
// otherwise he is thrown down.
short sq_idx_GA_Sepul_GrappleStruggleLoop;
SCRIPT_SEQUENCE(seq_GA_Sepul_GrappleStruggleLoop, char_script_Alex, "GA_Sepul_GrappleStruggleLoop", sq_idx_GA_Sepul_GrappleStruggleLoop) // FUNCTION: SHH 0x108f4b50

SCRIPT_SEQUENCE_INIT(seq_GA_Sepul_GrappleStruggleLoop) // FUNCTION: SHH 0x108f4ba0
	m_ScriptBinds.Add(TString("charSepulcher"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "Gr_SP_GrappleStruggleLoop";

SCRIPT_SEQUENCE_EVENTS(seq_GA_Sepul_GrappleStruggleLoop) // FUNCTION: SHH 0x108f4c40
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleStruggleLoop, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f4d00
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleStruggleLoop, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x108f4d20


	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleStruggleLoop, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.iButtonPressCounter > 7) { c.Trans(sq_idx_GA_Sepul_GrappleRelease, 0, 0, 0.0f, false); c.Target_Trans("GR_Sepul_GrappleRelease", 0, 0, false, 0, 0.0f, false, 0); } else { c.Trans(sq_idx_GA_Sepul_GrappleFinisher, 0, 0, 0.0f, false); c.Target_Trans("GR_Sepul_GrappleFinisher", 0, 0, false, 0, 0.0f, false, 0); }) // FUNCTION: SHH 0x108f4d40











	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleStruggleLoop, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f4de0
SCRIPT_SEQUENCE_TICK(seq_GA_Sepul_GrappleStruggleLoop, char_script_Alex) // FUNCTION: SHH 0x108f4e00
	if (c.gbCommand_WasOn(5, 0, 0, 2) || c.gbCommand_WasOn(4, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }

SCRIPT_SEQUENCE_INSTANCE(seq_GA_Sepul_GrappleStruggleLoop)


// The Sepulcher slams Alex to the ground for 25 points of damage. It then lets go, Alex gets up from his back,
// and the boss camera returns.
short sq_idx_GA_Sepul_GrappleFinisher;
SCRIPT_SEQUENCE(seq_GA_Sepul_GrappleFinisher, char_script_Alex, "GA_Sepul_GrappleFinisher", sq_idx_GA_Sepul_GrappleFinisher) // FUNCTION: SHH 0x108f4e70

SCRIPT_SEQUENCE_INIT(seq_GA_Sepul_GrappleFinisher) // FUNCTION: SHH 0x108f4ec0
	m_ScriptBinds.Add(TString("charSepulcher"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "Gr_SP_GrappleFinisher";

SCRIPT_SEQUENCE_EVENTS(seq_GA_Sepul_GrappleFinisher) // FUNCTION: SHH 0x108f4f60
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleFinisher, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f5130

	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleFinisher, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x108f5150
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleFinisher, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();
		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108f5170
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleFinisher, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.TriggerCamera("SepulcherBossCam", true, true);) // FUNCTION: SHH 0x108f51a0


	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleFinisher, char_script_Alex, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x108f51d0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleFinisher, char_script_Alex, TFrameRangeCondition condition(50, 50, 0), c.FX_SpawnTransient(c.fxBodyFallDust, TIDStringLiteral("IDS_FX_DUST_HUMAN_BODY_FALL")); c.FX_AttachBone(c.fxBodyFallDust, TIDStringLiteral("bind_root"), false, 0); c.FX_SendEvent(c.fxBodyFallDust, PEM_TRIGGER); c.Damage(25.0f, 0);) // FUNCTION: SHH 0x108f51f0


	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleFinisher, char_script_Alex, TFrameRangeCondition condition(51, 92, -1), ) // FUNCTION: SHH 0x108f52e0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleFinisher, char_script_Alex, TFrameRangeCondition condition(93, 93, 0), c.Grapple_Release(); c.Blend(sq_idx_OnBack_GetUp, 0, 10, false);) // FUNCTION: SHH 0x108f5300


SCRIPT_SEQUENCE_TICK(seq_GA_Sepul_GrappleFinisher, char_script_Alex) // FUNCTION: SHH 0x108f5340
SCRIPT_SEQUENCE_INSTANCE(seq_GA_Sepul_GrappleFinisher)


// The Sepulcher lets Alex go after a won struggle. Normal control and the boss camera return.
short sq_idx_GA_Sepul_GrappleRelease;
SCRIPT_SEQUENCE(seq_GA_Sepul_GrappleRelease, char_script_Alex, "GA_Sepul_GrappleRelease", sq_idx_GA_Sepul_GrappleRelease) // FUNCTION: SHH 0x108f5370

SCRIPT_SEQUENCE_INIT(seq_GA_Sepul_GrappleRelease) // FUNCTION: SHH 0x108f53c0
	m_ScriptBinds.Add(TString("charSepulcher"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_SP_GrappleRelease";

SCRIPT_SEQUENCE_EVENTS(seq_GA_Sepul_GrappleRelease) // FUNCTION: SHH 0x108f5460
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleRelease, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f54e0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleRelease, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();
		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108f5500
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleRelease, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.TriggerCamera("SepulcherBossCam", true, true);) // FUNCTION: SHH 0x108f5530


SCRIPT_SEQUENCE_TICK(seq_GA_Sepul_GrappleRelease, char_script_Alex) // FUNCTION: SHH 0x108f5560
SCRIPT_SEQUENCE_INSTANCE(seq_GA_Sepul_GrappleRelease)



// The Amnion throws Alex. He takes 20 points of damage at frame 111 and ends up lying on his front.
short sq_idx_Amnion_BF_Throw_GR;
SCRIPT_SEQUENCE(seq_Amnion_BF_Throw_GR, char_script_Alex, "Amnion_BF_Throw_GR", sq_idx_Amnion_BF_Throw_GR) // FUNCTION: SHH 0x108f5590

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_Throw_GR) // FUNCTION: SHH 0x108f55e0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_AMN_BF_Throw";
	m_ScriptBinds.Add(TString("charAmnion"));

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_Throw_GR) // FUNCTION: SHH 0x108f5680
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GR, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f57c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnFront_Idle, 0, 10, false);) // FUNCTION: SHH 0x108f57e0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GR, char_script_Alex, TFrameRangeCondition condition(0, 110, -1), ) // FUNCTION: SHH 0x108f5810
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GR, char_script_Alex, TFrameRangeCondition condition(111, 111, 0), c.Damage(20.0f, 0);) // FUNCTION: SHH 0x108f5830

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GR, char_script_Alex, TFrameRangeCondition condition(112, -1, -1), ) // FUNCTION: SHH 0x108f5860
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_Throw_GR, char_script_Alex) // FUNCTION: SHH 0x108f5880

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_Throw_GR)
