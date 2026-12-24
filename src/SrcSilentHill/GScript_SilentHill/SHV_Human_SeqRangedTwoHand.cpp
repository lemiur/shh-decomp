// SHV_Human_SeqRangedTwoHand.cpp
#include "SHV_HumanCharacter.h"
#include "SHV_SequenceCategories.h"
#include "StdDynArray.hpp"






// Standing idle with a shotgun or a rifle, in a loop. The rifle has its own sequences only for firing and
// reloading.
short sq_idx_Shotgun_Idle;
SCRIPT_SEQUENCE(seq_Shotgun_Idle, char_script_Human, "Shotgun_Idle", sq_idx_Shotgun_Idle) // FUNCTION: SHH 0x10b59220

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Idle) // FUNCTION: SHH 0x10b59270
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_Idle";





SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Idle) // FUNCTION: SHH 0x10b593b0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b59430
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b59450
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Idle, char_script_Human) // FUNCTION: SHH 0x10b59470

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Idle)

// One look around while standing with a shotgun or a rifle, at a random speed of 0.5 to 0.8, then back to the
// idle.
short sq_idx_Shotgun_Idle_Look;
SCRIPT_SEQUENCE(seq_Shotgun_Idle_Look, char_script_Human, "Shotgun_Idle_Look", sq_idx_Shotgun_Idle_Look) // FUNCTION: SHH 0x10b594a0

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Idle_Look) // FUNCTION: SHH 0x10b594f0
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_Look";




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Idle_Look) // FUNCTION: SHH 0x10b59620
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_Look, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdle_ForceLook = true; c.Anim_SetSpeed((float)c.giRandom(0, 3) * 0.1f + 0.5f, 0);) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdle_ForceLook = false;) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b59700 // FUNCTION: SHH 0x10b59720 // FUNCTION: SHH 0x10b59780 // FUNCTION: SHH 0x10b597a0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_Look, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b597d0
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Idle_Look, char_script_Human) // FUNCTION: SHH 0x10b597f0

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Idle_Look)


// Raises the shotgun or rifle from the idle into the combat stance, turning towards the target, and leads into
// the stalk movement.
short sq_idx_Shotgun_Idle_ToStalk;
SCRIPT_SEQUENCE(seq_Shotgun_Idle_ToStalk, char_script_Human, "Shotgun_Idle_ToStalk", sq_idx_Shotgun_Idle_ToStalk) // FUNCTION: SHH 0x10b59820

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Idle_ToStalk) // FUNCTION: SHH 0x10b59870
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_IdleToStalk";
	m_speed = 1.25f;




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Idle_ToStalk) // FUNCTION: SHH 0x10b599c0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_ToStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Stalk, 0, 10, false); c.Nav_UpdateOmniBlend();) // FUNCTION: SHH 0x10b59aa0 // FUNCTION: SHH 0x10b59ac0 // FUNCTION: SHH 0x10b59ae0 // FUNCTION: SHH 0x10b59b00
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_ToStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), if (c.stalkTarget != 0 && c.GetTurnSpeed() > 0.0f) { c.Rotate_FaceTarget(c.stalkTarget, c.GetTurnSpeed(), 0, 0.0f); }) // FUNCTION: SHH 0x10b59b40
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Idle_ToStalk, char_script_Human) // FUNCTION: SHH 0x10b59ba0

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Idle_ToStalk)


// Lowers the shotgun or rifle and leads back to the idle. Both hands stay tied to the weapon until the end.
short sq_idx_Shotgun_Idle_FromStalk;
SCRIPT_SEQUENCE(seq_Shotgun_Idle_FromStalk, char_script_Human, "Shotgun_Idle_FromStalk", sq_idx_Shotgun_Idle_FromStalk) // FUNCTION: SHH 0x10b59bd0

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Idle_FromStalk) // FUNCTION: SHH 0x10b59c20
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_StalkToIdle";
	m_speed = 1.25f;




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Idle_FromStalk) // FUNCTION: SHH 0x10b59d70
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_FromStalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b59e50
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bIdleStalkTransition = true; c.TwoHandWeaponIK_Enable(true);) // FUNCTION: SHH 0x10b59e70


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bIdleStalkTransition = false; c.TwoHandWeaponIK_Enable(false);) // FUNCTION: SHH 0x10b59ea0


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b59ed0


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_FromStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b59f00
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Idle_FromStalk, char_script_Human) // FUNCTION: SHH 0x10b59f20

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Idle_FromStalk)

// Walking and running with a shotgun or a rifle in the forward half of the movement directions. Blends between
// ten clips: four directions and an idle, each for walking and running. Also plays the player's breathing sound
// when running.
short sq_idx_Shotgun_OmniNavF;
SCRIPT_SEQUENCE(seq_Shotgun_OmniNavF, char_script_Human, "Shotgun_OmniNavF", sq_idx_Shotgun_OmniNavF) // FUNCTION: SHH 0x10b59f50

SCRIPT_SEQUENCE_INIT(seq_Shotgun_OmniNavF) // FUNCTION: SHH 0x10b59fa0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_WalkF, ALX_Shotgun_WalkFR, ALX_Shotgun_WalkB, ALX_Shotgun_WalkFL, ALX_Shotgun_Idle, \t\t\t\t\t\t\t\t\tALX_Shotgun_RunF_v2, ALX_Shotgun_RunFR_v2, ALX_Shotgun_RunB, ALX_Shotgun_RunFL_v2, ALX_Shotgun_Idle";
	m_style = 12;





SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_OmniNavF) // FUNCTION: SHH 0x10b5a100
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_OmniNavF, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5a180
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_OmniNavF, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5a1a0
SCRIPT_SEQUENCE_TICK(seq_Shotgun_OmniNavF, char_script_Human) // FUNCTION: SHH 0x10b5a1c0
	c.PlayBreathingSounds();
SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_OmniNavF)

// Walking and running with a shotgun or a rifle in the backward half of the movement directions, blended in the
// same way.
short sq_idx_Shotgun_OmniNavB;
SCRIPT_SEQUENCE(seq_Shotgun_OmniNavB, char_script_Human, "Shotgun_OmniNavB", sq_idx_Shotgun_OmniNavB) // FUNCTION: SHH 0x10b5a1f0

SCRIPT_SEQUENCE_INIT(seq_Shotgun_OmniNavB) // FUNCTION: SHH 0x10b5a240
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_WalkF, ALX_Shotgun_WalkBR, ALX_Shotgun_WalkB, ALX_Shotgun_WalkBL, ALX_Shotgun_Idle, \t\t\t\t\t\t\t\t\tALX_Shotgun_RunF_v2, ALX_Shotgun_RunBR, ALX_Shotgun_RunB, ALX_Shotgun_RunBL, ALX_Shotgun_Idle";
	m_style = 12;





SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_OmniNavB) // FUNCTION: SHH 0x10b5a3a0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_OmniNavB, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5a420
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_OmniNavB, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5a440
SCRIPT_SEQUENCE_TICK(seq_Shotgun_OmniNavB, char_script_Human) // FUNCTION: SHH 0x10b5a460

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_OmniNavB)



// Turns left on the spot with a shotgun or a rifle, in a loop. The animation's own movement is off meanwhile.
short sq_idx_Shotgun_TurnL;
SCRIPT_SEQUENCE(seq_Shotgun_TurnL, char_script_Human, "Shotgun_TurnL", sq_idx_Shotgun_TurnL) // FUNCTION: SHH 0x10b5a490

SCRIPT_SEQUENCE_INIT(seq_Shotgun_TurnL) // FUNCTION: SHH 0x10b5a4e0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_TurnL";




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_TurnL) // FUNCTION: SHH 0x10b5a630
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5a6f0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b5a710


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b5a740


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5a770
SCRIPT_SEQUENCE_TICK(seq_Shotgun_TurnL, char_script_Human) // FUNCTION: SHH 0x10b5a790

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_TurnL)


// Turns right on the spot with a shotgun or a rifle, in a loop. The animation's own movement is off meanwhile.
short sq_idx_Shotgun_TurnR;
SCRIPT_SEQUENCE(seq_Shotgun_TurnR, char_script_Human, "Shotgun_TurnR", sq_idx_Shotgun_TurnR) // FUNCTION: SHH 0x10b5a7c0

SCRIPT_SEQUENCE_INIT(seq_Shotgun_TurnR) // FUNCTION: SHH 0x10b5a810
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_TurnR";




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_TurnR) // FUNCTION: SHH 0x10b5a960
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5aa20
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b5aa40


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b5aa70


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5aaa0
SCRIPT_SEQUENCE_TICK(seq_Shotgun_TurnR, char_script_Human) // FUNCTION: SHH 0x10b5aac0

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_TurnR)































// Quarter and half turns on the spot to the left and right, with a shotgun or a rifle. The turn is spread
// evenly over the clip, but each step is cut to whole degrees, so the character can end up short of 90 or 180.
short sq_idx_Shotgun_TurnL90;
SCRIPT_SEQUENCE(seq_Shotgun_TurnL90, char_script_Human, "Shotgun_TurnL90", sq_idx_Shotgun_TurnL90) SCRIPT_SEQUENCE_INIT(seq_Shotgun_TurnL90) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnShotgun")); m_ScriptBinds.Add(TString("wpnShotgunUpg")); m_ScriptBinds.Add(TString("wpnRifle")); m_ScriptBinds.Add(TString("wpnRifleUpg")); m_animName = "ALX_Shotgun_TurnL90_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_TurnL90) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL90, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL90, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(90 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Shotgun_TurnL90, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_TurnL90) short sq_idx_Shotgun_TurnL180; // FUNCTION: SHH 0x10b5aaf0 // FUNCTION: SHH 0x10b5ab40 // FUNCTION: SHH 0x10b5ac80 // FUNCTION: SHH 0x10b5ad60 // FUNCTION: SHH 0x10b5ad80 // FUNCTION: SHH 0x10b5ada0 // FUNCTION: SHH 0x10b5adc0 // FUNCTION: SHH 0x10b5adf0 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b5ae40
SCRIPT_SEQUENCE(seq_Shotgun_TurnL180, char_script_Human, "Shotgun_TurnL180", sq_idx_Shotgun_TurnL180) SCRIPT_SEQUENCE_INIT(seq_Shotgun_TurnL180) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnShotgun")); m_ScriptBinds.Add(TString("wpnShotgunUpg")); m_ScriptBinds.Add(TString("wpnRifle")); m_ScriptBinds.Add(TString("wpnRifleUpg")); m_animName = "ALX_Shotgun_TurnL180_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_TurnL180) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL180, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL180, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(180 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Shotgun_TurnL180, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_TurnL180) short sq_idx_Shotgun_TurnR90; // FUNCTION: SHH 0x10b5ae70 // FUNCTION: SHH 0x10b5aec0 // FUNCTION: SHH 0x10b5b000 // FUNCTION: SHH 0x10b5b0e0 // FUNCTION: SHH 0x10b5b100 // FUNCTION: SHH 0x10b5b120 // FUNCTION: SHH 0x10b5b140 // FUNCTION: SHH 0x10b5b170 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b5b1c0
SCRIPT_SEQUENCE(seq_Shotgun_TurnR90, char_script_Human, "Shotgun_TurnR90", sq_idx_Shotgun_TurnR90) SCRIPT_SEQUENCE_INIT(seq_Shotgun_TurnR90) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnShotgun")); m_ScriptBinds.Add(TString("wpnShotgunUpg")); m_ScriptBinds.Add(TString("wpnRifle")); m_ScriptBinds.Add(TString("wpnRifleUpg")); m_animName = "ALX_Shotgun_TurnR90_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_TurnR90) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR90, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR90, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(-90 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Shotgun_TurnR90, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_TurnR90) short sq_idx_Shotgun_TurnR180; // FUNCTION: SHH 0x10b5b1f0 // FUNCTION: SHH 0x10b5b240 // FUNCTION: SHH 0x10b5b380 // FUNCTION: SHH 0x10b5b460 // FUNCTION: SHH 0x10b5b480 // FUNCTION: SHH 0x10b5b4a0 // FUNCTION: SHH 0x10b5b4c0 // FUNCTION: SHH 0x10b5b4f0 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b5b540
SCRIPT_SEQUENCE(seq_Shotgun_TurnR180, char_script_Human, "Shotgun_TurnR180", sq_idx_Shotgun_TurnR180) SCRIPT_SEQUENCE_INIT(seq_Shotgun_TurnR180) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnShotgun")); m_ScriptBinds.Add(TString("wpnShotgunUpg")); m_ScriptBinds.Add(TString("wpnRifle")); m_ScriptBinds.Add(TString("wpnRifleUpg")); m_animName = "ALX_Shotgun_TurnR180_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_TurnR180) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR180, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR180, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(-180 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Shotgun_TurnR180, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_TurnR180) // FUNCTION: SHH 0x10b5b570 // FUNCTION: SHH 0x10b5b5c0 // FUNCTION: SHH 0x10b5b700 // FUNCTION: SHH 0x10b5b7e0 // FUNCTION: SHH 0x10b5b800 // FUNCTION: SHH 0x10b5b820 // FUNCTION: SHH 0x10b5b840 // FUNCTION: SHH 0x10b5b870 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b5b8c0





// Hits with the butt of the shotgun or rifle; heavy attack picks at random between this and the hook. The
// weapon can hit from tick 20 to 29. The sheriff then aims and fires at once if his target is still alive and
// he has ammo. The Order soldiers recover more slowly.
short sq_idx_Shotgun_Butt;
SCRIPT_SEQUENCE(seq_Shotgun_Butt, char_script_Human, "Shotgun_Butt", sq_idx_Shotgun_Butt) // FUNCTION: SHH 0x10b5b8f0

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Butt) // FUNCTION: SHH 0x10b5b940
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_Melee_Butt";




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Butt) // FUNCTION: SHH 0x10b5ba90
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5bcf0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b5bd10

	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.SetSqCat(7, false); c.IV.InMeleeSqCat = false; } c.BlendFromCommittedState(-1, -1); if (c.GetCharacterClass(0) == 3 && c.Target_Get() && !c.Target_Dead(-1) && c.Weapon_HasAmmo()) { c.SwitchState(6, true); c.Ranged_Fire(); }) // FUNCTION: SHH 0x10b5bd40












	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b5be00
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TFrameRangeCondition condition(20, 20, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b5be20

	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TFrameRangeCondition condition(21, 28, -1), ) // FUNCTION: SHH 0x10b5be50
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TFrameRangeCondition condition(29, 29, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b5be70

	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TFrameRangeCondition condition(30, 33, -1), c.Anim_SetSpeed(0.4f, 0);) // FUNCTION: SHH 0x10b5bea0

	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TFrameRangeCondition condition(34, -1, -1), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b5bed0
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Butt, char_script_Human) // FUNCTION: SHH 0x10b5bf00
	if (c.GetCharacterClass(0) == 11 && c.Sequence_GetTick(0) >= 35)
	{
		c.Anim_SetSpeed(0.4f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_BR", 20, 23, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Butt)

// Hook swing with the shotgun or rifle, the other heavy attack. The weapon can hit from tick 18 to 27. It also
// offers the defense moves, but these weapons have none. The sheriff follows up with a shot as after the butt.
short sq_idx_Shotgun_Hook;
SCRIPT_SEQUENCE(seq_Shotgun_Hook, char_script_Human, "Shotgun_Hook", sq_idx_Shotgun_Hook) // FUNCTION: SHH 0x10b5bf70

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Hook) // FUNCTION: SHH 0x10b5bfc0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_Melee_Hook";




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Hook) // FUNCTION: SHH 0x10b5c110
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5c370
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b5c390


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1); if (c.GetCharacterClass(0) == 3 && c.Target_Get() && !c.Target_Dead(-1) && c.Weapon_HasAmmo()) { c.SwitchState(6, true); c.Ranged_Fire(); }) // FUNCTION: SHH 0x10b5c3c0







	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TFrameRangeCondition condition(0, 17, -1), ) // FUNCTION: SHH 0x10b5c440
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TFrameRangeCondition condition(18, 18, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b5c460

	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TFrameRangeCondition condition(19, 26, -1), ) // FUNCTION: SHH 0x10b5c490
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TFrameRangeCondition condition(27, 27, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b5c4b0

	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TFrameRangeCondition condition(28, 33, -1),
		c.Anim_SetSpeed(0.4f, 0);
		c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b5c4e0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TFrameRangeCondition condition(34, -1, -1), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b5c520

SCRIPT_SEQUENCE_TICK(seq_Shotgun_Hook, char_script_Human) // FUNCTION: SHH 0x10b5c550
	if (c.GetCharacterClass(0) == 11 && c.Sequence_GetTick(0) >= 35)
	{
		c.Anim_SetSpeed(0.4f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_L", 20, 23, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Hook)


// Blocks with a shotgun or a rifle, then returns to normal control. No script code starts it.
short sq_idx_Shotgun_Block;
SCRIPT_SEQUENCE(seq_Shotgun_Block, char_script_Human, "Shotgun_Block", sq_idx_Shotgun_Block) // FUNCTION: SHH 0x10b5c5c0

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Block) // FUNCTION: SHH 0x10b5c610
	m_defaultCategory.Set(_sqcat_block);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_Melee_Block";




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Block) // FUNCTION: SHH 0x10b5c750
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Block, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5c7f0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Block, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b5c810


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Block, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5c840
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Block, char_script_Human) // FUNCTION: SHH 0x10b5c860

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Block)







// Movement while aiming a shotgun or a rifle. Blends between clips for four directions and one for standing
// still.
short sq_idx_Shotgun_Aim_OmniNav;
SCRIPT_SEQUENCE(seq_Shotgun_Aim_OmniNav, char_script_Human, "Shotgun_Aim_OmniNav", sq_idx_Shotgun_Aim_OmniNav) // FUNCTION: SHH 0x10b5c890

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Aim_OmniNav) // FUNCTION: SHH 0x10b5c8e0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_StalkF, ALX_Shotgun_StalkR, ALX_Shotgun_StalkB, ALX_Shotgun_StalkL, ALX_Shotgun_Stalk_Idle";
	m_style = 7;




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Aim_OmniNav) // FUNCTION: SHH 0x10b5ca40
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_OmniNav, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5cac0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_OmniNav, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5cae0
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Aim_OmniNav, char_script_Human) // FUNCTION: SHH 0x10b5cb00

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Aim_OmniNav)


// Turns left on the spot while aiming a shotgun or a rifle. The animation's own movement is off meanwhile.
short sq_idx_Shotgun_Aim_TurnL;
SCRIPT_SEQUENCE(seq_Shotgun_Aim_TurnL, char_script_Human, "Shotgun_Aim_TurnL", sq_idx_Shotgun_Aim_TurnL) // FUNCTION: SHH 0x10b5cb30

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Aim_TurnL) // FUNCTION: SHH 0x10b5cb80
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_Stalk_TurnL";




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Aim_TurnL) // FUNCTION: SHH 0x10b5ccd0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5cd90
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b5cdb0


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b5cde0


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5ce10
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Aim_TurnL, char_script_Human) // FUNCTION: SHH 0x10b5ce30

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Aim_TurnL)


// Turns right on the spot while aiming a shotgun or a rifle. The animation's own movement is off meanwhile.
short sq_idx_Shotgun_Aim_TurnR;
SCRIPT_SEQUENCE(seq_Shotgun_Aim_TurnR, char_script_Human, "Shotgun_Aim_TurnR", sq_idx_Shotgun_Aim_TurnR) // FUNCTION: SHH 0x10b5ce60

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Aim_TurnR) // FUNCTION: SHH 0x10b5ceb0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_Stalk_TurnR";




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Aim_TurnR) // FUNCTION: SHH 0x10b5d000
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5d0c0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b5d0e0


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b5d110


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5d140
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Aim_TurnR, char_script_Human) // FUNCTION: SHH 0x10b5d160

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Aim_TurnR)

// Recoil of a shotgun shot, added on top of the aiming pose. The shotgun plays its own firing animation as
// well.
short sq_idx_Shotgun_Fire;
SCRIPT_SEQUENCE(seq_Shotgun_Fire, char_script_Human, "Shotgun_Fire", sq_idx_Shotgun_Fire) // FUNCTION: SHH 0x10b5d190
SCRIPT_SEQUENCE_INIT(seq_Shotgun_Fire) // FUNCTION: SHH 0x10b5d1e0
	m_defaultCategory.Set(_sqcat_recoil);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_animName = "ALX_Shotgun_Fire";
	m_style = 1;
	m_speed = 1.0f;




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Fire) // FUNCTION: SHH 0x10b5d2c0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Fire, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5d360
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Fire, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Shotgun_Fire", c.IV.Current_PickupID, 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b5d380


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Fire, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5d3c0
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Fire, char_script_Human) // FUNCTION: SHH 0x10b5d3e0
SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Fire)
short sq_idx_Rifle_Fire;
SCRIPT_SEQUENCE(seq_Rifle_Fire, char_script_Human, "Rifle_Fire", sq_idx_Rifle_Fire) // FUNCTION: SHH 0x10b5d410
SCRIPT_SEQUENCE_INIT(seq_Rifle_Fire) // FUNCTION: SHH 0x10b5d460
	m_defaultCategory.Set(_sqcat_recoil);
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Rifle_Fire";
	m_style = 1;
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Rifle_Fire) // FUNCTION: SHH 0x10b5d540
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Fire, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5d5c0
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Fire, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5d5e0
SCRIPT_SEQUENCE_TICK(seq_Rifle_Fire, char_script_Human) // FUNCTION: SHH 0x10b5d600
SCRIPT_SEQUENCE_INSTANCE(seq_Rifle_Fire)






// Draws the shotgun or rifle, with the clip of the pistol. The item appears in the hand at tick 1, or on exit
// if that tick was never reached.
short sq_idx_Shotgun_Equip;
SCRIPT_SEQUENCE(seq_Shotgun_Equip, char_script_Human, "Shotgun_Equip", sq_idx_Shotgun_Equip) // FUNCTION: SHH 0x10b5d630

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Equip) // FUNCTION: SHH 0x10b5d680
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Pistol_Draw";
	m_speed = 0.5f;




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Equip) // FUNCTION: SHH 0x10b5d7c0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Equip, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Equip, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Item_EquipSelected(false);) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Equip, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Equip, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Item_EquipSelected(false);) // FUNCTION: SHH 0x10b5d900 // FUNCTION: SHH 0x10b5d920 // FUNCTION: SHH 0x10b5d940 // FUNCTION: SHH 0x10b5d960
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Equip, char_script_Human, TFrameRangeCondition condition(2, 5, -1), ) // FUNCTION: SHH 0x10b5d980
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Equip, char_script_Human) // FUNCTION: SHH 0x10b5d9a0

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Equip)

// Puts the shotgun or rifle away, with the clip of the pistol. The item leaves the hand when the sequence ends
// or is interrupted.
short sq_idx_Shotgun_Pack;
SCRIPT_SEQUENCE(seq_Shotgun_Pack, char_script_Human, "Shotgun_Pack", sq_idx_Shotgun_Pack) // FUNCTION: SHH 0x10b5d9d0

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Pack) // FUNCTION: SHH 0x10b5da20
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Pistol_Stow";
	m_speed = 0.5f;





SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Pack) // FUNCTION: SHH 0x10b5db60
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Pack, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Pack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IV.PackTweenOut = true; c.bSawMotorIsOn = false; c.Item_UnequipSelected(false);) // FUNCTION: SHH 0x10b5dc00 // FUNCTION: SHH 0x10b5dc20
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Pack, char_script_Human, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x10b5dc60
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Pack, char_script_Human) // FUNCTION: SHH 0x10b5dc80

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Pack)

// Reloads the shotgun outside the aiming mode. The sound starts at tick 49 and the ammo is added at tick 50. An
// interruption stops the sound.
short sq_idx_Shotgun_Reload_3rd;
SCRIPT_SEQUENCE(seq_Shotgun_Reload_3rd, char_script_Human, "Shotgun_Reload_3rd", sq_idx_Shotgun_Reload_3rd) // FUNCTION: SHH 0x10b5dcb0
SCRIPT_SEQUENCE_INIT(seq_Shotgun_Reload_3rd) // FUNCTION: SHH 0x10b5dd00
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_animName = "ALX_Shotgun_Idle_Reload";



SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Reload_3rd) // FUNCTION: SHH 0x10b5ddc0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_3rd, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5df70
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_3rd, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.TwoHandWeaponIK_Enable(false);
		c.Inventory_PlayAnimation("Shotgun_Stalk_Idle_Reload", c.IV.Current_PickupID, 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b5df90
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_3rd, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.SoundIsPlaying(c.sfxShotgunReload)) { c.SoundStop(c.sfxShotgunReload); } if (c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 6) { c.TwoHandWeaponIK_Enable(true); }) // FUNCTION: SHH 0x10b5dfe0




	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_3rd, char_script_Human, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x10b5e0b0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_3rd, char_script_Human, TFrameRangeCondition condition(49, 49, 0), c.SoundPlay(c.sfxShotgunReload, 1.0f);) // FUNCTION: SHH 0x10b5e0d0

	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_3rd, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Weapon_ReloadAmmo(false);) // FUNCTION: SHH 0x10b5e100
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_3rd, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10b5e130
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Reload_3rd, char_script_Human) // FUNCTION: SHH 0x10b5e150
SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Reload_3rd)

// Reloads the shotgun while aiming, with the same timing. An interruption stops the sound, and both hands are
// tied to the weapon again if the character is still aiming.
short sq_idx_Shotgun_Reload_1st;
SCRIPT_SEQUENCE(seq_Shotgun_Reload_1st, char_script_Human, "Shotgun_Reload_1st", sq_idx_Shotgun_Reload_1st) // FUNCTION: SHH 0x10b5e180
SCRIPT_SEQUENCE_INIT(seq_Shotgun_Reload_1st) // FUNCTION: SHH 0x10b5e1d0
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_animName = "ALX_Shotgun_Stalk_Idle_Reload";



SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Reload_1st) // FUNCTION: SHH 0x10b5e290
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_1st, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5e440
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_1st, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.TwoHandWeaponIK_Enable(false);
		c.Inventory_PlayAnimation("Shotgun_Stalk_Idle_Reload", c.IV.Current_PickupID, 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b5e460
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_1st, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.SoundIsPlaying(c.sfxShotgunReload)) { c.SoundStop(c.sfxShotgunReload); } if (c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 6) { c.TwoHandWeaponIK_Enable(true); }) // FUNCTION: SHH 0x10b5e4b0





	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_1st, char_script_Human, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x10b5e580
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_1st, char_script_Human, TFrameRangeCondition condition(49, 49, 0), c.SoundPlay(c.sfxShotgunReload, 1.0f);) // FUNCTION: SHH 0x10b5e5a0

	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_1st, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Weapon_ReloadAmmo(false);) // FUNCTION: SHH 0x10b5e5d0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_1st, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10b5e600
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Reload_1st, char_script_Human) // FUNCTION: SHH 0x10b5e620
SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Reload_1st)


// Reloads the rifle outside the aiming mode. The ammo is only added at tick 50, so an earlier interruption adds
// none.
short sq_idx_Rifle_Reload_3rd;
SCRIPT_SEQUENCE(seq_Rifle_Reload_3rd, char_script_Human, "Rifle_Reload_3rd", sq_idx_Rifle_Reload_3rd) // FUNCTION: SHH 0x10b5e650
SCRIPT_SEQUENCE_INIT(seq_Rifle_Reload_3rd) // FUNCTION: SHH 0x10b5e6a0
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Rifle_Idle_Reload";
	m_boneGroup = 1;




SCRIPT_SEQUENCE_EVENTS(seq_Rifle_Reload_3rd) // FUNCTION: SHH 0x10b5e770
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_3rd, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5e8d0
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_3rd, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.TwoHandWeaponIK_Enable(false);
		c.Inventory_PlayAnimation("Rifle_Idle_Reload", c.IV.Current_PickupID, 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b5e8f0
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_3rd, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 6) { c.TwoHandWeaponIK_Enable(true); }) // FUNCTION: SHH 0x10b5e940


	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_3rd, char_script_Human, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10b5e9e0
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_3rd, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Weapon_ReloadAmmo(false);) // FUNCTION: SHH 0x10b5ea00
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_3rd, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10b5ea30
SCRIPT_SEQUENCE_TICK(seq_Rifle_Reload_3rd, char_script_Human) // FUNCTION: SHH 0x10b5ea50
SCRIPT_SEQUENCE_INSTANCE(seq_Rifle_Reload_3rd)

// Reloads the rifle while aiming. The ammo is only added at tick 50; both hands are tied to the weapon again on
// exit if the character is still aiming.
short sq_idx_Rifle_Reload_1st;
SCRIPT_SEQUENCE(seq_Rifle_Reload_1st, char_script_Human, "Rifle_Reload_1st", sq_idx_Rifle_Reload_1st) // FUNCTION: SHH 0x10b5ea80
SCRIPT_SEQUENCE_INIT(seq_Rifle_Reload_1st) // FUNCTION: SHH 0x10b5ead0
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Rifle_Stalk_Idle_Reload";



SCRIPT_SEQUENCE_EVENTS(seq_Rifle_Reload_1st) // FUNCTION: SHH 0x10b5eb90
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_1st, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5ecf0
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_1st, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.TwoHandWeaponIK_Enable(false);
		c.Inventory_PlayAnimation("Rifle_Stalk_Idle_Reload", c.IV.Current_PickupID, 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b5ed10
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_1st, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 6) { c.TwoHandWeaponIK_Enable(true); }) // FUNCTION: SHH 0x10b5ed60


	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_1st, char_script_Human, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10b5ee00
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_1st, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Weapon_ReloadAmmo(false);) // FUNCTION: SHH 0x10b5ee20
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_1st, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10b5ee50
SCRIPT_SEQUENCE_TICK(seq_Rifle_Reload_1st, char_script_Human) // FUNCTION: SHH 0x10b5ee70
SCRIPT_SEQUENCE_INSTANCE(seq_Rifle_Reload_1st)
