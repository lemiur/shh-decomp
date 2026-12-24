// SHV_Alex_SeqDialogue.cpp
#include "SHV_AlexCharacter.h"
#include "AutoGenCharSeq.h"
// Declared ahead of its definition in retail: its .bss order shows it (the Xbox 360 build agrees). The form is inferred.
namespace seq_AL_C_M_LookDownHold_namespace { struct seq_AL_C_M_LookDownHold; }


// Dialogue idle: Alex leans left. Loops until another sequence replaces it.
short sq_idx_AL_Idle;
SCRIPT_SEQUENCE(seq_AL_Idle, char_script_Alex, "AL_Idle", sq_idx_AL_Idle) // FUNCTION: SHH 0x108dcbf0

SCRIPT_SEQUENCE_INIT(seq_AL_Idle) // FUNCTION: SHH 0x108dcc40
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "alx_dialog_leftlean_idle";

SCRIPT_SEQUENCE_EVENTS(seq_AL_Idle) // FUNCTION: SHH 0x108dcc70

	SCRIPT_SEQUENCE_EVENT(seq_AL_Idle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108dccf0
	SCRIPT_SEQUENCE_EVENT(seq_AL_Idle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108dcd10
SCRIPT_SEQUENCE_TICK(seq_AL_Idle, char_script_Alex) // FUNCTION: SHH 0x108dcd30

SCRIPT_SEQUENCE_INSTANCE(seq_AL_Idle)


// Dialogue idle: Alex leans right. Loops until another sequence replaces it.
short sq_idx_AR_Idle;
SCRIPT_SEQUENCE(seq_AR_Idle, char_script_Alex, "AR_Idle", sq_idx_AR_Idle) // FUNCTION: SHH 0x108dcd60

SCRIPT_SEQUENCE_INIT(seq_AR_Idle) // FUNCTION: SHH 0x108dcdb0
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "alx_dialog_rightlean_idle";

SCRIPT_SEQUENCE_EVENTS(seq_AR_Idle) // FUNCTION: SHH 0x108dcde0

	SCRIPT_SEQUENCE_EVENT(seq_AR_Idle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108dce60
	SCRIPT_SEQUENCE_EVENT(seq_AR_Idle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108dce80
SCRIPT_SEQUENCE_TICK(seq_AR_Idle, char_script_Alex) // FUNCTION: SHH 0x108dcea0

SCRIPT_SEQUENCE_INSTANCE(seq_AR_Idle)



// Short shift of Alex's weight from the right lean to the left lean, ending in the left-lean idle.
short sq_idx_AR_Trans_AL_Short;
SCRIPT_SEQUENCE(seq_AR_Trans_AL_Short, char_script_Alex, "AR_Trans_AL_Short", sq_idx_AR_Trans_AL_Short) // FUNCTION: SHH 0x108dced0

SCRIPT_SEQUENCE_INIT(seq_AR_Trans_AL_Short) // FUNCTION: SHH 0x108dcf20
	m_animName = "alx_rlntolln_trans_short";

SCRIPT_SEQUENCE_EVENTS(seq_AR_Trans_AL_Short) // FUNCTION: SHH 0x108dcf40
	SCRIPT_SEQUENCE_EVENT(seq_AR_Trans_AL_Short, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108dcfe0
	SCRIPT_SEQUENCE_EVENT(seq_AR_Trans_AL_Short, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) // FUNCTION: SHH 0x108dd000


	SCRIPT_SEQUENCE_EVENT(seq_AR_Trans_AL_Short, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108dd030
SCRIPT_SEQUENCE_TICK(seq_AR_Trans_AL_Short, char_script_Alex) // FUNCTION: SHH 0x108dd050

SCRIPT_SEQUENCE_INSTANCE(seq_AR_Trans_AL_Short)


// Longer version of the shift from the right lean to the left lean, also ending in the left-lean idle.
short sq_idx_AR_Trans_AL_Long;
SCRIPT_SEQUENCE(seq_AR_Trans_AL_Long, char_script_Alex, "AR_Trans_AL_Long", sq_idx_AR_Trans_AL_Long) // FUNCTION: SHH 0x108dd080

SCRIPT_SEQUENCE_INIT(seq_AR_Trans_AL_Long) // FUNCTION: SHH 0x108dd0d0
	m_animName = "alx_rlntolln_trans_long";

SCRIPT_SEQUENCE_EVENTS(seq_AR_Trans_AL_Long) // FUNCTION: SHH 0x108dd0f0
	SCRIPT_SEQUENCE_EVENT(seq_AR_Trans_AL_Long, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108dd190
	SCRIPT_SEQUENCE_EVENT(seq_AR_Trans_AL_Long, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) // FUNCTION: SHH 0x108dd1b0


	SCRIPT_SEQUENCE_EVENT(seq_AR_Trans_AL_Long, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108dd1e0
SCRIPT_SEQUENCE_TICK(seq_AR_Trans_AL_Long, char_script_Alex) // FUNCTION: SHH 0x108dd200

SCRIPT_SEQUENCE_INSTANCE(seq_AR_Trans_AL_Long)


// Short shift of Alex's weight from the left lean to the right lean, ending in the right-lean idle.
short sq_idx_AL_Trans_AR_Short;
SCRIPT_SEQUENCE(seq_AL_Trans_AR_Short, char_script_Alex, "AL_Trans_AR_Short", sq_idx_AL_Trans_AR_Short) // FUNCTION: SHH 0x108dd230

SCRIPT_SEQUENCE_INIT(seq_AL_Trans_AR_Short) // FUNCTION: SHH 0x108dd280
	m_animName = "alx_llntorln_trans_short";

SCRIPT_SEQUENCE_EVENTS(seq_AL_Trans_AR_Short) // FUNCTION: SHH 0x108dd2a0
	SCRIPT_SEQUENCE_EVENT(seq_AL_Trans_AR_Short, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108dd340
	SCRIPT_SEQUENCE_EVENT(seq_AL_Trans_AR_Short, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) // FUNCTION: SHH 0x108dd360


	SCRIPT_SEQUENCE_EVENT(seq_AL_Trans_AR_Short, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108dd390
SCRIPT_SEQUENCE_TICK(seq_AL_Trans_AR_Short, char_script_Alex) // FUNCTION: SHH 0x108dd3b0

SCRIPT_SEQUENCE_INSTANCE(seq_AL_Trans_AR_Short)


// Longer version of the shift from the left lean to the right lean, also ending in the right-lean idle.
short sq_idx_AL_Trans_AR_Long;
SCRIPT_SEQUENCE(seq_AL_Trans_AR_Long, char_script_Alex, "AL_Trans_AR_Long", sq_idx_AL_Trans_AR_Long) // FUNCTION: SHH 0x108dd3e0

SCRIPT_SEQUENCE_INIT(seq_AL_Trans_AR_Long) // FUNCTION: SHH 0x108dd430
	m_animName = "alx_llntorln_trans_long";

SCRIPT_SEQUENCE_EVENTS(seq_AL_Trans_AR_Long) // FUNCTION: SHH 0x108dd450
	SCRIPT_SEQUENCE_EVENT(seq_AL_Trans_AR_Long, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108dd4f0
	SCRIPT_SEQUENCE_EVENT(seq_AL_Trans_AR_Long, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) // FUNCTION: SHH 0x108dd510


	SCRIPT_SEQUENCE_EVENT(seq_AL_Trans_AR_Long, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108dd540
SCRIPT_SEQUENCE_TICK(seq_AL_Trans_AR_Long, char_script_Alex) // FUNCTION: SHH 0x108dd560

SCRIPT_SEQUENCE_INSTANCE(seq_AL_Trans_AR_Long)











































// Dialogue gestures for the right lean, one per line. In the names, A, C and B mean aggressive, casual and
// regular; M and S mean medium and subtle. Each plays its clip once and blends back to the right-lean idle.
short sq_idx_AR_A_M_BowShrugPalmsOut;
SCRIPT_SEQUENCE(seq_AR_A_M_BowShrugPalmsOut, char_script_Alex, "AR_A_M_BowShrugPalmsOut", sq_idx_AR_A_M_BowShrugPalmsOut) SCRIPT_SEQUENCE_INIT(seq_AR_A_M_BowShrugPalmsOut) m_animName = "alx_rln_agg_medm_bowshrgpalmsout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_A_M_BowShrugPalmsOut) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_BowShrugPalmsOut, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_BowShrugPalmsOut, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_A_M_BowShrugPalmsOut, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_A_M_BowShrugPalmsOut) short sq_idx_AR_A_M_HandsForward; // FUNCTION: SHH 0x108dd590 // FUNCTION: SHH 0x108dd5e0 // FUNCTION: SHH 0x108dd610 // FUNCTION: SHH 0x108dd670 // FUNCTION: SHH 0x108dd690 // FUNCTION: SHH 0x108dd6c0
SCRIPT_SEQUENCE(seq_AR_A_M_HandsForward, char_script_Alex, "AR_A_M_HandsForward", sq_idx_AR_A_M_HandsForward) SCRIPT_SEQUENCE_INIT(seq_AR_A_M_HandsForward) m_animName = "alx_rln_agg_medm_hndsfwd"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_A_M_HandsForward) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_HandsForward, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_HandsForward, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_A_M_HandsForward, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_A_M_HandsForward) short sq_idx_AR_A_M_PalmsOutHeadShake; // FUNCTION: SHH 0x108dd6f0 // FUNCTION: SHH 0x108dd740 // FUNCTION: SHH 0x108dd770 // FUNCTION: SHH 0x108dd7d0 // FUNCTION: SHH 0x108dd7f0 // FUNCTION: SHH 0x108dd820
SCRIPT_SEQUENCE(seq_AR_A_M_PalmsOutHeadShake, char_script_Alex, "AR_A_M_PalmsOutHeadShake", sq_idx_AR_A_M_PalmsOutHeadShake) SCRIPT_SEQUENCE_INIT(seq_AR_A_M_PalmsOutHeadShake) m_animName = "alx_rln_agg_medm_palmsout_hdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_A_M_PalmsOutHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_PalmsOutHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_PalmsOutHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_A_M_PalmsOutHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_A_M_PalmsOutHeadShake) short sq_idx_AR_A_M_PointScold; // FUNCTION: SHH 0x108dd850 // FUNCTION: SHH 0x108dd8a0 // FUNCTION: SHH 0x108dd8d0 // FUNCTION: SHH 0x108dd930 // FUNCTION: SHH 0x108dd950 // FUNCTION: SHH 0x108dd980
SCRIPT_SEQUENCE(seq_AR_A_M_PointScold, char_script_Alex, "AR_A_M_PointScold", sq_idx_AR_A_M_PointScold) SCRIPT_SEQUENCE_INIT(seq_AR_A_M_PointScold) m_animName = "alx_rln_agg_medm_pointscold"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_A_M_PointScold) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_PointScold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_PointScold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_A_M_PointScold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_A_M_PointScold) short sq_idx_AR_A_M_Shrug; // FUNCTION: SHH 0x108dd9b0 // FUNCTION: SHH 0x108dda00 // FUNCTION: SHH 0x108dda30 // FUNCTION: SHH 0x108dda90 // FUNCTION: SHH 0x108ddab0 // FUNCTION: SHH 0x108ddae0
SCRIPT_SEQUENCE(seq_AR_A_M_Shrug, char_script_Alex, "AR_A_M_Shrug", sq_idx_AR_A_M_Shrug) SCRIPT_SEQUENCE_INIT(seq_AR_A_M_Shrug) m_animName = "alx_rln_agg_medm_shrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_A_M_Shrug) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_Shrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_Shrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_A_M_Shrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_A_M_Shrug) short sq_idx_AR_A_M_ShrugPalmsOut; // FUNCTION: SHH 0x108ddb10 // FUNCTION: SHH 0x108ddb60 // FUNCTION: SHH 0x108ddb90 // FUNCTION: SHH 0x108ddbf0 // FUNCTION: SHH 0x108ddc10 // FUNCTION: SHH 0x108ddc40
SCRIPT_SEQUENCE(seq_AR_A_M_ShrugPalmsOut, char_script_Alex, "AR_A_M_ShrugPalmsOut", sq_idx_AR_A_M_ShrugPalmsOut) SCRIPT_SEQUENCE_INIT(seq_AR_A_M_ShrugPalmsOut) m_animName = "alx_rln_agg_medm_shrppalmsout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_A_M_ShrugPalmsOut) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_ShrugPalmsOut, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_ShrugPalmsOut, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_A_M_ShrugPalmsOut, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_A_M_ShrugPalmsOut) short sq_idx_AR_A_S_HandsForward; // FUNCTION: SHH 0x108ddc70 // FUNCTION: SHH 0x108ddcc0 // FUNCTION: SHH 0x108ddcf0 // FUNCTION: SHH 0x108ddd50 // FUNCTION: SHH 0x108ddd70 // FUNCTION: SHH 0x108ddda0
SCRIPT_SEQUENCE(seq_AR_A_S_HandsForward, char_script_Alex, "AR_A_S_HandsForward", sq_idx_AR_A_S_HandsForward) SCRIPT_SEQUENCE_INIT(seq_AR_A_S_HandsForward) m_animName = "alx_rln_agg_subt_hndsfwd"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_A_S_HandsForward) SCRIPT_SEQUENCE_EVENT(seq_AR_A_S_HandsForward, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_A_S_HandsForward, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_A_S_HandsForward, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_A_S_HandsForward) short sq_idx_AR_C_M_PalmsShrugNod; // FUNCTION: SHH 0x108dddd0 // FUNCTION: SHH 0x108dde20 // FUNCTION: SHH 0x108dde50 // FUNCTION: SHH 0x108ddeb0 // FUNCTION: SHH 0x108dded0 // FUNCTION: SHH 0x108ddf00
SCRIPT_SEQUENCE(seq_AR_C_M_PalmsShrugNod, char_script_Alex, "AR_C_M_PalmsShrugNod", sq_idx_AR_C_M_PalmsShrugNod) SCRIPT_SEQUENCE_INIT(seq_AR_C_M_PalmsShrugNod) m_animName = "alx_rln_cas_medm_dblpalmshrgnod"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_M_PalmsShrugNod) SCRIPT_SEQUENCE_EVENT(seq_AR_C_M_PalmsShrugNod, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_M_PalmsShrugNod, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_M_PalmsShrugNod, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_M_PalmsShrugNod) short sq_idx_AR_C_M_HeadTiltHold; // FUNCTION: SHH 0x108ddf30 // FUNCTION: SHH 0x108ddf80 // FUNCTION: SHH 0x108ddfb0 // FUNCTION: SHH 0x108de010 // FUNCTION: SHH 0x108de030 // FUNCTION: SHH 0x108de060
SCRIPT_SEQUENCE(seq_AR_C_M_HeadTiltHold, char_script_Alex, "AR_C_M_HeadTiltHold", sq_idx_AR_C_M_HeadTiltHold) SCRIPT_SEQUENCE_INIT(seq_AR_C_M_HeadTiltHold) m_animName = "alx_rln_cas_medm_hdtiltrhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_M_HeadTiltHold) SCRIPT_SEQUENCE_EVENT(seq_AR_C_M_HeadTiltHold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_M_HeadTiltHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_M_HeadTiltHold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_M_HeadTiltHold) short sq_idx_AR_C_M_LookDownHold; // FUNCTION: SHH 0x108de090 // FUNCTION: SHH 0x108de0e0 // FUNCTION: SHH 0x108de110 // FUNCTION: SHH 0x108de170 // FUNCTION: SHH 0x108de190 // FUNCTION: SHH 0x108de1c0
SCRIPT_SEQUENCE(seq_AR_C_M_LookDownHold, char_script_Alex, "AR_C_M_LookDownHold", sq_idx_AR_C_M_LookDownHold) SCRIPT_SEQUENCE_INIT(seq_AR_C_M_LookDownHold) m_animName = "alx_rln_cas_medm_lkdwnnodhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_M_LookDownHold) SCRIPT_SEQUENCE_EVENT(seq_AR_C_M_LookDownHold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_M_LookDownHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_M_LookDownHold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_M_LookDownHold) short sq_idx_AR_C_M_PalmUpDblBeat; // FUNCTION: SHH 0x108de1f0 // FUNCTION: SHH 0x108de240 // FUNCTION: SHH 0x108de270 // FUNCTION: SHH 0x108de2d0 // FUNCTION: SHH 0x108de2f0 // FUNCTION: SHH 0x108de320
SCRIPT_SEQUENCE(seq_AR_C_M_PalmUpDblBeat, char_script_Alex, "AR_C_M_PalmUpDblBeat", sq_idx_AR_C_M_PalmUpDblBeat) SCRIPT_SEQUENCE_INIT(seq_AR_C_M_PalmUpDblBeat) m_animName = "alx_rln_cas_medm_palmupdblbeat"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_M_PalmUpDblBeat) SCRIPT_SEQUENCE_EVENT(seq_AR_C_M_PalmUpDblBeat, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_M_PalmUpDblBeat, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_M_PalmUpDblBeat, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_M_PalmUpDblBeat) short sq_idx_AR_C_S_HeadBobble; // FUNCTION: SHH 0x108de350 // FUNCTION: SHH 0x108de3a0 // FUNCTION: SHH 0x108de3d0 // FUNCTION: SHH 0x108de430 // FUNCTION: SHH 0x108de450 // FUNCTION: SHH 0x108de480
SCRIPT_SEQUENCE(seq_AR_C_S_HeadBobble, char_script_Alex, "AR_C_S_HeadBobble", sq_idx_AR_C_S_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadBobble) m_animName = "alx_rln_cas_subt_hdbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadBobble) short sq_idx_AR_C_S_HeadBobbleVar; // FUNCTION: SHH 0x108de4b0 // FUNCTION: SHH 0x108de500 // FUNCTION: SHH 0x108de530 // FUNCTION: SHH 0x108de590 // FUNCTION: SHH 0x108de5b0 // FUNCTION: SHH 0x108de5e0
SCRIPT_SEQUENCE(seq_AR_C_S_HeadBobbleVar, char_script_Alex, "AR_C_S_HeadBobbleVar", sq_idx_AR_C_S_HeadBobbleVar) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadBobbleVar) m_animName = "alx_rln_cas_subt_hdbble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadBobbleVar, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadBobbleVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadBobbleVar, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadBobbleVar) short sq_idx_AR_C_S_HeadDownShakeShrug; // FUNCTION: SHH 0x108de610 // FUNCTION: SHH 0x108de660 // FUNCTION: SHH 0x108de690 // FUNCTION: SHH 0x108de6f0 // FUNCTION: SHH 0x108de710 // FUNCTION: SHH 0x108de740
SCRIPT_SEQUENCE(seq_AR_C_S_HeadDownShakeShrug, char_script_Alex, "AR_C_S_HeadDownShakeShrug", sq_idx_AR_C_S_HeadDownShakeShrug) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadDownShakeShrug) m_animName = "alx_rln_cas_subt_hddwnrshkeshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadDownShakeShrug) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadDownShakeShrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadDownShakeShrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadDownShakeShrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadDownShakeShrug) short sq_idx_AR_C_S_HeadNodBobble; // FUNCTION: SHH 0x108de770 // FUNCTION: SHH 0x108de7c0 // FUNCTION: SHH 0x108de7f0 // FUNCTION: SHH 0x108de850 // FUNCTION: SHH 0x108de870 // FUNCTION: SHH 0x108de8a0
SCRIPT_SEQUENCE(seq_AR_C_S_HeadNodBobble, char_script_Alex, "AR_C_S_HeadNodBobble", sq_idx_AR_C_S_HeadNodBobble) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadNodBobble) m_animName = "alx_rln_cas_subt_hdnodbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadNodBobble) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadNodBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadNodBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadNodBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadNodBobble) short sq_idx_AR_C_S_HeadShake; // FUNCTION: SHH 0x108de8d0 // FUNCTION: SHH 0x108de920 // FUNCTION: SHH 0x108de950 // FUNCTION: SHH 0x108de9b0 // FUNCTION: SHH 0x108de9d0 // FUNCTION: SHH 0x108dea00
SCRIPT_SEQUENCE(seq_AR_C_S_HeadShake, char_script_Alex, "AR_C_S_HeadShake", sq_idx_AR_C_S_HeadShake) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadShake) m_animName = "alx_rln_cas_subt_hdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadShake) short sq_idx_AR_C_S_HeadTiltBobble; // FUNCTION: SHH 0x108dea30 // FUNCTION: SHH 0x108dea80 // FUNCTION: SHH 0x108deab0 // FUNCTION: SHH 0x108deb10 // FUNCTION: SHH 0x108deb30 // FUNCTION: SHH 0x108deb60
SCRIPT_SEQUENCE(seq_AR_C_S_HeadTiltBobble, char_script_Alex, "AR_C_S_HeadTiltBobble", sq_idx_AR_C_S_HeadTiltBobble) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadTiltBobble) m_animName = "alx_rln_cas_subt_hdtiltbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadTiltBobble) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadTiltBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadTiltBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadTiltBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadTiltBobble) short sq_idx_AR_C_S_HeadTiltBobbleVar; // FUNCTION: SHH 0x108deb90 // FUNCTION: SHH 0x108debe0 // FUNCTION: SHH 0x108dec10 // FUNCTION: SHH 0x108dec70 // FUNCTION: SHH 0x108dec90 // FUNCTION: SHH 0x108decc0
SCRIPT_SEQUENCE(seq_AR_C_S_HeadTiltBobbleVar, char_script_Alex, "AR_C_S_HeadTiltBobbleVar", sq_idx_AR_C_S_HeadTiltBobbleVar) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadTiltBobbleVar) m_animName = "alx_rln_cas_subt_hdtiltbble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadTiltBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadTiltBobbleVar, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadTiltBobbleVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadTiltBobbleVar, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadTiltBobbleVar) short sq_idx_AR_C_S_HeadTiltHold; // FUNCTION: SHH 0x108decf0 // FUNCTION: SHH 0x108ded40 // FUNCTION: SHH 0x108ded70 // FUNCTION: SHH 0x108dedd0 // FUNCTION: SHH 0x108dedf0 // FUNCTION: SHH 0x108dee20
SCRIPT_SEQUENCE(seq_AR_C_S_HeadTiltHold, char_script_Alex, "AR_C_S_HeadTiltHold", sq_idx_AR_C_S_HeadTiltHold) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadTiltHold) m_animName = "alx_rln_cas_subt_hdtilthld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadTiltHold) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadTiltHold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadTiltHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadTiltHold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadTiltHold) short sq_idx_AR_C_S_LookHeadShake; // FUNCTION: SHH 0x108dee50 // FUNCTION: SHH 0x108deea0 // FUNCTION: SHH 0x108deed0 // FUNCTION: SHH 0x108def30 // FUNCTION: SHH 0x108def50 // FUNCTION: SHH 0x108def80
SCRIPT_SEQUENCE(seq_AR_C_S_LookHeadShake, char_script_Alex, "AR_C_S_LookHeadShake", sq_idx_AR_C_S_LookHeadShake) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_LookHeadShake) m_animName = "alx_rln_cas_subt_lklhdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_LookHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_LookHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_LookHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_LookHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_LookHeadShake) short sq_idx_AR_C_S_PalmOut; // FUNCTION: SHH 0x108defb0 // FUNCTION: SHH 0x108df000 // FUNCTION: SHH 0x108df030 // FUNCTION: SHH 0x108df090 // FUNCTION: SHH 0x108df0b0 // FUNCTION: SHH 0x108df0e0
SCRIPT_SEQUENCE(seq_AR_C_S_PalmOut, char_script_Alex, "AR_C_S_PalmOut", sq_idx_AR_C_S_PalmOut) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_PalmOut) m_animName = "alx_rln_cas_subt_palmout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_PalmOut) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_PalmOut, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_PalmOut, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_PalmOut, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_PalmOut) short sq_idx_AR_C_S_PalmsOut; // FUNCTION: SHH 0x108df110 // FUNCTION: SHH 0x108df160 // FUNCTION: SHH 0x108df190 // FUNCTION: SHH 0x108df1f0 // FUNCTION: SHH 0x108df210 // FUNCTION: SHH 0x108df240
SCRIPT_SEQUENCE(seq_AR_C_S_PalmsOut, char_script_Alex, "AR_C_S_PalmsOut", sq_idx_AR_C_S_PalmsOut) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_PalmsOut) m_animName = "alx_rln_cas_subt_palmsout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_PalmsOut) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_PalmsOut, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_PalmsOut, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_PalmsOut, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_PalmsOut) short sq_idx_AR_C_S_PalmsOutLeanBack; // FUNCTION: SHH 0x108df270 // FUNCTION: SHH 0x108df2c0 // FUNCTION: SHH 0x108df2f0 // FUNCTION: SHH 0x108df350 // FUNCTION: SHH 0x108df370 // FUNCTION: SHH 0x108df3a0
SCRIPT_SEQUENCE(seq_AR_C_S_PalmsOutLeanBack, char_script_Alex, "AR_C_S_PalmsOutLeanBack", sq_idx_AR_C_S_PalmsOutLeanBack) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_PalmsOutLeanBack) m_animName = "alx_rln_cas_subt_palmsoutlnbckhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_PalmsOutLeanBack) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_PalmsOutLeanBack, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_PalmsOutLeanBack, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_PalmsOutLeanBack, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_PalmsOutLeanBack) short sq_idx_AR_C_S_PalmsShrug; // FUNCTION: SHH 0x108df3d0 // FUNCTION: SHH 0x108df420 // FUNCTION: SHH 0x108df450 // FUNCTION: SHH 0x108df4b0 // FUNCTION: SHH 0x108df4d0 // FUNCTION: SHH 0x108df500
SCRIPT_SEQUENCE(seq_AR_C_S_PalmsShrug, char_script_Alex, "AR_C_S_PalmsShrug", sq_idx_AR_C_S_PalmsShrug) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_PalmsShrug) m_animName = "alx_rln_cas_subt_palmsshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_PalmsShrug) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_PalmsShrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_PalmsShrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_PalmsShrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_PalmsShrug) short sq_idx_AR_C_S_NodDownUp; // FUNCTION: SHH 0x108df530 // FUNCTION: SHH 0x108df580 // FUNCTION: SHH 0x108df5b0 // FUNCTION: SHH 0x108df610 // FUNCTION: SHH 0x108df630 // FUNCTION: SHH 0x108df660
SCRIPT_SEQUENCE(seq_AR_C_S_NodDownUp, char_script_Alex, "AR_C_S_NodDownUp", sq_idx_AR_C_S_NodDownUp) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_NodDownUp) m_animName = "alx_rln_cas_subt_singhdnoddwnup"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_NodDownUp) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_NodDownUp, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_NodDownUp, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_NodDownUp, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_NodDownUp) short sq_idx_AR_C_S_NodDownUpVar; // FUNCTION: SHH 0x108df690 // FUNCTION: SHH 0x108df6e0 // FUNCTION: SHH 0x108df710 // FUNCTION: SHH 0x108df770 // FUNCTION: SHH 0x108df790 // FUNCTION: SHH 0x108df7c0
SCRIPT_SEQUENCE(seq_AR_C_S_NodDownUpVar, char_script_Alex, "AR_C_S_NodDownUpVar", sq_idx_AR_C_S_NodDownUpVar) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_NodDownUpVar) m_animName = "alx_rln_cas_subt_singhdnoddwnup1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_NodDownUpVar) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_NodDownUpVar, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_NodDownUpVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_NodDownUpVar, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_NodDownUpVar) short sq_idx_AR_C_S_NodUpDown; // FUNCTION: SHH 0x108df7f0 // FUNCTION: SHH 0x108df840 // FUNCTION: SHH 0x108df870 // FUNCTION: SHH 0x108df8d0 // FUNCTION: SHH 0x108df8f0 // FUNCTION: SHH 0x108df920
SCRIPT_SEQUENCE(seq_AR_C_S_NodUpDown, char_script_Alex, "AR_C_S_NodUpDown", sq_idx_AR_C_S_NodUpDown) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_NodUpDown) m_animName = "alx_rln_cas_subt_singhdnodupdwn"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_NodUpDown) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_NodUpDown, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_NodUpDown, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_NodUpDown, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_NodUpDown) short sq_idx_AR_C_S_SingleHeadShake; // FUNCTION: SHH 0x108df950 // FUNCTION: SHH 0x108df9a0 // FUNCTION: SHH 0x108df9d0 // FUNCTION: SHH 0x108dfa30 // FUNCTION: SHH 0x108dfa50 // FUNCTION: SHH 0x108dfa80
SCRIPT_SEQUENCE(seq_AR_C_S_SingleHeadShake, char_script_Alex, "AR_C_S_SingleHeadShake", sq_idx_AR_C_S_SingleHeadShake) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_SingleHeadShake) m_animName = "alx_rln_cas_subt_singhdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_SingleHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_SingleHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_SingleHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_SingleHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_SingleHeadShake) short sq_idx_AR_B_M_ArmsShrugHeadBobble; // FUNCTION: SHH 0x108dfab0 // FUNCTION: SHH 0x108dfb00 // FUNCTION: SHH 0x108dfb30 // FUNCTION: SHH 0x108dfb90 // FUNCTION: SHH 0x108dfbb0 // FUNCTION: SHH 0x108dfbe0
SCRIPT_SEQUENCE(seq_AR_B_M_ArmsShrugHeadBobble, char_script_Alex, "AR_B_M_ArmsShrugHeadBobble", sq_idx_AR_B_M_ArmsShrugHeadBobble) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_ArmsShrugHeadBobble) m_animName = "alx_rln_reg_medm_armsshrghdbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_ArmsShrugHeadBobble) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_ArmsShrugHeadBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_ArmsShrugHeadBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_ArmsShrugHeadBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_ArmsShrugHeadBobble) short sq_idx_AR_B_M_LookAround; // FUNCTION: SHH 0x108dfc10 // FUNCTION: SHH 0x108dfc60 // FUNCTION: SHH 0x108dfc90 // FUNCTION: SHH 0x108dfcf0 // FUNCTION: SHH 0x108dfd10 // FUNCTION: SHH 0x108dfd40
SCRIPT_SEQUENCE(seq_AR_B_M_LookAround, char_script_Alex, "AR_B_M_LookAround", sq_idx_AR_B_M_LookAround) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_LookAround) m_animName = "alx_rln_reg_medm_lkarnd"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_LookAround) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_LookAround, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_LookAround, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_LookAround, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_LookAround) short sq_idx_AR_B_M_LookAroundShrug; // FUNCTION: SHH 0x108dfd70 // FUNCTION: SHH 0x108dfdc0 // FUNCTION: SHH 0x108dfdf0 // FUNCTION: SHH 0x108dfe50 // FUNCTION: SHH 0x108dfe70 // FUNCTION: SHH 0x108dfea0
SCRIPT_SEQUENCE(seq_AR_B_M_LookAroundShrug, char_script_Alex, "AR_B_M_LookAroundShrug", sq_idx_AR_B_M_LookAroundShrug) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_LookAroundShrug) m_animName = "alx_rln_reg_medm_lkarndshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_LookAroundShrug) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_LookAroundShrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_LookAroundShrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_LookAroundShrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_LookAroundShrug) short sq_idx_AR_B_M_LookL_Shrug_LookR; // FUNCTION: SHH 0x108dfed0 // FUNCTION: SHH 0x108dff20 // FUNCTION: SHH 0x108dff50 // FUNCTION: SHH 0x108dffb0 // FUNCTION: SHH 0x108dffd0 // FUNCTION: SHH 0x108e0000
SCRIPT_SEQUENCE(seq_AR_B_M_LookL_Shrug_LookR, char_script_Alex, "AR_B_M_LookL_Shrug_LookR", sq_idx_AR_B_M_LookL_Shrug_LookR) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_LookL_Shrug_LookR) m_animName = "alx_rln_reg_medm_lklshrglkr"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_LookL_Shrug_LookR) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_LookL_Shrug_LookR, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_LookL_Shrug_LookR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_LookL_Shrug_LookR, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_LookL_Shrug_LookR) short sq_idx_AR_B_M_PalmsOutHeadBobble; // FUNCTION: SHH 0x108e0030 // FUNCTION: SHH 0x108e0080 // FUNCTION: SHH 0x108e00b0 // FUNCTION: SHH 0x108e0110 // FUNCTION: SHH 0x108e0130 // FUNCTION: SHH 0x108e0160
SCRIPT_SEQUENCE(seq_AR_B_M_PalmsOutHeadBobble, char_script_Alex, "AR_B_M_PalmsOutHeadBobble", sq_idx_AR_B_M_PalmsOutHeadBobble) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_PalmsOutHeadBobble) m_animName = "alx_rln_reg_medm_palmsout_hdbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_PalmsOutHeadBobble) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_PalmsOutHeadBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_PalmsOutHeadBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_PalmsOutHeadBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_PalmsOutHeadBobble) short sq_idx_AR_B_M_PalmsOutLeanIn; // FUNCTION: SHH 0x108e0190 // FUNCTION: SHH 0x108e01e0 // FUNCTION: SHH 0x108e0210 // FUNCTION: SHH 0x108e0270 // FUNCTION: SHH 0x108e0290 // FUNCTION: SHH 0x108e02c0
SCRIPT_SEQUENCE(seq_AR_B_M_PalmsOutLeanIn, char_script_Alex, "AR_B_M_PalmsOutLeanIn", sq_idx_AR_B_M_PalmsOutLeanIn) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_PalmsOutLeanIn) m_animName = "alx_rln_reg_medm_palmsoutleanin"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_PalmsOutLeanIn) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_PalmsOutLeanIn, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_PalmsOutLeanIn, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_PalmsOutLeanIn, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_PalmsOutLeanIn) short sq_idx_AR_B_M_PalmsUpHeadShake; // FUNCTION: SHH 0x108e02f0 // FUNCTION: SHH 0x108e0340 // FUNCTION: SHH 0x108e0370 // FUNCTION: SHH 0x108e03d0 // FUNCTION: SHH 0x108e03f0 // FUNCTION: SHH 0x108e0420
SCRIPT_SEQUENCE(seq_AR_B_M_PalmsUpHeadShake, char_script_Alex, "AR_B_M_PalmsUpHeadShake", sq_idx_AR_B_M_PalmsUpHeadShake) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_PalmsUpHeadShake) m_animName = "alx_rln_reg_medm_palmsuphdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_PalmsUpHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_PalmsUpHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_PalmsUpHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_PalmsUpHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_PalmsUpHeadShake) short sq_idx_AR_B_M_ShoulderShrugHeadShake; // FUNCTION: SHH 0x108e0450 // FUNCTION: SHH 0x108e04a0 // FUNCTION: SHH 0x108e04d0 // FUNCTION: SHH 0x108e0530 // FUNCTION: SHH 0x108e0550 // FUNCTION: SHH 0x108e0580
SCRIPT_SEQUENCE(seq_AR_B_M_ShoulderShrugHeadShake, char_script_Alex, "AR_B_M_ShoulderShrugHeadShake", sq_idx_AR_B_M_ShoulderShrugHeadShake) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_ShoulderShrugHeadShake) m_animName = "alx_rln_reg_medm_shldrshrghdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_ShoulderShrugHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_ShoulderShrugHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_ShoulderShrugHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_ShoulderShrugHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_ShoulderShrugHeadShake) short sq_idx_AR_B_M_Shrug; // FUNCTION: SHH 0x108e05b0 // FUNCTION: SHH 0x108e0600 // FUNCTION: SHH 0x108e0630 // FUNCTION: SHH 0x108e0690 // FUNCTION: SHH 0x108e06b0 // FUNCTION: SHH 0x108e06e0
SCRIPT_SEQUENCE(seq_AR_B_M_Shrug, char_script_Alex, "AR_B_M_Shrug", sq_idx_AR_B_M_Shrug) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_Shrug) m_animName = "alx_rln_reg_medm_shrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_Shrug) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_Shrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_Shrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_Shrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_Shrug) short sq_idx_AR_B_M_ShrugLookDownHeadShake; // FUNCTION: SHH 0x108e0710 // FUNCTION: SHH 0x108e0760 // FUNCTION: SHH 0x108e0790 // FUNCTION: SHH 0x108e07f0 // FUNCTION: SHH 0x108e0810 // FUNCTION: SHH 0x108e0840
SCRIPT_SEQUENCE(seq_AR_B_M_ShrugLookDownHeadShake, char_script_Alex, "AR_B_M_ShrugLookDownHeadShake", sq_idx_AR_B_M_ShrugLookDownHeadShake) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_ShrugLookDownHeadShake) m_animName = "alx_rln_reg_medm_shrglkdwnhdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_ShrugLookDownHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_ShrugLookDownHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_ShrugLookDownHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_ShrugLookDownHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_ShrugLookDownHeadShake) short sq_idx_AR_B_S_LeanBack; // FUNCTION: SHH 0x108e0870 // FUNCTION: SHH 0x108e08c0 // FUNCTION: SHH 0x108e08f0 // FUNCTION: SHH 0x108e0950 // FUNCTION: SHH 0x108e0970 // FUNCTION: SHH 0x108e09a0
SCRIPT_SEQUENCE(seq_AR_B_S_LeanBack, char_script_Alex, "AR_B_S_LeanBack", sq_idx_AR_B_S_LeanBack) SCRIPT_SEQUENCE_INIT(seq_AR_B_S_LeanBack) m_animName = "alx_rln_reg_subt_leanbck"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_S_LeanBack) SCRIPT_SEQUENCE_EVENT(seq_AR_B_S_LeanBack, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_S_LeanBack, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_S_LeanBack, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_S_LeanBack) short sq_idx_AR_B_S_LeanBackVar; // FUNCTION: SHH 0x108e09d0 // FUNCTION: SHH 0x108e0a20 // FUNCTION: SHH 0x108e0a50 // FUNCTION: SHH 0x108e0ab0 // FUNCTION: SHH 0x108e0ad0 // FUNCTION: SHH 0x108e0b00
SCRIPT_SEQUENCE(seq_AR_B_S_LeanBackVar, char_script_Alex, "AR_B_S_LeanBackVar", sq_idx_AR_B_S_LeanBackVar) SCRIPT_SEQUENCE_INIT(seq_AR_B_S_LeanBackVar) m_animName = "alx_rln_reg_subt_leanbck1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_S_LeanBackVar) SCRIPT_SEQUENCE_EVENT(seq_AR_B_S_LeanBackVar, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_S_LeanBackVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_S_LeanBackVar, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_S_LeanBackVar) short sq_idx_AR_C_S_HeadDownHold; // FUNCTION: SHH 0x108e0b30 // FUNCTION: SHH 0x108e0b80 // FUNCTION: SHH 0x108e0bb0 // FUNCTION: SHH 0x108e0c10 // FUNCTION: SHH 0x108e0c30 // FUNCTION: SHH 0x108e0c60
SCRIPT_SEQUENCE(seq_AR_C_S_HeadDownHold, char_script_Alex, "AR_C_S_HeadDownHold", sq_idx_AR_C_S_HeadDownHold) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadDownHold) m_animName = "alx_rln_cas_subt_hddwnhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadDownHold) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadDownHold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadDownHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadDownHold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadDownHold) short sq_idx_AR_C_S_HeadDownShake; // FUNCTION: SHH 0x108e0c90 // FUNCTION: SHH 0x108e0ce0 // FUNCTION: SHH 0x108e0d10 // FUNCTION: SHH 0x108e0d70 // FUNCTION: SHH 0x108e0d90 // FUNCTION: SHH 0x108e0dc0
SCRIPT_SEQUENCE(seq_AR_C_S_HeadDownShake, char_script_Alex, "AR_C_S_HeadDownShake", sq_idx_AR_C_S_HeadDownShake) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadDownShake) m_animName = "alx_rln_cas_subt_hddwnshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadDownShake) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadDownShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadDownShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadDownShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadDownShake) // FUNCTION: SHH 0x108e0df0 // FUNCTION: SHH 0x108e0e40 // FUNCTION: SHH 0x108e0e70 // FUNCTION: SHH 0x108e0ed0 // FUNCTION: SHH 0x108e0ef0 // FUNCTION: SHH 0x108e0f20

// The same dialogue gestures for the left lean, except PalmsShrugNod, which only the right lean has. Each
// blends back to the left-lean idle.
short sq_idx_AL_A_M_BowShrugPalmsOut;
SCRIPT_SEQUENCE(seq_AL_A_M_BowShrugPalmsOut, char_script_Alex, "AL_A_M_BowShrugPalmsOut", sq_idx_AL_A_M_BowShrugPalmsOut) SCRIPT_SEQUENCE_INIT(seq_AL_A_M_BowShrugPalmsOut) m_animName = "alx_lln_agg_medm_bowshrgpalmsout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_A_M_BowShrugPalmsOut) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_BowShrugPalmsOut, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_BowShrugPalmsOut, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_A_M_BowShrugPalmsOut, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_A_M_BowShrugPalmsOut) short sq_idx_AL_A_M_HandsForward; // FUNCTION: SHH 0x108e0f50 // FUNCTION: SHH 0x108e0fa0 // FUNCTION: SHH 0x108e0fd0 // FUNCTION: SHH 0x108e1030 // FUNCTION: SHH 0x108e1050 // FUNCTION: SHH 0x108e1080
SCRIPT_SEQUENCE(seq_AL_A_M_HandsForward, char_script_Alex, "AL_A_M_HandsForward", sq_idx_AL_A_M_HandsForward) SCRIPT_SEQUENCE_INIT(seq_AL_A_M_HandsForward) m_animName = "alx_lln_agg_medm_hndsfwd"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_A_M_HandsForward) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_HandsForward, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_HandsForward, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_A_M_HandsForward, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_A_M_HandsForward) short sq_idx_AL_A_M_PalmsOutHeadShake; // FUNCTION: SHH 0x108e10b0 // FUNCTION: SHH 0x108e1100 // FUNCTION: SHH 0x108e1130 // FUNCTION: SHH 0x108e1190 // FUNCTION: SHH 0x108e11b0 // FUNCTION: SHH 0x108e11e0
SCRIPT_SEQUENCE(seq_AL_A_M_PalmsOutHeadShake, char_script_Alex, "AL_A_M_PalmsOutHeadShake", sq_idx_AL_A_M_PalmsOutHeadShake) SCRIPT_SEQUENCE_INIT(seq_AL_A_M_PalmsOutHeadShake) m_animName = "alx_lln_agg_medm_palmsout_hdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_A_M_PalmsOutHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_PalmsOutHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_PalmsOutHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_A_M_PalmsOutHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_A_M_PalmsOutHeadShake) short sq_idx_AL_A_M_PointScold; // FUNCTION: SHH 0x108e1210 // FUNCTION: SHH 0x108e1260 // FUNCTION: SHH 0x108e1290 // FUNCTION: SHH 0x108e12f0 // FUNCTION: SHH 0x108e1310 // FUNCTION: SHH 0x108e1340
SCRIPT_SEQUENCE(seq_AL_A_M_PointScold, char_script_Alex, "AL_A_M_PointScold", sq_idx_AL_A_M_PointScold) SCRIPT_SEQUENCE_INIT(seq_AL_A_M_PointScold) m_animName = "alx_lln_agg_medm_pointscold"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_A_M_PointScold) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_PointScold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_PointScold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_A_M_PointScold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_A_M_PointScold) short sq_idx_AL_A_M_Shrug; // FUNCTION: SHH 0x108e1370 // FUNCTION: SHH 0x108e13c0 // FUNCTION: SHH 0x108e13f0 // FUNCTION: SHH 0x108e1450 // FUNCTION: SHH 0x108e1470 // FUNCTION: SHH 0x108e14a0
SCRIPT_SEQUENCE(seq_AL_A_M_Shrug, char_script_Alex, "AL_A_M_Shrug", sq_idx_AL_A_M_Shrug) SCRIPT_SEQUENCE_INIT(seq_AL_A_M_Shrug) m_animName = "alx_lln_agg_medm_shrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_A_M_Shrug) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_Shrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_Shrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_A_M_Shrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_A_M_Shrug) short sq_idx_AL_A_M_ShrugPalmsOut; // FUNCTION: SHH 0x108e14d0 // FUNCTION: SHH 0x108e1520 // FUNCTION: SHH 0x108e1550 // FUNCTION: SHH 0x108e15b0 // FUNCTION: SHH 0x108e15d0 // FUNCTION: SHH 0x108e1600
SCRIPT_SEQUENCE(seq_AL_A_M_ShrugPalmsOut, char_script_Alex, "AL_A_M_ShrugPalmsOut", sq_idx_AL_A_M_ShrugPalmsOut) SCRIPT_SEQUENCE_INIT(seq_AL_A_M_ShrugPalmsOut) m_animName = "alx_lln_agg_medm_shrppalmsout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_A_M_ShrugPalmsOut) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_ShrugPalmsOut, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_ShrugPalmsOut, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_A_M_ShrugPalmsOut, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_A_M_ShrugPalmsOut) short sq_idx_AL_A_S_HandsForward; // FUNCTION: SHH 0x108e1630 // FUNCTION: SHH 0x108e1680 // FUNCTION: SHH 0x108e16b0 // FUNCTION: SHH 0x108e1710 // FUNCTION: SHH 0x108e1730 // FUNCTION: SHH 0x108e1760
SCRIPT_SEQUENCE(seq_AL_A_S_HandsForward, char_script_Alex, "AL_A_S_HandsForward", sq_idx_AL_A_S_HandsForward) SCRIPT_SEQUENCE_INIT(seq_AL_A_S_HandsForward) m_animName = "alx_lln_agg_subt_hndsfwd"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_A_S_HandsForward) SCRIPT_SEQUENCE_EVENT(seq_AL_A_S_HandsForward, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_A_S_HandsForward, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_A_S_HandsForward, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_A_S_HandsForward) // FUNCTION: SHH 0x108e1790 // FUNCTION: SHH 0x108e17e0 // FUNCTION: SHH 0x108e1810 // FUNCTION: SHH 0x108e1870 // FUNCTION: SHH 0x108e1890 // FUNCTION: SHH 0x108e18c0
short sq_idx_AL_C_M_HeadTiltHold;
SCRIPT_SEQUENCE(seq_AL_C_M_HeadTiltHold, char_script_Alex, "AL_C_M_HeadTiltHold", sq_idx_AL_C_M_HeadTiltHold) SCRIPT_SEQUENCE_INIT(seq_AL_C_M_HeadTiltHold) m_animName = "alx_lln_cas_medm_hdtiltrhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_M_HeadTiltHold) SCRIPT_SEQUENCE_EVENT(seq_AL_C_M_HeadTiltHold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_M_HeadTiltHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_M_HeadTiltHold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_M_HeadTiltHold) short sq_idx_AL_C_M_LookDownHold; // FUNCTION: SHH 0x108e18f0 // FUNCTION: SHH 0x108e1940 // FUNCTION: SHH 0x108e1970 // FUNCTION: SHH 0x108e19d0 // FUNCTION: SHH 0x108e19f0 // FUNCTION: SHH 0x108e1a20
SCRIPT_SEQUENCE(seq_AL_C_M_LookDownHold, char_script_Alex, "AL_C_M_LookDownHold", sq_idx_AL_C_M_LookDownHold) SCRIPT_SEQUENCE_INIT(seq_AL_C_M_LookDownHold) m_animName = "alx_lln_cas_medm_lkdwnnodhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_M_LookDownHold) SCRIPT_SEQUENCE_EVENT(seq_AL_C_M_LookDownHold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_M_LookDownHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_M_LookDownHold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_M_LookDownHold) short sq_idx_AL_C_M_PalmUpDblBeat; // FUNCTION: SHH 0x108e1a50 // FUNCTION: SHH 0x108e1aa0 // FUNCTION: SHH 0x108e1ad0 // FUNCTION: SHH 0x108e1b30 // FUNCTION: SHH 0x108e1b50 // FUNCTION: SHH 0x108e1b80
SCRIPT_SEQUENCE(seq_AL_C_M_PalmUpDblBeat, char_script_Alex, "AL_C_M_PalmUpDblBeat", sq_idx_AL_C_M_PalmUpDblBeat) SCRIPT_SEQUENCE_INIT(seq_AL_C_M_PalmUpDblBeat) m_animName = "alx_lln_cas_medm_palmupdblbeat"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_M_PalmUpDblBeat) SCRIPT_SEQUENCE_EVENT(seq_AL_C_M_PalmUpDblBeat, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_M_PalmUpDblBeat, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_M_PalmUpDblBeat, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_M_PalmUpDblBeat) short sq_idx_AL_C_S_HeadBobble; // FUNCTION: SHH 0x108e1bb0 // FUNCTION: SHH 0x108e1c00 // FUNCTION: SHH 0x108e1c30 // FUNCTION: SHH 0x108e1c90 // FUNCTION: SHH 0x108e1cb0 // FUNCTION: SHH 0x108e1ce0
SCRIPT_SEQUENCE(seq_AL_C_S_HeadBobble, char_script_Alex, "AL_C_S_HeadBobble", sq_idx_AL_C_S_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadBobble) m_animName = "alx_lln_cas_subt_hdbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadBobble) short sq_idx_AL_C_S_HeadBobbleVar; // FUNCTION: SHH 0x108e1d10 // FUNCTION: SHH 0x108e1d60 // FUNCTION: SHH 0x108e1d90 // FUNCTION: SHH 0x108e1df0 // FUNCTION: SHH 0x108e1e10 // FUNCTION: SHH 0x108e1e40
SCRIPT_SEQUENCE(seq_AL_C_S_HeadBobbleVar, char_script_Alex, "AL_C_S_HeadBobbleVar", sq_idx_AL_C_S_HeadBobbleVar) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadBobbleVar) m_animName = "alx_lln_cas_subt_hdbble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadBobbleVar, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadBobbleVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadBobbleVar, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadBobbleVar) short sq_idx_AL_C_S_HeadDownShakeShrug; // FUNCTION: SHH 0x108e1e70 // FUNCTION: SHH 0x108e1ec0 // FUNCTION: SHH 0x108e1ef0 // FUNCTION: SHH 0x108e1f50 // FUNCTION: SHH 0x108e1f70 // FUNCTION: SHH 0x108e1fa0
SCRIPT_SEQUENCE(seq_AL_C_S_HeadDownShakeShrug, char_script_Alex, "AL_C_S_HeadDownShakeShrug", sq_idx_AL_C_S_HeadDownShakeShrug) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadDownShakeShrug) m_animName = "alx_lln_cas_subt_hddwnrshkeshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadDownShakeShrug) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadDownShakeShrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadDownShakeShrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadDownShakeShrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadDownShakeShrug) short sq_idx_AL_C_S_HeadNodBobble; // FUNCTION: SHH 0x108e1fd0 // FUNCTION: SHH 0x108e2020 // FUNCTION: SHH 0x108e2050 // FUNCTION: SHH 0x108e20b0 // FUNCTION: SHH 0x108e20d0 // FUNCTION: SHH 0x108e2100
SCRIPT_SEQUENCE(seq_AL_C_S_HeadNodBobble, char_script_Alex, "AL_C_S_HeadNodBobble", sq_idx_AL_C_S_HeadNodBobble) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadNodBobble) m_animName = "alx_lln_cas_subt_hdnodbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadNodBobble) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadNodBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadNodBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadNodBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadNodBobble) short sq_idx_AL_C_S_HeadShake; // FUNCTION: SHH 0x108e2130 // FUNCTION: SHH 0x108e2180 // FUNCTION: SHH 0x108e21b0 // FUNCTION: SHH 0x108e2210 // FUNCTION: SHH 0x108e2230 // FUNCTION: SHH 0x108e2260
SCRIPT_SEQUENCE(seq_AL_C_S_HeadShake, char_script_Alex, "AL_C_S_HeadShake", sq_idx_AL_C_S_HeadShake) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadShake) m_animName = "alx_lln_cas_subt_hdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadShake) short sq_idx_AL_C_S_HeadTiltBobble; // FUNCTION: SHH 0x108e2290 // FUNCTION: SHH 0x108e22e0 // FUNCTION: SHH 0x108e2310 // FUNCTION: SHH 0x108e2370 // FUNCTION: SHH 0x108e2390 // FUNCTION: SHH 0x108e23c0
SCRIPT_SEQUENCE(seq_AL_C_S_HeadTiltBobble, char_script_Alex, "AL_C_S_HeadTiltBobble", sq_idx_AL_C_S_HeadTiltBobble) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadTiltBobble) m_animName = "ALX_LLn_Cas_Subt_HdTiltBbl"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadTiltBobble) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadTiltBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadTiltBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadTiltBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadTiltBobble) short sq_idx_AL_C_S_HeadTiltBobbleVar; // FUNCTION: SHH 0x108e23f0 // FUNCTION: SHH 0x108e2440 // FUNCTION: SHH 0x108e2470 // FUNCTION: SHH 0x108e24d0 // FUNCTION: SHH 0x108e24f0 // FUNCTION: SHH 0x108e2520
SCRIPT_SEQUENCE(seq_AL_C_S_HeadTiltBobbleVar, char_script_Alex, "AL_C_S_HeadTiltBobbleVar", sq_idx_AL_C_S_HeadTiltBobbleVar) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadTiltBobbleVar) m_animName = "alx_lln_cas_subt_hdtiltbble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadTiltBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadTiltBobbleVar, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadTiltBobbleVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadTiltBobbleVar, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadTiltBobbleVar) short sq_idx_AL_C_S_HeadTiltHold; // FUNCTION: SHH 0x108e2550 // FUNCTION: SHH 0x108e25a0 // FUNCTION: SHH 0x108e25d0 // FUNCTION: SHH 0x108e2630 // FUNCTION: SHH 0x108e2650 // FUNCTION: SHH 0x108e2680
SCRIPT_SEQUENCE(seq_AL_C_S_HeadTiltHold, char_script_Alex, "AL_C_S_HeadTiltHold", sq_idx_AL_C_S_HeadTiltHold) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadTiltHold) m_animName = "alx_lln_cas_subt_hdtilthld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadTiltHold) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadTiltHold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadTiltHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadTiltHold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadTiltHold) short sq_idx_AL_C_S_LookHeadShake; // FUNCTION: SHH 0x108e26b0 // FUNCTION: SHH 0x108e2700 // FUNCTION: SHH 0x108e2730 // FUNCTION: SHH 0x108e2790 // FUNCTION: SHH 0x108e27b0 // FUNCTION: SHH 0x108e27e0
SCRIPT_SEQUENCE(seq_AL_C_S_LookHeadShake, char_script_Alex, "AL_C_S_LookHeadShake", sq_idx_AL_C_S_LookHeadShake) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_LookHeadShake) m_animName = "alx_lln_cas_subt_lklhdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_LookHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_LookHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_LookHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_LookHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_LookHeadShake) short sq_idx_AL_C_S_PalmOut; // FUNCTION: SHH 0x108e2810 // FUNCTION: SHH 0x108e2860 // FUNCTION: SHH 0x108e2890 // FUNCTION: SHH 0x108e28f0 // FUNCTION: SHH 0x108e2910 // FUNCTION: SHH 0x108e2940
SCRIPT_SEQUENCE(seq_AL_C_S_PalmOut, char_script_Alex, "AL_C_S_PalmOut", sq_idx_AL_C_S_PalmOut) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_PalmOut) m_animName = "alx_lln_cas_subt_palmout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_PalmOut) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_PalmOut, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_PalmOut, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_PalmOut, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_PalmOut) short sq_idx_AL_C_S_PalmsOut; // FUNCTION: SHH 0x108e2970 // FUNCTION: SHH 0x108e29c0 // FUNCTION: SHH 0x108e29f0 // FUNCTION: SHH 0x108e2a50 // FUNCTION: SHH 0x108e2a70 // FUNCTION: SHH 0x108e2aa0
SCRIPT_SEQUENCE(seq_AL_C_S_PalmsOut, char_script_Alex, "AL_C_S_PalmsOut", sq_idx_AL_C_S_PalmsOut) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_PalmsOut) m_animName = "alx_lln_cas_subt_palmsout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_PalmsOut) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_PalmsOut, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_PalmsOut, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_PalmsOut, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_PalmsOut) short sq_idx_AL_C_S_PalmsOutLeanBack; // FUNCTION: SHH 0x108e2ad0 // FUNCTION: SHH 0x108e2b20 // FUNCTION: SHH 0x108e2b50 // FUNCTION: SHH 0x108e2bb0 // FUNCTION: SHH 0x108e2bd0 // FUNCTION: SHH 0x108e2c00
SCRIPT_SEQUENCE(seq_AL_C_S_PalmsOutLeanBack, char_script_Alex, "AL_C_S_PalmsOutLeanBack", sq_idx_AL_C_S_PalmsOutLeanBack) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_PalmsOutLeanBack) m_animName = "alx_lln_cas_subt_palmsoutlnbckhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_PalmsOutLeanBack) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_PalmsOutLeanBack, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_PalmsOutLeanBack, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_PalmsOutLeanBack, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_PalmsOutLeanBack) short sq_idx_AL_C_S_PalmsShrug; // FUNCTION: SHH 0x108e2c30 // FUNCTION: SHH 0x108e2c80 // FUNCTION: SHH 0x108e2cb0 // FUNCTION: SHH 0x108e2d10 // FUNCTION: SHH 0x108e2d30 // FUNCTION: SHH 0x108e2d60
SCRIPT_SEQUENCE(seq_AL_C_S_PalmsShrug, char_script_Alex, "AL_C_S_PalmsShrug", sq_idx_AL_C_S_PalmsShrug) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_PalmsShrug) m_animName = "alx_lln_cas_subt_palmsshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_PalmsShrug) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_PalmsShrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_PalmsShrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_PalmsShrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_PalmsShrug) short sq_idx_AL_C_S_NodDownUp; // FUNCTION: SHH 0x108e2d90 // FUNCTION: SHH 0x108e2de0 // FUNCTION: SHH 0x108e2e10 // FUNCTION: SHH 0x108e2e70 // FUNCTION: SHH 0x108e2e90 // FUNCTION: SHH 0x108e2ec0
SCRIPT_SEQUENCE(seq_AL_C_S_NodDownUp, char_script_Alex, "AL_C_S_NodDownUp", sq_idx_AL_C_S_NodDownUp) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_NodDownUp) m_animName = "alx_lln_cas_subt_singhdnoddwnup"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_NodDownUp) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_NodDownUp, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_NodDownUp, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_NodDownUp, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_NodDownUp) short sq_idx_AL_C_S_NodDownUpVar; // FUNCTION: SHH 0x108e2ef0 // FUNCTION: SHH 0x108e2f40 // FUNCTION: SHH 0x108e2f70 // FUNCTION: SHH 0x108e2fd0 // FUNCTION: SHH 0x108e2ff0 // FUNCTION: SHH 0x108e3020
SCRIPT_SEQUENCE(seq_AL_C_S_NodDownUpVar, char_script_Alex, "AL_C_S_NodDownUpVar", sq_idx_AL_C_S_NodDownUpVar) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_NodDownUpVar) m_animName = "alx_lln_cas_subt_singhdnoddwnup1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_NodDownUpVar) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_NodDownUpVar, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_NodDownUpVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_NodDownUpVar, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_NodDownUpVar) short sq_idx_AL_C_S_NodUpDown; // FUNCTION: SHH 0x108e3050 // FUNCTION: SHH 0x108e30a0 // FUNCTION: SHH 0x108e30d0 // FUNCTION: SHH 0x108e3130 // FUNCTION: SHH 0x108e3150 // FUNCTION: SHH 0x108e3180
SCRIPT_SEQUENCE(seq_AL_C_S_NodUpDown, char_script_Alex, "AL_C_S_NodUpDown", sq_idx_AL_C_S_NodUpDown) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_NodUpDown) m_animName = "alx_lln_cas_subt_singhdnodupdwn"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_NodUpDown) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_NodUpDown, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_NodUpDown, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_NodUpDown, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_NodUpDown) short sq_idx_AL_C_S_SingleHeadShake; // FUNCTION: SHH 0x108e31b0 // FUNCTION: SHH 0x108e3200 // FUNCTION: SHH 0x108e3230 // FUNCTION: SHH 0x108e3290 // FUNCTION: SHH 0x108e32b0 // FUNCTION: SHH 0x108e32e0
SCRIPT_SEQUENCE(seq_AL_C_S_SingleHeadShake, char_script_Alex, "AL_C_S_SingleHeadShake", sq_idx_AL_C_S_SingleHeadShake) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_SingleHeadShake) m_animName = "alx_lln_cas_subt_singhdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_SingleHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_SingleHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_SingleHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_SingleHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_SingleHeadShake) short sq_idx_AL_B_M_ArmsShrugHeadBobble; // FUNCTION: SHH 0x108e3310 // FUNCTION: SHH 0x108e3360 // FUNCTION: SHH 0x108e3390 // FUNCTION: SHH 0x108e33f0 // FUNCTION: SHH 0x108e3410 // FUNCTION: SHH 0x108e3440
SCRIPT_SEQUENCE(seq_AL_B_M_ArmsShrugHeadBobble, char_script_Alex, "AL_B_M_ArmsShrugHeadBobble", sq_idx_AL_B_M_ArmsShrugHeadBobble) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_ArmsShrugHeadBobble) m_animName = "alx_lln_reg_medm_armsshrghdbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_ArmsShrugHeadBobble) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_ArmsShrugHeadBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_ArmsShrugHeadBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_ArmsShrugHeadBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_ArmsShrugHeadBobble) short sq_idx_AL_B_M_LookAround; // FUNCTION: SHH 0x108e3470 // FUNCTION: SHH 0x108e34c0 // FUNCTION: SHH 0x108e34f0 // FUNCTION: SHH 0x108e3550 // FUNCTION: SHH 0x108e3570 // FUNCTION: SHH 0x108e35a0
SCRIPT_SEQUENCE(seq_AL_B_M_LookAround, char_script_Alex, "AL_B_M_LookAround", sq_idx_AL_B_M_LookAround) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_LookAround) m_animName = "alx_lln_reg_medm_lkarnd"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_LookAround) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_LookAround, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_LookAround, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_LookAround, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_LookAround) short sq_idx_AL_B_M_LookAroundShrug; // FUNCTION: SHH 0x108e35d0 // FUNCTION: SHH 0x108e3620 // FUNCTION: SHH 0x108e3650 // FUNCTION: SHH 0x108e36b0 // FUNCTION: SHH 0x108e36d0 // FUNCTION: SHH 0x108e3700
SCRIPT_SEQUENCE(seq_AL_B_M_LookAroundShrug, char_script_Alex, "AL_B_M_LookAroundShrug", sq_idx_AL_B_M_LookAroundShrug) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_LookAroundShrug) m_animName = "alx_lln_reg_medm_lkarndshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_LookAroundShrug) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_LookAroundShrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_LookAroundShrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_LookAroundShrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_LookAroundShrug) short sq_idx_AL_B_M_LookL_Shrug_LookR; // FUNCTION: SHH 0x108e3730 // FUNCTION: SHH 0x108e3780 // FUNCTION: SHH 0x108e37b0 // FUNCTION: SHH 0x108e3810 // FUNCTION: SHH 0x108e3830 // FUNCTION: SHH 0x108e3860
SCRIPT_SEQUENCE(seq_AL_B_M_LookL_Shrug_LookR, char_script_Alex, "AL_B_M_LookL_Shrug_LookR", sq_idx_AL_B_M_LookL_Shrug_LookR) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_LookL_Shrug_LookR) m_animName = "alx_lln_reg_medm_lklshrglkr"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_LookL_Shrug_LookR) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_LookL_Shrug_LookR, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_LookL_Shrug_LookR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_LookL_Shrug_LookR, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_LookL_Shrug_LookR) short sq_idx_AL_B_M_PalmsOutHeadBobble; // FUNCTION: SHH 0x108e3890 // FUNCTION: SHH 0x108e38e0 // FUNCTION: SHH 0x108e3910 // FUNCTION: SHH 0x108e3970 // FUNCTION: SHH 0x108e3990 // FUNCTION: SHH 0x108e39c0
SCRIPT_SEQUENCE(seq_AL_B_M_PalmsOutHeadBobble, char_script_Alex, "AL_B_M_PalmsOutHeadBobble", sq_idx_AL_B_M_PalmsOutHeadBobble) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_PalmsOutHeadBobble) m_animName = "alx_lln_reg_medm_palmsout_hdbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_PalmsOutHeadBobble) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_PalmsOutHeadBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_PalmsOutHeadBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_PalmsOutHeadBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_PalmsOutHeadBobble) short sq_idx_AL_B_M_PalmsOutLeanIn; // FUNCTION: SHH 0x108e39f0 // FUNCTION: SHH 0x108e3a40 // FUNCTION: SHH 0x108e3a70 // FUNCTION: SHH 0x108e3ad0 // FUNCTION: SHH 0x108e3af0 // FUNCTION: SHH 0x108e3b20
SCRIPT_SEQUENCE(seq_AL_B_M_PalmsOutLeanIn, char_script_Alex, "AL_B_M_PalmsOutLeanIn", sq_idx_AL_B_M_PalmsOutLeanIn) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_PalmsOutLeanIn) m_animName = "alx_lln_reg_medm_palmsoutleanin"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_PalmsOutLeanIn) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_PalmsOutLeanIn, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_PalmsOutLeanIn, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_PalmsOutLeanIn, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_PalmsOutLeanIn) short sq_idx_AL_B_M_PalmsUpHeadShake; // FUNCTION: SHH 0x108e3b50 // FUNCTION: SHH 0x108e3ba0 // FUNCTION: SHH 0x108e3bd0 // FUNCTION: SHH 0x108e3c30 // FUNCTION: SHH 0x108e3c50 // FUNCTION: SHH 0x108e3c80
SCRIPT_SEQUENCE(seq_AL_B_M_PalmsUpHeadShake, char_script_Alex, "AL_B_M_PalmsUpHeadShake", sq_idx_AL_B_M_PalmsUpHeadShake) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_PalmsUpHeadShake) m_animName = "alx_lln_reg_medm_palmsuphdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_PalmsUpHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_PalmsUpHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_PalmsUpHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_PalmsUpHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_PalmsUpHeadShake) short sq_idx_AL_B_M_ShoulderShrugHeadShake; // FUNCTION: SHH 0x108e3cb0 // FUNCTION: SHH 0x108e3d00 // FUNCTION: SHH 0x108e3d30 // FUNCTION: SHH 0x108e3d90 // FUNCTION: SHH 0x108e3db0 // FUNCTION: SHH 0x108e3de0
SCRIPT_SEQUENCE(seq_AL_B_M_ShoulderShrugHeadShake, char_script_Alex, "AL_B_M_ShoulderShrugHeadShake", sq_idx_AL_B_M_ShoulderShrugHeadShake) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_ShoulderShrugHeadShake) m_animName = "alx_lln_reg_medm_shldrshrghdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_ShoulderShrugHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_ShoulderShrugHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_ShoulderShrugHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_ShoulderShrugHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_ShoulderShrugHeadShake) short sq_idx_AL_B_M_Shrug; // FUNCTION: SHH 0x108e3e10 // FUNCTION: SHH 0x108e3e60 // FUNCTION: SHH 0x108e3e90 // FUNCTION: SHH 0x108e3ef0 // FUNCTION: SHH 0x108e3f10 // FUNCTION: SHH 0x108e3f40
SCRIPT_SEQUENCE(seq_AL_B_M_Shrug, char_script_Alex, "AL_B_M_Shrug", sq_idx_AL_B_M_Shrug) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_Shrug) m_animName = "alx_lln_reg_medm_shrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_Shrug) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_Shrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_Shrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_Shrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_Shrug) short sq_idx_AL_B_M_ShrugLookDownHeadShake; // FUNCTION: SHH 0x108e3f70 // FUNCTION: SHH 0x108e3fc0 // FUNCTION: SHH 0x108e3ff0 // FUNCTION: SHH 0x108e4050 // FUNCTION: SHH 0x108e4070 // FUNCTION: SHH 0x108e40a0
SCRIPT_SEQUENCE(seq_AL_B_M_ShrugLookDownHeadShake, char_script_Alex, "AL_B_M_ShrugLookDownHeadShake", sq_idx_AL_B_M_ShrugLookDownHeadShake) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_ShrugLookDownHeadShake) m_animName = "alx_lln_reg_medm_shrglkdwnhdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_ShrugLookDownHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_ShrugLookDownHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_ShrugLookDownHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_ShrugLookDownHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_ShrugLookDownHeadShake) short sq_idx_AL_B_S_LeanBack; // FUNCTION: SHH 0x108e40d0 // FUNCTION: SHH 0x108e4120 // FUNCTION: SHH 0x108e4150 // FUNCTION: SHH 0x108e41b0 // FUNCTION: SHH 0x108e41d0 // FUNCTION: SHH 0x108e4200
SCRIPT_SEQUENCE(seq_AL_B_S_LeanBack, char_script_Alex, "AL_B_S_LeanBack", sq_idx_AL_B_S_LeanBack) SCRIPT_SEQUENCE_INIT(seq_AL_B_S_LeanBack) m_animName = "alx_lln_reg_subt_leanbck"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_S_LeanBack) SCRIPT_SEQUENCE_EVENT(seq_AL_B_S_LeanBack, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_S_LeanBack, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_S_LeanBack, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_S_LeanBack) short sq_idx_AL_B_S_LeanBackVar; // FUNCTION: SHH 0x108e4230 // FUNCTION: SHH 0x108e4280 // FUNCTION: SHH 0x108e42b0 // FUNCTION: SHH 0x108e4310 // FUNCTION: SHH 0x108e4330 // FUNCTION: SHH 0x108e4360
SCRIPT_SEQUENCE(seq_AL_B_S_LeanBackVar, char_script_Alex, "AL_B_S_LeanBackVar", sq_idx_AL_B_S_LeanBackVar) SCRIPT_SEQUENCE_INIT(seq_AL_B_S_LeanBackVar) m_animName = "alx_lln_reg_subt_leanbck1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_S_LeanBackVar) SCRIPT_SEQUENCE_EVENT(seq_AL_B_S_LeanBackVar, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_S_LeanBackVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_S_LeanBackVar, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_S_LeanBackVar) short sq_idx_AL_C_S_HeadDownHold; // FUNCTION: SHH 0x108e4390 // FUNCTION: SHH 0x108e43e0 // FUNCTION: SHH 0x108e4410 // FUNCTION: SHH 0x108e4470 // FUNCTION: SHH 0x108e4490 // FUNCTION: SHH 0x108e44c0
SCRIPT_SEQUENCE(seq_AL_C_S_HeadDownHold, char_script_Alex, "AL_C_S_HeadDownHold", sq_idx_AL_C_S_HeadDownHold) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadDownHold) m_animName = "alx_lln_cas_subt_hddwnhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadDownHold) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadDownHold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadDownHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadDownHold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadDownHold) short sq_idx_AL_C_S_HeadDownShake; // FUNCTION: SHH 0x108e44f0 // FUNCTION: SHH 0x108e4540 // FUNCTION: SHH 0x108e4570 // FUNCTION: SHH 0x108e45d0 // FUNCTION: SHH 0x108e45f0 // FUNCTION: SHH 0x108e4620
SCRIPT_SEQUENCE(seq_AL_C_S_HeadDownShake, char_script_Alex, "AL_C_S_HeadDownShake", sq_idx_AL_C_S_HeadDownShake) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadDownShake) m_animName = "alx_lln_cas_subt_hddwnshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadDownShake) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadDownShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadDownShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadDownShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadDownShake) // FUNCTION: SHH 0x108e4650 // FUNCTION: SHH 0x108e46a0 // FUNCTION: SHH 0x108e46d0 // FUNCTION: SHH 0x108e4730 // FUNCTION: SHH 0x108e4750 // FUNCTION: SHH 0x108e4780









// Alex holds the radio, in a loop; the other radio gestures return here. All the radio sequences are fully
// committed, which stops Alex from switching to another state on his own.
short sq_idx_Alex_Radio_Idle;
SCRIPT_SEQUENCE(seq_Alex_Radio_Idle, char_script_Alex, "Alex_Radio_Idle", sq_idx_Alex_Radio_Idle) // FUNCTION: SHH 0x108e47b0

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_Idle) // FUNCTION: SHH 0x108e4800
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "alx_radio_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_Idle) // FUNCTION: SHH 0x108e4830

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_Idle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e48b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_Idle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e48d0
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_Idle, char_script_Alex) // FUNCTION: SHH 0x108e48f0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_Idle)



// Alex raises the radio, then goes into the looping radio idle.
short sq_idx_Alex_Trans_To_Radio;
SCRIPT_SEQUENCE(seq_Alex_Trans_To_Radio, char_script_Alex, "Alex_Trans_To_Radio", sq_idx_Alex_Trans_To_Radio) // FUNCTION: SHH 0x108e4920

SCRIPT_SEQUENCE_INIT(seq_Alex_Trans_To_Radio) // FUNCTION: SHH 0x108e4970
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_transtoradio";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Trans_To_Radio) // FUNCTION: SHH 0x108e49a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Trans_To_Radio, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e4a40
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Trans_To_Radio, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e4a60


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Trans_To_Radio, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e4a90
SCRIPT_SEQUENCE_TICK(seq_Alex_Trans_To_Radio, char_script_Alex) // FUNCTION: SHH 0x108e4ab0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Trans_To_Radio)


// Alex lowers the radio. At the end his normal behavior picks the next sequence.
short sq_idx_Alex_Trans_From_Radio;
SCRIPT_SEQUENCE(seq_Alex_Trans_From_Radio, char_script_Alex, "Alex_Trans_From_Radio", sq_idx_Alex_Trans_From_Radio) // FUNCTION: SHH 0x108e4ae0

SCRIPT_SEQUENCE_INIT(seq_Alex_Trans_From_Radio) // FUNCTION: SHH 0x108e4b30
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_transfromradio";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Trans_From_Radio) // FUNCTION: SHH 0x108e4b60
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Trans_From_Radio, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e4c00
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Trans_From_Radio, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108e4c20



	SCRIPT_SEQUENCE_EVENT(seq_Alex_Trans_From_Radio, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e4c50
SCRIPT_SEQUENCE_TICK(seq_Alex_Trans_From_Radio, char_script_Alex) // FUNCTION: SHH 0x108e4c70

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Trans_From_Radio)


// Radio gesture: Alex bobs his head, then returns to the radio idle.
short sq_idx_Alex_Radio_HeadBobble;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadBobble, char_script_Alex, "Alex_Radio_HeadBobble", sq_idx_Alex_Radio_HeadBobble) // FUNCTION: SHH 0x108e4ca0

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadBobble) // FUNCTION: SHH 0x108e4cf0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_hdbble1";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadBobble) // FUNCTION: SHH 0x108e4d20
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadBobble, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e4dc0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e4de0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadBobble, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e4e10
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadBobble, char_script_Alex) // FUNCTION: SHH 0x108e4e30

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadBobble)


// Radio gesture: Alex shakes his head, then returns to the radio idle.
short sq_idx_Alex_Radio_HeadShake;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadShake, char_script_Alex, "Alex_Radio_HeadShake", sq_idx_Alex_Radio_HeadShake) // FUNCTION: SHH 0x108e4e60

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadShake) // FUNCTION: SHH 0x108e4eb0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_hdshke";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadShake) // FUNCTION: SHH 0x108e4ee0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadShake, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e4f80
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e4fa0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadShake, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e4fd0
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadShake, char_script_Alex) // FUNCTION: SHH 0x108e4ff0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadShake)


// Radio gesture: Alex tilts and bobs his head, then returns to the radio idle.
short sq_idx_Alex_Radio_HeadTiltBobble;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadTiltBobble, char_script_Alex, "Alex_Radio_HeadTiltBobble", sq_idx_Alex_Radio_HeadTiltBobble) // FUNCTION: SHH 0x108e5020

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadTiltBobble) // FUNCTION: SHH 0x108e5070
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_hdtiltbbl";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadTiltBobble) // FUNCTION: SHH 0x108e50a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltBobble, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e5140
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e5160


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltBobble, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e5190
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadTiltBobble, char_script_Alex) // FUNCTION: SHH 0x108e51b0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadTiltBobble)


// Variation of the head tilt with a bob while on the radio, ending in the radio idle.
short sq_idx_Alex_Radio_HeadTiltBobbleVar;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadTiltBobbleVar, char_script_Alex, "Alex_Radio_HeadTiltBobbleVar", sq_idx_Alex_Radio_HeadTiltBobbleVar) // FUNCTION: SHH 0x108e51e0

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadTiltBobbleVar) // FUNCTION: SHH 0x108e5230
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_hdtiltbble1";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadTiltBobbleVar) // FUNCTION: SHH 0x108e5260
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltBobbleVar, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e5300
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltBobbleVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e5320


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltBobbleVar, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e5350
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadTiltBobbleVar, char_script_Alex) // FUNCTION: SHH 0x108e5370

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadTiltBobbleVar)


// Radio gesture: Alex tilts his head and holds it there, then returns to the radio idle.
short sq_idx_Alex_Radio_HeadTiltHold;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadTiltHold, char_script_Alex, "Alex_Radio_HeadTiltHold", sq_idx_Alex_Radio_HeadTiltHold) // FUNCTION: SHH 0x108e53a0

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadTiltHold) // FUNCTION: SHH 0x108e53f0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_hdtilthld";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadTiltHold) // FUNCTION: SHH 0x108e5420
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltHold, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e54c0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e54e0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltHold, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e5510
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadTiltHold, char_script_Alex) // FUNCTION: SHH 0x108e5530

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadTiltHold)


// Radio gesture: Alex tilts his head to the right and holds it there, then returns to the radio idle.
short sq_idx_Alex_Radio_HeadTiltR_Hold;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadTiltR_Hold, char_script_Alex, "Alex_Radio_HeadTiltR_Hold", sq_idx_Alex_Radio_HeadTiltR_Hold) // FUNCTION: SHH 0x108e5560

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadTiltR_Hold) // FUNCTION: SHH 0x108e55b0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_hdtiltrhld";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadTiltR_Hold) // FUNCTION: SHH 0x108e55e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltR_Hold, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e5680
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltR_Hold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e56a0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltR_Hold, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e56d0
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadTiltR_Hold, char_script_Alex) // FUNCTION: SHH 0x108e56f0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadTiltR_Hold)


// Radio gesture: Alex looks around, then returns to the radio idle.
short sq_idx_Alex_Radio_LookAround;
SCRIPT_SEQUENCE(seq_Alex_Radio_LookAround, char_script_Alex, "Alex_Radio_LookAround", sq_idx_Alex_Radio_LookAround) // FUNCTION: SHH 0x108e5720

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_LookAround) // FUNCTION: SHH 0x108e5770
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_lkarnd";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_LookAround) // FUNCTION: SHH 0x108e57a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_LookAround, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e5840
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_LookAround, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e5860


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_LookAround, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e5890
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_LookAround, char_script_Alex) // FUNCTION: SHH 0x108e58b0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_LookAround)


// Radio gesture: Alex looks to the left and shakes his head, then returns to the radio idle.
short sq_idx_Alex_Radio_LookL_HeadShake;
SCRIPT_SEQUENCE(seq_Alex_Radio_LookL_HeadShake, char_script_Alex, "Alex_Radio_LookL_HeadShake", sq_idx_Alex_Radio_LookL_HeadShake) // FUNCTION: SHH 0x108e58e0

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_LookL_HeadShake) // FUNCTION: SHH 0x108e5930
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_lklhdshke";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_LookL_HeadShake) // FUNCTION: SHH 0x108e5960
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_LookL_HeadShake, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e5a00
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_LookL_HeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e5a20


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_LookL_HeadShake, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e5a50
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_LookL_HeadShake, char_script_Alex) // FUNCTION: SHH 0x108e5a70

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_LookL_HeadShake)


// Radio gesture: a single nod, down and then up, before the radio idle resumes.
short sq_idx_Alex_Radio_HeadNodDownUp;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadNodDownUp, char_script_Alex, "Alex_Radio_HeadNodDownUp", sq_idx_Alex_Radio_HeadNodDownUp) // FUNCTION: SHH 0x108e5aa0

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadNodDownUp) // FUNCTION: SHH 0x108e5af0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_singhdnoddwnup";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadNodDownUp) // FUNCTION: SHH 0x108e5b20
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodDownUp, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e5bc0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodDownUp, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e5be0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodDownUp, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e5c10
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadNodDownUp, char_script_Alex) // FUNCTION: SHH 0x108e5c30

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadNodDownUp)


// Variation of the single down-up nod while on the radio, ending in the radio idle.
short sq_idx_Alex_Radio_HeadNodDownUpVar;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadNodDownUpVar, char_script_Alex, "Alex_Radio_HeadNodDownUpVar", sq_idx_Alex_Radio_HeadNodDownUpVar) // FUNCTION: SHH 0x108e5c60

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadNodDownUpVar) // FUNCTION: SHH 0x108e5cb0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_singhdnoddwnup1";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadNodDownUpVar) // FUNCTION: SHH 0x108e5ce0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodDownUpVar, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e5d80
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodDownUpVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e5da0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodDownUpVar, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e5dd0
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadNodDownUpVar, char_script_Alex) // FUNCTION: SHH 0x108e5df0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadNodDownUpVar)


// Radio gesture: a single nod, up and then down, before the radio idle resumes.
short sq_idx_Alex_Radio_HeadNodUpDown;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadNodUpDown, char_script_Alex, "Alex_Radio_HeadNodUpDown", sq_idx_Alex_Radio_HeadNodUpDown) // FUNCTION: SHH 0x108e5e20

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadNodUpDown) // FUNCTION: SHH 0x108e5e70
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_singhdnodupdwn";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadNodUpDown) // FUNCTION: SHH 0x108e5ea0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodUpDown, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e5f40
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodUpDown, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e5f60


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodUpDown, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e5f90
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadNodUpDown, char_script_Alex) // FUNCTION: SHH 0x108e5fb0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadNodUpDown)








// From the right lean, Alex takes out the revolver to show it to someone. The weapon appears in his hand at
// frame 17, and the clip leads into the display idle.
short sq_idx_AR_Revolver_Pull_Out;
SCRIPT_SEQUENCE(seq_AR_Revolver_Pull_Out, char_script_Alex, "AR_Revolver_Pull_Out", sq_idx_AR_Revolver_Pull_Out) // FUNCTION: SHH 0x108e5fe0

SCRIPT_SEQUENCE_INIT(seq_AR_Revolver_Pull_Out) // FUNCTION: SHH 0x108e6030
	m_animName = "alx_rln_showgun_takeout";

SCRIPT_SEQUENCE_EVENTS(seq_AR_Revolver_Pull_Out) // FUNCTION: SHH 0x108e6050
	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Pull_Out, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e6190
	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Pull_Out, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Revolver_Display_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e61b0


	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Pull_Out, char_script_Alex, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x108e61e0
	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Pull_Out, char_script_Alex, TFrameRangeCondition condition(17, 17, 0), c.Inventory_EquipID(c.Weapon_GetID("M04_Revolver"), true, 0, true);) // FUNCTION: SHH 0x108e6200

	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Pull_Out, char_script_Alex, TFrameRangeCondition condition(18, -1, -1), ) // FUNCTION: SHH 0x108e6240
SCRIPT_SEQUENCE_TICK(seq_AR_Revolver_Pull_Out, char_script_Alex) // FUNCTION: SHH 0x108e6260

SCRIPT_SEQUENCE_INSTANCE(seq_AR_Revolver_Pull_Out)


// Alex holds out the revolver in the right-lean pose, in a loop, until another sequence replaces it.
short sq_idx_AR_Revolver_Display_Idle;
SCRIPT_SEQUENCE(seq_AR_Revolver_Display_Idle, char_script_Alex, "AR_Revolver_Display_Idle", sq_idx_AR_Revolver_Display_Idle) // FUNCTION: SHH 0x108e6290

SCRIPT_SEQUENCE_INIT(seq_AR_Revolver_Display_Idle) // FUNCTION: SHH 0x108e62e0
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "alx_rln_showgun_displayidle";

SCRIPT_SEQUENCE_EVENTS(seq_AR_Revolver_Display_Idle) // FUNCTION: SHH 0x108e6310
	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Display_Idle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e6390
	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Display_Idle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e63b0
SCRIPT_SEQUENCE_TICK(seq_AR_Revolver_Display_Idle, char_script_Alex) // FUNCTION: SHH 0x108e63d0

SCRIPT_SEQUENCE_INSTANCE(seq_AR_Revolver_Display_Idle)


// Alex puts the shown revolver away; it leaves his hand at frame 42. Ends in the right-lean idle.
short sq_idx_AR_Revolver_Put_Away;
SCRIPT_SEQUENCE(seq_AR_Revolver_Put_Away, char_script_Alex, "AR_Revolver_Put_Away", sq_idx_AR_Revolver_Put_Away) // FUNCTION: SHH 0x108e6400

SCRIPT_SEQUENCE_INIT(seq_AR_Revolver_Put_Away) // FUNCTION: SHH 0x108e6450
	m_animName = "alx_rln_showgun_putaway";

SCRIPT_SEQUENCE_EVENTS(seq_AR_Revolver_Put_Away) // FUNCTION: SHH 0x108e6470
	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Put_Away, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e65b0
	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Put_Away, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e65d0


	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Put_Away, char_script_Alex, TFrameRangeCondition condition(0, 41, -1), ) // FUNCTION: SHH 0x108e6600
	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Put_Away, char_script_Alex, TFrameRangeCondition condition(42, 42, 0), c.Inventory_Pack(c.Weapon_GetID("M04_Revolver"), false);) // FUNCTION: SHH 0x108e6620

	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Put_Away, char_script_Alex, TFrameRangeCondition condition(43, -1, -1), ) // FUNCTION: SHH 0x108e6650
SCRIPT_SEQUENCE_TICK(seq_AR_Revolver_Put_Away, char_script_Alex) // FUNCTION: SHH 0x108e6670

SCRIPT_SEQUENCE_INSTANCE(seq_AR_Revolver_Put_Away)

// Alex gets up from the ground after being unconscious, then returns to normal control. Loaded only when the
// levelM07 script bind applies.
short sq_idx_Alex_Unconscious_StandUp;
SCRIPT_SEQUENCE(seq_Alex_Unconscious_StandUp, char_script_Alex, "Alex_Unconscious_StandUp", sq_idx_Alex_Unconscious_StandUp) // FUNCTION: SHH 0x108e66a0

SCRIPT_SEQUENCE_INIT(seq_Alex_Unconscious_StandUp) // FUNCTION: SHH 0x108e66f0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_standfromunconscious";
	m_ScriptBinds.Add(TString("levelM07"));

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Unconscious_StandUp) // FUNCTION: SHH 0x108e6770
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Unconscious_StandUp, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e6810
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Unconscious_StandUp, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108e6830


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Unconscious_StandUp, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e6860
SCRIPT_SEQUENCE_TICK(seq_Alex_Unconscious_StandUp, char_script_Alex) // FUNCTION: SHH 0x108e6880

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Unconscious_StandUp)
