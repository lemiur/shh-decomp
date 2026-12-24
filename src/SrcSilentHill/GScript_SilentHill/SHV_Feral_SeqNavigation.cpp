// SHV_Feral_SeqNavigation.cpp
#include "SHV_FeralCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "AIBrain.h"




// Idle loop of the Feral facing forward, with drool at the mouth. In the sequence names of this file, IdleF is
// this forward stance, and IdleL and IdleR are two sideways stances for stalking. IdleL plays the right-hand
// clips ("FRL_IdleR") and IdleR the left-hand ones ("FRL_IdleL").
short sq_idx_Feral_Idle;
SCRIPT_SEQUENCE(seq_Feral_Idle, char_script_Feral, "Feral_Idle", sq_idx_Feral_Idle) // FUNCTION: SHH 0x109739c0

SCRIPT_SEQUENCE_INIT(seq_Feral_Idle) // FUNCTION: SHH 0x10973a10
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "FRL_IdleF_v3";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Idle) // FUNCTION: SHH 0x10973a40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Idle, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10973b00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Idle, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10973b20



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Idle, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10973c10


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Idle, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10973c40
SCRIPT_SEQUENCE_TICK(seq_Feral_Idle, char_script_Feral) // FUNCTION: SHH 0x10973c60

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Idle)


// Idle loop while stalking a target, facing forward, with drool at the mouth.
short sq_idx_Feral_Stalk_Idle;
SCRIPT_SEQUENCE(seq_Feral_Stalk_Idle, char_script_Feral, "Feral_Stalk_Idle", sq_idx_Feral_Stalk_Idle) // FUNCTION: SHH 0x10973c90

SCRIPT_SEQUENCE_INIT(seq_Feral_Stalk_Idle) // FUNCTION: SHH 0x10973ce0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);

	m_animName = "FRL_stalk_Idle3";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Stalk_Idle) // FUNCTION: SHH 0x10973d20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stalk_Idle, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10973de0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stalk_Idle, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10973e00



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stalk_Idle, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10973ef0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stalk_Idle, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10973f20
SCRIPT_SEQUENCE_TICK(seq_Feral_Stalk_Idle, char_script_Feral) // FUNCTION: SHH 0x10973f40

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Stalk_Idle)

// Sideways idle loop between steps of the right-hand stalk. Despite the L in its name, it plays the right-hand
// clip.
short sq_idx_Feral_IdleL;
SCRIPT_SEQUENCE(seq_Feral_IdleL, char_script_Feral, "Feral_IdleL", sq_idx_Feral_IdleL) // FUNCTION: SHH 0x10973f70

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleL) // FUNCTION: SHH 0x10973fc0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_Stalk_Right);
	m_animName = "FRL_IdleR";



SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleL) // FUNCTION: SHH 0x10974000
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109740c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x109740e0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x109741d0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10974200
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleL, char_script_Feral) // FUNCTION: SHH 0x10974220

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleL)

// Sideways idle loop between steps of the left-hand stalk. Despite the R in its name, it plays the left-hand
// clip.
short sq_idx_Feral_IdleR;
SCRIPT_SEQUENCE(seq_Feral_IdleR, char_script_Feral, "Feral_IdleR", sq_idx_Feral_IdleR) // FUNCTION: SHH 0x10974250

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleR) // FUNCTION: SHH 0x109742a0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_Stalk_Left);
	m_animName = "FRL_IdleL";



SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleR) // FUNCTION: SHH 0x109742e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109743a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x109743c0




	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x109744b0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109744e0
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleR, char_script_Feral) // FUNCTION: SHH 0x10974500

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleR)

// Dazed loop, marked as a reaction and fully committed. Plays three times in a row, then lets the state pick
// the next sequence.
short sq_idx_Feral_Dazed_Idle;
SCRIPT_SEQUENCE(seq_Feral_Dazed_Idle, char_script_Feral, "Feral_Dazed_Idle", sq_idx_Feral_Dazed_Idle) // FUNCTION: SHH 0x10974530

SCRIPT_SEQUENCE_INIT(seq_Feral_Dazed_Idle) // FUNCTION: SHH 0x10974580
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_Dazed_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Dazed_Idle) // FUNCTION: SHH 0x109745d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Dazed_Idle, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109746b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Dazed_Idle, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x109746d0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Dazed_Idle, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER); if (c.IsNextSequence(c.GetSeqPtr(sq_idx_Feral_Dazed_Idle))) { c.iTimeSpentInSeq++; } else { c.iTimeSpentInSeq = 0; }) // FUNCTION: SHH 0x109747b0






	SCRIPT_SEQUENCE_EVENT(seq_Feral_Dazed_Idle, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.iTimeSpentInSeq < 2) { c.Blend(sq_idx_Feral_Dazed_Idle, 0, 10, true); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10974860





	SCRIPT_SEQUENCE_EVENT(seq_Feral_Dazed_Idle, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109748b0
SCRIPT_SEQUENCE_TICK(seq_Feral_Dazed_Idle, char_script_Feral) // FUNCTION: SHH 0x109748d0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Dazed_Idle)








// Walk blended from five clips: the forward walk serves for forward and both sides, the idle for backward and
// for standing still.
short sq_idx_Feral_Omni_Walk;
SCRIPT_SEQUENCE(seq_Feral_Omni_Walk, char_script_Feral, "Feral_Omni_Walk", sq_idx_Feral_Omni_Walk) // FUNCTION: SHH 0x10974900

SCRIPT_SEQUENCE_INIT(seq_Feral_Omni_Walk) // FUNCTION: SHH 0x10974950
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_WalkF, FRL_WalkF, FRL_Idle, FRL_WalkF, FRL_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Omni_Walk) // FUNCTION: SHH 0x109749a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Walk, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10974a40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Walk, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10974a60


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Walk, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10974a90
SCRIPT_SEQUENCE_TICK(seq_Feral_Omni_Walk, char_script_Feral) // FUNCTION: SHH 0x10974ab0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Omni_Walk)

// Run blended from five clips: the forward run serves for forward and both sides, the idle for backward and for
// standing still.
short sq_idx_Feral_Omni_Run;
SCRIPT_SEQUENCE(seq_Feral_Omni_Run, char_script_Feral, "Feral_Omni_Run", sq_idx_Feral_Omni_Run) // FUNCTION: SHH 0x10974ae0

SCRIPT_SEQUENCE_INIT(seq_Feral_Omni_Run) // FUNCTION: SHH 0x10974b30
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_RunF_v2, FRL_RunF_v2, FRL_Idle, FRL_RunF_v2, FRL_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Omni_Run) // FUNCTION: SHH 0x10974b80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Run, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10974c20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Run, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10974c40


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Run, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10974c70
SCRIPT_SEQUENCE_TICK(seq_Feral_Omni_Run, char_script_Feral) // FUNCTION: SHH 0x10974c90

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Omni_Run)



// Forward stalking loop, with drool at the mouth.
short sq_idx_Feral_StalkF;
SCRIPT_SEQUENCE(seq_Feral_StalkF, char_script_Feral, "Feral_StalkF", sq_idx_Feral_StalkF) // FUNCTION: SHH 0x10974cc0

SCRIPT_SEQUENCE_INIT(seq_Feral_StalkF) // FUNCTION: SHH 0x10974d10
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);

	m_animName = "FRL_stalkF_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_StalkF) // FUNCTION: SHH 0x10974d40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10974e20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10974e40


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10974f20


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10974f50


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10974f80
SCRIPT_SEQUENCE_TICK(seq_Feral_StalkF, char_script_Feral) // FUNCTION: SHH 0x10974fa0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_StalkF)


// Backward stalking loop, with drool at the mouth.
short sq_idx_Feral_StalkB;
SCRIPT_SEQUENCE(seq_Feral_StalkB, char_script_Feral, "Feral_StalkB", sq_idx_Feral_StalkB) // FUNCTION: SHH 0x10974fd0

SCRIPT_SEQUENCE_INIT(seq_Feral_StalkB) // FUNCTION: SHH 0x10975020
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);

	m_animName = "FRL_StalkB";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_StalkB) // FUNCTION: SHH 0x10975050
	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkB, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10975130
	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10975150


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10975230


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10975260


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkB, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10975290
SCRIPT_SEQUENCE_TICK(seq_Feral_StalkB, char_script_Feral) // FUNCTION: SHH 0x109752b0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_StalkB)

// Sideways stalking loop, left-hand clip. Its category lets the Feral try the left claw swipe without an attack
// command.
short sq_idx_Feral_StalkL;
SCRIPT_SEQUENCE(seq_Feral_StalkL, char_script_Feral, "Feral_StalkL", sq_idx_Feral_StalkL) // FUNCTION: SHH 0x109752e0

SCRIPT_SEQUENCE_INIT(seq_Feral_StalkL) // FUNCTION: SHH 0x10975330
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);
	m_defaultCategory.Set(_sqcat_Stalk_Left);
	m_animName = "FRL_stalkL_v2";


SCRIPT_SEQUENCE_EVENTS(seq_Feral_StalkL) // FUNCTION: SHH 0x10975370
	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10975450
	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10975470


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10975550


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10975580


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109755b0
SCRIPT_SEQUENCE_TICK(seq_Feral_StalkL, char_script_Feral) // FUNCTION: SHH 0x109755d0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_StalkL)

// Sideways stalking loop, right-hand clip. Its category lets the Feral try the right claw swipe without an
// attack command.
short sq_idx_Feral_StalkR;
SCRIPT_SEQUENCE(seq_Feral_StalkR, char_script_Feral, "Feral_StalkR", sq_idx_Feral_StalkR) // FUNCTION: SHH 0x10975600

SCRIPT_SEQUENCE_INIT(seq_Feral_StalkR) // FUNCTION: SHH 0x10975650
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);
	m_defaultCategory.Set(_sqcat_Stalk_Right);
	m_animName = "FRL_stalkR_v2";


SCRIPT_SEQUENCE_EVENTS(seq_Feral_StalkR) // FUNCTION: SHH 0x10975690
	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10975770
	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10975790


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10975870


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x109758a0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109758d0
SCRIPT_SEQUENCE_TICK(seq_Feral_StalkR, char_script_Feral) // FUNCTION: SHH 0x109758f0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_StalkR)


// Stalking walk blended from five clips: forward, left, backward and right, and the idle for standing still.
short sq_idx_Feral_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Feral_Omni_Stalk, char_script_Feral, "Feral_Omni_Stalk", sq_idx_Feral_Omni_Stalk) // FUNCTION: SHH 0x10975920

SCRIPT_SEQUENCE_INIT(seq_Feral_Omni_Stalk) // FUNCTION: SHH 0x10975970
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);

	m_animName = "FRL_stalkF_v2, FRL_stalkL_v2, FRL_StalkB, FRL_stalkR_v2, FRL_IdleF_v3";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Omni_Stalk) // FUNCTION: SHH 0x109759b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Stalk, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10975a50
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Stalk, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10975a70


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Stalk, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10975aa0
SCRIPT_SEQUENCE_TICK(seq_Feral_Omni_Stalk, char_script_Feral) // FUNCTION: SHH 0x10975ac0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Omni_Stalk)

// Forward run at a stalked target. Offers the AI a claw swipe and a quick bite; a player needs the attack
// command. The state can only change in frames 17 to 20 of the clip, the one time it is not fully committed.
short sq_idx_Feral_RunF;
SCRIPT_SEQUENCE(seq_Feral_RunF, char_script_Feral, "Feral_RunF", sq_idx_Feral_RunF) // FUNCTION: SHH 0x10975af0

SCRIPT_SEQUENCE_INIT(seq_Feral_RunF) // FUNCTION: SHH 0x10975b40
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_RunF_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_RunF) // FUNCTION: SHH 0x10975b90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10975db0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SoundPlay(c.sfxFeralRun, 1.0f);) // FUNCTION: SHH 0x10975dd0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxFeralRun);) // FUNCTION: SHH 0x10975e00


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10975e30


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10975e60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TFrameRangeCondition condition(17, 17, 0), c.CurSequence_SetCategory(1, false, -1);) // FUNCTION: SHH 0x10975e80

	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TFrameRangeCondition condition(18, 20, -1), ) // FUNCTION: SHH 0x10975eb0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TFrameRangeCondition condition(21, 21, 0), c.CurSequence_SetCategory(1, true, -1);) // FUNCTION: SHH 0x10975ed0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TFrameRangeCondition condition(22, -1, -1), ) // FUNCTION: SHH 0x10975f00
SCRIPT_SEQUENCE_TICK(seq_Feral_RunF, char_script_Feral) // FUNCTION: SHH 0x10975f20
	c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24);
	c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_QuickBite, 0, 10, true, 24);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_RunF)

// Forward run of the navigation state. Unlike the run of the stalk state, it is never fully committed and
// starts no attacks itself.
short sq_idx_Feral_RunF_Nav;
SCRIPT_SEQUENCE(seq_Feral_RunF_Nav, char_script_Feral, "Feral_RunF_Nav", sq_idx_Feral_RunF_Nav) // FUNCTION: SHH 0x10975fa0

SCRIPT_SEQUENCE_INIT(seq_Feral_RunF_Nav) // FUNCTION: SHH 0x10975ff0
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "FRL_RunF_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_RunF_Nav) // FUNCTION: SHH 0x10976020
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Nav, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10976100
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SoundPlay(c.sfxFeralRun, 1.0f);) // FUNCTION: SHH 0x10976120


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxFeralRun);) // FUNCTION: SHH 0x10976150


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10976180


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Nav, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109761b0
SCRIPT_SEQUENCE_TICK(seq_Feral_RunF_Nav, char_script_Feral) // FUNCTION: SHH 0x109761d0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_RunF_Nav)

// Forward walk loop with drool and the walking sound. It is put in the category of the runs.
short sq_idx_Feral_WalkF;
SCRIPT_SEQUENCE(seq_Feral_WalkF, char_script_Feral, "Feral_WalkF", sq_idx_Feral_WalkF) // FUNCTION: SHH 0x10976200

SCRIPT_SEQUENCE_INIT(seq_Feral_WalkF) // FUNCTION: SHH 0x10976250
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_WalkF";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_WalkF) // FUNCTION: SHH 0x10976290
	SCRIPT_SEQUENCE_EVENT(seq_Feral_WalkF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10976350
	SCRIPT_SEQUENCE_EVENT(seq_Feral_WalkF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER); c.SoundPlay(c.sfxFeralWalk, 1.0f);) // FUNCTION: SHH 0x10976370




	SCRIPT_SEQUENCE_EVENT(seq_Feral_WalkF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER); c.SoundStop(c.sfxFeralWalk);) // FUNCTION: SHH 0x10976460



	SCRIPT_SEQUENCE_EVENT(seq_Feral_WalkF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109764a0
SCRIPT_SEQUENCE_TICK(seq_Feral_WalkF, char_script_Feral) // FUNCTION: SHH 0x109764c0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_WalkF)






// Quarter turn to the left on the spot. The code turns the Feral towards its movement direction (or, without
// one, the direction the AI wants to face) at 200 degrees per second. Within 15 degrees of it, the state picks
// the next sequence.
short sq_idx_Feral_TurnL;
SCRIPT_SEQUENCE(seq_Feral_TurnL, char_script_Feral, "Feral_TurnL", sq_idx_Feral_TurnL) // FUNCTION: SHH 0x109764f0

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnL) // FUNCTION: SHH 0x10976540
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "FRL_TurnL90";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnL) // FUNCTION: SHH 0x10976570
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10976650
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true;
		c.Anim_Translate(false, false, false);

		c.Anim_Translate(true, false, true);) // FUNCTION: SHH 0x10976670
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, false);
		c.Anim_Translate(true, false, true);) // FUNCTION: SHH 0x109766b0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x109766f0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10976740
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnL, char_script_Feral) // FUNCTION: SHH 0x10976760
	TVector vFaceDir = c.AI_GetBrain().Get_MoveDir();
	if (vFaceDir.IsZero()) { c.AI_GetFacingDirWorld(vFaceDir, 0); }
	bool bRotated = false;
	if (vFaceDir.IsNonZero())
	{
		float ang = c.AI_GetAngleToFacing(vFaceDir);
		if (MAbs(ang) > 15.0) { c.Rotate_TowardsFacing(vFaceDir, 200.0f, false, false); bRotated = true; }
	}
	if (!bRotated) { c.BlendFromCommittedState(-1, -1); }











SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnL)

// Quarter turn to the right on the spot, turned by code like the left one. Ends within 15 degrees of the wanted
// direction.
short sq_idx_Feral_TurnR;
SCRIPT_SEQUENCE(seq_Feral_TurnR, char_script_Feral, "Feral_TurnR", sq_idx_Feral_TurnR) // FUNCTION: SHH 0x10976930

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnR) // FUNCTION: SHH 0x10976980
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "FRL_TurnR90";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnR) // FUNCTION: SHH 0x109769b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10976a90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true;
		c.Anim_Translate(false, false, false);

		c.Anim_Translate(true, false, true);) // FUNCTION: SHH 0x10976ab0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, false);
		c.Anim_Translate(true, false, true);) // FUNCTION: SHH 0x10976af0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x10976b30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10976b80
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnR, char_script_Feral) // FUNCTION: SHH 0x10976ba0
	TVector vFaceDir = c.AI_GetBrain().Get_MoveDir();
	if (vFaceDir.IsZero()) { c.AI_GetFacingDirWorld(vFaceDir, 0); }
	bool bRotated = false;
	if (vFaceDir.IsNonZero())
	{
		float ang = c.AI_GetAngleToFacing(vFaceDir);
		if (MAbs(ang) > 15.0) { c.Rotate_TowardsFacing(vFaceDir, 200.0f, false, false); bRotated = true; }
	}
	if (!bRotated) { c.BlendFromCommittedState(-1, -1); }













SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnR)

// For a target 70 to 130 degrees to the right while stalking: turns towards it, then plays the sideways idle
// with the right-hand clip.
short sq_idx_Feral_TurnL_Stalk;
SCRIPT_SEQUENCE(seq_Feral_TurnL_Stalk, char_script_Feral, "Feral_TurnL_Stalk", sq_idx_Feral_TurnL_Stalk) // FUNCTION: SHH 0x10976d70

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnL_Stalk) // FUNCTION: SHH 0x10976dc0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleFToR_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnL_Stalk) // FUNCTION: SHH 0x10976df0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_Stalk, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10976ed0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_Stalk, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDisableAllRotation = true; c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10976ef0




	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_Stalk, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bDisableAllRotation = false; c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10976fe0




	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_Stalk, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_IdleL, 0, 0, false);) // FUNCTION: SHH 0x10977030
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_Stalk, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10977080
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnL_Stalk, char_script_Feral) // FUNCTION: SHH 0x109770a0
	TVector vFacing;
	c.AI_GetFacingToTarget(vFacing);
	if (!vFacing.IsZero()) { c.Rotate_TowardsFacing(vFacing, 250.0f, false, false); }




SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnL_Stalk)

// For a target 70 to 130 degrees to the left while stalking: turns towards it, then plays the sideways idle
// with the left-hand clip.
short sq_idx_Feral_TurnR_Stalk;
SCRIPT_SEQUENCE(seq_Feral_TurnR_Stalk, char_script_Feral, "Feral_TurnR_Stalk", sq_idx_Feral_TurnR_Stalk) // FUNCTION: SHH 0x10977150

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnR_Stalk) // FUNCTION: SHH 0x109771a0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleFToL_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnR_Stalk) // FUNCTION: SHH 0x109771d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_Stalk, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109772b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_Stalk, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDisableAllRotation = true; c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x109772d0




	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_Stalk, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bDisableAllRotation = false; c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x109773c0




	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_Stalk, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_IdleR, 0, 0, false);) // FUNCTION: SHH 0x10977410
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_Stalk, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10977460
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnR_Stalk, char_script_Feral) // FUNCTION: SHH 0x10977480
	TVector vFacing;
	c.AI_GetFacingToTarget(vFacing);
	if (!vFacing.IsZero()) { c.Rotate_TowardsFacing(vFacing, 250.0f, false, false); }




SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnR_Stalk)



// Goes from the right-hand sideways idle back to the forward stance, then plays the stalking idle.
short sq_idx_Feral_IdleL_Trans_IdleF;
SCRIPT_SEQUENCE(seq_Feral_IdleL_Trans_IdleF, char_script_Feral, "Feral_IdleL_Trans_IdleF", sq_idx_Feral_IdleL_Trans_IdleF) // FUNCTION: SHH 0x10977530

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleL_Trans_IdleF) // FUNCTION: SHH 0x10977580
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleRToF_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleL_Trans_IdleF) // FUNCTION: SHH 0x109775b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10977690
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x109776b0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x109777a0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Stalk_Idle, 0, 10, false);) // FUNCTION: SHH 0x109777e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10977830
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleL_Trans_IdleF, char_script_Feral) // FUNCTION: SHH 0x10977850

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleL_Trans_IdleF)


// Goes from the right-hand sideways idle to the left-hand one with a transition clip.
short sq_idx_Feral_IdleL_Trans_IdleR;
SCRIPT_SEQUENCE(seq_Feral_IdleL_Trans_IdleR, char_script_Feral, "Feral_IdleL_Trans_IdleR", sq_idx_Feral_IdleL_Trans_IdleR) // FUNCTION: SHH 0x10977880

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleL_Trans_IdleR) // FUNCTION: SHH 0x109778d0
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleRToL_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleL_Trans_IdleR) // FUNCTION: SHH 0x10977900
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109779e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10977a00



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10977af0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_IdleR, 0, 10, false);) // FUNCTION: SHH 0x10977b30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10977b80
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleL_Trans_IdleR, char_script_Feral) // FUNCTION: SHH 0x10977ba0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleL_Trans_IdleR)


// Turns round from the right-hand sideways idle to the left-hand one, to stalk the other way.
short sq_idx_Feral_IdleL_Turn_IdleR;
SCRIPT_SEQUENCE(seq_Feral_IdleL_Turn_IdleR, char_script_Feral, "Feral_IdleL_Turn_IdleR", sq_idx_Feral_IdleL_Turn_IdleR) // FUNCTION: SHH 0x10977bd0

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleL_Turn_IdleR) // FUNCTION: SHH 0x10977c20
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleRToL_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleL_Turn_IdleR) // FUNCTION: SHH 0x10977c50
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Turn_IdleR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10977d30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Turn_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10977d50



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Turn_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10977e40



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Turn_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_IdleR, 0, 10, false);) // FUNCTION: SHH 0x10977e80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Turn_IdleR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10977ed0
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleL_Turn_IdleR, char_script_Feral) // FUNCTION: SHH 0x10977ef0


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleL_Turn_IdleR)

// Breaks from the right-hand sideways idle into a forward run. From tick 27 on, the code turns the Feral to its
// stalk target. Leaving the sequence switches to the stalk state.
short sq_idx_Feral_IdleL_Trans_RunF;
SCRIPT_SEQUENCE(seq_Feral_IdleL_Trans_RunF, char_script_Feral, "Feral_IdleL_Trans_RunF", sq_idx_Feral_IdleL_Trans_RunF) // FUNCTION: SHH 0x10977f20

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleL_Trans_RunF) // FUNCTION: SHH 0x10977f70
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleRToFRun_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleL_Trans_RunF) // FUNCTION: SHH 0x10977fa0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_RunF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10978080
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x109780a0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);
		c.SwitchState(8, false);) // FUNCTION: SHH 0x109780e0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_RunF, 0, 10, false);) // FUNCTION: SHH 0x10978130


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_RunF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10978160
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleL_Trans_RunF, char_script_Feral) // FUNCTION: SHH 0x10978180
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 27)
	{
		c.Anim_Translate(false, false, true);
		c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f);
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleL_Trans_RunF)


// Goes from the left-hand sideways idle back to the forward stance, then on to the forward walk.
short sq_idx_Feral_IdleR_Trans_IdleF;
SCRIPT_SEQUENCE(seq_Feral_IdleR_Trans_IdleF, char_script_Feral, "Feral_IdleR_Trans_IdleF", sq_idx_Feral_IdleR_Trans_IdleF) // FUNCTION: SHH 0x10978200

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleR_Trans_IdleF) // FUNCTION: SHH 0x10978250
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleLToF_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleR_Trans_IdleF) // FUNCTION: SHH 0x10978280
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10978360
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10978380



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10978470



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_WalkF, 0, 10, false);) // FUNCTION: SHH 0x109784b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10978500
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleR_Trans_IdleF, char_script_Feral) // FUNCTION: SHH 0x10978520

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleR_Trans_IdleF)

// Goes from the forward stance to the sideways idle with the left-hand clip, by way of the forward-to-right
// turn clip.
short sq_idx_Feral_IdleF_Trans_IdleR;
SCRIPT_SEQUENCE(seq_Feral_IdleF_Trans_IdleR, char_script_Feral, "Feral_IdleF_Trans_IdleR", sq_idx_Feral_IdleF_Trans_IdleR) // FUNCTION: SHH 0x10978550

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleF_Trans_IdleR) // FUNCTION: SHH 0x109785a0
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "FRL_IdleFToR_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleF_Trans_IdleR) // FUNCTION: SHH 0x109785d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109786b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x109786d0




	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x109787c0




	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_IdleR, 0, 10, false);) // FUNCTION: SHH 0x10978800


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10978830
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleF_Trans_IdleR, char_script_Feral) // FUNCTION: SHH 0x10978850

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleF_Trans_IdleR)

// Goes from the forward stance to the sideways idle with the right-hand clip, by way of the forward-to-left
// turn clip.
short sq_idx_Feral_IdleF_Trans_IdleL;
SCRIPT_SEQUENCE(seq_Feral_IdleF_Trans_IdleL, char_script_Feral, "Feral_IdleF_Trans_IdleL", sq_idx_Feral_IdleF_Trans_IdleL) // FUNCTION: SHH 0x10978880

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleF_Trans_IdleL) // FUNCTION: SHH 0x109788d0
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "FRL_IdleFToL_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleF_Trans_IdleL) // FUNCTION: SHH 0x10978900
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10978a80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10978aa0




	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10978b90




	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_IdleL, 0, 10, false);) // FUNCTION: SHH 0x10978bd0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleL, char_script_Feral, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10978c00

	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleL, char_script_Feral, TFrameRangeCondition condition(16, 16, 0), ) // FUNCTION: SHH 0x10978c20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleL, char_script_Feral, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10978c40
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleF_Trans_IdleL, char_script_Feral) // FUNCTION: SHH 0x10978c60

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleF_Trans_IdleL)

// Quarter turn to the left with a running clip, then the left-hand sideways idle. From tick 40 on, the code
// turns the Feral to a stalk target more than 15 degrees off. Leaving it switches to the stalk state.
short sq_idx_Feral_IdleF_Turn_IdleR;
SCRIPT_SEQUENCE(seq_Feral_IdleF_Turn_IdleR, char_script_Feral, "Feral_IdleF_Turn_IdleR", sq_idx_Feral_IdleF_Turn_IdleR) // FUNCTION: SHH 0x10978c90

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleF_Turn_IdleR) // FUNCTION: SHH 0x10978ce0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "FRL_Run_TurnL90v2";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleF_Turn_IdleR) // FUNCTION: SHH 0x10978d10
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10978df0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDisableAllRotation = true; c.Anim_Translate(true, false, true); c.Anim_Translate(true, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10978e10






	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bDisableAllRotation = false; c.Anim_Translate(true, false, true); c.Anim_Translate(true, false, false); c.SwitchState(8, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10978f10







	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_IdleR, 0, 20, false);) // FUNCTION: SHH 0x10978f80


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10978fb0
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleF_Turn_IdleR, char_script_Feral) // FUNCTION: SHH 0x10978fd0
	if (c.stalkTarget && c.Sequence_GetTick(0) >= 40 && MAbs(c.Target_Angle(0)) > 15.0)
	{
		c.Anim_Translate(false, false, true);
		c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f);
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleF_Turn_IdleR)

// Quarter turn to the right with a running clip, then the right-hand sideways idle. From tick 40 on, the code
// turns the Feral to a stalk target more than 15 degrees off. Leaving it switches to the stalk state.
short sq_idx_Feral_IdleF_Turn_IdleL;
SCRIPT_SEQUENCE(seq_Feral_IdleF_Turn_IdleL, char_script_Feral, "Feral_IdleF_Turn_IdleL", sq_idx_Feral_IdleF_Turn_IdleL) // FUNCTION: SHH 0x109790a0

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleF_Turn_IdleL) // FUNCTION: SHH 0x109790f0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "FRL_Run_TurnR90v2";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleF_Turn_IdleL) // FUNCTION: SHH 0x10979120
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10979200
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDisableAllRotation = true; c.Anim_Translate(true, false, true); c.Anim_Translate(true, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10979220






	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bDisableAllRotation = false; c.Anim_Translate(true, false, true); c.Anim_Translate(true, false, false); c.SwitchState(8, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10979320







	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_IdleL, 0, 20, false);) // FUNCTION: SHH 0x10979390


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109793c0
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleF_Turn_IdleL, char_script_Feral) // FUNCTION: SHH 0x109793e0
	if (c.stalkTarget && c.Sequence_GetTick(0) >= 40 && MAbs(c.Target_Angle(0)) > 15.0)
	{
		c.Anim_Translate(false, false, true);
		c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f);
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleF_Turn_IdleL)

// Breaks from the left-hand sideways idle into a forward run. From tick 27 on, the code turns the Feral to its
// stalk target.
short sq_idx_Feral_IdleR_Trans_RunF;
SCRIPT_SEQUENCE(seq_Feral_IdleR_Trans_RunF, char_script_Feral, "Feral_IdleR_Trans_RunF", sq_idx_Feral_IdleR_Trans_RunF) // FUNCTION: SHH 0x109794b0

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleR_Trans_RunF) // FUNCTION: SHH 0x10979500
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleLToRunF_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleR_Trans_RunF) // FUNCTION: SHH 0x10979530

	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_RunF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10979610
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10979630


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10979670



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_RunF, 0, 10, false);) // FUNCTION: SHH 0x109796b0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_RunF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109796e0
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleR_Trans_RunF, char_script_Feral) // FUNCTION: SHH 0x10979700
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 27)
	{
		c.Anim_Translate(false, false, true);
		c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f);
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleR_Trans_RunF)


// Goes from the left-hand sideways idle to the right-hand one with a transition clip.
short sq_idx_Feral_IdleR_Trans_IdleL;
SCRIPT_SEQUENCE(seq_Feral_IdleR_Trans_IdleL, char_script_Feral, "Feral_IdleR_Trans_IdleL", sq_idx_Feral_IdleR_Trans_IdleL) // FUNCTION: SHH 0x10979780

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleR_Trans_IdleL) // FUNCTION: SHH 0x109797d0
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleLToR_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleR_Trans_IdleL) // FUNCTION: SHH 0x10979800
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109798e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10979900



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x109799f0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_IdleL, 0, 10, false);) // FUNCTION: SHH 0x10979a30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10979a80
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleR_Trans_IdleL, char_script_Feral) // FUNCTION: SHH 0x10979aa0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleR_Trans_IdleL)


// Turns round from the left-hand sideways idle to the right-hand one, to stalk the other way.
short sq_idx_Feral_IdleR_Turn_IdleL;
SCRIPT_SEQUENCE(seq_Feral_IdleR_Turn_IdleL, char_script_Feral, "Feral_IdleR_Turn_IdleL", sq_idx_Feral_IdleR_Turn_IdleL) // FUNCTION: SHH 0x10979ad0

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleR_Turn_IdleL) // FUNCTION: SHH 0x10979b20
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleLToR_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleR_Turn_IdleL) // FUNCTION: SHH 0x10979b50
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Turn_IdleL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10979c30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Turn_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10979c50



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Turn_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10979d40



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Turn_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_IdleL, 0, 10, false);) // FUNCTION: SHH 0x10979d80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Turn_IdleL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10979dd0
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleR_Turn_IdleL, char_script_Feral) // FUNCTION: SHH 0x10979df0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleR_Turn_IdleL)


// Starts to run from the forward stance, then goes on to the blended run. The clip's own movement is off
// meanwhile.
short sq_idx_Feral_IdleF_Trans_RunF;
SCRIPT_SEQUENCE(seq_Feral_IdleF_Trans_RunF, char_script_Feral, "Feral_IdleF_Trans_RunF", sq_idx_Feral_IdleF_Trans_RunF) // FUNCTION: SHH 0x10979e20

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleF_Trans_RunF) // FUNCTION: SHH 0x10979e70
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleFToRunF_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleF_Trans_RunF) // FUNCTION: SHH 0x10979ea0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_RunF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10979f80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10979fa0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10979fd0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Omni_Run, 0, 10, false);) // FUNCTION: SHH 0x1097a000
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_RunF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097a050
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleF_Trans_RunF, char_script_Feral) // FUNCTION: SHH 0x1097a070

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleF_Trans_RunF)


// Quarter turn to the left during a run, with the clip's own rotation. Goes on to the blended run.
short sq_idx_Feral_Run_TurnL90;
SCRIPT_SEQUENCE(seq_Feral_Run_TurnL90, char_script_Feral, "Feral_Run_TurnL90", sq_idx_Feral_Run_TurnL90) // FUNCTION: SHH 0x1097a0a0

SCRIPT_SEQUENCE_INIT(seq_Feral_Run_TurnL90) // FUNCTION: SHH 0x1097a0f0
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_Run_TurnL90";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Run_TurnL90) // FUNCTION: SHH 0x1097a120
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Run_TurnL90, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097a1c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Run_TurnL90, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Omni_Run, 0, 10, false);) // FUNCTION: SHH 0x1097a1e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Run_TurnL90, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097a230
SCRIPT_SEQUENCE_TICK(seq_Feral_Run_TurnL90, char_script_Feral) // FUNCTION: SHH 0x1097a250
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Run_TurnL90)


// Quarter turn to the right during a run, with the clip's own rotation. Goes on to the blended run.
short sq_idx_Feral_Run_TurnR90;
SCRIPT_SEQUENCE(seq_Feral_Run_TurnR90, char_script_Feral, "Feral_Run_TurnR90", sq_idx_Feral_Run_TurnR90) // FUNCTION: SHH 0x1097a290

SCRIPT_SEQUENCE_INIT(seq_Feral_Run_TurnR90) // FUNCTION: SHH 0x1097a2e0
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "FRL_Run_TurnR90";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Run_TurnR90) // FUNCTION: SHH 0x1097a310
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Run_TurnR90, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097a3b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Run_TurnR90, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Omni_Run, 0, 10, false);) // FUNCTION: SHH 0x1097a3d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Run_TurnR90, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097a420
SCRIPT_SEQUENCE_TICK(seq_Feral_Run_TurnR90, char_script_Feral) // FUNCTION: SHH 0x1097a440
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Run_TurnR90)


// Half turn to the left while stalking. The code turns the Feral towards its target at 250 degrees per second.
short sq_idx_Feral_TurnL_180;
SCRIPT_SEQUENCE(seq_Feral_TurnL_180, char_script_Feral, "Feral_TurnL_180", sq_idx_Feral_TurnL_180) // FUNCTION: SHH 0x1097a480

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnL_180) // FUNCTION: SHH 0x1097a4d0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_TurnL180";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnL_180) // FUNCTION: SHH 0x1097a500
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097a5e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true; c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1097a600


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false; c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1097a630


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x1097a660
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097a6b0
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnL_180, char_script_Feral) // FUNCTION: SHH 0x1097a6d0
	TVector vFacing;
	c.AI_GetFacingToTarget(vFacing);
	if (!vFacing.IsZero()) { c.Rotate_TowardsFacing(vFacing, 250.0f, false, false); }




SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnL_180)

// Half turn to the right in the idle state. The code turns the Feral towards its movement direction (or,
// without one, the direction the AI wants to face) and ends the sequence within 15 degrees of it.
short sq_idx_Feral_TurnR_180_Nav;
SCRIPT_SEQUENCE(seq_Feral_TurnR_180_Nav, char_script_Feral, "Feral_TurnR_180_Nav", sq_idx_Feral_TurnR_180_Nav) // FUNCTION: SHH 0x1097a780

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnR_180_Nav) // FUNCTION: SHH 0x1097a7d0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_TurnR180";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnR_180_Nav) // FUNCTION: SHH 0x1097a800
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Nav, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097a8e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true; c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1097a900


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false; c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1097a930


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x1097a960
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Nav, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097a9b0
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnR_180_Nav, char_script_Feral) // FUNCTION: SHH 0x1097a9d0
	TVector vFaceDir = c.AI_GetBrain().Get_MoveDir();
	if (vFaceDir.IsZero()) { c.AI_GetFacingDirWorld(vFaceDir, 0); }
	bool bRotated = false;
	if (vFaceDir.IsNonZero())
	{
		float ang = c.AI_GetAngleToFacing(vFaceDir);
		if (MAbs(ang) > 15.0) { c.Rotate_TowardsFacing(vFaceDir, 200.0f, false, false); bRotated = true; }
	}
	if (!bRotated) { c.BlendFromCommittedState(-1, -1); }












SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnR_180_Nav)

// Half turn to the left in the idle state. The code turns the Feral towards its movement direction (or, without
// one, the direction the AI wants to face) and ends the sequence within 15 degrees of it.
short sq_idx_Feral_TurnL_180_Nav;
SCRIPT_SEQUENCE(seq_Feral_TurnL_180_Nav, char_script_Feral, "Feral_TurnL_180_Nav", sq_idx_Feral_TurnL_180_Nav) // FUNCTION: SHH 0x1097aba0

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnL_180_Nav) // FUNCTION: SHH 0x1097abf0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_TurnL180";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnL_180_Nav) // FUNCTION: SHH 0x1097ac20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Nav, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097ad00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true; c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1097ad20


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false; c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1097ad50


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x1097ad80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Nav, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097add0
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnL_180_Nav, char_script_Feral) // FUNCTION: SHH 0x1097adf0
	TVector vFaceDir = c.AI_GetBrain().Get_MoveDir();
	if (vFaceDir.IsZero()) { c.AI_GetFacingDirWorld(vFaceDir, 0); }
	bool bRotated = false;
	if (vFaceDir.IsNonZero())
	{
		float ang = c.AI_GetAngleToFacing(vFaceDir);
		if (MAbs(ang) > 15.0) { c.Rotate_TowardsFacing(vFaceDir, 200.0f, false, false); bRotated = true; }
	}
	if (!bRotated) { c.BlendFromCommittedState(-1, -1); }













SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnL_180_Nav)


// Half turn to the right while stalking. The code turns the Feral towards its target at 250 degrees per second.
short sq_idx_Feral_TurnR_180;
SCRIPT_SEQUENCE(seq_Feral_TurnR_180, char_script_Feral, "Feral_TurnR_180", sq_idx_Feral_TurnR_180) // FUNCTION: SHH 0x1097afc0

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnR_180) // FUNCTION: SHH 0x1097b010
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_TurnR180";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnR_180) // FUNCTION: SHH 0x1097b040
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097b120
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true; c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1097b140


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false; c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1097b170


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x1097b1a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097b1f0
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnR_180, char_script_Feral) // FUNCTION: SHH 0x1097b210
	TVector vFacing;
	c.AI_GetFacingToTarget(vFacing);
	if (!vFacing.IsZero()) { c.Rotate_TowardsFacing(vFacing, 250.0f, false, false); }




SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnR_180)

// Half turn to the right with a hop. From frame 16 on, the code turns the Feral towards its target.
short sq_idx_Feral_TurnR_180_Hop;
SCRIPT_SEQUENCE(seq_Feral_TurnR_180_Hop, char_script_Feral, "Feral_TurnR_180_Hop", sq_idx_Feral_TurnR_180_Hop) // FUNCTION: SHH 0x1097b2c0
bool bRotating = false;

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnR_180_Hop) // FUNCTION: SHH 0x1097b310
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_Hop_TurnR180";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnR_180_Hop) // FUNCTION: SHH 0x1097b340
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Hop, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097b4c0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), bRotating = false; c.bDisableAllRotation = true; c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1097b4e0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false; c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1097b520


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x1097b550
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Hop, char_script_Feral, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x1097b5a0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Hop, char_script_Feral, TFrameRangeCondition condition(16, 16, 0), bRotating = true;) // FUNCTION: SHH 0x1097b5c0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Hop, char_script_Feral, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x1097b5e0
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnR_180_Hop, char_script_Feral) // FUNCTION: SHH 0x1097b600
	if (bRotating)
	{
		TVector vFacing;
		c.AI_GetFacingToTarget(vFacing);
		if (!vFacing.IsZero()) { c.Rotate_TowardsFacing(vFacing, 200.0f, false, false); }
	}




SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnR_180_Hop)

// Quarter turn to the right with a hop, then the idle. From frame 16 on, the code turns the Feral towards its
// movement direction at 250 degrees per second.
short sq_idx_Feral_TurnR_90_Hop;
SCRIPT_SEQUENCE(seq_Feral_TurnR_90_Hop, char_script_Feral, "Feral_TurnR_90_Hop", sq_idx_Feral_TurnR_90_Hop) // FUNCTION: SHH 0x1097b6c0
bool bRotating = false;


SCRIPT_SEQUENCE_INIT(seq_Feral_TurnR_90_Hop) // FUNCTION: SHH 0x1097b710
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_Hop_TurnR90";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnR_90_Hop) // FUNCTION: SHH 0x1097b740
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_90_Hop, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097b8c0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_90_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), bRotating = false; c.bDisableAllRotation = true; c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1097b8e0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_90_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1097b920


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_90_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x1097b950
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_90_Hop, char_script_Feral, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x1097b9a0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_90_Hop, char_script_Feral, TFrameRangeCondition condition(16, 16, 0), bRotating = true;) // FUNCTION: SHH 0x1097b9c0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_90_Hop, char_script_Feral, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x1097b9e0
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnR_90_Hop, char_script_Feral) // FUNCTION: SHH 0x1097ba00
	if (bRotating)
	{
		const TVector& vMoveDir = c.AI_GetBrain().Get_MoveDir();
		if (vMoveDir.IsNonZero())
		{
			float ang = c.AI_GetAngleToFacing(vMoveDir);
			if (MAbs(ang) > 1.0) { c.Rotate_TowardsFacing(vMoveDir, 250.0f, false, false); }
		}
	}





SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnR_90_Hop)


// Half turn to the left with a hop, then the idle. Unlike the hop to the right, the code does not turn the
// Feral itself.
short sq_idx_Feral_TurnL_180_Hop;
SCRIPT_SEQUENCE(seq_Feral_TurnL_180_Hop, char_script_Feral, "Feral_TurnL_180_Hop", sq_idx_Feral_TurnL_180_Hop) // FUNCTION: SHH 0x1097bb10

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnL_180_Hop) // FUNCTION: SHH 0x1097bb60
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_Hop_TurnL180";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnL_180_Hop) // FUNCTION: SHH 0x1097bb90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Hop, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097bc70
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1097bc90


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1097bcc0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x1097bcf0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Hop, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097bd40
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnL_180_Hop, char_script_Feral) // FUNCTION: SHH 0x1097bd60

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnL_180_Hop)

// Quarter turn to the left with a hop, then the idle. From frame 16 on, the code turns the Feral towards its
// movement direction. bRotating is never cleared, so after the first time the turning starts with the clip.
short sq_idx_Feral_TurnL_90_Hop;
SCRIPT_SEQUENCE(seq_Feral_TurnL_90_Hop, char_script_Feral, "Feral_TurnL_90_Hop", sq_idx_Feral_TurnL_90_Hop) // FUNCTION: SHH 0x1097bd90
bool bRotating = false;


SCRIPT_SEQUENCE_INIT(seq_Feral_TurnL_90_Hop) // FUNCTION: SHH 0x1097bde0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_Hop_TurnL90";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnL_90_Hop) // FUNCTION: SHH 0x1097be10
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_90_Hop, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097bf90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_90_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Anim_Translate(false, false, false);

		c.bDisableAllRotation = true;) // FUNCTION: SHH 0x1097bfb0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_90_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false; c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1097bfe0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_90_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x1097c010
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_90_Hop, char_script_Feral, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x1097c060
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_90_Hop, char_script_Feral, TFrameRangeCondition condition(16, 16, 0), bRotating = true;) // FUNCTION: SHH 0x1097c080

	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_90_Hop, char_script_Feral, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x1097c0a0
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnL_90_Hop, char_script_Feral) // FUNCTION: SHH 0x1097c0c0
	if (bRotating)
	{
		const TVector& vMoveDir = c.AI_GetBrain().Get_MoveDir();
		if (vMoveDir.IsNonZero())
		{
			float ang = c.AI_GetAngleToFacing(vMoveDir);
			if (MAbs(ang) > 1.0) { c.Rotate_TowardsFacing(vMoveDir, 250.0f, false, false); }
		}
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnL_90_Hop)









// Stride to the left during a run, marked as an attack and fully committed. Goes on to the attack run.
short sq_idx_Feral_Stride_Left;
SCRIPT_SEQUENCE(seq_Feral_Stride_Left, char_script_Feral, "Feral_Stride_Left", sq_idx_Feral_Stride_Left) // FUNCTION: SHH 0x1097c1d0

SCRIPT_SEQUENCE_INIT(seq_Feral_Stride_Left) // FUNCTION: SHH 0x1097c220
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_RunF_StrideL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Stride_Left) // FUNCTION: SHH 0x1097c260
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stride_Left, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097c300
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stride_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_RunF_Attack, 0, 10, false);) // FUNCTION: SHH 0x1097c320


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stride_Left, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097c350
SCRIPT_SEQUENCE_TICK(seq_Feral_Stride_Left, char_script_Feral) // FUNCTION: SHH 0x1097c370

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Stride_Left)


// Stride to the right during a run, marked as an attack and fully committed. Goes on to the attack run.
short sq_idx_Feral_Stride_Right;
SCRIPT_SEQUENCE(seq_Feral_Stride_Right, char_script_Feral, "Feral_Stride_Right", sq_idx_Feral_Stride_Right) // FUNCTION: SHH 0x1097c3a0

SCRIPT_SEQUENCE_INIT(seq_Feral_Stride_Right) // FUNCTION: SHH 0x1097c3f0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_RunF_StrideR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Stride_Right) // FUNCTION: SHH 0x1097c430
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stride_Right, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097c4d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stride_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_RunF_Attack, 0, 10, false);) // FUNCTION: SHH 0x1097c4f0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stride_Right, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097c520
SCRIPT_SEQUENCE_TICK(seq_Feral_Stride_Right, char_script_Feral) // FUNCTION: SHH 0x1097c540

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Stride_Right)









// Jump, part 1 of 3: the leap from the ground. Goes on to the clip in the air without a blend.
short sq_idx_Feral_Jump_Launch;
SCRIPT_SEQUENCE(seq_Feral_Jump_Launch, char_script_Feral, "Feral_Jump_Launch", sq_idx_Feral_Jump_Launch) // FUNCTION: SHH 0x1097c570

SCRIPT_SEQUENCE_INIT(seq_Feral_Jump_Launch) // FUNCTION: SHH 0x1097c5c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);

	m_animName = "FRL_Jump_Up";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Jump_Launch) // FUNCTION: SHH 0x1097c600
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_Launch, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097c6a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_Launch, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_Jump_In_Air, 0, 0, false);) // FUNCTION: SHH 0x1097c6c0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_Launch, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097c6f0
SCRIPT_SEQUENCE_TICK(seq_Feral_Jump_Launch, char_script_Feral) // FUNCTION: SHH 0x1097c710

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Jump_Launch)

// Jump, part 2 of 3: in the air. Lands when the Feral has ground under it after more than 10 ticks, or at the
// end of the clip.
short sq_idx_Feral_Jump_In_Air;
SCRIPT_SEQUENCE(seq_Feral_Jump_In_Air, char_script_Feral, "Feral_Jump_In_Air", sq_idx_Feral_Jump_In_Air) // FUNCTION: SHH 0x1097c740

SCRIPT_SEQUENCE_INIT(seq_Feral_Jump_In_Air) // FUNCTION: SHH 0x1097c790
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_inair);

	m_animName = "FRL_Jump_InAir";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Jump_In_Air) // FUNCTION: SHH 0x1097c7e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_In_Air, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097c880
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_In_Air, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_Jump_Landing, 0, 10, false);) // FUNCTION: SHH 0x1097c8a0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_In_Air, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097c8d0
SCRIPT_SEQUENCE_TICK(seq_Feral_Jump_In_Air, char_script_Feral) // FUNCTION: SHH 0x1097c8f0
	if (c.bOnSolidGround && c.Sequence_GetTick(0) > 10)
	{
		c.Blend(sq_idx_Feral_Jump_Landing, 0, 10, false);
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Jump_In_Air)


// Jump, part 3 of 3: the landing. Fully committed until the clip ends; then the state picks the next sequence.
short sq_idx_Feral_Jump_Landing;
SCRIPT_SEQUENCE(seq_Feral_Jump_Landing, char_script_Feral, "Feral_Jump_Landing", sq_idx_Feral_Jump_Landing) // FUNCTION: SHH 0x1097c950

SCRIPT_SEQUENCE_INIT(seq_Feral_Jump_Landing) // FUNCTION: SHH 0x1097c9a0
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_Jump_Land";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Jump_Landing) // FUNCTION: SHH 0x1097c9e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_Landing, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097ca80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_Landing, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1097caa0




	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_Landing, char_script_Feral, TFrameRangeCondition condition(0, 17, -1), ) // FUNCTION: SHH 0x1097cad0
SCRIPT_SEQUENCE_TICK(seq_Feral_Jump_Landing, char_script_Feral) // FUNCTION: SHH 0x1097caf0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Jump_Landing)







// Feeding loop, with drool at the mouth. When the stalk target comes within 400 units, the Feral looks up with
// the alert clip for the side the target is on: front, left or right. For a target behind it, it uses the left
// clip and starts to turn towards the target.
short sq_idx_Feral_Feasting;
SCRIPT_SEQUENCE(seq_Feral_Feasting, char_script_Feral, "Feral_Feasting", sq_idx_Feral_Feasting) // FUNCTION: SHH 0x1097cb20

SCRIPT_SEQUENCE_INIT(seq_Feral_Feasting) // FUNCTION: SHH 0x1097cb70
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "FRL_Feeding";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Feasting) // FUNCTION: SHH 0x1097cbb0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097cc70
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x1097cc90


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x1097cd70


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097cda0
SCRIPT_SEQUENCE_TICK(seq_Feral_Feasting, char_script_Feral) // FUNCTION: SHH 0x1097cdc0
	if (c.Target_DistanceWithin(400.0f, c.stalkTarget)) { if (c.TargetInFOV(90.0f, 0, false, c.stalkTarget)) { c.Blend(sq_idx_Feral_Feasting_AlertF, 0, 10, false); } else { if (c.TargetInFOV(90.0f, 6, false, c.stalkTarget)) { c.Blend(sq_idx_Feral_Feasting_AlertL, 0, 10, false); } else { if (c.TargetInFOV(90.0f, 2, false, c.stalkTarget)) { c.Blend(sq_idx_Feral_Feasting_AlertR, 0, 10, false); } else { c.Blend(sq_idx_Feral_Feasting_AlertL, 0, 10, false); c.Rotate_FaceTarget(c.stalkTarget, 200.0f, 0, 0.0f); } } } }



















SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Feasting)


// Second feeding loop with another clip. Ends in the same way when the stalk target comes within 400 units.
short sq_idx_Feral_Feasting2;
SCRIPT_SEQUENCE(seq_Feral_Feasting2, char_script_Feral, "Feral_Feasting2", sq_idx_Feral_Feasting2) // FUNCTION: SHH 0x1097cf10

SCRIPT_SEQUENCE_INIT(seq_Feral_Feasting2) // FUNCTION: SHH 0x1097cf60
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "FRL_Feeding2";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Feasting2) // FUNCTION: SHH 0x1097cfa0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting2, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097d060
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting2, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x1097d080


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting2, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x1097d160


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting2, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097d190
SCRIPT_SEQUENCE_TICK(seq_Feral_Feasting2, char_script_Feral) // FUNCTION: SHH 0x1097d1b0
	if (c.Target_DistanceWithin(400.0f, c.stalkTarget)) { if (c.TargetInFOV(90.0f, 0, false, c.stalkTarget)) { c.Blend(sq_idx_Feral_Feasting_AlertF, 0, 10, false); } else { if (c.TargetInFOV(90.0f, 6, false, c.stalkTarget)) { c.Blend(sq_idx_Feral_Feasting_AlertL, 0, 10, false); } else { if (c.TargetInFOV(90.0f, 2, false, c.stalkTarget)) { c.Blend(sq_idx_Feral_Feasting_AlertR, 0, 10, false); } else { c.Blend(sq_idx_Feral_Feasting_AlertL, 0, 10, false); c.Rotate_FaceTarget(c.stalkTarget, 200.0f, 0, 0.0f); } } } }




















SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Feasting2)


// Looks up from feeding to a target on its left or behind it. The state then picks the next sequence.
short sq_idx_Feral_Feasting_AlertL;
SCRIPT_SEQUENCE(seq_Feral_Feasting_AlertL, char_script_Feral, "Feral_Feasting_AlertL", sq_idx_Feral_Feasting_AlertL) // FUNCTION: SHH 0x1097d300

SCRIPT_SEQUENCE_INIT(seq_Feral_Feasting_AlertL) // FUNCTION: SHH 0x1097d350
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_Feeding_AlertL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Feasting_AlertL) // FUNCTION: SHH 0x1097d390
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097d470
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x1097d490


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x1097d570


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1097d5a0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097d5d0
SCRIPT_SEQUENCE_TICK(seq_Feral_Feasting_AlertL, char_script_Feral) // FUNCTION: SHH 0x1097d5f0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Feasting_AlertL)


// Looks up from feeding to a target on its right. The state then picks the next sequence.
short sq_idx_Feral_Feasting_AlertR;
SCRIPT_SEQUENCE(seq_Feral_Feasting_AlertR, char_script_Feral, "Feral_Feasting_AlertR", sq_idx_Feral_Feasting_AlertR) // FUNCTION: SHH 0x1097d620

SCRIPT_SEQUENCE_INIT(seq_Feral_Feasting_AlertR) // FUNCTION: SHH 0x1097d670
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_Feeding_AlertR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Feasting_AlertR) // FUNCTION: SHH 0x1097d6b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097d790
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x1097d7b0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x1097d890


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1097d8c0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097d8f0
SCRIPT_SEQUENCE_TICK(seq_Feral_Feasting_AlertR, char_script_Feral) // FUNCTION: SHH 0x1097d910

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Feasting_AlertR)


// Looks up from feeding to a target in front of it. The state then picks the next sequence.
short sq_idx_Feral_Feasting_AlertF;
SCRIPT_SEQUENCE(seq_Feral_Feasting_AlertF, char_script_Feral, "Feral_Feasting_AlertF", sq_idx_Feral_Feasting_AlertF) // FUNCTION: SHH 0x1097d940

SCRIPT_SEQUENCE_INIT(seq_Feral_Feasting_AlertF) // FUNCTION: SHH 0x1097d990
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_Feeding_AlertF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Feasting_AlertF) // FUNCTION: SHH 0x1097d9d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097dab0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x1097dad0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x1097dbb0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1097dbe0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097dc10
SCRIPT_SEQUENCE_TICK(seq_Feral_Feasting_AlertF, char_script_Feral) // FUNCTION: SHH 0x1097dc30

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Feasting_AlertF)









// Idle loop in which the Feral trembles. Nothing in the sequence itself ends it.
short sq_idx_Feral_Shake;
SCRIPT_SEQUENCE(seq_Feral_Shake, char_script_Feral, "Feral_Shake", sq_idx_Feral_Shake) // FUNCTION: SHH 0x1097dc60

SCRIPT_SEQUENCE_INIT(seq_Feral_Shake) // FUNCTION: SHH 0x1097dcb0
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "FRL_Idle_Tremor";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Shake) // FUNCTION: SHH 0x1097dce0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_Shake, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097dd60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Shake, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097dd80
SCRIPT_SEQUENCE_TICK(seq_Feral_Shake, char_script_Feral) // FUNCTION: SHH 0x1097dda0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Shake)


// Head shake for the right-hand idle clip, looped at five times normal speed as an additive layer.
short sq_idx_Feral_Shake_IdleR;
SCRIPT_SEQUENCE(seq_Feral_Shake_IdleR, char_script_Feral, "Feral_Shake_IdleR", sq_idx_Feral_Shake_IdleR) // FUNCTION: SHH 0x1097ddd0

SCRIPT_SEQUENCE_INIT(seq_Feral_Shake_IdleR) // FUNCTION: SHH 0x1097de20
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "FRL_IdleR_HeadShake";
	m_style = 1;
	m_speed = 5.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Shake_IdleR) // FUNCTION: SHH 0x1097de60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Shake_IdleR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097dee0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Shake_IdleR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097df00
SCRIPT_SEQUENCE_TICK(seq_Feral_Shake_IdleR, char_script_Feral) // FUNCTION: SHH 0x1097df20

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Shake_IdleR)


// Head shake for the left-hand idle clip, looped at five times normal speed as an additive layer.
short sq_idx_Feral_Shake_IdleL;
SCRIPT_SEQUENCE(seq_Feral_Shake_IdleL, char_script_Feral, "Feral_Shake_IdleL", sq_idx_Feral_Shake_IdleL) // FUNCTION: SHH 0x1097df50

SCRIPT_SEQUENCE_INIT(seq_Feral_Shake_IdleL) // FUNCTION: SHH 0x1097dfa0
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "FRL_IdleL_HeadShake";
	m_style = 1;
	m_speed = 5.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Shake_IdleL) // FUNCTION: SHH 0x1097dfe0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Shake_IdleL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097e060
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Shake_IdleL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097e080
SCRIPT_SEQUENCE_TICK(seq_Feral_Shake_IdleL, char_script_Feral) // FUNCTION: SHH 0x1097e0a0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Shake_IdleL)


// Loop that turns the head to the left during a walk, as an additive layer.
short sq_idx_Feral_Walk_L;
SCRIPT_SEQUENCE(seq_Feral_Walk_L, char_script_Feral, "Feral_Walk_L", sq_idx_Feral_Walk_L) // FUNCTION: SHH 0x1097e0d0

SCRIPT_SEQUENCE_INIT(seq_Feral_Walk_L) // FUNCTION: SHH 0x1097e120
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "FRL_L_WalkF_HeadL";
	m_style = 1;
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Walk_L) // FUNCTION: SHH 0x1097e160
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Walk_L, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097e1e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Walk_L, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097e200
SCRIPT_SEQUENCE_TICK(seq_Feral_Walk_L, char_script_Feral) // FUNCTION: SHH 0x1097e220

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Walk_L)
