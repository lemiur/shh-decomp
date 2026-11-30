// SHV_AxeHead_SeqGrappleReact.cpp
#include "SHV_AxeHeadCharacter.h"







short sq_idx_Alex_Finisher_AxeHead_Pipe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, "Alex_Finisher_AxeHead_Pipe_GR", sq_idx_Alex_Finisher_AxeHead_Pipe_GR) // FUNCTION: SHH 0x10997e60

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_AxeHead_Pipe_GR) // FUNCTION: SHH 0x10997eb0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "GR_ALX_Pipe_AHD_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_AxeHead_Pipe_GR) // FUNCTION: SHH 0x10997f10
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109981c0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x109981e0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // STUB: SHH 0x10998220 // seqgen: functor unexpected prologue




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(0, 41, -1), ) // FUNCTION: SHH 0x10998320
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(42, 42, 0), ) // STUB: SHH 0x10998340 // seqgen: functor unexpected prologue


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(43, 97, -1), ) // FUNCTION: SHH 0x10998430
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(98, 98, 0), ) // STUB: SHH 0x10998450 // seqgen: functor unexpected prologue


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(99, 166, -1), ) // FUNCTION: SHH 0x10998540
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(167, 167, 0), ) // STUB: SHH 0x10998560 // seqgen: functor unexpected prologue


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(168, 250, -1), ) // FUNCTION: SHH 0x10998650
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead) // FUNCTION: SHH 0x10998670

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_AxeHead_Pipe_GR)




short sq_idx_Alex_Finisher_AxeHead_Knife_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, "Alex_Finisher_AxeHead_Knife_GR", sq_idx_Alex_Finisher_AxeHead_Knife_GR) // FUNCTION: SHH 0x109986a0

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_AxeHead_Knife_GR) // FUNCTION: SHH 0x109986f0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "GR_ALX_Knife_AHD_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_AxeHead_Knife_GR) // FUNCTION: SHH 0x10998750
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10998a00
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10998a20 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // STUB: SHH 0x10998a60 // seqgen: functor unexpected prologue




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x10998b60
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(45, 45, 0), ) // STUB: SHH 0x10998b80 // seqgen: functor unexpected prologue

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(46, 85, -1), ) // FUNCTION: SHH 0x10998c70
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(86, 86, 0), ) // STUB: SHH 0x10998c90 // seqgen: functor unexpected prologue






	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(86, 133, -1), ) // FUNCTION: SHH 0x10998f50
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(134, 134, 0), ) // STUB: SHH 0x10998f70 // seqgen: functor unexpected prologue








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(135, -1, -1), ) // FUNCTION: SHH 0x10999220
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead) // FUNCTION: SHH 0x10999240

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_AxeHead_Knife_GR)




short sq_idx_Alex_Finisher_AxeHead_Axe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, "Alex_Finisher_AxeHead_Axe_GR", sq_idx_Alex_Finisher_AxeHead_Axe_GR) // FUNCTION: SHH 0x10999270

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_AxeHead_Axe_GR) // FUNCTION: SHH 0x109992c0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "GR_ALX_Axe_AHD_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_AxeHead_Axe_GR) // FUNCTION: SHH 0x10999320
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109995d0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x109995f0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // STUB: SHH 0x10999630 // seqgen: functor unexpected prologue





	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x10999740
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(45, 45, 0), ) // STUB: SHH 0x10999760 // seqgen: functor unexpected prologue

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(46, 131, -1), ) // FUNCTION: SHH 0x10999850
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(132, 132, 0), ) // STUB: SHH 0x10999870 // seqgen: functor unexpected prologue

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(133, 201, -1), ) // FUNCTION: SHH 0x10999960
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(202, 202, 0), ) // STUB: SHH 0x10999980 // seqgen: functor unexpected prologue



	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(201, -1, -1), ) // FUNCTION: SHH 0x10999b20
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead) // STUB: SHH 0x10999b40 // seqgen: tick unexpected prologue










SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_AxeHead_Axe_GR)



short sq_idx_Saw_HeavyEnder_Axehead_GR;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, "Saw_HeavyEnder_Axehead_GR", sq_idx_Saw_HeavyEnder_Axehead_GR) // FUNCTION: SHH 0x10999d20

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Axehead_GR) // FUNCTION: SHH 0x10999d70
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "gr_alx_saw_ahd_heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Axehead_GR) // FUNCTION: SHH 0x10999dc0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10999ea0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10999ec0 // seqgen: functor unexpected prologue









	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x1099a0a0 // seqgen: functor unexpected prologue



	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099a1a0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099a1d0
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead) // FUNCTION: SHH 0x1099a1f0

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Axehead_GR)
