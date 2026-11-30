// SHV_Amnion_SeqGrapple.cpp
#include "SHV_AmnionCharacter.h"
#include "SHV_SequenceCategories.h"








short sq_idx_Amnion_BF_ThrowAttempt;
SCRIPT_SEQUENCE(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, "Amnion_BF_ThrowAttempt", sq_idx_Amnion_BF_ThrowAttempt) // FUNCTION: SHH 0x10aa1700

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_ThrowAttempt) // FUNCTION: SHH 0x10aa1750
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_Attempt";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_ThrowAttempt) // FUNCTION: SHH 0x10aa17a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa1a70
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10aa1a90


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10aa1ad0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aa1af0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(0, 97, -1), ) // FUNCTION: SHH 0x10aa1b20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(98, 98, 0), ) // STUB: SHH 0x10aa1b40 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(99, 101, -1), ) // FUNCTION: SHH 0x10aa1ba0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(102, 102, 0), ) // STUB: SHH 0x10aa1bc0 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(103, 107, -1), ) // FUNCTION: SHH 0x10aa1c30
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(108, 108, 0), ) // STUB: SHH 0x10aa1c50 // seqgen: functor statement




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(109, -1, -1), ) // FUNCTION: SHH 0x10aa1cc0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_ThrowAttempt, char_script_Amnion) // FUNCTION: SHH 0x10aa1ce0
	c.Melee_OfferPerfectDefense("DodgeRoll_B", 90, 90, 60);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_ThrowAttempt)

short sq_idx_Amnion_BF_GroundThrowAttempt;
SCRIPT_SEQUENCE(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, "Amnion_BF_GroundThrowAttempt", sq_idx_Amnion_BF_GroundThrowAttempt) // FUNCTION: SHH 0x10aa1d20

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_GroundThrowAttempt) // FUNCTION: SHH 0x10aa1d70
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_Attempt";
	m_speed = 1.1f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_GroundThrowAttempt) // FUNCTION: SHH 0x10aa1dd0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa20a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10aa20c0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10aa2100


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aa2120


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(0, 97, -1), ) // FUNCTION: SHH 0x10aa2150
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(98, 98, 0), ) // STUB: SHH 0x10aa2170 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(99, 101, -1), ) // FUNCTION: SHH 0x10aa21d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(102, 102, 0), ) // STUB: SHH 0x10aa21f0 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(103, 107, -1), ) // FUNCTION: SHH 0x10aa2260
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(108, 108, 0), ) // STUB: SHH 0x10aa2280 // seqgen: functor statement




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(109, -1, -1), ) // FUNCTION: SHH 0x10aa22f0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion) // FUNCTION: SHH 0x10aa2310
	c.Melee_OfferPerfectDefense("DodgeRoll_B", 90, 90, 60);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_GroundThrowAttempt)

short sq_idx_Amnion_BF_Throw_GA;
SCRIPT_SEQUENCE(seq_Amnion_BF_Throw_GA, char_script_Amnion, "Amnion_BF_Throw_GA", sq_idx_Amnion_BF_Throw_GA) // FUNCTION: SHH 0x10aa2350

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_Throw_GA) // FUNCTION: SHH 0x10aa23a0
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_AMN_BF_Throw";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_Throw_GA) // FUNCTION: SHH 0x10aa23d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GA, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa24b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GA, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10aa24d0 // seqgen: functor call arguments







	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GA, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Grapple_Release();) // FUNCTION: SHH 0x10aa2530


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GA, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // STUB: SHH 0x10aa2550 // seqgen: functor call



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GA, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aa2590
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_Throw_GA, char_script_Amnion) // FUNCTION: SHH 0x10aa25b0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_Throw_GA)
