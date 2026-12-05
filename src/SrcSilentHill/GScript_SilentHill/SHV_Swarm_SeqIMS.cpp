// SHV_Swarm_SeqIMS.cpp
// flags: /D GCORE_IMPORT
#include "SHV_SwarmCharacter.h"
#include "AutoGenCharSeq.h"
#include "IWoundManager.h"
#include "../../Slayer/Standard/StdDynArray.hpp"






short sq_idx_Swarm_IMS_JumpSixFeet;
SCRIPT_SEQUENCE(seq_Swarm_IMS_JumpSixFeet, char_script_Swarm, "Swarm_IMS_JumpSixFeet", sq_idx_Swarm_IMS_JumpSixFeet) // FUNCTION: SHH 0x109d2d00
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_JumpSixFeet) // FUNCTION: SHH 0x109d2d50
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_6ftGap_Jump";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_JumpSixFeet) // FUNCTION: SHH 0x109d2d80
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_JumpSixFeet, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d2e40
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_JumpSixFeet, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d2e60

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_JumpSixFeet, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d2e80
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_JumpSixFeet, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d2eb0
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_JumpSixFeet, char_script_Swarm) // FUNCTION: SHH 0x109d2ed0
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_JumpSixFeet)



short sq_idx_Swarm_IMS_3ftLedge_Vault;
SCRIPT_SEQUENCE(seq_Swarm_IMS_3ftLedge_Vault, char_script_Swarm, "Swarm_IMS_3ftLedge_Vault", sq_idx_Swarm_IMS_3ftLedge_Vault) // FUNCTION: SHH 0x109d2f00
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_3ftLedge_Vault) // FUNCTION: SHH 0x109d2f50
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_3ftLedge_Vault";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_3ftLedge_Vault) // FUNCTION: SHH 0x109d2f80
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_3ftLedge_Vault, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d3040
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_3ftLedge_Vault, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d3060

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_3ftLedge_Vault, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d3080
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_3ftLedge_Vault, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d30b0
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_3ftLedge_Vault, char_script_Swarm) // FUNCTION: SHH 0x109d30d0
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_3ftLedge_Vault)



short sq_idx_Swarm_IMS_8fWall_JumpDown;
SCRIPT_SEQUENCE(seq_Swarm_IMS_8fWall_JumpDown, char_script_Swarm, "Swarm_IMS_8fWall_JumpDown", sq_idx_Swarm_IMS_8fWall_JumpDown) // FUNCTION: SHH 0x109d3100
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_8fWall_JumpDown) // FUNCTION: SHH 0x109d3150
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_8fWall_Down";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_8fWall_JumpDown) // FUNCTION: SHH 0x109d3180
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpDown, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d3240
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d3260

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d3280
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpDown, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d32b0
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_8fWall_JumpDown, char_script_Swarm) // FUNCTION: SHH 0x109d32d0
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_8fWall_JumpDown)



short sq_idx_Swarm_IMS_8fWall_CrawlDown;
SCRIPT_SEQUENCE(seq_Swarm_IMS_8fWall_CrawlDown, char_script_Swarm, "Swarm_IMS_8fWall_CrawlDown", sq_idx_Swarm_IMS_8fWall_CrawlDown) // FUNCTION: SHH 0x109d3300
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_8fWall_CrawlDown) // FUNCTION: SHH 0x109d3350
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_8fWall_DownV2";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_8fWall_CrawlDown) // FUNCTION: SHH 0x109d3380
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_CrawlDown, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d3460
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_CrawlDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x109d3480

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_CrawlDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Phys_RestoreCollisions();
		c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d34a0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_CrawlDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d34d0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_CrawlDown, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d3500
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_8fWall_CrawlDown, char_script_Swarm) // FUNCTION: SHH 0x109d3520
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_8fWall_CrawlDown)



short sq_idx_Swarm_IMS_8fWall_FlyDown;
SCRIPT_SEQUENCE(seq_Swarm_IMS_8fWall_FlyDown, char_script_Swarm, "Swarm_IMS_8fWall_FlyDown", sq_idx_Swarm_IMS_8fWall_FlyDown) // FUNCTION: SHH 0x109d3550
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_8fWall_FlyDown) // FUNCTION: SHH 0x109d35a0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_8fWall_FlyDown";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_8fWall_FlyDown) // FUNCTION: SHH 0x109d35d0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_FlyDown, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d3690
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_FlyDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d36b0

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_FlyDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d36d0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_FlyDown, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d3700
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_8fWall_FlyDown, char_script_Swarm) // FUNCTION: SHH 0x109d3720
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_8fWall_FlyDown)



short sq_idx_Swarm_IMS_8fWall_JumpUp;
SCRIPT_SEQUENCE(seq_Swarm_IMS_8fWall_JumpUp, char_script_Swarm, "Swarm_IMS_8fWall_JumpUp", sq_idx_Swarm_IMS_8fWall_JumpUp) // FUNCTION: SHH 0x109d3750
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_8fWall_JumpUp) // FUNCTION: SHH 0x109d37a0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_8fWall_Up";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_8fWall_JumpUp) // FUNCTION: SHH 0x109d37d0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpUp, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d38b0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpUp, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x109d38d0

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpUp, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f); c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d38f0


	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpUp, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d3920
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpUp, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d3950
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_8fWall_JumpUp, char_script_Swarm) // FUNCTION: SHH 0x109d3970
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_8fWall_JumpUp)



short sq_idx_Swarm_IMS_8fWall_FlyUp;
SCRIPT_SEQUENCE(seq_Swarm_IMS_8fWall_FlyUp, char_script_Swarm, "Swarm_IMS_8fWall_FlyUp", sq_idx_Swarm_IMS_8fWall_FlyUp) // FUNCTION: SHH 0x109d39a0
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_8fWall_FlyUp) // FUNCTION: SHH 0x109d39f0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_8fWall_FlyUp";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_8fWall_FlyUp) // FUNCTION: SHH 0x109d3a20
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_FlyUp, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d3ae0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_FlyUp, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d3b00

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_FlyUp, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d3b20
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_FlyUp, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d3b50
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_8fWall_FlyUp, char_script_Swarm) // FUNCTION: SHH 0x109d3b70
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_8fWall_FlyUp)



short sq_idx_Swarm_IMS_12fWall_JumpDown;
SCRIPT_SEQUENCE(seq_Swarm_IMS_12fWall_JumpDown, char_script_Swarm, "Swarm_IMS_12fWall_JumpDown", sq_idx_Swarm_IMS_12fWall_JumpDown) // FUNCTION: SHH 0x109d3ba0
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_12fWall_JumpDown) // FUNCTION: SHH 0x109d3bf0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_12fWall_Down";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_12fWall_JumpDown) // FUNCTION: SHH 0x109d3c20
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_JumpDown, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d3ce0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_JumpDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d3d00

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_JumpDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d3d20
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_JumpDown, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d3d50
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_12fWall_JumpDown, char_script_Swarm) // FUNCTION: SHH 0x109d3d70
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_12fWall_JumpDown)



short sq_idx_Swarm_IMS_12fWall_CrawlDown;
SCRIPT_SEQUENCE(seq_Swarm_IMS_12fWall_CrawlDown, char_script_Swarm, "Swarm_IMS_12fWall_CrawlDown", sq_idx_Swarm_IMS_12fWall_CrawlDown) // FUNCTION: SHH 0x109d3da0
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_12fWall_CrawlDown) // FUNCTION: SHH 0x109d3df0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_12fWall_DownV2";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_12fWall_CrawlDown) // FUNCTION: SHH 0x109d3e20
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_CrawlDown, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d3f00
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_CrawlDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x109d3f20

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_CrawlDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Phys_RestoreCollisions();
		c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d3f40
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_CrawlDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d3f70
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_CrawlDown, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d3fa0
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_12fWall_CrawlDown, char_script_Swarm) // FUNCTION: SHH 0x109d3fc0
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_12fWall_CrawlDown)



short sq_idx_Swarm_IMS_12fWall_FlyDown;
SCRIPT_SEQUENCE(seq_Swarm_IMS_12fWall_FlyDown, char_script_Swarm, "Swarm_IMS_12fWall_FlyDown", sq_idx_Swarm_IMS_12fWall_FlyDown) // FUNCTION: SHH 0x109d3ff0
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_12fWall_FlyDown) // FUNCTION: SHH 0x109d4040
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_12fWall_FlyDown";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_12fWall_FlyDown) // FUNCTION: SHH 0x109d4070
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_FlyDown, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d4130
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_FlyDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d4150

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_FlyDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d4170
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_FlyDown, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d41a0
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_12fWall_FlyDown, char_script_Swarm) // FUNCTION: SHH 0x109d41c0
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_12fWall_FlyDown)



short sq_idx_Swarm_IMS_5fWall_Emerge;
SCRIPT_SEQUENCE(seq_Swarm_IMS_5fWall_Emerge, char_script_Swarm, "Swarm_IMS_5fWall_Emerge", sq_idx_Swarm_IMS_5fWall_Emerge) // FUNCTION: SHH 0x109d41f0
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_5fWall_Emerge) // FUNCTION: SHH 0x109d4240
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_Emerge_WallHole";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_5fWall_Emerge) // FUNCTION: SHH 0x109d4270
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_5fWall_Emerge, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d4350
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_5fWall_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x109d4370

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_5fWall_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Phys_RestoreCollisions();
		c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d4390
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_5fWall_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d43c0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_5fWall_Emerge, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d43f0
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_5fWall_Emerge, char_script_Swarm) // FUNCTION: SHH 0x109d4410
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_5fWall_Emerge)



short sq_idx_Swarm_IMS_Ceiling_Emerge;
SCRIPT_SEQUENCE(seq_Swarm_IMS_Ceiling_Emerge, char_script_Swarm, "Swarm_IMS_Ceiling_Emerge", sq_idx_Swarm_IMS_Ceiling_Emerge) // FUNCTION: SHH 0x109d4440
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_Ceiling_Emerge) // FUNCTION: SHH 0x109d4490
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_inair);
	m_animName = "Swm_IMS_Emerge_CeilingHole";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_Ceiling_Emerge) // FUNCTION: SHH 0x109d44d0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_Ceiling_Emerge, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d45b0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_Ceiling_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x109d45d0

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_Ceiling_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Phys_RestoreCollisions();
		c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d45f0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_Ceiling_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d4620
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_Ceiling_Emerge, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d4650
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_Ceiling_Emerge, char_script_Swarm) // FUNCTION: SHH 0x109d4670
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_Ceiling_Emerge)



short sq_idx_Swarm_IMS_2fFloorLip_Emerge;
SCRIPT_SEQUENCE(seq_Swarm_IMS_2fFloorLip_Emerge, char_script_Swarm, "Swarm_IMS_2fFloorLip_Emerge", sq_idx_Swarm_IMS_2fFloorLip_Emerge) // FUNCTION: SHH 0x109d46a0
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_2fFloorLip_Emerge) // FUNCTION: SHH 0x109d46f0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_Emerge_FloorHole2ftLip";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_2fFloorLip_Emerge) // FUNCTION: SHH 0x109d4720
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_2fFloorLip_Emerge, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d4800
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_2fFloorLip_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x109d4820

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_2fFloorLip_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Phys_RestoreCollisions();
		c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d4840
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_2fFloorLip_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d4870
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_2fFloorLip_Emerge, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d48a0
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_2fFloorLip_Emerge, char_script_Swarm) // FUNCTION: SHH 0x109d48c0
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_2fFloorLip_Emerge)



short sq_idx_Swarm_IMS_16in8in_Gap_Squeeze;
SCRIPT_SEQUENCE(seq_Swarm_IMS_16in8in_Gap_Squeeze, char_script_Swarm, "Swarm_IMS_16in8in_Gap_Squeeze", sq_idx_Swarm_IMS_16in8in_Gap_Squeeze) // FUNCTION: SHH 0x109d48f0
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_16in8in_Gap_Squeeze) // FUNCTION: SHH 0x109d4940
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_16inWallGap_V1";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_16in8in_Gap_Squeeze) // FUNCTION: SHH 0x109d4970
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_16in8in_Gap_Squeeze, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d4a30
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_16in8in_Gap_Squeeze, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d4a50

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_16in8in_Gap_Squeeze, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d4a70
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_16in8in_Gap_Squeeze, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d4aa0
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_16in8in_Gap_Squeeze, char_script_Swarm) // FUNCTION: SHH 0x109d4ac0
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_16in8in_Gap_Squeeze)


short sq_idx_Swarm_Incubator_Idle;
SCRIPT_SEQUENCE(seq_Swarm_Incubator_Idle, char_script_Swarm, "Swarm_Incubator_Idle", sq_idx_Swarm_Incubator_Idle) // FUNCTION: SHH 0x109d4af0

SCRIPT_SEQUENCE_INIT(seq_Swarm_Incubator_Idle) // FUNCTION: SHH 0x109d4b40
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_swm_incubator_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Incubator_Idle) // FUNCTION: SHH 0x109d4b80
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Incubator_Idle, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d4c00
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Incubator_Idle, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d4c20
SCRIPT_SEQUENCE_TICK(seq_Swarm_Incubator_Idle, char_script_Swarm) // FUNCTION: SHH 0x109d4c40

SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Incubator_Idle)



short sq_idx_Swarm_Incubator_Leap;
SCRIPT_SEQUENCE(seq_Swarm_Incubator_Leap, char_script_Swarm, "Swarm_Incubator_Leap", sq_idx_Swarm_Incubator_Leap) // FUNCTION: SHH 0x109d4c70

SCRIPT_SEQUENCE_INIT(seq_Swarm_Incubator_Leap) // FUNCTION: SHH 0x109d4cc0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_swm_incubator_leap";

SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Incubator_Leap) // FUNCTION: SHH 0x109d4cf0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Incubator_Leap, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d4db0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Incubator_Leap, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bIsFlyer = true;) // FUNCTION: SHH 0x109d4dd0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Incubator_Leap, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_Hover, 0, 10, false);) // FUNCTION: SHH 0x109d4df0



	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Incubator_Leap, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d4e20
SCRIPT_SEQUENCE_TICK(seq_Swarm_Incubator_Leap, char_script_Swarm) // FUNCTION: SHH 0x109d4e40

SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Incubator_Leap)








short sq_idx_Swarm_Stunned_OnBack;
SCRIPT_SEQUENCE(seq_Swarm_Stunned_OnBack, char_script_Swarm, "Swarm_Stunned_OnBack", sq_idx_Swarm_Stunned_OnBack) // FUNCTION: SHH 0x109d4e70
SCRIPT_SEQUENCE_INIT(seq_Swarm_Stunned_OnBack) // FUNCTION: SHH 0x109d4ec0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Stunned_OnBack";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Stunned_OnBack) // FUNCTION: SHH 0x109d4f00
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnBack, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d4fc0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnBack, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Stun_GetCurrent() < 0.0f) { c.Blend(sq_idx_Swarm_Stunned_OnBack_Death, 0, 10, false); } else { c.Phys_AddVeloc(0.0f, 0.0f, 25.0f); c.Rotate_FaceTarget(c.stalkTarget, 100.0f, 0, 0.0f); }) // FUNCTION: SHH 0x109d4fe0











	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnBack, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_OnBack_Getup, 0, 4, false);) // FUNCTION: SHH 0x109d5060
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnBack, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d5090
SCRIPT_SEQUENCE_TICK(seq_Swarm_Stunned_OnBack, char_script_Swarm) // FUNCTION: SHH 0x109d50b0

SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Stunned_OnBack)
short sq_idx_Swarm_Stunned_OnBack_Death;
SCRIPT_SEQUENCE(seq_Swarm_Stunned_OnBack_Death, char_script_Swarm, "Swarm_Stunned_OnBack_Death", sq_idx_Swarm_Stunned_OnBack_Death) // FUNCTION: SHH 0x109d50e0
SCRIPT_SEQUENCE_INIT(seq_Swarm_Stunned_OnBack_Death) // FUNCTION: SHH 0x109d5130
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_animName = "Swm_Stunned_OnBack";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Stunned_OnBack_Death) // FUNCTION: SHH 0x109d5160
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnBack_Death, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d5220
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnBack_Death, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Rotate_FaceTarget(c.stalkTarget, 100.0f, 0, 0.0f);) // FUNCTION: SHH 0x109d5240


	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnBack_Death, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 13) { c.SetFriction(200.0f); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SWM_Pistol"), TIDStringLiteral("bind_tail")); c.SwitchState(13, false); }) // FUNCTION: SHH 0x109d5280






	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnBack_Death, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d5410
SCRIPT_SEQUENCE_TICK(seq_Swarm_Stunned_OnBack_Death, char_script_Swarm) // FUNCTION: SHH 0x109d5430
	if (!c.IsOnGround())
	{
		c.Phys_AddVeloc(0.0f, 0.0f, 25.0f);
	}
	else if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 13)
	{
		c.SetFriction(200.0f);
		GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SWM_Pistol"), TIDStringLiteral("bind_tail"));
		c.SwitchState(13, false);
	}
	float animSpeed = c.Anim_GetSpeed(0) - 0.00625f;
	if (animSpeed < 0.0f)
		animSpeed = 0.0f;
	c.Anim_SetSpeed(animSpeed, 0);



SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Stunned_OnBack_Death)



short sq_idx_Swarm_OnBack_Getup;
SCRIPT_SEQUENCE(seq_Swarm_OnBack_Getup, char_script_Swarm, "Swarm_OnBack_Getup", sq_idx_Swarm_OnBack_Getup) // FUNCTION: SHH 0x109d5650
SCRIPT_SEQUENCE_INIT(seq_Swarm_OnBack_Getup) // FUNCTION: SHH 0x109d56a0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Stunned_OnBack_TrnsToIdle";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_OnBack_Getup) // FUNCTION: SHH 0x109d56e0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OnBack_Getup, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d57a0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OnBack_Getup, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d57c0

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OnBack_Getup, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tAttackDelay = 1.0f;) // FUNCTION: SHH 0x109d57f0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OnBack_Getup, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d5820
SCRIPT_SEQUENCE_TICK(seq_Swarm_OnBack_Getup, char_script_Swarm) // FUNCTION: SHH 0x109d5840
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_OnBack_Getup)



short sq_idx_Swarm_Stunned_OnFront;
SCRIPT_SEQUENCE(seq_Swarm_Stunned_OnFront, char_script_Swarm, "Swarm_Stunned_OnFront", sq_idx_Swarm_Stunned_OnFront) // FUNCTION: SHH 0x109d5870
SCRIPT_SEQUENCE_INIT(seq_Swarm_Stunned_OnFront) // FUNCTION: SHH 0x109d58c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_animName = "Swm_Stunned_OnFront";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Stunned_OnFront) // FUNCTION: SHH 0x109d58f0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnFront, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d5990
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnFront, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_OnFront_Getup, 0, 4, false);) // FUNCTION: SHH 0x109d59b0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnFront, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d59e0
SCRIPT_SEQUENCE_TICK(seq_Swarm_Stunned_OnFront, char_script_Swarm) // FUNCTION: SHH 0x109d5a00
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Stunned_OnFront)



short sq_idx_Swarm_OnFront_Getup;
SCRIPT_SEQUENCE(seq_Swarm_OnFront_Getup, char_script_Swarm, "Swarm_OnFront_Getup", sq_idx_Swarm_OnFront_Getup) // FUNCTION: SHH 0x109d5a30
SCRIPT_SEQUENCE_INIT(seq_Swarm_OnFront_Getup) // FUNCTION: SHH 0x109d5a80
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_animName = "Swm_Stunned_OnFront_TrnsToIdle";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_OnFront_Getup) // FUNCTION: SHH 0x109d5ab0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OnFront_Getup, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d5b50
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OnFront_Getup, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d5b70
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OnFront_Getup, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d5ba0
SCRIPT_SEQUENCE_TICK(seq_Swarm_OnFront_Getup, char_script_Swarm) // FUNCTION: SHH 0x109d5bc0
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_OnFront_Getup)
