// SHV_Needler_SeqElevator.cpp
#include "SHV_NeedlerCharacter.h"
#include "SHV_AlexCharacter.h"
#include "AutoGenCharSeq.h"







// The Needler jumps onto the side of the elevator, which shakes the screen at tick 67. It switches to its
// elevator state, starts there with 43 health points, and takes no damage from attacks up to power level 5
// until the clip ends.
short sq_idx_NDL_IMS_Elev_JumpSide;
SCRIPT_SEQUENCE(seq_NDL_IMS_Elev_JumpSide, char_script_Needler, "NDL_IMS_Elev_JumpSide", sq_idx_NDL_IMS_Elev_JumpSide) // FUNCTION: SHH 0x10a01300

SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_Elev_JumpSide) // FUNCTION: SHH 0x10a01350
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_NDL_Elevator_Jump_Side";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_Elev_JumpSide) // FUNCTION: SHH 0x10a01390
	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpSide, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a01510
	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpSide, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.sCurrentAttachmentPoint = c.IMS_AttachmentName(); c.bIsUsingElevatorNav = true; c.SwitchState(10, false); c.Immunity(5, 0.0f, 0.0f, 0, false, 0x20000000); c.Health_SetAmount(43.0f);) // FUNCTION: SHH 0x10a01530






	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpSide, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Elev_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a015f0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpSide, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a01620


	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpSide, char_script_Needler, TFrameRangeCondition condition(0, 66, -1), ) // FUNCTION: SHH 0x10a01640
	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpSide, char_script_Needler, TFrameRangeCondition condition(67, 67, 0), c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f);) // FUNCTION: SHH 0x10a01660

	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpSide, char_script_Needler, TFrameRangeCondition condition(68, -1, -1), ) // FUNCTION: SHH 0x10a016b0
SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_Elev_JumpSide, char_script_Needler) // FUNCTION: SHH 0x10a016d0

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_Elev_JumpSide)

// The Needler jumps onto the front of the elevator, which shakes the screen at tick 64. The rest works like the
// jump onto the side.
short sq_idx_NDL_IMS_Elev_JumpFront;
SCRIPT_SEQUENCE(seq_NDL_IMS_Elev_JumpFront, char_script_Needler, "NDL_IMS_Elev_JumpFront", sq_idx_NDL_IMS_Elev_JumpFront) // FUNCTION: SHH 0x10a01700

SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_Elev_JumpFront) // FUNCTION: SHH 0x10a01750
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_NDL_Elevator_Jump_Front";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_Elev_JumpFront) // FUNCTION: SHH 0x10a01790
	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpFront, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a01910
	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpFront, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.sCurrentAttachmentPoint = c.IMS_AttachmentName(); c.bIsUsingElevatorNav = true; c.SwitchState(10, false); c.Immunity(5, 0.0f, 0.0f, 0, false, 0x20000000); c.Health_SetAmount(43.0f);) // FUNCTION: SHH 0x10a01930






	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpFront, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Elev_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a019f0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpFront, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a01a20

	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpFront, char_script_Needler, TFrameRangeCondition condition(0, 63, -1), ) // FUNCTION: SHH 0x10a01a40
	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpFront, char_script_Needler, TFrameRangeCondition condition(64, 64, 0), c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f);) // FUNCTION: SHH 0x10a01a60


	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpFront, char_script_Needler, TFrameRangeCondition condition(65, -1, -1), ) // FUNCTION: SHH 0x10a01ab0
SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_Elev_JumpFront, char_script_Needler) // FUNCTION: SHH 0x10a01ad0

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_Elev_JumpFront)







// The Needler clings to the elevator, in a loop, and chooses its next attack. In the hotel it can stab only
// through a side that is already broken; at any other side it tries to break through. On other maps it can
// always stab.
short sq_idx_NDL_Elev_Idle;
SCRIPT_SEQUENCE(seq_NDL_Elev_Idle, char_script_Needler, "NDL_Elev_Idle", sq_idx_NDL_Elev_Idle) // FUNCTION: SHH 0x10a01b00

SCRIPT_SEQUENCE_INIT(seq_NDL_Elev_Idle) // FUNCTION: SHH 0x10a01b50
	m_defaultCategory.Set(_sqcat_jump);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NDL_Elevator_Idle";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Elev_Idle) // FUNCTION: SHH 0x10a01ba0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Idle, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a01c20
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Idle, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a01c40
SCRIPT_SEQUENCE_TICK(seq_NDL_Elev_Idle, char_script_Needler) // FUNCTION: SHH 0x10a01c60
	char_script_Alex* pAlex = (char_script_Alex*)c.GetScriptCharacter(c.Get_PlayerID());

	if (c.IsMap("m05_hotel") || c.IsMap("needler_elevator"))
	{
		if (pAlex)
		{
			int brokenFlags = pAlex->elevatorBrokenFlags;
			if ((c.sCurrentAttachmentPoint == TIDStringLiteral("attachmentPoint1") && (brokenFlags & 2)) ||
				(c.sCurrentAttachmentPoint == TIDStringLiteral("attachmentPoint3") && (brokenFlags & 1)) ||
				(c.sCurrentAttachmentPoint == TIDStringLiteral("attachmentPoint2") && (brokenFlags & 4)))
			{
				c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2), sq_idx_NDL_Elev_StabL, 0, 10, false, 24);
				c.AI_Blend(c.gbCommand_WasOn(34, 0, 0, 2), sq_idx_NDL_Elev_StabF, 0, 10, false, 24);
			}
			else
			{
				c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2), sq_idx_NDL_Elev_Breakthrough_Attempt, 0, 10, false, 24);
			}
		}
	}
	else
	{
		c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2), sq_idx_NDL_Elev_StabL, 0, 10, false, 24);
		c.AI_Blend(c.gbCommand_WasOn(34, 0, 0, 2), sq_idx_NDL_Elev_StabF, 0, 10, false, 24);
	}









SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Elev_Idle)


































// Stab into the elevator with the left leg blade, which can hit from tick 44 to 88. The clip below does the
// same with the right blade, from tick 43 to 87. Both return to the elevator idle.
short sq_idx_NDL_Elev_StabL;
SCRIPT_SEQUENCE(seq_NDL_Elev_StabL, char_script_Needler, "NDL_Elev_StabL", sq_idx_NDL_Elev_StabL) SCRIPT_SEQUENCE_INIT(seq_NDL_Elev_StabL) m_defaultCategory.Set(_sqcat_jump); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NDL_Elevator_StabL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_Elev_StabL) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabL, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Elev_Idle, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabL, char_script_Needler, TFrameRangeCondition condition(0, 43, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabL, char_script_Needler, TFrameRangeCondition condition(44, 44, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftFoot, 0.5f, 0.5f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftBlade, 0.5f, 0.5f);) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabL, char_script_Needler, TFrameRangeCondition condition(45, 87, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabL, char_script_Needler, TFrameRangeCondition condition(88, 88, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftFoot);) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabL, char_script_Needler, TFrameRangeCondition condition(89, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_Elev_StabL, char_script_Needler) SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Elev_StabL) short sq_idx_NDL_Elev_StabF; // FUNCTION: SHH 0x10a020b0 // FUNCTION: SHH 0x10a02100 // FUNCTION: SHH 0x10a02150 // FUNCTION: SHH 0x10a02330 // FUNCTION: SHH 0x10a02350 // FUNCTION: SHH 0x10a02380 // FUNCTION: SHH 0x10a023a0 // FUNCTION: SHH 0x10a02430 // FUNCTION: SHH 0x10a02450 // FUNCTION: SHH 0x10a024c0 // FUNCTION: SHH 0x10a024e0
SCRIPT_SEQUENCE(seq_NDL_Elev_StabF, char_script_Needler, "NDL_Elev_StabF", sq_idx_NDL_Elev_StabF) SCRIPT_SEQUENCE_INIT(seq_NDL_Elev_StabF) m_defaultCategory.Set(_sqcat_jump); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NDL_Elevator_StabF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_Elev_StabF) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabF, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabF, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Elev_Idle, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabF, char_script_Needler, TFrameRangeCondition condition(0, 42, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabF, char_script_Needler, TFrameRangeCondition condition(43, 43, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 0.5f, 0.5f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightBlade, 0.5f, 0.5f);) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabF, char_script_Needler, TFrameRangeCondition condition(44, 86, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabF, char_script_Needler, TFrameRangeCondition condition(87, 87, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightFoot);) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabF, char_script_Needler, TFrameRangeCondition condition(88, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_Elev_StabF, char_script_Needler) SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Elev_StabF) // FUNCTION: SHH 0x10a02510 // FUNCTION: SHH 0x10a02560 // FUNCTION: SHH 0x10a025b0 // FUNCTION: SHH 0x10a02790 // FUNCTION: SHH 0x10a027b0 // FUNCTION: SHH 0x10a027e0 // FUNCTION: SHH 0x10a02800 // FUNCTION: SHH 0x10a02890 // FUNCTION: SHH 0x10a028b0 // FUNCTION: SHH 0x10a02920 // FUNCTION: SHH 0x10a02940







// The Needler flinches from a hit while it clings to the elevator, then goes on waiting there. The clip's own
// movement is switched off while it plays, so that the clip does not move the Needler.
short sq_idx_NDL_R1_Elevator;
SCRIPT_SEQUENCE(seq_NDL_R1_Elevator, char_script_Needler, "NDL_R1_Elevator", sq_idx_NDL_R1_Elevator) // FUNCTION: SHH 0x10a02970

SCRIPT_SEQUENCE_INIT(seq_NDL_R1_Elevator) // FUNCTION: SHH 0x10a029c0
	m_defaultCategory.Set(_sqcat_jump);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Elevator_R1";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_R1_Elevator) // FUNCTION: SHH 0x10a02a10
	SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_Elevator, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a02ad0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_Elevator, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10a02af0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_Elevator, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Elev_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a02b20


	SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_Elevator, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a02b50
SCRIPT_SEQUENCE_TICK(seq_NDL_R1_Elevator, char_script_Needler) // FUNCTION: SHH 0x10a02b70

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R1_Elevator)

// The Needler tries to break through the wall of the elevator, with a shake of the screen at ticks 31 and 82.
// Both leg blades can hit from tick 82 to 86.
short sq_idx_NDL_Elev_Breakthrough_Attempt;
SCRIPT_SEQUENCE(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, "NDL_Elev_Breakthrough_Attempt", sq_idx_NDL_Elev_Breakthrough_Attempt) // FUNCTION: SHH 0x10a02ba0

SCRIPT_SEQUENCE_INIT(seq_NDL_Elev_Breakthrough_Attempt) // FUNCTION: SHH 0x10a02bf0
	m_defaultCategory.Set(_sqcat_jump);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ndl_elevator_wall_break_through";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Elev_Breakthrough_Attempt) // FUNCTION: SHH 0x10a02c40

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a02ed0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Elev_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a02ef0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TFrameRangeCondition condition(0, 30, -1), ) // FUNCTION: SHH 0x10a02f20
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TFrameRangeCondition condition(31, 31, 0), c.FX_ScreenShake(0, 0.2f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x10a02f40

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TFrameRangeCondition condition(32, 81, -1), ) // FUNCTION: SHH 0x10a02f90
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TFrameRangeCondition condition(82, 82, 0), c.FX_ScreenShake(0, 0.4f, 6.0f, 25.0f, 0.2f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftFoot, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftBlade, 1.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightBlade, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a02fb0



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TFrameRangeCondition condition(83, 85, -1), ) // FUNCTION: SHH 0x10a030c0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TFrameRangeCondition condition(86, 86, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftFoot); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightFoot);) // FUNCTION: SHH 0x10a030e0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TFrameRangeCondition condition(87, -1, -1), ) // FUNCTION: SHH 0x10a03190
SCRIPT_SEQUENCE_TICK(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler) // FUNCTION: SHH 0x10a031b0

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Elev_Breakthrough_Attempt)
