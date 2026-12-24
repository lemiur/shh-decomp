// SHV_Needler_SeqNav.cpp
#include "SHV_NeedlerCharacter.h"
#include "AutoGenCharSeq.h"
#include "AIBrain.h"
// Declared ahead of its definition in retail: its .bss order shows it (the Xbox 360 build agrees). The form is inferred.
namespace seq_Needler_Ceil_Loop_namespace { struct seq_Needler_Ceil_Loop; }









// Idle loop on the floor. Entering it stops the Needler from switching its body between floor and ceiling.
short sq_idx_Needler_Idle;
SCRIPT_SEQUENCE(seq_Needler_Idle, char_script_Needler, "Needler_Idle", sq_idx_Needler_Idle) // FUNCTION: SHH 0x10a03990

SCRIPT_SEQUENCE_INIT(seq_Needler_Idle) // FUNCTION: SHH 0x10a039e0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "NDL_Idle";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Needler_Idle) // FUNCTION: SHH 0x10a03a20
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Idle, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a03ac0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Idle, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bAllowCeilingBoundToggle = false;) // FUNCTION: SHH 0x10a03ae0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Idle, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a03b00
SCRIPT_SEQUENCE_TICK(seq_Needler_Idle, char_script_Needler) // FUNCTION: SHH 0x10a03b20

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Idle)



// Stunned pose that plays after a failed grab. The Needler returns to its normal behaviour when the clip ends.
short sq_idx_Needler_Idle_TempStun;
SCRIPT_SEQUENCE(seq_Needler_Idle_TempStun, char_script_Needler, "Needler_Idle_TempStun", sq_idx_Needler_Idle_TempStun) // FUNCTION: SHH 0x10a03b50

SCRIPT_SEQUENCE_INIT(seq_Needler_Idle_TempStun) // FUNCTION: SHH 0x10a03ba0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ndl_stun_state";

SCRIPT_SEQUENCE_EVENTS(seq_Needler_Idle_TempStun) // FUNCTION: SHH 0x10a03bd0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Idle_TempStun, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a03c70
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Idle_TempStun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 15);) // FUNCTION: SHH 0x10a03c90


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Idle_TempStun, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a03cc0
SCRIPT_SEQUENCE_TICK(seq_Needler_Idle_TempStun, char_script_Needler) // FUNCTION: SHH 0x10a03ce0

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Idle_TempStun)

























// Turns on the spot to the left, on the floor. Marks the Needler as turning until the clip is left. The right
// turn below works the same way.
short sq_idx_Needler_TurnL;
SCRIPT_SEQUENCE(seq_Needler_TurnL, char_script_Needler, "Needler_TurnL", sq_idx_Needler_TurnL) SCRIPT_SEQUENCE_INIT(seq_Needler_TurnL) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "NDL_TurnL"; SCRIPT_SEQUENCE_EVENTS(seq_Needler_TurnL) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnL, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bNMareInTurnSeq = true;) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false;) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnL, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Needler_TurnL, char_script_Needler) SCRIPT_SEQUENCE_INSTANCE(seq_Needler_TurnL) short sq_idx_Needler_TurnR; // FUNCTION: SHH 0x10a03d10 // FUNCTION: SHH 0x10a03d60 // FUNCTION: SHH 0x10a03d90 // FUNCTION: SHH 0x10a03e70 // FUNCTION: SHH 0x10a03e90 // FUNCTION: SHH 0x10a03eb0 // FUNCTION: SHH 0x10a03ed0 // FUNCTION: SHH 0x10a03f00 // FUNCTION: SHH 0x10a03f20
SCRIPT_SEQUENCE(seq_Needler_TurnR, char_script_Needler, "Needler_TurnR", sq_idx_Needler_TurnR) SCRIPT_SEQUENCE_INIT(seq_Needler_TurnR) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "NDL_TurnR"; SCRIPT_SEQUENCE_EVENTS(seq_Needler_TurnR) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnR, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bNMareInTurnSeq = true;) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false;) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnR, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Needler_TurnR, char_script_Needler) SCRIPT_SEQUENCE_INSTANCE(seq_Needler_TurnR) // FUNCTION: SHH 0x10a03f50 // FUNCTION: SHH 0x10a03fa0 // FUNCTION: SHH 0x10a03fd0 // FUNCTION: SHH 0x10a040b0 // FUNCTION: SHH 0x10a040d0 // FUNCTION: SHH 0x10a040f0 // FUNCTION: SHH 0x10a04110 // FUNCTION: SHH 0x10a04140 // FUNCTION: SHH 0x10a04160










// Walk loop on the floor. It uses the forward stalking clip.
short sq_idx_Needler_WalkF;
SCRIPT_SEQUENCE(seq_Needler_WalkF, char_script_Needler, "Needler_WalkF", sq_idx_Needler_WalkF) // FUNCTION: SHH 0x10a04190

SCRIPT_SEQUENCE_INIT(seq_Needler_WalkF) // FUNCTION: SHH 0x10a041e0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "NDL_StalkF";


SCRIPT_SEQUENCE_EVENTS(seq_Needler_WalkF) // FUNCTION: SHH 0x10a04220

	SCRIPT_SEQUENCE_EVENT(seq_Needler_WalkF, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a042a0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_WalkF, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a042c0
SCRIPT_SEQUENCE_TICK(seq_Needler_WalkF, char_script_Needler) // FUNCTION: SHH 0x10a042e0

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_WalkF)


// Run loop on the floor.
short sq_idx_Needler_RunF;
SCRIPT_SEQUENCE(seq_Needler_RunF, char_script_Needler, "Needler_RunF", sq_idx_Needler_RunF) // FUNCTION: SHH 0x10a04310

SCRIPT_SEQUENCE_INIT(seq_Needler_RunF) // FUNCTION: SHH 0x10a04360
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "NDL_Run";

SCRIPT_SEQUENCE_EVENTS(seq_Needler_RunF) // FUNCTION: SHH 0x10a043a0

	SCRIPT_SEQUENCE_EVENT(seq_Needler_RunF, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a04420
	SCRIPT_SEQUENCE_EVENT(seq_Needler_RunF, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a04440
SCRIPT_SEQUENCE_TICK(seq_Needler_RunF, char_script_Needler) // FUNCTION: SHH 0x10a04460

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_RunF)








// Stalking loop on the floor. Blends four directional clips and the idle clip by direction of movement.
short sq_idx_Needler_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Needler_Omni_Stalk, char_script_Needler, "Needler_Omni_Stalk", sq_idx_Needler_Omni_Stalk) // FUNCTION: SHH 0x10a04490

SCRIPT_SEQUENCE_INIT(seq_Needler_Omni_Stalk) // FUNCTION: SHH 0x10a044e0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);

	m_animName = "NDL_StalkF, NDL_StalkR, NDL_StalkB, NDL_StalkL, NDL_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Needler_Omni_Stalk) // FUNCTION: SHH 0x10a04520

	SCRIPT_SEQUENCE_EVENT(seq_Needler_Omni_Stalk, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a045a0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Omni_Stalk, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a045c0
SCRIPT_SEQUENCE_TICK(seq_Needler_Omni_Stalk, char_script_Needler) // FUNCTION: SHH 0x10a045e0

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Omni_Stalk)






















































// Climbs a 4-foot wall with all collisions switched off, then lets go of the interactive mesh. The sequences
// below work the same way for other walls, for holes in a wall, floor or ceiling, and for doors, but coming out
// of a hole in the ceiling also reverses gravity, so that the Needler ends up on the ceiling.
short sq_idx_NDL_IMS_4ftWall_Climb;
SCRIPT_SEQUENCE(seq_NDL_IMS_4ftWall_Climb, char_script_Needler, "NDL_IMS_4ftWall_Climb", sq_idx_NDL_IMS_4ftWall_Climb) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_4ftWall_Climb) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "NDL_Ledge_Up4"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_4ftWall_Climb) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Climb, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (false) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_4ftWall_Climb, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_4ftWall_Climb) short sq_idx_NDL_IMS_4ftWall_Descend; // FUNCTION: SHH 0x10a04610 // FUNCTION: SHH 0x10a04660 // FUNCTION: SHH 0x10a046b0 // FUNCTION: SHH 0x10a04830 // FUNCTION: SHH 0x10a04850 // FUNCTION: SHH 0x10a04870 // FUNCTION: SHH 0x10a048a0 // FUNCTION: SHH 0x10a048d0 // FUNCTION: SHH 0x10a048f0 // FUNCTION: SHH 0x10a04940 // FUNCTION: SHH 0x10a04960
SCRIPT_SEQUENCE(seq_NDL_IMS_4ftWall_Descend, char_script_Needler, "NDL_IMS_4ftWall_Descend", sq_idx_NDL_IMS_4ftWall_Descend) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_4ftWall_Descend) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "NDL_Ledge_Down4"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_4ftWall_Descend) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Descend, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Descend, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Descend, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Descend, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Descend, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Descend, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (false) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Descend, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_4ftWall_Descend, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_4ftWall_Descend) short sq_idx_NDL_IMS_8ftWall_Climb; // FUNCTION: SHH 0x10a049b0 // FUNCTION: SHH 0x10a04a00 // FUNCTION: SHH 0x10a04a50 // FUNCTION: SHH 0x10a04bd0 // FUNCTION: SHH 0x10a04bf0 // FUNCTION: SHH 0x10a04c10 // FUNCTION: SHH 0x10a04c40 // FUNCTION: SHH 0x10a04c70 // FUNCTION: SHH 0x10a04c90 // FUNCTION: SHH 0x10a04ce0 // FUNCTION: SHH 0x10a04d00
SCRIPT_SEQUENCE(seq_NDL_IMS_8ftWall_Climb, char_script_Needler, "NDL_IMS_8ftWall_Climb", sq_idx_NDL_IMS_8ftWall_Climb) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_8ftWall_Climb) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "NDL_Ledge_Up8"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_8ftWall_Climb) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_8ftWall_Climb, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_8ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_8ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_8ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_8ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_8ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (false) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_8ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_8ftWall_Climb, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_8ftWall_Climb) short sq_idx_NDL_IMS_12ftWall_Climb; // FUNCTION: SHH 0x10a04d50 // FUNCTION: SHH 0x10a04da0 // FUNCTION: SHH 0x10a04df0 // FUNCTION: SHH 0x10a04f70 // FUNCTION: SHH 0x10a04f90 // FUNCTION: SHH 0x10a04fb0 // FUNCTION: SHH 0x10a04fe0 // FUNCTION: SHH 0x10a05010 // FUNCTION: SHH 0x10a05030 // FUNCTION: SHH 0x10a05080 // FUNCTION: SHH 0x10a050a0
SCRIPT_SEQUENCE(seq_NDL_IMS_12ftWall_Climb, char_script_Needler, "NDL_IMS_12ftWall_Climb", sq_idx_NDL_IMS_12ftWall_Climb) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_12ftWall_Climb) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "NDL_Ledge_Up12"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_12ftWall_Climb) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_12ftWall_Climb, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_12ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_12ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_12ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_12ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_12ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (false) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_12ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_12ftWall_Climb, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_12ftWall_Climb) short sq_idx_NDL_IMS_WallHole_Emerge; // FUNCTION: SHH 0x10a050f0 // FUNCTION: SHH 0x10a05140 // FUNCTION: SHH 0x10a05190 // FUNCTION: SHH 0x10a05310 // FUNCTION: SHH 0x10a05330 // FUNCTION: SHH 0x10a05350 // FUNCTION: SHH 0x10a05380 // FUNCTION: SHH 0x10a053b0 // FUNCTION: SHH 0x10a053d0 // FUNCTION: SHH 0x10a05420 // FUNCTION: SHH 0x10a05440
SCRIPT_SEQUENCE(seq_NDL_IMS_WallHole_Emerge, char_script_Needler, "NDL_IMS_WallHole_Emerge", sq_idx_NDL_IMS_WallHole_Emerge) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_WallHole_Emerge) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "IMS_NDL_HoleEmerge_Wall"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_WallHole_Emerge) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_WallHole_Emerge, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_WallHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_WallHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_WallHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_WallHole_Emerge, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_WallHole_Emerge, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (false) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_WallHole_Emerge, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_WallHole_Emerge, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_WallHole_Emerge) short sq_idx_NDL_IMS_FloorHole_Emerge; // FUNCTION: SHH 0x10a05490 // FUNCTION: SHH 0x10a054e0 // FUNCTION: SHH 0x10a05530 // FUNCTION: SHH 0x10a056b0 // FUNCTION: SHH 0x10a056d0 // FUNCTION: SHH 0x10a056f0 // FUNCTION: SHH 0x10a05720 // FUNCTION: SHH 0x10a05750 // FUNCTION: SHH 0x10a05770 // FUNCTION: SHH 0x10a057c0 // FUNCTION: SHH 0x10a057e0
SCRIPT_SEQUENCE(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler, "NDL_IMS_FloorHole_Emerge", sq_idx_NDL_IMS_FloorHole_Emerge) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_FloorHole_Emerge) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "IMS_NDL_HoleEmerge_Floor"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_FloorHole_Emerge) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (false) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_FloorHole_Emerge) short sq_idx_NDL_IMS_CeilHole_Emerge; // FUNCTION: SHH 0x10a05830 // FUNCTION: SHH 0x10a05880 // FUNCTION: SHH 0x10a058d0 // FUNCTION: SHH 0x10a05a50 // FUNCTION: SHH 0x10a05a70 // FUNCTION: SHH 0x10a05a90 // FUNCTION: SHH 0x10a05ac0 // FUNCTION: SHH 0x10a05af0 // FUNCTION: SHH 0x10a05b10 // FUNCTION: SHH 0x10a05b60 // FUNCTION: SHH 0x10a05b80
SCRIPT_SEQUENCE(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler, "NDL_IMS_CeilHole_Emerge", sq_idx_NDL_IMS_CeilHole_Emerge) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_CeilHole_Emerge) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "IMS_NDL_HoleEmerge_Ceiling"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_CeilHole_Emerge) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (1) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_CeilHole_Emerge) // FUNCTION: SHH 0x10a05bd0 // FUNCTION: SHH 0x10a05c20 // FUNCTION: SHH 0x10a05c70 // FUNCTION: SHH 0x10a05df0 // FUNCTION: SHH 0x10a05e10 // FUNCTION: SHH 0x10a05e30 // FUNCTION: SHH 0x10a05e60 // FUNCTION: SHH 0x10a05e90 // FUNCTION: SHH 0x10a05eb0 // FUNCTION: SHH 0x10a05f00 // FUNCTION: SHH 0x10a05f20
// Crawls out of a tube in the ceiling. Gravity reverses at frame 15, so it ends up on the ceiling.
short sq_idx_NDL_IMS_CeilTube_Emerge;
SCRIPT_SEQUENCE(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler, "NDL_IMS_CeilTube_Emerge", sq_idx_NDL_IMS_CeilTube_Emerge) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_CeilTube_Emerge) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "NDL_Ceiling_Hole_Exit"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_CeilTube_Emerge) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (1) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_CeilTube_Emerge) short sq_idx_NDL_IMS_DoorSqueezeL; // FUNCTION: SHH 0x10a05f70 // FUNCTION: SHH 0x10a05fc0 // FUNCTION: SHH 0x10a06010 // FUNCTION: SHH 0x10a06190 // FUNCTION: SHH 0x10a061b0 // FUNCTION: SHH 0x10a061d0 // FUNCTION: SHH 0x10a06200 // FUNCTION: SHH 0x10a06230 // FUNCTION: SHH 0x10a06250 // FUNCTION: SHH 0x10a062a0 // FUNCTION: SHH 0x10a062c0
SCRIPT_SEQUENCE(seq_NDL_IMS_DoorSqueezeL, char_script_Needler, "NDL_IMS_DoorSqueezeL", sq_idx_NDL_IMS_DoorSqueezeL) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_DoorSqueezeL) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "IMS_NDL_open_l_door"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_DoorSqueezeL) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeL, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeL, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeL, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (false) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeL, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_DoorSqueezeL, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_DoorSqueezeL) short sq_idx_NDL_IMS_DoorSqueezeR; // FUNCTION: SHH 0x10a06310 // FUNCTION: SHH 0x10a06360 // FUNCTION: SHH 0x10a063b0 // FUNCTION: SHH 0x10a06530 // FUNCTION: SHH 0x10a06550 // FUNCTION: SHH 0x10a06570 // FUNCTION: SHH 0x10a065a0 // FUNCTION: SHH 0x10a065d0 // FUNCTION: SHH 0x10a065f0 // FUNCTION: SHH 0x10a06640 // FUNCTION: SHH 0x10a06660
SCRIPT_SEQUENCE(seq_NDL_IMS_DoorSqueezeR, char_script_Needler, "NDL_IMS_DoorSqueezeR", sq_idx_NDL_IMS_DoorSqueezeR) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_DoorSqueezeR) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "IMS_NDL_open_r_door"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_DoorSqueezeR) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeR, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeR, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeR, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (false) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeR, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_DoorSqueezeR, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_DoorSqueezeR) // FUNCTION: SHH 0x10a066b0 // FUNCTION: SHH 0x10a06700 // FUNCTION: SHH 0x10a06750 // FUNCTION: SHH 0x10a068d0 // FUNCTION: SHH 0x10a068f0 // FUNCTION: SHH 0x10a06910 // FUNCTION: SHH 0x10a06940 // FUNCTION: SHH 0x10a06970 // FUNCTION: SHH 0x10a06990 // FUNCTION: SHH 0x10a069e0 // FUNCTION: SHH 0x10a06a00


















































































































// Leaps from the floor to the ceiling. At frame 61 gravity turns upside down and the Needler gets a push
// upwards. At the end Ceil_Loop follows, unless the last measured height (not updated here) is 50 units or
// more. If the body is upside down already, Ceil_Idle follows at once.
short sq_idx_Needler_Ceil_Leap;
SCRIPT_SEQUENCE(seq_Needler_Ceil_Leap, char_script_Needler, "Needler_Ceil_Leap", sq_idx_Needler_Ceil_Leap) // FUNCTION: SHH 0x10a06a50

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_Leap) // FUNCTION: SHH 0x10a06aa0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NDL_CeilingLeap_High";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_Leap) // FUNCTION: SHH 0x10a06ae0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Leap, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a06c60
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Leap, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; c.Run_Anim_Speed_Max = 1.0f;) // FUNCTION: SHH 0x10a06c80



	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Leap, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Run_Anim_Speed_Max = 0.7f; if (!c.IsNextSequence(sq_idx_Needler_Ceil_Loop)) { if (!c.bCylinderIsInverted) { c.EnableNormalGravity(true); c.bInvertedGravityDebug = false; } c.bAllowCeilingBoundToggle = false; }) // FUNCTION: SHH 0x10a06cc0












	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Leap, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.rNDLDistanceToGround < 50.0f) { c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle); c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); c.Blend(sq_idx_Needler_Ceil_Loop, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10a06d30






	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Leap, char_script_Needler, TFrameRangeCondition condition(0, 60, -1), ) // FUNCTION: SHH 0x10a06db0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Leap, char_script_Needler, TFrameRangeCondition condition(61, 61, 0),
		c.EnableInvertedGravity(false);
		c.bInvertedGravityDebug = true;
		c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle);
		c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); c.Phys_AddVeloc(0.0f, 150.0f, 0.0f);) // FUNCTION: SHH 0x10a06dd0


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Leap, char_script_Needler, TFrameRangeCondition condition(62, -1, -1), ) // FUNCTION: SHH 0x10a06e40
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_Leap, char_script_Needler) // FUNCTION: SHH 0x10a06e60
	c.tTicksSpentInSeq++; if (!c.bCylinderIsInverted) { c.bAllowCeilingBoundToggle = true; if (c.Player_Controlled() && c.giCommand_On(34, 0) <= 0) { c.Blend(sq_idx_Needler_Idle, 0, 10, false); } } else { if (c.bCylinderIsInverted) { c.bAllowCeilingBoundToggle = false; c.Blend(sq_idx_Needler_Ceil_Idle, 0, 10, false); } }













SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_Leap)

// Flies up to the ceiling after the leap, with gravity upside down. Once the body has flipped over it goes on
// to Ceil_Land. A player who lets go of the button sends the Needler back to its floor idle.
short sq_idx_Needler_Ceil_Loop;
SCRIPT_SEQUENCE(seq_Needler_Ceil_Loop, char_script_Needler, "Needler_Ceil_Loop", sq_idx_Needler_Ceil_Loop) // FUNCTION: SHH 0x10a06f20

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_Loop) // FUNCTION: SHH 0x10a06f70
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_CeilingLeap_Loop";

SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_Loop) // FUNCTION: SHH 0x10a06fb0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Loop, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a07090
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SetStickToGround(false); c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; c.bAllowCeilingBoundToggle = false; c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a070b0









	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AddBoundToWorld(c.m_leftBladeBoundHandle); c.AddBoundToWorld(c.m_rightBladeBoundHandle); c.SetStickToGround(true);) // FUNCTION: SHH 0x10a07110



	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a07160



	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Loop, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a07190
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_Loop, char_script_Needler) // FUNCTION: SHH 0x10a071b0
	c.tTicksSpentInSeq++; c.rNDLDistanceToGround = c.DistToGroundOffset(0.0f, 0.0f, -10.0f, 400.0f, false, 0); if (!c.bCylinderIsInverted) { c.bAllowCeilingBoundToggle = true; if (c.Player_Controlled() && c.giCommand_On(34, 0) <= 0) { c.Blend(sq_idx_Needler_Idle, 0, 10, false); } } else { if (c.bCylinderIsInverted) { c.bAllowCeilingBoundToggle = false; c.Blend(sq_idx_Needler_Ceil_Land, 0, 0, false); } }















SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_Loop)

// Lands on the ceiling: snaps to a ceiling up to 400 units above, with an impact effect at the right blade.
// Also sets the AI's aggression to level 1 and its confidence to 100, and requests a taunt.
short sq_idx_Needler_Ceil_Land;
SCRIPT_SEQUENCE(seq_Needler_Ceil_Land, char_script_Needler, "Needler_Ceil_Land", sq_idx_Needler_Ceil_Land) // FUNCTION: SHH 0x10a072a0

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_Land) // FUNCTION: SHH 0x10a072f0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NDL_CeilingImpact_High";


SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_Land) // FUNCTION: SHH 0x10a07330
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Land, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a07410
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Land, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SetStickToGround(false); c.tTicksSpentInSeq = 0; c.FX_SpawnTransient(c.fxNDLSurfaceImpact, TIDStringLiteral("IDS_FX_NEEDLER_IMPACT_CEILING")); c.FX_AttachBone(c.fxNDLSurfaceImpact, TIDStringLiteral("bind_rightBlade_end"), false, 0); c.FX_SendEvent(c.fxNDLSurfaceImpact, PEM_TRIGGER); c.Needler_SnapToCeiling(400.0f); c.AI_GetBrain().Set_AggressionLevel((EAIAggressionLevel)1); c.AI_GetBrain().Set_Confidence(100.0f); c.bReadyForCeilingTaunt = true;) // FUNCTION: SHH 0x10a07430









	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Land, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SetStickToGround(true);) // FUNCTION: SHH 0x10a075f0


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Land, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a07610



	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Land, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a07640
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_Land, char_script_Needler) // FUNCTION: SHH 0x10a07660
	c.tTicksSpentInSeq++;


SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_Land)



// Idle loop while hanging from the ceiling.
short sq_idx_Needler_Ceil_Idle;
SCRIPT_SEQUENCE(seq_Needler_Ceil_Idle, char_script_Needler, "Needler_Ceil_Idle", sq_idx_Needler_Ceil_Idle) // FUNCTION: SHH 0x10a076a0

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_Idle) // FUNCTION: SHH 0x10a076f0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_animName = "NDL_Ceil_Idle";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_Idle) // FUNCTION: SHH 0x10a07740


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Idle, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a077c0

	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Idle, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a077e0
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_Idle, char_script_Needler) // FUNCTION: SHH 0x10a07800

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_Idle)


// Taunts from the ceiling. Leaving the clip clears the request for a taunt that Ceil_Land made.
short sq_idx_Needler_Ceil_Taunt;
SCRIPT_SEQUENCE(seq_Needler_Ceil_Taunt, char_script_Needler, "Needler_Ceil_Taunt", sq_idx_Needler_Ceil_Taunt) // FUNCTION: SHH 0x10a07830

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_Taunt) // FUNCTION: SHH 0x10a07880
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NDL_ceil_fidget_v1";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_Taunt) // FUNCTION: SHH 0x10a078d0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Taunt, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a07990
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Taunt, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bReadyForCeilingTaunt = false;) // FUNCTION: SHH 0x10a079b0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Taunt, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a079d0


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Taunt, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a07a00
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_Taunt, char_script_Needler) // FUNCTION: SHH 0x10a07a20

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_Taunt)

// Turns left on the ceiling. The clip loops without moving the Needler, which is marked as turning for as long
// as the clip plays.
short sq_idx_Needler_Ceil_TurnL;
SCRIPT_SEQUENCE(seq_Needler_Ceil_TurnL, char_script_Needler, "Needler_Ceil_TurnL", sq_idx_Needler_Ceil_TurnL) // FUNCTION: SHH 0x10a07a50

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_TurnL) // FUNCTION: SHH 0x10a07aa0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "NDL_Ceil_TurnL";


SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_TurnL) // FUNCTION: SHH 0x10a07af0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnL, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a07bb0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bNMareInTurnSeq = true; c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10a07bd0


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false; c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a07c00


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnL, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a07c30
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_TurnL, char_script_Needler) // FUNCTION: SHH 0x10a07c50

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_TurnL)


// Turns right on the ceiling, the mirror image of Ceil_TurnL.
short sq_idx_Needler_Ceil_TurnR;
SCRIPT_SEQUENCE(seq_Needler_Ceil_TurnR, char_script_Needler, "Needler_Ceil_TurnR", sq_idx_Needler_Ceil_TurnR) // FUNCTION: SHH 0x10a07c80

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_TurnR) // FUNCTION: SHH 0x10a07cd0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "NDL_Ceil_TurnR";


SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_TurnR) // FUNCTION: SHH 0x10a07d20
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnR, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a07de0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bNMareInTurnSeq = true; c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10a07e00


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false; c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a07e30


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnR, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a07e60
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_TurnR, char_script_Needler) // FUNCTION: SHH 0x10a07e80

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_TurnR)


// Walk loop on the ceiling. It uses the forward stalking clip.
short sq_idx_Needler_Ceil_WalkF;
SCRIPT_SEQUENCE(seq_Needler_Ceil_WalkF, char_script_Needler, "Needler_Ceil_WalkF", sq_idx_Needler_Ceil_WalkF) // FUNCTION: SHH 0x10a07eb0

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_WalkF) // FUNCTION: SHH 0x10a07f00
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "NDL_Ceil_StalkF";



SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_WalkF) // FUNCTION: SHH 0x10a07f50

	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_WalkF, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a07fd0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_WalkF, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a07ff0
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_WalkF, char_script_Needler) // FUNCTION: SHH 0x10a08010

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_WalkF)



// Run loop on the ceiling.
short sq_idx_Needler_Ceil_RunF;
SCRIPT_SEQUENCE(seq_Needler_Ceil_RunF, char_script_Needler, "Needler_Ceil_RunF", sq_idx_Needler_Ceil_RunF) // FUNCTION: SHH 0x10a08040

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_RunF) // FUNCTION: SHH 0x10a08090
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "NDL_Ceil_Run";


SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_RunF) // FUNCTION: SHH 0x10a080e0

	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_RunF, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a08160
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_RunF, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a08180
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_RunF, char_script_Needler) // FUNCTION: SHH 0x10a081a0

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_RunF)



// Stalking loop on the ceiling. Blends four directional clips and the ceiling idle by direction of movement.
short sq_idx_Needler_Ceil_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Needler_Ceil_Omni_Stalk, char_script_Needler, "Needler_Ceil_Omni_Stalk", sq_idx_Needler_Ceil_Omni_Stalk) // FUNCTION: SHH 0x10a081d0

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_Omni_Stalk) // FUNCTION: SHH 0x10a08220
	m_defaultCategory.Set(_sqcat_stalk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_animName = "NDL_Ceil_StalkF, NDL_Ceil_StalkR, NDL_Ceil_StalkB, NDL_Ceil_StalkL, NDL_Ceil_Idle";
	m_style = 7;


SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_Omni_Stalk) // FUNCTION: SHH 0x10a08270

	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Omni_Stalk, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a082f0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Omni_Stalk, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a08310
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_Omni_Stalk, char_script_Needler) // FUNCTION: SHH 0x10a08330

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_Omni_Stalk)
