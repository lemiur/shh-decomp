// SHV_Feral_SeqAttack.cpp
#include "SHV_FeralCharacter.h"
#include "AutoGenCharSeq.h"













short sq_idx_Feral_Grapple_Attempt;
SCRIPT_SEQUENCE(seq_Feral_Grapple_Attempt, char_script_Feral, "Feral_Grapple_Attempt", sq_idx_Feral_Grapple_Attempt) // FUNCTION: SHH 0x10963830

SCRIPT_SEQUENCE_INIT(seq_Feral_Grapple_Attempt) // FUNCTION: SHH 0x10963880
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_LeapingBite_AttemptF";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Grapple_Attempt) // FUNCTION: SHH 0x109638c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10963a40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10963a60 // seqgen: functor statement















	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x10963ac0 // seqgen: functor statement









	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // STUB: SHH 0x10963b40 // seqgen: functor statement





	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TFrameRangeCondition condition(0, 20, -1), ) // FUNCTION: SHH 0x10963ba0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TFrameRangeCondition condition(21, 21, 0), ) // STUB: SHH 0x10963bc0 // seqgen: functor statement







	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TFrameRangeCondition condition(22, 34, -1), ) // FUNCTION: SHH 0x10963c30
SCRIPT_SEQUENCE_TICK(seq_Feral_Grapple_Attempt, char_script_Feral) // STUB: SHH 0x10963c50 // seqgen: tick statement








SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Grapple_Attempt)



short sq_idx_Feral_BackGrapple_Attempt;
SCRIPT_SEQUENCE(seq_Feral_BackGrapple_Attempt, char_script_Feral, "Feral_BackGrapple_Attempt", sq_idx_Feral_BackGrapple_Attempt) // FUNCTION: SHH 0x10963cd0

SCRIPT_SEQUENCE_INIT(seq_Feral_BackGrapple_Attempt) // FUNCTION: SHH 0x10963d20
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_LeapingBite_AttemptF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_BackGrapple_Attempt) // FUNCTION: SHH 0x10963d60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10963ec0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x10963ee0 // seqgen: functor statement








	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // STUB: SHH 0x10963f70 // seqgen: functor statement





	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TFrameRangeCondition condition(0, 26, -1), ) // FUNCTION: SHH 0x10963fd0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TFrameRangeCondition condition(27, 27, 0), ) // STUB: SHH 0x10963ff0 // seqgen: functor statement








	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TFrameRangeCondition condition(28, 34, -1), ) // FUNCTION: SHH 0x10964090
SCRIPT_SEQUENCE_TICK(seq_Feral_BackGrapple_Attempt, char_script_Feral) // STUB: SHH 0x109640b0 // seqgen: tick statement















SCRIPT_SEQUENCE_INSTANCE(seq_Feral_BackGrapple_Attempt)


short sq_idx_Feral_Grapple_Attempt_StalkRight;
SCRIPT_SEQUENCE(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, "Feral_Grapple_Attempt_StalkRight", sq_idx_Feral_Grapple_Attempt_StalkRight) // FUNCTION: SHH 0x109641b0

SCRIPT_SEQUENCE_INIT(seq_Feral_Grapple_Attempt_StalkRight) // FUNCTION: SHH 0x10964200
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_LeapingBite_AttemptF_R";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Grapple_Attempt_StalkRight) // FUNCTION: SHH 0x10964240
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109643c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x109643e0 // seqgen: functor statement











	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x10964440 // seqgen: functor statement









	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // STUB: SHH 0x109644e0 // seqgen: functor statement





	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10964540
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TFrameRangeCondition condition(46, 46, 0), ) // STUB: SHH 0x10964560 // seqgen: functor statement








	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TFrameRangeCondition condition(47, 58, -1), ) // FUNCTION: SHH 0x109645f0
SCRIPT_SEQUENCE_TICK(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral) // STUB: SHH 0x10964610 // seqgen: tick statement








SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Grapple_Attempt_StalkRight)



short sq_idx_Feral_Grapple_Attempt_StalkLeft;
SCRIPT_SEQUENCE(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, "Feral_Grapple_Attempt_StalkLeft", sq_idx_Feral_Grapple_Attempt_StalkLeft) // FUNCTION: SHH 0x10964690

SCRIPT_SEQUENCE_INIT(seq_Feral_Grapple_Attempt_StalkLeft) // FUNCTION: SHH 0x109646e0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_LeapingBite_AttemptF_L";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Grapple_Attempt_StalkLeft) // FUNCTION: SHH 0x10964720
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109648a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x109648c0 // seqgen: functor statement











	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x10964920 // seqgen: functor statement









	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // STUB: SHH 0x109649c0 // seqgen: functor statement





	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10964a20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TFrameRangeCondition condition(46, 46, 0), ) // STUB: SHH 0x10964a40 // seqgen: functor statement








	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TFrameRangeCondition condition(47, 58, -1), ) // FUNCTION: SHH 0x10964ad0
SCRIPT_SEQUENCE_TICK(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral) // STUB: SHH 0x10964af0 // seqgen: tick statement








SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Grapple_Attempt_StalkLeft)



short sq_idx_Feral_Knockdown_AttemptL;
SCRIPT_SEQUENCE(seq_Feral_Knockdown_AttemptL, char_script_Feral, "Feral_Knockdown_AttemptL", sq_idx_Feral_Knockdown_AttemptL) // FUNCTION: SHH 0x10964b70

SCRIPT_SEQUENCE_INIT(seq_Feral_Knockdown_AttemptL) // FUNCTION: SHH 0x10964bc0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_speed = 0.8f;
	m_animName = "FRL_LeapingBite_AttemptL_lower";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Knockdown_AttemptL) // FUNCTION: SHH 0x10964c00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10964e20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bJumpInAir = true;) // FUNCTION: SHH 0x10964e40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10964e60


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bJumpInAir = false;) // FUNCTION: SHH 0x10964e90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10964eb0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TFrameRangeCondition condition(17, 17, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10964ed0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TFrameRangeCondition condition(18, 25, -1), ) // FUNCTION: SHH 0x10964f00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TFrameRangeCondition condition(26, 26, 0),

		c.bJumpInAir = false;) // FUNCTION: SHH 0x10964f20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TFrameRangeCondition condition(27, 30, -1), ) // FUNCTION: SHH 0x10964f40
SCRIPT_SEQUENCE_TICK(seq_Feral_Knockdown_AttemptL, char_script_Feral) // STUB: SHH 0x10964f60 // seqgen: tick statement




SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Knockdown_AttemptL)



short sq_idx_Feral_Knockdown_AttemptR;
SCRIPT_SEQUENCE(seq_Feral_Knockdown_AttemptR, char_script_Feral, "Feral_Knockdown_AttemptR", sq_idx_Feral_Knockdown_AttemptR) // FUNCTION: SHH 0x10964fd0

SCRIPT_SEQUENCE_INIT(seq_Feral_Knockdown_AttemptR) // FUNCTION: SHH 0x10965020
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_speed = 0.6f;
	m_animName = "FRL_LeapingBite_AttemptR_lower";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Knockdown_AttemptR) // FUNCTION: SHH 0x10965060
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10965280
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bJumpInAir = true;) // FUNCTION: SHH 0x109652a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109652c0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bJumpInAir = false;) // FUNCTION: SHH 0x109652f0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10965310
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TFrameRangeCondition condition(17, 17, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10965330

	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TFrameRangeCondition condition(18, 25, -1), ) // FUNCTION: SHH 0x10965360
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TFrameRangeCondition condition(26, 26, 0),

		c.bJumpInAir = false;) // FUNCTION: SHH 0x10965380
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TFrameRangeCondition condition(27, 30, -1), ) // FUNCTION: SHH 0x109653a0
SCRIPT_SEQUENCE_TICK(seq_Feral_Knockdown_AttemptR, char_script_Feral) // STUB: SHH 0x109653c0 // seqgen: tick statement




SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Knockdown_AttemptR)



short sq_idx_Feral_ClawSwipe;
SCRIPT_SEQUENCE(seq_Feral_ClawSwipe, char_script_Feral, "Feral_ClawSwipe", sq_idx_Feral_ClawSwipe) // FUNCTION: SHH 0x10965430

SCRIPT_SEQUENCE_INIT(seq_Feral_ClawSwipe) // FUNCTION: SHH 0x10965480
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_ClawSwipe_v2";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ClawSwipe) // FUNCTION: SHH 0x109654c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109658d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_SetSpeed(0.35f, 0);) // FUNCTION: SHH 0x109658f0





	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x10965920 // seqgen: functor statement








	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10965960


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x10965990
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(9, 9, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109659b0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(10, 17, -1), ) // FUNCTION: SHH 0x109659e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(18, 18, 0), c.Home(20, 0, 0, 25.0f, 1e+02f, 0);) // FUNCTION: SHH 0x10965a00



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(19, 22, -1), ) // FUNCTION: SHH 0x10965a40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(23, 23, 0), ) // STUB: SHH 0x10965a60 // seqgen: functor statement






	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(24, 35, -1), ) // FUNCTION: SHH 0x10965ab0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(36, 36, 0), ) // STUB: SHH 0x10965ad0 // seqgen: functor statement






	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(37, 57, -1), ) // FUNCTION: SHH 0x10965b20






	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(58, 58, 0), ) // FUNCTION: SHH 0x10965b40






	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(59, -1, -1), ) // FUNCTION: SHH 0x10965b60
SCRIPT_SEQUENCE_TICK(seq_Feral_ClawSwipe, char_script_Feral) // FUNCTION: SHH 0x10965b80
	c.Melee_OfferPerfectDefense("Dodge_L", 13, 13, 10);


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ClawSwipe)



short sq_idx_Feral_ClawSwipe_StalkLeft;
SCRIPT_SEQUENCE(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, "Feral_ClawSwipe_StalkLeft", sq_idx_Feral_ClawSwipe_StalkLeft) // FUNCTION: SHH 0x10965bc0

SCRIPT_SEQUENCE_INIT(seq_Feral_ClawSwipe_StalkLeft) // FUNCTION: SHH 0x10965c10
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "FRL_ClawSwipe_L";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ClawSwipe_StalkLeft) // FUNCTION: SHH 0x10965c50
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10965e70














	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10965e90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x10965eb0 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10965ef0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TFrameRangeCondition condition(0, 30, -1), ) // FUNCTION: SHH 0x10965f20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TFrameRangeCondition condition(31, 31, 0), ) // STUB: SHH 0x10965f40 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TFrameRangeCondition condition(32, 38, -1), ) // FUNCTION: SHH 0x10965f90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TFrameRangeCondition condition(39, 39, 0), ) // STUB: SHH 0x10965fb0 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x10966000
SCRIPT_SEQUENCE_TICK(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral) // FUNCTION: SHH 0x10966020
	c.Melee_OfferPerfectDefense("Dodge_L", 23, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ClawSwipe_StalkLeft)



short sq_idx_Feral_ClawSwipe_StalkRight;
SCRIPT_SEQUENCE(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, "Feral_ClawSwipe_StalkRight", sq_idx_Feral_ClawSwipe_StalkRight) // FUNCTION: SHH 0x10966060

SCRIPT_SEQUENCE_INIT(seq_Feral_ClawSwipe_StalkRight) // FUNCTION: SHH 0x109660b0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "FRL_ClawSwipe_R";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ClawSwipe_StalkRight) // FUNCTION: SHH 0x109660f0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10966310
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10966330 // seqgen: functor statement














	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x10966360 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109663a0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TFrameRangeCondition condition(0, 30, -1), ) // FUNCTION: SHH 0x109663d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TFrameRangeCondition condition(31, 31, 0), ) // STUB: SHH 0x109663f0 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TFrameRangeCondition condition(32, 38, -1), ) // FUNCTION: SHH 0x10966440
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TFrameRangeCondition condition(39, 39, 0), ) // STUB: SHH 0x10966460 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x109664b0
SCRIPT_SEQUENCE_TICK(seq_Feral_ClawSwipe_StalkRight, char_script_Feral) // FUNCTION: SHH 0x109664d0
	c.Melee_OfferPerfectDefense("Dodge_L", 23, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ClawSwipe_StalkRight)











short sq_idx_Feral_HeadButt_Left;
SCRIPT_SEQUENCE(seq_Feral_HeadButt_Left, char_script_Feral, "Feral_HeadButt_Left", sq_idx_Feral_HeadButt_Left) // FUNCTION: SHH 0x10966510

SCRIPT_SEQUENCE_INIT(seq_Feral_HeadButt_Left) // FUNCTION: SHH 0x10966560
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_run);

	m_animName = "FRL_HeadButtL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_HeadButt_Left) // FUNCTION: SHH 0x109665b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10966a10




	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10966a30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10966a50









	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10966a80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10966aa0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(17, 17, 0), ) // STUB: SHH 0x10966ac0 // seqgen: functor statement






	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(18, 18, 0), ) // STUB: SHH 0x10966b40 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(19, 19, 0), ) // STUB: SHH 0x10966ba0 // seqgen: functor statement





	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(20, 20, 0), ) // STUB: SHH 0x10966c10 // seqgen: functor statement









	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(21, 21, 0), ) // FUNCTION: SHH 0x10966c80


	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(22, 22, 0), ) // FUNCTION: SHH 0x10966ca0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(23, 29, -1), ) // FUNCTION: SHH 0x10966cc0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(30, 30, 0), ) // FUNCTION: SHH 0x10966ce0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(31, 34, -1), ) // FUNCTION: SHH 0x10966d00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(35, 35, 0),


		c.Coll_EnableOffensive(c.m_capsule_Dhead, false);
		c.CurSequence_SetCategory(66, false, -1);) // FUNCTION: SHH 0x10966d20



	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(36, -1, -1), ) // FUNCTION: SHH 0x10966d60
SCRIPT_SEQUENCE_TICK(seq_Feral_HeadButt_Left, char_script_Feral) // FUNCTION: SHH 0x10966d80
	c.Melee_OfferPerfectDefense("Dodge_L", 20, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_HeadButt_Left)



short sq_idx_Feral_HeadButt_Right;
SCRIPT_SEQUENCE(seq_Feral_HeadButt_Right, char_script_Feral, "Feral_HeadButt_Right", sq_idx_Feral_HeadButt_Right) // FUNCTION: SHH 0x10966dc0

SCRIPT_SEQUENCE_INIT(seq_Feral_HeadButt_Right) // FUNCTION: SHH 0x10966e10
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_run);

	m_animName = "FRL_HeadButtR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_HeadButt_Right) // FUNCTION: SHH 0x10966e60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10967070

	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10967090
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109670b0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x109670e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TFrameRangeCondition condition(20, 20, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, true);) // FUNCTION: SHH 0x10967100





	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TFrameRangeCondition condition(21, 29, -1), ) // FUNCTION: SHH 0x10967130
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TFrameRangeCondition condition(30, 30, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, false);) // FUNCTION: SHH 0x10967150

	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10967180
SCRIPT_SEQUENCE_TICK(seq_Feral_HeadButt_Right, char_script_Feral) // FUNCTION: SHH 0x109671a0
	c.Melee_OfferPerfectDefense("Dodge_R", 20, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_HeadButt_Right)












































































































































































short sq_idx_Feral_RunF_Attack;
SCRIPT_SEQUENCE(seq_Feral_RunF_Attack, char_script_Feral, "Feral_RunF_Attack", sq_idx_Feral_RunF_Attack) // FUNCTION: SHH 0x109671e0

SCRIPT_SEQUENCE_INIT(seq_Feral_RunF_Attack) // FUNCTION: SHH 0x10967230
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);



	m_speed = 0.8f;
	m_animName = "FRL_RunF_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_RunF_Attack) // FUNCTION: SHH 0x10967280
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10967360
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10967380 // seqgen: functor member argument


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x109673b0 // seqgen: functor member argument


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Blend(sq_idx_Feral_RunF_Attack2, 0, 10, false);

		c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x109673e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10967430
SCRIPT_SEQUENCE_TICK(seq_Feral_RunF_Attack, char_script_Feral) // STUB: SHH 0x10967450 // seqgen: tick statement










SCRIPT_SEQUENCE_INSTANCE(seq_Feral_RunF_Attack)



short sq_idx_Feral_RunF_Attack2;
SCRIPT_SEQUENCE(seq_Feral_RunF_Attack2, char_script_Feral, "Feral_RunF_Attack2", sq_idx_Feral_RunF_Attack2) // FUNCTION: SHH 0x10967550

SCRIPT_SEQUENCE_INIT(seq_Feral_RunF_Attack2) // FUNCTION: SHH 0x109675a0
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);


	m_speed = 0.8f;
	m_animName = "FRL_ScurryF";


SCRIPT_SEQUENCE_EVENTS(seq_Feral_RunF_Attack2) // FUNCTION: SHH 0x109675f0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack2, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109676d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack2, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x109676f0 // seqgen: functor member argument


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack2, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x10967720 // seqgen: functor member argument


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack2, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10967750
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack2, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10967790
SCRIPT_SEQUENCE_TICK(seq_Feral_RunF_Attack2, char_script_Feral) // STUB: SHH 0x109677b0 // seqgen: tick statement










SCRIPT_SEQUENCE_INSTANCE(seq_Feral_RunF_Attack2)











short sq_idx_Feral_Chomp_Left;
SCRIPT_SEQUENCE(seq_Feral_Chomp_Left, char_script_Feral, "Feral_Chomp_Left", sq_idx_Feral_Chomp_Left) // FUNCTION: SHH 0x109678b0

SCRIPT_SEQUENCE_INIT(seq_Feral_Chomp_Left) // FUNCTION: SHH 0x10967900
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_run);

	m_animName = "FRL_Run_ChompL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Chomp_Left) // FUNCTION: SHH 0x10967950
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10967be0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10967c00


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10967c30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(17, 17, 0), ) // STUB: SHH 0x10967c50 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(18, 23, -1), ) // FUNCTION: SHH 0x10967cb0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(24, 24, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, true);) // FUNCTION: SHH 0x10967cd0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(25, 33, -1), ) // FUNCTION: SHH 0x10967d00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(34, 34, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, false);) // FUNCTION: SHH 0x10967d20


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(35, -1, -1), ) // FUNCTION: SHH 0x10967d50
SCRIPT_SEQUENCE_TICK(seq_Feral_Chomp_Left, char_script_Feral) // FUNCTION: SHH 0x10967d70

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Chomp_Left)



short sq_idx_Feral_Chomp_Right;
SCRIPT_SEQUENCE(seq_Feral_Chomp_Right, char_script_Feral, "Feral_Chomp_Right", sq_idx_Feral_Chomp_Right) // FUNCTION: SHH 0x10967da0

SCRIPT_SEQUENCE_INIT(seq_Feral_Chomp_Right) // FUNCTION: SHH 0x10967df0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_run);

	m_animName = "FRL_Run_ChompR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Chomp_Right) // FUNCTION: SHH 0x10967e40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109680d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109680f0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10968120
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(17, 17, 0), ) // STUB: SHH 0x10968140 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(18, 23, -1), ) // FUNCTION: SHH 0x109681a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(24, 24, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, true);) // FUNCTION: SHH 0x109681c0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(25, 33, -1), ) // FUNCTION: SHH 0x109681f0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(34, 34, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, false);) // FUNCTION: SHH 0x10968210


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(35, -1, -1), ) // FUNCTION: SHH 0x10968240
SCRIPT_SEQUENCE_TICK(seq_Feral_Chomp_Right, char_script_Feral) // FUNCTION: SHH 0x10968260

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Chomp_Right)













short sq_idx_Feral_Howl;
SCRIPT_SEQUENCE(seq_Feral_Howl, char_script_Feral, "Feral_Howl", sq_idx_Feral_Howl) // FUNCTION: SHH 0x10968290

SCRIPT_SEQUENCE_INIT(seq_Feral_Howl) // FUNCTION: SHH 0x109682e0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_Stalk_Idle2";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Howl) // FUNCTION: SHH 0x10968320
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10968480
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x109684a0 // seqgen: functor statement










	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109684d0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TFrameRangeCondition condition(0, 54, -1), ) // FUNCTION: SHH 0x10968500
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TFrameRangeCondition condition(55, 55, 0), ) // STUB: SHH 0x10968520 // seqgen: functor call arguments


























	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TFrameRangeCondition condition(56, -1, -1), ) // FUNCTION: SHH 0x10968640
SCRIPT_SEQUENCE_TICK(seq_Feral_Howl, char_script_Feral) // STUB: SHH 0x10968660 // seqgen: tick statement



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Howl)



short sq_idx_Feral_Charge;
SCRIPT_SEQUENCE(seq_Feral_Charge, char_script_Feral, "Feral_Charge", sq_idx_Feral_Charge) // FUNCTION: SHH 0x109686d0

SCRIPT_SEQUENCE_INIT(seq_Feral_Charge) // FUNCTION: SHH 0x10968720
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_ScurryF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Charge) // FUNCTION: SHH 0x10968760
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109688e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10968900 // seqgen: functor member argument


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x10968930 // seqgen: functor member argument


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_Charge1, 0, 0, false);) // FUNCTION: SHH 0x10968960


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10968990
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TFrameRangeCondition condition(16, 16, 0), ) // STUB: SHH 0x109689b0 // seqgen: functor call arguments














	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10968ad0
SCRIPT_SEQUENCE_TICK(seq_Feral_Charge, char_script_Feral) // STUB: SHH 0x10968af0 // seqgen: tick statement



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Charge)



short sq_idx_Feral_Charge1;
SCRIPT_SEQUENCE(seq_Feral_Charge1, char_script_Feral, "Feral_Charge1", sq_idx_Feral_Charge1) // FUNCTION: SHH 0x10968b60

SCRIPT_SEQUENCE_INIT(seq_Feral_Charge1) // FUNCTION: SHH 0x10968bb0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_ScurryF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Charge1) // FUNCTION: SHH 0x10968bf0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10968d70
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10968d90 // seqgen: functor member argument


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x10968dc0 // seqgen: functor member argument


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10968df0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TFrameRangeCondition condition(0, 7, -1), ) // FUNCTION: SHH 0x10968e20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TFrameRangeCondition condition(8, 16, -1), ) // STUB: SHH 0x10968e40 // seqgen: functor call arguments














	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10968f60
SCRIPT_SEQUENCE_TICK(seq_Feral_Charge1, char_script_Feral) // STUB: SHH 0x10968f80 // seqgen: tick statement



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Charge1)












short sq_idx_Feral_QuickBite;
SCRIPT_SEQUENCE(seq_Feral_QuickBite, char_script_Feral, "Feral_QuickBite", sq_idx_Feral_QuickBite) // FUNCTION: SHH 0x10968ff0

SCRIPT_SEQUENCE_INIT(seq_Feral_QuickBite) // FUNCTION: SHH 0x10969040
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_QuickBite";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_QuickBite) // FUNCTION: SHH 0x10969080
	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10969300










	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10969320
	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10969340


	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dhead, false);) // FUNCTION: SHH 0x10969370


	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(0, 24, -1), ) // FUNCTION: SHH 0x109693a0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(25, 25, 0),
		c.bVulnerable = true;) // FUNCTION: SHH 0x109693c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(26, 26, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, true);) // FUNCTION: SHH 0x109693e0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(27, 39, -1), ) // FUNCTION: SHH 0x10969410
	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(40, 40, 0), ) // STUB: SHH 0x10969430 // seqgen: functor statement









	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x10969470
SCRIPT_SEQUENCE_TICK(seq_Feral_QuickBite, char_script_Feral) // FUNCTION: SHH 0x10969490
	c.Melee_OfferPerfectDefense("Dodge_L", 14, 24, 5);
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_QuickBite)
