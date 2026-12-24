// SHV_PyrHead_SeqAttack.cpp
#include "SHV_PyramidHeadCharacter.h"
#include "AutoGenCharSeq.h"


// Two-handed upward stab. The sword can hit from frame 31 to 163, and the player is offered no perfect dodge.
short sq_idx_PH_StabUp;
SCRIPT_SEQUENCE(seq_PH_StabUp, char_script_PyramidHead, "PH_StabUp", sq_idx_PH_StabUp) // FUNCTION: SHH 0x10a614b0

SCRIPT_SEQUENCE_INIT(seq_PH_StabUp) // FUNCTION: SHH 0x10a61500
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "pyh_2hndsword_stabu";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_PH_StabUp) // FUNCTION: SHH 0x10a61550

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a61770

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a61790
	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a617b0

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a617e0


	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TFrameRangeCondition condition(0, 30, -1), ) // FUNCTION: SHH 0x10a61810
	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TFrameRangeCondition condition(31, 31, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, true);) // FUNCTION: SHH 0x10a61830

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TFrameRangeCondition condition(32, 162, -1), ) // FUNCTION: SHH 0x10a61860
	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TFrameRangeCondition condition(163, 163, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a61880

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TFrameRangeCondition condition(164, -1, -1), ) // FUNCTION: SHH 0x10a618b0
SCRIPT_SEQUENCE_TICK(seq_PH_StabUp, char_script_PyramidHead) // FUNCTION: SHH 0x10a618d0


SCRIPT_SEQUENCE_INSTANCE(seq_PH_StabUp)

// Two-handed forward stab. The sword can hit from frame 45 to 60. A perfect dodge roll to the right is offered
// in ticks 20 to 35.
short sq_idx_PH_StabForward;
SCRIPT_SEQUENCE(seq_PH_StabForward, char_script_PyramidHead, "PH_StabForward", sq_idx_PH_StabForward) // FUNCTION: SHH 0x10a61900

SCRIPT_SEQUENCE_INIT(seq_PH_StabForward) // FUNCTION: SHH 0x10a61950
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "pyh_2hndsword_stabf";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_PH_StabForward) // FUNCTION: SHH 0x10a619a0

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a61bc0

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a61be0
	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a61c00


	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a61c30


	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x10a61c60
	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, true);) // FUNCTION: SHH 0x10a61c80

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TFrameRangeCondition condition(46, 59, -1), ) // FUNCTION: SHH 0x10a61cb0
	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TFrameRangeCondition condition(60, 60, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a61cd0

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TFrameRangeCondition condition(61, -1, -1), ) // FUNCTION: SHH 0x10a61d00
SCRIPT_SEQUENCE_TICK(seq_PH_StabForward, char_script_PyramidHead) // FUNCTION: SHH 0x10a61d20
	c.Melee_OfferPerfectDefense("DodgeRoll_R", 25, 35, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_PH_StabForward)

// Overhead smash with the sword, which can hit from frame 85 to 94. A perfect dodge roll to the right is
// offered in ticks 55 to 75. Then plays the move back to the idle.
short sq_idx_PH_Smash;
SCRIPT_SEQUENCE(seq_PH_Smash, char_script_PyramidHead, "PH_Smash", sq_idx_PH_Smash) // FUNCTION: SHH 0x10a61d60

SCRIPT_SEQUENCE_INIT(seq_PH_Smash) // FUNCTION: SHH 0x10a61db0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "pyh_overheadsmash";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_PH_Smash) // FUNCTION: SHH 0x10a61e00

	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a62020

	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a62040
	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a62060


	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_PH_Smash_Trans_Idle, 0, 0, false);) // FUNCTION: SHH 0x10a62090


	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TFrameRangeCondition condition(0, 84, -1), ) // FUNCTION: SHH 0x10a620c0
	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TFrameRangeCondition condition(85, 85, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, true);) // FUNCTION: SHH 0x10a620e0

	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TFrameRangeCondition condition(86, 93, -1), ) // FUNCTION: SHH 0x10a62110
	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TFrameRangeCondition condition(94, 94, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a62130

	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TFrameRangeCondition condition(95, -1, -1), ) // FUNCTION: SHH 0x10a62160
SCRIPT_SEQUENCE_TICK(seq_PH_Smash, char_script_PyramidHead) // FUNCTION: SHH 0x10a62180
	c.Melee_OfferPerfectDefense("DodgeRoll_R", 60, 75, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_PH_Smash)

// First half of the double swing. The sword can hit from frame 48 to 62, and a perfect dodge roll to the left
// is offered in ticks 18 to 43. Always goes on to PH_Slice_Right when the clip ends.
short sq_idx_PH_Slice_Left;
SCRIPT_SEQUENCE(seq_PH_Slice_Left, char_script_PyramidHead, "PH_Slice_Left", sq_idx_PH_Slice_Left) // FUNCTION: SHH 0x10a621c0

SCRIPT_SEQUENCE_INIT(seq_PH_Slice_Left) // FUNCTION: SHH 0x10a62210
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "pyh_doubleswing";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_PH_Slice_Left) // FUNCTION: SHH 0x10a62260

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a62480

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a624a0
	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a624c0

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Trans(sq_idx_PH_Slice_Right, 0, 100, 0.0f, false);) // FUNCTION: SHH 0x10a624f0


	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TFrameRangeCondition condition(0, 47, -1), ) // FUNCTION: SHH 0x10a62530
	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TFrameRangeCondition condition(48, 48, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, true);) // FUNCTION: SHH 0x10a62550

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TFrameRangeCondition condition(49, 61, -1), ) // FUNCTION: SHH 0x10a62580
	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TFrameRangeCondition condition(62, 62, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a625a0

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TFrameRangeCondition condition(95, 100, -1), ) // FUNCTION: SHH 0x10a625d0
SCRIPT_SEQUENCE_TICK(seq_PH_Slice_Left, char_script_PyramidHead) // FUNCTION: SHH 0x10a625f0
	c.Melee_OfferPerfectDefense("DodgeRoll_L", 23, 43, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_PH_Slice_Left)

// Second half of the double swing, from frame 100 of the same clip. A crawl until frame 103 leaves time for a
// perfect dodge roll to the right. The sword can hit from frame 114 to 124.
short sq_idx_PH_Slice_Right;
SCRIPT_SEQUENCE(seq_PH_Slice_Right, char_script_PyramidHead, "PH_Slice_Right", sq_idx_PH_Slice_Right) // FUNCTION: SHH 0x10a62630

SCRIPT_SEQUENCE_INIT(seq_PH_Slice_Right) // FUNCTION: SHH 0x10a62680
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "pyh_doubleswing";
	m_speed = 0.1f;


SCRIPT_SEQUENCE_EVENTS(seq_PH_Slice_Right) // FUNCTION: SHH 0x10a626d0

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a629a0

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a629c0
	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a629e0

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a62a10


	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TFrameRangeCondition condition(0, 102, -1), ) // FUNCTION: SHH 0x10a62a40
	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TFrameRangeCondition condition(103, 103, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a62a60

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TFrameRangeCondition condition(104, 113, -1), ) // FUNCTION: SHH 0x10a62a90
	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TFrameRangeCondition condition(114, 114, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, true);) // FUNCTION: SHH 0x10a62ab0

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TFrameRangeCondition condition(115, 123, -1), ) // FUNCTION: SHH 0x10a62ae0
	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TFrameRangeCondition condition(124, 124, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a62b00

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TFrameRangeCondition condition(125, -1, -1), ) // FUNCTION: SHH 0x10a62b30
SCRIPT_SEQUENCE_TICK(seq_PH_Slice_Right, char_script_PyramidHead) // FUNCTION: SHH 0x10a62b50
	c.Melee_OfferPerfectDefense("DodgeRoll_R", 100, 104, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_PH_Slice_Right)
