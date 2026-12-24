// SHV_Needler_SeqAttk.cpp
#include "SHV_NeedlerCharacter.h"
#include "AutoGenCharSeq.h"
#include "AIBrain.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"






// Stab with the left leg blade, which can hit from tick 34 to 40. The clip almost stands still just before the
// stab, and the target can dodge from tick 17 to 25. The left foot cannot be hit after the stab until the clip
// ends.
short sq_idx_Needler_LegL_Stab;
SCRIPT_SEQUENCE(seq_Needler_LegL_Stab, char_script_Needler, "Needler_LegL_Stab", sq_idx_Needler_LegL_Stab) // FUNCTION: SHH 0x109f98b0

SCRIPT_SEQUENCE_INIT(seq_Needler_LegL_Stab) // FUNCTION: SHH 0x109f9900
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_LegL_Stab";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Needler_LegL_Stab) // FUNCTION: SHH 0x109f9940
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109f9da0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x109f9dc0


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableAllDefensive(true);) // FUNCTION: SHH 0x109f9df0


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109f9e10


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(0, 18, -1), c.Anim_SetSpeed(2.5f, 0);) // FUNCTION: SHH 0x109f9e40

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(19, 23, -1), c.Anim_SetSpeed(0.4f, 0);) // FUNCTION: SHH 0x109f9e70

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(24, 25, -1), c.Anim_SetSpeed(0.15f, 0);) // FUNCTION: SHH 0x109f9ea0

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(26, 33, -1), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109f9ed0

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(34, 34, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftFoot, 0.25f, 0.5f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftBlade, 0.25f, 0.5f); c.AI_GetBrain().Add_Confidence(10.0f);) // FUNCTION: SHH 0x109f9f00


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(35, 39, -1), ) // FUNCTION: SHH 0x109f9fb0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(40, 40, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftFoot); c.FX_CreateDecal("NDL_GroundImpact", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftBlade_end"), 0.0f, -30.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x109f9fd0


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(41, 52, -1),
		c.Coll_EnableDefensive(c.m_capsule_Dbind_leftFoot, false);
		c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x109fa1a0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(53, 53, 0), c.Anim_SetSpeed(0.1f, 0);) // FUNCTION: SHH 0x109fa1e0

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(54, 55, -1), ) // FUNCTION: SHH 0x109fa210
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(56, 56, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109fa230


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(57, -1, -1), ) // FUNCTION: SHH 0x109fa260
SCRIPT_SEQUENCE_TICK(seq_Needler_LegL_Stab, char_script_Needler) // FUNCTION: SHH 0x109fa280
	c.Melee_OfferPerfectDefense("Dodge_R", 25, 25, 8);
	if (c.Anim_GetTick(0) < 34)
	{
		c.tTicksSpentInSeq++;
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Needler_LegL_Stab)


// Swipe with the right leg blade, which can hit from tick 28 to 39. The target can dodge from tick 3 to 18.
short sq_idx_Needler_LegR_Swipe;
SCRIPT_SEQUENCE(seq_Needler_LegR_Swipe, char_script_Needler, "Needler_LegR_Swipe", sq_idx_Needler_LegR_Swipe) // FUNCTION: SHH 0x109fa2e0

SCRIPT_SEQUENCE_INIT(seq_Needler_LegR_Swipe) // FUNCTION: SHH 0x109fa330
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_LegR_Swipe";

SCRIPT_SEQUENCE_EVENTS(seq_Needler_LegR_Swipe) // FUNCTION: SHH 0x109fa360
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fa770
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; c.Anim_SetSpeed(0.8f, 0);) // FUNCTION: SHH 0x109fa790



	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableAllDefensive(true);) // FUNCTION: SHH 0x109fa7d0


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fa7f0


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x109fa820
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(9, 9, 0), c.Anim_SetSpeed(0.35f, 0);) // FUNCTION: SHH 0x109fa840

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(10, 15, -1), ) // FUNCTION: SHH 0x109fa870
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(16, 16, 0), c.Anim_SetSpeed(0.8f, 0);) // FUNCTION: SHH 0x109fa890

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x109fa8c0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(20, 20, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109fa8e0

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(21, 27, -1), ) // FUNCTION: SHH 0x109fa910
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(28, 28, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 0.25f, 0.5f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightBlade, 0.25f, 0.5f); c.AI_GetBrain().Add_Confidence(10.0f);) // FUNCTION: SHH 0x109fa930


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(29, 38, -1), ) // FUNCTION: SHH 0x109fa9e0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(39, 39, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightFoot); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, false);) // FUNCTION: SHH 0x109faa00







	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x109faa90
SCRIPT_SEQUENCE_TICK(seq_Needler_LegR_Swipe, char_script_Needler) // FUNCTION: SHH 0x109faab0
	c.Melee_OfferPerfectDefense("Dodge_L", 18, 18, 15); if (c.Anim_GetTick(0) < 29) { c.tTicksSpentInSeq++; }



SCRIPT_SEQUENCE_INSTANCE(seq_Needler_LegR_Swipe)


// Quick strike to the left side with the left leg blade, which can hit from tick 15 to 19.
short sq_idx_Needler_LegL_AttackL;
SCRIPT_SEQUENCE(seq_Needler_LegL_AttackL, char_script_Needler, "Needler_LegL_AttackL", sq_idx_Needler_LegL_AttackL) // FUNCTION: SHH 0x109fab10

SCRIPT_SEQUENCE_INIT(seq_Needler_LegL_AttackL) // FUNCTION: SHH 0x109fab60
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_LegL_AttackL";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Needler_LegL_AttackL) // FUNCTION: SHH 0x109faba0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fae30
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fae50


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TFrameRangeCondition condition(0, 9, -1), ) // FUNCTION: SHH 0x109fae80
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TFrameRangeCondition condition(10, 10, 0), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x109faea0

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TFrameRangeCondition condition(11, 14, -1), ) // FUNCTION: SHH 0x109faed0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftFoot, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftBlade, 1.0f, 1.0f);) // FUNCTION: SHH 0x109faef0

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TFrameRangeCondition condition(16, 18, -1), ) // FUNCTION: SHH 0x109faf70
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TFrameRangeCondition condition(19, 19, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftFoot);) // FUNCTION: SHH 0x109faf90

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TFrameRangeCondition condition(20, -1, -1), ) // FUNCTION: SHH 0x109fb000
SCRIPT_SEQUENCE_TICK(seq_Needler_LegL_AttackL, char_script_Needler) // FUNCTION: SHH 0x109fb020
	c.Melee_OfferPerfectDefense("Dodge_B", 10, 10, 10);

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_LegL_AttackL)


// Quick strike to the right side with the right leg blade, which can hit from tick 15 to 19.
short sq_idx_Needler_LegR_AttackR;
SCRIPT_SEQUENCE(seq_Needler_LegR_AttackR, char_script_Needler, "Needler_LegR_AttackR", sq_idx_Needler_LegR_AttackR) // FUNCTION: SHH 0x109fb060

SCRIPT_SEQUENCE_INIT(seq_Needler_LegR_AttackR) // FUNCTION: SHH 0x109fb0b0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_LegR_AttackR";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Needler_LegR_AttackR) // FUNCTION: SHH 0x109fb0f0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fb380
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fb3a0


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TFrameRangeCondition condition(0, 9, -1), ) // FUNCTION: SHH 0x109fb3d0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TFrameRangeCondition condition(10, 10, 0), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x109fb3f0

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TFrameRangeCondition condition(11, 14, -1), ) // FUNCTION: SHH 0x109fb420
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightBlade, 1.0f, 1.0f);) // FUNCTION: SHH 0x109fb440

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TFrameRangeCondition condition(16, 19, -1), ) // FUNCTION: SHH 0x109fb4c0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TFrameRangeCondition condition(19, 19, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightFoot);) // FUNCTION: SHH 0x109fb4e0

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TFrameRangeCondition condition(20, -1, -1), ) // FUNCTION: SHH 0x109fb550
SCRIPT_SEQUENCE_TICK(seq_Needler_LegR_AttackR, char_script_Needler) // FUNCTION: SHH 0x109fb570
	c.Melee_OfferPerfectDefense("Dodge_B", 10, 10, 10);

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_LegR_AttackR)

// The Needler rears up for its heavy attack, which follows at the end. From tick 45 on its blades cannot be
// hit, and the target may dodge with a roll from tick 32 to 52.
short sq_idx_NDL_HeavyLegAtk_Start;
SCRIPT_SEQUENCE(seq_NDL_HeavyLegAtk_Start, char_script_Needler, "NDL_HeavyLegAtk_Start", sq_idx_NDL_HeavyLegAtk_Start) // FUNCTION: SHH 0x109fb5b0

SCRIPT_SEQUENCE_INIT(seq_NDL_HeavyLegAtk_Start) // FUNCTION: SHH 0x109fb600
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Attk_Antic";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_HeavyLegAtk_Start) // FUNCTION: SHH 0x109fb640
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk_Start, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fb780
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk_Start, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_HeavyLegAtk, 0, 10, false);) // FUNCTION: SHH 0x109fb7a0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk_Start, char_script_Needler, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x109fb7d0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk_Start, char_script_Needler, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, false);) // FUNCTION: SHH 0x109fb7f0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk_Start, char_script_Needler, TFrameRangeCondition condition(46, -1, -1), ) // FUNCTION: SHH 0x109fb830
SCRIPT_SEQUENCE_TICK(seq_NDL_HeavyLegAtk_Start, char_script_Needler) // FUNCTION: SHH 0x109fb850
	c.Melee_OfferPerfectDefense("DodgeRoll_R", 47, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_HeavyLegAtk_Start)


// The Needler walks forward reared up, then makes its heavy leg attack.
short sq_idx_NDL_HeavyLegAtk_Walk;
SCRIPT_SEQUENCE(seq_NDL_HeavyLegAtk_Walk, char_script_Needler, "NDL_HeavyLegAtk_Walk", sq_idx_NDL_HeavyLegAtk_Walk) // FUNCTION: SHH 0x109fb890

SCRIPT_SEQUENCE_INIT(seq_NDL_HeavyLegAtk_Walk) // FUNCTION: SHH 0x109fb8e0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Attk_Walk";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_HeavyLegAtk_Walk) // FUNCTION: SHH 0x109fb920
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk_Walk, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fb9c0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk_Walk, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_HeavyLegAtk, 0, 10, false);) // FUNCTION: SHH 0x109fb9e0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk_Walk, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109fba10
SCRIPT_SEQUENCE_TICK(seq_NDL_HeavyLegAtk_Walk, char_script_Needler) // FUNCTION: SHH 0x109fba30

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_HeavyLegAtk_Walk)

// Heavy attack with both leg blades: the right one can hit from tick 17 to 21, the left one from tick 21 to 25.
// The world bounds of the blades are gone until tick 115.
short sq_idx_NDL_HeavyLegAtk;
SCRIPT_SEQUENCE(seq_NDL_HeavyLegAtk, char_script_Needler, "NDL_HeavyLegAtk", sq_idx_NDL_HeavyLegAtk) // FUNCTION: SHH 0x109fba60

SCRIPT_SEQUENCE_INIT(seq_NDL_HeavyLegAtk) // FUNCTION: SHH 0x109fbab0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Leg_Hvy_Attk";

SCRIPT_SEQUENCE_EVENTS(seq_NDL_HeavyLegAtk) // FUNCTION: SHH 0x109fbae0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fbf90
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_SetSpeed(0.35f, 0); c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, false); c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x109fbfb0





	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, true); c.AddBoundToWorld(c.m_leftBladeBoundHandle); c.AddBoundToWorld(c.m_rightBladeBoundHandle);) // FUNCTION: SHH 0x109fc020





	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fc090


	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(0, 6, -1), ) // FUNCTION: SHH 0x109fc0c0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(7, 7, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109fc0e0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(8, 16, -1), ) // FUNCTION: SHH 0x109fc110
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(17, 17, 0), c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle); c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 0.25f, 0.5f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightBlade, 0.25f, 0.5f);) // FUNCTION: SHH 0x109fc130



	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(18, 19, -1), ) // FUNCTION: SHH 0x109fc200
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(20, 20, 0), c.FX_CreateDecal("NDL_GroundImpact", TAttachmentInfo(c.GetMyID(), TIDString("bind_rightBlade_end"), 0.0f, 30.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x109fc220

	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(21, 21, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightFoot); c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftFoot, 0.25f, 0.5f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftBlade, 0.25f, 0.5f);) // FUNCTION: SHH 0x109fc390



	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(22, 23, -1), ) // FUNCTION: SHH 0x109fc480
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(24, 24, 0), c.FX_CreateDecal("NDL_GroundImpact", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftBlade_end"), 0.0f, -30.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x109fc4a0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(25, 25, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftFoot);) // FUNCTION: SHH 0x109fc610

	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(26, 114, -1), ) // FUNCTION: SHH 0x109fc680
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(115, 115, 0), c.AddBoundToWorld(c.m_leftBladeBoundHandle); c.AddBoundToWorld(c.m_rightBladeBoundHandle);) // FUNCTION: SHH 0x109fc6a0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(116, -1, -1), ) // FUNCTION: SHH 0x109fc6e0
SCRIPT_SEQUENCE_TICK(seq_NDL_HeavyLegAtk, char_script_Needler) // FUNCTION: SHH 0x109fc700
	c.Melee_OfferPerfectDefense("DodgeRoll_R", 7, -1, 0);



SCRIPT_SEQUENCE_INSTANCE(seq_NDL_HeavyLegAtk)







// The Needler rears up and then walks at its target with NDL_Kill_Order_Walk.
short sq_idx_NDL_RaiseUp;
SCRIPT_SEQUENCE(seq_NDL_RaiseUp, char_script_Needler, "NDL_RaiseUp", sq_idx_NDL_RaiseUp) // FUNCTION: SHH 0x109fc740

SCRIPT_SEQUENCE_INIT(seq_NDL_RaiseUp) // FUNCTION: SHH 0x109fc790
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Attk_Antic";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_RaiseUp) // FUNCTION: SHH 0x109fc7d0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_RaiseUp, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fc870
	SCRIPT_SEQUENCE_EVENT(seq_NDL_RaiseUp, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Kill_Order_Walk, 0, 10, true);) // FUNCTION: SHH 0x109fc890


	SCRIPT_SEQUENCE_EVENT(seq_NDL_RaiseUp, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109fc8c0
SCRIPT_SEQUENCE_TICK(seq_NDL_RaiseUp, char_script_Needler) // FUNCTION: SHH 0x109fc8e0


SCRIPT_SEQUENCE_INSTANCE(seq_NDL_RaiseUp)

// Reared-up walk at the target, in turns with NDL_Kill_Order_Walk2, which is the same. Within 100 units it may
// lead to NDL_BackLeg_Stab. Ends when the target is no longer in front.
short sq_idx_NDL_Kill_Order_Walk;
SCRIPT_SEQUENCE(seq_NDL_Kill_Order_Walk, char_script_Needler, "NDL_Kill_Order_Walk", sq_idx_NDL_Kill_Order_Walk) // FUNCTION: SHH 0x109fc910

SCRIPT_SEQUENCE_INIT(seq_NDL_Kill_Order_Walk) // FUNCTION: SHH 0x109fc960
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_run);


	m_animName = "NDL_Attk_Walk";
	m_speed = 1.2f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Kill_Order_Walk) // FUNCTION: SHH 0x109fc9b0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Order_Walk, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fca50
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Order_Walk, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Kill_Order_Walk2, 0, 10, false);) // FUNCTION: SHH 0x109fca70


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Order_Walk, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109fcaa0
SCRIPT_SEQUENCE_TICK(seq_NDL_Kill_Order_Walk, char_script_Needler) // FUNCTION: SHH 0x109fcac0
	if (!c.TargetInFOV(180.0f, 0, false, c.stalkTarget)) { c.BlendFromCommittedState(-1, -1); } else { if (c.Target_DistanceWithin(100.0f, -1)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_NDL_BackLeg_Stab, 0, 10, false, 24); } }






SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Kill_Order_Walk)


// Second half of the endless reared-up walk. Works exactly like NDL_Kill_Order_Walk and leads back to it.
short sq_idx_NDL_Kill_Order_Walk2;
SCRIPT_SEQUENCE(seq_NDL_Kill_Order_Walk2, char_script_Needler, "NDL_Kill_Order_Walk2", sq_idx_NDL_Kill_Order_Walk2) // FUNCTION: SHH 0x109fcb60

SCRIPT_SEQUENCE_INIT(seq_NDL_Kill_Order_Walk2) // FUNCTION: SHH 0x109fcbb0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_run);


	m_animName = "NDL_Attk_Walk";
	m_speed = 1.2f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Kill_Order_Walk2) // FUNCTION: SHH 0x109fcc00
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Order_Walk2, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fcca0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Order_Walk2, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Kill_Order_Walk, 0, 10, false);) // FUNCTION: SHH 0x109fccc0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Order_Walk2, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109fccf0
SCRIPT_SEQUENCE_TICK(seq_NDL_Kill_Order_Walk2, char_script_Needler) // FUNCTION: SHH 0x109fcd10
	if (!c.TargetInFOV(180.0f, 0, false, c.stalkTarget)) { c.BlendFromCommittedState(-1, -1); } else { if (c.Target_DistanceWithin(100.0f, -1)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_NDL_BackLeg_Stab, 0, 10, false, 24); } }






SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Kill_Order_Walk2)


// Stab out of the reared-up walk. The right hand can hit from tick 38 to 46.
short sq_idx_NDL_BackLeg_Stab;
SCRIPT_SEQUENCE(seq_NDL_BackLeg_Stab, char_script_Needler, "NDL_BackLeg_Stab", sq_idx_NDL_BackLeg_Stab) // FUNCTION: SHH 0x109fcdb0

SCRIPT_SEQUENCE_INIT(seq_NDL_BackLeg_Stab) // FUNCTION: SHH 0x109fce00
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ndl_armr_stab";
	m_speed = 1.2f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_BackLeg_Stab) // FUNCTION: SHH 0x109fce40
	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fd060

	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x109fd080
	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false);) // FUNCTION: SHH 0x109fd0a0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fd0d0



	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x109fd100
	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TFrameRangeCondition condition(38, 38, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true);) // FUNCTION: SHH 0x109fd120

	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TFrameRangeCondition condition(39, 45, -1), ) // FUNCTION: SHH 0x109fd150
	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TFrameRangeCondition condition(46, 46, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false);) // FUNCTION: SHH 0x109fd170


	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TFrameRangeCondition condition(47, -1, -1), ) // FUNCTION: SHH 0x109fd1a0
SCRIPT_SEQUENCE_TICK(seq_NDL_BackLeg_Stab, char_script_Needler) // FUNCTION: SHH 0x109fd1c0
	c.Melee_OfferPerfectDefense("DodgeRoll_R", 7, -1, 0);



SCRIPT_SEQUENCE_INSTANCE(seq_NDL_BackLeg_Stab)



// The Needler rears up before its leap forward, NDL_LeapF_Attack. Started by the script "LeapForward".
short sq_idx_NDL_LeapF_Start;
SCRIPT_SEQUENCE(seq_NDL_LeapF_Start, char_script_Needler, "NDL_LeapF_Start", sq_idx_NDL_LeapF_Start) // FUNCTION: SHH 0x109fd200

SCRIPT_SEQUENCE_INIT(seq_NDL_LeapF_Start) // FUNCTION: SHH 0x109fd250
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Attk_Antic";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_LeapF_Start) // FUNCTION: SHH 0x109fd290
	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Start, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fd330
	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Start, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_LeapF_Attack, 0, 10, true);) // FUNCTION: SHH 0x109fd350


	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Start, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109fd380
SCRIPT_SEQUENCE_TICK(seq_NDL_LeapF_Start, char_script_Needler) // FUNCTION: SHH 0x109fd3a0


SCRIPT_SEQUENCE_INSTANCE(seq_NDL_LeapF_Start)

// Leap forward. It only changes whether the blades can be hit, never whether they hit, so it does no damage.
short sq_idx_NDL_LeapF_Attack;
SCRIPT_SEQUENCE(seq_NDL_LeapF_Attack, char_script_Needler, "NDL_LeapF_Attack", sq_idx_NDL_LeapF_Attack) // FUNCTION: SHH 0x109fd3d0

SCRIPT_SEQUENCE_INIT(seq_NDL_LeapF_Attack) // FUNCTION: SHH 0x109fd420
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Ndl_leg_ram";
	m_speed = 1.2f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_LeapF_Attack) // FUNCTION: SHH 0x109fd460
	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fd6e0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x109fd700
	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, false);) // FUNCTION: SHH 0x109fd720



	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fd760



	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TFrameRangeCondition condition(0, 3, -1), c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fd790

	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TFrameRangeCondition condition(4, 4, 0), c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, true); c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fd7d0



	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TFrameRangeCondition condition(5, 10, -1), c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fd830

	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TFrameRangeCondition condition(11, 11, 0), c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, false); c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fd870



	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TFrameRangeCondition condition(12, 20, -1), c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fd8d0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x109fd910
SCRIPT_SEQUENCE_TICK(seq_NDL_LeapF_Attack, char_script_Needler) // FUNCTION: SHH 0x109fd930
	c.Melee_OfferPerfectDefense("DodgeRoll_R", 7, -1, 0);



SCRIPT_SEQUENCE_INSTANCE(seq_NDL_LeapF_Attack)


// The Needler rears up before the leap NDL_Kill_LeapF. Started by the script "KillOrder".
short sq_idx_NDL_Kill_Start;
SCRIPT_SEQUENCE(seq_NDL_Kill_Start, char_script_Needler, "NDL_Kill_Start", sq_idx_NDL_Kill_Start) // FUNCTION: SHH 0x109fd970

SCRIPT_SEQUENCE_INIT(seq_NDL_Kill_Start) // FUNCTION: SHH 0x109fd9c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Attk_Antic";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Kill_Start) // FUNCTION: SHH 0x109fda00
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Start, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fdaa0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Start, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Kill_LeapF, 0, 10, true);) // FUNCTION: SHH 0x109fdac0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Start, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109fdaf0
SCRIPT_SEQUENCE_TICK(seq_NDL_Kill_Start, char_script_Needler) // FUNCTION: SHH 0x109fdb10


SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Kill_Start)

// Same leap as NDL_LeapF_Attack, also without damage, but the reared-up walk at the target follows.
short sq_idx_NDL_Kill_LeapF;
SCRIPT_SEQUENCE(seq_NDL_Kill_LeapF, char_script_Needler, "NDL_Kill_LeapF", sq_idx_NDL_Kill_LeapF) // FUNCTION: SHH 0x109fdb40

SCRIPT_SEQUENCE_INIT(seq_NDL_Kill_LeapF) // FUNCTION: SHH 0x109fdb90
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Ndl_leg_ram";
	m_speed = 1.2f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Kill_LeapF) // FUNCTION: SHH 0x109fdbd0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fde50

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x109fde70
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, false);) // FUNCTION: SHH 0x109fde90



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Kill_Order_Walk, 0, 10, true);) // FUNCTION: SHH 0x109fded0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TFrameRangeCondition condition(0, 3, -1), c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fdf00

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TFrameRangeCondition condition(4, 4, 0), c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, true); c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fdf40



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TFrameRangeCondition condition(5, 10, -1), c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fdfa0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TFrameRangeCondition condition(11, 11, 0), c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, false); c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fdfe0



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TFrameRangeCondition condition(12, 20, -1), c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fe040

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x109fe080
SCRIPT_SEQUENCE_TICK(seq_NDL_Kill_LeapF, char_script_Needler) // FUNCTION: SHH 0x109fe0a0
	c.Melee_OfferPerfectDefense("DodgeRoll_R", 7, -1, 0);



SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Kill_LeapF)






// The Needler hangs from the ceiling and lets go at tick 23. If the ceiling button is not held before that, it
// stays up in its idle clip. Back in its ground form, it returns to the normal state.
short sq_idx_Needler_Ceil_Drop;
SCRIPT_SEQUENCE(seq_Needler_Ceil_Drop, char_script_Needler, "Needler_Ceil_Drop", sq_idx_Needler_Ceil_Drop) // FUNCTION: SHH 0x109fe0e0

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_Drop) // FUNCTION: SHH 0x109fe130
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Ceil_Idle";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_Drop) // FUNCTION: SHH 0x109fe180
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Drop, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fe2e0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Drop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bAllowCeilingBoundToggle = false;) // FUNCTION: SHH 0x109fe300
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Drop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fe320


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Drop, char_script_Needler, TFrameRangeCondition condition(0, 22, -1), if (c.bCylinderIsInverted && c.giCommand_On(34, 0) <= 0) { c.Blend(sq_idx_Needler_Ceil_Idle, 0, 10, false); }) // FUNCTION: SHH 0x109fe350


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Drop, char_script_Needler, TFrameRangeCondition condition(23, 23, 0),
		c.EnableNormalGravity(true);
		c.bInvertedGravityDebug = false;) // FUNCTION: SHH 0x109fe3a0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Drop, char_script_Needler, TFrameRangeCondition condition(24, -1, -1), ) // FUNCTION: SHH 0x109fe3d0
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_Drop, char_script_Needler) // FUNCTION: SHH 0x109fe3f0
	if (c.bCylinderIsInverted) { c.bAllowCeilingBoundToggle = true; } else { c.bAllowCeilingBoundToggle = false; c.BlendFromCommittedState(-1, -1); }







SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_Drop)

// The Needler drops from the ceiling onto its target. It lets go at tick 14, and its right leg blade can hit
// from tick 26 to 34. A player can call the drop off before tick 14 by letting go of the button.
short sq_idx_Needler_Ceil_Attk;
SCRIPT_SEQUENCE(seq_Needler_Ceil_Attk, char_script_Needler, "Needler_Ceil_Attk", sq_idx_Needler_Ceil_Attk) // FUNCTION: SHH 0x109fe450

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_Attk) // FUNCTION: SHH 0x109fe4a0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NDL_ceiling_attack";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_Attk) // FUNCTION: SHH 0x109fe4f0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fe7c0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Phys_AddVeloc(0.0f, 0.0f, 150.0f);

		c.SetStickToGround(false);) // FUNCTION: SHH 0x109fe7e0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fe820


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SetStickToGround(true);) // FUNCTION: SHH 0x109fe850


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TFrameRangeCondition condition(0, 13, -1), if (c.Player_Controlled() && c.giCommand_On(34, 0) <= 0 && c.bCylinderIsInverted) { c.Blend(sq_idx_Needler_Ceil_Idle, 0, 10, false); }) // FUNCTION: SHH 0x109fe870


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TFrameRangeCondition condition(14, 14, 0),
		c.EnableNormalGravity(true);
		c.SetStickToGround(false);
		c.bInvertedGravityDebug = false;) // FUNCTION: SHH 0x109fe8d0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TFrameRangeCondition condition(15, 25, -1), ) // FUNCTION: SHH 0x109fe910
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TFrameRangeCondition condition(26, 26, 0), c.CurSequence_SetCategory(_sqcat_ceiling, false, -1); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightBlade, 1.0f, 1.0f);) // FUNCTION: SHH 0x109fe930


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TFrameRangeCondition condition(27, 33, -1), ) // FUNCTION: SHH 0x109fe9c0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TFrameRangeCondition condition(34, 34, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightFoot);) // FUNCTION: SHH 0x109fe9e0


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TFrameRangeCondition condition(35, -1, -1), ) // FUNCTION: SHH 0x109fea50
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_Attk, char_script_Needler) // FUNCTION: SHH 0x109fea70
	c.Melee_OfferPerfectDefense("DodgeRoll_B", 18, -1, 15);
	c.rNDLDistanceToGround = c.DistToGroundOffset(0.0f, 0.0f, -10.0f, 400.0f, false, 0);
	int iCurTick = c.Anim_GetTick(0);
	if (iCurTick >= 34)
	{
		if (c.bCylinderIsInverted)
		{
			c.bAllowCeilingBoundToggle = true;
		}
		else
		{
			c.bAllowCeilingBoundToggle = false;
			c.BlendFromCommittedState(-1, -1);
		}
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_Attk)






// Attempt to grab the target with the left leg, which can hit from tick 33 to 40. Tick 33 also sets the AI's
// aggression to level 1, too low for another grab, and its confidence to 100.
short sq_idx_NDL_Grab_Attempt;
SCRIPT_SEQUENCE(seq_NDL_Grab_Attempt, char_script_Needler, "NDL_Grab_Attempt", sq_idx_NDL_Grab_Attempt) // FUNCTION: SHH 0x109feb30

SCRIPT_SEQUENCE_INIT(seq_NDL_Grab_Attempt) // FUNCTION: SHH 0x109feb80
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Grapple_Attempt";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Grab_Attempt) // FUNCTION: SHH 0x109febc0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Grab_Attempt, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109feda0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Grab_Attempt, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fedc0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Grab_Attempt, char_script_Needler, TFrameRangeCondition condition(0, 32, -1), ) // FUNCTION: SHH 0x109fedf0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Grab_Attempt, char_script_Needler, TFrameRangeCondition condition(33, 33, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftFoot, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftBlade, 1.0f, 1.0f); c.AI_GetBrain().Set_AggressionLevel((EAIAggressionLevel)1); c.AI_GetBrain().Set_Confidence(100.0f);) // FUNCTION: SHH 0x109fee10





	SCRIPT_SEQUENCE_EVENT(seq_NDL_Grab_Attempt, char_script_Needler, TFrameRangeCondition condition(34, 39, -1), ) // FUNCTION: SHH 0x109feec0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Grab_Attempt, char_script_Needler, TFrameRangeCondition condition(40, 40, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftFoot);) // FUNCTION: SHH 0x109feee0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Grab_Attempt, char_script_Needler, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x109fef50
SCRIPT_SEQUENCE_TICK(seq_NDL_Grab_Attempt, char_script_Needler) // FUNCTION: SHH 0x109fef70
	c.Melee_OfferPerfectDefense("Dodge_L", 23, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Grab_Attempt)

// The Needler has caught its victim. Starts the victim's half of the grab, and at the end the struggle for
// both.
short sq_idx_GA_NDL_Grab_Connect;
SCRIPT_SEQUENCE(seq_GA_NDL_Grab_Connect, char_script_Needler, "GA_NDL_Grab_Connect", sq_idx_GA_NDL_Grab_Connect) // FUNCTION: SHH 0x109fefb0
SCRIPT_SEQUENCE_INIT(seq_GA_NDL_Grab_Connect) // FUNCTION: SHH 0x109ff000
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "GA_NDL_Grapple_Grab";

SCRIPT_SEQUENCE_EVENTS(seq_GA_NDL_Grab_Connect) // FUNCTION: SHH 0x109ff030
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Connect, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109ff0f0
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Connect, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Grapple_Grab(true, false, false);

		c.Target_Trans("GR_NDL_Grab_Connect", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x109ff110
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Connect, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Blend(sq_idx_GA_NDL_Grab_Struggle, 0, 10, false);


		c.Target_Trans("GR_NDL_Grab_Struggle", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x109ff160
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Connect, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ff1b0
SCRIPT_SEQUENCE_TICK(seq_GA_NDL_Grab_Connect, char_script_Needler) // FUNCTION: SHH 0x109ff1d0

SCRIPT_SEQUENCE_INSTANCE(seq_GA_NDL_Grab_Connect)

// The Needler's half of the struggle, in slow motion. The victim's half decides how it goes on: with
// NDL_Grab_Win or NDL_Grab_Fail.
short sq_idx_GA_NDL_Grab_Struggle;
SCRIPT_SEQUENCE(seq_GA_NDL_Grab_Struggle, char_script_Needler, "GA_NDL_Grab_Struggle", sq_idx_GA_NDL_Grab_Struggle) // FUNCTION: SHH 0x109ff200
SCRIPT_SEQUENCE_INIT(seq_GA_NDL_Grab_Struggle) // FUNCTION: SHH 0x109ff250
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "GA_NDL_Grapple_Struggle";
	m_speed = 0.3f;

SCRIPT_SEQUENCE_EVENTS(seq_GA_NDL_Grab_Struggle) // FUNCTION: SHH 0x109ff290


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Struggle, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109ff330
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Struggle, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109ff350


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Struggle, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ff380
SCRIPT_SEQUENCE_TICK(seq_GA_NDL_Grab_Struggle, char_script_Needler) // FUNCTION: SHH 0x109ff3a0

SCRIPT_SEQUENCE_INSTANCE(seq_GA_NDL_Grab_Struggle)

// The victim breaks free from the Needler's grab, which leaves the Needler stunned for a while. Its right foot
// cannot be hit until the clip ends.
short sq_idx_GA_NDL_Grab_Fail;
SCRIPT_SEQUENCE(seq_GA_NDL_Grab_Fail, char_script_Needler, "GA_NDL_Grab_Fail", sq_idx_GA_NDL_Grab_Fail) // FUNCTION: SHH 0x109ff3d0
SCRIPT_SEQUENCE_INIT(seq_GA_NDL_Grab_Fail) // FUNCTION: SHH 0x109ff420
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "GA_NDL_Grapple_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_GA_NDL_Grab_Fail) // FUNCTION: SHH 0x109ff460
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109ff680
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Coll_EnableDefensive(c.m_capsule_Dbind_rightFoot, false);) // FUNCTION: SHH 0x109ff6a0


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableAllDefensive(true);) // FUNCTION: SHH 0x109ff6d0


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Needler_Idle_TempStun, 0, 30, false);) // FUNCTION: SHH 0x109ff6f0


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TFrameRangeCondition condition(0, 59, -1), ) // FUNCTION: SHH 0x109ff720
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TFrameRangeCondition condition(60, 60, 0), c.Anim_SetSpeed(0.4f, 0);) // FUNCTION: SHH 0x109ff740

	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TFrameRangeCondition condition(61, 79, -1), ) // FUNCTION: SHH 0x109ff770
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TFrameRangeCondition condition(80, 80, 0), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x109ff790

	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TFrameRangeCondition condition(81, -1, -1), ) // FUNCTION: SHH 0x109ff7c0
SCRIPT_SEQUENCE_TICK(seq_GA_NDL_Grab_Fail, char_script_Needler) // FUNCTION: SHH 0x109ff7e0

SCRIPT_SEQUENCE_INSTANCE(seq_GA_NDL_Grab_Fail)


// The Needler wins the struggle; the victim's half does the damage. Returns to the normal state at the end.
short sq_idx_GA_NDL_Grab_Win;
SCRIPT_SEQUENCE(seq_GA_NDL_Grab_Win, char_script_Needler, "GA_NDL_Grab_Win", sq_idx_GA_NDL_Grab_Win) // FUNCTION: SHH 0x109ff810

SCRIPT_SEQUENCE_INIT(seq_GA_NDL_Grab_Win) // FUNCTION: SHH 0x109ff860
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "GA_NDL_Grapple_Succ";
	m_speed = 1.35f;

SCRIPT_SEQUENCE_EVENTS(seq_GA_NDL_Grab_Win) // FUNCTION: SHH 0x109ff8b0
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Win, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109ff950
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Win, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109ff970


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Win, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ff9a0
SCRIPT_SEQUENCE_TICK(seq_GA_NDL_Grab_Win, char_script_Needler) // FUNCTION: SHH 0x109ff9c0

SCRIPT_SEQUENCE_INSTANCE(seq_GA_NDL_Grab_Win)
