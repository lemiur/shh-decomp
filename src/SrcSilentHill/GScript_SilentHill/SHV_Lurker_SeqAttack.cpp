// SHV_Lurker_SeqAttack.cpp
#include "SHV_LurkerCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"


// Scratch with the left hand, which can hit from tick 16 to 24. The target can dodge until tick 19. At tick 24
// a squad member nearby is offered a right scratch or a left swipe.
short sq_idx_Lurker_Scratch_Left;
SCRIPT_SEQUENCE(seq_Lurker_Scratch_Left, char_script_Lurker, "Lurker_Scratch_Left", sq_idx_Lurker_Scratch_Left) // FUNCTION: SHH 0x109b0f30

SCRIPT_SEQUENCE_INIT(seq_Lurker_Scratch_Left) // FUNCTION: SHH 0x109b0f80
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_attack2";


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Scratch_Left) // FUNCTION: SHH 0x109b0fc0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b1310
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Nav_Reset();) // FUNCTION: SHH 0x109b1330

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tAttackTimer = 0; c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109b1430



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(0, 6, -1), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x109b1470

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(7, 9, -1), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x109b14a0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(10, 12, -1), c.Anim_SetSpeed(0.3f, 0);) // FUNCTION: SHH 0x109b14d0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(13, 13, 0), c.LurkerSplashEffect(TString("bind_lefthand"), TString("IDS_FX_LURKERSCRATCHLEFT"), false); c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x109b1500


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(14, 15, -1), ) // FUNCTION: SHH 0x109b1590
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(16, 16, 0), c.Anim_SetSpeed(1.0f, 0); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 1.5f, 1.0f);) // FUNCTION: SHH 0x109b15b0


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(17, 23, -1), ) // FUNCTION: SHH 0x109b1610
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(24, 24, 0), c.AI_BuddyBlend(0.0f, 135.0f, "Lurker_Scratch_Right", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 135.0f, "Lurker_Scratch_Right", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 135.0f, "Lurker_Swipe_Left", 0, 10, 1.0f, -1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftHand); c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109b1630





	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x109b1710
SCRIPT_SEQUENCE_TICK(seq_Lurker_Scratch_Left, char_script_Lurker) // FUNCTION: SHH 0x109b1730
	c.Melee_OfferPerfectDefense("Dodge_B", 16, 19, 16);

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Scratch_Left)

// Scratch with the right hand, which can hit from tick 16. The end of the attack switches off the left hand by
// mistake. At tick 24 a squad member nearby is offered an attack.
short sq_idx_Lurker_Scratch_Right;
SCRIPT_SEQUENCE(seq_Lurker_Scratch_Right, char_script_Lurker, "Lurker_Scratch_Right", sq_idx_Lurker_Scratch_Right) // FUNCTION: SHH 0x109b1770

SCRIPT_SEQUENCE_INIT(seq_Lurker_Scratch_Right) // FUNCTION: SHH 0x109b17c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_attack5";


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Scratch_Right) // FUNCTION: SHH 0x109b1800
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b1b50
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Nav_Reset();) // FUNCTION: SHH 0x109b1b70

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tAttackTimer = 0; c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109b1c70



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(0, 6, -1), c.Anim_SetSpeed(0.65f, 0);) // FUNCTION: SHH 0x109b1cb0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(7, 9, -1), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x109b1ce0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(10, 12, -1), c.Anim_SetSpeed(0.3f, 0);) // FUNCTION: SHH 0x109b1d10

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(13, 13, 0), c.Anim_SetSpeed(0.65f, 0);) // FUNCTION: SHH 0x109b1d40

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(14, 15, -1), ) // FUNCTION: SHH 0x109b1d70
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(16, 16, 0), c.LurkerSplashEffect(TString("bind_righthand"), TString("IDS_FX_LURKERSCRATCHLEFT"), false); c.Anim_SetSpeed(1.0f, 0); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 1.5f, 1.0f);) // FUNCTION: SHH 0x109b1d90



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(17, 23, -1), ) // FUNCTION: SHH 0x109b1e50
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(24, 24, 0), c.AI_BuddyBlend(0.0f, 135.0f, "Lurker_Scratch_Left", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 135.0f, "Lurker_Scratch_Left", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 135.0f, "Lurker_Swipe_Right", 0, 10, 1.0f, -1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftHand); c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109b1e70





	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x109b1f50
SCRIPT_SEQUENCE_TICK(seq_Lurker_Scratch_Right, char_script_Lurker) // FUNCTION: SHH 0x109b1f70
	c.Melee_OfferPerfectDefense("Dodge_BR", 16, 19, 16);

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Scratch_Right)



// Swipe with the left hand, which can hit from tick 23 to 28. The target can dodge from tick 3 to 28. If the
// target is in a hit reaction at tick 56, the right swipe follows. A squad member at the side may be offered a
// leap.
short sq_idx_Lurker_Swipe_Left;
SCRIPT_SEQUENCE(seq_Lurker_Swipe_Left, char_script_Lurker, "Lurker_Swipe_Left", sq_idx_Lurker_Swipe_Left) // FUNCTION: SHH 0x109b1fb0

SCRIPT_SEQUENCE_INIT(seq_Lurker_Swipe_Left) // FUNCTION: SHH 0x109b2000
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_attack3";


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Swipe_Left) // FUNCTION: SHH 0x109b2040
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b23e0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Nav_Reset(); c.bShouldTaunt = false;) // FUNCTION: SHH 0x109b2400


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tAttackTimer = 0; c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109b2510


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(0, 10, -1), c.Anim_SetSpeed(0.6f, 0);) // FUNCTION: SHH 0x109b2550

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(11, 15, -1), c.Anim_SetSpeed(0.35f, 0);) // FUNCTION: SHH 0x109b2580

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(16, 21, -1), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x109b25b0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(22, 22, 0), c.LurkerSplashEffect(TString("bind_lefthand"), TString("IDS_FX_LURKERSWIPELEFT"), false);) // FUNCTION: SHH 0x109b25e0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(23, 23, 0), c.Anim_SetSpeed(1.0f, 0); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 1.5f, 1.0f);) // FUNCTION: SHH 0x109b2660


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(24, 27, -1), ) // FUNCTION: SHH 0x109b26c0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(28, 28, 0), c.AI_BuddyBlend(90.0f, 135.0f, "Lurker_Leap", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 135.0f, "Lurker_Leap", 0, 10, 1.0f, -1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftHand); c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109b26e0




	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(29, 55, -1), ) // FUNCTION: SHH 0x109b2790
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(56, 56, 0),
		if (c.Target_IsSqCat(2, -1)) c.AI_Blend(true, sq_idx_Lurker_Swipe_Right, 0, 0, false, 24);) // FUNCTION: SHH 0x109b27b0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(57, -1, -1), ) // FUNCTION: SHH 0x109b2800
SCRIPT_SEQUENCE_TICK(seq_Lurker_Swipe_Left, char_script_Lurker) // FUNCTION: SHH 0x109b2820
	c.Melee_OfferPerfectDefense("Dodge_L_LRK", 23, 28, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Swipe_Left)

// Swipe with the right hand, which can hit from tick 7 to 17. If the target answers with a perfect defense, the
// Lurker tries to roar afterwards.
short sq_idx_Lurker_Swipe_Right;
SCRIPT_SEQUENCE(seq_Lurker_Swipe_Right, char_script_Lurker, "Lurker_Swipe_Right", sq_idx_Lurker_Swipe_Right) // FUNCTION: SHH 0x109b2860

SCRIPT_SEQUENCE_INIT(seq_Lurker_Swipe_Right) // FUNCTION: SHH 0x109b28b0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_attack4";


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Swipe_Right) // FUNCTION: SHH 0x109b28f0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b2ba0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.tAttackTimer = 0; c.Nav_Reset(); c.bShouldTaunt = false;) // FUNCTION: SHH 0x109b2bc0



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bShouldTaunt) { c.LurkerTauntAttempt(); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x109b2ce0




	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TFrameRangeCondition condition(0, 6, -1), ) // FUNCTION: SHH 0x109b2d20
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TFrameRangeCondition condition(7, 7, 0), c.LurkerSplashEffect(TString("bind_righthand"), TString("IDS_FX_LURKERSWIPERIGHT"), false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 1.5f, 1.0f);) // FUNCTION: SHH 0x109b2d40


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TFrameRangeCondition condition(8, 16, -1), ) // FUNCTION: SHH 0x109b2df0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TFrameRangeCondition condition(17, 17, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightHand); c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109b2e10


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TFrameRangeCondition condition(18, 29, -1), ) // FUNCTION: SHH 0x109b2e60
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TFrameRangeCondition condition(30, 30, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x109b2e80 // FUNCTION: SHH 0x109b2ea0
SCRIPT_SEQUENCE_TICK(seq_Lurker_Swipe_Right, char_script_Lurker) // FUNCTION: SHH 0x109b2ec0
	if (!c.bShouldTaunt)
		c.bShouldTaunt = c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.Health_Critical() && !c.bLurkerHeadless;
	c.Melee_OfferPerfectDefense("Dodge_B", 11, 11, 10);




SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Swipe_Right)

// Leap at the target with a strong push forward at tick 40; the right hand can hit until tick 52. The Lurker
// tries to roar if the target is in a hit reaction at the end.
short sq_idx_Lurker_Leap;
SCRIPT_SEQUENCE(seq_Lurker_Leap, char_script_Lurker, "Lurker_Leap", sq_idx_Lurker_Leap) // FUNCTION: SHH 0x109b2f60

SCRIPT_SEQUENCE_INIT(seq_Lurker_Leap) // FUNCTION: SHH 0x109b2fb0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_jump);
	m_animName = "lrk_attack1";


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Leap) // FUNCTION: SHH 0x109b2ff0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b3340
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Nav_Reset(); c.Anim_SetSpeed(0.65f, 0);) // FUNCTION: SHH 0x109b3360


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tAttackTimer = 0; c.tLeapTimer = 0; if (c.Target_IsSqCat(_sqcat_reaction, -1)) { c.LurkerTauntAttempt(); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x109b3480







	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(0, 25, -1), ) // FUNCTION: SHH 0x109b34f0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(26, 26, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109b3510

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(27, 27, 0), c.LurkerSplashEffect(TString("bind_head"), TString("IDS_FX_LURKERLEAP"), false);) // FUNCTION: SHH 0x109b3540

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(28, 39, -1), ) // FUNCTION: SHH 0x109b35c0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(40, 40, 0), c.Phys_AddVeloc(0.0f, 0.0f, 500.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 1.5f, 1.0f); c.tBoundIncreaseTimer = 150;) // FUNCTION: SHH 0x109b35e0



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(41, 51, -1), ) // FUNCTION: SHH 0x109b3670
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(52, 52, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightHand); c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109b3690


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(53, 53, 0), if (!c.LurkerSplashEffect(TString("bind_head"), TString("IDS_FX_LURKERLAND"), false)) { c.LurkerSplashEffect(TString("bind_hips"), TString("IDS_FX_LURKERGROUNDIMPACT"), true); }) // FUNCTION: SHH 0x109b36e0


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x109b37b0
SCRIPT_SEQUENCE_TICK(seq_Lurker_Leap, char_script_Lurker) // FUNCTION: SHH 0x109b37d0
	c.Melee_OfferPerfectDefense("Dodge_L_LRK", 27, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Leap)
