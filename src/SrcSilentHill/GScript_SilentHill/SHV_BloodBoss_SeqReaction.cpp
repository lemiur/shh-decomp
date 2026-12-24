// SHV_BloodBoss_SeqReaction.cpp
#include "SHV_BloodBossCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "IWoundManager.h"
#include "GO.h"
#include "ICameraAnim.h"







// Two-legged boss flinches from a level 1 hit on the left leg from the front, then goes back to idle.
short sq_idx_BloodBoss_Bi_R1_LLegF;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_R1_LLegF, char_script_BloodBoss, "BloodBoss_Bi_R1_LLegF", sq_idx_BloodBoss_Bi_R1_LLegF) // FUNCTION: SHH 0x10956d90

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_R1_LLegF) // FUNCTION: SHH 0x10956de0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_LLeg_F";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_R1_LLegF) // FUNCTION: SHH 0x10956e10
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegF, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10956eb0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegF, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10956ed0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegF, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10956f00
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_R1_LLegF, char_script_BloodBoss) // FUNCTION: SHH 0x10956f20

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_R1_LLegF)
// Flinch from a hit on the left leg from the left. Also played when a part of the left leg or arm breaks.
short sq_idx_BloodBoss_Bi_R1_LLegL;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_R1_LLegL, char_script_BloodBoss, "BloodBoss_Bi_R1_LLegL", sq_idx_BloodBoss_Bi_R1_LLegL) // FUNCTION: SHH 0x10956f50

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_R1_LLegL) // FUNCTION: SHH 0x10956fa0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_LLeg_R";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_R1_LLegL) // FUNCTION: SHH 0x10956fd0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegL, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10957070
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegL, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10957090


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegL, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109570c0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_R1_LLegL, char_script_BloodBoss) // FUNCTION: SHH 0x109570e0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_R1_LLegL)
// Flinch from a hit on the left leg from the right, then back to idle. The clip is the one named LLeg_L.
short sq_idx_BloodBoss_Bi_R1_LLegR;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_R1_LLegR, char_script_BloodBoss, "BloodBoss_Bi_R1_LLegR", sq_idx_BloodBoss_Bi_R1_LLegR) // FUNCTION: SHH 0x10957110

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_R1_LLegR) // FUNCTION: SHH 0x10957160
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_LLeg_L";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_R1_LLegR) // FUNCTION: SHH 0x10957190
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10957230
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10957250


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegR, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10957280
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_R1_LLegR, char_script_BloodBoss) // FUNCTION: SHH 0x109572a0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_R1_LLegR)
// Flinch from a level 1 hit on the left leg from behind, then back to idle.
short sq_idx_BloodBoss_Bi_R1_LLegB;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_R1_LLegB, char_script_BloodBoss, "BloodBoss_Bi_R1_LLegB", sq_idx_BloodBoss_Bi_R1_LLegB) // FUNCTION: SHH 0x109572d0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_R1_LLegB) // FUNCTION: SHH 0x10957320
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_LLeg_B";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_R1_LLegB) // FUNCTION: SHH 0x10957350
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegB, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109573f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegB, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10957410


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegB, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10957440
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_R1_LLegB, char_script_BloodBoss) // FUNCTION: SHH 0x10957460

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_R1_LLegB)
// Flinch from a level 1 hit on the right leg from the front, then back to idle.
short sq_idx_BloodBoss_Bi_R1_RLegF;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_R1_RLegF, char_script_BloodBoss, "BloodBoss_Bi_R1_RLegF", sq_idx_BloodBoss_Bi_R1_RLegF) // FUNCTION: SHH 0x10957490

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_R1_RLegF) // FUNCTION: SHH 0x109574e0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_RLeg_F";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_R1_RLegF) // FUNCTION: SHH 0x10957510
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegF, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109575b0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegF, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x109575d0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegF, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10957600
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_R1_RLegF, char_script_BloodBoss) // FUNCTION: SHH 0x10957620

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_R1_RLegF)
// Flinch from a hit on the right leg from the left, then back to idle. The clip is the one named RLeg_R.
short sq_idx_BloodBoss_Bi_R1_RLegL;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_R1_RLegL, char_script_BloodBoss, "BloodBoss_Bi_R1_RLegL", sq_idx_BloodBoss_Bi_R1_RLegL) // FUNCTION: SHH 0x10957650

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_R1_RLegL) // FUNCTION: SHH 0x109576a0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_RLeg_R";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_R1_RLegL) // FUNCTION: SHH 0x109576d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegL, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10957770
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegL, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10957790


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegL, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109577c0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_R1_RLegL, char_script_BloodBoss) // FUNCTION: SHH 0x109577e0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_R1_RLegL)
// Flinch from a hit on the right leg from the right. Also played when a part of the right leg or arm breaks.
short sq_idx_BloodBoss_Bi_R1_RLegR;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_R1_RLegR, char_script_BloodBoss, "BloodBoss_Bi_R1_RLegR", sq_idx_BloodBoss_Bi_R1_RLegR) // FUNCTION: SHH 0x10957810

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_R1_RLegR) // FUNCTION: SHH 0x10957860
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_RLeg_L";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_R1_RLegR) // FUNCTION: SHH 0x10957890
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10957930
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10957950


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegR, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10957980
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_R1_RLegR, char_script_BloodBoss) // FUNCTION: SHH 0x109579a0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_R1_RLegR)
// Flinch from a level 1 hit on the right leg from behind, then back to idle.
short sq_idx_BloodBoss_Bi_R1_RLegB;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_R1_RLegB, char_script_BloodBoss, "BloodBoss_Bi_R1_RLegB", sq_idx_BloodBoss_Bi_R1_RLegB) // FUNCTION: SHH 0x109579d0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_R1_RLegB) // FUNCTION: SHH 0x10957a20
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_RLeg_B";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_R1_RLegB) // FUNCTION: SHH 0x10957a50
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegB, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10957af0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegB, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10957b10


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegB, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10957b40
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_R1_RLegB, char_script_BloodBoss) // FUNCTION: SHH 0x10957b60

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_R1_RLegB)
// The two-legged boss goes down into its stun. Frame 31 breaks any part of the legs that is still whole.
short sq_idx_BloodBoss_Bi_TransToStun;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss, "BloodBoss_Bi_TransToStun", sq_idx_BloodBoss_Bi_TransToStun) // FUNCTION: SHH 0x10957b90

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_TransToStun) // FUNCTION: SHH 0x10957be0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_TransToStun";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_TransToStun) // FUNCTION: SHH 0x10957c10
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10957d90
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), int ctr = 0; bool bArmsBroken = false; for (int i = 4; i <= 7; i++) { if (c.BiBodyPartsBroken[i]) { ctr++; } } if (ctr == 4) { bArmsBroken = true; } ctr = 0; bool bLegsBroken = false; for (int i = 0; i <= 3; i++) { if (c.BiBodyPartsBroken[i]) { ctr++; } } if (ctr == 4) { bLegsBroken = true; } if ((bLegsBroken && bArmsBroken) || (bArmsBroken && c.bChestFBroke)) { TAnimatedCameraPotentialPathSet pathSet(c.Bi_TransToStunShowBack_CAM); c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, 0.0f, 0.0f, false, ITP_LINEAR); c.AnimCam_Play(pathSet); } c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10957db0








































	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AnimCam_Stop(); c.ClearImmunity(0); c.Immunity(99, 0.0f, 0.0f, 0, true, 0x10000000); int ctr = 0; int iNumBrokeNeeded = 8; for (int i = 0; i < iNumBrokeNeeded; i++) { if (c.BiBodyPartsBroken[i]) { ctr++; } } if (ctr >= iNumBrokeNeeded) { c.ResetCamera(0.0f); }) // FUNCTION: SHH 0x10957f30




















	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.rStartStunTime = TGO::GetTotalElapsedGameTime(); c.Blend(sq_idx_BloodBoss_Bi_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10957fe0



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss, TFrameRangeCondition condition(0, 30, -1), ) // FUNCTION: SHH 0x10958020
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss, TFrameRangeCondition condition(31, 31, 0), if (!c.BiBodyPartsBroken[0]) { c.BiBodyPartsBroken[0] = true; GetWoundManager()->WoundCharacter(c.GetOwner(), 0x100000, TIDStringLiteral("PipeDamage"), TIDStringLiteral("bind_leftUpLeg")); } if (!c.BiBodyPartsBroken[1]) { c.BiBodyPartsBroken[1] = true; GetWoundManager()->WoundCharacter(c.GetOwner(), 0x200000, TIDStringLiteral("PipeDamage"), TIDStringLiteral("bind_leftLeg")); } if (!c.BiBodyPartsBroken[2]) { c.BiBodyPartsBroken[2] = true; GetWoundManager()->WoundCharacter(c.GetOwner(), 0x10000, TIDStringLiteral("PipeDamage"), TIDStringLiteral("bind_rightUpLeg")); } if (!c.BiBodyPartsBroken[3]) { c.BiBodyPartsBroken[3] = true; GetWoundManager()->WoundCharacter(c.GetOwner(), 0x20000, TIDStringLiteral("PipeDamage"), TIDStringLiteral("bind_rightLeg")); } c.CurSequence_SetCategory(_sqcat_low, true, -1);) // FUNCTION: SHH 0x10958040
























	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss, TFrameRangeCondition condition(32, -1, -1), ) // FUNCTION: SHH 0x10958460
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss) // FUNCTION: SHH 0x10958480

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_TransToStun)
// Stunned loop on two legs. Shows the pry prompt while the boss can be pried and its target is near.
short sq_idx_BloodBoss_Bi_Stunned;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_Stunned, char_script_BloodBoss, "BloodBoss_Bi_Stunned", sq_idx_BloodBoss_Bi_Stunned) // FUNCTION: SHH 0x109584b0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_Stunned) // FUNCTION: SHH 0x10958500
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_StunnedIdle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_Stunned) // FUNCTION: SHH 0x10958560




















	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Stunned, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109585e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Stunned, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10958600
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_Stunned, char_script_BloodBoss) // FUNCTION: SHH 0x10958620
	if (c.bBipedCanPry && c.Target_DistanceWithin(120.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_Stunned)
// Gets up when the two-legged stun has run out, immune to damage. Also starts the fight at level start.
short sq_idx_BloodBoss_Bi_TransFromStun;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_TransFromStun, char_script_BloodBoss, "BloodBoss_Bi_TransFromStun", sq_idx_BloodBoss_Bi_TransFromStun) // FUNCTION: SHH 0x10958690

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_TransFromStun) // FUNCTION: SHH 0x109586e0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_StunTransToIdle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_TransFromStun) // FUNCTION: SHH 0x10958710
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109587f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);

		c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10958810
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10958850


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10958870


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109588a0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_TransFromStun, char_script_BloodBoss) // FUNCTION: SHH 0x109588c0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_TransFromStun)
// Gets up early from the two-legged stun, after enough arm parts broke. Immune to damage meanwhile.
short sq_idx_BloodBoss_Bi_TransFromStun_Two;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_TransFromStun_Two, char_script_BloodBoss, "BloodBoss_Bi_TransFromStun_Two", sq_idx_BloodBoss_Bi_TransFromStun_Two) // FUNCTION: SHH 0x109588f0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_TransFromStun_Two) // FUNCTION: SHH 0x10958940
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_StunTransToIdle2";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_TransFromStun_Two) // FUNCTION: SHH 0x10958970
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun_Two, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10958a50
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun_Two, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);

		c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10958a70
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun_Two, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10958ab0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun_Two, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10958ad0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun_Two, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10958b00
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_TransFromStun_Two, char_script_BloodBoss) // FUNCTION: SHH 0x10958b20

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_TransFromStun_Two)
// Hit from the front during the two-legged stun, then back to the stunned loop. Keeps the pry prompt updated.
short sq_idx_BloodBoss_Bi_StunHitFront;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_StunHitFront, char_script_BloodBoss, "BloodBoss_Bi_StunHitFront", sq_idx_BloodBoss_Bi_StunHitFront) // FUNCTION: SHH 0x10958b50

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_StunHitFront) // FUNCTION: SHH 0x10958ba0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_Stun_F";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_StunHitFront) // FUNCTION: SHH 0x10958bf0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitFront, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10958c90
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitFront, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Bi_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10958cb0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitFront, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10958ce0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_StunHitFront, char_script_BloodBoss) // FUNCTION: SHH 0x10958d00
	if (c.bBipedCanPry && c.Target_DistanceWithin(120.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_StunHitFront)
// Hit from the left during the two-legged stun, then back to the stunned loop. Keeps the pry prompt updated.
short sq_idx_BloodBoss_Bi_StunHitLeft;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_StunHitLeft, char_script_BloodBoss, "BloodBoss_Bi_StunHitLeft", sq_idx_BloodBoss_Bi_StunHitLeft) // FUNCTION: SHH 0x10958d70

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_StunHitLeft) // FUNCTION: SHH 0x10958dc0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_Stun_R";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_StunHitLeft) // FUNCTION: SHH 0x10958e10
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitLeft, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10958eb0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitLeft, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Bi_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10958ed0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitLeft, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10958f00
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_StunHitLeft, char_script_BloodBoss) // FUNCTION: SHH 0x10958f20
	if (c.bBipedCanPry && c.Target_DistanceWithin(120.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_StunHitLeft)
// Hit from the right during the two-legged stun, then back to the stunned loop. Updates the pry prompt.
short sq_idx_BloodBoss_Bi_StunHitRight;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_StunHitRight, char_script_BloodBoss, "BloodBoss_Bi_StunHitRight", sq_idx_BloodBoss_Bi_StunHitRight) // FUNCTION: SHH 0x10958f90

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_StunHitRight) // FUNCTION: SHH 0x10958fe0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_Stun_L";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_StunHitRight) // FUNCTION: SHH 0x10959030
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitRight, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109590d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitRight, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Bi_Stunned, 0, 10, false);) // FUNCTION: SHH 0x109590f0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitRight, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10959120
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_StunHitRight, char_script_BloodBoss) // FUNCTION: SHH 0x10959140
	if (c.bBipedCanPry && c.Target_DistanceWithin(120.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_StunHitRight)
// Hit from behind during the two-legged stun, then back to the stunned loop. Updates the pry prompt.
short sq_idx_BloodBoss_Bi_StunHitBack;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_StunHitBack, char_script_BloodBoss, "BloodBoss_Bi_StunHitBack", sq_idx_BloodBoss_Bi_StunHitBack) // FUNCTION: SHH 0x109591b0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_StunHitBack) // FUNCTION: SHH 0x10959200
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_Stun_B";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_StunHitBack) // FUNCTION: SHH 0x10959250
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitBack, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109592f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitBack, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Bi_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10959310


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitBack, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10959340
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_StunHitBack, char_script_BloodBoss) // FUNCTION: SHH 0x10959360
	if (c.bBipedCanPry && c.Target_DistanceWithin(120.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_StunHitBack)
// Hit from above during the two-legged stun, then back to the stunned loop. Updates the pry prompt.
short sq_idx_BloodBoss_Bi_StunHitTop;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_StunHitTop, char_script_BloodBoss, "BloodBoss_Bi_StunHitTop", sq_idx_BloodBoss_Bi_StunHitTop) // FUNCTION: SHH 0x109593d0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_StunHitTop) // FUNCTION: SHH 0x10959420
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_Stun_Top";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_StunHitTop) // FUNCTION: SHH 0x10959470
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitTop, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10959510
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitTop, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Bi_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10959530


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitTop, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10959560
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_StunHitTop, char_script_BloodBoss) // FUNCTION: SHH 0x10959580
	if (c.bBipedCanPry && c.Target_DistanceWithin(120.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_StunHitTop)




// Four-legged boss flinches from a level 1 hit from the front. The state then picks the next sequence.
short sq_idx_BloodBoss_Quad_R1_F;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R1_F, char_script_BloodBoss, "BloodBoss_Quad_R1_F", sq_idx_BloodBoss_Quad_R1_F) // FUNCTION: SHH 0x109595f0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R1_F) // FUNCTION: SHH 0x10959640
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_F";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R1_F) // FUNCTION: SHH 0x10959680
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_F, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10959720
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_F, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10959740


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_F, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10959770
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R1_F, char_script_BloodBoss) // FUNCTION: SHH 0x10959790

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R1_F)
// Four-legged flinch from a level 1 hit from the left. The clip it plays is the one named for the right.
short sq_idx_BloodBoss_Quad_R1_L;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R1_L, char_script_BloodBoss, "BloodBoss_Quad_R1_L", sq_idx_BloodBoss_Quad_R1_L) // FUNCTION: SHH 0x109597c0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R1_L) // FUNCTION: SHH 0x10959810
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_R";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R1_L) // FUNCTION: SHH 0x10959850
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_L, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109598f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_L, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10959910


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_L, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10959940
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R1_L, char_script_BloodBoss) // FUNCTION: SHH 0x10959960

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R1_L)
// Four-legged flinch from a level 1 hit from the right. The clip it plays is the one named for the left.
short sq_idx_BloodBoss_Quad_R1_R;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R1_R, char_script_BloodBoss, "BloodBoss_Quad_R1_R", sq_idx_BloodBoss_Quad_R1_R) // FUNCTION: SHH 0x10959990

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R1_R) // FUNCTION: SHH 0x109599e0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_L";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R1_R) // FUNCTION: SHH 0x10959a20
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_R, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10959ac0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_R, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10959ae0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_R, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10959b10
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R1_R, char_script_BloodBoss) // FUNCTION: SHH 0x10959b30

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R1_R)
// Four-legged flinch from a level 1 hit from behind. The state then picks the next sequence.
short sq_idx_BloodBoss_Quad_R1_B;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R1_B, char_script_BloodBoss, "BloodBoss_Quad_R1_B", sq_idx_BloodBoss_Quad_R1_B) // FUNCTION: SHH 0x10959b60

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R1_B) // FUNCTION: SHH 0x10959bb0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_B";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R1_B) // FUNCTION: SHH 0x10959bf0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_B, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10959c90
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_B, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10959cb0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_B, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10959ce0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R1_B, char_script_BloodBoss) // FUNCTION: SHH 0x10959d00

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R1_B)
// Four-legged flinch from a level 1 hit from above. The state then picks the next sequence.
short sq_idx_BloodBoss_Quad_R1_T;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R1_T, char_script_BloodBoss, "BloodBoss_Quad_R1_T", sq_idx_BloodBoss_Quad_R1_T) // FUNCTION: SHH 0x10959d30

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R1_T) // FUNCTION: SHH 0x10959d80
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_Top";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R1_T) // FUNCTION: SHH 0x10959dc0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_T, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10959e60
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_T, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10959e80


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_T, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10959eb0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R1_T, char_script_BloodBoss) // FUNCTION: SHH 0x10959ed0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R1_T)
// Four-legged reaction to a level 2 upward hit from the front. Plays a clip named for level 1.
short sq_idx_BloodBoss_Quad_R2_FUp;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R2_FUp, char_script_BloodBoss, "BloodBoss_Quad_R2_FUp", sq_idx_BloodBoss_Quad_R2_FUp) // FUNCTION: SHH 0x10959f00

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R2_FUp) // FUNCTION: SHH 0x10959f50
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_Fup";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R2_FUp) // FUNCTION: SHH 0x10959f90
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R2_FUp, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095a030
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R2_FUp, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1095a050


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R2_FUp, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095a080
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R2_FUp, char_script_BloodBoss) // FUNCTION: SHH 0x1095a0a0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R2_FUp)
// Four-legged reaction to a level 2 downward hit from the front. Plays a clip named for level 1.
short sq_idx_BloodBoss_Quad_R2_FDn;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R2_FDn, char_script_BloodBoss, "BloodBoss_Quad_R2_FDn", sq_idx_BloodBoss_Quad_R2_FDn) // FUNCTION: SHH 0x1095a0d0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R2_FDn) // FUNCTION: SHH 0x1095a120
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_Fdn";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R2_FDn) // FUNCTION: SHH 0x1095a160
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R2_FDn, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095a200
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R2_FDn, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1095a220


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R2_FDn, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095a250
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R2_FDn, char_script_BloodBoss) // FUNCTION: SHH 0x1095a270

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R2_FDn)
// Four-legged flinch from a level 1 hit from the front left. The state then picks the next sequence.
short sq_idx_BloodBoss_Quad_R1_FLt;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R1_FLt, char_script_BloodBoss, "BloodBoss_Quad_R1_FLt", sq_idx_BloodBoss_Quad_R1_FLt) // FUNCTION: SHH 0x1095a2a0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R1_FLt) // FUNCTION: SHH 0x1095a2f0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_FL";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R1_FLt) // FUNCTION: SHH 0x1095a330
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_FLt, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095a3d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_FLt, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1095a3f0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_FLt, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095a420
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R1_FLt, char_script_BloodBoss) // FUNCTION: SHH 0x1095a440

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R1_FLt)
// Four-legged flinch from a level 1 hit from the front right. The state then picks the next sequence.
short sq_idx_BloodBoss_Quad_R1_FRt;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R1_FRt, char_script_BloodBoss, "BloodBoss_Quad_R1_FRt", sq_idx_BloodBoss_Quad_R1_FRt) // FUNCTION: SHH 0x1095a470

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R1_FRt) // FUNCTION: SHH 0x1095a4c0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_FR";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R1_FRt) // FUNCTION: SHH 0x1095a500
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_FRt, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095a5a0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_FRt, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1095a5c0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_FRt, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095a5f0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R1_FRt, char_script_BloodBoss) // FUNCTION: SHH 0x1095a610

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R1_FRt)
// Four-legged reaction to a level 3 hit from the front. Plays the clip named for level 2.
short sq_idx_BloodBoss_Quad_R3_F;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R3_F, char_script_BloodBoss, "BloodBoss_Quad_R3_F", sq_idx_BloodBoss_Quad_R3_F) // FUNCTION: SHH 0x1095a640

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R3_F) // FUNCTION: SHH 0x1095a690
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R2_F";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R3_F) // FUNCTION: SHH 0x1095a6c0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R3_F, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095a760
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R3_F, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1095a780


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R3_F, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095a7b0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R3_F, char_script_BloodBoss) // FUNCTION: SHH 0x1095a7d0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R3_F)
// Flinch of the boss on the ceiling, immune to further damage meanwhile. It keeps hanging on afterwards.
short sq_idx_BloodBoss_Quad_Ceiling_R1_Top;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Ceiling_R1_Top, char_script_BloodBoss, "BloodBoss_Quad_Ceiling_R1_Top", sq_idx_BloodBoss_Quad_Ceiling_R1_Top) // FUNCTION: SHH 0x1095a800

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Ceiling_R1_Top) // FUNCTION: SHH 0x1095a850
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_Ceiling_R1_Top";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Ceiling_R1_Top) // FUNCTION: SHH 0x1095a880
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_R1_Top, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095a960
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_R1_Top, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1095a980


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_R1_Top, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.EnableInvertedGravity(false);) // FUNCTION: SHH 0x1095a9c0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_R1_Top, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1095a9f0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_R1_Top, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095aa20
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Ceiling_R1_Top, char_script_BloodBoss) // FUNCTION: SHH 0x1095aa40

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Ceiling_R1_Top)
// The boss falls off the ceiling, back on the ground from frame 95 on, and goes into the stunned loop.
short sq_idx_BloodBoss_Quad_CeilingFallToStun;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss, "BloodBoss_Quad_CeilingFallToStun", sq_idx_BloodBoss_Quad_CeilingFallToStun) // FUNCTION: SHH 0x1095aa70

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_CeilingFallToStun) // FUNCTION: SHH 0x1095aac0
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_falling);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_Steamed";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_CeilingFallToStun) // FUNCTION: SHH 0x1095ab10
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095ac90
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1095acb0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f); c.ClearImmunity(0); c.Immunity(99, 0.0f, 0.0f, 0, true, 0x10000000);) // FUNCTION: SHH 0x1095acf0





	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.rStartStunTime = TGO::GetTotalElapsedGameTime(); c.Blend(sq_idx_BloodBoss_Quad_Stunned, 0, 10, false);) // FUNCTION: SHH 0x1095ad40



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss, TFrameRangeCondition condition(49, 94, -1), ) // FUNCTION: SHH 0x1095ad80
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss, TFrameRangeCondition condition(95, 95, 0), c.SetQuadOnCeiling(false); c.Phys_ScaleMyGravity(0.0f);) // FUNCTION: SHH 0x1095ada0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss, TFrameRangeCondition condition(96, -1, -1), ) // FUNCTION: SHH 0x1095add0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss) // FUNCTION: SHH 0x1095adf0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_CeilingFallToStun)
// Steam makes the boss fall off the ceiling. It then goes into the stunned loop and the stun state.
short sq_idx_BloodBoss_Quad_CeilingSteamFall;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss, "BloodBoss_Quad_CeilingSteamFall", sq_idx_BloodBoss_Quad_CeilingSteamFall) // FUNCTION: SHH 0x1095ae20

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_CeilingSteamFall) // FUNCTION: SHH 0x1095ae70
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_Steamed";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_CeilingSteamFall) // FUNCTION: SHH 0x1095aea0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095b020
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1095b040


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Immunity(99, 0.0f, 0.0f, 0, true, 0x10000000);) // FUNCTION: SHH 0x1095b080



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.rStartStunTime = TGO::GetTotalElapsedGameTime(); c.Blend(sq_idx_BloodBoss_Quad_Stunned, 0, 10, false); c.SwitchState(11, true);) // FUNCTION: SHH 0x1095b0c0




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss, TFrameRangeCondition condition(0, 98, -1), ) // FUNCTION: SHH 0x1095b110
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss, TFrameRangeCondition condition(99, 99, 0), c.SetQuadOnCeiling(false);) // FUNCTION: SHH 0x1095b130

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss, TFrameRangeCondition condition(100, -1, -1), ) // FUNCTION: SHH 0x1095b150
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss) // FUNCTION: SHH 0x1095b170

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_CeilingSteamFall)
// The boss knocks itself out with its wall charge, then goes into the stunned loop and the stun state.
short sq_idx_BloodBoss_Quad_ChargeKnockOut;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_ChargeKnockOut, char_script_BloodBoss, "BloodBoss_Quad_ChargeKnockOut", sq_idx_BloodBoss_Quad_ChargeKnockOut) // FUNCTION: SHH 0x1095b1a0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_ChargeKnockOut) // FUNCTION: SHH 0x1095b1f0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_WallCharge_Suc";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_ChargeKnockOut) // FUNCTION: SHH 0x1095b220
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeKnockOut, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095b2e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeKnockOut, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SetStickToGround(true); c.Phys_ScaleMyGravity(1.0f);) // FUNCTION: SHH 0x1095b300



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeKnockOut, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Trans(sq_idx_BloodBoss_Quad_Stunned, 0, 0, 0.0f, false);

		c.SwitchState(11, true);) // FUNCTION: SHH 0x1095b330
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeKnockOut, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095b380
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_ChargeKnockOut, char_script_BloodBoss) // FUNCTION: SHH 0x1095b3a0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_ChargeKnockOut)



// The four-legged boss collapses into its stun, immune to damage, and goes on to the stunned loop.
short sq_idx_BloodBoss_Quad_TransToStun;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_TransToStun, char_script_BloodBoss, "BloodBoss_Quad_TransToStun", sq_idx_BloodBoss_Quad_TransToStun) // FUNCTION: SHH 0x1095b3d0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_TransToStun) // FUNCTION: SHH 0x1095b420
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_TransToStun";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_TransToStun) // FUNCTION: SHH 0x1095b460
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransToStun, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095b540
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1095b560


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Immunity(99, 0.0f, 0.0f, 0, true, 0x10000000);) // FUNCTION: SHH 0x1095b5a0



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.rStartStunTime = TGO::GetTotalElapsedGameTime(); c.Blend(sq_idx_BloodBoss_Quad_Stunned, 0, 10, false);) // FUNCTION: SHH 0x1095b5e0



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransToStun, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095b620
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_TransToStun, char_script_BloodBoss) // FUNCTION: SHH 0x1095b640

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_TransToStun)
// Stunned loop on four legs. Makes the boss the player's target and shows a prompt while its target is near.
short sq_idx_BloodBoss_Quad_Stunned;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Stunned, char_script_BloodBoss, "BloodBoss_Quad_Stunned", sq_idx_BloodBoss_Quad_Stunned) // FUNCTION: SHH 0x1095b670

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Stunned) // FUNCTION: SHH 0x1095b6c0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_StunnedIdle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Stunned) // FUNCTION: SHH 0x1095b720
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Stunned, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095b7c0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Stunned, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), TScriptCharacter* pPlayer = c.GetScriptCharacter(c.Get_PlayerID()); if (pPlayer != 0) { pPlayer->Target_FindProspects(); pPlayer->Target_FindCharacterProspects(); pPlayer->stalkTarget = c.GetMyID(); }) // FUNCTION: SHH 0x1095b7e0









	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Stunned, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095b840
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Stunned, char_script_BloodBoss) // FUNCTION: SHH 0x1095b860
	if (c.Target_DistanceWithin(120.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Stunned)
// Gets up from the four-legged stun, immune to damage, then may head for a wall climb or a side position.
short sq_idx_BloodBoss_Quad_TransFromStun;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_TransFromStun, char_script_BloodBoss, "BloodBoss_Quad_TransFromStun", sq_idx_BloodBoss_Quad_TransFromStun) // FUNCTION: SHH 0x1095b8c0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_TransFromStun) // FUNCTION: SHH 0x1095b910
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_StunTransToIdle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_TransFromStun) // FUNCTION: SHH 0x1095b950
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransFromStun, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095ba30
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransFromStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Hud_UntriggerStrugglePrompt();

		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1095ba50
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransFromStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x1095ba90


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransFromStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1095bab0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransFromStun, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095bae0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_TransFromStun, char_script_BloodBoss) // FUNCTION: SHH 0x1095bb00

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_TransFromStun)
// Hit during the four-legged stun, then back to the stunned loop. Shows the prompt while its target is near.
short sq_idx_BloodBoss_Quad_R1_StunShake;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R1_StunShake, char_script_BloodBoss, "BloodBoss_Quad_R1_StunShake", sq_idx_BloodBoss_Quad_R1_StunShake) // FUNCTION: SHH 0x1095bb30

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R1_StunShake) // FUNCTION: SHH 0x1095bb80
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_StunShake";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R1_StunShake) // FUNCTION: SHH 0x1095bbd0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_StunShake, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095bc70
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_StunShake, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_Stunned, 0, 10, false);) // FUNCTION: SHH 0x1095bc90


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_StunShake, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095bcc0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R1_StunShake, char_script_BloodBoss) // FUNCTION: SHH 0x1095bce0
	if (c.Target_DistanceWithin(120.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R1_StunShake)
