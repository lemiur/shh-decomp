// SHV_Sepulcher_SeqReaction.cpp
#include "SHV_SepulcherCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"






// The hanging boss swings when a meat sack in front of it or behind it is hit.
short sq_idx_Sepul_Susp_R1_Front;
SCRIPT_SEQUENCE(seq_Sepul_Susp_R1_Front, char_script_Sepulcher, "Sepul_Susp_R1_Front", sq_idx_Sepul_Susp_R1_Front) // FUNCTION: SHH 0x10a77130
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_R1_Front) // FUNCTION: SHH 0x10a77180
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "r1_susp_front";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_R1_Front) // FUNCTION: SHH 0x10a771b0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Front, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a77250
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Front, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a77270


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Front, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a772a0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_R1_Front, char_script_Sepulcher) // FUNCTION: SHH 0x10a772c0

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_R1_Front)


// The hanging boss swings when a meat sack on its right is hit.
short sq_idx_Sepul_Susp_R1_Right;
SCRIPT_SEQUENCE(seq_Sepul_Susp_R1_Right, char_script_Sepulcher, "Sepul_Susp_R1_Right", sq_idx_Sepul_Susp_R1_Right) // FUNCTION: SHH 0x10a772f0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_R1_Right) // FUNCTION: SHH 0x10a77340
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "r1_susp_frontr";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_R1_Right) // FUNCTION: SHH 0x10a77370
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Right, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a77410
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Right, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a77430


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Right, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a77460
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_R1_Right, char_script_Sepulcher) // FUNCTION: SHH 0x10a77480

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_R1_Right)


// The hanging boss swings when a meat sack on its left is hit.
short sq_idx_Sepul_Susp_R1_Left;
SCRIPT_SEQUENCE(seq_Sepul_Susp_R1_Left, char_script_Sepulcher, "Sepul_Susp_R1_Left", sq_idx_Sepul_Susp_R1_Left) // FUNCTION: SHH 0x10a774b0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_R1_Left) // FUNCTION: SHH 0x10a77500
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "r1_susp_frontl";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_R1_Left) // FUNCTION: SHH 0x10a77530
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Left, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a775d0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Left, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a775f0


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Left, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a77620
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_R1_Left, char_script_Sepulcher) // FUNCTION: SHH 0x10a77640

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_R1_Left)








// Reaction to a hit on the left arm while it is stuck in the ground after a slam. The boss then collapses,
// starting from frame 20 of that clip.
short sq_idx_Sepul_Upr_R2_Slam_LArm;
SCRIPT_SEQUENCE(seq_Sepul_Upr_R2_Slam_LArm, char_script_Sepulcher, "Sepul_Upr_R2_Slam_LArm", sq_idx_Sepul_Upr_R2_Slam_LArm) // FUNCTION: SHH 0x10a77670
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_R2_Slam_LArm) // FUNCTION: SHH 0x10a776c0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "r2_upr_slam_larm";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_R2_Slam_LArm) // FUNCTION: SHH 0x10a77700
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Slam_LArm, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a777a0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Slam_LArm, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Sepul_Upr_R3_Collapse, 20, 10, false);) // FUNCTION: SHH 0x10a777c0




	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Slam_LArm, char_script_Sepulcher, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x10a777f0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_R2_Slam_LArm, char_script_Sepulcher) // FUNCTION: SHH 0x10a77810

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_R2_Slam_LArm)


// Reaction to a hit on the right arm while it is stuck after a slam. Leads to the collapse like the left one.
short sq_idx_Sepul_Upr_R2_Slam_RArm;
SCRIPT_SEQUENCE(seq_Sepul_Upr_R2_Slam_RArm, char_script_Sepulcher, "Sepul_Upr_R2_Slam_RArm", sq_idx_Sepul_Upr_R2_Slam_RArm) // FUNCTION: SHH 0x10a77840
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_R2_Slam_RArm) // FUNCTION: SHH 0x10a77890
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "r2_upr_slam_rarm";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_R2_Slam_RArm) // FUNCTION: SHH 0x10a778d0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Slam_RArm, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a77970

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Slam_RArm, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Sepul_Upr_R3_Collapse, 20, 10, false);) // FUNCTION: SHH 0x10a77990




	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Slam_RArm, char_script_Sepulcher, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x10a779c0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_R2_Slam_RArm, char_script_Sepulcher) // FUNCTION: SHH 0x10a779e0

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_R2_Slam_RArm)


// Reaction to a hit on the left arm while it is stuck after a smash. Leads to the collapse.
short sq_idx_Sepul_Upr_R2_Smash_LArm;
SCRIPT_SEQUENCE(seq_Sepul_Upr_R2_Smash_LArm, char_script_Sepulcher, "Sepul_Upr_R2_Smash_LArm", sq_idx_Sepul_Upr_R2_Smash_LArm) // FUNCTION: SHH 0x10a77a10
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_R2_Smash_LArm) // FUNCTION: SHH 0x10a77a60
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "r2_upr_smash_larm";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_R2_Smash_LArm) // FUNCTION: SHH 0x10a77aa0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Smash_LArm, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a77b40

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Smash_LArm, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Sepul_Upr_R3_Collapse, 20, 10, false);) // FUNCTION: SHH 0x10a77b60




	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Smash_LArm, char_script_Sepulcher, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x10a77b90
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_R2_Smash_LArm, char_script_Sepulcher) // FUNCTION: SHH 0x10a77bb0

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_R2_Smash_LArm)


// Reaction to a hit on the right arm while it is stuck after a smash. Leads to the collapse.
short sq_idx_Sepul_Upr_R2_Smash_RArm;
SCRIPT_SEQUENCE(seq_Sepul_Upr_R2_Smash_RArm, char_script_Sepulcher, "Sepul_Upr_R2_Smash_RArm", sq_idx_Sepul_Upr_R2_Smash_RArm) // FUNCTION: SHH 0x10a77be0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_R2_Smash_RArm) // FUNCTION: SHH 0x10a77c30
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "r2_upr_smash_rarm";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_R2_Smash_RArm) // FUNCTION: SHH 0x10a77c70
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Smash_RArm, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a77d10

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Smash_RArm, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Sepul_Upr_R3_Collapse, 20, 10, false);) // FUNCTION: SHH 0x10a77d30




	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Smash_RArm, char_script_Sepulcher, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x10a77d60
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_R2_Smash_RArm, char_script_Sepulcher) // FUNCTION: SHH 0x10a77d80

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_R2_Smash_RArm)


// The upright boss collapses and starts the 4 second stun timer. From frame 52 on its head has a collision
// bound and is what attackers aim at. Goes on to the finishable loop if the death blow has already been struck,
// otherwise to the stunned loop.
short sq_idx_Sepul_Upr_R3_Collapse;
SCRIPT_SEQUENCE(seq_Sepul_Upr_R3_Collapse, char_script_Sepulcher, "Sepul_Upr_R3_Collapse", sq_idx_Sepul_Upr_R3_Collapse) // FUNCTION: SHH 0x10a77db0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_R3_Collapse) // FUNCTION: SHH 0x10a77e00
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_stunned);
	m_animName = "r3_upr_collapse";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_R3_Collapse) // FUNCTION: SHH 0x10a77e40
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R3_Collapse, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a77fa0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R3_Collapse, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bHitWhileArmStuck = false; c.nHitsWhileStunned = 0; c.tCollapseTimer = 4.0f;) // FUNCTION: SHH 0x10a77fc0




	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R3_Collapse, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bIsFinishable) { c.Blend(sq_idx_Sepul_Upr_Finishable, 0, 10, false); } else { c.Blend(sq_idx_Sepul_Upr_Collapse_Loop, 0, 10, false); }) // FUNCTION: SHH 0x10a78010






	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R3_Collapse, char_script_Sepulcher, TFrameRangeCondition condition(0, 51, -1), ) // FUNCTION: SHH 0x10a78070
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R3_Collapse, char_script_Sepulcher, TFrameRangeCondition condition(52, 52, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Collapsed"), TIDStringLiteral("bind_head")); c.SetTargetingBone("bind_head", -1); c.AddBoundToWorld(c.headBound);) // FUNCTION: SHH 0x10a78090



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R3_Collapse, char_script_Sepulcher, TFrameRangeCondition condition(53, -1, -1), ) // FUNCTION: SHH 0x10a781a0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_R3_Collapse, char_script_Sepulcher) // FUNCTION: SHH 0x10a781c0

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_R3_Collapse)

// The boss lies stunned, with a looping sound, until the stun timer has run out; then it gets up. The timer
// stands still while a hit reaction plays instead.
short sq_idx_Sepul_Upr_Collapse_Loop;
SCRIPT_SEQUENCE(seq_Sepul_Upr_Collapse_Loop, char_script_Sepulcher, "Sepul_Upr_Collapse_Loop", sq_idx_Sepul_Upr_Collapse_Loop) // FUNCTION: SHH 0x10a781f0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_Collapse_Loop) // FUNCTION: SHH 0x10a78240
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_animName = "r3_upr_collapse_loop";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_Collapse_Loop) // FUNCTION: SHH 0x10a78290
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Loop, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a78350
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Loop, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SoundPlay(c.sfxSepulStunLoop, 1.0f);) // FUNCTION: SHH 0x10a78370


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Loop, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxSepulStunLoop); c.SoundPlay(c.sfxSepulStunTail, 1.0f);) // FUNCTION: SHH 0x10a783a0



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Loop, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a783e0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_Collapse_Loop, char_script_Sepulcher) // FUNCTION: SHH 0x10a78400
	c.tCollapseTimer--; if ((c.tCollapseTimer < 0)) { c.Blend(sq_idx_Sepul_Upr_Collapse_Recover, 0, 10, false); }



SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_Collapse_Loop)

// The boss lies ready for the finishing move, and a button prompt shows while its target is within 220 units.
// If nothing happens until the timer reaches -4 seconds, it gets up with 30 health.
short sq_idx_Sepul_Upr_Finishable;
SCRIPT_SEQUENCE(seq_Sepul_Upr_Finishable, char_script_Sepulcher, "Sepul_Upr_Finishable", sq_idx_Sepul_Upr_Finishable) // FUNCTION: SHH 0x10a78470
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_Finishable) // FUNCTION: SHH 0x10a784c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_locked);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "r3_upr_collapse_loop";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_Finishable) // FUNCTION: SHH 0x10a78500
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Finishable, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a785c0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Finishable, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SoundPlay(c.sfxSepulStunLoop, 1.0f);) // FUNCTION: SHH 0x10a785e0


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Finishable, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxSepulStunLoop); c.SoundPlay(c.sfxSepulStunTail, 1.0f); c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10a78610




	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Finishable, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a78660
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_Finishable, char_script_Sepulcher) // FUNCTION: SHH 0x10a78680
	if (c.Target_DistanceWithin(220.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}
	c.tCollapseTimer--;
	if ((c.tCollapseTimer < -4.0f))
	{
		c.Blend(sq_idx_Sepul_Upr_Collapse_Recover, 0, 10, false);
		c.Health_SetAmount(30.0f);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_Finishable)


// Death animation of the Sepulcher: simply lies there in the collapsed loop. As the name says, a stand-in.
short sq_idx_Sepul_Upr_Temp_Death;
SCRIPT_SEQUENCE(seq_Sepul_Upr_Temp_Death, char_script_Sepulcher, "Sepul_Upr_Temp_Death", sq_idx_Sepul_Upr_Temp_Death) // FUNCTION: SHH 0x10a78740
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_Temp_Death) // FUNCTION: SHH 0x10a78790
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "r3_upr_collapse_loop";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_Temp_Death) // FUNCTION: SHH 0x10a787c0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Temp_Death, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a78840
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Temp_Death, char_script_Sepulcher, TFrameRangeCondition condition(0, 1, -1), ) // FUNCTION: SHH 0x10a78860
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_Temp_Death, char_script_Sepulcher) // FUNCTION: SHH 0x10a78880

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_Temp_Death)

// Reaction of the collapsed boss to a hit. After the fourth hit, or from the second on if the last one was
// strong, it gets up; otherwise it stays down. After the death blow it becomes finishable.
short sq_idx_Sepul_Upr_Collapse_R1;
SCRIPT_SEQUENCE(seq_Sepul_Upr_Collapse_R1, char_script_Sepulcher, "Sepul_Upr_Collapse_R1", sq_idx_Sepul_Upr_Collapse_R1) // FUNCTION: SHH 0x10a788b0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_Collapse_R1) // FUNCTION: SHH 0x10a78900
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_animName = "R3_Upr_Collapse_Reaction";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_Collapse_R1) // FUNCTION: SHH 0x10a78950
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_R1, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a78a10
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_R1, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.nHitsWhileStunned = c.nHitsWhileStunned + 1;) // FUNCTION: SHH 0x10a78a30

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_R1, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bIsFinishable) { c.Blend(sq_idx_Sepul_Upr_Finishable, 0, 10, false); } else if (c.nHitsWhileStunned >= 4 || (c.nHitsWhileStunned >= 2 && c.GetLastReactionPowerLevel() > 2)) { c.Blend(sq_idx_Sepul_Upr_Collapse_Recover, 0, 10, false); } else { c.Blend(sq_idx_Sepul_Upr_Collapse_Loop, 0, 10, false); }) // FUNCTION: SHH 0x10a78a60










	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_R1, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a78af0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_Collapse_R1, char_script_Sepulcher) // FUNCTION: SHH 0x10a78b10

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_Collapse_R1)

// Reaction of the collapsed boss to a gunshot. From the second hit since the collapse on, it no longer counts
// as stunned and gets up afterwards. After the death blow it becomes finishable instead.
short sq_idx_Sepul_Upr_Collapse_R1_Gun;
SCRIPT_SEQUENCE(seq_Sepul_Upr_Collapse_R1_Gun, char_script_Sepulcher, "Sepul_Upr_Collapse_R1_Gun", sq_idx_Sepul_Upr_Collapse_R1_Gun) // FUNCTION: SHH 0x10a78b40
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_Collapse_R1_Gun) // FUNCTION: SHH 0x10a78b90
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_animName = "R3_Upr_Collapse_Reaction";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_Collapse_R1_Gun) // FUNCTION: SHH 0x10a78be0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_R1_Gun, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a78ca0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_R1_Gun, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.nHitsWhileStunned = c.nHitsWhileStunned + 1; if (c.nHitsWhileStunned >= 2) { c.CurSequence_SetCategory(_sqcat_stunned, false, -1); }) // FUNCTION: SHH 0x10a78cc0



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_R1_Gun, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bIsFinishable) { c.Blend(sq_idx_Sepul_Upr_Finishable, 0, 10, false); } else { if (c.nHitsWhileStunned >= 2) { c.Blend(sq_idx_Sepul_Upr_Collapse_Recover, 0, 10, false); } else { c.Blend(sq_idx_Sepul_Upr_Collapse_Loop, 0, 10, false); } }) // FUNCTION: SHH 0x10a78d10










	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_R1_Gun, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a78d90
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_Collapse_R1_Gun, char_script_Sepulcher) // FUNCTION: SHH 0x10a78db0

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_Collapse_R1_Gun)

// The boss gets up after a collapse. Attackers no longer aim at its head, and the head's collision bound goes
// away at frame 46.
short sq_idx_Sepul_Upr_Collapse_Recover;
SCRIPT_SEQUENCE(seq_Sepul_Upr_Collapse_Recover, char_script_Sepulcher, "Sepul_Upr_Collapse_Recover", sq_idx_Sepul_Upr_Collapse_Recover) // FUNCTION: SHH 0x10a78de0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_Collapse_Recover) // FUNCTION: SHH 0x10a78e30
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "r3_upr_collapse_recover";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_Collapse_Recover) // FUNCTION: SHH 0x10a78e60
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Recover, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a78fc0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Recover, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a78fe0


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Recover, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a79000


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Recover, char_script_Sepulcher, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10a79030
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Recover, char_script_Sepulcher, TFrameRangeCondition condition(46, 46, 0), c.RemoveBoundFromWorld(c.headBound);) // FUNCTION: SHH 0x10a79050

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Recover, char_script_Sepulcher, TFrameRangeCondition condition(47, -1, -1), ) // FUNCTION: SHH 0x10a79080
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_Collapse_Recover, char_script_Sepulcher) // FUNCTION: SHH 0x10a790a0

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_Collapse_Recover)
