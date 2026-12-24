// SHV_Lillian_SeqDialogue.cpp
#include "SHV_LillianCharacter.h"
#include "AutoGenCharSeq.h"



// Lillian sits still in her rocking chair, in a loop: the pose between her gestures. The chair, an interactive
// mesh, plays its own clip in step with her from frame 1.
short sq_idx_LIL_RockingChair_Idle;
SCRIPT_SEQUENCE(seq_LIL_RockingChair_Idle, char_script_Lillian, "LIL_RockingChair_Idle", sq_idx_LIL_RockingChair_Idle) // FUNCTION: SHH 0x10933400

SCRIPT_SEQUENCE_INIT(seq_LIL_RockingChair_Idle) // FUNCTION: SHH 0x10933450
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("levelM03"));
	m_ScriptBinds.Add(TString("levelM11"));
	m_animName = "lil_dialog_rockch_idle";


SCRIPT_SEQUENCE_EVENTS(seq_LIL_RockingChair_Idle) // FUNCTION: SHH 0x10933520

	SCRIPT_SEQUENCE_EVENT(seq_LIL_RockingChair_Idle, char_script_Lillian, TDummyCondition condition, ) // FUNCTION: SHH 0x10933640
	SCRIPT_SEQUENCE_EVENT(seq_LIL_RockingChair_Idle, char_script_Lillian, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10933660
	SCRIPT_SEQUENCE_EVENT(seq_LIL_RockingChair_Idle, char_script_Lillian, TFrameRangeCondition condition(1, 1, 0),
		c.IMS_MeshAnimation("rch_dialog_rockch_idle", false, 0, -1, -1, 1.0f, 0.0f, true, false);) // FUNCTION: SHH 0x10933680
	SCRIPT_SEQUENCE_EVENT(seq_LIL_RockingChair_Idle, char_script_Lillian, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x109336c0
SCRIPT_SEQUENCE_TICK(seq_LIL_RockingChair_Idle, char_script_Lillian) // FUNCTION: SHH 0x109336e0

SCRIPT_SEQUENCE_INSTANCE(seq_LIL_RockingChair_Idle)



// Lillian rocks back and forth in her chair, in a loop. The chair moves along from frame 1.
short sq_idx_LIL_RockingChair_Rock;
SCRIPT_SEQUENCE(seq_LIL_RockingChair_Rock, char_script_Lillian, "LIL_RockingChair_Rock", sq_idx_LIL_RockingChair_Rock) // FUNCTION: SHH 0x10933710

SCRIPT_SEQUENCE_INIT(seq_LIL_RockingChair_Rock) // FUNCTION: SHH 0x10933760
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("levelM03"));
	m_ScriptBinds.Add(TString("levelM11"));
	m_animName = "LIL_RockCh_Rock";


SCRIPT_SEQUENCE_EVENTS(seq_LIL_RockingChair_Rock) // FUNCTION: SHH 0x10933830

	SCRIPT_SEQUENCE_EVENT(seq_LIL_RockingChair_Rock, char_script_Lillian, TDummyCondition condition, ) // FUNCTION: SHH 0x10933950
	SCRIPT_SEQUENCE_EVENT(seq_LIL_RockingChair_Rock, char_script_Lillian, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10933970
	SCRIPT_SEQUENCE_EVENT(seq_LIL_RockingChair_Rock, char_script_Lillian, TFrameRangeCondition condition(1, 1, 0),
		c.IMS_MeshAnimation("rch_rockch_rock", false, 0, -1, -1, 1.0f, 0.0f, true, false);) // FUNCTION: SHH 0x10933990
	SCRIPT_SEQUENCE_EVENT(seq_LIL_RockingChair_Rock, char_script_Lillian, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x109339d0
SCRIPT_SEQUENCE_TICK(seq_LIL_RockingChair_Rock, char_script_Lillian) // FUNCTION: SHH 0x109339f0

SCRIPT_SEQUENCE_INSTANCE(seq_LIL_RockingChair_Rock)



// Lillian stops rocking and goes to the still pose in the chair. The chair moves along from frame 1.
short sq_idx_LIL_Rocking_Trans_Idle;
SCRIPT_SEQUENCE(seq_LIL_Rocking_Trans_Idle, char_script_Lillian, "LIL_Rocking_Trans_Idle", sq_idx_LIL_Rocking_Trans_Idle) // FUNCTION: SHH 0x10933a20

SCRIPT_SEQUENCE_INIT(seq_LIL_Rocking_Trans_Idle) // FUNCTION: SHH 0x10933a70
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM03"));
	m_ScriptBinds.Add(TString("levelM11"));
	m_animName = "lil_rocktodialogidle_trans";


SCRIPT_SEQUENCE_EVENTS(seq_LIL_Rocking_Trans_Idle) // FUNCTION: SHH 0x10933b30

	SCRIPT_SEQUENCE_EVENT(seq_LIL_Rocking_Trans_Idle, char_script_Lillian, TDummyCondition condition, ) // FUNCTION: SHH 0x10933c70
	SCRIPT_SEQUENCE_EVENT(seq_LIL_Rocking_Trans_Idle, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) // FUNCTION: SHH 0x10933c90


	SCRIPT_SEQUENCE_EVENT(seq_LIL_Rocking_Trans_Idle, char_script_Lillian, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10933cc0
	SCRIPT_SEQUENCE_EVENT(seq_LIL_Rocking_Trans_Idle, char_script_Lillian, TFrameRangeCondition condition(1, 1, 0),
		c.IMS_MeshAnimation("rch_rocktodialogidle_trans", false, 0, -1, -1, 1.0f, 0.0f, true, false);) // FUNCTION: SHH 0x10933ce0
	SCRIPT_SEQUENCE_EVENT(seq_LIL_Rocking_Trans_Idle, char_script_Lillian, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x10933d20
SCRIPT_SEQUENCE_TICK(seq_LIL_Rocking_Trans_Idle, char_script_Lillian) // FUNCTION: SHH 0x10933d40

SCRIPT_SEQUENCE_INSTANCE(seq_LIL_Rocking_Trans_Idle)
























// Gestures of Lillian in the rocking chair, starting with a head bobble. Each clip plays once and returns to
// the still pose in the chair.
short sq_idx_LIL_HeadBobble;
SCRIPT_SEQUENCE(seq_LIL_HeadBobble, char_script_Lillian, "LIL_HeadBobble", sq_idx_LIL_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdBble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadBobble, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadBobble, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadBobble, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadBobble) short sq_idx_LIL_HeadBobbleVar; // FUNCTION: SHH 0x10933d70 // FUNCTION: SHH 0x10933dc0 // FUNCTION: SHH 0x10933e90 // FUNCTION: SHH 0x10933ef0 // FUNCTION: SHH 0x10933f10 // FUNCTION: SHH 0x10933f40
SCRIPT_SEQUENCE(seq_LIL_HeadBobbleVar, char_script_Lillian, "LIL_HeadBobbleVar", sq_idx_LIL_HeadBobbleVar) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadBobbleVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadBobbleVar, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadBobbleVar, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadBobbleVar, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadBobbleVar) short sq_idx_LIL_HeadNod; // FUNCTION: SHH 0x10933f70 // FUNCTION: SHH 0x10933fc0 // FUNCTION: SHH 0x10934090 // FUNCTION: SHH 0x109340f0 // FUNCTION: SHH 0x10934110 // FUNCTION: SHH 0x10934140
SCRIPT_SEQUENCE(seq_LIL_HeadNod, char_script_Lillian, "LIL_HeadNod", sq_idx_LIL_HeadNod) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadNod) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdNod"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadNod) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadNod, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadNod, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadNod, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadNod) short sq_idx_LIL_HeadShake; // FUNCTION: SHH 0x10934170 // FUNCTION: SHH 0x109341c0 // FUNCTION: SHH 0x10934290 // FUNCTION: SHH 0x109342f0 // FUNCTION: SHH 0x10934310 // FUNCTION: SHH 0x10934340
SCRIPT_SEQUENCE(seq_LIL_HeadShake, char_script_Lillian, "LIL_HeadShake", sq_idx_LIL_HeadShake) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdShke1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadShake, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadShake, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadShake, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadShake) short sq_idx_LIL_HeadShakeVar; // FUNCTION: SHH 0x10934370 // FUNCTION: SHH 0x109343c0 // FUNCTION: SHH 0x10934490 // FUNCTION: SHH 0x109344f0 // FUNCTION: SHH 0x10934510 // FUNCTION: SHH 0x10934540
SCRIPT_SEQUENCE(seq_LIL_HeadShakeVar, char_script_Lillian, "LIL_HeadShakeVar", sq_idx_LIL_HeadShakeVar) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadShakeVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdShke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadShakeVar) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadShakeVar, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadShakeVar, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadShakeVar, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadShakeVar) short sq_idx_LIL_HeadShakeBobble; // FUNCTION: SHH 0x10934570 // FUNCTION: SHH 0x109345c0 // FUNCTION: SHH 0x10934690 // FUNCTION: SHH 0x109346f0 // FUNCTION: SHH 0x10934710 // FUNCTION: SHH 0x10934740
SCRIPT_SEQUENCE(seq_LIL_HeadShakeBobble, char_script_Lillian, "LIL_HeadShakeBobble", sq_idx_LIL_HeadShakeBobble) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadShakeBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdShkeBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadShakeBobble) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadShakeBobble, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadShakeBobble, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadShakeBobble, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadShakeBobble) short sq_idx_LIL_HeadTiltBobble; // FUNCTION: SHH 0x10934770 // FUNCTION: SHH 0x109347c0 // FUNCTION: SHH 0x10934890 // FUNCTION: SHH 0x109348f0 // FUNCTION: SHH 0x10934910 // FUNCTION: SHH 0x10934940
SCRIPT_SEQUENCE(seq_LIL_HeadTiltBobble, char_script_Lillian, "LIL_HeadTiltBobble", sq_idx_LIL_HeadTiltBobble) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadTiltBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdTiltBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadTiltBobble) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadTiltBobble, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadTiltBobble, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadTiltBobble, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadTiltBobble) short sq_idx_LIL_HeadTiltHold; // FUNCTION: SHH 0x10934970 // FUNCTION: SHH 0x109349c0 // FUNCTION: SHH 0x10934a90 // FUNCTION: SHH 0x10934af0 // FUNCTION: SHH 0x10934b10 // FUNCTION: SHH 0x10934b40
SCRIPT_SEQUENCE(seq_LIL_HeadTiltHold, char_script_Lillian, "LIL_HeadTiltHold", sq_idx_LIL_HeadTiltHold) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadTiltHold) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdTiltHld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadTiltHold) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadTiltHold, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadTiltHold, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadTiltHold, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadTiltHold) short sq_idx_LIL_HeadTiltR; // FUNCTION: SHH 0x10934b70 // FUNCTION: SHH 0x10934bc0 // FUNCTION: SHH 0x10934c90 // FUNCTION: SHH 0x10934cf0 // FUNCTION: SHH 0x10934d10 // FUNCTION: SHH 0x10934d40
SCRIPT_SEQUENCE(seq_LIL_HeadTiltR, char_script_Lillian, "LIL_HeadTiltR", sq_idx_LIL_HeadTiltR) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadTiltR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdTiltR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadTiltR) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadTiltR, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadTiltR, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadTiltR, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadTiltR) short sq_idx_LIL_LookL; // FUNCTION: SHH 0x10934d70 // FUNCTION: SHH 0x10934dc0 // FUNCTION: SHH 0x10934e90 // FUNCTION: SHH 0x10934ef0 // FUNCTION: SHH 0x10934f10 // FUNCTION: SHH 0x10934f40
SCRIPT_SEQUENCE(seq_LIL_LookL, char_script_Lillian, "LIL_LookL", sq_idx_LIL_LookL) SCRIPT_SEQUENCE_INIT(seq_LIL_LookL) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_LkL1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_LookL) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookL, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookL, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_LookL, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_LookL) short sq_idx_LIL_LookL_Var; // FUNCTION: SHH 0x10934f70 // FUNCTION: SHH 0x10934fc0 // FUNCTION: SHH 0x10935090 // FUNCTION: SHH 0x109350f0 // FUNCTION: SHH 0x10935110 // FUNCTION: SHH 0x10935140
SCRIPT_SEQUENCE(seq_LIL_LookL_Var, char_script_Lillian, "LIL_LookL_Var", sq_idx_LIL_LookL_Var) SCRIPT_SEQUENCE_INIT(seq_LIL_LookL_Var) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_LkL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_LookL_Var) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookL_Var, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookL_Var, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_LookL_Var, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_LookL_Var) short sq_idx_LIL_LookL_HeadBobble; // FUNCTION: SHH 0x10935170 // FUNCTION: SHH 0x109351c0 // FUNCTION: SHH 0x10935290 // FUNCTION: SHH 0x109352f0 // FUNCTION: SHH 0x10935310 // FUNCTION: SHH 0x10935340
SCRIPT_SEQUENCE(seq_LIL_LookL_HeadBobble, char_script_Lillian, "LIL_LookL_HeadBobble", sq_idx_LIL_LookL_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_LIL_LookL_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_LkLHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_LookL_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookL_HeadBobble, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookL_HeadBobble, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_LookL_HeadBobble, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_LookL_HeadBobble) short sq_idx_LIL_LookL_HeadShake; // FUNCTION: SHH 0x10935370 // FUNCTION: SHH 0x109353c0 // FUNCTION: SHH 0x10935490 // FUNCTION: SHH 0x109354f0 // FUNCTION: SHH 0x10935510 // FUNCTION: SHH 0x10935540
SCRIPT_SEQUENCE(seq_LIL_LookL_HeadShake, char_script_Lillian, "LIL_LookL_HeadShake", sq_idx_LIL_LookL_HeadShake) SCRIPT_SEQUENCE_INIT(seq_LIL_LookL_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_LkLHdShke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_LookL_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookL_HeadShake, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookL_HeadShake, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_LookL_HeadShake, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_LookL_HeadShake) short sq_idx_LIL_LookR; // FUNCTION: SHH 0x10935570 // FUNCTION: SHH 0x109355c0 // FUNCTION: SHH 0x10935690 // FUNCTION: SHH 0x109356f0 // FUNCTION: SHH 0x10935710 // FUNCTION: SHH 0x10935740
SCRIPT_SEQUENCE(seq_LIL_LookR, char_script_Lillian, "LIL_LookR", sq_idx_LIL_LookR) SCRIPT_SEQUENCE_INIT(seq_LIL_LookR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_LkR1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_LookR) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookR, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookR, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_LookR, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_LookR) short sq_idx_LIL_LookR_Var; // FUNCTION: SHH 0x10935770 // FUNCTION: SHH 0x109357c0 // FUNCTION: SHH 0x10935890 // FUNCTION: SHH 0x109358f0 // FUNCTION: SHH 0x10935910 // FUNCTION: SHH 0x10935940
SCRIPT_SEQUENCE(seq_LIL_LookR_Var, char_script_Lillian, "LIL_LookR_Var", sq_idx_LIL_LookR_Var) SCRIPT_SEQUENCE_INIT(seq_LIL_LookR_Var) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_LkR2"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_LookR_Var) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookR_Var, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookR_Var, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_LookR_Var, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_LookR_Var) short sq_idx_LIL_NodDownUpOnce; // FUNCTION: SHH 0x10935970 // FUNCTION: SHH 0x109359c0 // FUNCTION: SHH 0x10935a90 // FUNCTION: SHH 0x10935af0 // FUNCTION: SHH 0x10935b10 // FUNCTION: SHH 0x10935b40
SCRIPT_SEQUENCE(seq_LIL_NodDownUpOnce, char_script_Lillian, "LIL_NodDownUpOnce", sq_idx_LIL_NodDownUpOnce) SCRIPT_SEQUENCE_INIT(seq_LIL_NodDownUpOnce) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_SingHdNodDwnUp"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_NodDownUpOnce) SCRIPT_SEQUENCE_EVENT(seq_LIL_NodDownUpOnce, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_NodDownUpOnce, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_NodDownUpOnce, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_NodDownUpOnce) short sq_idx_LIL_SlightHeadBobble; // FUNCTION: SHH 0x10935b70 // FUNCTION: SHH 0x10935bc0 // FUNCTION: SHH 0x10935c90 // FUNCTION: SHH 0x10935cf0 // FUNCTION: SHH 0x10935d10 // FUNCTION: SHH 0x10935d40
SCRIPT_SEQUENCE(seq_LIL_SlightHeadBobble, char_script_Lillian, "LIL_SlightHeadBobble", sq_idx_LIL_SlightHeadBobble) SCRIPT_SEQUENCE_INIT(seq_LIL_SlightHeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_SlightHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_SlightHeadBobble) SCRIPT_SEQUENCE_EVENT(seq_LIL_SlightHeadBobble, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_SlightHeadBobble, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_SlightHeadBobble, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_SlightHeadBobble) short sq_idx_LIL_HeadDownHold; // FUNCTION: SHH 0x10935d70 // FUNCTION: SHH 0x10935dc0 // FUNCTION: SHH 0x10935e90 // FUNCTION: SHH 0x10935ef0 // FUNCTION: SHH 0x10935f10 // FUNCTION: SHH 0x10935f40
SCRIPT_SEQUENCE(seq_LIL_HeadDownHold, char_script_Lillian, "LIL_HeadDownHold", sq_idx_LIL_HeadDownHold) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadDownHold) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "lil_hddwnhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadDownHold) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadDownHold, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadDownHold, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadDownHold, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadDownHold) short sq_idx_LIL_HeadDownShake; // FUNCTION: SHH 0x10935f70 // FUNCTION: SHH 0x10935fc0 // FUNCTION: SHH 0x10936090 // FUNCTION: SHH 0x109360f0 // FUNCTION: SHH 0x10936110 // FUNCTION: SHH 0x10936140
SCRIPT_SEQUENCE(seq_LIL_HeadDownShake, char_script_Lillian, "LIL_HeadDownShake", sq_idx_LIL_HeadDownShake) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadDownShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "lil_hddwnshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadDownShake) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadDownShake, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadDownShake, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadDownShake, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadDownShake) // FUNCTION: SHH 0x10936170 // FUNCTION: SHH 0x109361c0 // FUNCTION: SHH 0x10936290 // FUNCTION: SHH 0x109362f0 // FUNCTION: SHH 0x10936310 // FUNCTION: SHH 0x10936340


// Lillian hangs on the rack, in a loop. Attacks up to power level 99 do no damage to her.
short sq_idx_Lillian_Crucified_Idle;
SCRIPT_SEQUENCE(seq_Lillian_Crucified_Idle, char_script_Lillian, "Lillian_Crucified_Idle", sq_idx_Lillian_Crucified_Idle) // FUNCTION: SHH 0x10936370

SCRIPT_SEQUENCE_INIT(seq_Lillian_Crucified_Idle) // FUNCTION: SHH 0x109363c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "lil_rack_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Lillian_Crucified_Idle) // FUNCTION: SHH 0x109363f0
	SCRIPT_SEQUENCE_EVENT(seq_Lillian_Crucified_Idle, char_script_Lillian, TDummyCondition condition, ) // FUNCTION: SHH 0x10936490
	SCRIPT_SEQUENCE_EVENT(seq_Lillian_Crucified_Idle, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x109364b0


	SCRIPT_SEQUENCE_EVENT(seq_Lillian_Crucified_Idle, char_script_Lillian, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109364f0
SCRIPT_SEQUENCE_TICK(seq_Lillian_Crucified_Idle, char_script_Lillian) // FUNCTION: SHH 0x10936510

SCRIPT_SEQUENCE_INSTANCE(seq_Lillian_Crucified_Idle)
