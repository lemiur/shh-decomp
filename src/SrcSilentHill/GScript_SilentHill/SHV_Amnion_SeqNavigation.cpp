// SHV_Amnion_SeqNavigation.cpp
#include "SHV_AmnionCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "GO.h"





// Idle loop of the Amnion in its first form. In the sequence names, HF means "head forward" (the first form)
// and BF means "belly forward" (the form it changes to later in the fight).
short sq_idx_Amnion_HF_Idle;
SCRIPT_SEQUENCE(seq_Amnion_HF_Idle, char_script_Amnion, "Amnion_HF_Idle", sq_idx_Amnion_HF_Idle) // FUNCTION: SHH 0x10aa2990

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_Idle) // FUNCTION: SHH 0x10aa29e0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_Idle) // FUNCTION: SHH 0x10aa2a10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_Idle, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa2a90
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_Idle, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aa2ab0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_Idle, char_script_Amnion) // FUNCTION: SHH 0x10aa2ad0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_Idle)
// Head forward: first steps out of the idle, with sparks where the hands land, then the forward walk loop.
short sq_idx_Amnion_HF_IdleToWalkF;
SCRIPT_SEQUENCE(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, "Amnion_HF_IdleToWalkF", sq_idx_Amnion_HF_IdleToWalkF) // FUNCTION: SHH 0x10aa2b00

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_IdleToWalkF) // FUNCTION: SHH 0x10aa2b50
	m_defaultCategory.Set(_sqcat_walk);
	m_animName = "AMN_HF_IdleTransToWalkF";


SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_IdleToWalkF) // FUNCTION: SHH 0x10aa2b80
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa2e10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_HF_WalkF, 0, 10, false);) // FUNCTION: SHH 0x10aa2e30


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10aa2e60
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(17, 17, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa2e80

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(18, 24, -1), ) // FUNCTION: SHH 0x10aa2f70
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(25, 25, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa2f90

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(26, 46, -1), ) // FUNCTION: SHH 0x10aa3080
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(47, 47, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa30a0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(48, -1, -1), ) // FUNCTION: SHH 0x10aa3190
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_IdleToWalkF, char_script_Amnion) // FUNCTION: SHH 0x10aa31b0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_IdleToWalkF)
// Head forward: first steps back out of the idle at 1.25 times normal speed, then the backward walk loop.
short sq_idx_Amnion_HF_IdleToWalkB;
SCRIPT_SEQUENCE(seq_Amnion_HF_IdleToWalkB, char_script_Amnion, "Amnion_HF_IdleToWalkB", sq_idx_Amnion_HF_IdleToWalkB) // FUNCTION: SHH 0x10aa31e0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_IdleToWalkB) // FUNCTION: SHH 0x10aa3230
	m_defaultCategory.Set(_sqcat_walk);
	m_animName = "AMN_HF_IdleTransToWalkB";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_IdleToWalkB) // FUNCTION: SHH 0x10aa3270
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkB, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa3310
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkB, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_HF_WalkB, 0, 10, false);) // FUNCTION: SHH 0x10aa3330


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkB, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aa3360
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_IdleToWalkB, char_script_Amnion) // FUNCTION: SHH 0x10aa3380

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_IdleToWalkB)
// Placeholder for a first step to the left. It only plays the head-forward idle clip.
short sq_idx_Amnion_HF_IdleToWalkL;
SCRIPT_SEQUENCE(seq_Amnion_HF_IdleToWalkL, char_script_Amnion, "Amnion_HF_IdleToWalkL", sq_idx_Amnion_HF_IdleToWalkL) // FUNCTION: SHH 0x10aa33b0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_IdleToWalkL) // FUNCTION: SHH 0x10aa3400
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_IdleToWalkL) // FUNCTION: SHH 0x10aa3430
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa34b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aa34d0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_IdleToWalkL, char_script_Amnion) // FUNCTION: SHH 0x10aa34f0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_IdleToWalkL)
// Placeholder for a first step to the right. It only plays the head-forward idle clip.
short sq_idx_Amnion_HF_IdleToWalkR;
SCRIPT_SEQUENCE(seq_Amnion_HF_IdleToWalkR, char_script_Amnion, "Amnion_HF_IdleToWalkR", sq_idx_Amnion_HF_IdleToWalkR) // FUNCTION: SHH 0x10aa3520

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_IdleToWalkR) // FUNCTION: SHH 0x10aa3570
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_IdleToWalkR) // FUNCTION: SHH 0x10aa35a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa3620
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aa3640
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_IdleToWalkR, char_script_Amnion) // FUNCTION: SHH 0x10aa3660

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_IdleToWalkR)
// Forward walk loop, head forward. Sets off a spark effect at each of the six hands as it lands.
short sq_idx_Amnion_HF_WalkF;
SCRIPT_SEQUENCE(seq_Amnion_HF_WalkF, char_script_Amnion, "Amnion_HF_WalkF", sq_idx_Amnion_HF_WalkF) // FUNCTION: SHH 0x10aa3690

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_WalkF) // FUNCTION: SHH 0x10aa36e0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "AMN_HF_WalkF";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_WalkF) // FUNCTION: SHH 0x10aa3710
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa3b60
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(0, 7, -1), ) // FUNCTION: SHH 0x10aa3b80
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(8, 8, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa3ba0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(9, 29, -1), ) // FUNCTION: SHH 0x10aa3c90
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(30, 30, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa3cb0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(31, 41, -1), ) // FUNCTION: SHH 0x10aa3da0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(42, 42, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aa3dc0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(43, 44, -1), ) // FUNCTION: SHH 0x10aa3eb0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(45, 45, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa3ed0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(46, 72, -1), ) // FUNCTION: SHH 0x10aa3fc0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(73, 73, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa3fe0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(74, 81, -1), ) // FUNCTION: SHH 0x10aa40d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(82, 82, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa40f0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(83, -1, -1), ) // FUNCTION: SHH 0x10aa41e0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_WalkF, char_script_Amnion) // FUNCTION: SHH 0x10aa4200

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_WalkF)
// Backward walk loop, head forward, played at 1.25 times normal speed and without footstep sparks.
short sq_idx_Amnion_HF_WalkB;
SCRIPT_SEQUENCE(seq_Amnion_HF_WalkB, char_script_Amnion, "Amnion_HF_WalkB", sq_idx_Amnion_HF_WalkB) // FUNCTION: SHH 0x10aa4230

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_WalkB) // FUNCTION: SHH 0x10aa4280
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "AMN_HF_WalkB";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_WalkB) // FUNCTION: SHH 0x10aa42c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkB, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa4340
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkB, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aa4360
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_WalkB, char_script_Amnion) // FUNCTION: SHH 0x10aa4380

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_WalkB)
// Placeholder for walking to the left. It only plays the head-forward idle clip and does not loop.
short sq_idx_Amnion_HF_WalkL;
SCRIPT_SEQUENCE(seq_Amnion_HF_WalkL, char_script_Amnion, "Amnion_HF_WalkL", sq_idx_Amnion_HF_WalkL) // FUNCTION: SHH 0x10aa43b0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_WalkL) // FUNCTION: SHH 0x10aa4400
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_WalkL) // FUNCTION: SHH 0x10aa4430
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa44b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aa44d0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_WalkL, char_script_Amnion) // FUNCTION: SHH 0x10aa44f0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_WalkL)
// Placeholder for walking to the right. It only plays the head-forward idle clip and does not loop.
short sq_idx_Amnion_HF_WalkR;
SCRIPT_SEQUENCE(seq_Amnion_HF_WalkR, char_script_Amnion, "Amnion_HF_WalkR", sq_idx_Amnion_HF_WalkR) // FUNCTION: SHH 0x10aa4520

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_WalkR) // FUNCTION: SHH 0x10aa4570
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_WalkR) // FUNCTION: SHH 0x10aa45a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa4620
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aa4640
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_WalkR, char_script_Amnion) // FUNCTION: SHH 0x10aa4660

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_WalkR)
// Quarter turn to the left on the spot, head forward. The state then picks the next sequence.
short sq_idx_Amnion_HF_TurnL90;
SCRIPT_SEQUENCE(seq_Amnion_HF_TurnL90, char_script_Amnion, "Amnion_HF_TurnL90", sq_idx_Amnion_HF_TurnL90) // FUNCTION: SHH 0x10aa4690

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_TurnL90) // FUNCTION: SHH 0x10aa46e0
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "AMN_HF_TurnL90";


SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_TurnL90) // FUNCTION: SHH 0x10aa4710
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa4f60
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aa4f80


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(0, 13, -1), ) // FUNCTION: SHH 0x10aa4fb0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(14, 14, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa4fd0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(15, 35, -1), ) // FUNCTION: SHH 0x10aa50c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(36, 36, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa50e0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(37, 47, -1), ) // FUNCTION: SHH 0x10aa51d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(48, 48, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa51f0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(49, 53, -1), ) // FUNCTION: SHH 0x10aa52e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(54, 54, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa5300

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(55, 69, -1), ) // FUNCTION: SHH 0x10aa53f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(70, 70, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa5410

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(71, 86, -1), ) // FUNCTION: SHH 0x10aa5500
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(87, 87, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aa5520

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(88, 104, -1), ) // FUNCTION: SHH 0x10aa5610
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(105, 105, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa5630

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(106, 108, -1), ) // FUNCTION: SHH 0x10aa5720
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(109, 109, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa5740

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(110, 114, -1), ) // FUNCTION: SHH 0x10aa5830
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(115, 115, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa5850

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(116, 126, -1), ) // FUNCTION: SHH 0x10aa5940
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(127, 127, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa5960

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(128, 137, -1), ) // FUNCTION: SHH 0x10aa5a50
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(138, 138, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa5a70

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(139, 146, -1), ) // FUNCTION: SHH 0x10aa5b60
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(147, 147, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa5b80


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(148, -1, -1), ) // FUNCTION: SHH 0x10aa5d20
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_TurnL90, char_script_Amnion) // FUNCTION: SHH 0x10aa5d40

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_TurnL90)
// Quarter turn to the right on the spot, head forward. The state then picks the next sequence.
short sq_idx_Amnion_HF_TurnR90;
SCRIPT_SEQUENCE(seq_Amnion_HF_TurnR90, char_script_Amnion, "Amnion_HF_TurnR90", sq_idx_Amnion_HF_TurnR90) // FUNCTION: SHH 0x10aa5d70

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_TurnR90) // FUNCTION: SHH 0x10aa5dc0
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "AMN_HF_TurnR90";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_TurnR90) // FUNCTION: SHH 0x10aa5df0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa65a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aa65c0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10aa65f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(20, 20, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aa6610

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(21, 41, -1), ) // FUNCTION: SHH 0x10aa6700
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(42, 42, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa6720


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(43, 58, -1), ) // FUNCTION: SHH 0x10aa68c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(59, 59, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa68e0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(60, 76, -1), ) // FUNCTION: SHH 0x10aa69d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(77, 77, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa69f0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(78, 79, -1), ) // FUNCTION: SHH 0x10aa6ae0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(80, 80, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa6b00

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(81, 94, -1), ) // FUNCTION: SHH 0x10aa6bf0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(95, 95, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa6c10

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(96, 96, 0), ) // FUNCTION: SHH 0x10aa6d00
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(97, 97, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aa6d20

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(98, 112, -1), ) // FUNCTION: SHH 0x10aa6e10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(113, 113, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa6e30

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(114, 121, -1), ) // FUNCTION: SHH 0x10aa6f20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(122, 122, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa6f40

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(123, 136, -1), ) // FUNCTION: SHH 0x10aa7030
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(137, 137, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa7050

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(138, 143, -1), ) // FUNCTION: SHH 0x10aa7140
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(144, 144, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa7160


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(145, -1, -1), ) // FUNCTION: SHH 0x10aa7250
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_TurnR90, char_script_Amnion) // FUNCTION: SHH 0x10aa7270

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_TurnR90)
// Half turn to the left, head forward, for a player who is more than 155 degrees to the left.
short sq_idx_Amnion_HF_TurnL180;
SCRIPT_SEQUENCE(seq_Amnion_HF_TurnL180, char_script_Amnion, "Amnion_HF_TurnL180", sq_idx_Amnion_HF_TurnL180) // FUNCTION: SHH 0x10aa72a0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_TurnL180) // FUNCTION: SHH 0x10aa72f0
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "AMN_HF_TurnL180";


SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_TurnL180) // FUNCTION: SHH 0x10aa7320
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa8130
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aa8150


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(0, 9, -1), ) // FUNCTION: SHH 0x10aa8180
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(10, 10, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa81a0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(11, 23, -1), ) // FUNCTION: SHH 0x10aa8290
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(24, 24, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa82b0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(25, 29, -1), ) // FUNCTION: SHH 0x10aa83a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(30, 30, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa83c0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(31, 41, -1), ) // FUNCTION: SHH 0x10aa8560
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(42, 42, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa8580

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(43, 48, -1), ) // FUNCTION: SHH 0x10aa8670
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(49, 49, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aa8690

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(50, 57, -1), ) // FUNCTION: SHH 0x10aa8780
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(58, 58, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa87a0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(59, 63, -1), ) // FUNCTION: SHH 0x10aa8890
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(64, 64, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa88b0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(65, 66, -1), ) // FUNCTION: SHH 0x10aa89a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(67, 67, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa89c0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(68, 74, -1), ) // FUNCTION: SHH 0x10aa8ab0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(75, 75, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa8ad0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(76, 78, -1), ) // FUNCTION: SHH 0x10aa8bc0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(79, 79, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa8be0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(80, 84, -1), ) // FUNCTION: SHH 0x10aa8cd0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(85, 85, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aa8cf0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(86, 86, 0), ) // FUNCTION: SHH 0x10aa8de0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(87, 87, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa8e00

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(88, 99, -1), ) // FUNCTION: SHH 0x10aa8ef0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(100, 100, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa8f10

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(101, 110, -1), ) // FUNCTION: SHH 0x10aa9000
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(111, 111, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa9020

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(112, 128, -1), ) // FUNCTION: SHH 0x10aa9110
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(129, 129, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa9130


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(130, 135, -1), ) // FUNCTION: SHH 0x10aa92d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(136, 136, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aa92f0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(137, 150, -1), ) // FUNCTION: SHH 0x10aa93e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(151, 151, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa9400

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(152, 153, -1), ) // FUNCTION: SHH 0x10aa94f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(154, 154, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa9510

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(155, 162, -1), ) // FUNCTION: SHH 0x10aa9600
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(163, 163, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa9620

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(164, 164, 0), ) // FUNCTION: SHH 0x10aa9710
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(165, 165, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa9730

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(166, 170, -1), ) // FUNCTION: SHH 0x10aa9820
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(171, 171, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aa9840

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(172, -1, -1), ) // FUNCTION: SHH 0x10aa9930
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_TurnL180, char_script_Amnion) // FUNCTION: SHH 0x10aa9950

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_TurnL180)
// Half turn to the right, head forward, for a player who is more than 155 degrees to the right.
short sq_idx_Amnion_HF_TurnR180;
SCRIPT_SEQUENCE(seq_Amnion_HF_TurnR180, char_script_Amnion, "Amnion_HF_TurnR180", sq_idx_Amnion_HF_TurnR180) // FUNCTION: SHH 0x10aa9980

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_TurnR180) // FUNCTION: SHH 0x10aa99d0
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "AMN_HF_TurnR180";


SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_TurnR180) // FUNCTION: SHH 0x10aa9a00
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aaa860
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aaa880


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(0, 9, -1), ) // FUNCTION: SHH 0x10aaa8b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(10, 10, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aaa8d0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(11, 19, -1), ) // FUNCTION: SHH 0x10aaa9c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(20, 20, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aaa9e0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(21, 23, -1), ) // FUNCTION: SHH 0x10aaaad0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(24, 24, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aaaaf0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(25, 43, -1), ) // FUNCTION: SHH 0x10aaabe0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(44, 44, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aaac00

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(45, 45, 0), ) // FUNCTION: SHH 0x10aaacf0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(46, 46, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aaad10

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(47, 51, -1), ) // FUNCTION: SHH 0x10aaae00
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(52, 52, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aaae20

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(53, 59, -1), ) // FUNCTION: SHH 0x10aaaf10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(60, 60, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aaaf30

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(61, 65, -1), ) // FUNCTION: SHH 0x10aab020
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(66, 66, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aab040

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(67, 69, -1), ) // FUNCTION: SHH 0x10aab130
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(70, 70, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aab150

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(71, 76, -1), ) // FUNCTION: SHH 0x10aab240
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(78, 78, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aab260

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(79, 81, -1), ) // FUNCTION: SHH 0x10aab350
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(82, 82, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aab370

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(83, 85, -1), ) // FUNCTION: SHH 0x10aab460
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(86, 86, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aab480

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(87, 90, -1), ) // FUNCTION: SHH 0x10aab570
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(91, 91, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aab590

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(92, 110, -1), ) // FUNCTION: SHH 0x10aab680
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(111, 111, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aab6a0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(112, 115, -1), ) // FUNCTION: SHH 0x10aab790
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(116, 116, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aab7b0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(117, 134, -1), ) // FUNCTION: SHH 0x10aab8a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(135, 135, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aab8c0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(136, 136, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aab9b0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(137, 142, -1), ) // FUNCTION: SHH 0x10aabaa0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(143, 143, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aabac0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(144, 145, -1), ) // FUNCTION: SHH 0x10aabbb0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(146, 146, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aabbd0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(147, 153, -1), ) // FUNCTION: SHH 0x10aabcc0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(154, 154, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aabce0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(155, 166, -1), ) // FUNCTION: SHH 0x10aabdd0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(167, 167, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aabdf0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(168, 168, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aabee0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(169, 169, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aabfd0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(170, -1, -1), ) // FUNCTION: SHH 0x10aac0c0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_TurnR180, char_script_Amnion) // FUNCTION: SHH 0x10aac0e0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_TurnR180)
// Loop with the right arm stuck, until 10 seconds after rStartStunTime. Only the second form sets that time.
short sq_idx_Amnion_HF_RArmImpale_StuckIdle;
SCRIPT_SEQUENCE(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, "Amnion_HF_RArmImpale_StuckIdle", sq_idx_Amnion_HF_RArmImpale_StuckIdle) // FUNCTION: SHH 0x10aac110

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_RArmImpale_StuckIdle) // FUNCTION: SHH 0x10aac160
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_notmoving);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_RArmStuck_Idle";
	m_speed = 0.85f;


SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_RArmImpale_StuckIdle) // FUNCTION: SHH 0x10aac1c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aac420
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RemoveBoundFromWorld(c.m_HFFrontRDLeg);) // FUNCTION: SHH 0x10aac440


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AddBoundToWorld(c.m_HFFrontRDLeg);) // FUNCTION: SHH 0x10aac470



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TFrameRangeCondition condition(0, 0, 0), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10aac4a0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TFrameRangeCondition condition(1, 5, -1), ) // FUNCTION: SHH 0x10aac4d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TFrameRangeCondition condition(6, 6, 0), c.Anim_SetSpeed(0.85f, 0);) // FUNCTION: SHH 0x10aac4f0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TFrameRangeCondition condition(7, 114, -1), ) // FUNCTION: SHH 0x10aac520
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TFrameRangeCondition condition(115, 115, 0), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10aac540

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TFrameRangeCondition condition(116, -1, -1), ) // FUNCTION: SHH 0x10aac570
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion) // FUNCTION: SHH 0x10aac590
	float rCurTime = TGO::GetTotalElapsedGameTime();
	if (rCurTime > c.rStartStunTime + 10.0f)
	{
		c.Blend(sq_idx_Amnion_HF_RArmStuckToIdle, 0, 10, false);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_RArmImpale_StuckIdle)
// Loop of the Amnion struggling with its right arm stuck. Nothing in the sequence itself ends it.
short sq_idx_Amnion_HF_RArmImpale_StuckFlurry;
SCRIPT_SEQUENCE(seq_Amnion_HF_RArmImpale_StuckFlurry, char_script_Amnion, "Amnion_HF_RArmImpale_StuckFlurry", sq_idx_Amnion_HF_RArmImpale_StuckFlurry) // FUNCTION: SHH 0x10aac600

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_RArmImpale_StuckFlurry) // FUNCTION: SHH 0x10aac650
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_RArmStuck_Flurry";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_RArmImpale_StuckFlurry) // FUNCTION: SHH 0x10aac6a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckFlurry, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aac720
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckFlurry, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aac740
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_RArmImpale_StuckFlurry, char_script_Amnion) // FUNCTION: SHH 0x10aac760

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_RArmImpale_StuckFlurry)
// Pulls the stuck right arm out with a burst of dust. Attacks up to power level 99 do no damage meanwhile.
short sq_idx_Amnion_HF_RArmStuckToIdle;
SCRIPT_SEQUENCE(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion, "Amnion_HF_RArmStuckToIdle", sq_idx_Amnion_HF_RArmStuckToIdle) // FUNCTION: SHH 0x10aac790

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_RArmStuckToIdle) // FUNCTION: SHH 0x10aac7e0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_RArmStuckToIdleN";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_RArmStuckToIdle) // FUNCTION: SHH 0x10aac810
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aac990
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10aac9b0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10aac9f0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aaca10


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion, TFrameRangeCondition condition(0, 17, -1), ) // FUNCTION: SHH 0x10aaca40
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion, TFrameRangeCondition condition(18, 18, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_ARMIMPALE_PULLOUT")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("rightTopHand"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10aaca60



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion, TFrameRangeCondition condition(19, -1, -1), ) // FUNCTION: SHH 0x10aacb40
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion) // FUNCTION: SHH 0x10aacb60

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_RArmStuckToIdle)



// Idle loop of the Amnion in its second form, belly forward.
short sq_idx_Amnion_BF_Idle;
SCRIPT_SEQUENCE(seq_Amnion_BF_Idle, char_script_Amnion, "Amnion_BF_Idle", sq_idx_Amnion_BF_Idle) // FUNCTION: SHH 0x10aacb90

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_Idle) // FUNCTION: SHH 0x10aacbe0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "AMN_BF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_Idle) // FUNCTION: SHH 0x10aacc20






	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Idle, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aacca0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Idle, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aaccc0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_Idle, char_script_Amnion) // FUNCTION: SHH 0x10aacce0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_Idle)
// Belly forward: first steps out of the idle, with sparks where the hands land, then the forward walk loop.
short sq_idx_Amnion_BF_IdleToWalkF;
SCRIPT_SEQUENCE(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, "Amnion_BF_IdleToWalkF", sq_idx_Amnion_BF_IdleToWalkF) // FUNCTION: SHH 0x10aacd10

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_IdleToWalkF) // FUNCTION: SHH 0x10aacd60
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_walk);
	m_animName = "AMN_BF_IdleTransToWalkF";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_IdleToWalkF) // FUNCTION: SHH 0x10aacd90
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aad020
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_BF_WalkF, 0, 10, false);) // FUNCTION: SHH 0x10aad040


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(0, 22, -1), ) // FUNCTION: SHH 0x10aad070
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(23, 23, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aad090

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(24, 43, -1), ) // FUNCTION: SHH 0x10aad180
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(44, 44, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aad1a0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(45, 63, -1), ) // FUNCTION: SHH 0x10aad290
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(64, 64, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aad2b0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(65, -1, -1), ) // FUNCTION: SHH 0x10aad3a0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_IdleToWalkF, char_script_Amnion) // FUNCTION: SHH 0x10aad3c0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_IdleToWalkF)
// Belly forward: first steps back out of the idle, then the backward walk loop. Fully committed meanwhile.
short sq_idx_Amnion_BF_IdleToWalkB;
SCRIPT_SEQUENCE(seq_Amnion_BF_IdleToWalkB, char_script_Amnion, "Amnion_BF_IdleToWalkB", sq_idx_Amnion_BF_IdleToWalkB) // FUNCTION: SHH 0x10aad3f0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_IdleToWalkB) // FUNCTION: SHH 0x10aad440
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_IdleTransToWalkB";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_IdleToWalkB) // FUNCTION: SHH 0x10aad480
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkB, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aad520
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkB, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_BF_WalkB, 0, 10, false);) // FUNCTION: SHH 0x10aad540


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkB, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aad570
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_IdleToWalkB, char_script_Amnion) // FUNCTION: SHH 0x10aad590

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_IdleToWalkB)
// Placeholder for a belly-forward first step to the left. It plays the idle clip of the head-forward form.
short sq_idx_Amnion_BF_IdleToWalkL;
SCRIPT_SEQUENCE(seq_Amnion_BF_IdleToWalkL, char_script_Amnion, "Amnion_BF_IdleToWalkL", sq_idx_Amnion_BF_IdleToWalkL) // FUNCTION: SHH 0x10aad5c0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_IdleToWalkL) // FUNCTION: SHH 0x10aad610
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_IdleToWalkL) // FUNCTION: SHH 0x10aad640
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aad6c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aad6e0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_IdleToWalkL, char_script_Amnion) // FUNCTION: SHH 0x10aad700

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_IdleToWalkL)
// Placeholder for a belly-forward first step to the right. It plays the idle clip of the head-forward form.
short sq_idx_Amnion_BF_IdleToWalkR;
SCRIPT_SEQUENCE(seq_Amnion_BF_IdleToWalkR, char_script_Amnion, "Amnion_BF_IdleToWalkR", sq_idx_Amnion_BF_IdleToWalkR) // FUNCTION: SHH 0x10aad730

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_IdleToWalkR) // FUNCTION: SHH 0x10aad780
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_IdleToWalkR) // FUNCTION: SHH 0x10aad7b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aad830
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aad850
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_IdleToWalkR, char_script_Amnion) // FUNCTION: SHH 0x10aad870

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_IdleToWalkR)
// Forward walk loop, belly forward. Sets off a spark effect at each top and center hand as it lands.
short sq_idx_Amnion_BF_WalkF;
SCRIPT_SEQUENCE(seq_Amnion_BF_WalkF, char_script_Amnion, "Amnion_BF_WalkF", sq_idx_Amnion_BF_WalkF) // FUNCTION: SHH 0x10aad8a0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_WalkF) // FUNCTION: SHH 0x10aad8f0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "AMN_BF_WalkF";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_WalkF) // FUNCTION: SHH 0x10aad930
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aadc40
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(0, 23, -1), ) // FUNCTION: SHH 0x10aadc60
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(24, 24, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aadc80

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(25, 33, -1), ) // FUNCTION: SHH 0x10aadd70
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(34, 34, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aadd90

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(35, 63, -1), ) // FUNCTION: SHH 0x10aade80
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(64, 64, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aadea0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(65, 73, -1), ) // FUNCTION: SHH 0x10aadf90
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(74, 74, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aadfb0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(75, -1, -1), ) // FUNCTION: SHH 0x10aae0a0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_WalkF, char_script_Amnion) // FUNCTION: SHH 0x10aae0c0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_WalkF)
// Backward walk loop, belly forward, turned to the player. Taunts unless the target is knocked down.
short sq_idx_Amnion_BF_WalkB;
SCRIPT_SEQUENCE(seq_Amnion_BF_WalkB, char_script_Amnion, "Amnion_BF_WalkB", sq_idx_Amnion_BF_WalkB) // FUNCTION: SHH 0x10aae0f0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_WalkB) // FUNCTION: SHH 0x10aae140
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_WalkB";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_WalkB) // FUNCTION: SHH 0x10aae190
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkB, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aae210
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkB, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aae230
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_WalkB, char_script_Amnion) // FUNCTION: SHH 0x10aae250
	if (!c.Target_IsSqCat(TBitField<96>(_sqcat_knockdown, _sqcat_knockedfacedown), 0)) { c.Blend(sq_idx_Amnion_BF_Taunt, 0, 10, false); } c.Rotate_FacePlayer(350.0f, 0, 0.0f);






SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_WalkB)
// Placeholder for walking left, belly forward. It plays the idle clip of the head-forward form.
short sq_idx_Amnion_BF_WalkL;
SCRIPT_SEQUENCE(seq_Amnion_BF_WalkL, char_script_Amnion, "Amnion_BF_WalkL", sq_idx_Amnion_BF_WalkL) // FUNCTION: SHH 0x10aae2f0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_WalkL) // FUNCTION: SHH 0x10aae340
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_WalkL) // FUNCTION: SHH 0x10aae370
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aae3f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aae410
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_WalkL, char_script_Amnion) // FUNCTION: SHH 0x10aae430

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_WalkL)
// Placeholder for walking right, belly forward. It plays the idle clip of the head-forward form.
short sq_idx_Amnion_BF_WalkR;
SCRIPT_SEQUENCE(seq_Amnion_BF_WalkR, char_script_Amnion, "Amnion_BF_WalkR", sq_idx_Amnion_BF_WalkR) // FUNCTION: SHH 0x10aae460

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_WalkR) // FUNCTION: SHH 0x10aae4b0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_WalkR) // FUNCTION: SHH 0x10aae4e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aae560
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aae580
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_WalkR, char_script_Amnion) // FUNCTION: SHH 0x10aae5a0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_WalkR)
// Quarter turn to the left on the spot, belly forward. The state then picks the next sequence.
short sq_idx_Amnion_BF_TurnL90;
SCRIPT_SEQUENCE(seq_Amnion_BF_TurnL90, char_script_Amnion, "Amnion_BF_TurnL90", sq_idx_Amnion_BF_TurnL90) // FUNCTION: SHH 0x10aae5d0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TurnL90) // FUNCTION: SHH 0x10aae620
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "AMN_BF_TurnL90";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TurnL90) // FUNCTION: SHH 0x10aae650
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aaeac0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aaeae0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(0, 11, -1), ) // FUNCTION: SHH 0x10aaeb10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(12, 12, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aaeb30

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(13, 33, -1), ) // FUNCTION: SHH 0x10aaec20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(34, 34, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aaec40

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(35, 50, -1), ) // FUNCTION: SHH 0x10aaed30
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(51, 51, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aaed50

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(52, 67, -1), ) // FUNCTION: SHH 0x10aaee40
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(68, 68, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aaee60

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(69, 83, -1), ) // FUNCTION: SHH 0x10aaef50
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(84, 84, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aaef70


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(85, 99, -1), ) // FUNCTION: SHH 0x10aaf110
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(100, 100, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aaf130

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(101, -1, -1), ) // FUNCTION: SHH 0x10aaf220
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TurnL90, char_script_Amnion) // FUNCTION: SHH 0x10aaf240

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TurnL90)
// Quarter turn to the right on the spot, belly forward. The state then picks the next sequence.
short sq_idx_Amnion_BF_TurnR90;
SCRIPT_SEQUENCE(seq_Amnion_BF_TurnR90, char_script_Amnion, "Amnion_BF_TurnR90", sq_idx_Amnion_BF_TurnR90) // FUNCTION: SHH 0x10aaf270

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TurnR90) // FUNCTION: SHH 0x10aaf2c0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "AMN_BF_TurnR90";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TurnR90) // FUNCTION: SHH 0x10aaf2f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aaf7c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aaf7e0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10aaf810
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(13, 13, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aaf830

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(14, 29, -1), ) // FUNCTION: SHH 0x10aaf920
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(30, 30, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aaf940

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(31, 45, -1), ) // FUNCTION: SHH 0x10aafa30
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(46, 46, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aafa50

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(47, 63, -1), ) // FUNCTION: SHH 0x10aafb40
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(64, 64, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aafb60

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(65, 78, -1), ) // FUNCTION: SHH 0x10aafc50
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(79, 79, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aafc70

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(80, 82, -1), ) // FUNCTION: SHH 0x10aafd60
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(83, 83, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aafd80

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(84, 103, -1), ) // FUNCTION: SHH 0x10aafe70
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(104, 104, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aafe90

SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TurnR90, char_script_Amnion) // FUNCTION: SHH 0x10aaff80

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TurnR90)
// Half turn to the left, belly forward, for a player who is more than 155 degrees to the left.
short sq_idx_Amnion_BF_TurnL180;
SCRIPT_SEQUENCE(seq_Amnion_BF_TurnL180, char_script_Amnion, "Amnion_BF_TurnL180", sq_idx_Amnion_BF_TurnL180) // FUNCTION: SHH 0x10aaffb0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TurnL180) // FUNCTION: SHH 0x10ab0000
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "AMN_BF_TurnL180";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TurnL180) // FUNCTION: SHH 0x10ab0030
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab0880
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab08a0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(0, 11, -1), ) // FUNCTION: SHH 0x10ab08d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(12, 12, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10ab08f0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(13, 23, -1), ) // FUNCTION: SHH 0x10ab09e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(24, 24, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10ab0a00

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(25, 35, -1), ) // FUNCTION: SHH 0x10ab0af0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(39, 39, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10ab0b10

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(40, 49, -1), ) // FUNCTION: SHH 0x10ab0c00
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(50, 50, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10ab0c20

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(51, 61, -1), ) // FUNCTION: SHH 0x10ab0d10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(62, 62, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10ab0d30

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(63, 63, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10ab0e20

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(64, 74, -1), ) // FUNCTION: SHH 0x10ab0f10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(75, 75, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10ab0f30

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(76, 87, -1), ) // FUNCTION: SHH 0x10ab1020
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(88, 88, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10ab1040

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(89, 99, -1), ) // FUNCTION: SHH 0x10ab1130
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(100, 100, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10ab1150

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(101, 109, -1), ) // FUNCTION: SHH 0x10ab1240
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(110, 110, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10ab1260

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(111, 121, -1), ) // FUNCTION: SHH 0x10ab1350
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(122, 122, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10ab1370

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(123, 133, -1), ) // FUNCTION: SHH 0x10ab1460
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(134, 134, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10ab1480


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(135, 145, -1), ) // FUNCTION: SHH 0x10ab1620
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(146, 146, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10ab1640

SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TurnL180, char_script_Amnion) // FUNCTION: SHH 0x10ab1730

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TurnL180)
// Half turn to the right, belly forward, for a player who is more than 155 degrees to the right.
short sq_idx_Amnion_BF_TurnR180;
SCRIPT_SEQUENCE(seq_Amnion_BF_TurnR180, char_script_Amnion, "Amnion_BF_TurnR180", sq_idx_Amnion_BF_TurnR180) // FUNCTION: SHH 0x10ab1760

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TurnR180) // FUNCTION: SHH 0x10ab17b0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "AMN_BF_TurnR180";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TurnR180) // FUNCTION: SHH 0x10ab17e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab1fe0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab2000


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10ab2030
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(13, 13, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10ab2050

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(14, 24, -1), ) // FUNCTION: SHH 0x10ab2140
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(25, 25, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10ab2160

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(26, 35, -1), ) // FUNCTION: SHH 0x10ab2250
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(36, 36, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10ab2270

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(37, 52, -1), ) // FUNCTION: SHH 0x10ab2360
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(53, 53, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10ab2380

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(54, 64, -1), ) // FUNCTION: SHH 0x10ab2470
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(65, 65, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10ab2490


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(66, 75, -1), ) // FUNCTION: SHH 0x10ab2630
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(76, 76, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10ab2650

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(77, 87, -1), ) // FUNCTION: SHH 0x10ab2740
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(88, 88, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10ab2760

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(89, 100, -1), ) // FUNCTION: SHH 0x10ab2850
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(101, 101, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10ab2870


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(102, 110, -1), ) // FUNCTION: SHH 0x10ab2a10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(111, 111, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10ab2a30

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(112, 121, -1), ) // FUNCTION: SHH 0x10ab2b20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(122, 122, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10ab2b40

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(123, 132, -1), ) // FUNCTION: SHH 0x10ab2c30
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(133, 133, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10ab2c50

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(134, 145, -1), ) // FUNCTION: SHH 0x10ab2d40
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(146, 146, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10ab2d60

SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TurnR180, char_script_Amnion) // FUNCTION: SHH 0x10ab2e50

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TurnR180)
// Stunned loop with both arms stuck after a two-arm smash. Breaks out after 10 seconds.
short sq_idx_Amnion_BF_TwoArmsStuck;
SCRIPT_SEQUENCE(seq_Amnion_BF_TwoArmsStuck, char_script_Amnion, "Amnion_BF_TwoArmsStuck", sq_idx_Amnion_BF_TwoArmsStuck) // FUNCTION: SHH 0x10ab2e80

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TwoArmsStuck) // FUNCTION: SHH 0x10ab2ed0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_notmoving);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmsStuck";
	m_speed = 0.85f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TwoArmsStuck) // FUNCTION: SHH 0x10ab2f40
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuck, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab2fe0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuck, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AddBoundToWorld(c.m_HFBackLDLeg); c.AddBoundToWorld(c.m_HFBackRDLeg);) // FUNCTION: SHH 0x10ab3000




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuck, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab3040
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TwoArmsStuck, char_script_Amnion) // FUNCTION: SHH 0x10ab3060
	float rCurTime = TGO::GetTotalElapsedGameTime();
	if (rCurTime > c.rStartStunTime + 10.0f)
	{
		c.Blend(sq_idx_Amnion_BF_TwoArmsStuck_Breakout, 0, 10, false);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TwoArmsStuck)

// Pulls both arms free after 100 points of damage while stuck, with a screen shake and blood on the camera.
short sq_idx_Amnion_BF_TwoArmsStuckToIdle;
SCRIPT_SEQUENCE(seq_Amnion_BF_TwoArmsStuckToIdle, char_script_Amnion, "Amnion_BF_TwoArmsStuckToIdle", sq_idx_Amnion_BF_TwoArmsStuckToIdle) // FUNCTION: SHH 0x10ab30d0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TwoArmsStuckToIdle) // FUNCTION: SHH 0x10ab3120
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmsStuckToIdleNorm";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TwoArmsStuckToIdle) // FUNCTION: SHH 0x10ab3150
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuckToIdle, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab3230
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuckToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_ScreenShake(0, 0.7f, 7.0f, 50.0f, 0.2f); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("CameraBloodSplat"), TIDStringLiteral("ambilicalUpperBase")); c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10ab3250




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuckToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rBFImpaleHappenedTimer = TGO::GetTotalElapsedGameTime() + 15.0; c.RemoveBoundFromWorld(c.m_HFBackLDLeg); c.RemoveBoundFromWorld(c.m_HFBackRDLeg); c.ClearImmunity(0);) // FUNCTION: SHH 0x10ab3390






	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuckToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab33f0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuckToIdle, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab3420
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TwoArmsStuckToIdle, char_script_Amnion) // FUNCTION: SHH 0x10ab3440

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TwoArmsStuckToIdle)
// Stun loop at critical health, in which the player can finish the Amnion. Recovers after 10 seconds.
short sq_idx_Amnion_BF_Stunned;
SCRIPT_SEQUENCE(seq_Amnion_BF_Stunned, char_script_Amnion, "Amnion_BF_Stunned", sq_idx_Amnion_BF_Stunned) // FUNCTION: SHH 0x10ab3470

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_Stunned) // FUNCTION: SHH 0x10ab34c0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_Stun_Idle";


SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_Stunned) // FUNCTION: SHH 0x10ab3510
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Stunned, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab35b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Stunned, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AddBoundToWorld(c.m_HFBackLDLeg); c.AddBoundToWorld(c.m_HFBackRDLeg);) // FUNCTION: SHH 0x10ab35d0



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Stunned, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab3610
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_Stunned, char_script_Amnion) // FUNCTION: SHH 0x10ab3630
	float rCurTime = TGO::GetTotalElapsedGameTime();
	if (rCurTime > c.rStartStunTime + 10.0f)
	{
		c.Blend(sq_idx_Amnion_BF_StunToIdle, 0, 10, false);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_Stunned)
// Recovers from the stun when the player did not finish the Amnion in time. Gives back 50 health points.
short sq_idx_Amnion_BF_StunToIdle;
SCRIPT_SEQUENCE(seq_Amnion_BF_StunToIdle, char_script_Amnion, "Amnion_BF_StunToIdle", sq_idx_Amnion_BF_StunToIdle) // FUNCTION: SHH 0x10ab36a0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_StunToIdle) // FUNCTION: SHH 0x10ab36f0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_Stun_Recovery";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_StunToIdle) // FUNCTION: SHH 0x10ab3720
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_StunToIdle, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab3800
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_StunToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.Health_RestorePoints(50.0f);

		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10ab3820
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_StunToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.RemoveBoundFromWorld(c.m_HFBackLDLeg); c.RemoveBoundFromWorld(c.m_HFBackRDLeg); c.bAmnNearDeath = false; c.ClearImmunity(0);) // FUNCTION: SHH 0x10ab3870






	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_StunToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab38c0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_StunToIdle, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab38f0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_StunToIdle, char_script_Amnion) // FUNCTION: SHH 0x10ab3910

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_StunToIdle)


// Taunt in the head-forward form, with which the Amnion starts when it is set up in the level. Fully committed
// until the clip ends.
short sq_idx_Amnion_HF_Taunt;
SCRIPT_SEQUENCE(seq_Amnion_HF_Taunt, char_script_Amnion, "Amnion_HF_Taunt", sq_idx_Amnion_HF_Taunt) // FUNCTION: SHH 0x10ab3940

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_Taunt) // FUNCTION: SHH 0x10ab3990
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_FidgetA";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_Taunt) // FUNCTION: SHH 0x10ab39c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_Taunt, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab3a60
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_Taunt, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab3a80


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_Taunt, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab3ab0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_Taunt, char_script_Amnion) // FUNCTION: SHH 0x10ab3ad0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_Taunt)
// Taunt in the belly-forward form. The beginning and the end of the clip play at half speed.
short sq_idx_Amnion_BF_Taunt;
SCRIPT_SEQUENCE(seq_Amnion_BF_Taunt, char_script_Amnion, "Amnion_BF_Taunt", sq_idx_Amnion_BF_Taunt) // FUNCTION: SHH 0x10ab3b00

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_Taunt) // FUNCTION: SHH 0x10ab3b50
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_FidgetA";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_Taunt) // FUNCTION: SHH 0x10ab3ba0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Taunt, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab3d80
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Taunt, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab3da0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Taunt, char_script_Amnion, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10ab3dd0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Taunt, char_script_Amnion, TFrameRangeCondition condition(16, 16, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10ab3df0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Taunt, char_script_Amnion, TFrameRangeCondition condition(17, 58, -1), ) // FUNCTION: SHH 0x10ab3e20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Taunt, char_script_Amnion, TFrameRangeCondition condition(59, 59, 0), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10ab3e40

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Taunt, char_script_Amnion, TFrameRangeCondition condition(60, -1, -1), ) // FUNCTION: SHH 0x10ab3e70
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_Taunt, char_script_Amnion) // FUNCTION: SHH 0x10ab3e90

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_Taunt)
