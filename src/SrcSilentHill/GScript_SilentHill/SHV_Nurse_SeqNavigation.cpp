// SHV_Nurse_SeqNavigation.cpp
#include "SHV_NurseCharacter.h"
#include "AutoGenCharSeq.h"







// First of the three ordinary idle loops, in which she is not frozen in a pose. An alert nurse picks one at
// random. She also goes to this one after waking from a pose.
short sq_idx_Nurse_Idle;
SCRIPT_SEQUENCE(seq_Nurse_Idle, char_script_Nurse, "Nurse_Idle", sq_idx_Nurse_Idle) // FUNCTION: SHH 0x10a2c680

SCRIPT_SEQUENCE_INIT(seq_Nurse_Idle) // FUNCTION: SHH 0x10a2c6d0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_idle_v1";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Idle) // FUNCTION: SHH 0x10a2c700
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2c7a0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a2c7c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2c7e0
SCRIPT_SEQUENCE_TICK(seq_Nurse_Idle, char_script_Nurse) // FUNCTION: SHH 0x10a2c800

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Idle)


// Second ordinary idle loop, chosen at random by Nav_SelectIdleSequence().
short sq_idx_Nurse_Idle1;
SCRIPT_SEQUENCE(seq_Nurse_Idle1, char_script_Nurse, "Nurse_Idle1", sq_idx_Nurse_Idle1) // FUNCTION: SHH 0x10a2c830

SCRIPT_SEQUENCE_INIT(seq_Nurse_Idle1) // FUNCTION: SHH 0x10a2c880
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_idle_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Idle1) // FUNCTION: SHH 0x10a2c8b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle1, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2c950


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle1, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a2c970
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle1, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2c990
SCRIPT_SEQUENCE_TICK(seq_Nurse_Idle1, char_script_Nurse) // FUNCTION: SHH 0x10a2c9b0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Idle1)


// Third ordinary idle loop, chosen at random by Nav_SelectIdleSequence().
short sq_idx_Nurse_Idle2;
SCRIPT_SEQUENCE(seq_Nurse_Idle2, char_script_Nurse, "Nurse_Idle2", sq_idx_Nurse_Idle2) // FUNCTION: SHH 0x10a2c9e0

SCRIPT_SEQUENCE_INIT(seq_Nurse_Idle2) // FUNCTION: SHH 0x10a2ca30
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_idle_v3";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Idle2) // FUNCTION: SHH 0x10a2ca60
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle2, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2cb00


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle2, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a2cb20
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle2, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2cb40
SCRIPT_SEQUENCE_TICK(seq_Nurse_Idle2, char_script_Nurse) // FUNCTION: SHH 0x10a2cb60

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Idle2)

// Frozen pose 1 of a relaxed nurse. The bPose flags pick the matching twitch and wake-up clips.
short sq_idx_Nurse_Pose1;
SCRIPT_SEQUENCE(seq_Nurse_Pose1, char_script_Nurse, "Nurse_Pose1", sq_idx_Nurse_Pose1) // FUNCTION: SHH 0x10a2cb90

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose1) // FUNCTION: SHH 0x10a2cbe0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_pose1";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose1) // FUNCTION: SHH 0x10a2cc10
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2ccb0

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = true; c.bPose2 = false; c.bPose3 = false; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2ccd0





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2cd20
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose1, char_script_Nurse) // FUNCTION: SHH 0x10a2cd40

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose1)


// Twitch in pose 1, played when a relaxed nurse hears running or an impact. Goes back to the pose.
short sq_idx_Nurse_Pose1_Twitch;
SCRIPT_SEQUENCE(seq_Nurse_Pose1_Twitch, char_script_Nurse, "Nurse_Pose1_Twitch", sq_idx_Nurse_Pose1_Twitch) // FUNCTION: SHH 0x10a2cd70

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose1_Twitch) // FUNCTION: SHH 0x10a2cdc0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose1_twitch";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose1_Twitch) // FUNCTION: SHH 0x10a2cdf0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Twitch, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2ceb0

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = true; c.bPose2 = false; c.bPose3 = false; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2ced0





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose1, 0, 0, false);) // FUNCTION: SHH 0x10a2cf20


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Twitch, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2cf50
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose1_Twitch, char_script_Nurse) // FUNCTION: SHH 0x10a2cf70

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose1_Twitch)

// Takes the nurse from an ordinary idle back into pose 1 after she has lost interest.
short sq_idx_Nurse_Pose1_Cooldown;
SCRIPT_SEQUENCE(seq_Nurse_Pose1_Cooldown, char_script_Nurse, "Nurse_Pose1_Cooldown", sq_idx_Nurse_Pose1_Cooldown) // FUNCTION: SHH 0x10a2cfa0

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose1_Cooldown) // FUNCTION: SHH 0x10a2cff0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose1_deactiveate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose1_Cooldown) // FUNCTION: SHH 0x10a2d020
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Cooldown, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2d0e0

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = true; c.bPose2 = false; c.bPose3 = false; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2d100





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose1, 0, 0, false);) // FUNCTION: SHH 0x10a2d150


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Cooldown, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2d180
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose1_Cooldown, char_script_Nurse) // FUNCTION: SHH 0x10a2d1a0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose1_Cooldown)


// Wakes the nurse from pose 1. Ends in the first ordinary idle loop.
short sq_idx_Nurse_Pose1_Alert;
SCRIPT_SEQUENCE(seq_Nurse_Pose1_Alert, char_script_Nurse, "Nurse_Pose1_Alert", sq_idx_Nurse_Pose1_Alert) // FUNCTION: SHH 0x10a2d1d0

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose1_Alert) // FUNCTION: SHH 0x10a2d220
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose1_activate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose1_Alert) // FUNCTION: SHH 0x10a2d250
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Alert, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2d310

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = true; c.bPose2 = false; c.bPose3 = false; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2d330





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Idle, 0, 0, false);) // FUNCTION: SHH 0x10a2d380


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Alert, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2d3b0
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose1_Alert, char_script_Nurse) // FUNCTION: SHH 0x10a2d3d0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose1_Alert)


// Frozen pose 2 of a relaxed nurse. Works like pose 1 with its own clips.
short sq_idx_Nurse_Pose2;
SCRIPT_SEQUENCE(seq_Nurse_Pose2, char_script_Nurse, "Nurse_Pose2", sq_idx_Nurse_Pose2) // FUNCTION: SHH 0x10a2d400

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose2) // FUNCTION: SHH 0x10a2d450
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_pose2";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose2) // FUNCTION: SHH 0x10a2d480
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2d520
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = true; c.bPose3 = false; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2d540






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2d590
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose2, char_script_Nurse) // FUNCTION: SHH 0x10a2d5b0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose2)


// Twitch in pose 2 after a noise that is not enough to wake her. Goes back to the pose.
short sq_idx_Nurse_Pose2_Twitch;
SCRIPT_SEQUENCE(seq_Nurse_Pose2_Twitch, char_script_Nurse, "Nurse_Pose2_Twitch", sq_idx_Nurse_Pose2_Twitch) // FUNCTION: SHH 0x10a2d5e0

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose2_Twitch) // FUNCTION: SHH 0x10a2d630
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose2_twitch";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose2_Twitch) // FUNCTION: SHH 0x10a2d660
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Twitch, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2d720
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = true; c.bPose3 = false; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2d740






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose2, 0, 0, false);) // FUNCTION: SHH 0x10a2d790


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Twitch, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2d7c0
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose2_Twitch, char_script_Nurse) // FUNCTION: SHH 0x10a2d7e0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose2_Twitch)

// Calms the nurse down into pose 2.
short sq_idx_Nurse_Pose2_Cooldown;
SCRIPT_SEQUENCE(seq_Nurse_Pose2_Cooldown, char_script_Nurse, "Nurse_Pose2_Cooldown", sq_idx_Nurse_Pose2_Cooldown) // FUNCTION: SHH 0x10a2d810

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose2_Cooldown) // FUNCTION: SHH 0x10a2d860
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose2_deactivate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose2_Cooldown) // FUNCTION: SHH 0x10a2d890
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Cooldown, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2d950
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = true; c.bPose3 = false; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2d970






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose2, 0, 0, false);) // FUNCTION: SHH 0x10a2d9c0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Cooldown, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2d9f0
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose2_Cooldown, char_script_Nurse) // FUNCTION: SHH 0x10a2da10

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose2_Cooldown)


// Wakes the nurse from pose 2, then plays the first ordinary idle loop.
short sq_idx_Nurse_Pose2_Alert;
SCRIPT_SEQUENCE(seq_Nurse_Pose2_Alert, char_script_Nurse, "Nurse_Pose2_Alert", sq_idx_Nurse_Pose2_Alert) // FUNCTION: SHH 0x10a2da40

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose2_Alert) // FUNCTION: SHH 0x10a2da90
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose2_activate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose2_Alert) // FUNCTION: SHH 0x10a2dac0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Alert, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2db80
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = true; c.bPose3 = false; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2dba0






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Idle, 0, 0, false);) // FUNCTION: SHH 0x10a2dbf0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Alert, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2dc20
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose2_Alert, char_script_Nurse) // FUNCTION: SHH 0x10a2dc40

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose2_Alert)


// Frozen pose 3 of a relaxed nurse. Works like pose 1 with its own clips.
short sq_idx_Nurse_Pose3;
SCRIPT_SEQUENCE(seq_Nurse_Pose3, char_script_Nurse, "Nurse_Pose3", sq_idx_Nurse_Pose3) // FUNCTION: SHH 0x10a2dc70

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose3) // FUNCTION: SHH 0x10a2dcc0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_pose3";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose3) // FUNCTION: SHH 0x10a2dcf0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2dd90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = true; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2ddb0






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2de00
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose3, char_script_Nurse) // FUNCTION: SHH 0x10a2de20


SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose3)


// Twitch in pose 3 after a noise that is not enough to wake her. Goes back to the pose.
short sq_idx_Nurse_Pose3_Twitch;
SCRIPT_SEQUENCE(seq_Nurse_Pose3_Twitch, char_script_Nurse, "Nurse_Pose3_Twitch", sq_idx_Nurse_Pose3_Twitch) // FUNCTION: SHH 0x10a2de50

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose3_Twitch) // FUNCTION: SHH 0x10a2dea0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose3_twitch";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose3_Twitch) // FUNCTION: SHH 0x10a2ded0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Twitch, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2df90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = true; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2dfb0






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose3, 0, 0, false);) // FUNCTION: SHH 0x10a2e000


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Twitch, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2e030
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose3_Twitch, char_script_Nurse) // FUNCTION: SHH 0x10a2e050

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose3_Twitch)

// Calms the nurse down into pose 3.
short sq_idx_Nurse_Pose3_Cooldown;
SCRIPT_SEQUENCE(seq_Nurse_Pose3_Cooldown, char_script_Nurse, "Nurse_Pose3_Cooldown", sq_idx_Nurse_Pose3_Cooldown) // FUNCTION: SHH 0x10a2e080

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose3_Cooldown) // FUNCTION: SHH 0x10a2e0d0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose3_deactivate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose3_Cooldown) // FUNCTION: SHH 0x10a2e100
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Cooldown, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2e1c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = true; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2e1e0






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose3, 0, 0, false);) // FUNCTION: SHH 0x10a2e230


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Cooldown, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2e260
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose3_Cooldown, char_script_Nurse) // FUNCTION: SHH 0x10a2e280

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose3_Cooldown)


// Wakes the nurse from pose 3, then plays the first ordinary idle loop.
short sq_idx_Nurse_Pose3_Alert;
SCRIPT_SEQUENCE(seq_Nurse_Pose3_Alert, char_script_Nurse, "Nurse_Pose3_Alert", sq_idx_Nurse_Pose3_Alert) // FUNCTION: SHH 0x10a2e2b0

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose3_Alert) // FUNCTION: SHH 0x10a2e300
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose3_activate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose3_Alert) // FUNCTION: SHH 0x10a2e330
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Alert, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2e3f0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = true; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2e410






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Idle, 0, 0, false);) // FUNCTION: SHH 0x10a2e460


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Alert, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2e490
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose3_Alert, char_script_Nurse) // FUNCTION: SHH 0x10a2e4b0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose3_Alert)


// Frozen pose 4 of a relaxed nurse. Works like pose 1 with its own clips.
short sq_idx_Nurse_Pose4;
SCRIPT_SEQUENCE(seq_Nurse_Pose4, char_script_Nurse, "Nurse_Pose4", sq_idx_Nurse_Pose4) // FUNCTION: SHH 0x10a2e4e0

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose4) // FUNCTION: SHH 0x10a2e530
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_pose4";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose4) // FUNCTION: SHH 0x10a2e560
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2e600
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = false; c.bPose4 = true; c.bPose5 = false;) // FUNCTION: SHH 0x10a2e620






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2e670
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose4, char_script_Nurse) // FUNCTION: SHH 0x10a2e690

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose4)


// Twitch in pose 4 after a noise that is not enough to wake her. Goes back to the pose.
short sq_idx_Nurse_Pose4_Twitch;
SCRIPT_SEQUENCE(seq_Nurse_Pose4_Twitch, char_script_Nurse, "Nurse_Pose4_Twitch", sq_idx_Nurse_Pose4_Twitch) // FUNCTION: SHH 0x10a2e6c0

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose4_Twitch) // FUNCTION: SHH 0x10a2e710
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose4_twitch";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose4_Twitch) // FUNCTION: SHH 0x10a2e740
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Twitch, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2e800
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = false; c.bPose4 = true; c.bPose5 = false;) // FUNCTION: SHH 0x10a2e820






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose4, 0, 0, false);) // FUNCTION: SHH 0x10a2e870


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Twitch, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2e8a0
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose4_Twitch, char_script_Nurse) // FUNCTION: SHH 0x10a2e8c0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose4_Twitch)

// Calms the nurse down into pose 4.
short sq_idx_Nurse_Pose4_Cooldown;
SCRIPT_SEQUENCE(seq_Nurse_Pose4_Cooldown, char_script_Nurse, "Nurse_Pose4_Cooldown", sq_idx_Nurse_Pose4_Cooldown) // FUNCTION: SHH 0x10a2e8f0

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose4_Cooldown) // FUNCTION: SHH 0x10a2e940
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose4_deactivate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose4_Cooldown) // FUNCTION: SHH 0x10a2e970
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Cooldown, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2ea30
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = false; c.bPose4 = true; c.bPose5 = false;) // FUNCTION: SHH 0x10a2ea50






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose4, 0, 0, false);) // FUNCTION: SHH 0x10a2eaa0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Cooldown, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2ead0
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose4_Cooldown, char_script_Nurse) // FUNCTION: SHH 0x10a2eaf0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose4_Cooldown)


// Wakes the nurse from pose 4, then plays the first ordinary idle loop.
short sq_idx_Nurse_Pose4_Alert;
SCRIPT_SEQUENCE(seq_Nurse_Pose4_Alert, char_script_Nurse, "Nurse_Pose4_Alert", sq_idx_Nurse_Pose4_Alert) // FUNCTION: SHH 0x10a2eb20

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose4_Alert) // FUNCTION: SHH 0x10a2eb70
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose4_activate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose4_Alert) // FUNCTION: SHH 0x10a2eba0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Alert, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2ec60
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = false; c.bPose4 = true; c.bPose5 = false;) // FUNCTION: SHH 0x10a2ec80






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Idle, 0, 0, false);) // FUNCTION: SHH 0x10a2ecd0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Alert, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2ed00
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose4_Alert, char_script_Nurse) // FUNCTION: SHH 0x10a2ed20

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose4_Alert)


// Frozen pose 5 of a relaxed nurse. Works like pose 1 with its own clips.
short sq_idx_Nurse_Pose5;
SCRIPT_SEQUENCE(seq_Nurse_Pose5, char_script_Nurse, "Nurse_Pose5", sq_idx_Nurse_Pose5) // FUNCTION: SHH 0x10a2ed50

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose5) // FUNCTION: SHH 0x10a2eda0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_pose5";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose5) // FUNCTION: SHH 0x10a2edd0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2ee70
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = false; c.bPose4 = false; c.bPose5 = true;) // FUNCTION: SHH 0x10a2ee90






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2eee0
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose5, char_script_Nurse) // FUNCTION: SHH 0x10a2ef00

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose5)


// Twitch in pose 5 after a noise that is not enough to wake her. Goes back to the pose.
short sq_idx_Nurse_Pose5_Twitch;
SCRIPT_SEQUENCE(seq_Nurse_Pose5_Twitch, char_script_Nurse, "Nurse_Pose5_Twitch", sq_idx_Nurse_Pose5_Twitch) // FUNCTION: SHH 0x10a2ef30

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose5_Twitch) // FUNCTION: SHH 0x10a2ef80
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose5_twitch";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose5_Twitch) // FUNCTION: SHH 0x10a2efb0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Twitch, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2f070
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = false; c.bPose4 = false; c.bPose5 = true;) // FUNCTION: SHH 0x10a2f090






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose5, 0, 0, false);) // FUNCTION: SHH 0x10a2f0e0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Twitch, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2f110
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose5_Twitch, char_script_Nurse) // FUNCTION: SHH 0x10a2f130

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose5_Twitch)

// Calms the nurse down into pose 5.
short sq_idx_Nurse_Pose5_Cooldown;
SCRIPT_SEQUENCE(seq_Nurse_Pose5_Cooldown, char_script_Nurse, "Nurse_Pose5_Cooldown", sq_idx_Nurse_Pose5_Cooldown) // FUNCTION: SHH 0x10a2f160

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose5_Cooldown) // FUNCTION: SHH 0x10a2f1b0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose5_deactiveate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose5_Cooldown) // FUNCTION: SHH 0x10a2f1e0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Cooldown, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2f2a0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = false; c.bPose4 = false; c.bPose5 = true;) // FUNCTION: SHH 0x10a2f2c0






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose5, 0, 0, false);) // FUNCTION: SHH 0x10a2f310


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Cooldown, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2f340
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose5_Cooldown, char_script_Nurse) // FUNCTION: SHH 0x10a2f360

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose5_Cooldown)


// Wakes the nurse from pose 5, then plays the first ordinary idle loop.
short sq_idx_Nurse_Pose5_Alert;
SCRIPT_SEQUENCE(seq_Nurse_Pose5_Alert, char_script_Nurse, "Nurse_Pose5_Alert", sq_idx_Nurse_Pose5_Alert) // FUNCTION: SHH 0x10a2f390

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose5_Alert) // FUNCTION: SHH 0x10a2f3e0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose5_activate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose5_Alert) // FUNCTION: SHH 0x10a2f410
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Alert, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2f4d0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = false; c.bPose4 = false; c.bPose5 = true;) // FUNCTION: SHH 0x10a2f4f0






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Idle, 0, 0, false);) // FUNCTION: SHH 0x10a2f540


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Alert, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2f570
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose5_Alert, char_script_Nurse) // FUNCTION: SHH 0x10a2f590

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose5_Alert)

// First forward walk clip. At the end of each loop it moves the shared choice of walk clips on by one, but does
// not play the clip it gets.
short sq_idx_Nurse_WalkF_1;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_1, char_script_Nurse, "Nurse_WalkF_1", sq_idx_Nurse_WalkF_1) // FUNCTION: SHH 0x10a2f5c0

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_1) // FUNCTION: SHH 0x10a2f610
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "testwalk";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_1) // FUNCTION: SHH 0x10a2f650
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_1, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2f710


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_1, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a2f730
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_1, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.bIdleSelected = false; short sTargetSequence = sq_idx_Nurse_WalkF_1; int iStartFrame = 0; int iBlendFrames = 10; c.Nav_SelectWalkSequence(sTargetSequence, iStartFrame, iBlendFrames);) // FUNCTION: SHH 0x10a2f750











	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_1, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2f7b0
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_1, char_script_Nurse) // FUNCTION: SHH 0x10a2f7d0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_1)


// Sidestep to the left. The stalk code always chooses this clip when the nurse moves around her target.
short sq_idx_Nurse_WalkL;
SCRIPT_SEQUENCE(seq_Nurse_WalkL, char_script_Nurse, "Nurse_WalkL", sq_idx_Nurse_WalkL) // FUNCTION: SHH 0x10a2f800

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkL) // FUNCTION: SHH 0x10a2f850
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "nrs_walkl";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkL) // FUNCTION: SHH 0x10a2f890
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkL, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2f950


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a2f970











	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // FUNCTION: SHH 0x10a2f990
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkL, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2f9b0
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkL, char_script_Nurse) // FUNCTION: SHH 0x10a2f9d0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkL)


// Sidestep to the right. The only code that would choose it is never reached.
short sq_idx_Nurse_WalkR;
SCRIPT_SEQUENCE(seq_Nurse_WalkR, char_script_Nurse, "Nurse_WalkR", sq_idx_Nurse_WalkR) // FUNCTION: SHH 0x10a2fa00

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkR) // FUNCTION: SHH 0x10a2fa50
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "nrs_walkr";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkR) // FUNCTION: SHH 0x10a2fa90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2fb50


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a2fb70











	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // FUNCTION: SHH 0x10a2fb90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkR, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2fbb0
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkR, char_script_Nurse) // FUNCTION: SHH 0x10a2fbd0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkR)

// Backward walk. The only code that would choose it is never reached.
short sq_idx_Nurse_WalkB;
SCRIPT_SEQUENCE(seq_Nurse_WalkB, char_script_Nurse, "Nurse_WalkB", sq_idx_Nurse_WalkB) // FUNCTION: SHH 0x10a2fc00

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkB) // FUNCTION: SHH 0x10a2fc50
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "nrs_walkb";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkB) // FUNCTION: SHH 0x10a2fc90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkB, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2fd50


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a2fd70











	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // FUNCTION: SHH 0x10a2fd90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkB, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2fdb0
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkB, char_script_Nurse) // FUNCTION: SHH 0x10a2fdd0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkB)

// Second forward walk clip. Moves the shared choice of walk clips on by one at the end of each loop.
short sq_idx_Nurse_WalkF_2;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_2, char_script_Nurse, "Nurse_WalkF_2", sq_idx_Nurse_WalkF_2) // FUNCTION: SHH 0x10a2fe00

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_2) // FUNCTION: SHH 0x10a2fe50
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "nrs_walkf_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_2) // FUNCTION: SHH 0x10a2fe90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_2, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2ff50


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_2, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a2ff70
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_2, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), short sTargetSequence = sq_idx_Nurse_WalkF_1; int iStartFrame = 0; int iBlendFrames = 10; c.Nav_SelectWalkSequence(sTargetSequence, iStartFrame, iBlendFrames);) // FUNCTION: SHH 0x10a2ff90









	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_2, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2ffe0
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_2, char_script_Nurse) // FUNCTION: SHH 0x10a30000

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_2)


// Third forward walk clip. Moves the shared choice of walk clips on by one at the end of each loop.
short sq_idx_Nurse_WalkF_3;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_3, char_script_Nurse, "Nurse_WalkF_3", sq_idx_Nurse_WalkF_3) // FUNCTION: SHH 0x10a30030

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_3) // FUNCTION: SHH 0x10a30080
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "nrs_walkf_v3";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_3) // FUNCTION: SHH 0x10a300c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_3, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a30180


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_3, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a301a0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_3, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), short sTargetSequence = sq_idx_Nurse_WalkF_1; int iStartFrame = 0; int iBlendFrames = 10; c.Nav_SelectWalkSequence(sTargetSequence, iStartFrame, iBlendFrames);) // FUNCTION: SHH 0x10a301c0









	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_3, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a30210
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_3, char_script_Nurse) // FUNCTION: SHH 0x10a30230

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_3)


// Quarter turn to the right on the spot. Loops without the movement stored in the clip.
short sq_idx_Nurse_TurnR;
SCRIPT_SEQUENCE(seq_Nurse_TurnR, char_script_Nurse, "Nurse_TurnR", sq_idx_Nurse_TurnR) // FUNCTION: SHH 0x10a30260

SCRIPT_SEQUENCE_INIT(seq_Nurse_TurnR) // FUNCTION: SHH 0x10a302b0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_turnr90";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_TurnR) // FUNCTION: SHH 0x10a302e0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a303a0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter),


		c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10a303c0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a303f0





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a30420
SCRIPT_SEQUENCE_TICK(seq_Nurse_TurnR, char_script_Nurse) // FUNCTION: SHH 0x10a30440






SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_TurnR)

// Quarter turn to the left on the spot. Loops without the movement stored in the clip.
short sq_idx_Nurse_TurnL;
SCRIPT_SEQUENCE(seq_Nurse_TurnL, char_script_Nurse, "Nurse_TurnL", sq_idx_Nurse_TurnL) // FUNCTION: SHH 0x10a30470

SCRIPT_SEQUENCE_INIT(seq_Nurse_TurnL) // FUNCTION: SHH 0x10a304c0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_turnl90";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_TurnL) // FUNCTION: SHH 0x10a304f0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a305b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter),


		c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10a305d0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a30600





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a30630
SCRIPT_SEQUENCE_TICK(seq_Nurse_TurnL, char_script_Nurse) // FUNCTION: SHH 0x10a30650







SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_TurnL)

// Half turn to the right on the spot. The clip itself turns the nurse. From frame 55 she is also turned until
// her back is towards the target.
short sq_idx_Nurse_TurnR_180;
SCRIPT_SEQUENCE(seq_Nurse_TurnR_180, char_script_Nurse, "Nurse_TurnR_180", sq_idx_Nurse_TurnR_180) // FUNCTION: SHH 0x10a30680
bool bRotating = false;

SCRIPT_SEQUENCE_INIT(seq_Nurse_TurnR_180) // FUNCTION: SHH 0x10a306d0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_turnr180";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_TurnR_180) // FUNCTION: SHH 0x10a30700
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR_180, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a30860
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR_180, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDisableAllRotation = true; c.Anim_Translate(true, false, true); c.Anim_Translate(true, false, false); bRotating = false;) // FUNCTION: SHH 0x10a30880






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR_180, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a308d0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR_180, char_script_Nurse, TFrameRangeCondition condition(0, 54, -1), ) // FUNCTION: SHH 0x10a30910
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR_180, char_script_Nurse, TFrameRangeCondition condition(55, 55, 0), bRotating = true;) // FUNCTION: SHH 0x10a30930

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR_180, char_script_Nurse, TFrameRangeCondition condition(56, -1, -1), ) // FUNCTION: SHH 0x10a30950
SCRIPT_SEQUENCE_TICK(seq_Nurse_TurnR_180, char_script_Nurse) // FUNCTION: SHH 0x10a30970
	if (bRotating)
	{
		TVector vFacing;
		c.AI_GetFacingToTarget(vFacing);
		if (!vFacing.IsZero()) { c.Rotate_TowardsFacing(-vFacing, 200.0f, false, false); }
	}










SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_TurnR_180)

// Half turn to the left on the spot. Works like TurnR_180, with its own copy of the rotation flag.
short sq_idx_Nurse_TurnL_180;
SCRIPT_SEQUENCE(seq_Nurse_TurnL_180, char_script_Nurse, "Nurse_TurnL_180", sq_idx_Nurse_TurnL_180) // FUNCTION: SHH 0x10a30a90
bool bRotating = false;

SCRIPT_SEQUENCE_INIT(seq_Nurse_TurnL_180) // FUNCTION: SHH 0x10a30ae0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_turnl180";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_TurnL_180) // FUNCTION: SHH 0x10a30b10
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL_180, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a30c70
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL_180, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDisableAllRotation = true; c.Anim_Translate(true, false, true); c.Anim_Translate(true, false, false); bRotating = false;) // FUNCTION: SHH 0x10a30c90






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL_180, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a30ce0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL_180, char_script_Nurse, TFrameRangeCondition condition(0, 54, -1), ) // FUNCTION: SHH 0x10a30d20
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL_180, char_script_Nurse, TFrameRangeCondition condition(55, 55, 0), bRotating = true;) // FUNCTION: SHH 0x10a30d40

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL_180, char_script_Nurse, TFrameRangeCondition condition(56, -1, -1), ) // FUNCTION: SHH 0x10a30d60
SCRIPT_SEQUENCE_TICK(seq_Nurse_TurnL_180, char_script_Nurse) // FUNCTION: SHH 0x10a30d80
	if (bRotating)
	{
		TVector vFacing;
		c.AI_GetFacingToTarget(vFacing);
		if (!vFacing.IsZero()) { c.Rotate_TowardsFacing(-vFacing, 200.0f, false, false); }
	}









SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_TurnL_180)


// Forward run loop. Despite its name it plays a walk clip.
short sq_idx_Nurse_RunF;
SCRIPT_SEQUENCE(seq_Nurse_RunF, char_script_Nurse, "Nurse_RunF", sq_idx_Nurse_RunF) // FUNCTION: SHH 0x10a30ea0

SCRIPT_SEQUENCE_INIT(seq_Nurse_RunF) // FUNCTION: SHH 0x10a30ef0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "NRS_WalkF_v1";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_RunF) // FUNCTION: SHH 0x10a30f30
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_RunF, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a30fd0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_RunF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a30ff0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_RunF, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a31010
SCRIPT_SEQUENCE_TICK(seq_Nurse_RunF, char_script_Nurse) // FUNCTION: SHH 0x10a31030

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_RunF)



// Walk loop in every direction. Blends the four walk clips and the idle clip by direction of movement.
short sq_idx_Nurse_Omni_Walk;
SCRIPT_SEQUENCE(seq_Nurse_Omni_Walk, char_script_Nurse, "Nurse_Omni_Walk", sq_idx_Nurse_Omni_Walk) // FUNCTION: SHH 0x10a31060

SCRIPT_SEQUENCE_INIT(seq_Nurse_Omni_Walk) // FUNCTION: SHH 0x10a310b0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "testwalk, nrs_walkr, nrs_walkb, nrs_walkl, nrs_idle_v1";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Omni_Walk) // FUNCTION: SHH 0x10a31100

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Walk, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a311a0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Walk, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a311c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Walk, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a311e0
SCRIPT_SEQUENCE_TICK(seq_Nurse_Omni_Walk, char_script_Nurse) // FUNCTION: SHH 0x10a31200

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Omni_Walk)


// Run loop in every direction. It has exactly the same clips as Omni_Walk.
short sq_idx_Nurse_Omni_Run;
SCRIPT_SEQUENCE(seq_Nurse_Omni_Run, char_script_Nurse, "Nurse_Omni_Run", sq_idx_Nurse_Omni_Run) // FUNCTION: SHH 0x10a31230

SCRIPT_SEQUENCE_INIT(seq_Nurse_Omni_Run) // FUNCTION: SHH 0x10a31280
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "testwalk, nrs_walkr, nrs_walkb, nrs_walkl, nrs_idle_v1";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Omni_Run) // FUNCTION: SHH 0x10a312d0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Run, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a31390

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Run, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a313b0

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Run, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10a313d0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Run, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a313f0
SCRIPT_SEQUENCE_TICK(seq_Nurse_Omni_Run, char_script_Nurse) // FUNCTION: SHH 0x10a31410

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Omni_Run)

// Stalk loop, which blends the four walk clips and the idle clip. She starts with it when she begins to stalk a
// target.
short sq_idx_Nurse_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Nurse_Omni_Stalk, char_script_Nurse, "Nurse_Omni_Stalk", sq_idx_Nurse_Omni_Stalk) // FUNCTION: SHH 0x10a31440

SCRIPT_SEQUENCE_INIT(seq_Nurse_Omni_Stalk) // FUNCTION: SHH 0x10a31490
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);

	m_animName = "testwalk, nrs_walkr, nrs_walkb, nrs_walkl, nrs_idle_v1";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Omni_Stalk) // FUNCTION: SHH 0x10a314d0

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Stalk, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a31570


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Stalk, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a31590
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Stalk, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a315b0
SCRIPT_SEQUENCE_TICK(seq_Nurse_Omni_Stalk, char_script_Nurse) // FUNCTION: SHH 0x10a315d0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Omni_Stalk)


// Slashes a door open. All collisions are off until the clip ends and the nurse lets go of the door.
short sq_idx_Nurse_IMS_Door_Open;
SCRIPT_SEQUENCE(seq_Nurse_IMS_Door_Open, char_script_Nurse, "Nurse_IMS_Door_Open", sq_idx_Nurse_IMS_Door_Open) // FUNCTION: SHH 0x10a31600

SCRIPT_SEQUENCE_INIT(seq_Nurse_IMS_Door_Open) // FUNCTION: SHH 0x10a31650
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "ims_nrs_doorl_slash";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_IMS_Door_Open) // FUNCTION: SHH 0x10a31680
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a31760
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x10a31780


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.IMS_ClearIMS();

		c.Phys_RestoreCollisions();) // FUNCTION: SHH 0x10a317a0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a317d0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a31800
SCRIPT_SEQUENCE_TICK(seq_Nurse_IMS_Door_Open, char_script_Nurse) // FUNCTION: SHH 0x10a31820

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_IMS_Door_Open)


// Opens a door with two slashes. The right-hand version uses the same clip as Door_Open_Bash.
short sq_idx_Nurse_IMS_Door_Open_Bash_Right;
SCRIPT_SEQUENCE(seq_Nurse_IMS_Door_Open_Bash_Right, char_script_Nurse, "Nurse_IMS_Door_Open_Bash_Right", sq_idx_Nurse_IMS_Door_Open_Bash_Right) // FUNCTION: SHH 0x10a31850

SCRIPT_SEQUENCE_INIT(seq_Nurse_IMS_Door_Open_Bash_Right) // FUNCTION: SHH 0x10a318a0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "ims_nrs_doorl_slash_x2";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_IMS_Door_Open_Bash_Right) // FUNCTION: SHH 0x10a318d0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash_Right, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a319b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x10a319d0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.IMS_ClearIMS();

		c.Phys_RestoreCollisions();) // FUNCTION: SHH 0x10a319f0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a31a20


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash_Right, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a31a50
SCRIPT_SEQUENCE_TICK(seq_Nurse_IMS_Door_Open_Bash_Right, char_script_Nurse) // FUNCTION: SHH 0x10a31a70

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_IMS_Door_Open_Bash_Right)


// Slashes a door open. The right-hand version uses the same clip as Door_Open.
short sq_idx_Nurse_IMS_Door_Open_Right;
SCRIPT_SEQUENCE(seq_Nurse_IMS_Door_Open_Right, char_script_Nurse, "Nurse_IMS_Door_Open_Right", sq_idx_Nurse_IMS_Door_Open_Right) // FUNCTION: SHH 0x10a31aa0

SCRIPT_SEQUENCE_INIT(seq_Nurse_IMS_Door_Open_Right) // FUNCTION: SHH 0x10a31af0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "ims_nrs_doorl_slash";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_IMS_Door_Open_Right) // FUNCTION: SHH 0x10a31b20
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Right, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a31c00
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x10a31c20


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.IMS_ClearIMS();

		c.Phys_RestoreCollisions();) // FUNCTION: SHH 0x10a31c40
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a31c70


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Right, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a31ca0
SCRIPT_SEQUENCE_TICK(seq_Nurse_IMS_Door_Open_Right, char_script_Nurse) // FUNCTION: SHH 0x10a31cc0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_IMS_Door_Open_Right)


// Opens a door with two slashes. All collisions are off until the clip ends and the nurse lets go of the door.
short sq_idx_Nurse_IMS_Door_Open_Bash;
SCRIPT_SEQUENCE(seq_Nurse_IMS_Door_Open_Bash, char_script_Nurse, "Nurse_IMS_Door_Open_Bash", sq_idx_Nurse_IMS_Door_Open_Bash) // FUNCTION: SHH 0x10a31cf0

SCRIPT_SEQUENCE_INIT(seq_Nurse_IMS_Door_Open_Bash) // FUNCTION: SHH 0x10a31d40
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "ims_nrs_doorl_slash_x2";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_IMS_Door_Open_Bash) // FUNCTION: SHH 0x10a31d70
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a31e50
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x10a31e70


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.IMS_ClearIMS();

		c.Phys_RestoreCollisions();) // FUNCTION: SHH 0x10a31e90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a31ec0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a31ef0
SCRIPT_SEQUENCE_TICK(seq_Nurse_IMS_Door_Open_Bash, char_script_Nurse) // FUNCTION: SHH 0x10a31f10

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_IMS_Door_Open_Bash)
