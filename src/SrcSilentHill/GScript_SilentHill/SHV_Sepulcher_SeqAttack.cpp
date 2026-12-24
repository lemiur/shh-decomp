// SHV_Sepulcher_SeqAttack.cpp
#include "SHV_SepulcherCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"

static TIDString s_idsHitWithSlam = TIDStringLiteral("HitWithSlam");

// Left punch of the hanging Sepulcher; the arm can hit from frame 43 to 58, at twice its normal thickness. The
// meat sacks in front pull themselves up first. A punch that hits is followed by a taunt. The player can dodge
// roll left or right in ticks 14 to 38.
short sq_idx_Sepul_Susp_LeftPunch;
SCRIPT_SEQUENCE(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, "Sepul_Susp_LeftPunch", sq_idx_Sepul_Susp_LeftPunch) // FUNCTION: SHH 0x10a6a1f0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_LeftPunch) // FUNCTION: SHH 0x10a6a240
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "Susp_leftpunch";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_LeftPunch) // FUNCTION: SHH 0x10a6a2a0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6a690
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bHitWithPunch = false; c.ScriptOnHit(TIDString("HitWithPunch"), c.stalkTarget);) // FUNCTION: SHH 0x10a6a6b0



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tAttackTimer = 0; if (c.bHitWithPunch) { c.Blend(sq_idx_Sepul_Susp_Taunt2, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10a6a740






	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(0, 32, -1), ) // FUNCTION: SHH 0x10a6a7a0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(33, 33, 0), c.FX_SpawnTransient(c.fxSepulDustFall, TIDStringLiteral("IDS_FX_SEPUL_DUST_01")); c.FX_AttachBone(c.fxSepulDustFall, TIDStringLiteral("hook_D_1"), false, 0); c.FX_SendEvent(c.fxSepulDustFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10a6a7c0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(34, 38, -1), ) // FUNCTION: SHH 0x10a6a8a0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(39, 39, 0), c.Sepulcher_AlertMeatSacks(45.0f, 0, 600.0f);) // FUNCTION: SHH 0x10a6a8c0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(40, 42, -1), ) // FUNCTION: SHH 0x10a6a900
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(43, 43, 0), c.Anim_SetSpeed(1.0f, 0); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 2.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a6a920


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(44, 51, -1), ) // FUNCTION: SHH 0x10a6aa20
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(52, 52, 0), c.FX_SpawnTransient(c.fxSepulDustFall, TIDStringLiteral("IDS_FX_SEPUL_DUST_01")); c.FX_AttachBone(c.fxSepulDustFall, TIDStringLiteral("hook_D_1"), false, 0); c.FX_SendEvent(c.fxSepulDustFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10a6aa40

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(53, 57, -1), ) // FUNCTION: SHH 0x10a6ab20
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(58, 58, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false);) // FUNCTION: SHH 0x10a6ab40

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(59, -1, -1), ) // FUNCTION: SHH 0x10a6abb0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher) // FUNCTION: SHH 0x10a6abd0
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 37, 38, 23);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_LeftPunch)

// Right punch of the hanging Sepulcher, the mirror image of the left one: makes the meat sacks in front pull
// up, can hit from frame 43 to 58, and leads to a taunt when it hits.
short sq_idx_Sepul_Susp_RightPunch;
SCRIPT_SEQUENCE(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, "Sepul_Susp_RightPunch", sq_idx_Sepul_Susp_RightPunch) // FUNCTION: SHH 0x10a6ac10
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_RightPunch) // FUNCTION: SHH 0x10a6ac60
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "Susp_rightpunch";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_RightPunch) // FUNCTION: SHH 0x10a6acc0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6b0b0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bHitWithPunch = false; c.ScriptOnHit(TIDString("HitWithPunch"), c.stalkTarget);) // FUNCTION: SHH 0x10a6b0d0



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tAttackTimer = 0; if (c.bHitWithPunch) { c.Blend(sq_idx_Sepul_Susp_Taunt2, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10a6b160






	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(0, 32, -1), ) // FUNCTION: SHH 0x10a6b1c0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(33, 33, 0), c.FX_SpawnTransient(c.fxSepulDustFall, TIDStringLiteral("IDS_FX_SEPUL_DUST_01")); c.FX_AttachBone(c.fxSepulDustFall, TIDStringLiteral("hook_D_1"), false, 0); c.FX_SendEvent(c.fxSepulDustFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10a6b1e0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(34, 38, -1), ) // FUNCTION: SHH 0x10a6b2c0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(39, 39, 0), c.Sepulcher_AlertMeatSacks(45.0f, 0, 600.0f);) // FUNCTION: SHH 0x10a6b2e0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(40, 42, -1), ) // FUNCTION: SHH 0x10a6b320
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(43, 43, 0), c.Anim_SetSpeed(1.0f, 0); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 2.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a6b340


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(44, 51, -1), ) // FUNCTION: SHH 0x10a6b440
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(52, 52, 0), c.FX_SpawnTransient(c.fxSepulDustFall, TIDStringLiteral("IDS_FX_SEPUL_DUST_01")); c.FX_AttachBone(c.fxSepulDustFall, TIDStringLiteral("hook_D_1"), false, 0); c.FX_SendEvent(c.fxSepulDustFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10a6b460

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(53, 57, -1), ) // FUNCTION: SHH 0x10a6b540
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(58, 58, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a6b560

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(59, -1, -1), ) // FUNCTION: SHH 0x10a6b5d0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_RightPunch, char_script_Sepulcher) // FUNCTION: SHH 0x10a6b5f0
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 37, 38, 23);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_RightPunch)

// Backhand with the right arm while hanging. It can hit from frame 36 to 55, and the player can dodge left or
// right in ticks 14 to 35. Does not reset the attack timer.
short sq_idx_Sepul_Susp_RightBackhand;
SCRIPT_SEQUENCE(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher, "Sepul_Susp_RightBackhand", sq_idx_Sepul_Susp_RightBackhand) // FUNCTION: SHH 0x10a6b630
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_RightBackhand) // FUNCTION: SHH 0x10a6b680
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "Susp_rightbackhand";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_RightBackhand) // FUNCTION: SHH 0x10a6b6d0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6b8b0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a6b8d0


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10a6b900
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(36, 36, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 2.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a6b920

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(37, 54, -1), ) // FUNCTION: SHH 0x10a6ba10
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(55, 55, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a6ba30

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(56, -1, -1), ) // FUNCTION: SHH 0x10a6baa0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher) // FUNCTION: SHH 0x10a6bac0
	c.Melee_OfferPerfectDefense("Dodge_LR_Sepul", 34, 35, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_RightBackhand)


// Backhand with the left arm while hanging, with the same timing and dodges as the right one.
short sq_idx_Sepul_Susp_LeftBackhand;
SCRIPT_SEQUENCE(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher, "Sepul_Susp_LeftBackhand", sq_idx_Sepul_Susp_LeftBackhand) // FUNCTION: SHH 0x10a6bb00
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_LeftBackhand) // FUNCTION: SHH 0x10a6bb50
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "susp_leftbackhand";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_LeftBackhand) // FUNCTION: SHH 0x10a6bba0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6bd80
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a6bda0


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10a6bdd0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(36, 36, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 2.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a6bdf0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(37, 54, -1), ) // FUNCTION: SHH 0x10a6bee0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(55, 55, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false);) // FUNCTION: SHH 0x10a6bf00

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(56, -1, -1), ) // FUNCTION: SHH 0x10a6bf70
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher) // FUNCTION: SHH 0x10a6bf90
	c.Melee_OfferPerfectDefense("Dodge_LR_Sepul", 34, 35, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_LeftBackhand)







// Pause after a punch against breakable scenery, played once. The boss does not turn to its target meanwhile.
// Goes on to Sepul_Susp_Punch_Recovery_Out.
short sq_idx_Sepul_Susp_Punch_Recovery;
SCRIPT_SEQUENCE(seq_Sepul_Susp_Punch_Recovery, char_script_Sepulcher, "Sepul_Susp_Punch_Recovery", sq_idx_Sepul_Susp_Punch_Recovery) // FUNCTION: SHH 0x10a6bfd0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_Punch_Recovery) // FUNCTION: SHH 0x10a6c020
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Susp_Punch_Recovery_Loop";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_Punch_Recovery) // FUNCTION: SHH 0x10a6c050
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Punch_Recovery, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6c130
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Punch_Recovery, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Trans(sq_idx_Sepul_Susp_Punch_Recovery_Out, 0, 0, 0.0f, false);) // FUNCTION: SHH 0x10a6c150


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Punch_Recovery, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a6c190
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Punch_Recovery, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a6c1b0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_Punch_Recovery, char_script_Sepulcher) // FUNCTION: SHH 0x10a6c1d0

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_Punch_Recovery)


// Brings the hanging boss from the punch recovery back to its idle pose, then to its normal behavior.
short sq_idx_Sepul_Susp_Punch_Recovery_Out;
SCRIPT_SEQUENCE(seq_Sepul_Susp_Punch_Recovery_Out, char_script_Sepulcher, "Sepul_Susp_Punch_Recovery_Out", sq_idx_Sepul_Susp_Punch_Recovery_Out) // FUNCTION: SHH 0x10a6c200
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_Punch_Recovery_Out) // FUNCTION: SHH 0x10a6c250
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Susp_Punch_Recovery_LoopToIdle";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_Punch_Recovery_Out) // FUNCTION: SHH 0x10a6c280
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Punch_Recovery_Out, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6c320
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Punch_Recovery_Out, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a6c340


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Punch_Recovery_Out, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a6c370
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_Punch_Recovery_Out, char_script_Sepulcher) // FUNCTION: SHH 0x10a6c390

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_Punch_Recovery_Out)

// The left punch bounces off breakable scenery. Leads to the punch recovery and holds back the next timed
// attack by 5 more seconds.
short sq_idx_Sepul_Susp_RecoilLeftPunch;
SCRIPT_SEQUENCE(seq_Sepul_Susp_RecoilLeftPunch, char_script_Sepulcher, "Sepul_Susp_RecoilLeftPunch", sq_idx_Sepul_Susp_RecoilLeftPunch) // FUNCTION: SHH 0x10a6c3c0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_RecoilLeftPunch) // FUNCTION: SHH 0x10a6c410
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "susp_leftpunch_rec";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_RecoilLeftPunch) // FUNCTION: SHH 0x10a6c450
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilLeftPunch, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6c4f0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilLeftPunch, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Sepul_Susp_Punch_Recovery, 0, 10, false); c.tAttackTimer = -5.0f;) // FUNCTION: SHH 0x10a6c510



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilLeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10a6c560
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_RecoilLeftPunch, char_script_Sepulcher) // FUNCTION: SHH 0x10a6c580

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_RecoilLeftPunch)

// The right punch bounces off breakable scenery. Like the left one, it leads to the recovery and a 5 second
// penalty on the attack timer.
short sq_idx_Sepul_Susp_RecoilRightPunch;
SCRIPT_SEQUENCE(seq_Sepul_Susp_RecoilRightPunch, char_script_Sepulcher, "Sepul_Susp_RecoilRightPunch", sq_idx_Sepul_Susp_RecoilRightPunch) // FUNCTION: SHH 0x10a6c5b0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_RecoilRightPunch) // FUNCTION: SHH 0x10a6c600
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "susp_rightpunch_rec";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_RecoilRightPunch) // FUNCTION: SHH 0x10a6c640
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilRightPunch, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6c6e0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilRightPunch, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Sepul_Susp_Punch_Recovery, 0, 10, false); c.tAttackTimer = -5.0f;) // FUNCTION: SHH 0x10a6c700



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilRightPunch, char_script_Sepulcher, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10a6c750
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_RecoilRightPunch, char_script_Sepulcher) // FUNCTION: SHH 0x10a6c770

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_RecoilRightPunch)

// The right backhand bounces off breakable scenery. Unlike a punch, it returns to normal at once, without a
// recovery.
short sq_idx_Sepul_Susp_RecoilRightBackhand;
SCRIPT_SEQUENCE(seq_Sepul_Susp_RecoilRightBackhand, char_script_Sepulcher, "Sepul_Susp_RecoilRightBackhand", sq_idx_Sepul_Susp_RecoilRightBackhand) // FUNCTION: SHH 0x10a6c7a0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_RecoilRightBackhand) // FUNCTION: SHH 0x10a6c7f0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "susp_rightbackhand_rec";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_RecoilRightBackhand) // FUNCTION: SHH 0x10a6c820
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilRightBackhand, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6c8c0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilRightBackhand, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a6c8e0


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilRightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a6c910
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_RecoilRightBackhand, char_script_Sepulcher) // FUNCTION: SHH 0x10a6c930

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_RecoilRightBackhand)


// The left backhand bounces off breakable scenery and returns to normal at once.
short sq_idx_Sepul_Susp_RecoilLeftBackhand;
SCRIPT_SEQUENCE(seq_Sepul_Susp_RecoilLeftBackhand, char_script_Sepulcher, "Sepul_Susp_RecoilLeftBackhand", sq_idx_Sepul_Susp_RecoilLeftBackhand) // FUNCTION: SHH 0x10a6c960
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_RecoilLeftBackhand) // FUNCTION: SHH 0x10a6c9b0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "susp_leftbackhand_rec";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_RecoilLeftBackhand) // FUNCTION: SHH 0x10a6c9e0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilLeftBackhand, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6ca80
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilLeftBackhand, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a6caa0


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilLeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a6cad0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_RecoilLeftBackhand, char_script_Sepulcher) // FUNCTION: SHH 0x10a6caf0

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_RecoilLeftBackhand)





// Shatters glass above the player. The boss gets glass wounds in both hands, the screen shakes, and at frame 60
// all nearby meat sacks pull up and glass falls from 120 units above the target. The player can dodge roll left
// or right in ticks 34 to 62. The next timed attack waits a second longer.
short sq_idx_Sepul_Susp_GlassAttack;
SCRIPT_SEQUENCE(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, "Sepul_Susp_GlassAttack", sq_idx_Sepul_Susp_GlassAttack) // FUNCTION: SHH 0x10a6cb20
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_GlassAttack) // FUNCTION: SHH 0x10a6cb70
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "susp_glassattack";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_GlassAttack) // FUNCTION: SHH 0x10a6cbb0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6ce10
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bHitWhileArmStuck = false;) // FUNCTION: SHH 0x10a6ce30
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1); c.tAttackTimer = -1.0f;) // FUNCTION: SHH 0x10a6ce50



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TFrameRangeCondition condition(0, 53, -1), ) // FUNCTION: SHH 0x10a6ce90
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TFrameRangeCondition condition(54, 54, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("GlassLeftHand"), TIDStringLiteral("bind_leftHandThumb2")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("GlassRightHand"), TIDStringLiteral("bind_rightHandThumb2"));) // FUNCTION: SHH 0x10a6ceb0


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TFrameRangeCondition condition(55, 55, 0), c.FX_ScreenShake(0, 0.5f, 15.0f, 100.0f, 0.4f); c.FX_CreateDecal("EarthDecal01", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftHandIndex1"), 0.0f, 0.0f, 0.0f), TXYZ(0.0f, -5.0f, 0.0f), 300.0f); c.FX_CreateDecal("EarthDecal01", TAttachmentInfo(c.GetMyID(), TIDString("bind_rightHandIndex1"), 0.0f, 0.0f, 0.0f), TXYZ(0.0f, -5.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x10a6d050



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TFrameRangeCondition condition(56, 59, -1), ) // FUNCTION: SHH 0x10a6d3a0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TFrameRangeCondition condition(60, 60, 0), TVector pos; c.GetPositionOfTarget(c.stalkTarget, &pos); pos.y += 120.0f; c.Sepulcher_AlertMeatSacks(360.0f, 0, 600.0f); c.Sepulcher_SpawnGlassAttack(pos, 24.0f, c.stalkTarget); c.SoundPlay(c.sfxSepulcherGlass, 1.0f);) // FUNCTION: SHH 0x10a6d3c0






	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TFrameRangeCondition condition(61, -1, -1), ) // FUNCTION: SHH 0x10a6d470
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher) // FUNCTION: SHH 0x10a6d490
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 59, 62, 25);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_GlassAttack)

// Taunt that beats back a player who comes too close: four times both arms can hit for a moment, four times as
// thick as usual. Each time a living target within 220 units is forced into a hit reaction.
short sq_idx_Sepul_Susp_ClearAttack;
SCRIPT_SEQUENCE(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, "Sepul_Susp_ClearAttack", sq_idx_Sepul_Susp_ClearAttack) // FUNCTION: SHH 0x10a6d4d0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_ClearAttack) // FUNCTION: SHH 0x10a6d520
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sp_susp_taunt_V01";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_ClearAttack) // FUNCTION: SHH 0x10a6d560
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6db20
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a6db40


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(0, 18, -1), ) // FUNCTION: SHH 0x10a6db70
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(19, 19, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f); if (c.TargetHealth_GetPoints(0) > 0.0f && c.Target_DistanceWithin(220.0f, -1)) { c.BlendTarget("R2_Hit_High_Front_Up", 0, 10, 0, false, false); } c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 4.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 4.0f, 1.0f);) // FUNCTION: SHH 0x10a6db90





	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(20, 21, -1), ) // FUNCTION: SHH 0x10a6dd70
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(22, 22, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a6dd90


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(23, 39, -1), ) // FUNCTION: SHH 0x10a6de20
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(40, 40, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f); if (c.TargetHealth_GetPoints(0) > 0.0f && c.Target_DistanceWithin(220.0f, -1)) { c.BlendTarget("R2_Hit_High_Front_Left", 0, 10, 0, false, false); } c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 4.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 4.0f, 1.0f);) // FUNCTION: SHH 0x10a6de40





	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(40, 41, -1), ) // FUNCTION: SHH 0x10a6e020
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a6e040


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(43, 54, -1), ) // FUNCTION: SHH 0x10a6e0d0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(55, 55, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f); if (c.TargetHealth_GetPoints(0) > 0.0f && c.Target_DistanceWithin(220.0f, -1)) { c.BlendTarget("R2_Hit_High_Front_Right", 0, 10, 0, false, false); } c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 4.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 4.0f, 1.0f);) // FUNCTION: SHH 0x10a6e0f0





	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(56, 57, -1), ) // FUNCTION: SHH 0x10a6e2d0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(58, 58, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a6e2f0


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(59, 69, -1), ) // FUNCTION: SHH 0x10a6e380
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(70, 70, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f); if (c.TargetHealth_GetPoints(0) > 0.0f && c.Target_DistanceWithin(220.0f, -1)) { c.BlendTarget("R2_Hit_High_Front_Up", 0, 10, 0, false, false); } c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 4.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 4.0f, 1.0f);) // FUNCTION: SHH 0x10a6e3a0





	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(71, 72, -1), ) // FUNCTION: SHH 0x10a6e580
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(73, 73, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a6e5a0


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(74, -1, -1), ) // FUNCTION: SHH 0x10a6e630
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher) // FUNCTION: SHH 0x10a6e650

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_ClearAttack)







// Left punch of the upright Sepulcher. The arm can hit from frame 43 to 58, at twice its normal thickness, and
// the player can dodge roll left or right in ticks 14 to 38. Restarts the attack timer.
short sq_idx_Sepul_Upr_LeftPunch;
SCRIPT_SEQUENCE(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher, "Sepul_Upr_LeftPunch", sq_idx_Sepul_Upr_LeftPunch) // FUNCTION: SHH 0x10a6e680
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_LeftPunch) // FUNCTION: SHH 0x10a6e6d0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_leftpunch";
	m_speed = 0.85f;

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_LeftPunch) // FUNCTION: SHH 0x10a6e730
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6e910
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1); c.tAttackTimer = 0;) // FUNCTION: SHH 0x10a6e930



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(0, 42, -1), ) // FUNCTION: SHH 0x10a6e970
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(43, 43, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 2.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a6e990

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(44, 57, -1), ) // FUNCTION: SHH 0x10a6ea80
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(58, 58, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false);) // FUNCTION: SHH 0x10a6eaa0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(59, -1, -1), ) // FUNCTION: SHH 0x10a6eb10
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher) // FUNCTION: SHH 0x10a6eb30
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 37, 38, 23);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_LeftPunch)


// Right punch of the upright Sepulcher, with the same timing and dodges as the left one.
short sq_idx_Sepul_Upr_RightPunch;
SCRIPT_SEQUENCE(seq_Sepul_Upr_RightPunch, char_script_Sepulcher, "Sepul_Upr_RightPunch", sq_idx_Sepul_Upr_RightPunch) // FUNCTION: SHH 0x10a6eb70
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_RightPunch) // FUNCTION: SHH 0x10a6ebc0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_rightpunch";
	m_speed = 0.85f;

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_RightPunch) // FUNCTION: SHH 0x10a6ec20
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightPunch, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6ee00
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightPunch, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1); c.tAttackTimer = 0;) // FUNCTION: SHH 0x10a6ee20



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(0, 42, -1), ) // FUNCTION: SHH 0x10a6ee60
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(43, 43, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 2.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a6ee80

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(44, 57, -1), ) // FUNCTION: SHH 0x10a6ef70
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(58, 58, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a6ef90

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(59, -1, -1), ) // FUNCTION: SHH 0x10a6f000
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_RightPunch, char_script_Sepulcher) // FUNCTION: SHH 0x10a6f020
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 37, 38, 23);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_RightPunch)

// Backhand with the right arm while upright, with the arm's capsules at double size. It can hit from frame 38
// to 45, and the player can dodge right in ticks 21 to 37.
short sq_idx_Sepul_Upr_RightBackhand;
SCRIPT_SEQUENCE(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher, "Sepul_Upr_RightBackhand", sq_idx_Sepul_Upr_RightBackhand) // FUNCTION: SHH 0x10a6f060
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_RightBackhand) // FUNCTION: SHH 0x10a6f0b0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_rightbackhand";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_RightBackhand) // FUNCTION: SHH 0x10a6f100
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6f2e0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a6f300


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x10a6f330
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(38, 38, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 2.0f, 2.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 2.0f, 2.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 2.0f, 2.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 2.0f, 2.0f);) // FUNCTION: SHH 0x10a6f350

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(39, 44, -1), ) // FUNCTION: SHH 0x10a6f450
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a6f470

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(46, -1, -1), ) // FUNCTION: SHH 0x10a6f4e0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher) // FUNCTION: SHH 0x10a6f500
	c.Melee_OfferPerfectDefense("Dodge_R_Sepul", 36, 37, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_RightBackhand)


// Backhand with the left arm while upright, the mirror image of the right one. The player can dodge left.
short sq_idx_Sepul_Upr_LeftBackhand;
SCRIPT_SEQUENCE(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher, "Sepul_Upr_LeftBackhand", sq_idx_Sepul_Upr_LeftBackhand) // FUNCTION: SHH 0x10a6f540
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_LeftBackhand) // FUNCTION: SHH 0x10a6f590
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_leftbackhand";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_LeftBackhand) // FUNCTION: SHH 0x10a6f5e0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6f7c0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a6f7e0


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x10a6f810
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(38, 38, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 2.0f, 2.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 2.0f, 2.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 2.0f, 2.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 2.0f, 2.0f);) // FUNCTION: SHH 0x10a6f830

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(39, 44, -1), ) // FUNCTION: SHH 0x10a6f930
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false);) // FUNCTION: SHH 0x10a6f950

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(46, -1, -1), ) // FUNCTION: SHH 0x10a6f9c0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher) // FUNCTION: SHH 0x10a6f9e0
	c.Melee_OfferPerfectDefense("Dodge_L_Sepul", 36, 37, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_LeftBackhand)

// Swipe with the whole right arm, upper arm included. It can hit from frame 43 to 48, and the player can dodge
// left in ticks 23 to 39. Restarts the attack timer.
short sq_idx_Sepul_Upr_RightSwipe;
SCRIPT_SEQUENCE(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher, "Sepul_Upr_RightSwipe", sq_idx_Sepul_Upr_RightSwipe) // FUNCTION: SHH 0x10a6fa20
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_RightSwipe) // FUNCTION: SHH 0x10a6fa70
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_rightswipe";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_RightSwipe) // FUNCTION: SHH 0x10a6fac0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6fca0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1); c.tAttackTimer = 0;) // FUNCTION: SHH 0x10a6fcc0



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher, TFrameRangeCondition condition(0, 41, -1), ) // FUNCTION: SHH 0x10a6fd00
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher, TFrameRangeCondition condition(43, 43, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 1.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a6fd20


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher, TFrameRangeCondition condition(44, 47, -1), ) // FUNCTION: SHH 0x10a6fe30
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher, TFrameRangeCondition condition(48, 48, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArm, false);) // FUNCTION: SHH 0x10a6fe50


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher, TFrameRangeCondition condition(49, -1, -1), ) // FUNCTION: SHH 0x10a6fed0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher) // FUNCTION: SHH 0x10a6fef0
	c.Melee_OfferPerfectDefense("Dodge_L_Sepul", 38, 39, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_RightSwipe)

// Slams the left arm into the ground, where it stays stuck until frame 211. Attackers aim at that forearm
// meanwhile. Can hit once, in frames 38 to 42; the player can dodge left in ticks 14 to 35.
short sq_idx_Sepul_Upr_LeftSlam;
SCRIPT_SEQUENCE(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, "Sepul_Upr_LeftSlam", sq_idx_Sepul_Upr_LeftSlam) // FUNCTION: SHH 0x10a6ff30
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_LeftSlam) // FUNCTION: SHH 0x10a6ff80
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_leftslam";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_LeftSlam) // FUNCTION: SHH 0x10a6ffd0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a70340
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(s_idsHitWithSlam, c.stalkTarget);) // FUNCTION: SHH 0x10a70360
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a70390
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a703c0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x10a703e0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(38, 38, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a70400
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(39, 39, 0), ) // FUNCTION: SHH 0x10a704c0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(40, 40, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SmashImpact"), TIDStringLiteral("bind_leftHandThumb2")); c.SetTargetingBone("bind_leftForearmRoll1", -1);) // FUNCTION: SHH 0x10a704e0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(41, 41, 0), ) // FUNCTION: SHH 0x10a705e0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false);) // FUNCTION: SHH 0x10a70600
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(43, 210, -1), ) // FUNCTION: SHH 0x10a70660
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(211, 211, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SmashPullout"), TIDStringLiteral("bind_leftHandThumb2")); c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a70680
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(212, -1, -1), ) // FUNCTION: SHH 0x10a70780









SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher) // FUNCTION: SHH 0x10a707a0
	c.Melee_OfferPerfectDefense("Dodge_L_Sepul", 34, 35, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_LeftSlam)

// Slams the right arm into the ground, where it stays stuck until frame 211 as a target for attackers. Has the
// timing of the left slam, but the player dodges right.
short sq_idx_Sepul_Upr_RightSlam;
SCRIPT_SEQUENCE(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, "Sepul_Upr_RightSlam", sq_idx_Sepul_Upr_RightSlam) // FUNCTION: SHH 0x10a707e0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_RightSlam) // FUNCTION: SHH 0x10a70830
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_rightslam";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_RightSlam) // FUNCTION: SHH 0x10a70880
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a70bf0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(s_idsHitWithSlam, c.stalkTarget);) // FUNCTION: SHH 0x10a70c10
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a70c40
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a70c70
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x10a70c90
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(38, 38, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a70cb0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(39, 39, 0), ) // FUNCTION: SHH 0x10a70d70
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(40, 40, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SmashImpact"), TIDStringLiteral("bind_rightHandThumb2")); c.SetTargetingBone("bind_rightForearmRoll1", -1);) // FUNCTION: SHH 0x10a70d90
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(41, 41, 0), ) // FUNCTION: SHH 0x10a70e90
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a70eb0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(43, 210, -1), ) // FUNCTION: SHH 0x10a70f10
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(211, 211, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SmashPullout"), TIDStringLiteral("bind_rightHandThumb2")); c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a70f30
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(212, -1, -1), ) // FUNCTION: SHH 0x10a71030









SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_RightSlam, char_script_Sepulcher) // FUNCTION: SHH 0x10a71050
	c.Melee_OfferPerfectDefense("Dodge_R_Sepul", 34, 35, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_RightSlam)

// Smash with the left arm: the same as the left slam apart from the clip and the wound effects. The arm stays
// stuck in the ground until frame 211, as a target for attackers.
short sq_idx_Sepul_Upr_LeftSmash;
SCRIPT_SEQUENCE(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, "Sepul_Upr_LeftSmash", sq_idx_Sepul_Upr_LeftSmash) // FUNCTION: SHH 0x10a71090
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_LeftSmash) // FUNCTION: SHH 0x10a710e0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_leftsmash";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_LeftSmash) // FUNCTION: SHH 0x10a71130
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a714a0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(s_idsHitWithSlam, c.stalkTarget);) // FUNCTION: SHH 0x10a714c0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a714f0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a71520
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x10a71540
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(38, 38, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a71560
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(39, 39, 0), ) // FUNCTION: SHH 0x10a71620
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(40, 40, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SlamImpact"), TIDStringLiteral("bind_leftHandThumb2")); c.SetTargetingBone("bind_leftForearmRoll1", -1);) // FUNCTION: SHH 0x10a71640
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(41, 41, 0), ) // FUNCTION: SHH 0x10a71740
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false);) // FUNCTION: SHH 0x10a71760
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(43, 210, -1), ) // FUNCTION: SHH 0x10a717c0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(211, 211, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SlamPullout"), TIDStringLiteral("bind_leftHandThumb2")); c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a717e0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(212, -1, -1), ) // FUNCTION: SHH 0x10a718e0









SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher) // FUNCTION: SHH 0x10a71900
	c.Melee_OfferPerfectDefense("Dodge_L_Sepul", 34, 35, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_LeftSmash)

// Smash with the right arm: the same as the right slam apart from the clip and the wound effects. The arm stays
// stuck in the ground until frame 211, as a target for attackers.
short sq_idx_Sepul_Upr_RightSmash;
SCRIPT_SEQUENCE(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, "Sepul_Upr_RightSmash", sq_idx_Sepul_Upr_RightSmash) // FUNCTION: SHH 0x10a71940
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_RightSmash) // FUNCTION: SHH 0x10a71990
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_rightsmash";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_RightSmash) // FUNCTION: SHH 0x10a719e0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a71d50
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(s_idsHitWithSlam, c.stalkTarget);) // FUNCTION: SHH 0x10a71d70
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a71da0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a71dd0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x10a71df0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(38, 38, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a71e10
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(39, 39, 0), ) // FUNCTION: SHH 0x10a71ed0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(40, 40, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SlamImpact"), TIDStringLiteral("bind_rightHandThumb2")); c.SetTargetingBone("bind_rightForearmRoll1", -1);) // FUNCTION: SHH 0x10a71ef0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(41, 41, 0), ) // FUNCTION: SHH 0x10a71ff0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a72010
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(43, 210, -1), ) // FUNCTION: SHH 0x10a72070
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(211, 211, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SlamPullout"), TIDStringLiteral("bind_rightHandThumb2")); c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a72090
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(212, -1, -1), ) // FUNCTION: SHH 0x10a72190









SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_RightSmash, char_script_Sepulcher) // FUNCTION: SHH 0x10a721b0
	c.Melee_OfferPerfectDefense("Dodge_R_Sepul", 34, 35, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_RightSmash)
