// SHV_AxeHead_SeqAttack.cpp
#include "SHV_AxeHeadCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"

// Upward slice with both axe blades. After a long run of hit reactions the wind-up plays 1.4 times as fast. The
// player can dodge back, left or right.
short sq_idx_AxeHead_SliceUp;
SCRIPT_SEQUENCE(seq_AxeHead_SliceUp, char_script_AxeHead, "AxeHead_SliceUp", sq_idx_AxeHead_SliceUp) // FUNCTION: SHH 0x109933f0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_SliceUp) // FUNCTION: SHH 0x10993440
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ahd_backupattack";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_SliceUp) // FUNCTION: SHH 0x10993490
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceUp, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109936a0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceUp, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Nav_Reset(); if ((c.tConsecTimeSpentReacting > 90)) { c.Anim_SetSpeed(1.4f, 0); }) // FUNCTION: SHH 0x109936c0




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceUp, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tConsecTimeSpentReacting = 0; c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10993710



	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceUp, char_script_AxeHead, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x10993750
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceUp, char_script_AxeHead, TFrameRangeCondition condition(30, 30, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f); c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10993770



	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceUp, char_script_AxeHead, TFrameRangeCondition condition(31, 38, -1), ) // FUNCTION: SHH 0x10993800
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceUp, char_script_AxeHead, TFrameRangeCondition condition(39, 39, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f);) // FUNCTION: SHH 0x10993820


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceUp, char_script_AxeHead, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x109938a0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_SliceUp, char_script_AxeHead) // FUNCTION: SHH 0x109938c0
	c.Melee_OfferPerfectDefense("Dodge_BLR", 16, 20, 16);

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_SliceUp)

// Slice to the left with both axe blades, with the same faster wind-up after a long run of hit reactions. The
// player can dodge back or left.
short sq_idx_AxeHead_SliceLeft;
SCRIPT_SEQUENCE(seq_AxeHead_SliceLeft, char_script_AxeHead, "AxeHead_SliceLeft", sq_idx_AxeHead_SliceLeft) // FUNCTION: SHH 0x10993900

SCRIPT_SEQUENCE_INIT(seq_AxeHead_SliceLeft) // FUNCTION: SHH 0x10993950
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_SliceL";
	m_speed = 1.1f;


SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_SliceLeft) // FUNCTION: SHH 0x109939a0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceLeft, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10993bb0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceLeft, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Nav_Reset(); if ((c.tConsecTimeSpentReacting > 90)) { c.Anim_SetSpeed(1.4f, 0); }) // FUNCTION: SHH 0x10993bd0




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceLeft, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tConsecTimeSpentReacting = 0; c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10993c20



	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceLeft, char_script_AxeHead, TFrameRangeCondition condition(0, 31, -1), ) // FUNCTION: SHH 0x10993c60
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceLeft, char_script_AxeHead, TFrameRangeCondition condition(32, 32, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f); c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10993c80



	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceLeft, char_script_AxeHead, TFrameRangeCondition condition(33, 45, -1), ) // FUNCTION: SHH 0x10993d10
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceLeft, char_script_AxeHead, TFrameRangeCondition condition(46, 46, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f);) // FUNCTION: SHH 0x10993d30


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceLeft, char_script_AxeHead, TFrameRangeCondition condition(47, -1, -1), ) // FUNCTION: SHH 0x10993db0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_SliceLeft, char_script_AxeHead) // FUNCTION: SHH 0x10993dd0
	c.Melee_OfferPerfectDefense("Dodge_BL", 26, 28, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_SliceLeft)

// Slice to the right with both axe blades. From frame 64 to 73 the AI can go straight on to the slice to the
// left. The player can dodge back or right.
short sq_idx_AxeHead_SliceRight;
SCRIPT_SEQUENCE(seq_AxeHead_SliceRight, char_script_AxeHead, "AxeHead_SliceRight", sq_idx_AxeHead_SliceRight) // FUNCTION: SHH 0x10993e10

SCRIPT_SEQUENCE_INIT(seq_AxeHead_SliceRight) // FUNCTION: SHH 0x10993e60
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_SliceR";
	m_speed = 1.1f;


SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_SliceRight) // FUNCTION: SHH 0x10993eb0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109941b0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Nav_Reset();) // FUNCTION: SHH 0x109941d0











	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109941f0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x10994220
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TFrameRangeCondition condition(35, 35, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f);) // FUNCTION: SHH 0x10994240


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TFrameRangeCondition condition(36, 46, -1), ) // FUNCTION: SHH 0x109942c0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TFrameRangeCondition condition(47, 47, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f);) // FUNCTION: SHH 0x109942e0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TFrameRangeCondition condition(48, 63, -1), ) // FUNCTION: SHH 0x10994360
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TFrameRangeCondition condition(64, 64, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_AxeHead_SliceLeft, 5, 24, false, 24);) // FUNCTION: SHH 0x10994380


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TFrameRangeCondition condition(65, 73, -1), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_AxeHead_SliceLeft, 5, 24, false, 24);) // FUNCTION: SHH 0x109943c0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TFrameRangeCondition condition(74, -1, -1), ) // FUNCTION: SHH 0x10994400
SCRIPT_SEQUENCE_TICK(seq_AxeHead_SliceRight, char_script_AxeHead) // FUNCTION: SHH 0x10994420
	c.Melee_OfferPerfectDefense("Dodge_BR", 27, 30, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_SliceRight)


// Claw swipe with the right arm. Clears the momentum when the swing is over. The player can dodge left.
short sq_idx_AxeHead_ClawSwipe;
SCRIPT_SEQUENCE(seq_AxeHead_ClawSwipe, char_script_AxeHead, "AxeHead_ClawSwipe", sq_idx_AxeHead_ClawSwipe) // FUNCTION: SHH 0x10994460

SCRIPT_SEQUENCE_INIT(seq_AxeHead_ClawSwipe) // FUNCTION: SHH 0x109944b0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_ClawSwipe";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_ClawSwipe) // FUNCTION: SHH 0x10994500
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10994720
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Nav_Reset();) // FUNCTION: SHH 0x10994740













	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x10994760


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10994780


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x109947b0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TFrameRangeCondition condition(35, 35, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_righthand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightarm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm1, true);) // FUNCTION: SHH 0x109947d0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TFrameRangeCondition condition(36, 46, -1), ) // FUNCTION: SHH 0x10994840
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TFrameRangeCondition condition(47, 47, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_righthand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightarm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm1, false); c.Phys_DisableMomentum();) // FUNCTION: SHH 0x10994860



	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TFrameRangeCondition condition(48, -1, -1), ) // FUNCTION: SHH 0x109948d0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_ClawSwipe, char_script_AxeHead) // FUNCTION: SHH 0x109948f0
	c.Melee_OfferPerfectDefense("Dodge_L", 28, 30, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_ClawSwipe)

// Reaches out with the right arm to grab the player by the throat. The player can roll back, left or right to
// avoid it.
short sq_idx_AxeHead_GrappleAttempt;
SCRIPT_SEQUENCE(seq_AxeHead_GrappleAttempt, char_script_AxeHead, "AxeHead_GrappleAttempt", sq_idx_AxeHead_GrappleAttempt) // FUNCTION: SHH 0x10994930

SCRIPT_SEQUENCE_INIT(seq_AxeHead_GrappleAttempt) // FUNCTION: SHH 0x10994980
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_Choke_Attempt";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_GrappleAttempt) // FUNCTION: SHH 0x109949c0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_GrappleAttempt, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10994bd0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_GrappleAttempt, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Nav_Reset();) // FUNCTION: SHH 0x10994bf0











	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_GrappleAttempt, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10994c10


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_GrappleAttempt, char_script_AxeHead, TFrameRangeCondition condition(0, 79, -1), ) // FUNCTION: SHH 0x10994c40
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_GrappleAttempt, char_script_AxeHead, TFrameRangeCondition condition(80, 80, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_righthand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightarm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm1, true);) // FUNCTION: SHH 0x10994c60


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_GrappleAttempt, char_script_AxeHead, TFrameRangeCondition condition(81, 88, -1), ) // FUNCTION: SHH 0x10994cd0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_GrappleAttempt, char_script_AxeHead, TFrameRangeCondition condition(89, 89, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_righthand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightarm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm1, false);) // FUNCTION: SHH 0x10994cf0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_GrappleAttempt, char_script_AxeHead, TFrameRangeCondition condition(90, -1, -1), ) // FUNCTION: SHH 0x10994d60
SCRIPT_SEQUENCE_TICK(seq_AxeHead_GrappleAttempt, char_script_AxeHead) // FUNCTION: SHH 0x10994d80
	c.Melee_OfferPerfectDefense("DodgeRoll_BLR", 70, 75, 30);

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_GrappleAttempt)

// Shriek that the AxeHead uses as a taunt while stalking. It has the attack category but switches on no attack
// capsules, so it cannot hit anything itself.
short sq_idx_AxeHead_Scream;
SCRIPT_SEQUENCE(seq_AxeHead_Scream, char_script_AxeHead, "AxeHead_Scream", sq_idx_AxeHead_Scream) // FUNCTION: SHH 0x10994dc0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Scream) // FUNCTION: SHH 0x10994e10
	m_defaultCategory.Set(_sqcat_attack);

	m_animName = "AHD_Shriek";
	m_speed = 1.75f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Scream) // FUNCTION: SHH 0x10994e50
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Scream, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10994f10
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Scream, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Nav_Reset();) // FUNCTION: SHH 0x10994f30


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Scream, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10994f50


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Scream, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10994f80
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Scream, char_script_AxeHead) // FUNCTION: SHH 0x10994fa0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Scream)

// Desperate chomp with both axe blades, for an AxeHead at 60 health points or less. It counts as vulnerable
// from frame 8 until the blades are switched off again.
short sq_idx_AxeHead_Desperation;
SCRIPT_SEQUENCE(seq_AxeHead_Desperation, char_script_AxeHead, "AxeHead_Desperation", sq_idx_AxeHead_Desperation) // FUNCTION: SHH 0x10994fd0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Desperation) // FUNCTION: SHH 0x10995020
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_Chomp";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Desperation) // FUNCTION: SHH 0x10995060
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10995310
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Nav_Reset();) // FUNCTION: SHH 0x10995330


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f); c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10995350




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TFrameRangeCondition condition(0, 7, -1), ) // FUNCTION: SHH 0x109953e0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TFrameRangeCondition condition(8, 8, 0), c.CurSequence_SetCategory(66, true, -1);) // FUNCTION: SHH 0x10995400


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TFrameRangeCondition condition(9, 79, -1), ) // FUNCTION: SHH 0x10995430
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TFrameRangeCondition condition(80, 80, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.2f, 1.2f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.2f, 1.2f);) // FUNCTION: SHH 0x10995450


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TFrameRangeCondition condition(81, 97, -1), ) // FUNCTION: SHH 0x109954e0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TFrameRangeCondition condition(98, 98, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f); c.CurSequence_SetCategory(_sqcat_vulnerable, false, -1);) // FUNCTION: SHH 0x10995500




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TFrameRangeCondition condition(99, -1, -1), ) // FUNCTION: SHH 0x10995590
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Desperation, char_script_AxeHead) // FUNCTION: SHH 0x109955b0
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 75, 80, 30);

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Desperation)


// Smashes a door or another breakable object with both axe blades, which reach 20% wider than usual.
short sq_idx_AxeHead_DoorChop;
SCRIPT_SEQUENCE(seq_AxeHead_DoorChop, char_script_AxeHead, "AxeHead_DoorChop", sq_idx_AxeHead_DoorChop) // FUNCTION: SHH 0x109955f0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_DoorChop) // FUNCTION: SHH 0x10995640
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_Smash";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_DoorChop) // FUNCTION: SHH 0x10995680
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_DoorChop, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10995890
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_DoorChop, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Nav_Reset();) // FUNCTION: SHH 0x109958b0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_DoorChop, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109958d0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_DoorChop, char_script_AxeHead, TFrameRangeCondition condition(0, 36, -1), ) // FUNCTION: SHH 0x10995900
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_DoorChop, char_script_AxeHead, TFrameRangeCondition condition(37, 37, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.2f, 1.2f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.2f, 1.2f);) // FUNCTION: SHH 0x10995920


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_DoorChop, char_script_AxeHead, TFrameRangeCondition condition(38, 47, -1), ) // FUNCTION: SHH 0x109959b0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_DoorChop, char_script_AxeHead, TFrameRangeCondition condition(48, 48, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f);) // FUNCTION: SHH 0x109959d0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_DoorChop, char_script_AxeHead, TFrameRangeCondition condition(49, -1, -1), ) // FUNCTION: SHH 0x10995a50
SCRIPT_SEQUENCE_TICK(seq_AxeHead_DoorChop, char_script_AxeHead) // FUNCTION: SHH 0x10995a70

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_DoorChop)


// Crouched idle loop. Offers the crouched attack to the AI at every tick, and ends when the AI takes it.
short sq_idx_AxeHead_Crouch_Idle;
SCRIPT_SEQUENCE(seq_AxeHead_Crouch_Idle, char_script_AxeHead, "AxeHead_Crouch_Idle", sq_idx_AxeHead_Crouch_Idle) // FUNCTION: SHH 0x10995aa0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Crouch_Idle) // FUNCTION: SHH 0x10995af0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_CrouchIdle";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Crouch_Idle) // FUNCTION: SHH 0x10995b30
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Idle, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10995bd0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Idle, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10995bf0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Idle, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10995c10
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Crouch_Idle, char_script_AxeHead) // FUNCTION: SHH 0x10995c30
	c.AI_Blend(true, sq_idx_AxeHead_Crouch_Attack, 0, 10, false, 24);

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Crouch_Idle)


// Attack out of the crouch with the right arm. Gives the AI its default awareness radii back.
short sq_idx_AxeHead_Crouch_Attack;
SCRIPT_SEQUENCE(seq_AxeHead_Crouch_Attack, char_script_AxeHead, "AxeHead_Crouch_Attack", sq_idx_AxeHead_Crouch_Attack) // FUNCTION: SHH 0x10995c80

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Crouch_Attack) // FUNCTION: SHH 0x10995cd0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_CrouchAttack";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Crouch_Attack) // FUNCTION: SHH 0x10995d00
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Attack, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10995f10
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Attack, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),



		c.Nav_Reset();

		c.AI_RestoreDefaultAwarenessRadii();) // FUNCTION: SHH 0x10995f30
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Attack, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10995f60


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Attack, char_script_AxeHead, TFrameRangeCondition condition(0, 23, -1), ) // FUNCTION: SHH 0x10995f90
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Attack, char_script_AxeHead, TFrameRangeCondition condition(24, 24, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_righthand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightarm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm1, true);) // FUNCTION: SHH 0x10995fb0

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Attack, char_script_AxeHead, TFrameRangeCondition condition(25, 32, -1), ) // FUNCTION: SHH 0x10996020
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Attack, char_script_AxeHead, TFrameRangeCondition condition(33, 33, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_righthand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightarm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm1, false);) // FUNCTION: SHH 0x10996040

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Attack, char_script_AxeHead, TFrameRangeCondition condition(34, -1, -1), ) // FUNCTION: SHH 0x109960b0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Crouch_Attack, char_script_AxeHead) // FUNCTION: SHH 0x109960d0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Crouch_Attack)
