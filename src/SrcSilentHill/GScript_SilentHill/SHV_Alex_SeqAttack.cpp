// SHV_Alex_SeqAttack.cpp
#include "SHV_AlexCharacter.h"
#include "AutoGenCharSeq.h"
#include "StdDynArray.hpp"




short sq_idx_Alex_Pipe_Finish_Axehead_Attempt;
SCRIPT_SEQUENCE(seq_Alex_Pipe_Finish_Axehead_Attempt, char_script_Alex, "Alex_Pipe_Finish_Axehead_Attempt", sq_idx_Alex_Pipe_Finish_Axehead_Attempt) // FUNCTION: SHH 0x108d4a00

SCRIPT_SEQUENCE_INIT(seq_Alex_Pipe_Finish_Axehead_Attempt) // FUNCTION: SHH 0x108d4a50
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ALX_Pipe_AHD_Finisher_Att";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Alex_Pipe_Finish_Axehead_Attempt) // FUNCTION: SHH 0x108d4b00
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Axehead_Attempt, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108d4d10
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Axehead_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x108d4d30 // seqgen: functor statement









	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Axehead_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Pipe_Heavy1, 35, 3, false);) // FUNCTION: SHH 0x108d4d70


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Axehead_Attempt, char_script_Alex, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x108d4da0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Axehead_Attempt, char_script_Alex, TFrameRangeCondition condition(1, 1, 0), ) // STUB: SHH 0x108d4dc0 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Axehead_Attempt, char_script_Alex, TFrameRangeCondition condition(2, 27, -1), ) // FUNCTION: SHH 0x108d4e70
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Axehead_Attempt, char_script_Alex, TFrameRangeCondition condition(28, 28, 0), ) // STUB: SHH 0x108d4e90 // seqgen: functor statement

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Axehead_Attempt, char_script_Alex, TFrameRangeCondition condition(29, -1, -1), ) // FUNCTION: SHH 0x108d4f10
SCRIPT_SEQUENCE_TICK(seq_Alex_Pipe_Finish_Axehead_Attempt, char_script_Alex) // FUNCTION: SHH 0x108d4f30

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Pipe_Finish_Axehead_Attempt)



short sq_idx_Alex_Knife_Finish_Axehead_Attempt;
SCRIPT_SEQUENCE(seq_Alex_Knife_Finish_Axehead_Attempt, char_script_Alex, "Alex_Knife_Finish_Axehead_Attempt", sq_idx_Alex_Knife_Finish_Axehead_Attempt) // FUNCTION: SHH 0x108d4f60

SCRIPT_SEQUENCE_INIT(seq_Alex_Knife_Finish_Axehead_Attempt) // FUNCTION: SHH 0x108d4fb0
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ALX_Knife_AHD_Finisher_Att";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Knife_Finish_Axehead_Attempt) // FUNCTION: SHH 0x108d5060
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Axehead_Attempt, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108d5120
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Axehead_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x108d5140 // seqgen: functor statement













	SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Axehead_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // STUB: SHH 0x108d52c0 // seqgen: functor statement




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Axehead_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108d53b0
SCRIPT_SEQUENCE_TICK(seq_Alex_Knife_Finish_Axehead_Attempt, char_script_Alex) // FUNCTION: SHH 0x108d53d0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Knife_Finish_Axehead_Attempt)



short sq_idx_Alex_AmnionFinisherStart;
SCRIPT_SEQUENCE(seq_Alex_AmnionFinisherStart, char_script_Alex, "Alex_AmnionFinisherStart", sq_idx_Alex_AmnionFinisherStart) // FUNCTION: SHH 0x108d5400

SCRIPT_SEQUENCE_INIT(seq_Alex_AmnionFinisherStart) // FUNCTION: SHH 0x108d5450
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Ground_Slash";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_AmnionFinisherStart) // FUNCTION: SHH 0x108d5480
	SCRIPT_SEQUENCE_EVENT(seq_Alex_AmnionFinisherStart, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108d5540
	SCRIPT_SEQUENCE_EVENT(seq_Alex_AmnionFinisherStart, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Hud_UntriggerStrugglePrompt();

		c.Target_Trans("Amnion_DeathSeq", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x108d5560
	SCRIPT_SEQUENCE_EVENT(seq_Alex_AmnionFinisherStart, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108d55a0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_AmnionFinisherStart, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108d55d0
SCRIPT_SEQUENCE_TICK(seq_Alex_AmnionFinisherStart, char_script_Alex) // FUNCTION: SHH 0x108d55f0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_AmnionFinisherStart)






















































short sq_idx_Alex_Knife_Finish_Feral_Attempt;
SCRIPT_SEQUENCE(seq_Alex_Knife_Finish_Feral_Attempt, char_script_Alex, "Alex_Knife_Finish_Feral_Attempt", sq_idx_Alex_Knife_Finish_Feral_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Knife_Finish_Feral_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Knife_Opener_v2"; SCRIPT_SEQUENCE_EVENTS(seq_Alex_Knife_Finish_Feral_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Feral_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Feral_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Feral_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Feral_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Knife_Finish_Feral_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Knife_Finish_Feral_Attempt) short sq_idx_Alex_Pipe_Finish_Feral_Attempt; // FUNCTION: SHH 0x108d5620 // FUNCTION: SHH 0x108d5670 // FUNCTION: SHH 0x108d56b0 // FUNCTION: SHH 0x108d5770 // STUB: SHH 0x108d5790 // seqgen: functor statement // STUB: SHH 0x108d58f0 // seqgen: functor statement // FUNCTION: SHH 0x108d59e0 // FUNCTION: SHH 0x108d5a00
SCRIPT_SEQUENCE(seq_Alex_Pipe_Finish_Feral_Attempt, char_script_Alex, "Alex_Pipe_Finish_Feral_Attempt", sq_idx_Alex_Pipe_Finish_Feral_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Pipe_Finish_Feral_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Pipe_Opener"; m_ScriptBinds.Add(TString("wpnPipe & charFeral")); m_ScriptBinds.Add(TString("wpnPipeUpg & charFeral")); SCRIPT_SEQUENCE_EVENTS(seq_Alex_Pipe_Finish_Feral_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Feral_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Feral_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Feral_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Feral_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Pipe_Finish_Feral_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Pipe_Finish_Feral_Attempt) short sq_idx_Alex_Axe_Finish_Feral_Attempt; // FUNCTION: SHH 0x108d5a30 // FUNCTION: SHH 0x108d5a80 // FUNCTION: SHH 0x108d5b60 // FUNCTION: SHH 0x108d5c20 // STUB: SHH 0x108d5c40 // seqgen: functor statement // STUB: SHH 0x108d5da0 // seqgen: functor statement // FUNCTION: SHH 0x108d5e90 // FUNCTION: SHH 0x108d5eb0
SCRIPT_SEQUENCE(seq_Alex_Axe_Finish_Feral_Attempt, char_script_Alex, "Alex_Axe_Finish_Feral_Attempt", sq_idx_Alex_Axe_Finish_Feral_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Axe_Finish_Feral_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Axe_Light"; m_ScriptBinds.Add(TString("wpnAxe & charFeral")); m_ScriptBinds.Add(TString("wpnAxeUpg & charFeral")); SCRIPT_SEQUENCE_EVENTS(seq_Alex_Axe_Finish_Feral_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Feral_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Feral_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Feral_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Feral_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Axe_Finish_Feral_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Axe_Finish_Feral_Attempt) // FUNCTION: SHH 0x108d5ee0 // FUNCTION: SHH 0x108d5f30 // FUNCTION: SHH 0x108d6010 // FUNCTION: SHH 0x108d60d0 // STUB: SHH 0x108d60f0 // seqgen: functor statement // STUB: SHH 0x108d6250 // seqgen: functor statement // FUNCTION: SHH 0x108d6340 // FUNCTION: SHH 0x108d6360
short sq_idx_Alex_Axe_Finish_Axehead_Attempt;
SCRIPT_SEQUENCE(seq_Alex_Axe_Finish_Axehead_Attempt, char_script_Alex, "Alex_Axe_Finish_Axehead_Attempt", sq_idx_Alex_Axe_Finish_Axehead_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Axe_Finish_Axehead_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Knife_AHD_Finisher_Att"; m_ScriptBinds.Add(TString("wpnAxe & charAxehead")); m_ScriptBinds.Add(TString("wpnAxeUpg & charAxehead")); SCRIPT_SEQUENCE_EVENTS(seq_Alex_Axe_Finish_Axehead_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Axehead_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Axehead_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Axehead_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Axehead_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Axe_Finish_Axehead_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Axe_Finish_Axehead_Attempt) // FUNCTION: SHH 0x108d6390 // FUNCTION: SHH 0x108d63e0 // FUNCTION: SHH 0x108d64c0 // FUNCTION: SHH 0x108d6580 // STUB: SHH 0x108d65a0 // seqgen: functor statement // STUB: SHH 0x108d6700 // seqgen: functor statement // FUNCTION: SHH 0x108d67f0 // FUNCTION: SHH 0x108d6810

short sq_idx_Alex_Knife_Finish_Nurse_Attempt;
SCRIPT_SEQUENCE(seq_Alex_Knife_Finish_Nurse_Attempt, char_script_Alex, "Alex_Knife_Finish_Nurse_Attempt", sq_idx_Alex_Knife_Finish_Nurse_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Knife_Finish_Nurse_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Knife_Opener_v2"; SCRIPT_SEQUENCE_EVENTS(seq_Alex_Knife_Finish_Nurse_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Nurse_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Nurse_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Nurse_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Nurse_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Knife_Finish_Nurse_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Knife_Finish_Nurse_Attempt) short sq_idx_Alex_Pipe_Finish_Nurse_Attempt; // FUNCTION: SHH 0x108d6840 // FUNCTION: SHH 0x108d6890 // FUNCTION: SHH 0x108d68d0 // FUNCTION: SHH 0x108d6990 // STUB: SHH 0x108d69b0 // seqgen: functor statement // STUB: SHH 0x108d6b10 // seqgen: functor statement // FUNCTION: SHH 0x108d6c00 // FUNCTION: SHH 0x108d6c20
SCRIPT_SEQUENCE(seq_Alex_Pipe_Finish_Nurse_Attempt, char_script_Alex, "Alex_Pipe_Finish_Nurse_Attempt", sq_idx_Alex_Pipe_Finish_Nurse_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Pipe_Finish_Nurse_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Pipe_Opener"; m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); SCRIPT_SEQUENCE_EVENTS(seq_Alex_Pipe_Finish_Nurse_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Nurse_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Nurse_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Nurse_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Nurse_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Pipe_Finish_Nurse_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Pipe_Finish_Nurse_Attempt) short sq_idx_Alex_Axe_Finish_Nurse_Attempt; // FUNCTION: SHH 0x108d6c50 // FUNCTION: SHH 0x108d6ca0 // FUNCTION: SHH 0x108d6d80 // FUNCTION: SHH 0x108d6e40 // STUB: SHH 0x108d6e60 // seqgen: functor statement // STUB: SHH 0x108d6fc0 // seqgen: functor statement // FUNCTION: SHH 0x108d70b0 // FUNCTION: SHH 0x108d70d0
SCRIPT_SEQUENCE(seq_Alex_Axe_Finish_Nurse_Attempt, char_script_Alex, "Alex_Axe_Finish_Nurse_Attempt", sq_idx_Alex_Axe_Finish_Nurse_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Axe_Finish_Nurse_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Axe_Light"; m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); SCRIPT_SEQUENCE_EVENTS(seq_Alex_Axe_Finish_Nurse_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Nurse_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Nurse_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Nurse_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Nurse_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Axe_Finish_Nurse_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Axe_Finish_Nurse_Attempt) // FUNCTION: SHH 0x108d7100 // FUNCTION: SHH 0x108d7150 // FUNCTION: SHH 0x108d7230 // FUNCTION: SHH 0x108d72f0 // STUB: SHH 0x108d7310 // seqgen: functor statement // STUB: SHH 0x108d7470 // seqgen: functor statement // FUNCTION: SHH 0x108d7560 // FUNCTION: SHH 0x108d7580

short sq_idx_Alex_Knife_Finish_Needler_Attempt;
SCRIPT_SEQUENCE(seq_Alex_Knife_Finish_Needler_Attempt, char_script_Alex, "Alex_Knife_Finish_Needler_Attempt", sq_idx_Alex_Knife_Finish_Needler_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Knife_Finish_Needler_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Knife_Opener_v2"; SCRIPT_SEQUENCE_EVENTS(seq_Alex_Knife_Finish_Needler_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Needler_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Needler_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Needler_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Needler_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Knife_Finish_Needler_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Knife_Finish_Needler_Attempt) short sq_idx_Alex_Pipe_Finish_Needler_Attempt; // FUNCTION: SHH 0x108d75b0 // FUNCTION: SHH 0x108d7600 // FUNCTION: SHH 0x108d7640 // FUNCTION: SHH 0x108d7700 // STUB: SHH 0x108d7720 // seqgen: functor statement // STUB: SHH 0x108d7880 // seqgen: functor statement // FUNCTION: SHH 0x108d7970 // FUNCTION: SHH 0x108d7990
SCRIPT_SEQUENCE(seq_Alex_Pipe_Finish_Needler_Attempt, char_script_Alex, "Alex_Pipe_Finish_Needler_Attempt", sq_idx_Alex_Pipe_Finish_Needler_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Pipe_Finish_Needler_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Pipe_Opener"; m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); SCRIPT_SEQUENCE_EVENTS(seq_Alex_Pipe_Finish_Needler_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Needler_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Needler_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Needler_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Needler_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Pipe_Finish_Needler_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Pipe_Finish_Needler_Attempt) short sq_idx_Alex_Axe_Finish_Needler_Attempt; // FUNCTION: SHH 0x108d79c0 // FUNCTION: SHH 0x108d7a10 // FUNCTION: SHH 0x108d7af0 // FUNCTION: SHH 0x108d7bb0 // STUB: SHH 0x108d7bd0 // seqgen: functor statement // STUB: SHH 0x108d7d30 // seqgen: functor statement // FUNCTION: SHH 0x108d7e20 // FUNCTION: SHH 0x108d7e40
SCRIPT_SEQUENCE(seq_Alex_Axe_Finish_Needler_Attempt, char_script_Alex, "Alex_Axe_Finish_Needler_Attempt", sq_idx_Alex_Axe_Finish_Needler_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Axe_Finish_Needler_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Axe_Light"; m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); SCRIPT_SEQUENCE_EVENTS(seq_Alex_Axe_Finish_Needler_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Needler_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Needler_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Needler_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Needler_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Axe_Finish_Needler_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Axe_Finish_Needler_Attempt) // FUNCTION: SHH 0x108d7e70 // FUNCTION: SHH 0x108d7ec0 // FUNCTION: SHH 0x108d7fa0 // FUNCTION: SHH 0x108d8060 // STUB: SHH 0x108d8080 // seqgen: functor statement // STUB: SHH 0x108d81e0 // seqgen: functor statement // FUNCTION: SHH 0x108d82d0 // FUNCTION: SHH 0x108d82f0

short sq_idx_Alex_Knife_Finish_Siam_Attempt;
SCRIPT_SEQUENCE(seq_Alex_Knife_Finish_Siam_Attempt, char_script_Alex, "Alex_Knife_Finish_Siam_Attempt", sq_idx_Alex_Knife_Finish_Siam_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Knife_Finish_Siam_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Knife_Opener_v2"; SCRIPT_SEQUENCE_EVENTS(seq_Alex_Knife_Finish_Siam_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Siam_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Siam_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Siam_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Siam_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Knife_Finish_Siam_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Knife_Finish_Siam_Attempt) short sq_idx_Alex_Pipe_Finish_Siam_Attempt; // FUNCTION: SHH 0x108d8320 // FUNCTION: SHH 0x108d8370 // FUNCTION: SHH 0x108d83b0 // FUNCTION: SHH 0x108d8470 // STUB: SHH 0x108d8490 // seqgen: functor statement // STUB: SHH 0x108d85f0 // seqgen: functor statement // FUNCTION: SHH 0x108d86e0 // FUNCTION: SHH 0x108d8700
SCRIPT_SEQUENCE(seq_Alex_Pipe_Finish_Siam_Attempt, char_script_Alex, "Alex_Pipe_Finish_Siam_Attempt", sq_idx_Alex_Pipe_Finish_Siam_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Pipe_Finish_Siam_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Pipe_Opener"; m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); SCRIPT_SEQUENCE_EVENTS(seq_Alex_Pipe_Finish_Siam_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Siam_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Siam_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Siam_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Siam_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Pipe_Finish_Siam_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Pipe_Finish_Siam_Attempt) short sq_idx_Alex_Axe_Finish_Siam_Attempt; // FUNCTION: SHH 0x108d8730 // FUNCTION: SHH 0x108d8780 // FUNCTION: SHH 0x108d8860 // FUNCTION: SHH 0x108d8920 // STUB: SHH 0x108d8940 // seqgen: functor statement // STUB: SHH 0x108d8aa0 // seqgen: functor statement // FUNCTION: SHH 0x108d8b90 // FUNCTION: SHH 0x108d8bb0
SCRIPT_SEQUENCE(seq_Alex_Axe_Finish_Siam_Attempt, char_script_Alex, "Alex_Axe_Finish_Siam_Attempt", sq_idx_Alex_Axe_Finish_Siam_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Axe_Finish_Siam_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Axe_Light"; m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); SCRIPT_SEQUENCE_EVENTS(seq_Alex_Axe_Finish_Siam_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Siam_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Siam_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Siam_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Siam_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Axe_Finish_Siam_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Axe_Finish_Siam_Attempt) // FUNCTION: SHH 0x108d8be0 // FUNCTION: SHH 0x108d8c30 // FUNCTION: SHH 0x108d8d10 // FUNCTION: SHH 0x108d8dd0 // STUB: SHH 0x108d8df0 // seqgen: functor statement // STUB: SHH 0x108d8f50 // seqgen: functor statement // FUNCTION: SHH 0x108d9040 // FUNCTION: SHH 0x108d9060

short sq_idx_Alex_Knife_Finish_Smog_Attempt;
SCRIPT_SEQUENCE(seq_Alex_Knife_Finish_Smog_Attempt, char_script_Alex, "Alex_Knife_Finish_Smog_Attempt", sq_idx_Alex_Knife_Finish_Smog_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Knife_Finish_Smog_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Knife_Opener_v2"; SCRIPT_SEQUENCE_EVENTS(seq_Alex_Knife_Finish_Smog_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Smog_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Smog_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Smog_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Smog_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Knife_Finish_Smog_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Knife_Finish_Smog_Attempt) short sq_idx_Alex_Pipe_Finish_Smog_Attempt; // FUNCTION: SHH 0x108d9090 // FUNCTION: SHH 0x108d90e0 // FUNCTION: SHH 0x108d9120 // FUNCTION: SHH 0x108d91e0 // STUB: SHH 0x108d9200 // seqgen: functor statement // STUB: SHH 0x108d9360 // seqgen: functor statement // FUNCTION: SHH 0x108d9450 // FUNCTION: SHH 0x108d9470
SCRIPT_SEQUENCE(seq_Alex_Pipe_Finish_Smog_Attempt, char_script_Alex, "Alex_Pipe_Finish_Smog_Attempt", sq_idx_Alex_Pipe_Finish_Smog_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Pipe_Finish_Smog_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Pipe_Opener"; m_ScriptBinds.Add(TString("wpnPipe & charSmog")); m_ScriptBinds.Add(TString("wpnPipeUpg & charSmog")); SCRIPT_SEQUENCE_EVENTS(seq_Alex_Pipe_Finish_Smog_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Smog_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Smog_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Smog_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Smog_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Pipe_Finish_Smog_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Pipe_Finish_Smog_Attempt) short sq_idx_Alex_Axe_Finish_Smog_Attempt; // FUNCTION: SHH 0x108d94a0 // FUNCTION: SHH 0x108d94f0 // FUNCTION: SHH 0x108d95d0 // FUNCTION: SHH 0x108d9690 // STUB: SHH 0x108d96b0 // seqgen: functor statement // STUB: SHH 0x108d9810 // seqgen: functor statement // FUNCTION: SHH 0x108d9900 // FUNCTION: SHH 0x108d9920
SCRIPT_SEQUENCE(seq_Alex_Axe_Finish_Smog_Attempt, char_script_Alex, "Alex_Axe_Finish_Smog_Attempt", sq_idx_Alex_Axe_Finish_Smog_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Axe_Finish_Smog_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Axe_Light"; m_ScriptBinds.Add(TString("wpnAxe & charSmog")); m_ScriptBinds.Add(TString("wpnAxeUpg & charSmog")); SCRIPT_SEQUENCE_EVENTS(seq_Alex_Axe_Finish_Smog_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Smog_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Smog_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Smog_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Smog_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Axe_Finish_Smog_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Axe_Finish_Smog_Attempt) // FUNCTION: SHH 0x108d9950 // FUNCTION: SHH 0x108d99a0 // FUNCTION: SHH 0x108d9a80 // FUNCTION: SHH 0x108d9b40 // STUB: SHH 0x108d9b60 // seqgen: functor statement // STUB: SHH 0x108d9cc0 // seqgen: functor statement // FUNCTION: SHH 0x108d9db0 // FUNCTION: SHH 0x108d9dd0
short sq_idx_Alex_Knife_Finish_Order_Attempt;
SCRIPT_SEQUENCE(seq_Alex_Knife_Finish_Order_Attempt, char_script_Alex, "Alex_Knife_Finish_Order_Attempt", sq_idx_Alex_Knife_Finish_Order_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Knife_Finish_Order_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Knife_Opener_v2"; SCRIPT_SEQUENCE_EVENTS(seq_Alex_Knife_Finish_Order_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Order_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Order_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Order_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Knife_Finish_Order_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Knife_Finish_Order_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Knife_Finish_Order_Attempt) short sq_idx_Alex_Pipe_Finish_Order_Attempt; // FUNCTION: SHH 0x108d9e00 // FUNCTION: SHH 0x108d9e50 // FUNCTION: SHH 0x108d9e90 // FUNCTION: SHH 0x108d9f50 // STUB: SHH 0x108d9f70 // seqgen: functor statement // STUB: SHH 0x108da0d0 // seqgen: functor statement // FUNCTION: SHH 0x108da1c0 // FUNCTION: SHH 0x108da1e0
SCRIPT_SEQUENCE(seq_Alex_Pipe_Finish_Order_Attempt, char_script_Alex, "Alex_Pipe_Finish_Order_Attempt", sq_idx_Alex_Pipe_Finish_Order_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Pipe_Finish_Order_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Pipe_Opener"; m_ScriptBinds.Add(TString("wpnPipe & charOrder")); m_ScriptBinds.Add(TString("wpnPipeUpg & charOrder")); SCRIPT_SEQUENCE_EVENTS(seq_Alex_Pipe_Finish_Order_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Order_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Order_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Order_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_Finish_Order_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Pipe_Finish_Order_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Pipe_Finish_Order_Attempt) short sq_idx_Alex_Axe_Finish_Order_Attempt; // FUNCTION: SHH 0x108da210 // FUNCTION: SHH 0x108da260 // FUNCTION: SHH 0x108da340 // FUNCTION: SHH 0x108da400 // STUB: SHH 0x108da420 // seqgen: functor statement // STUB: SHH 0x108da580 // seqgen: functor statement // FUNCTION: SHH 0x108da670 // FUNCTION: SHH 0x108da690
SCRIPT_SEQUENCE(seq_Alex_Axe_Finish_Order_Attempt, char_script_Alex, "Alex_Axe_Finish_Order_Attempt", sq_idx_Alex_Axe_Finish_Order_Attempt) SCRIPT_SEQUENCE_INIT(seq_Alex_Axe_Finish_Order_Attempt) m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Axe_Light"; m_ScriptBinds.Add(TString("wpnAxe & charOrder")); m_ScriptBinds.Add(TString("wpnAxeUpg & charOrder")); SCRIPT_SEQUENCE_EVENTS(seq_Alex_Axe_Finish_Order_Attempt) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Order_Attempt, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Order_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Order_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) SCRIPT_SEQUENCE_EVENT(seq_Alex_Axe_Finish_Order_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Alex_Axe_Finish_Order_Attempt, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Axe_Finish_Order_Attempt) // FUNCTION: SHH 0x108da6c0 // FUNCTION: SHH 0x108da710 // FUNCTION: SHH 0x108da7f0 // FUNCTION: SHH 0x108da8b0 // STUB: SHH 0x108da8d0 // seqgen: functor statement // STUB: SHH 0x108daa30 // seqgen: functor statement // FUNCTION: SHH 0x108dab20 // FUNCTION: SHH 0x108dab40

// FUNCTION: SHH 0x108dc4a0 ??1?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@UAE@XZ
template TArray<scripting::TSequenceEvent<scripting::TFrameRangeCondition> >::~TArray();
// FUNCTION: SHH 0x108dc5b0 ?OnHeapSwitch@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@UAEXXZ
template void TArray<scripting::TSequenceEvent<scripting::TFrameRangeCondition> >::OnHeapSwitch();
// FUNCTION: SHH 0x108dc5f0 ?OnHeapReset@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@UAEXXZ
template void TArray<scripting::TSequenceEvent<scripting::TFrameRangeCondition> >::OnHeapReset();
// FUNCTION: SHH 0x108dc6d0 ??1?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@UAE@XZ
template TArray<scripting::TSequenceEvent<scripting::TAnimEventCondition> >::~TArray();
// FUNCTION: SHH 0x108dc7e0 ?OnHeapSwitch@?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@UAEXXZ
template void TArray<scripting::TSequenceEvent<scripting::TAnimEventCondition> >::OnHeapSwitch();
// FUNCTION: SHH 0x108dc820 ?OnHeapReset@?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@UAEXXZ
template void TArray<scripting::TSequenceEvent<scripting::TAnimEventCondition> >::OnHeapReset();
// FUNCTION: SHH 0x108dc900 ??1?$TArray@UTLinkedSequence@scripting@@@@UAE@XZ
template TArray<scripting::TLinkedSequence>::~TArray();
// FUNCTION: SHH 0x108dca10 ?OnHeapSwitch@?$TArray@UTLinkedSequence@scripting@@@@UAEXXZ
template void TArray<scripting::TLinkedSequence>::OnHeapSwitch();
// FUNCTION: SHH 0x108dca50 ?OnHeapReset@?$TArray@UTLinkedSequence@scripting@@@@UAEXXZ
template void TArray<scripting::TLinkedSequence>::OnHeapReset();
// FUNCTION: SHH 0x108dcb30 ??_G?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108dcb70 ??_G?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108dcbb0 ??_G?$TArray@UTLinkedSequence@scripting@@@@UAEPAXI@Z
