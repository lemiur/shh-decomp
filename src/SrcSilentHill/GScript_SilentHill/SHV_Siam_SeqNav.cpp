// SHV_Siam_SeqNav.cpp
#include "SHV_SiamCharacter.h"
#include "AutoGenCharSeq.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"
// Declared ahead of its definition in retail: its .bss order shows it (the Xbox 360 build agrees). The form is inferred.
namespace seq_SAM_IMS_StepDown8ft_namespace { struct seq_SAM_IMS_StepDown8ft; }







// Idle loop of the Siam: the stalking idle clip at half speed.
short sq_idx_SAM_Idle;
SCRIPT_SEQUENCE(seq_SAM_Idle, char_script_Siam, "SAM_Idle", sq_idx_SAM_Idle) // FUNCTION: SHH 0x10a4b3e0

SCRIPT_SEQUENCE_INIT(seq_SAM_Idle) // FUNCTION: SHH 0x10a4b430
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "SAM_Stalk_Idle";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_SAM_Idle) // FUNCTION: SHH 0x10a4b470

	SCRIPT_SEQUENCE_EVENT(seq_SAM_Idle, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a4b4f0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Idle, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a4b510
SCRIPT_SEQUENCE_TICK(seq_SAM_Idle, char_script_Siam) // FUNCTION: SHH 0x10a4b530

SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Idle)














// Harmless moves of the Siam, one per line: a look to the left, a look to the right and a bobbing taunt. Each
// plays once. An attacking Siam makes a nearby one play the taunt. They have the attack category but switch on
// no attack capsules.
short sq_idx_SAM_Fidget_LookL;
SCRIPT_SEQUENCE(seq_SAM_Fidget_LookL, char_script_Siam, "SAM_Fidget_LookL", sq_idx_SAM_Fidget_LookL) SCRIPT_SEQUENCE_INIT(seq_SAM_Fidget_LookL) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "SAM_Fidget_LookL"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_Fidget_LookL) SCRIPT_SEQUENCE_EVENT(seq_SAM_Fidget_LookL, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Fidget_LookL, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Fidget_LookL, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_Fidget_LookL, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Fidget_LookL) short sq_idx_SAM_Fidget_LookR; // FUNCTION: SHH 0x10a4b560 // FUNCTION: SHH 0x10a4b5b0 // FUNCTION: SHH 0x10a4b5e0 // FUNCTION: SHH 0x10a4b680 // FUNCTION: SHH 0x10a4b6a0 // FUNCTION: SHH 0x10a4b6d0 // FUNCTION: SHH 0x10a4b6f0
SCRIPT_SEQUENCE(seq_SAM_Fidget_LookR, char_script_Siam, "SAM_Fidget_LookR", sq_idx_SAM_Fidget_LookR) SCRIPT_SEQUENCE_INIT(seq_SAM_Fidget_LookR) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "SAM_Fidget_LookR"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_Fidget_LookR) SCRIPT_SEQUENCE_EVENT(seq_SAM_Fidget_LookR, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Fidget_LookR, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Fidget_LookR, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_Fidget_LookR, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Fidget_LookR) short sq_idx_SAM_Taunt_Bob; // FUNCTION: SHH 0x10a4b720 // FUNCTION: SHH 0x10a4b770 // FUNCTION: SHH 0x10a4b7a0 // FUNCTION: SHH 0x10a4b840 // FUNCTION: SHH 0x10a4b860 // FUNCTION: SHH 0x10a4b890 // FUNCTION: SHH 0x10a4b8b0
SCRIPT_SEQUENCE(seq_SAM_Taunt_Bob, char_script_Siam, "SAM_Taunt_Bob", sq_idx_SAM_Taunt_Bob) SCRIPT_SEQUENCE_INIT(seq_SAM_Taunt_Bob) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "SAM_Stalk_Idle2"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_Taunt_Bob) SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Bob, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Bob, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Bob, char_script_Siam, TFrameRangeCondition condition(0, 120, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_Taunt_Bob, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Taunt_Bob) // FUNCTION: SHH 0x10a4b8e0 // FUNCTION: SHH 0x10a4b930 // FUNCTION: SHH 0x10a4b960 // FUNCTION: SHH 0x10a4ba00 // FUNCTION: SHH 0x10a4ba20 // FUNCTION: SHH 0x10a4ba50 // FUNCTION: SHH 0x10a4ba70


// Pounds the ground twice with the left fist, with blood and a screen shake. Restores the Siam's armor as soon
// as it starts. Breaks off when the target is within 200 units.
short sq_idx_SAM_Taunt_Pound;
SCRIPT_SEQUENCE(seq_SAM_Taunt_Pound, char_script_Siam, "SAM_Taunt_Pound", sq_idx_SAM_Taunt_Pound) // FUNCTION: SHH 0x10a4baa0
SCRIPT_SEQUENCE_INIT(seq_SAM_Taunt_Pound) // FUNCTION: SHH 0x10a4baf0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "SAM_fidget_poundb";

SCRIPT_SEQUENCE_EVENTS(seq_SAM_Taunt_Pound) // FUNCTION: SHH 0x10a4bb20
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Pound, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a4bd30
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Pound, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iSuperArmorValue = 1000; c.tSiamRetreatTime = 120; c.tTimeUntilArmorRestored = 120;) // FUNCTION: SHH 0x10a4bd50




	SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Pound, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a4bda0


	SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Pound, char_script_Siam, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10a4bdd0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Pound, char_script_Siam, TFrameRangeCondition condition(36, 36, 0), c.FX_SpawnTransient(c.fxSiamArmImpact1, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH")); c.FX_AttachBone(c.fxSiamArmImpact1, TIDStringLiteral("bind_leftHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact1, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f); c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f);) // FUNCTION: SHH 0x10a4bdf0


	SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Pound, char_script_Siam, TFrameRangeCondition condition(37, 74, -1), ) // FUNCTION: SHH 0x10a4c0a0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Pound, char_script_Siam, TFrameRangeCondition condition(75, 75, 0), c.FX_SpawnTransient(c.fxSiamArmImpact1, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH")); c.FX_AttachBone(c.fxSiamArmImpact1, TIDStringLiteral("bind_leftHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact1, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f); c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f);) // FUNCTION: SHH 0x10a4c0c0


	SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Pound, char_script_Siam, TFrameRangeCondition condition(76, -1, -1), ) // FUNCTION: SHH 0x10a4c370
SCRIPT_SEQUENCE_TICK(seq_SAM_Taunt_Pound, char_script_Siam) // FUNCTION: SHH 0x10a4c390

	if (c.Target_DistanceWithin(200.0f, -1)) c.BlendFromCommittedState(-1, -1);


SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Taunt_Pound)

























// Turns of the Siam on the spot, one per line: 90 degrees left and right, then 180 degrees left and right. The
// code rotates the Siam by the angle it really needs. The left or right fist hits the ground with blood on the
// way.
short sq_idx_SAM_TurnL_90;
SCRIPT_SEQUENCE(seq_SAM_TurnL_90, char_script_Siam, "SAM_TurnL_90", sq_idx_SAM_TurnL_90) SCRIPT_SEQUENCE_INIT(seq_SAM_TurnL_90) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "SAM_TurnL_90"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_TurnL_90) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_90, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_90, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bNMareInTurnSeq = true;) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_90, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false;) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_90, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_90, char_script_Siam, TFrameRangeCondition condition(0, 58, -1), ) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_90, char_script_Siam, TFrameRangeCondition condition(59, 59, 0), c.FX_SpawnTransient(c.fxSiamArmImpact1, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH")); c.FX_AttachBone(c.fxSiamArmImpact1, TIDStringLiteral("bind_leftHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact1, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_90, char_script_Siam, TFrameRangeCondition condition(60, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_TurnL_90, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_TurnL_90) short sq_idx_SAM_TurnR_90; // FUNCTION: SHH 0x10a4c3e0 // FUNCTION: SHH 0x10a4c430 // FUNCTION: SHH 0x10a4c460 // FUNCTION: SHH 0x10a4c5e0 // FUNCTION: SHH 0x10a4c600 // FUNCTION: SHH 0x10a4c620 // FUNCTION: SHH 0x10a4c640 // FUNCTION: SHH 0x10a4c670 // FUNCTION: SHH 0x10a4c690 // FUNCTION: SHH 0x10a4c910 // FUNCTION: SHH 0x10a4c930
SCRIPT_SEQUENCE(seq_SAM_TurnR_90, char_script_Siam, "SAM_TurnR_90", sq_idx_SAM_TurnR_90) SCRIPT_SEQUENCE_INIT(seq_SAM_TurnR_90) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "SAM_TurnR_90"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_TurnR_90) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_90, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_90, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bNMareInTurnSeq = true;) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_90, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false;) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_90, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_90, char_script_Siam, TFrameRangeCondition condition(0, 59, -1), ) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_90, char_script_Siam, TFrameRangeCondition condition(60, 60, 0), c.FX_SpawnTransient(c.fxSiamArmImpact1, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH")); c.FX_AttachBone(c.fxSiamArmImpact1, TIDStringLiteral("bind_rightHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact1, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_rightHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_90, char_script_Siam, TFrameRangeCondition condition(61, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_TurnR_90, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_TurnR_90) short sq_idx_SAM_TurnL_180; // FUNCTION: SHH 0x10a4c960 // FUNCTION: SHH 0x10a4c9b0 // FUNCTION: SHH 0x10a4c9e0 // FUNCTION: SHH 0x10a4cb60 // FUNCTION: SHH 0x10a4cb80 // FUNCTION: SHH 0x10a4cba0 // FUNCTION: SHH 0x10a4cbc0 // FUNCTION: SHH 0x10a4cbf0 // FUNCTION: SHH 0x10a4cc10 // FUNCTION: SHH 0x10a4ce90 // FUNCTION: SHH 0x10a4ceb0
SCRIPT_SEQUENCE(seq_SAM_TurnL_180, char_script_Siam, "SAM_TurnL_180", sq_idx_SAM_TurnL_180) SCRIPT_SEQUENCE_INIT(seq_SAM_TurnL_180) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "SAM_TurnL_180"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_TurnL_180) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_180, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_180, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bNMareInTurnSeq = true;) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_180, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false;) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_180, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_180, char_script_Siam, TFrameRangeCondition condition(0, 80, -1), ) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_180, char_script_Siam, TFrameRangeCondition condition(81, 81, 0), c.FX_SpawnTransient(c.fxSiamArmImpact1, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH")); c.FX_AttachBone(c.fxSiamArmImpact1, TIDStringLiteral("bind_leftHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact1, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_180, char_script_Siam, TFrameRangeCondition condition(82, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_TurnL_180, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_TurnL_180) short sq_idx_SAM_TurnR_180; // FUNCTION: SHH 0x10a4cee0 // FUNCTION: SHH 0x10a4cf30 // FUNCTION: SHH 0x10a4cf60 // FUNCTION: SHH 0x10a4d0e0 // FUNCTION: SHH 0x10a4d100 // FUNCTION: SHH 0x10a4d120 // FUNCTION: SHH 0x10a4d140 // FUNCTION: SHH 0x10a4d170 // FUNCTION: SHH 0x10a4d190 // FUNCTION: SHH 0x10a4d410 // FUNCTION: SHH 0x10a4d430
SCRIPT_SEQUENCE(seq_SAM_TurnR_180, char_script_Siam, "SAM_TurnR_180", sq_idx_SAM_TurnR_180) SCRIPT_SEQUENCE_INIT(seq_SAM_TurnR_180) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "SAM_TurnR_180"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_TurnR_180) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_180, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_180, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bNMareInTurnSeq = true;) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_180, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false;) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_180, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_180, char_script_Siam, TFrameRangeCondition condition(0, 81, -1), ) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_180, char_script_Siam, TFrameRangeCondition condition(82, 82, 0), c.FX_SpawnTransient(c.fxSiamArmImpact1, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH")); c.FX_AttachBone(c.fxSiamArmImpact1, TIDStringLiteral("bind_rightHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact1, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_rightHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_180, char_script_Siam, TFrameRangeCondition condition(83, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_TurnR_180, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_TurnR_180) // FUNCTION: SHH 0x10a4d460 // FUNCTION: SHH 0x10a4d4b0 // FUNCTION: SHH 0x10a4d4e0 // FUNCTION: SHH 0x10a4d660 // FUNCTION: SHH 0x10a4d680 // FUNCTION: SHH 0x10a4d6a0 // FUNCTION: SHH 0x10a4d6c0 // FUNCTION: SHH 0x10a4d6f0 // FUNCTION: SHH 0x10a4d710 // FUNCTION: SHH 0x10a4d990 // FUNCTION: SHH 0x10a4d9b0









// Forward walk of the Siam: the forward stalking clip as a loop.
short sq_idx_SAM_WalkF;
SCRIPT_SEQUENCE(seq_SAM_WalkF, char_script_Siam, "SAM_WalkF", sq_idx_SAM_WalkF) // FUNCTION: SHH 0x10a4d9e0

SCRIPT_SEQUENCE_INIT(seq_SAM_WalkF) // FUNCTION: SHH 0x10a4da30
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "SAM_StalkF";

SCRIPT_SEQUENCE_EVENTS(seq_SAM_WalkF) // FUNCTION: SHH 0x10a4da70

	SCRIPT_SEQUENCE_EVENT(seq_SAM_WalkF, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a4daf0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_WalkF, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a4db10
SCRIPT_SEQUENCE_TICK(seq_SAM_WalkF, char_script_Siam) // FUNCTION: SHH 0x10a4db30

SCRIPT_SEQUENCE_INSTANCE(seq_SAM_WalkF)




























// Run of the Siam, both as a charge and as a retreat to restore the armor. The arms can hit during the stride,
// the forearms only while it retreats. The retreat time only counts down with the target over 100 units away,
// and is over at once when the way is blocked. A committed charge can become SAM_Charge_Atk and ends when
// another character is in the way.
short sq_idx_SAM_RunF;
SCRIPT_SEQUENCE(seq_SAM_RunF, char_script_Siam, "SAM_RunF", sq_idx_SAM_RunF) // FUNCTION: SHH 0x10a4db60

SCRIPT_SEQUENCE_INIT(seq_SAM_RunF) // FUNCTION: SHH 0x10a4dbb0
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "SAM_RunF";
	m_speed = 0.9f;

SCRIPT_SEQUENCE_EVENTS(seq_SAM_RunF) // FUNCTION: SHH 0x10a4dc10
	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a4e080
	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.bRetreatingToResetArmor) { c.tSiamRetreatTime = 0; }) // FUNCTION: SHH 0x10a4e0a0



	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(0, 1, -1), ) // FUNCTION: SHH 0x10a4e0e0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(2, 2, 0), c.FX_SpawnTransient(c.fxSiamArmImpact1, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH")); c.FX_AttachBone(c.fxSiamArmImpact1, TIDStringLiteral("bind_rightHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact1, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_rightHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x10a4e100

	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(3, 7, -1), ) // FUNCTION: SHH 0x10a4e380
	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(8, 8, 0), c.FX_SpawnTransient(c.fxSiamArmImpact1, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH")); c.FX_AttachBone(c.fxSiamArmImpact1, TIDStringLiteral("bind_leftHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact1, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x10a4e3a0

	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(9, 32, -1), ) // FUNCTION: SHH 0x10a4e620
	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(33, 33, 0), if (c.bRetreatingToResetArmor) { c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); } c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a4e640

	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(34, 39, -1), ) // FUNCTION: SHH 0x10a4e6d0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(40, 40, 0), if (c.bRetreatingToResetArmor) { c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); } c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a4e6f0

	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(41, 43, -1), ) // FUNCTION: SHH 0x10a4e780
	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(44, 44, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a4e7a0

	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(45, 50, -1), ) // FUNCTION: SHH 0x10a4e820
	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(51, 51, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a4e840

	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(52, -1, -1), ) // FUNCTION: SHH 0x10a4e8c0
SCRIPT_SEQUENCE_TICK(seq_SAM_RunF, char_script_Siam) // FUNCTION: SHH 0x10a4e8e0
	if (c.bRetreatingToResetArmor)
	{
		if (c.Siam_CanRetreat(60.0f))
		{
			c.AI_PressMovementWorld(c.Siam_GetRetreatDir(), 1.0f, false);
			if (c.Target_DistanceBeyond(100.0f, c.stalkTarget))
			{
				c.tSiamRetreatTime--;
			}
		}
		else
		{
			c.tSiamRetreatTime = 0;
		}
	}
	if (c.IsSqCat(_sqcat_fullycommitted, -1))
	{
		c.AI_Blend(c.gbCommand_WasOn(5, 0, 0, 2), sq_idx_SAM_Charge_Atk, 0, 30, false, 24);
		if (!c.Player_Controlled() && c.stalkTarget != 0 && !c.TargetInFOV(60.0f, 0, false, c.stalkTarget))
		{
			TVector vIntendedFacing;
			c.AI_GetFacingToTarget(vIntendedFacing);
			c.turnSpeed = 200.0f;
			c.Rotate_TowardsFacing(vIntendedFacing, c.turnSpeed, false, false);
		}
		if (c.tPhantomHitBuddyRecently > 0)
		{
			c.BlendFromCommittedState(-1, -1);
		}
	}
SCRIPT_SEQUENCE_INSTANCE(seq_SAM_RunF)










// Stalking walk blended from five clips: forward, right, backward, left, and the idle for standing still.
short sq_idx_SAM_Omni_Stalk;
SCRIPT_SEQUENCE(seq_SAM_Omni_Stalk, char_script_Siam, "SAM_Omni_Stalk", sq_idx_SAM_Omni_Stalk) // FUNCTION: SHH 0x10a4eaa0

SCRIPT_SEQUENCE_INIT(seq_SAM_Omni_Stalk) // FUNCTION: SHH 0x10a4eaf0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);
	m_animName = "SAM_StalkF, SAM_StalkR, SAM_StalkB, SAM_StalkL, SAM_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_SAM_Omni_Stalk) // FUNCTION: SHH 0x10a4eb30

	SCRIPT_SEQUENCE_EVENT(seq_SAM_Omni_Stalk, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a4ebb0



	SCRIPT_SEQUENCE_EVENT(seq_SAM_Omni_Stalk, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a4ebd0
SCRIPT_SEQUENCE_TICK(seq_SAM_Omni_Stalk, char_script_Siam) // FUNCTION: SHH 0x10a4ebf0

SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Omni_Stalk)

// Start of the stalking walk out of the idle, blended from five clips like the walk itself. There is no special
// start clip for walking backward.
short sq_idx_SAM_Omni_IdleToStalk;
SCRIPT_SEQUENCE(seq_SAM_Omni_IdleToStalk, char_script_Siam, "SAM_Omni_IdleToStalk", sq_idx_SAM_Omni_IdleToStalk) // FUNCTION: SHH 0x10a4ec20

SCRIPT_SEQUENCE_INIT(seq_SAM_Omni_IdleToStalk) // FUNCTION: SHH 0x10a4ec70
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);
	m_animName = "SAM_StalkF_Into, SAM_StalkR_Into, SAM_StalkB, SAM_StalkL_Into, SAM_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_SAM_Omni_IdleToStalk) // FUNCTION: SHH 0x10a4ecb0

	SCRIPT_SEQUENCE_EVENT(seq_SAM_Omni_IdleToStalk, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a4ed30



	SCRIPT_SEQUENCE_EVENT(seq_SAM_Omni_IdleToStalk, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a4ed50
SCRIPT_SEQUENCE_TICK(seq_SAM_Omni_IdleToStalk, char_script_Siam) // FUNCTION: SHH 0x10a4ed70

SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Omni_IdleToStalk)


























// Moves of the Siam at interactive meshes (IMS), one per line: a vault, a long jump over a gap, steps up of 4
// and 8 feet and steps down of 4 and 8 feet. Its collisions are off meanwhile. If it is interrupted, the mesh
// still plays its own animation to the end.
short sq_idx_SAM_IMS_Vault3ft;
SCRIPT_SEQUENCE(seq_SAM_IMS_Vault3ft, char_script_Siam, "SAM_IMS_Vault3ft", sq_idx_SAM_IMS_Vault3ft) SCRIPT_SEQUENCE_INIT(seq_SAM_IMS_Vault3ft) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "IMS_SAM_VaultOver"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_IMS_Vault3ft) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_Vault3ft, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_Vault3ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions(); c.IMS_SetInterruptionMode(1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_Vault3ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS(); c.Phys_RestoreCollisions();) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_Vault3ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_Vault3ft, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_IMS_Vault3ft, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_IMS_Vault3ft) short sq_idx_SAM_IMS_JumpGap12ft; // FUNCTION: SHH 0x10a4eda0 // FUNCTION: SHH 0x10a4edf0 // FUNCTION: SHH 0x10a4ee20 // FUNCTION: SHH 0x10a4ef00 // FUNCTION: SHH 0x10a4ef20 // FUNCTION: SHH 0x10a4ef50 // FUNCTION: SHH 0x10a4ef80 // FUNCTION: SHH 0x10a4efb0 // FUNCTION: SHH 0x10a4efd0
SCRIPT_SEQUENCE(seq_SAM_IMS_JumpGap12ft, char_script_Siam, "SAM_IMS_JumpGap12ft", sq_idx_SAM_IMS_JumpGap12ft) SCRIPT_SEQUENCE_INIT(seq_SAM_IMS_JumpGap12ft) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "IMS_SAM_Long_Jump"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_IMS_JumpGap12ft) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_JumpGap12ft, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_JumpGap12ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions(); c.IMS_SetInterruptionMode(1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_JumpGap12ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS(); c.Phys_RestoreCollisions();) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_JumpGap12ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_JumpGap12ft, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_IMS_JumpGap12ft, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_IMS_JumpGap12ft) short sq_idx_SAM_IMS_StepUp4ft; // FUNCTION: SHH 0x10a4f000 // FUNCTION: SHH 0x10a4f050 // FUNCTION: SHH 0x10a4f080 // FUNCTION: SHH 0x10a4f160 // FUNCTION: SHH 0x10a4f180 // FUNCTION: SHH 0x10a4f1b0 // FUNCTION: SHH 0x10a4f1e0 // FUNCTION: SHH 0x10a4f210 // FUNCTION: SHH 0x10a4f230
SCRIPT_SEQUENCE(seq_SAM_IMS_StepUp4ft, char_script_Siam, "SAM_IMS_StepUp4ft", sq_idx_SAM_IMS_StepUp4ft) SCRIPT_SEQUENCE_INIT(seq_SAM_IMS_StepUp4ft) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "IMS_SAM_Step_Up_4ft"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_IMS_StepUp4ft) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp4ft, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp4ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions(); c.IMS_SetInterruptionMode(1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp4ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS(); c.Phys_RestoreCollisions();) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp4ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp4ft, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_IMS_StepUp4ft, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_IMS_StepUp4ft) short sq_idx_SAM_IMS_StepUp8ft; // FUNCTION: SHH 0x10a4f260 // FUNCTION: SHH 0x10a4f2b0 // FUNCTION: SHH 0x10a4f2e0 // FUNCTION: SHH 0x10a4f3c0 // FUNCTION: SHH 0x10a4f3e0 // FUNCTION: SHH 0x10a4f410 // FUNCTION: SHH 0x10a4f440 // FUNCTION: SHH 0x10a4f470 // FUNCTION: SHH 0x10a4f490
SCRIPT_SEQUENCE(seq_SAM_IMS_StepUp8ft, char_script_Siam, "SAM_IMS_StepUp8ft", sq_idx_SAM_IMS_StepUp8ft) SCRIPT_SEQUENCE_INIT(seq_SAM_IMS_StepUp8ft) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "IMS_SAM_Step_Up_8ft"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_IMS_StepUp8ft) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp8ft, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp8ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions(); c.IMS_SetInterruptionMode(1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp8ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS(); c.Phys_RestoreCollisions();) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp8ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp8ft, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_IMS_StepUp8ft, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_IMS_StepUp8ft) short sq_idx_SAM_IMS_StepDown4ft; // FUNCTION: SHH 0x10a4f4c0 // FUNCTION: SHH 0x10a4f510 // FUNCTION: SHH 0x10a4f540 // FUNCTION: SHH 0x10a4f620 // FUNCTION: SHH 0x10a4f640 // FUNCTION: SHH 0x10a4f670 // FUNCTION: SHH 0x10a4f6a0 // FUNCTION: SHH 0x10a4f6d0 // FUNCTION: SHH 0x10a4f6f0
SCRIPT_SEQUENCE(seq_SAM_IMS_StepDown4ft, char_script_Siam, "SAM_IMS_StepDown4ft", sq_idx_SAM_IMS_StepDown4ft) SCRIPT_SEQUENCE_INIT(seq_SAM_IMS_StepDown4ft) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "IMS_SAM_Step_Down_4ft"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_IMS_StepDown4ft) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown4ft, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown4ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions(); c.IMS_SetInterruptionMode(1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown4ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS(); c.Phys_RestoreCollisions();) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown4ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown4ft, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_IMS_StepDown4ft, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_IMS_StepDown4ft) short sq_idx_SAM_IMS_StepDown8ft; // FUNCTION: SHH 0x10a4f720 // FUNCTION: SHH 0x10a4f770 // FUNCTION: SHH 0x10a4f7a0 // FUNCTION: SHH 0x10a4f880 // FUNCTION: SHH 0x10a4f8a0 // FUNCTION: SHH 0x10a4f8d0 // FUNCTION: SHH 0x10a4f900 // FUNCTION: SHH 0x10a4f930 // FUNCTION: SHH 0x10a4f950
SCRIPT_SEQUENCE(seq_SAM_IMS_StepDown8ft, char_script_Siam, "SAM_IMS_StepDown8ft", sq_idx_SAM_IMS_StepDown8ft) SCRIPT_SEQUENCE_INIT(seq_SAM_IMS_StepDown8ft) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "IMS_SAM_Step_Down_8ft"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_IMS_StepDown8ft) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown8ft, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown8ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions(); c.IMS_SetInterruptionMode(1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown8ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS(); c.Phys_RestoreCollisions();) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown8ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown8ft, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_IMS_StepDown8ft, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_IMS_StepDown8ft) // FUNCTION: SHH 0x10a4f980 // FUNCTION: SHH 0x10a4f9d0 // FUNCTION: SHH 0x10a4fa00 // FUNCTION: SHH 0x10a4fae0 // FUNCTION: SHH 0x10a4fb00 // FUNCTION: SHH 0x10a4fb30 // FUNCTION: SHH 0x10a4fb60 // FUNCTION: SHH 0x10a4fb90 // FUNCTION: SHH 0x10a4fbb0
