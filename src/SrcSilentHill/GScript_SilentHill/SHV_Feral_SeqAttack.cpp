// SHV_Feral_SeqAttack.cpp
#include "SHV_FeralCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"









// Leaping bite from the front, labelled at random as an arm or a face maul. The head can hit from frame 21 on,
// and the target gets a chance to dodge to the right just before. If nothing else takes over, the Feral lands
// in Feral_Knockdown_AttemptL or R.
short sq_idx_Feral_Grapple_Attempt;
SCRIPT_SEQUENCE(seq_Feral_Grapple_Attempt, char_script_Feral, "Feral_Grapple_Attempt", sq_idx_Feral_Grapple_Attempt) // FUNCTION: SHH 0x10963830

SCRIPT_SEQUENCE_INIT(seq_Feral_Grapple_Attempt) // FUNCTION: SHH 0x10963880
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_LeapingBite_AttemptF";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Grapple_Attempt) // FUNCTION: SHH 0x109638c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10963a40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iRandomGrapple = c.giRandom(1, 2); if (c.iRandomGrapple == 1) { c.SetLabel("ArmMaul"); } else { c.SetLabel("FaceMaul"); }) // FUNCTION: SHH 0x10963a60















	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bJumpInAir = false; c.ClearLabel(); c.Coll_EnableOffensive(c.m_capsule_Dhead, false); if (c.BoundInWorld(c.combatBoundGrapple)) { c.RemoveBoundFromWorld(c.combatBoundGrapple); c.AddBoundToWorld(c.combatBound); }) // FUNCTION: SHH 0x10963ac0









	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.InTargetFOV(180.0f, 6, false)) { c.Blend(sq_idx_Feral_Knockdown_AttemptR, 1, 0, false); } else { c.Blend(sq_idx_Feral_Knockdown_AttemptL, 1, 0, false); }) // FUNCTION: SHH 0x10963b40





	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TFrameRangeCondition condition(0, 20, -1), ) // FUNCTION: SHH 0x10963ba0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TFrameRangeCondition condition(21, 21, 0), if (c.BoundInWorld(c.combatBound)) { c.RemoveBoundFromWorld(c.combatBound); c.AddBoundToWorld(c.combatBoundGrapple); } c.Coll_EnableOffensive(c.m_capsule_Dhead, true);) // FUNCTION: SHH 0x10963bc0







	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TFrameRangeCondition condition(22, 34, -1), ) // FUNCTION: SHH 0x10963c30
SCRIPT_SEQUENCE_TICK(seq_Feral_Grapple_Attempt, char_script_Feral) // FUNCTION: SHH 0x10963c50
	c.Melee_OfferPerfectDefense("Dodge_R", 18, -1, 15);
	if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f);
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Grapple_Attempt)

// Leaping bite during a run, like Feral_Grapple_Attempt but with extra forward push, a rumble at the start and
// no maul label. The head can hit from frame 27 on. Lands in Feral_Knockdown_AttemptL or R.
short sq_idx_Feral_BackGrapple_Attempt;
SCRIPT_SEQUENCE(seq_Feral_BackGrapple_Attempt, char_script_Feral, "Feral_BackGrapple_Attempt", sq_idx_Feral_BackGrapple_Attempt) // FUNCTION: SHH 0x10963cd0

SCRIPT_SEQUENCE_INIT(seq_Feral_BackGrapple_Attempt) // FUNCTION: SHH 0x10963d20
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_LeapingBite_AttemptF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_BackGrapple_Attempt) // FUNCTION: SHH 0x10963d60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10963ec0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bJumpInAir = false; c.Coll_EnableOffensive(c.m_capsule_Dhead, false); c.Coll_CapsuleScale(c.m_capsule_Dhead, 1.0f, 1.0f); if (c.BoundInWorld(c.combatBoundGrapple)) { c.RemoveBoundFromWorld(c.combatBoundGrapple); c.AddBoundToWorld(c.combatBound); }) // FUNCTION: SHH 0x10963ee0








	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.InTargetFOV(180.0f, 6, false)) { c.Blend(sq_idx_Feral_Knockdown_AttemptR, 1, 0, false); } else { c.Blend(sq_idx_Feral_Knockdown_AttemptL, 1, 0, false); }) // FUNCTION: SHH 0x10963f70





	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TFrameRangeCondition condition(0, 26, -1), ) // FUNCTION: SHH 0x10963fd0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TFrameRangeCondition condition(27, 27, 0), c.Anim_SetSpeed(1.0f, 0); if (c.BoundInWorld(c.combatBound)) { c.RemoveBoundFromWorld(c.combatBound); c.AddBoundToWorld(c.combatBoundGrapple); } c.Coll_EnableOffensive(c.m_capsule_Dhead, true); c.Coll_CapsuleScale(c.m_capsule_Dhead, 1.0f, 1.0f);) // FUNCTION: SHH 0x10963ff0








	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TFrameRangeCondition condition(28, 34, -1), ) // FUNCTION: SHH 0x10964090
SCRIPT_SEQUENCE_TICK(seq_Feral_BackGrapple_Attempt, char_script_Feral) // FUNCTION: SHH 0x109640b0
	if (c.Anim_GetTick(0) <= 11)
	{
		c.PlayRumble("Attack3", 0.25f, 0.0f, 0.0f, false, 60.0f);
		c.Phys_Nudge(0.0f, 0.0f, 5.0f);
	}
	else
	{
		c.Phys_Nudge(0.0f, 0.0f, 20.0f);
	}
	c.Melee_OfferPerfectDefense("Dodge_R", 24, -1, 15);
	if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_BackGrapple_Attempt)

// Leaping bite out of a side step to the right. The head can hit from frame 46 on.
short sq_idx_Feral_Grapple_Attempt_StalkRight;
SCRIPT_SEQUENCE(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, "Feral_Grapple_Attempt_StalkRight", sq_idx_Feral_Grapple_Attempt_StalkRight) // FUNCTION: SHH 0x109641b0

SCRIPT_SEQUENCE_INIT(seq_Feral_Grapple_Attempt_StalkRight) // FUNCTION: SHH 0x10964200
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_LeapingBite_AttemptF_R";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Grapple_Attempt_StalkRight) // FUNCTION: SHH 0x10964240
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109643c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iRandomGrapple = c.giRandom(1, 2); if (c.iRandomGrapple == 1) { c.SetLabel("ArmMaul"); } else { c.SetLabel("FaceMaul"); }) // FUNCTION: SHH 0x109643e0











	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bJumpInAir = false; c.ClearLabel(); c.Coll_EnableOffensive(c.m_capsule_Dhead, false); c.Coll_CapsuleScale(c.m_capsule_Dhead, 1.0f, 1.0f); if (c.BoundInWorld(c.combatBoundGrapple)) { c.RemoveBoundFromWorld(c.combatBoundGrapple); c.AddBoundToWorld(c.combatBound); }) // FUNCTION: SHH 0x10964440









	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.InTargetFOV(180.0f, 6, false)) { c.Blend(sq_idx_Feral_Knockdown_AttemptR, 1, 0, false); } else { c.Blend(sq_idx_Feral_Knockdown_AttemptL, 1, 0, false); }) // FUNCTION: SHH 0x109644e0





	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10964540
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TFrameRangeCondition condition(46, 46, 0), c.bJumpInAir = true; if (c.BoundInWorld(c.combatBound)) { c.RemoveBoundFromWorld(c.combatBound); c.AddBoundToWorld(c.combatBoundGrapple); } c.Coll_EnableOffensive(c.m_capsule_Dhead, true); c.Coll_CapsuleScale(c.m_capsule_Dhead, 1.0f, 1.0f);) // FUNCTION: SHH 0x10964560








	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TFrameRangeCondition condition(47, 58, -1), ) // FUNCTION: SHH 0x109645f0
SCRIPT_SEQUENCE_TICK(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral) // FUNCTION: SHH 0x10964610
	c.Melee_OfferPerfectDefense("Dodge_R", 39, -1, 15);
	if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f);
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Grapple_Attempt_StalkRight)

// Leaping bite out of a side step to the left, the mirror image of the one to the right. The head can hit from
// frame 46 on.
short sq_idx_Feral_Grapple_Attempt_StalkLeft;
SCRIPT_SEQUENCE(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, "Feral_Grapple_Attempt_StalkLeft", sq_idx_Feral_Grapple_Attempt_StalkLeft) // FUNCTION: SHH 0x10964690

SCRIPT_SEQUENCE_INIT(seq_Feral_Grapple_Attempt_StalkLeft) // FUNCTION: SHH 0x109646e0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_LeapingBite_AttemptF_L";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Grapple_Attempt_StalkLeft) // FUNCTION: SHH 0x10964720
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109648a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iRandomGrapple = c.giRandom(1, 2); if (c.iRandomGrapple == 1) { c.SetLabel("ArmMaul"); } else { c.SetLabel("FaceMaul"); }) // FUNCTION: SHH 0x109648c0











	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bJumpInAir = false; c.ClearLabel(); c.Coll_EnableOffensive(c.m_capsule_Dhead, false); c.Coll_CapsuleScale(c.m_capsule_Dhead, 1.0f, 1.0f); if (c.BoundInWorld(c.combatBoundGrapple)) { c.RemoveBoundFromWorld(c.combatBoundGrapple); c.AddBoundToWorld(c.combatBound); }) // FUNCTION: SHH 0x10964920









	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.InTargetFOV(180.0f, 6, false)) { c.Blend(sq_idx_Feral_Knockdown_AttemptR, 1, 0, false); } else { c.Blend(sq_idx_Feral_Knockdown_AttemptL, 1, 0, false); }) // FUNCTION: SHH 0x109649c0





	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10964a20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TFrameRangeCondition condition(46, 46, 0), c.bJumpInAir = true; if (c.BoundInWorld(c.combatBound)) { c.RemoveBoundFromWorld(c.combatBound); c.AddBoundToWorld(c.combatBoundGrapple); } c.Coll_EnableOffensive(c.m_capsule_Dhead, true); c.Coll_CapsuleScale(c.m_capsule_Dhead, 1.0f, 1.0f);) // FUNCTION: SHH 0x10964a40








	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TFrameRangeCondition condition(47, 58, -1), ) // FUNCTION: SHH 0x10964ad0
SCRIPT_SEQUENCE_TICK(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral) // FUNCTION: SHH 0x10964af0
	c.Melee_OfferPerfectDefense("Dodge_R", 39, -1, 15);
	if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f);
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Grapple_Attempt_StalkLeft)

// Lands on the left after a leaping bite that did not turn into a grapple, then returns to normal behaviour.
// The Feral counts as in the air until frame 26.
short sq_idx_Feral_Knockdown_AttemptL;
SCRIPT_SEQUENCE(seq_Feral_Knockdown_AttemptL, char_script_Feral, "Feral_Knockdown_AttemptL", sq_idx_Feral_Knockdown_AttemptL) // FUNCTION: SHH 0x10964b70

SCRIPT_SEQUENCE_INIT(seq_Feral_Knockdown_AttemptL) // FUNCTION: SHH 0x10964bc0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_speed = 0.8f;
	m_animName = "FRL_LeapingBite_AttemptL_lower";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Knockdown_AttemptL) // FUNCTION: SHH 0x10964c00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10964e20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bJumpInAir = true;) // FUNCTION: SHH 0x10964e40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10964e60


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bJumpInAir = false;) // FUNCTION: SHH 0x10964e90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10964eb0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TFrameRangeCondition condition(17, 17, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10964ed0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TFrameRangeCondition condition(18, 25, -1), ) // FUNCTION: SHH 0x10964f00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TFrameRangeCondition condition(26, 26, 0),

		c.bJumpInAir = false;) // FUNCTION: SHH 0x10964f20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TFrameRangeCondition condition(27, 30, -1), ) // FUNCTION: SHH 0x10964f40
SCRIPT_SEQUENCE_TICK(seq_Feral_Knockdown_AttemptL, char_script_Feral) // FUNCTION: SHH 0x10964f60
	c.Anim_Translate(true, false, true); if (c.Anim_GetTick(0) <= 10) { c.Phys_Nudge(-4.0f, 0.0f, 3.0f); }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Knockdown_AttemptL)

// Lands on the right after a leaping bite that did not turn into a grapple, then returns to normal behaviour.
// The Feral counts as in the air until frame 26.
short sq_idx_Feral_Knockdown_AttemptR;
SCRIPT_SEQUENCE(seq_Feral_Knockdown_AttemptR, char_script_Feral, "Feral_Knockdown_AttemptR", sq_idx_Feral_Knockdown_AttemptR) // FUNCTION: SHH 0x10964fd0

SCRIPT_SEQUENCE_INIT(seq_Feral_Knockdown_AttemptR) // FUNCTION: SHH 0x10965020
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_speed = 0.6f;
	m_animName = "FRL_LeapingBite_AttemptR_lower";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Knockdown_AttemptR) // FUNCTION: SHH 0x10965060
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10965280
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bJumpInAir = true;) // FUNCTION: SHH 0x109652a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109652c0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bJumpInAir = false;) // FUNCTION: SHH 0x109652f0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10965310
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TFrameRangeCondition condition(17, 17, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10965330

	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TFrameRangeCondition condition(18, 25, -1), ) // FUNCTION: SHH 0x10965360
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TFrameRangeCondition condition(26, 26, 0),

		c.bJumpInAir = false;) // FUNCTION: SHH 0x10965380
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TFrameRangeCondition condition(27, 30, -1), ) // FUNCTION: SHH 0x109653a0
SCRIPT_SEQUENCE_TICK(seq_Feral_Knockdown_AttemptR, char_script_Feral) // FUNCTION: SHH 0x109653c0
	c.Anim_Translate(true, false, true); if (c.Anim_GetTick(0) <= 10) { c.Phys_Nudge(3.0f, 0.0f, 3.0f); }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Knockdown_AttemptR)

// Claw swipe from the front. Starts slowly (0.35 times normal speed) up to frame 9 and slides towards the
// target from frame 18. The claws can hit from frame 23 to 36, and the Feral is marked as vulnerable meanwhile.
short sq_idx_Feral_ClawSwipe;
SCRIPT_SEQUENCE(seq_Feral_ClawSwipe, char_script_Feral, "Feral_ClawSwipe", sq_idx_Feral_ClawSwipe) // FUNCTION: SHH 0x10965430

SCRIPT_SEQUENCE_INIT(seq_Feral_ClawSwipe) // FUNCTION: SHH 0x10965480
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_ClawSwipe_v2";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ClawSwipe) // FUNCTION: SHH 0x109654c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109658d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_SetSpeed(0.35f, 0);) // FUNCTION: SHH 0x109658f0





	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, false); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, false);) // FUNCTION: SHH 0x10965920








	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10965960


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x10965990
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(9, 9, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109659b0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(10, 17, -1), ) // FUNCTION: SHH 0x109659e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(18, 18, 0), c.Home(20, 0, 0, 25.0f, 100.0f, 0);) // FUNCTION: SHH 0x10965a00



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(19, 22, -1), ) // FUNCTION: SHH 0x10965a40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(23, 23, 0), c.CurSequence_SetCategory(_sqcat_vulnerable, true, -1); c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, true); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, true);) // FUNCTION: SHH 0x10965a60






	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(24, 35, -1), ) // FUNCTION: SHH 0x10965ab0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(36, 36, 0), c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, false); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, false); c.CurSequence_SetCategory(_sqcat_vulnerable, false, -1);) // FUNCTION: SHH 0x10965ad0






	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(37, 57, -1), ) // FUNCTION: SHH 0x10965b20






	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(58, 58, 0), ) // FUNCTION: SHH 0x10965b40






	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(59, -1, -1), ) // FUNCTION: SHH 0x10965b60
SCRIPT_SEQUENCE_TICK(seq_Feral_ClawSwipe, char_script_Feral) // FUNCTION: SHH 0x10965b80
	c.Melee_OfferPerfectDefense("Dodge_L", 13, 13, 10);


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ClawSwipe)

// Claw swipe out of a side step to the left. The claws can hit from frame 31 to 39, and the Feral is marked as
// vulnerable meanwhile.
short sq_idx_Feral_ClawSwipe_StalkLeft;
SCRIPT_SEQUENCE(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, "Feral_ClawSwipe_StalkLeft", sq_idx_Feral_ClawSwipe_StalkLeft) // FUNCTION: SHH 0x10965bc0

SCRIPT_SEQUENCE_INIT(seq_Feral_ClawSwipe_StalkLeft) // FUNCTION: SHH 0x10965c10
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "FRL_ClawSwipe_L";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ClawSwipe_StalkLeft) // FUNCTION: SHH 0x10965c50
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10965e70














	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10965e90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, false); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, false);) // FUNCTION: SHH 0x10965eb0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10965ef0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TFrameRangeCondition condition(0, 30, -1), ) // FUNCTION: SHH 0x10965f20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TFrameRangeCondition condition(31, 31, 0), c.CurSequence_SetCategory(_sqcat_vulnerable, true, -1); c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, true); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, true);) // FUNCTION: SHH 0x10965f40



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TFrameRangeCondition condition(32, 38, -1), ) // FUNCTION: SHH 0x10965f90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TFrameRangeCondition condition(39, 39, 0), c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, false); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, false); c.CurSequence_SetCategory(_sqcat_vulnerable, false, -1);) // FUNCTION: SHH 0x10965fb0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x10966000
SCRIPT_SEQUENCE_TICK(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral) // FUNCTION: SHH 0x10966020
	c.Melee_OfferPerfectDefense("Dodge_L", 23, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ClawSwipe_StalkLeft)

// Claw swipe out of a side step to the right, with the same timing as the one to the left. The sound number it
// picks at the start is never used.
short sq_idx_Feral_ClawSwipe_StalkRight;
SCRIPT_SEQUENCE(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, "Feral_ClawSwipe_StalkRight", sq_idx_Feral_ClawSwipe_StalkRight) // FUNCTION: SHH 0x10966060

SCRIPT_SEQUENCE_INIT(seq_Feral_ClawSwipe_StalkRight) // FUNCTION: SHH 0x109660b0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "FRL_ClawSwipe_R";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ClawSwipe_StalkRight) // FUNCTION: SHH 0x109660f0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10966310
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iSoundVar = c.giRandom(1, 3);) // FUNCTION: SHH 0x10966330














	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, false); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, false);) // FUNCTION: SHH 0x10966360


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109663a0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TFrameRangeCondition condition(0, 30, -1), ) // FUNCTION: SHH 0x109663d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TFrameRangeCondition condition(31, 31, 0), c.CurSequence_SetCategory(_sqcat_vulnerable, true, -1); c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, true); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, true);) // FUNCTION: SHH 0x109663f0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TFrameRangeCondition condition(32, 38, -1), ) // FUNCTION: SHH 0x10966440
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TFrameRangeCondition condition(39, 39, 0), c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, false); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, false); c.CurSequence_SetCategory(_sqcat_vulnerable, false, -1);) // FUNCTION: SHH 0x10966460



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x109664b0
SCRIPT_SEQUENCE_TICK(seq_Feral_ClawSwipe_StalkRight, char_script_Feral) // FUNCTION: SHH 0x109664d0
	c.Melee_OfferPerfectDefense("Dodge_L", 23, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ClawSwipe_StalkRight)









// Head butt to the left during a run. The clip almost stops at frame 17 while the Feral turns to its target,
// unless the target is making a perfect dodge, and runs on from frame 19. The head can hit from frame 20 to 35.
short sq_idx_Feral_HeadButt_Left;
SCRIPT_SEQUENCE(seq_Feral_HeadButt_Left, char_script_Feral, "Feral_HeadButt_Left", sq_idx_Feral_HeadButt_Left) // FUNCTION: SHH 0x10966510

SCRIPT_SEQUENCE_INIT(seq_Feral_HeadButt_Left) // FUNCTION: SHH 0x10966560
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_run);

	m_animName = "FRL_HeadButtL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_HeadButt_Left) // FUNCTION: SHH 0x109665b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10966a10




	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10966a30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10966a50









	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10966a80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10966aa0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(17, 17, 0), c.CurSequence_SetCategory(_sqcat_vulnerable, true, -1); c.Anim_SetSpeed(0.1f, 0); if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f); }) // FUNCTION: SHH 0x10966ac0






	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(18, 18, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f); }) // FUNCTION: SHH 0x10966b40



	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(19, 19, 0), c.Anim_SetSpeed(1.0f, 0); if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f); }) // FUNCTION: SHH 0x10966ba0





	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(20, 20, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, true); if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f); }) // FUNCTION: SHH 0x10966c10









	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(21, 21, 0), ) // FUNCTION: SHH 0x10966c80


	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(22, 22, 0), ) // FUNCTION: SHH 0x10966ca0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(23, 29, -1), ) // FUNCTION: SHH 0x10966cc0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(30, 30, 0), ) // FUNCTION: SHH 0x10966ce0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(31, 34, -1), ) // FUNCTION: SHH 0x10966d00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(35, 35, 0),


		c.Coll_EnableOffensive(c.m_capsule_Dhead, false);
		c.CurSequence_SetCategory(66, false, -1);) // FUNCTION: SHH 0x10966d20



	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(36, -1, -1), ) // FUNCTION: SHH 0x10966d60
SCRIPT_SEQUENCE_TICK(seq_Feral_HeadButt_Left, char_script_Feral) // FUNCTION: SHH 0x10966d80
	c.Melee_OfferPerfectDefense("Dodge_L", 20, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_HeadButt_Left)

// Head butt to the right during a run. Unlike the one to the left it does not slow down or turn towards the
// target. The head can hit from frame 20 to 30.
short sq_idx_Feral_HeadButt_Right;
SCRIPT_SEQUENCE(seq_Feral_HeadButt_Right, char_script_Feral, "Feral_HeadButt_Right", sq_idx_Feral_HeadButt_Right) // FUNCTION: SHH 0x10966dc0

SCRIPT_SEQUENCE_INIT(seq_Feral_HeadButt_Right) // FUNCTION: SHH 0x10966e10
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_run);

	m_animName = "FRL_HeadButtR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_HeadButt_Right) // FUNCTION: SHH 0x10966e60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10967070

	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10967090
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109670b0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x109670e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TFrameRangeCondition condition(20, 20, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, true);) // FUNCTION: SHH 0x10967100





	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TFrameRangeCondition condition(21, 29, -1), ) // FUNCTION: SHH 0x10967130
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TFrameRangeCondition condition(30, 30, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, false);) // FUNCTION: SHH 0x10967150

	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10967180
SCRIPT_SEQUENCE_TICK(seq_Feral_HeadButt_Right, char_script_Feral) // FUNCTION: SHH 0x109671a0
	c.Melee_OfferPerfectDefense("Dodge_R", 20, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_HeadButt_Right)










































































































































































// Run towards the target from which the AI can go straight into a swipe or a leaping bite. Ends early when the
// target is within 100 or behind the Feral; otherwise it speeds up into Feral_RunF_Attack2.
short sq_idx_Feral_RunF_Attack;
SCRIPT_SEQUENCE(seq_Feral_RunF_Attack, char_script_Feral, "Feral_RunF_Attack", sq_idx_Feral_RunF_Attack) // FUNCTION: SHH 0x109671e0

SCRIPT_SEQUENCE_INIT(seq_Feral_RunF_Attack) // FUNCTION: SHH 0x10967230
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);



	m_speed = 0.8f;
	m_animName = "FRL_RunF_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_RunF_Attack) // FUNCTION: SHH 0x10967280
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10967360
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SoundPlay(c.sfxFeralRun, 1.0f);) // FUNCTION: SHH 0x10967380


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxFeralRun);) // FUNCTION: SHH 0x109673b0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Blend(sq_idx_Feral_RunF_Attack2, 0, 10, false);

		c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x109673e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10967430
SCRIPT_SEQUENCE_TICK(seq_Feral_RunF_Attack, char_script_Feral) // FUNCTION: SHH 0x10967450
	if (c.Target_DistanceWithin(100.0f, -1) || !c.TargetInFOV(180.0f, 0, false, c.stalkTarget))
	{
		c.BlendFromCommittedState(-1, -1);
	}
	else
	{
		c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24);
		c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_Grapple_Attempt, 0, 10, true, 24);
		c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_BackGrapple_Attempt, 0, 10, true, 24);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_RunF_Attack)

// The fast scurry after Feral_RunF_Attack, with the same attacks and the same early end. Returns to normal
// behaviour after one clip.
short sq_idx_Feral_RunF_Attack2;
SCRIPT_SEQUENCE(seq_Feral_RunF_Attack2, char_script_Feral, "Feral_RunF_Attack2", sq_idx_Feral_RunF_Attack2) // FUNCTION: SHH 0x10967550

SCRIPT_SEQUENCE_INIT(seq_Feral_RunF_Attack2) // FUNCTION: SHH 0x109675a0
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);


	m_speed = 0.8f;
	m_animName = "FRL_ScurryF";


SCRIPT_SEQUENCE_EVENTS(seq_Feral_RunF_Attack2) // FUNCTION: SHH 0x109675f0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack2, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109676d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack2, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SoundPlay(c.sfxFeralSprint, 1.0f);) // FUNCTION: SHH 0x109676f0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack2, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxFeralSprint);) // FUNCTION: SHH 0x10967720


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack2, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10967750
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack2, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10967790
SCRIPT_SEQUENCE_TICK(seq_Feral_RunF_Attack2, char_script_Feral) // FUNCTION: SHH 0x109677b0
	if (c.Target_DistanceWithin(100.0f, -1) || !c.TargetInFOV(180.0f, 0, false, c.stalkTarget))
	{
		c.BlendFromCommittedState(-1, -1);
	}
	else
	{
		c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24);
		c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_Grapple_Attempt, 0, 10, true, 24);
		c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_BackGrapple_Attempt, 0, 10, true, 24);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_RunF_Attack2)









// Bite to the left during a run, aimed at the target at frame 17. The head can hit from frame 24 to 34. The
// target gets no chance for a perfect dodge.
short sq_idx_Feral_Chomp_Left;
SCRIPT_SEQUENCE(seq_Feral_Chomp_Left, char_script_Feral, "Feral_Chomp_Left", sq_idx_Feral_Chomp_Left) // FUNCTION: SHH 0x109678b0

SCRIPT_SEQUENCE_INIT(seq_Feral_Chomp_Left) // FUNCTION: SHH 0x10967900
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_run);

	m_animName = "FRL_Run_ChompL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Chomp_Left) // FUNCTION: SHH 0x10967950
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10967be0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10967c00


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10967c30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(17, 17, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, -15, 0.0f); }) // FUNCTION: SHH 0x10967c50



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(18, 23, -1), ) // FUNCTION: SHH 0x10967cb0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(24, 24, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, true);) // FUNCTION: SHH 0x10967cd0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(25, 33, -1), ) // FUNCTION: SHH 0x10967d00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(34, 34, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, false);) // FUNCTION: SHH 0x10967d20


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(35, -1, -1), ) // FUNCTION: SHH 0x10967d50
SCRIPT_SEQUENCE_TICK(seq_Feral_Chomp_Left, char_script_Feral) // FUNCTION: SHH 0x10967d70

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Chomp_Left)

// Bite to the right during a run, aimed at the target at frame 17. The head can hit from frame 24 to 34. The
// target gets no chance for a perfect dodge.
short sq_idx_Feral_Chomp_Right;
SCRIPT_SEQUENCE(seq_Feral_Chomp_Right, char_script_Feral, "Feral_Chomp_Right", sq_idx_Feral_Chomp_Right) // FUNCTION: SHH 0x10967da0

SCRIPT_SEQUENCE_INIT(seq_Feral_Chomp_Right) // FUNCTION: SHH 0x10967df0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_run);

	m_animName = "FRL_Run_ChompR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Chomp_Right) // FUNCTION: SHH 0x10967e40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109680d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109680f0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10968120
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(17, 17, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 15, 0.0f); }) // FUNCTION: SHH 0x10968140



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(18, 23, -1), ) // FUNCTION: SHH 0x109681a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(24, 24, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, true);) // FUNCTION: SHH 0x109681c0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(25, 33, -1), ) // FUNCTION: SHH 0x109681f0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(34, 34, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, false);) // FUNCTION: SHH 0x10968210


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(35, -1, -1), ) // FUNCTION: SHH 0x10968240
SCRIPT_SEQUENCE_TICK(seq_Feral_Chomp_Right, char_script_Feral) // FUNCTION: SHH 0x10968260

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Chomp_Right)










// Pause before an attack, turned to the target. At frame 55 the AI can start a charge, a swipe or, outside
// bounds that forbid Feral takedowns and with the target at about the same height, a leaping bite. Despite the
// name it plays an idle clip and no howl.
short sq_idx_Feral_Howl;
SCRIPT_SEQUENCE(seq_Feral_Howl, char_script_Feral, "Feral_Howl", sq_idx_Feral_Howl) // FUNCTION: SHH 0x10968290

SCRIPT_SEQUENCE_INIT(seq_Feral_Howl) // FUNCTION: SHH 0x109682e0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_Stalk_Idle2";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Howl) // FUNCTION: SHH 0x10968320
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10968480
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iSoundVar = c.giRandom(1, 2);) // FUNCTION: SHH 0x109684a0










	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109684d0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TFrameRangeCondition condition(0, 54, -1), ) // FUNCTION: SHH 0x10968500
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TFrameRangeCondition condition(55, 55, 0), if (c.IsInInfoBound(31, 0, 0, 0)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_Charge, 0, 10, true, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24); } else { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_Charge, 0, 10, true, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24); if (c.rTargetHeightDiff <= 15.0f) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_Grapple_Attempt, 0, 10, true, 24); } }) // FUNCTION: SHH 0x10968520


























	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TFrameRangeCondition condition(56, -1, -1), ) // FUNCTION: SHH 0x10968640
SCRIPT_SEQUENCE_TICK(seq_Feral_Howl, char_script_Feral) // FUNCTION: SHH 0x10968660
	if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Howl)

// Charges at the target. At frame 16 the AI can go into a quick bite, a swipe or, under the same limits as in
// Feral_Howl, a leaping bite. Otherwise it goes on to Feral_Charge1.
short sq_idx_Feral_Charge;
SCRIPT_SEQUENCE(seq_Feral_Charge, char_script_Feral, "Feral_Charge", sq_idx_Feral_Charge) // FUNCTION: SHH 0x109686d0

SCRIPT_SEQUENCE_INIT(seq_Feral_Charge) // FUNCTION: SHH 0x10968720
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_ScurryF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Charge) // FUNCTION: SHH 0x10968760
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109688e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SoundPlay(c.sfxFeralSprint, 1.0f);) // FUNCTION: SHH 0x10968900


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxFeralSprint);) // FUNCTION: SHH 0x10968930


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_Charge1, 0, 0, false);) // FUNCTION: SHH 0x10968960


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10968990
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TFrameRangeCondition condition(16, 16, 0), if (c.IsInInfoBound(31, 0, 0, 0)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_QuickBite, 0, 10, true, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24); } else { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_QuickBite, 0, 10, true, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24); if (c.rTargetHeightDiff <= 15.0f) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_Grapple_Attempt, 0, 10, true, 24); } }) // FUNCTION: SHH 0x109689b0














	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10968ad0
SCRIPT_SEQUENCE_TICK(seq_Feral_Charge, char_script_Feral) // FUNCTION: SHH 0x10968af0
	if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Charge)

// Second leg of the charge, with the same clip and the same attacks to choose from, here between frames 8 and
// 16. Returns to normal behaviour at the end.
short sq_idx_Feral_Charge1;
SCRIPT_SEQUENCE(seq_Feral_Charge1, char_script_Feral, "Feral_Charge1", sq_idx_Feral_Charge1) // FUNCTION: SHH 0x10968b60

SCRIPT_SEQUENCE_INIT(seq_Feral_Charge1) // FUNCTION: SHH 0x10968bb0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_ScurryF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Charge1) // FUNCTION: SHH 0x10968bf0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10968d70
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SoundPlay(c.sfxFeralSprint, 1.0f);) // FUNCTION: SHH 0x10968d90


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxFeralSprint);) // FUNCTION: SHH 0x10968dc0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10968df0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TFrameRangeCondition condition(0, 7, -1), ) // FUNCTION: SHH 0x10968e20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TFrameRangeCondition condition(8, 16, -1), if (c.IsInInfoBound(31, 0, 0, 0)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_QuickBite, 0, 10, true, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24); } else { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_QuickBite, 0, 10, true, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24); if (c.rTargetHeightDiff <= 15.0f) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_Grapple_Attempt, 0, 10, true, 24); } }) // FUNCTION: SHH 0x10968e40














	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10968f60
SCRIPT_SEQUENCE_TICK(seq_Feral_Charge1, char_script_Feral) // FUNCTION: SHH 0x10968f80
	if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Charge1)










// Quick bite. The head can hit from frame 26 to 40, and the target gets its chance for a perfect dodge to the
// left before that. Sets bVulnerable during the bite, but nothing reads that flag.
short sq_idx_Feral_QuickBite;
SCRIPT_SEQUENCE(seq_Feral_QuickBite, char_script_Feral, "Feral_QuickBite", sq_idx_Feral_QuickBite) // FUNCTION: SHH 0x10968ff0

SCRIPT_SEQUENCE_INIT(seq_Feral_QuickBite) // FUNCTION: SHH 0x10969040
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_QuickBite";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_QuickBite) // FUNCTION: SHH 0x10969080
	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10969300










	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10969320
	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10969340


	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dhead, false);) // FUNCTION: SHH 0x10969370


	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(0, 24, -1), ) // FUNCTION: SHH 0x109693a0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(25, 25, 0),
		c.bVulnerable = true;) // FUNCTION: SHH 0x109693c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(26, 26, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, true);) // FUNCTION: SHH 0x109693e0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(27, 39, -1), ) // FUNCTION: SHH 0x10969410
	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(40, 40, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, false); c.bVulnerable = false;) // FUNCTION: SHH 0x10969430









	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x10969470
SCRIPT_SEQUENCE_TICK(seq_Feral_QuickBite, char_script_Feral) // FUNCTION: SHH 0x10969490
	c.Melee_OfferPerfectDefense("Dodge_L", 14, 24, 5);
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_QuickBite)
