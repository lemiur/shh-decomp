// SHV_Joshua_SeqNavigation.cpp
#include "SHV_JoshuaCharacter.h"
#include "AutoGenCharSeq.h"











short sq_idx_Josh_WalkF;
SCRIPT_SEQUENCE(seq_Josh_WalkF, char_script_Joshua, "Josh_WalkF", sq_idx_Josh_WalkF) // FUNCTION: SHH 0x10920f30

SCRIPT_SEQUENCE_INIT(seq_Josh_WalkF) // FUNCTION: SHH 0x10920f80
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_walkf";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_WalkF) // FUNCTION: SHH 0x10920fc0

	SCRIPT_SEQUENCE_EVENT(seq_Josh_WalkF, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10921040
	SCRIPT_SEQUENCE_EVENT(seq_Josh_WalkF, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10921060
SCRIPT_SEQUENCE_TICK(seq_Josh_WalkF, char_script_Joshua) // FUNCTION: SHH 0x10921080

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_WalkF)



short sq_idx_Josh_RunF;
SCRIPT_SEQUENCE(seq_Josh_RunF, char_script_Joshua, "Josh_RunF", sq_idx_Josh_RunF) // FUNCTION: SHH 0x109210b0

SCRIPT_SEQUENCE_INIT(seq_Josh_RunF) // FUNCTION: SHH 0x10921100
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_runf";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_RunF) // FUNCTION: SHH 0x10921140

	SCRIPT_SEQUENCE_EVENT(seq_Josh_RunF, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x109211c0
	SCRIPT_SEQUENCE_EVENT(seq_Josh_RunF, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109211e0
SCRIPT_SEQUENCE_TICK(seq_Josh_RunF, char_script_Joshua) // FUNCTION: SHH 0x10921200

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_RunF)



short sq_idx_Josh_TurnL_90;
SCRIPT_SEQUENCE(seq_Josh_TurnL_90, char_script_Joshua, "Josh_TurnL_90", sq_idx_Josh_TurnL_90) // FUNCTION: SHH 0x10921230

SCRIPT_SEQUENCE_INIT(seq_Josh_TurnL_90) // FUNCTION: SHH 0x10921280
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_turnl90";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_TurnL_90) // FUNCTION: SHH 0x109212b0
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_90, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10921370
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_90, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10921390


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_90, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x109213c0


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_90, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109213f0
SCRIPT_SEQUENCE_TICK(seq_Josh_TurnL_90, char_script_Joshua) // FUNCTION: SHH 0x10921410

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_TurnL_90)



short sq_idx_Josh_TurnR_90;
SCRIPT_SEQUENCE(seq_Josh_TurnR_90, char_script_Joshua, "Josh_TurnR_90", sq_idx_Josh_TurnR_90) // FUNCTION: SHH 0x10921440

SCRIPT_SEQUENCE_INIT(seq_Josh_TurnR_90) // FUNCTION: SHH 0x10921490
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_turnr90";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_TurnR_90) // FUNCTION: SHH 0x109214c0
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_90, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10921580
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_90, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x109215a0


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_90, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x109215d0


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_90, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10921600
SCRIPT_SEQUENCE_TICK(seq_Josh_TurnR_90, char_script_Joshua) // FUNCTION: SHH 0x10921620

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_TurnR_90)



short sq_idx_Josh_TurnL_180;
SCRIPT_SEQUENCE(seq_Josh_TurnL_180, char_script_Joshua, "Josh_TurnL_180", sq_idx_Josh_TurnL_180) // FUNCTION: SHH 0x10921650

SCRIPT_SEQUENCE_INIT(seq_Josh_TurnL_180) // FUNCTION: SHH 0x109216a0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_turnl180";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_TurnL_180) // FUNCTION: SHH 0x109216d0
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_180, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10921790
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_180, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x109217b0


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_180, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x109217e0


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_180, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10921810
SCRIPT_SEQUENCE_TICK(seq_Josh_TurnL_180, char_script_Joshua) // FUNCTION: SHH 0x10921830

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_TurnL_180)



short sq_idx_Josh_TurnR_180;
SCRIPT_SEQUENCE(seq_Josh_TurnR_180, char_script_Joshua, "Josh_TurnR_180", sq_idx_Josh_TurnR_180) // FUNCTION: SHH 0x10921860

SCRIPT_SEQUENCE_INIT(seq_Josh_TurnR_180) // FUNCTION: SHH 0x109218b0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_turnr180";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_TurnR_180) // FUNCTION: SHH 0x109218e0
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_180, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x109219a0
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_180, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x109219c0


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_180, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x109219f0


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_180, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10921a20
SCRIPT_SEQUENCE_TICK(seq_Josh_TurnR_180, char_script_Joshua) // FUNCTION: SHH 0x10921a40

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_TurnR_180)



short sq_idx_Josh_TurnR_180_torun;
SCRIPT_SEQUENCE(seq_Josh_TurnR_180_torun, char_script_Joshua, "Josh_TurnR_180_torun", sq_idx_Josh_TurnR_180_torun) // FUNCTION: SHH 0x10921a70

SCRIPT_SEQUENCE_INIT(seq_Josh_TurnR_180_torun) // FUNCTION: SHH 0x10921ac0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_turntorun180r";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_TurnR_180_torun) // FUNCTION: SHH 0x10921af0
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_180_torun, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10921bb0
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_180_torun, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10921bd0


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_180_torun, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10921c00


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_180_torun, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10921c30
SCRIPT_SEQUENCE_TICK(seq_Josh_TurnR_180_torun, char_script_Joshua) // FUNCTION: SHH 0x10921c50

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_TurnR_180_torun)



short sq_idx_Josh_TurnR_90_ToRun;
SCRIPT_SEQUENCE(seq_Josh_TurnR_90_ToRun, char_script_Joshua, "Josh_TurnR_90_ToRun", sq_idx_Josh_TurnR_90_ToRun) // FUNCTION: SHH 0x10921c80

SCRIPT_SEQUENCE_INIT(seq_Josh_TurnR_90_ToRun) // FUNCTION: SHH 0x10921cd0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_turntorun90r";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_TurnR_90_ToRun) // FUNCTION: SHH 0x10921d10
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_90_ToRun, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10921db0
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_90_ToRun, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_RunF, 0, 0, false);) // FUNCTION: SHH 0x10921dd0


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_90_ToRun, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10921e00
SCRIPT_SEQUENCE_TICK(seq_Josh_TurnR_90_ToRun, char_script_Joshua) // FUNCTION: SHH 0x10921e20

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_TurnR_90_ToRun)



short sq_idx_Josh_TurnL_90_ToRun;
SCRIPT_SEQUENCE(seq_Josh_TurnL_90_ToRun, char_script_Joshua, "Josh_TurnL_90_ToRun", sq_idx_Josh_TurnL_90_ToRun) // FUNCTION: SHH 0x10921e50

SCRIPT_SEQUENCE_INIT(seq_Josh_TurnL_90_ToRun) // FUNCTION: SHH 0x10921ea0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_turntorun90l";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_TurnL_90_ToRun) // FUNCTION: SHH 0x10921ee0
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_90_ToRun, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10921f80
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_90_ToRun, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_RunF, 0, 0, false);) // FUNCTION: SHH 0x10921fa0


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_90_ToRun, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10921fd0
SCRIPT_SEQUENCE_TICK(seq_Josh_TurnL_90_ToRun, char_script_Joshua) // FUNCTION: SHH 0x10921ff0

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_TurnL_90_ToRun)



short sq_idx_Josh_Idle;
SCRIPT_SEQUENCE(seq_Josh_Idle, char_script_Joshua, "Josh_Idle", sq_idx_Josh_Idle) // FUNCTION: SHH 0x10922020

SCRIPT_SEQUENCE_INIT(seq_Josh_Idle) // FUNCTION: SHH 0x10922070
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "jsh_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Idle) // FUNCTION: SHH 0x109220a0

	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10922120
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10922140
SCRIPT_SEQUENCE_TICK(seq_Josh_Idle, char_script_Joshua) // FUNCTION: SHH 0x10922160

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Idle)



short sq_idx_Josh_Idle_Look1;
SCRIPT_SEQUENCE(seq_Josh_Idle_Look1, char_script_Joshua, "Josh_Idle_Look1", sq_idx_Josh_Idle_Look1) // FUNCTION: SHH 0x10922190

SCRIPT_SEQUENCE_INIT(seq_Josh_Idle_Look1) // FUNCTION: SHH 0x109221e0
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "jsh_idle_lookaround1";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Idle_Look1) // FUNCTION: SHH 0x10922210

	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Look1, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x109222b0
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Look1, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_Idle, 0, 10, false);) // FUNCTION: SHH 0x109222d0


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Look1, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10922300
SCRIPT_SEQUENCE_TICK(seq_Josh_Idle_Look1, char_script_Joshua) // FUNCTION: SHH 0x10922320

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Idle_Look1)



short sq_idx_Josh_Idle_Look2;
SCRIPT_SEQUENCE(seq_Josh_Idle_Look2, char_script_Joshua, "Josh_Idle_Look2", sq_idx_Josh_Idle_Look2) // FUNCTION: SHH 0x10922350

SCRIPT_SEQUENCE_INIT(seq_Josh_Idle_Look2) // FUNCTION: SHH 0x109223a0
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "jsh_idle_lookaround2";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Idle_Look2) // FUNCTION: SHH 0x109223d0

	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Look2, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10922470
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Look2, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_Idle, 0, 10, false);) // FUNCTION: SHH 0x10922490


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Look2, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109224c0
SCRIPT_SEQUENCE_TICK(seq_Josh_Idle_Look2, char_script_Joshua) // FUNCTION: SHH 0x109224e0

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Idle_Look2)



short sq_idx_Josh_Idle_Sway;
SCRIPT_SEQUENCE(seq_Josh_Idle_Sway, char_script_Joshua, "Josh_Idle_Sway", sq_idx_Josh_Idle_Sway) // FUNCTION: SHH 0x10922510

SCRIPT_SEQUENCE_INIT(seq_Josh_Idle_Sway) // FUNCTION: SHH 0x10922560
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "jsh_idle_sway";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Idle_Sway) // FUNCTION: SHH 0x10922590

	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Sway, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10922630
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Sway, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_Idle, 0, 10, false);) // FUNCTION: SHH 0x10922650


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Sway, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10922680
SCRIPT_SEQUENCE_TICK(seq_Josh_Idle_Sway, char_script_Joshua) // FUNCTION: SHH 0x109226a0

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Idle_Sway)



short sq_idx_Josh_Cower;
SCRIPT_SEQUENCE(seq_Josh_Cower, char_script_Joshua, "Josh_Cower", sq_idx_Josh_Cower) // FUNCTION: SHH 0x109226d0

SCRIPT_SEQUENCE_INIT(seq_Josh_Cower) // FUNCTION: SHH 0x10922720
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "jsh_cower";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Cower) // FUNCTION: SHH 0x10922750

	SCRIPT_SEQUENCE_EVENT(seq_Josh_Cower, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x109227d0
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Cower, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109227f0
SCRIPT_SEQUENCE_TICK(seq_Josh_Cower, char_script_Joshua) // FUNCTION: SHH 0x10922810

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Cower)



short sq_idx_Josh_Cower_To_Idle;
SCRIPT_SEQUENCE(seq_Josh_Cower_To_Idle, char_script_Joshua, "Josh_Cower_To_Idle", sq_idx_Josh_Cower_To_Idle) // FUNCTION: SHH 0x10922840

SCRIPT_SEQUENCE_INIT(seq_Josh_Cower_To_Idle) // FUNCTION: SHH 0x10922890
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "jsh_cowertoidle";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Cower_To_Idle) // FUNCTION: SHH 0x109228c0

	SCRIPT_SEQUENCE_EVENT(seq_Josh_Cower_To_Idle, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10922960
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Cower_To_Idle, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_Idle, 0, 10, false);) // FUNCTION: SHH 0x10922980


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Cower_To_Idle, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109229b0
SCRIPT_SEQUENCE_TICK(seq_Josh_Cower_To_Idle, char_script_Joshua) // FUNCTION: SHH 0x109229d0

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Cower_To_Idle)



short sq_idx_Josh_Drawing;
SCRIPT_SEQUENCE(seq_Josh_Drawing, char_script_Joshua, "Josh_Drawing", sq_idx_Josh_Drawing) // FUNCTION: SHH 0x10922a00

SCRIPT_SEQUENCE_INIT(seq_Josh_Drawing) // FUNCTION: SHH 0x10922a50
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "jsh_drawonfloor";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Drawing) // FUNCTION: SHH 0x10922a80
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Drawing, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10922b40
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Drawing, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M01_Crayon"), true, 0, false);) // FUNCTION: SHH 0x10922b60


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Drawing, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_Pack(c.Weapon_GetID("M01_Crayon"), false);) // FUNCTION: SHH 0x10922ba0


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Drawing, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10922bd0
SCRIPT_SEQUENCE_TICK(seq_Josh_Drawing, char_script_Joshua) // FUNCTION: SHH 0x10922bf0

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Drawing)



short sq_idx_Josh_Drawing_To_Idle;
SCRIPT_SEQUENCE(seq_Josh_Drawing_To_Idle, char_script_Joshua, "Josh_Drawing_To_Idle", sq_idx_Josh_Drawing_To_Idle) // FUNCTION: SHH 0x10922c20

SCRIPT_SEQUENCE_INIT(seq_Josh_Drawing_To_Idle) // FUNCTION: SHH 0x10922c70
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "jsh_drawonfloortoidle";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Drawing_To_Idle) // FUNCTION: SHH 0x10922ca0
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Drawing_To_Idle, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10922d40
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Drawing_To_Idle, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_Idle, 0, 10, false);) // FUNCTION: SHH 0x10922d60


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Drawing_To_Idle, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10922d90
SCRIPT_SEQUENCE_TICK(seq_Josh_Drawing_To_Idle, char_script_Joshua) // FUNCTION: SHH 0x10922db0

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Drawing_To_Idle)



short sq_idx_Josh_Beckon1;
SCRIPT_SEQUENCE(seq_Josh_Beckon1, char_script_Joshua, "Josh_Beckon1", sq_idx_Josh_Beckon1) // FUNCTION: SHH 0x10922de0

SCRIPT_SEQUENCE_INIT(seq_Josh_Beckon1) // FUNCTION: SHH 0x10922e30
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "jsh_beckon1";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Beckon1) // FUNCTION: SHH 0x10922e60
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon1, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10922f00
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon1, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_Idle, 0, 10, false);) // FUNCTION: SHH 0x10922f20


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon1, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10922f50
SCRIPT_SEQUENCE_TICK(seq_Josh_Beckon1, char_script_Joshua) // FUNCTION: SHH 0x10922f70

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Beckon1)



short sq_idx_Josh_Beckon2;
SCRIPT_SEQUENCE(seq_Josh_Beckon2, char_script_Joshua, "Josh_Beckon2", sq_idx_Josh_Beckon2) // FUNCTION: SHH 0x10922fa0

SCRIPT_SEQUENCE_INIT(seq_Josh_Beckon2) // FUNCTION: SHH 0x10922ff0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "jsh_beckon2";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Beckon2) // FUNCTION: SHH 0x10923020

	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon2, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x109230c0
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon2, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_Idle, 0, 10, false);) // FUNCTION: SHH 0x109230e0


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon2, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10923110
SCRIPT_SEQUENCE_TICK(seq_Josh_Beckon2, char_script_Joshua) // FUNCTION: SHH 0x10923130

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Beckon2)



short sq_idx_Josh_Beckon3;
SCRIPT_SEQUENCE(seq_Josh_Beckon3, char_script_Joshua, "Josh_Beckon3", sq_idx_Josh_Beckon3) // FUNCTION: SHH 0x10923160

SCRIPT_SEQUENCE_INIT(seq_Josh_Beckon3) // FUNCTION: SHH 0x109231b0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "jsh_beckon3";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Beckon3) // FUNCTION: SHH 0x109231e0

	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon3, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10923280
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon3, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_Idle, 0, 10, false);) // FUNCTION: SHH 0x109232a0


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon3, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109232d0
SCRIPT_SEQUENCE_TICK(seq_Josh_Beckon3, char_script_Joshua) // FUNCTION: SHH 0x109232f0

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Beckon3)
