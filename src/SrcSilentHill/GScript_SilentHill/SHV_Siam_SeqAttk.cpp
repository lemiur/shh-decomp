// SHV_Siam_SeqAttk.cpp
#include "SHV_SiamCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"






// Backhand with the left arm, which can hit from frame 55 to 68. The player can dodge left in ticks 35 to 55.
// On a heavy attack command it goes on to the super punch at frame 131.
short sq_idx_SAM_Backhand_Left;
SCRIPT_SEQUENCE(seq_SAM_Backhand_Left, char_script_Siam, "SAM_Backhand_Left", sq_idx_SAM_Backhand_Left) // FUNCTION: SHH 0x10a43bb0

SCRIPT_SEQUENCE_INIT(seq_SAM_Backhand_Left) // FUNCTION: SHH 0x10a43c00
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "SAM_Backhand_Left";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_SAM_Backhand_Left) // FUNCTION: SHH 0x10a43c40
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Left, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a43fb0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Left, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a43fd0


	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Left, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a44000


	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Left, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a44080


	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Left, char_script_Siam, TFrameRangeCondition condition(0, 54, -1), ) // FUNCTION: SHH 0x10a440b0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Left, char_script_Siam, TFrameRangeCondition condition(55, 55, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a440d0

	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Left, char_script_Siam, TFrameRangeCondition condition(56, 67, -1), ) // FUNCTION: SHH 0x10a44150
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Left, char_script_Siam, TFrameRangeCondition condition(68, 68, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a44170

	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Left, char_script_Siam, TFrameRangeCondition condition(69, 99, -1), ) // FUNCTION: SHH 0x10a441f0

	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Left, char_script_Siam, TFrameRangeCondition condition(100, 100, 0), ) // FUNCTION: SHH 0x10a44210
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Left, char_script_Siam, TFrameRangeCondition condition(101, 130, -1), ) // FUNCTION: SHH 0x10a44230
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Left, char_script_Siam, TFrameRangeCondition condition(131, 131, 0), c.AI_Blend(c.gbCommand_WasOn(4, 15, 0, 2), sq_idx_SAM_SuperPunch, 0, 20, false, 24);) // FUNCTION: SHH 0x10a44250

	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Left, char_script_Siam, TFrameRangeCondition condition(132, -1, -1), ) // FUNCTION: SHH 0x10a44290
SCRIPT_SEQUENCE_TICK(seq_SAM_Backhand_Left, char_script_Siam) // FUNCTION: SHH 0x10a442b0
	c.Melee_OfferPerfectDefense("Dodge_L", 55, 55, 20);
	c.tTicksSpentInSeq++;

SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Backhand_Left)

// Backhand with the right arm, which can hit from frame 57 to 68. The player can dodge roll left in ticks 34 to
// 45. With a heavy attack command and the stick forward it goes on to the head crusher at frame 100.
short sq_idx_SAM_Backhand_Right;
SCRIPT_SEQUENCE(seq_SAM_Backhand_Right, char_script_Siam, "SAM_Backhand_Right", sq_idx_SAM_Backhand_Right) // FUNCTION: SHH 0x10a44300

SCRIPT_SEQUENCE_INIT(seq_SAM_Backhand_Right) // FUNCTION: SHH 0x10a44350
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "SAM_Backhand_Right";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_SAM_Backhand_Right) // FUNCTION: SHH 0x10a44390
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Right, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a44700
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Right, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; c.AI_BuddyBlend(-90.0f, 360.0f, "SAM_Taunt_Bob", 0, 10, 1.0f, -1.0f);) // FUNCTION: SHH 0x10a44720




	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Right, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a44780


	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Right, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a44800



	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Right, char_script_Siam, TFrameRangeCondition condition(0, 56, -1), ) // FUNCTION: SHH 0x10a44830
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Right, char_script_Siam, TFrameRangeCondition condition(57, 57, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a44850

	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Right, char_script_Siam, TFrameRangeCondition condition(58, 67, -1), ) // FUNCTION: SHH 0x10a448d0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Right, char_script_Siam, TFrameRangeCondition condition(68, 68, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a448f0

	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Right, char_script_Siam, TFrameRangeCondition condition(69, 94, -1), ) // FUNCTION: SHH 0x10a44970
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Right, char_script_Siam, TFrameRangeCondition condition(95, 95, 0), c.Anim_SetSpeed(1.35f, 0);) // FUNCTION: SHH 0x10a44990

	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Right, char_script_Siam, TFrameRangeCondition condition(96, 99, -1), ) // FUNCTION: SHH 0x10a449c0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Right, char_script_Siam, TFrameRangeCondition condition(100, 100, 0), c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f), sq_idx_SAM_HeadCrusher, 0, 10, false, 24);) // FUNCTION: SHH 0x10a449e0


	SCRIPT_SEQUENCE_EVENT(seq_SAM_Backhand_Right, char_script_Siam, TFrameRangeCondition condition(101, -1, -1), ) // FUNCTION: SHH 0x10a44ad0
SCRIPT_SEQUENCE_TICK(seq_SAM_Backhand_Right, char_script_Siam) // FUNCTION: SHH 0x10a44af0
	c.Melee_OfferPerfectDefense("DodgeRoll_L", 45, 45, 11);
	c.tTicksSpentInSeq++;

SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Backhand_Right)

// Punch with the right arm, which can hit from frame 38 to 43 with three quarters of its normal size. Turns to
// the target in ticks 15 to 33; the player can dodge roll left in ticks 16 to 31. On a light attack command it
// goes on to the right backhand.
short sq_idx_SAM_SuperPunch;
SCRIPT_SEQUENCE(seq_SAM_SuperPunch, char_script_Siam, "SAM_SuperPunch", sq_idx_SAM_SuperPunch) // FUNCTION: SHH 0x10a44b40

SCRIPT_SEQUENCE_INIT(seq_SAM_SuperPunch) // FUNCTION: SHH 0x10a44b90
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "SAM_SuperPunch";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_SAM_SuperPunch) // FUNCTION: SHH 0x10a44bd0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_SuperPunch, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a44ea0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_SuperPunch, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; c.AI_BuddyBlend(-90.0f, 360.0f, "SAM_Taunt_Bob", 0, 10, 1.0f, -1.0f);) // FUNCTION: SHH 0x10a44ec0




	SCRIPT_SEQUENCE_EVENT(seq_SAM_SuperPunch, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a44f20


	SCRIPT_SEQUENCE_EVENT(seq_SAM_SuperPunch, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a44fa0



	SCRIPT_SEQUENCE_EVENT(seq_SAM_SuperPunch, char_script_Siam, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x10a44fd0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_SuperPunch, char_script_Siam, TFrameRangeCondition condition(38, 38, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 0.75f, 0.75f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 0.75f, 0.75f);) // FUNCTION: SHH 0x10a44ff0

	SCRIPT_SEQUENCE_EVENT(seq_SAM_SuperPunch, char_script_Siam, TFrameRangeCondition condition(39, 42, -1), ) // FUNCTION: SHH 0x10a45080
	SCRIPT_SEQUENCE_EVENT(seq_SAM_SuperPunch, char_script_Siam, TFrameRangeCondition condition(43, 43, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a450a0

	SCRIPT_SEQUENCE_EVENT(seq_SAM_SuperPunch, char_script_Siam, TFrameRangeCondition condition(44, 51, -1), ) // FUNCTION: SHH 0x10a45120
	SCRIPT_SEQUENCE_EVENT(seq_SAM_SuperPunch, char_script_Siam, TFrameRangeCondition condition(52, 52, 0), c.AI_Blend(c.gbCommand_WasOn(5, 15, 0, 2), sq_idx_SAM_Backhand_Right, 15, 15, false, 24);) // FUNCTION: SHH 0x10a45140

	SCRIPT_SEQUENCE_EVENT(seq_SAM_SuperPunch, char_script_Siam, TFrameRangeCondition condition(53, -1, -1), ) // FUNCTION: SHH 0x10a45180
SCRIPT_SEQUENCE_TICK(seq_SAM_SuperPunch, char_script_Siam) // FUNCTION: SHH 0x10a451a0
	c.Melee_OfferPerfectDefense("DodgeRoll_L", 31, 31, 15);
	c.tTicksSpentInSeq++;
	int iCurTick = c.Anim_GetTick(0);
	if (iCurTick > 14 && iCurTick <= 33 && c.stalkTarget != 0)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_SAM_SuperPunch)


// Slams both arms together around the target's head. They can hit from frame 55 to 60. Turns to a target in
// front that is not dodging in ticks 39 to 49; the player can dodge roll right in ticks 20 to 40.
short sq_idx_SAM_HeadCrusher;
SCRIPT_SEQUENCE(seq_SAM_HeadCrusher, char_script_Siam, "SAM_HeadCrusher", sq_idx_SAM_HeadCrusher) // FUNCTION: SHH 0x10a45240

SCRIPT_SEQUENCE_INIT(seq_SAM_HeadCrusher) // FUNCTION: SHH 0x10a45290
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "SAM_Crushing_Vice";

SCRIPT_SEQUENCE_EVENTS(seq_SAM_HeadCrusher) // FUNCTION: SHH 0x10a452c0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_HeadCrusher, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a454e0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_HeadCrusher, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; c.AI_BuddyBlend(-90.0f, 360.0f, "SAM_Taunt_Bob", 0, 10, 1.0f, -1.0f);) // FUNCTION: SHH 0x10a45500




	SCRIPT_SEQUENCE_EVENT(seq_SAM_HeadCrusher, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a45560


	SCRIPT_SEQUENCE_EVENT(seq_SAM_HeadCrusher, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a45640


	SCRIPT_SEQUENCE_EVENT(seq_SAM_HeadCrusher, char_script_Siam, TFrameRangeCondition condition(0, 54, -1), ) // FUNCTION: SHH 0x10a45670
	SCRIPT_SEQUENCE_EVENT(seq_SAM_HeadCrusher, char_script_Siam, TFrameRangeCondition condition(55, 55, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a45690


	SCRIPT_SEQUENCE_EVENT(seq_SAM_HeadCrusher, char_script_Siam, TFrameRangeCondition condition(56, 59, -1), ) // FUNCTION: SHH 0x10a45770
	SCRIPT_SEQUENCE_EVENT(seq_SAM_HeadCrusher, char_script_Siam, TFrameRangeCondition condition(60, 60, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a45790

	SCRIPT_SEQUENCE_EVENT(seq_SAM_HeadCrusher, char_script_Siam, TFrameRangeCondition condition(61, -1, -1), ) // FUNCTION: SHH 0x10a45870
SCRIPT_SEQUENCE_TICK(seq_SAM_HeadCrusher, char_script_Siam) // FUNCTION: SHH 0x10a45890
	c.Melee_OfferPerfectDefense("DodgeRoll_R", 40, 40, 20);
	c.tTicksSpentInSeq++;
	int iCurTick = c.Anim_GetTick(0);
	if (iCurTick > 38 && iCurTick <= 49 && c.TargetInFOV(120.0f, 0, false, c.stalkTarget) && !c.Target_IsSqCat(_sqcat_dodge, -1))
	{
		c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);
	}





SCRIPT_SEQUENCE_INSTANCE(seq_SAM_HeadCrusher)

// Hook with the left arm, the first half of its clip. It can hit from frame 47 to 56, and the player can dodge
// right in ticks 33 to 43. Goes on to the combo backhand if the target is still close in front (or the player
// controlling the Siam attacks again), otherwise to LeftHook_Out.
short sq_idx_SAM_LeftHook;
SCRIPT_SEQUENCE(seq_SAM_LeftHook, char_script_Siam, "SAM_LeftHook", sq_idx_SAM_LeftHook) // FUNCTION: SHH 0x10a45960

SCRIPT_SEQUENCE_INIT(seq_SAM_LeftHook) // FUNCTION: SHH 0x10a459b0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "SAM_Hook_BackhandL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_SAM_LeftHook) // FUNCTION: SHH 0x10a459f0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a45c00
	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a45c20


	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), bool doCombo = c.Target_DistanceWithin(135.0f, -1) && c.TargetInFOV(90.0f, 0, false, c.stalkTarget); if ((!c.Player_Controlled() && doCombo) || (c.Player_Controlled() && c.gbCommand_WasOn(5, 10, 0, 2))) c.Trans(sq_idx_SAM_LeftHook_Combo, 0, 0, 0.0f, false); else c.Trans(sq_idx_SAM_LeftHook_Out, 3, 0, 0.0f, false);) // FUNCTION: SHH 0x10a45c50






	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook, char_script_Siam, TFrameRangeCondition condition(0, 46, -1), ) // FUNCTION: SHH 0x10a45d40
	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook, char_script_Siam, TFrameRangeCondition condition(47, 47, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a45d60

	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook, char_script_Siam, TFrameRangeCondition condition(48, 55, -1), ) // FUNCTION: SHH 0x10a45de0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook, char_script_Siam, TFrameRangeCondition condition(56, 56, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a45e00

	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook, char_script_Siam, TFrameRangeCondition condition(57, 71, -1), ) // FUNCTION: SHH 0x10a45e80
SCRIPT_SEQUENCE_TICK(seq_SAM_LeftHook, char_script_Siam) // FUNCTION: SHH 0x10a45ea0
	c.Melee_OfferPerfectDefense("Dodge_R", 43, 43, 10);


SCRIPT_SEQUENCE_INSTANCE(seq_SAM_LeftHook)

// Brings the left arm back after a hook without a combo, then returns to the normal behavior.
short sq_idx_SAM_LeftHook_Out;
SCRIPT_SEQUENCE(seq_SAM_LeftHook_Out, char_script_Siam, "SAM_LeftHook_Out", sq_idx_SAM_LeftHook_Out) // FUNCTION: SHH 0x10a45ee0

SCRIPT_SEQUENCE_INIT(seq_SAM_LeftHook_Out) // FUNCTION: SHH 0x10a45f30
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "SAM_Hook_Out";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_SAM_LeftHook_Out) // FUNCTION: SHH 0x10a45f70
	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook_Out, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a46010
	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook_Out, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a46030


	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook_Out, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a46060
SCRIPT_SEQUENCE_TICK(seq_SAM_LeftHook_Out, char_script_Siam) // FUNCTION: SHH 0x10a46080
SCRIPT_SEQUENCE_INSTANCE(seq_SAM_LeftHook_Out)

// Backhand that follows the left hook, the second half of the same clip. The arm can hit from frame 99 to 111,
// and the player can dodge left in ticks 13 to 23.
short sq_idx_SAM_LeftHook_Combo;
SCRIPT_SEQUENCE(seq_SAM_LeftHook_Combo, char_script_Siam, "SAM_LeftHook_Combo", sq_idx_SAM_LeftHook_Combo) // FUNCTION: SHH 0x10a460b0

SCRIPT_SEQUENCE_INIT(seq_SAM_LeftHook_Combo) // FUNCTION: SHH 0x10a46100
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "SAM_Hook_BackhandL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_SAM_LeftHook_Combo) // FUNCTION: SHH 0x10a46140
	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook_Combo, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a46350
	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook_Combo, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a46370


	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook_Combo, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a463a0



	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook_Combo, char_script_Siam, TFrameRangeCondition condition(72, 98, -1), ) // FUNCTION: SHH 0x10a463d0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook_Combo, char_script_Siam, TFrameRangeCondition condition(99, 99, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a463f0

	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook_Combo, char_script_Siam, TFrameRangeCondition condition(100, 110, -1), ) // FUNCTION: SHH 0x10a46470
	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook_Combo, char_script_Siam, TFrameRangeCondition condition(111, 111, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a46490


	SCRIPT_SEQUENCE_EVENT(seq_SAM_LeftHook_Combo, char_script_Siam, TFrameRangeCondition condition(112, -1, -1), ) // FUNCTION: SHH 0x10a46510
SCRIPT_SEQUENCE_TICK(seq_SAM_LeftHook_Combo, char_script_Siam) // FUNCTION: SHH 0x10a46530
	c.Melee_OfferPerfectDefense("Dodge_L", 23, 23, 10);


SCRIPT_SEQUENCE_INSTANCE(seq_SAM_LeftHook_Combo)


// Attack out of a run: the right arm can hit from frame 18 to 24, then the left one until frame 28. The player
// is offered no perfect dodge.
short sq_idx_SAM_Charge_Atk;
SCRIPT_SEQUENCE(seq_SAM_Charge_Atk, char_script_Siam, "SAM_Charge_Atk", sq_idx_SAM_Charge_Atk) // FUNCTION: SHH 0x10a46570

SCRIPT_SEQUENCE_INIT(seq_SAM_Charge_Atk) // FUNCTION: SHH 0x10a465c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "SAM_Charge";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_SAM_Charge_Atk) // FUNCTION: SHH 0x10a46600
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Charge_Atk, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a468b0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Charge_Atk, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a468d0


	SCRIPT_SEQUENCE_EVENT(seq_SAM_Charge_Atk, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a46900


	SCRIPT_SEQUENCE_EVENT(seq_SAM_Charge_Atk, char_script_Siam, TFrameRangeCondition condition(0, 17, -1), ) // FUNCTION: SHH 0x10a46930
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Charge_Atk, char_script_Siam, TFrameRangeCondition condition(18, 18, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a46950

	SCRIPT_SEQUENCE_EVENT(seq_SAM_Charge_Atk, char_script_Siam, TFrameRangeCondition condition(19, 23, -1), ) // FUNCTION: SHH 0x10a469d0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Charge_Atk, char_script_Siam, TFrameRangeCondition condition(24, 24, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a469f0


	SCRIPT_SEQUENCE_EVENT(seq_SAM_Charge_Atk, char_script_Siam, TFrameRangeCondition condition(25, 27, -1), ) // FUNCTION: SHH 0x10a46ad0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Charge_Atk, char_script_Siam, TFrameRangeCondition condition(28, 28, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a46af0

	SCRIPT_SEQUENCE_EVENT(seq_SAM_Charge_Atk, char_script_Siam, TFrameRangeCondition condition(29, -1, -1), ) // FUNCTION: SHH 0x10a46b70
SCRIPT_SEQUENCE_TICK(seq_SAM_Charge_Atk, char_script_Siam) // FUNCTION: SHH 0x10a46b90

SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Charge_Atk)

// Pounds the ground with both fists, left from frame 58 to 63 and right from 63 to 68, with blood and decals
// where they land. The clip starts at 0.6 times normal speed and speeds up in steps. The player can dodge roll
// right until tick 40.
short sq_idx_SAM_GroundPummel;
SCRIPT_SEQUENCE(seq_SAM_GroundPummel, char_script_Siam, "SAM_GroundPummel", sq_idx_SAM_GroundPummel) // FUNCTION: SHH 0x10a46bc0

SCRIPT_SEQUENCE_INIT(seq_SAM_GroundPummel) // FUNCTION: SHH 0x10a46c10
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "SAM_Pummel";
	m_speed = 0.6f;

SCRIPT_SEQUENCE_EVENTS(seq_SAM_GroundPummel) // FUNCTION: SHH 0x10a46c70
	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a47250
	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; c.AI_BuddyBlend(-90.0f, 360.0f, "SAM_Taunt_Bob", 0, 10, 1.0f, -1.0f);) // FUNCTION: SHH 0x10a47270




	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a472d0



	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TFrameRangeCondition condition(0, 42, -1), ) // FUNCTION: SHH 0x10a47300
	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TFrameRangeCondition condition(43, 43, 0), c.Anim_SetSpeed(0.8f, 0);) // FUNCTION: SHH 0x10a47320

	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TFrameRangeCondition condition(44, 52, -1), ) // FUNCTION: SHH 0x10a47350
	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TFrameRangeCondition condition(53, 53, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a47370

	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TFrameRangeCondition condition(54, 57, -1), ) // FUNCTION: SHH 0x10a473a0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TFrameRangeCondition condition(58, 58, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 0.25f, 0.5f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 0.25f, 0.5f);) // FUNCTION: SHH 0x10a473c0

	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TFrameRangeCondition condition(59, 59, 0), ) // FUNCTION: SHH 0x10a47450
	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TFrameRangeCondition condition(60, 60, 0), c.FX_SpawnTransient(c.fxSiamArmImpact2, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_PUMMEL")); c.FX_AttachBone(c.fxSiamArmImpact2, TIDStringLiteral("bind_leftHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact2, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x10a47470

	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TFrameRangeCondition condition(61, 62, -1), ) // FUNCTION: SHH 0x10a476f0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TFrameRangeCondition condition(63, 63, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 0.25f, 0.5f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 0.25f, 0.5f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a47710


	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TFrameRangeCondition condition(64, 65, -1), ) // FUNCTION: SHH 0x10a47800
	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TFrameRangeCondition condition(66, 66, 0), c.FX_SpawnTransient(c.fxSiamArmImpact2, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_PUMMEL")); c.FX_AttachBone(c.fxSiamArmImpact2, TIDStringLiteral("bind_rightHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact2, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_rightHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x10a47820

	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TFrameRangeCondition condition(67, 67, 0), ) // FUNCTION: SHH 0x10a47aa0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TFrameRangeCondition condition(68, 68, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a47ac0

	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TFrameRangeCondition condition(69, 107, -1), ) // FUNCTION: SHH 0x10a47b40
	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TFrameRangeCondition condition(108, 108, 0), c.FX_SpawnTransient(c.fxSiamArmImpact1, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH")); c.FX_AttachBone(c.fxSiamArmImpact1, TIDStringLiteral("bind_leftHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact1, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x10a47b60

	SCRIPT_SEQUENCE_EVENT(seq_SAM_GroundPummel, char_script_Siam, TFrameRangeCondition condition(109, -1, -1), ) // FUNCTION: SHH 0x10a47de0
SCRIPT_SEQUENCE_TICK(seq_SAM_GroundPummel, char_script_Siam) // FUNCTION: SHH 0x10a47e00

	c.Melee_OfferPerfectDefense("DodgeRoll_R", 40, 40, 40);

SCRIPT_SEQUENCE_INSTANCE(seq_SAM_GroundPummel)









































// Backhands to the side or to the back during a turn, one per line: 90 and 180 degrees to the left, then to the
// right. The code picks them over the plain turns when the target stands close on that side. The Siam counts as
// armored from tick 30 (90 degrees) or 40 (180). The player can dodge roll back.
short sq_idx_SAM_Turn90_L_Atk;
SCRIPT_SEQUENCE(seq_SAM_Turn90_L_Atk, char_script_Siam, "SAM_Turn90_L_Atk", sq_idx_SAM_Turn90_L_Atk) SCRIPT_SEQUENCE_INIT(seq_SAM_Turn90_L_Atk) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "SAM_Backhand_Left_90"; m_speed = 0.75f; SCRIPT_SEQUENCE_EVENTS(seq_SAM_Turn90_L_Atk) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_L_Atk, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_L_Atk, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; c.bNMareInTurnSeq = true; c.Anim_Translate(true, false, true); c.AI_BuddyBlend(-90.0f, 360.0f, "SAM_Taunt_Bob", 0, 10, 1.0f, -1.0f);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_L_Atk, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false; c.Anim_Translate(false, false, true); c.bTurnAttackIsArmored = false; c.ResetIntendedFacingDir();) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_L_Atk, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_L_Atk, char_script_Siam, TFrameRangeCondition condition(0, 33, -1), ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_L_Atk, char_script_Siam, TFrameRangeCondition condition(34, 34, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_L_Atk, char_script_Siam, TFrameRangeCondition condition(35, 44, -1), ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_L_Atk, char_script_Siam, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f); if (!c.bRetreatingToResetArmor) { c.CurSequence_SetCategory(_sqcat_fullycommitted, false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_L_Atk, char_script_Siam, TFrameRangeCondition condition(46, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_Turn90_L_Atk, char_script_Siam) c.Melee_OfferPerfectDefense("DodgeRoll_B", 30, 30, 10); if (c.Anim_GetTick(0) >= 30) { c.bTurnAttackIsArmored = true; } SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Turn90_L_Atk) short sq_idx_SAM_Turn180_L_Atk; // FUNCTION: SHH 0x10a47e40 // FUNCTION: SHH 0x10a47e90 // FUNCTION: SHH 0x10a47ee0 // FUNCTION: SHH 0x10a48100 // FUNCTION: SHH 0x10a48120 // FUNCTION: SHH 0x10a481a0 // FUNCTION: SHH 0x10a481e0 // FUNCTION: SHH 0x10a48210 // FUNCTION: SHH 0x10a48230 // FUNCTION: SHH 0x10a482b0 // FUNCTION: SHH 0x10a482d0 // FUNCTION: SHH 0x10a483d0 // FUNCTION: SHH 0x10a483f0
SCRIPT_SEQUENCE(seq_SAM_Turn180_L_Atk, char_script_Siam, "SAM_Turn180_L_Atk", sq_idx_SAM_Turn180_L_Atk) SCRIPT_SEQUENCE_INIT(seq_SAM_Turn180_L_Atk) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "SAM_Backhand_Left_180"; m_speed = 0.75f; SCRIPT_SEQUENCE_EVENTS(seq_SAM_Turn180_L_Atk) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_L_Atk, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_L_Atk, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; c.bNMareInTurnSeq = true; c.Anim_Translate(true, false, true); c.AI_BuddyBlend(-90.0f, 360.0f, "SAM_Taunt_Bob", 0, 10, 1.0f, -1.0f);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_L_Atk, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false; c.Anim_Translate(false, false, true); c.bTurnAttackIsArmored = false; c.ResetIntendedFacingDir();) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_L_Atk, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_L_Atk, char_script_Siam, TFrameRangeCondition condition(0, 35, -1), ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_L_Atk, char_script_Siam, TFrameRangeCondition condition(36, 36, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_L_Atk, char_script_Siam, TFrameRangeCondition condition(37, 51, -1), ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_L_Atk, char_script_Siam, TFrameRangeCondition condition(52, 52, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f); if (!c.bRetreatingToResetArmor) { c.CurSequence_SetCategory(_sqcat_fullycommitted, false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_L_Atk, char_script_Siam, TFrameRangeCondition condition(53, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_Turn180_L_Atk, char_script_Siam) c.Melee_OfferPerfectDefense("DodgeRoll_B", 32, 32, 10); if (c.Anim_GetTick(0) >= 40) { c.bTurnAttackIsArmored = true; } SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Turn180_L_Atk) short sq_idx_SAM_Turn90_R_Atk; // FUNCTION: SHH 0x10a48450 // FUNCTION: SHH 0x10a484a0 // FUNCTION: SHH 0x10a484f0 // FUNCTION: SHH 0x10a48710 // FUNCTION: SHH 0x10a48730 // FUNCTION: SHH 0x10a487b0 // FUNCTION: SHH 0x10a487f0 // FUNCTION: SHH 0x10a48820 // FUNCTION: SHH 0x10a48840 // FUNCTION: SHH 0x10a488c0 // FUNCTION: SHH 0x10a488e0 // FUNCTION: SHH 0x10a489e0 // FUNCTION: SHH 0x10a48a00
SCRIPT_SEQUENCE(seq_SAM_Turn90_R_Atk, char_script_Siam, "SAM_Turn90_R_Atk", sq_idx_SAM_Turn90_R_Atk) SCRIPT_SEQUENCE_INIT(seq_SAM_Turn90_R_Atk) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "SAM_Backhand_Right_90"; m_speed = 0.75f; SCRIPT_SEQUENCE_EVENTS(seq_SAM_Turn90_R_Atk) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_R_Atk, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_R_Atk, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; c.bNMareInTurnSeq = true; c.Anim_Translate(true, false, true); c.AI_BuddyBlend(-90.0f, 360.0f, "SAM_Taunt_Bob", 0, 10, 1.0f, -1.0f);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_R_Atk, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false; c.Anim_Translate(false, false, true); c.bTurnAttackIsArmored = false; c.ResetIntendedFacingDir();) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_R_Atk, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_R_Atk, char_script_Siam, TFrameRangeCondition condition(0, 34, -1), ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_R_Atk, char_script_Siam, TFrameRangeCondition condition(35, 35, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_R_Atk, char_script_Siam, TFrameRangeCondition condition(36, 49, -1), ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_R_Atk, char_script_Siam, TFrameRangeCondition condition(50, 50, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f); if (!c.bRetreatingToResetArmor) { c.CurSequence_SetCategory(_sqcat_fullycommitted, false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn90_R_Atk, char_script_Siam, TFrameRangeCondition condition(51, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_Turn90_R_Atk, char_script_Siam) c.Melee_OfferPerfectDefense("DodgeRoll_B", 31, 31, 10); if (c.Anim_GetTick(0) >= 30) { c.bTurnAttackIsArmored = true; } SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Turn90_R_Atk) short sq_idx_SAM_Turn180_R_Atk; // FUNCTION: SHH 0x10a48a60 // FUNCTION: SHH 0x10a48ab0 // FUNCTION: SHH 0x10a48b00 // FUNCTION: SHH 0x10a48d20 // FUNCTION: SHH 0x10a48d40 // FUNCTION: SHH 0x10a48dc0 // FUNCTION: SHH 0x10a48e00 // FUNCTION: SHH 0x10a48e30 // FUNCTION: SHH 0x10a48e50 // FUNCTION: SHH 0x10a48ed0 // FUNCTION: SHH 0x10a48ef0 // FUNCTION: SHH 0x10a48ff0 // FUNCTION: SHH 0x10a49010
SCRIPT_SEQUENCE(seq_SAM_Turn180_R_Atk, char_script_Siam, "SAM_Turn180_R_Atk", sq_idx_SAM_Turn180_R_Atk) SCRIPT_SEQUENCE_INIT(seq_SAM_Turn180_R_Atk) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "SAM_Backhand_Right_180"; m_speed = 0.75f; SCRIPT_SEQUENCE_EVENTS(seq_SAM_Turn180_R_Atk) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_R_Atk, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_R_Atk, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; c.bNMareInTurnSeq = true; c.Anim_Translate(true, false, true); c.AI_BuddyBlend(-90.0f, 360.0f, "SAM_Taunt_Bob", 0, 10, 1.0f, -1.0f);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_R_Atk, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false; c.Anim_Translate(false, false, true); c.bTurnAttackIsArmored = false; c.ResetIntendedFacingDir();) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_R_Atk, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_R_Atk, char_script_Siam, TFrameRangeCondition condition(0, 35, -1), ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_R_Atk, char_script_Siam, TFrameRangeCondition condition(36, 36, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_R_Atk, char_script_Siam, TFrameRangeCondition condition(37, 52, -1), ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_R_Atk, char_script_Siam, TFrameRangeCondition condition(53, 53, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f); if (!c.bRetreatingToResetArmor) { c.CurSequence_SetCategory(_sqcat_fullycommitted, false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_SAM_Turn180_R_Atk, char_script_Siam, TFrameRangeCondition condition(54, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_Turn180_R_Atk, char_script_Siam) c.Melee_OfferPerfectDefense("DodgeRoll_B", 32, 32, 10); if (c.Anim_GetTick(0) >= 40) { c.bTurnAttackIsArmored = true; } SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Turn180_R_Atk) // FUNCTION: SHH 0x10a49070 // FUNCTION: SHH 0x10a490c0 // FUNCTION: SHH 0x10a49110 // FUNCTION: SHH 0x10a49330 // FUNCTION: SHH 0x10a49350 // FUNCTION: SHH 0x10a493d0 // FUNCTION: SHH 0x10a49410 // FUNCTION: SHH 0x10a49440 // FUNCTION: SHH 0x10a49460 // FUNCTION: SHH 0x10a494e0 // FUNCTION: SHH 0x10a49500 // FUNCTION: SHH 0x10a49600 // FUNCTION: SHH 0x10a49620


// Armored swipe with the left arm when the Siam recovers from being stunned. It can hit from frame 41 to 56,
// and the player can dodge roll back in ticks 19 to 34. Another Siam nearby may taunt meanwhile.
short sq_idx_SAM_StunRecover_Atk;
SCRIPT_SEQUENCE(seq_SAM_StunRecover_Atk, char_script_Siam, "SAM_StunRecover_Atk", sq_idx_SAM_StunRecover_Atk) // FUNCTION: SHH 0x10a49680

SCRIPT_SEQUENCE_INIT(seq_SAM_StunRecover_Atk) // FUNCTION: SHH 0x10a496d0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "SAM_stun_recovery_swipeL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_SAM_StunRecover_Atk) // FUNCTION: SHH 0x10a49710
	SCRIPT_SEQUENCE_EVENT(seq_SAM_StunRecover_Atk, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a49930
	SCRIPT_SEQUENCE_EVENT(seq_SAM_StunRecover_Atk, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; c.AI_BuddyBlend(-90.0f, 360.0f, "SAM_Taunt_Bob", 0, 10, 1.0f, -1.0f); c.Anim_Translate(true, false, true); c.bTurnAttackIsArmored = true;) // FUNCTION: SHH 0x10a49950






	SCRIPT_SEQUENCE_EVENT(seq_SAM_StunRecover_Atk, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Anim_Translate(false, false, true);

		c.bTurnAttackIsArmored = false;) // FUNCTION: SHH 0x10a499d0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_StunRecover_Atk, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a49a00



	SCRIPT_SEQUENCE_EVENT(seq_SAM_StunRecover_Atk, char_script_Siam, TFrameRangeCondition condition(0, 40, -1), ) // FUNCTION: SHH 0x10a49a30
	SCRIPT_SEQUENCE_EVENT(seq_SAM_StunRecover_Atk, char_script_Siam, TFrameRangeCondition condition(41, 41, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a49a50

	SCRIPT_SEQUENCE_EVENT(seq_SAM_StunRecover_Atk, char_script_Siam, TFrameRangeCondition condition(42, 55, -1), ) // FUNCTION: SHH 0x10a49ad0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_StunRecover_Atk, char_script_Siam, TFrameRangeCondition condition(56, 56, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a49af0

	SCRIPT_SEQUENCE_EVENT(seq_SAM_StunRecover_Atk, char_script_Siam, TFrameRangeCondition condition(57, -1, -1), ) // FUNCTION: SHH 0x10a49b70
SCRIPT_SEQUENCE_TICK(seq_SAM_StunRecover_Atk, char_script_Siam) // FUNCTION: SHH 0x10a49b90
	c.Melee_OfferPerfectDefense("DodgeRoll_B", 34, 34, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_SAM_StunRecover_Atk)
