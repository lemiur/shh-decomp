// SHV_Sepulcher_SeqNav.cpp
#include "SHV_SepulcherCharacter.h"








// Idle loop of the Sepulcher while it hangs from the ceiling. About every second time it starts, the boss makes
// one of five sounds.
short sq_idx_Sepul_Susp_Idle;
SCRIPT_SEQUENCE(seq_Sepul_Susp_Idle, char_script_Sepulcher, "Sepul_Susp_Idle", sq_idx_Sepul_Susp_Idle) // FUNCTION: SHH 0x10a75700
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_Idle) // FUNCTION: SHH 0x10a75750
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "sp_susp_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_Idle) // FUNCTION: SHH 0x10a75780
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Idle, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a75820
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Idle, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), int iRandomSound = c.giRandom(0, 9); switch (iRandomSound) { case 5: c.SoundPlay(c.sfxSepulVocal01, 1.0f); break; case 6: c.SoundPlay(c.sfxSepulVocal06, 1.0f); break; case 7: c.SoundPlay(c.sfxSepulVocal16, 1.0f); break; case 8: c.SoundPlay(c.sfxSepulVocal18, 1.0f); break; case 9: c.SoundPlay(c.sfxSepulVocal20, 1.0f); break; }) // FUNCTION: SHH 0x10a75840










	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Idle, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a75920
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_Idle, char_script_Sepulcher) // FUNCTION: SHH 0x10a75940

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_Idle)


// Turns the hanging boss to the left. Dust falls from its hook at frame 23.
short sq_idx_Sepul_Susp_RotateL;
SCRIPT_SEQUENCE(seq_Sepul_Susp_RotateL, char_script_Sepulcher, "Sepul_Susp_RotateL", sq_idx_Sepul_Susp_RotateL) // FUNCTION: SHH 0x10a75970
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_RotateL) // FUNCTION: SHH 0x10a759c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sp_susp_rotate_l";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_RotateL) // FUNCTION: SHH 0x10a759f0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateL, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a75b30
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateL, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a75b50


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateL, char_script_Sepulcher, TFrameRangeCondition condition(0, 22, -1), ) // FUNCTION: SHH 0x10a75b80
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateL, char_script_Sepulcher, TFrameRangeCondition condition(23, 23, 0), c.FX_SpawnTransient(c.fxSepulDustFall, TIDStringLiteral("IDS_FX_SEPUL_DUST_01")); c.FX_AttachBone(c.fxSepulDustFall, TIDStringLiteral("hook_D_1"), false, 0); c.FX_SendEvent(c.fxSepulDustFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10a75ba0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateL, char_script_Sepulcher, TFrameRangeCondition condition(24, -1, -1), ) // FUNCTION: SHH 0x10a75c80
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_RotateL, char_script_Sepulcher) // FUNCTION: SHH 0x10a75ca0

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_RotateL)


// Turns the hanging boss to the right. Dust falls from its hook at frame 23.
short sq_idx_Sepul_Susp_RotateR;
SCRIPT_SEQUENCE(seq_Sepul_Susp_RotateR, char_script_Sepulcher, "Sepul_Susp_RotateR", sq_idx_Sepul_Susp_RotateR) // FUNCTION: SHH 0x10a75cd0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_RotateR) // FUNCTION: SHH 0x10a75d20
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sp_susp_rotate_r";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_RotateR) // FUNCTION: SHH 0x10a75d50
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateR, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a75e90
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateR, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a75eb0


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateR, char_script_Sepulcher, TFrameRangeCondition condition(0, 22, -1), ) // FUNCTION: SHH 0x10a75ee0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateR, char_script_Sepulcher, TFrameRangeCondition condition(23, 23, 0), c.FX_SpawnTransient(c.fxSepulDustFall, TIDStringLiteral("IDS_FX_SEPUL_DUST_01")); c.FX_AttachBone(c.fxSepulDustFall, TIDStringLiteral("hook_D_1"), false, 0); c.FX_SendEvent(c.fxSepulDustFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10a75f00

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateR, char_script_Sepulcher, TFrameRangeCondition condition(24, -1, -1), ) // FUNCTION: SHH 0x10a75fe0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_RotateR, char_script_Sepulcher) // FUNCTION: SHH 0x10a76000

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_RotateR)


// Taunt of the hanging boss that only shows off. Sepul_Susp_ClearAttack plays the same clip as an attack.
short sq_idx_Sepul_Susp_Taunt1;
SCRIPT_SEQUENCE(seq_Sepul_Susp_Taunt1, char_script_Sepulcher, "Sepul_Susp_Taunt1", sq_idx_Sepul_Susp_Taunt1) // FUNCTION: SHH 0x10a76030
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_Taunt1) // FUNCTION: SHH 0x10a76080
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sp_susp_taunt_V01";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_Taunt1) // FUNCTION: SHH 0x10a760b0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Taunt1, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a76150
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Taunt1, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a76170


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Taunt1, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a761a0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_Taunt1, char_script_Sepulcher) // FUNCTION: SHH 0x10a761c0

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_Taunt1)


// Taunt of the hanging boss after a punch that hit the player. Restarts the attack timer when it ends.
short sq_idx_Sepul_Susp_Taunt2;
SCRIPT_SEQUENCE(seq_Sepul_Susp_Taunt2, char_script_Sepulcher, "Sepul_Susp_Taunt2", sq_idx_Sepul_Susp_Taunt2) // FUNCTION: SHH 0x10a761f0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_Taunt2) // FUNCTION: SHH 0x10a76240
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sp_susp_taunt_V02";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_Taunt2) // FUNCTION: SHH 0x10a76270
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Taunt2, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a76310
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Taunt2, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1); c.tAttackTimer = 0;) // FUNCTION: SHH 0x10a76330



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Taunt2, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a76370
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_Taunt2, char_script_Sepulcher) // FUNCTION: SHH 0x10a76390

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_Taunt2)









// Idle loop of the Sepulcher once it stands on the floor. Unlike the hanging one it makes no sounds.
short sq_idx_Sepul_Upr_Idle;
SCRIPT_SEQUENCE(seq_Sepul_Upr_Idle, char_script_Sepulcher, "Sepul_Upr_Idle", sq_idx_Sepul_Upr_Idle) // FUNCTION: SHH 0x10a763c0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_Idle) // FUNCTION: SHH 0x10a76410
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "sp_upr_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_Idle) // FUNCTION: SHH 0x10a76440
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Idle, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a764c0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Idle, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a764e0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_Idle, char_script_Sepulcher) // FUNCTION: SHH 0x10a76500

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_Idle)


// Turns the upright boss to the left, with a puff of dust at frame 24.
short sq_idx_Sepul_Upr_RotateL;
SCRIPT_SEQUENCE(seq_Sepul_Upr_RotateL, char_script_Sepulcher, "Sepul_Upr_RotateL", sq_idx_Sepul_Upr_RotateL) // FUNCTION: SHH 0x10a76530
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_RotateL) // FUNCTION: SHH 0x10a76580
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sp_upr_rotate_l";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_RotateL) // FUNCTION: SHH 0x10a765b0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateL, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a766f0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateL, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a76710


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateL, char_script_Sepulcher, TFrameRangeCondition condition(0, 23, -1), ) // FUNCTION: SHH 0x10a76740
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateL, char_script_Sepulcher, TFrameRangeCondition condition(24, 24, 0), c.FX_SpawnTransient(c.fxSepulDustFall, TIDStringLiteral("IDS_FX_SEPUL_DUST_02")); c.FX_AttachBone(c.fxSepulDustFall, TIDStringLiteral("bind_mainVictim_head"), false, 0); c.FX_SendEvent(c.fxSepulDustFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10a76760

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateL, char_script_Sepulcher, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x10a76840
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_RotateL, char_script_Sepulcher) // FUNCTION: SHH 0x10a76860

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_RotateL)


// Turns the upright boss to the right, with a puff of dust at frame 24.
short sq_idx_Sepul_Upr_RotateR;
SCRIPT_SEQUENCE(seq_Sepul_Upr_RotateR, char_script_Sepulcher, "Sepul_Upr_RotateR", sq_idx_Sepul_Upr_RotateR) // FUNCTION: SHH 0x10a76890
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_RotateR) // FUNCTION: SHH 0x10a768e0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sp_upr_rotate_r";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_RotateR) // FUNCTION: SHH 0x10a76910
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateR, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a76a50
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateR, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a76a70


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateR, char_script_Sepulcher, TFrameRangeCondition condition(0, 23, -1), ) // FUNCTION: SHH 0x10a76aa0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateR, char_script_Sepulcher, TFrameRangeCondition condition(24, 24, 0), c.FX_SpawnTransient(c.fxSepulDustFall, TIDStringLiteral("IDS_FX_SEPUL_DUST_02")); c.FX_AttachBone(c.fxSepulDustFall, TIDStringLiteral("bind_mainVictim_head"), false, 0); c.FX_SendEvent(c.fxSepulDustFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10a76ac0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateR, char_script_Sepulcher, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x10a76ba0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_RotateR, char_script_Sepulcher) // FUNCTION: SHH 0x10a76bc0

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_RotateR)
