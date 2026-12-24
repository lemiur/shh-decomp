// SHV_Human_SeqPipe.cpp
#include "SHV_HumanCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
#include "StdDynArray.hpp"













// Standing idle with a pipe or an axe, in a loop. The movement sequences below serve both weapons.
short sq_idx_Pipe_Idle;
SCRIPT_SEQUENCE(seq_Pipe_Idle, char_script_Human, "Pipe_Idle", sq_idx_Pipe_Idle) // FUNCTION: SHH 0x10b471d0

SCRIPT_SEQUENCE_INIT(seq_Pipe_Idle) // FUNCTION: SHH 0x10b47220
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Idle";


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Idle) // FUNCTION: SHH 0x10b47360
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b473e0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b47400
SCRIPT_SEQUENCE_TICK(seq_Pipe_Idle, char_script_Human) // FUNCTION: SHH 0x10b47420

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Idle)


// One look around while standing with a pipe or an axe, at a random speed of 0.5 to 0.8, then back to the idle.
short sq_idx_Pipe_Idle_Look;
SCRIPT_SEQUENCE(seq_Pipe_Idle_Look, char_script_Human, "Pipe_Idle_Look", sq_idx_Pipe_Idle_Look) // FUNCTION: SHH 0x10b47450

SCRIPT_SEQUENCE_INIT(seq_Pipe_Idle_Look) // FUNCTION: SHH 0x10b474a0
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Look";
	m_speed = 1.25f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Idle_Look) // FUNCTION: SHH 0x10b475e0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_Look, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdle_ForceLook = true; c.Anim_SetSpeed((float)c.giRandom(0, 3) * 0.1f + 0.5f, 0);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdle_ForceLook = false;) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b476c0 // FUNCTION: SHH 0x10b476e0 // FUNCTION: SHH 0x10b47740 // FUNCTION: SHH 0x10b47760
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_Look, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b47790
SCRIPT_SEQUENCE_TICK(seq_Pipe_Idle_Look, char_script_Human) // FUNCTION: SHH 0x10b477b0

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Idle_Look)


// Raises the weapon from the idle into the combat stance, turning towards the target, and leads into the stalk
// movement.
short sq_idx_Pipe_Idle_ToStalk;
SCRIPT_SEQUENCE(seq_Pipe_Idle_ToStalk, char_script_Human, "Pipe_Idle_ToStalk", sq_idx_Pipe_Idle_ToStalk) // FUNCTION: SHH 0x10b477e0

SCRIPT_SEQUENCE_INIT(seq_Pipe_Idle_ToStalk) // FUNCTION: SHH 0x10b47830
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_IdleToStalk";
	m_speed = 1.25f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Idle_ToStalk) // FUNCTION: SHH 0x10b47970
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_ToStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Stalk, 0, 10, false); c.Nav_UpdateOmniBlend();) // FUNCTION: SHH 0x10b47a50 // FUNCTION: SHH 0x10b47a70 // FUNCTION: SHH 0x10b47a90 // FUNCTION: SHH 0x10b47ab0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_ToStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), if (c.stalkTarget != 0 && c.GetTurnSpeed() > 0.0f) { c.Rotate_FaceTarget(c.stalkTarget, c.GetTurnSpeed(), 0, 0.0f); }) // FUNCTION: SHH 0x10b47af0
SCRIPT_SEQUENCE_TICK(seq_Pipe_Idle_ToStalk, char_script_Human) // FUNCTION: SHH 0x10b47b50

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Idle_ToStalk)


// Lowers the weapon from the combat stance and leads back to the idle.
short sq_idx_Pipe_Idle_FromStalk;
SCRIPT_SEQUENCE(seq_Pipe_Idle_FromStalk, char_script_Human, "Pipe_Idle_FromStalk", sq_idx_Pipe_Idle_FromStalk) // FUNCTION: SHH 0x10b47b80

SCRIPT_SEQUENCE_INIT(seq_Pipe_Idle_FromStalk) // FUNCTION: SHH 0x10b47bd0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_StalkToIdle";


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Idle_FromStalk) // FUNCTION: SHH 0x10b47d00
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_FromStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b47de0 // FUNCTION: SHH 0x10b47e00 // FUNCTION: SHH 0x10b47e20 // FUNCTION: SHH 0x10b47e40
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_FromStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b47e70
SCRIPT_SEQUENCE_TICK(seq_Pipe_Idle_FromStalk, char_script_Human) // FUNCTION: SHH 0x10b47e90

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Idle_FromStalk)

// Walking and running with a pipe or an axe in the forward half of the movement directions. Blends between ten
// clips: four directions and an idle, each for walking and running. Also plays the player's breathing sound
// when running.
short sq_idx_Pipe_OmniNavF;
SCRIPT_SEQUENCE(seq_Pipe_OmniNavF, char_script_Human, "Pipe_OmniNavF", sq_idx_Pipe_OmniNavF) // FUNCTION: SHH 0x10b47ec0

SCRIPT_SEQUENCE_INIT(seq_Pipe_OmniNavF) // FUNCTION: SHH 0x10b47f10
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_WalkF, ALX_Pipe_WalkFR, ALX_Pipe_WalkB, ALX_Pipe_WalkFL, ALX_Pipe_Idle, \t\t\t\t\t\t\t\t\tALX_Pipe_RunF_v2, ALX_Pipe_RunFR_v2, ALX_Pipe_RunB, ALX_Pipe_RunFL_v2, ALX_Pipe_Idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_OmniNavF) // FUNCTION: SHH 0x10b48070
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_OmniNavF, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b480f0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_OmniNavF, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b48110
SCRIPT_SEQUENCE_TICK(seq_Pipe_OmniNavF, char_script_Human) // FUNCTION: SHH 0x10b48130
	c.PlayBreathingSounds();
SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_OmniNavF)

// Walking and running with a pipe or an axe in the backward half of the movement directions, blended like
// Pipe_OmniNavF.
short sq_idx_Pipe_OmniNavB;
SCRIPT_SEQUENCE(seq_Pipe_OmniNavB, char_script_Human, "Pipe_OmniNavB", sq_idx_Pipe_OmniNavB) // FUNCTION: SHH 0x10b48160

SCRIPT_SEQUENCE_INIT(seq_Pipe_OmniNavB) // FUNCTION: SHH 0x10b481b0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_WalkF, ALX_Pipe_WalkBR, ALX_Pipe_WalkB, ALX_Pipe_WalkBL, ALX_Pipe_Idle, \t\t\t\t\t\t\t\t\tALX_Pipe_RunF_v2, ALX_Pipe_RunBR, ALX_Pipe_RunB, ALX_Pipe_RunBL, ALX_Pipe_Idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_OmniNavB) // FUNCTION: SHH 0x10b48310
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_OmniNavB, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b48390
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_OmniNavB, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b483b0
SCRIPT_SEQUENCE_TICK(seq_Pipe_OmniNavB, char_script_Human) // FUNCTION: SHH 0x10b483d0

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_OmniNavB)



// Turns left on the spot with a pipe or an axe, in a loop. The animation's own movement is off meanwhile.
short sq_idx_Pipe_TurnL;
SCRIPT_SEQUENCE(seq_Pipe_TurnL, char_script_Human, "Pipe_TurnL", sq_idx_Pipe_TurnL) // FUNCTION: SHH 0x10b48400

SCRIPT_SEQUENCE_INIT(seq_Pipe_TurnL) // FUNCTION: SHH 0x10b48450
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_TurnL";


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_TurnL) // FUNCTION: SHH 0x10b485a0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b48660
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b48680


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b486b0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b486e0
SCRIPT_SEQUENCE_TICK(seq_Pipe_TurnL, char_script_Human) // FUNCTION: SHH 0x10b48700

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_TurnL)


// Turns right on the spot with a pipe or an axe, in a loop. The animation's own movement is off meanwhile.
short sq_idx_Pipe_TurnR;
SCRIPT_SEQUENCE(seq_Pipe_TurnR, char_script_Human, "Pipe_TurnR", sq_idx_Pipe_TurnR) // FUNCTION: SHH 0x10b48730

SCRIPT_SEQUENCE_INIT(seq_Pipe_TurnR) // FUNCTION: SHH 0x10b48780
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_TurnR";


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_TurnR) // FUNCTION: SHH 0x10b488d0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b48990
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b489b0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b489e0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b48a10
SCRIPT_SEQUENCE_TICK(seq_Pipe_TurnR, char_script_Human) // FUNCTION: SHH 0x10b48a30

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_TurnR)





























// Quarter and half turns on the spot to the left and right, with a pipe or an axe. The turn is spread evenly
// over the clip, but each step is cut to whole degrees, so the character can end up short of 90 or 180.
short sq_idx_Pipe_TurnL90;
SCRIPT_SEQUENCE(seq_Pipe_TurnL90, char_script_Human, "Pipe_TurnL90", sq_idx_Pipe_TurnL90) SCRIPT_SEQUENCE_INIT(seq_Pipe_TurnL90) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); m_animName = "ALX_Pipe_TurnL90_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Pipe_TurnL90) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL90, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL90, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(90 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Pipe_TurnL90, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_TurnL90) short sq_idx_Pipe_TurnL180; // FUNCTION: SHH 0x10b48a60 // FUNCTION: SHH 0x10b48ab0 // FUNCTION: SHH 0x10b48bf0 // FUNCTION: SHH 0x10b48cd0 // FUNCTION: SHH 0x10b48cf0 // FUNCTION: SHH 0x10b48d10 // FUNCTION: SHH 0x10b48d30 // FUNCTION: SHH 0x10b48d60 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b48db0
SCRIPT_SEQUENCE(seq_Pipe_TurnL180, char_script_Human, "Pipe_TurnL180", sq_idx_Pipe_TurnL180) SCRIPT_SEQUENCE_INIT(seq_Pipe_TurnL180) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); m_animName = "ALX_Pipe_TurnL180_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Pipe_TurnL180) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL180, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL180, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(180 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Pipe_TurnL180, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_TurnL180) short sq_idx_Pipe_TurnR90; // FUNCTION: SHH 0x10b48de0 // FUNCTION: SHH 0x10b48e30 // FUNCTION: SHH 0x10b48f70 // FUNCTION: SHH 0x10b49050 // FUNCTION: SHH 0x10b49070 // FUNCTION: SHH 0x10b49090 // FUNCTION: SHH 0x10b490b0 // FUNCTION: SHH 0x10b490e0 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b49130
SCRIPT_SEQUENCE(seq_Pipe_TurnR90, char_script_Human, "Pipe_TurnR90", sq_idx_Pipe_TurnR90) SCRIPT_SEQUENCE_INIT(seq_Pipe_TurnR90) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); m_animName = "ALX_Pipe_TurnR90_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Pipe_TurnR90) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR90, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR90, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(-90 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Pipe_TurnR90, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_TurnR90) short sq_idx_Pipe_TurnR180; // FUNCTION: SHH 0x10b49160 // FUNCTION: SHH 0x10b491b0 // FUNCTION: SHH 0x10b492f0 // FUNCTION: SHH 0x10b493d0 // FUNCTION: SHH 0x10b493f0 // FUNCTION: SHH 0x10b49410 // FUNCTION: SHH 0x10b49430 // FUNCTION: SHH 0x10b49460 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b494b0
SCRIPT_SEQUENCE(seq_Pipe_TurnR180, char_script_Human, "Pipe_TurnR180", sq_idx_Pipe_TurnR180) SCRIPT_SEQUENCE_INIT(seq_Pipe_TurnR180) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); m_animName = "ALX_Pipe_TurnR180_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Pipe_TurnR180) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR180, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR180, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(-180 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Pipe_TurnR180, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_TurnR180) // FUNCTION: SHH 0x10b494e0 // FUNCTION: SHH 0x10b49530 // FUNCTION: SHH 0x10b49670 // FUNCTION: SHH 0x10b49750 // FUNCTION: SHH 0x10b49770 // FUNCTION: SHH 0x10b49790 // FUNCTION: SHH 0x10b497b0 // FUNCTION: SHH 0x10b497e0 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b49830

// Moves in the combat stance with a pipe or an axe. Blends between clips for four directions and one for
// standing still.
short sq_idx_Pipe_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Pipe_Omni_Stalk, char_script_Human, "Pipe_Omni_Stalk", sq_idx_Pipe_Omni_Stalk) // FUNCTION: SHH 0x10b49860

SCRIPT_SEQUENCE_INIT(seq_Pipe_Omni_Stalk) // FUNCTION: SHH 0x10b498b0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_StalkF, ALX_Pipe_StalkR, ALX_Pipe_StalkB, ALX_Pipe_StalkL, ALX_Pipe_Stalk_Idle";
	m_style = 7;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Omni_Stalk) // FUNCTION: SHH 0x10b49a00
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Omni_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b49a80
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Omni_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b49aa0
SCRIPT_SEQUENCE_TICK(seq_Pipe_Omni_Stalk, char_script_Human) // FUNCTION: SHH 0x10b49ac0

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Omni_Stalk)


// Turns left on the spot in the combat stance with a pipe or an axe. The animation's own movement is off
// meanwhile.
short sq_idx_Pipe_TurnL_Stalk;
SCRIPT_SEQUENCE(seq_Pipe_TurnL_Stalk, char_script_Human, "Pipe_TurnL_Stalk", sq_idx_Pipe_TurnL_Stalk) // FUNCTION: SHH 0x10b49af0

SCRIPT_SEQUENCE_INIT(seq_Pipe_TurnL_Stalk) // FUNCTION: SHH 0x10b49b40
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Stalk_TurnL";


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_TurnL_Stalk) // FUNCTION: SHH 0x10b49c90
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b49d50
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b49d70


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b49da0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b49dd0
SCRIPT_SEQUENCE_TICK(seq_Pipe_TurnL_Stalk, char_script_Human) // FUNCTION: SHH 0x10b49df0

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_TurnL_Stalk)


// Turns right on the spot in the combat stance with a pipe or an axe.
short sq_idx_Pipe_TurnR_Stalk;
SCRIPT_SEQUENCE(seq_Pipe_TurnR_Stalk, char_script_Human, "Pipe_TurnR_Stalk", sq_idx_Pipe_TurnR_Stalk) // FUNCTION: SHH 0x10b49e20

SCRIPT_SEQUENCE_INIT(seq_Pipe_TurnR_Stalk) // FUNCTION: SHH 0x10b49e70
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Stalk_TurnR";


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_TurnR_Stalk) // FUNCTION: SHH 0x10b49fc0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4a080
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b4a0a0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b4a0d0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b4a100
SCRIPT_SEQUENCE_TICK(seq_Pipe_TurnR_Stalk, char_script_Human) // FUNCTION: SHH 0x10b4a120

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_TurnR_Stalk)







// Draws the pipe or axe. The selected item appears in the hand at tick 1, or on exit if that tick was never
// reached.
short sq_idx_Pipe_Equip;
SCRIPT_SEQUENCE(seq_Pipe_Equip, char_script_Human, "Pipe_Equip", sq_idx_Pipe_Equip) // FUNCTION: SHH 0x10b4a150

SCRIPT_SEQUENCE_INIT(seq_Pipe_Equip) // FUNCTION: SHH 0x10b4a1a0
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Draw";
	m_speed = 0.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Equip) // FUNCTION: SHH 0x10b4a2e0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Equip, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Equip, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Item_EquipSelected(false);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Equip, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Equip, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Item_EquipSelected(false);) // FUNCTION: SHH 0x10b4a420 // FUNCTION: SHH 0x10b4a440 // FUNCTION: SHH 0x10b4a460 // FUNCTION: SHH 0x10b4a480
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Equip, char_script_Human, TFrameRangeCondition condition(2, 5, -1), ) // FUNCTION: SHH 0x10b4a4a0
SCRIPT_SEQUENCE_TICK(seq_Pipe_Equip, char_script_Human) // FUNCTION: SHH 0x10b4a4c0

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Equip)


// Puts the pipe or axe away. The item leaves the hand when the sequence ends or is interrupted.
short sq_idx_Pipe_Pack;
SCRIPT_SEQUENCE(seq_Pipe_Pack, char_script_Human, "Pipe_Pack", sq_idx_Pipe_Pack) // FUNCTION: SHH 0x10b4a4f0

SCRIPT_SEQUENCE_INIT(seq_Pipe_Pack) // FUNCTION: SHH 0x10b4a540
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Stow";
	m_speed = 0.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Pack) // FUNCTION: SHH 0x10b4a680
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Pack, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Pack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IV.PackTweenOut = true; c.bSawMotorIsOn = false; c.Item_UnequipSelected(false);) // FUNCTION: SHH 0x10b4a720 // FUNCTION: SHH 0x10b4a740
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Pack, char_script_Human, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x10b4a780
SCRIPT_SEQUENCE_TICK(seq_Pipe_Pack, char_script_Human) // FUNCTION: SHH 0x10b4a7a0

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Pack)








// Light pipe smash at a target on the ground. The pipe can hit from tick 26 to 33, and a hit shakes the screen.
short sq_idx_Pipe_Ground_QuickSmash;
SCRIPT_SEQUENCE(seq_Pipe_Ground_QuickSmash, char_script_Human, "Pipe_Ground_QuickSmash", sq_idx_Pipe_Ground_QuickSmash) // FUNCTION: SHH 0x10b4a7d0

SCRIPT_SEQUENCE_INIT(seq_Pipe_Ground_QuickSmash) // FUNCTION: SHH 0x10b4a820
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Ground_QuickSmash) // FUNCTION: SHH 0x10b4a910
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4abe0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4ac00


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4ac70


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4aca0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10b4acd0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TFrameRangeCondition condition(13, 13, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b4acf0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TFrameRangeCondition condition(14, 25, -1), ) // FUNCTION: SHH 0x10b4ad30
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TFrameRangeCondition condition(26, 26, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b4ad50


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TFrameRangeCondition condition(27, 32, -1), ) // FUNCTION: SHH 0x10b4ad80
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TFrameRangeCondition condition(33, 33, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4ada0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x10b4add0
SCRIPT_SEQUENCE_TICK(seq_Pipe_Ground_QuickSmash, char_script_Human) // FUNCTION: SHH 0x10b4adf0

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Ground_QuickSmash)

// Heavy version of the ground smash, with the same clip. Holding heavy attack slows the wind-up to charge it.
// Turns towards the target from tick 15 on, unless that is a swarm.
short sq_idx_Pipe_Ground_QuickSmash_Heavy;
SCRIPT_SEQUENCE(seq_Pipe_Ground_QuickSmash_Heavy, char_script_Human, "Pipe_Ground_QuickSmash_Heavy", sq_idx_Pipe_Ground_QuickSmash_Heavy) // FUNCTION: SHH 0x10b4ae20

SCRIPT_SEQUENCE_INIT(seq_Pipe_Ground_QuickSmash_Heavy) // FUNCTION: SHH 0x10b4ae70
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Ground_QuickSmash_Heavy) // FUNCTION: SHH 0x10b4af60
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash_Heavy, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4b040
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4b060


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearLabel();

		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4b0d0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearLabel();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4b100
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash_Heavy, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.Melee_ChargeUpAttack("Charged_Pipe_Ground_Heavy", 3, 10, 35, 0.075f, 0.75f, 0.1f); const int iAnimTick = c.Anim_GetTick(0); switch (iAnimTick) { case 13: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 26: c.Inventory_EnableOffensive(true, false); break; case 33: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10b4b130









SCRIPT_SEQUENCE_TICK(seq_Pipe_Ground_QuickSmash_Heavy, char_script_Human) // FUNCTION: SHH 0x10b4b1e0
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Ground_QuickSmash_Heavy)



// Slower ground smash with the same clip, without a charge. It is neither a light nor a heavy attack, so a hit
// gives no screen shake although it asks for one.
short sq_idx_Pipe_Ground_HardSmash;
SCRIPT_SEQUENCE(seq_Pipe_Ground_HardSmash, char_script_Human, "Pipe_Ground_HardSmash", sq_idx_Pipe_Ground_HardSmash) // FUNCTION: SHH 0x10b4b270

SCRIPT_SEQUENCE_INIT(seq_Pipe_Ground_HardSmash) // FUNCTION: SHH 0x10b4b2c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 0.75f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Ground_HardSmash) // FUNCTION: SHH 0x10b4b3b0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4b680
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4b6a0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4b710


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4b740


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10b4b770
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TFrameRangeCondition condition(13, 13, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b4b790


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TFrameRangeCondition condition(14, 34, -1), ) // FUNCTION: SHH 0x10b4b7d0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b4b7f0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TFrameRangeCondition condition(36, 39, -1), ) // FUNCTION: SHH 0x10b4b820
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TFrameRangeCondition condition(40, 40, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4b840


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x10b4b870
SCRIPT_SEQUENCE_TICK(seq_Pipe_Ground_HardSmash, char_script_Human) // FUNCTION: SHH 0x10b4b890

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Ground_HardSmash)


// Stomps with the right foot; Alex does this to a swarm while he holds a pipe or an axe. The foot can hit from
// tick 24 to 27 and is 30% larger then.
short sq_idx_Pipe_GroundStomp;
SCRIPT_SEQUENCE(seq_Pipe_GroundStomp, char_script_Human, "Pipe_GroundStomp", sq_idx_Pipe_GroundStomp) // FUNCTION: SHH 0x10b4b8c0

SCRIPT_SEQUENCE_INIT(seq_Pipe_GroundStomp) // FUNCTION: SHH 0x10b4b910
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "alx_pipe_groundstomp";



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_GroundStomp) // FUNCTION: SHH 0x10b4b9f0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4bca0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f);) // FUNCTION: SHH 0x10b4bcc0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4bd10


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x10b4bd40
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TFrameRangeCondition condition(11, 11, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b4bd60


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TFrameRangeCondition condition(12, 23, -1), ) // FUNCTION: SHH 0x10b4bda0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TFrameRangeCondition condition(24, 24, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.3f, 1.3f);) // FUNCTION: SHH 0x10b4bdc0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TFrameRangeCondition condition(25, 26, -1), ) // FUNCTION: SHH 0x10b4be10
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TFrameRangeCondition condition(27, 27, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f);) // FUNCTION: SHH 0x10b4be30


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TFrameRangeCondition condition(28, -1, -1), ) // FUNCTION: SHH 0x10b4be80
SCRIPT_SEQUENCE_TICK(seq_Pipe_GroundStomp, char_script_Human) // FUNCTION: SHH 0x10b4bea0

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_GroundStomp)





// Light pipe smash at Asphyxia's tail, with the clip of the ground smash. The pipe can hit from tick 26 to 33.
short sq_idx_Pipe_Tail_QuickSmash;
SCRIPT_SEQUENCE(seq_Pipe_Tail_QuickSmash, char_script_Human, "Pipe_Tail_QuickSmash", sq_idx_Pipe_Tail_QuickSmash) // FUNCTION: SHH 0x10b4bed0

SCRIPT_SEQUENCE_INIT(seq_Pipe_Tail_QuickSmash) // FUNCTION: SHH 0x10b4bf20
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Tail_QuickSmash) // FUNCTION: SHH 0x10b4c010
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4c2e0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4c300


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4c370


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4c3a0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10b4c3d0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TFrameRangeCondition condition(13, 13, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b4c3f0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TFrameRangeCondition condition(14, 25, -1), ) // FUNCTION: SHH 0x10b4c430
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TFrameRangeCondition condition(26, 26, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b4c450


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TFrameRangeCondition condition(27, 32, -1), ) // FUNCTION: SHH 0x10b4c480
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TFrameRangeCondition condition(33, 33, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4c4a0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x10b4c4d0
SCRIPT_SEQUENCE_TICK(seq_Pipe_Tail_QuickSmash, char_script_Human) // FUNCTION: SHH 0x10b4c4f0

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Tail_QuickSmash)


// Heavy smash at Asphyxia's tail. Can be charged by holding heavy attack, like the heavy ground smash.
short sq_idx_Pipe_Tail_QuickSmash_Heavy;
SCRIPT_SEQUENCE(seq_Pipe_Tail_QuickSmash_Heavy, char_script_Human, "Pipe_Tail_QuickSmash_Heavy", sq_idx_Pipe_Tail_QuickSmash_Heavy) // FUNCTION: SHH 0x10b4c520

SCRIPT_SEQUENCE_INIT(seq_Pipe_Tail_QuickSmash_Heavy) // FUNCTION: SHH 0x10b4c570
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Tail_QuickSmash_Heavy) // FUNCTION: SHH 0x10b4c660
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash_Heavy, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4c740
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4c760


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearLabel();

		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4c7d0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearLabel();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4c800
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash_Heavy, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.Melee_ChargeUpAttack("Charged_Pipe_Tail_Heavy", 3, 10, 35, 0.075f, 0.75f, 0.1f); const int iAnimTick = c.Anim_GetTick(0); switch (iAnimTick) { case 13: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 26: c.Inventory_EnableOffensive(true, false); break; case 33: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10b4c830









SCRIPT_SEQUENCE_TICK(seq_Pipe_Tail_QuickSmash_Heavy, char_script_Human) // FUNCTION: SHH 0x10b4c8e0
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Tail_QuickSmash_Heavy)


// First light blow of the pipe combo. Slows down at ticks 45 to 49 to give time for the next input: light
// attack leads to the second blow and heavy attack to the uppercut, each only if that move is unlocked.
short sq_idx_Pipe_Opener;
SCRIPT_SEQUENCE(seq_Pipe_Opener, char_script_Human, "Pipe_Opener", sq_idx_Pipe_Opener) // FUNCTION: SHH 0x10b4c970

SCRIPT_SEQUENCE_INIT(seq_Pipe_Opener) // FUNCTION: SHH 0x10b4c9c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_openerAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_Opener";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Opener) // FUNCTION: SHH 0x10b4cac0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4cf70
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4cf90


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4d000


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4d030


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(0, 7, -1), ) // FUNCTION: SHH 0x10b4d060
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(8, 8, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b4d080

	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(9, 21, -1), ) // FUNCTION: SHH 0x10b4d0c0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(22, 22, 0), c.Anim_SetSpeed(1.2f, 0);) // FUNCTION: SHH 0x10b4d0e0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(23, 26, -1), ) // FUNCTION: SHH 0x10b4d110
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(27, 27, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b4d130


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(28, 33, -1), ) // FUNCTION: SHH 0x10b4d160
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(34, 34, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4d180


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(35, 39, -1), ) // FUNCTION: SHH 0x10b4d1b0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(40, 40, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b4d1d0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(41, 44, -1), ) // FUNCTION: SHH 0x10b4d200
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(45, 49, -1), c.Anim_SetSpeed(0.2f, 0); c.Melee_OfferFinishers(); if (c.Melee_IsMoveUnlocked(4, 2)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Pipe_Combo2, 7, 10, false, 24); } if (c.Melee_IsMoveUnlocked(4, 1)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Pipe_Heavy2, 7, 10, false, 24); } c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b4d220












	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(50, -1, -1), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b4d2f0

SCRIPT_SEQUENCE_TICK(seq_Pipe_Opener, char_script_Human) // FUNCTION: SHH 0x10b4d320
	c.Melee_OfferPerfectDefense("Dodge_L", 22, 25, 12);

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Opener)

// Second and last light blow of the pipe combo. Pressing or holding heavy attack continues with the overhead
// smash, if heavy attacks are unlocked.
short sq_idx_Pipe_Combo2;
SCRIPT_SEQUENCE(seq_Pipe_Combo2, char_script_Human, "Pipe_Combo2", sq_idx_Pipe_Combo2) // FUNCTION: SHH 0x10b4d360

SCRIPT_SEQUENCE_INIT(seq_Pipe_Combo2) // FUNCTION: SHH 0x10b4d3b0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_ComboL";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Combo2) // FUNCTION: SHH 0x10b4d4a0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4d8b0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4d8d0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4d940


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4d970


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(0, 9, 20), ) // FUNCTION: SHH 0x10b4d9a0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(10, 10, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b4d9c0

	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(11, 11, 0), ) // FUNCTION: SHH 0x10b4da00
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(12, 12, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b4da20


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(13, 15, -1), ) // FUNCTION: SHH 0x10b4da50
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b4da70


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x10b4daa0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(20, 20, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4dac0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(21, 30, -1), ) // FUNCTION: SHH 0x10b4daf0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(31, 35, -1), c.Anim_SetSpeed(0.2f, 0); c.Melee_OfferFinishers(); if (c.Melee_IsMoveUnlocked(4, 1)) { c.AI_Blend((c.giCommand_On(4, 0) > 0), sq_idx_Pipe_Heavy3, 0, 10, false, 24); c.AI_Blend(c.gbCommand_WasOn(4, 20, 0, 2), sq_idx_Pipe_Heavy3, 0, 10, false, 24); } c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b4db10












	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(36, -1, -1), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b4dbc0

SCRIPT_SEQUENCE_TICK(seq_Pipe_Combo2, char_script_Human) // FUNCTION: SHH 0x10b4dbf0
	c.Melee_OfferPerfectDefense("Dodge_R", 14, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Combo2)


// Heavy pipe attack from a standing start. Holding the button slows the wind-up to charge the blow; letting go
// speeds it up again. Alex's attempted finisher on an axe head also ends with the last part of it.
short sq_idx_Pipe_Heavy1;
SCRIPT_SEQUENCE(seq_Pipe_Heavy1, char_script_Human, "Pipe_Heavy1", sq_idx_Pipe_Heavy1) // FUNCTION: SHH 0x10b4dc30

SCRIPT_SEQUENCE_INIT(seq_Pipe_Heavy1) // FUNCTION: SHH 0x10b4dc80
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_openerAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_Heavy";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Heavy1) // FUNCTION: SHH 0x10b4dd80
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4dfa0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4dfc0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10b4e030
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4e060


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TFrameRangeCondition condition(0, 51, -1), c.Melee_ChargeUpAttack("Charged_Pipe_Heavy1", 9, 19, 47, 0.075f, 1.0f, 0.1f); switch (c.Sequence_GetTick(0)) { case 21: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 35: c.Inventory_EnableOffensive(true, false); break; case 40: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10b4e090









	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TFrameRangeCondition condition(52, 52, 0), c.Anim_SetSpeed(0.2f, 0);) // FUNCTION: SHH 0x10b4e140


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TFrameRangeCondition condition(53, 54, -1), ) // FUNCTION: SHH 0x10b4e170
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TFrameRangeCondition condition(55, 55, 0), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b4e190


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TFrameRangeCondition condition(56, -1, -1), ) // FUNCTION: SHH 0x10b4e1c0
SCRIPT_SEQUENCE_TICK(seq_Pipe_Heavy1, char_script_Human) // FUNCTION: SHH 0x10b4e1e0
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 9 && c.Sequence_GetTick(0) <= 19)
	{
		c.Anim_SetSpeed(1.0f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_L", 31, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Heavy1)


// Heavy uppercut after the first blow of the combo. Can be charged; the pipe can hit from tick 25 to 30.
short sq_idx_Pipe_Heavy2;
SCRIPT_SEQUENCE(seq_Pipe_Heavy2, char_script_Human, "Pipe_Heavy2", sq_idx_Pipe_Heavy2) // FUNCTION: SHH 0x10b4e2c0

SCRIPT_SEQUENCE_INIT(seq_Pipe_Heavy2) // FUNCTION: SHH 0x10b4e310
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_UppercutL";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Heavy2) // FUNCTION: SHH 0x10b4e400
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4e620
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4e640


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10b4e6b0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4e6e0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TFrameRangeCondition condition(0, 42, -1), c.Melee_ChargeUpAttack("Charged_Pipe_Heavy2", 7, 16, 47, 0.075f, 1.0f, 0.1f); switch (c.Sequence_GetTick(0)) { case 18: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 23: c.GroundEffect(TString("Attachment_R"), false, 5); break; case 25: c.Inventory_EnableOffensive(true, false); break; case 30: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10b4e710










	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TFrameRangeCondition condition(43, 43, 0), c.Anim_SetSpeed(0.2f, 0);) // FUNCTION: SHH 0x10b4e810


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TFrameRangeCondition condition(44, 45, -1), ) // FUNCTION: SHH 0x10b4e840
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TFrameRangeCondition condition(46, 46, 0), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b4e860


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TFrameRangeCondition condition(47, -1, -1), ) // FUNCTION: SHH 0x10b4e890
SCRIPT_SEQUENCE_TICK(seq_Pipe_Heavy2, char_script_Human) // FUNCTION: SHH 0x10b4e8b0
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 7 && c.Sequence_GetTick(0) <= 16)
	{
		c.Anim_SetSpeed(1.0f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_R", 25, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Heavy2)


// Heavy overhead smash after the second blow of the combo. Can be charged; the pipe can hit from tick 33 to 41.
short sq_idx_Pipe_Heavy3;
SCRIPT_SEQUENCE(seq_Pipe_Heavy3, char_script_Human, "Pipe_Heavy3", sq_idx_Pipe_Heavy3) // FUNCTION: SHH 0x10b4e990

SCRIPT_SEQUENCE_INIT(seq_Pipe_Heavy3) // FUNCTION: SHH 0x10b4e9e0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_OverHeadSmash";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Heavy3) // FUNCTION: SHH 0x10b4ead0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4ecf0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4ed10


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10b4ed80
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4edb0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TFrameRangeCondition condition(0, 46, -1), c.Melee_ChargeUpAttack("Charged_Pipe_Heavy3", 7, 17, 47, 0.075f, 1.0f, 0.1f); switch (c.Sequence_GetTick(0)) { case 20: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 33: c.Inventory_EnableOffensive(true, false); break; case 36: c.GroundEffect(TString("Attachment_R"), false, 5); break; case 41: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10b4ede0










	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TFrameRangeCondition condition(47, 47, 0), c.Anim_SetSpeed(0.2f, 0);) // FUNCTION: SHH 0x10b4eee0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TFrameRangeCondition condition(48, 49, -1), ) // FUNCTION: SHH 0x10b4ef10
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b4ef30


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10b4ef60
SCRIPT_SEQUENCE_TICK(seq_Pipe_Heavy3, char_script_Human) // FUNCTION: SHH 0x10b4ef80
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 7 && c.Sequence_GetTick(0) <= 17)
	{
		c.Anim_SetSpeed(1.0f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_L", 33, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Heavy3)












// Ducks under an attack with a pipe without moving away. It also counts as a block for the first 16 ticks. From
// tick 15 on it can lead into the upward counterattack; outside the combat stance it ends at tick 40.
short sq_idx_Pipe_Dodge_Duck;
SCRIPT_SEQUENCE(seq_Pipe_Dodge_Duck, char_script_Human, "Pipe_Dodge_Duck", sq_idx_Pipe_Dodge_Duck) // FUNCTION: SHH 0x10b4f060

SCRIPT_SEQUENCE_INIT(seq_Pipe_Dodge_Duck) // FUNCTION: SHH 0x10b4f0b0
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_Duck";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Dodge_Duck) // FUNCTION: SHH 0x10b4f1a0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Duck, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4f370
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b4f390



	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b4f3d0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4f3f0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b4f420
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b4f440

	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(17, 39, -1), ) // FUNCTION: SHH 0x10b4f470
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(40, -1, -1), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.BlendFromCommittedState(-1, 20); }) // FUNCTION: SHH 0x10b4f490


SCRIPT_SEQUENCE_TICK(seq_Pipe_Dodge_Duck, char_script_Human) // FUNCTION: SHH 0x10b4f530
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	if (c.stalkTarget != 0 && c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 8)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 1000.0f, 0, 0.0f);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Dodge_Duck)

// Pipe dodge whose direction is chosen on entry, from the stick and the directions that avoid the attack. Back,
// left and right switch to their own sequences at once; only the forward dodge plays here.
short sq_idx_Pipe_Dodge_Omni;
SCRIPT_SEQUENCE(seq_Pipe_Dodge_Omni, char_script_Human, "Pipe_Dodge_Omni", sq_idx_Pipe_Dodge_Omni) // FUNCTION: SHH 0x10b4f620

SCRIPT_SEQUENCE_INIT(seq_Pipe_Dodge_Omni) // FUNCTION: SHH 0x10b4f670
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_DodgeF";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Dodge_Omni) // FUNCTION: SHH 0x10b4f760
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Omni, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4f8e0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.rDodgeNavAngle = 0.0f; const int iDodgeDir = c.Melee_SelectDodgeDirection(); c.bDirTransFromOmniDodge = (iDodgeDir != 1); if (c.bDirTransFromOmniDodge) { c.bUsingAutoDodge = true; if (iDodgeDir == 2) { c.Blend(sq_idx_Pipe_Dodge_Back, 0, 10, false); } else if (iDodgeDir == 3) { c.Blend(sq_idx_Pipe_Dodge_Left, 0, 10, false); } else { c.Blend(sq_idx_Pipe_Dodge_Right, 0, 10, false); } }) // FUNCTION: SHH 0x10b4f900


















	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b4f9b0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4f9f0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0));) // FUNCTION: SHH 0x10b4fa20


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(10, 34, -1), ) // FUNCTION: SHH 0x10b4faa0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(35, -1, -1), ) // FUNCTION: SHH 0x10b4fac0
SCRIPT_SEQUENCE_TICK(seq_Pipe_Dodge_Omni, char_script_Human) // FUNCTION: SHH 0x10b4fae0
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Dodge_Omni)

































// Dodges with a pipe to the left, right, front and back. Each moves the character for 16 ticks, twice as hard
// while an enemy is targeted, and counts as a block meanwhile unless the direction was chosen automatically.
// From tick 15 on each can lead into a counterattack.
short sq_idx_Pipe_Dodge_Left;
SCRIPT_SEQUENCE(seq_Pipe_Dodge_Left, char_script_Human, "Pipe_Dodge_Left", sq_idx_Pipe_Dodge_Left) SCRIPT_SEQUENCE_INIT(seq_Pipe_Dodge_Left) m_defaultCategory.Set(_sqcat_dodge); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_leftAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); m_animName = "ALX_Pipe_DodgeL"; SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Dodge_Left) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Left", 0); c.rDodgeNavAngle = -90.0f; if (c.bAllowBlockingDuckTest && !c.bUsingAutoDodge) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.bUsingAutoDodge = false; c.Melee_DefenseHandleExit();) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Left, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(-((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0)), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0 && 1) ? 1.0f : 0.0f) + 0.0));) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Left, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Left, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Pipe_Dodge_Left, char_script_Human) c.Melee_DefenseOfferAttacks(15, 45, 4); c.Melee_DefenseOfferEarlyExit(-1); c.Melee_DefenseRotateScaled(false); SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Dodge_Left) // FUNCTION: SHH 0x10b4fb30 // FUNCTION: SHH 0x10b4fb80 // FUNCTION: SHH 0x10b4fc60 // FUNCTION: SHH 0x10b4fde0 // FUNCTION: SHH 0x10b4fe00 // FUNCTION: SHH 0x10b4fe70 // FUNCTION: SHH 0x10b4feb0 // FUNCTION: SHH 0x10b4fee0 // FUNCTION: SHH 0x10b4ffc0 // FUNCTION: SHH 0x10b4fff0 // FUNCTION: SHH 0x10b50010
short sq_idx_Pipe_Dodge_Right;
SCRIPT_SEQUENCE(seq_Pipe_Dodge_Right, char_script_Human, "Pipe_Dodge_Right", sq_idx_Pipe_Dodge_Right) SCRIPT_SEQUENCE_INIT(seq_Pipe_Dodge_Right) m_defaultCategory.Set(_sqcat_dodge); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_rightAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); m_animName = "ALX_Pipe_DodgeR"; SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Dodge_Right) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Right", 0); c.rDodgeNavAngle = 90.0f; if (c.bAllowBlockingDuckTest && !c.bUsingAutoDodge) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.bUsingAutoDodge = false; c.Melee_DefenseHandleExit();) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Right, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0 && 1) ? 1.0f : 0.0f) + 0.0));) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Right, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Right, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Pipe_Dodge_Right, char_script_Human) c.Melee_DefenseOfferAttacks(15, 45, 4); c.Melee_DefenseOfferEarlyExit(-1); c.Melee_DefenseRotateScaled(false); SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Dodge_Right) // FUNCTION: SHH 0x10b50060 // FUNCTION: SHH 0x10b500b0 // FUNCTION: SHH 0x10b50190 // FUNCTION: SHH 0x10b50310 // FUNCTION: SHH 0x10b50330 // FUNCTION: SHH 0x10b503a0 // FUNCTION: SHH 0x10b503e0 // FUNCTION: SHH 0x10b50410 // FUNCTION: SHH 0x10b504e0 // FUNCTION: SHH 0x10b50510 // FUNCTION: SHH 0x10b50530
short sq_idx_Pipe_Dodge_Forward;
SCRIPT_SEQUENCE(seq_Pipe_Dodge_Forward, char_script_Human, "Pipe_Dodge_Forward", sq_idx_Pipe_Dodge_Forward) SCRIPT_SEQUENCE_INIT(seq_Pipe_Dodge_Forward) m_defaultCategory.Set(_sqcat_dodge); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_upAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); m_animName = "ALX_Pipe_DodgeF"; SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Dodge_Forward) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Forward, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Forward", 0); c.rDodgeNavAngle = 0.0f; if (c.bAllowBlockingDuckTest && !c.bUsingAutoDodge) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.bUsingAutoDodge = false; c.Melee_DefenseHandleExit();) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0));) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Pipe_Dodge_Forward, char_script_Human) c.Melee_DefenseOfferAttacks(15, 45, 4); c.Melee_DefenseOfferEarlyExit(-1); c.Melee_DefenseRotateScaled(false); SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Dodge_Forward) // FUNCTION: SHH 0x10b50580 // FUNCTION: SHH 0x10b505d0 // FUNCTION: SHH 0x10b506b0 // FUNCTION: SHH 0x10b50830 // FUNCTION: SHH 0x10b50850 // FUNCTION: SHH 0x10b508c0 // FUNCTION: SHH 0x10b50900 // FUNCTION: SHH 0x10b50930 // FUNCTION: SHH 0x10b509b0 // FUNCTION: SHH 0x10b509e0 // FUNCTION: SHH 0x10b50a00
short sq_idx_Pipe_Dodge_Back;
SCRIPT_SEQUENCE(seq_Pipe_Dodge_Back, char_script_Human, "Pipe_Dodge_Back", sq_idx_Pipe_Dodge_Back) SCRIPT_SEQUENCE_INIT(seq_Pipe_Dodge_Back) m_defaultCategory.Set(_sqcat_dodge); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_downAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); m_animName = "ALX_Pipe_DodgeB"; SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Dodge_Back) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Back", 0); c.rDodgeNavAngle = 180.0f; if (c.bAllowBlockingDuckTest && !c.bUsingAutoDodge) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.bUsingAutoDodge = false; c.Melee_DefenseHandleExit();) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Back, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, -((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0)));) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Back, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Back, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Pipe_Dodge_Back, char_script_Human) c.Melee_DefenseOfferAttacks(15, 45, 4); c.Melee_DefenseOfferEarlyExit(-1); c.Melee_DefenseRotateScaled(false); SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Dodge_Back) // FUNCTION: SHH 0x10b50a50 // FUNCTION: SHH 0x10b50aa0 // FUNCTION: SHH 0x10b50b80 // FUNCTION: SHH 0x10b50d00 // FUNCTION: SHH 0x10b50d20 // FUNCTION: SHH 0x10b50d90 // FUNCTION: SHH 0x10b50dd0 // FUNCTION: SHH 0x10b50e00 // FUNCTION: SHH 0x10b50e90 // FUNCTION: SHH 0x10b50ec0 // FUNCTION: SHH 0x10b50ee0












// Counterattack after a duck or a forward dodge, also for axes. Puts the character into the combat stance if
// needed; the weapon can hit from tick 11 to 18.
short sq_idx_Pipe_Counter_Up;
SCRIPT_SEQUENCE(seq_Pipe_Counter_Up, char_script_Human, "Pipe_Counter_Up", sq_idx_Pipe_Counter_Up) // FUNCTION: SHH 0x10b50f30

SCRIPT_SEQUENCE_INIT(seq_Pipe_Counter_Up) // FUNCTION: SHH 0x10b50f80
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_CounterU";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Counter_Up) // FUNCTION: SHH 0x10b51070
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b51390
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0); if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); } if (c.Item_IsWeaponInHand(5, -1)) { c.CharEventManager_OverrideSequence("Axe_Counter_Up", 0); }) // FUNCTION: SHH 0x10b513b0











	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b514e0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b51510


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TFrameRangeCondition condition(0, 7, -1), ) // FUNCTION: SHH 0x10b51540
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TFrameRangeCondition condition(8, 8, 0), c.GroundEffect(TString("Attachment_R"), false, 5);) // FUNCTION: SHH 0x10b51560

	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TFrameRangeCondition condition(9, 9, 0), ) // FUNCTION: SHH 0x10b515a0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TFrameRangeCondition condition(10, 10, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b515c0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TFrameRangeCondition condition(11, 11, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b51600


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TFrameRangeCondition condition(12, 17, -1), ) // FUNCTION: SHH 0x10b51630
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TFrameRangeCondition condition(18, 18, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b51650


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TFrameRangeCondition condition(19, -1, -1), ) // FUNCTION: SHH 0x10b51680
SCRIPT_SEQUENCE_TICK(seq_Pipe_Counter_Up, char_script_Human) // FUNCTION: SHH 0x10b516a0
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Counter_Up)

// Counterattack after a backward dodge, also for axes. Order soldiers with a pipe can also answer a
// counterattack with it. The weapon can hit from tick 21 to 27.
short sq_idx_Pipe_Counter_Down;
SCRIPT_SEQUENCE(seq_Pipe_Counter_Down, char_script_Human, "Pipe_Counter_Down", sq_idx_Pipe_Counter_Down) // FUNCTION: SHH 0x10b51710

SCRIPT_SEQUENCE_INIT(seq_Pipe_Counter_Down) // FUNCTION: SHH 0x10b51760
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_CounterD";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Counter_Down) // FUNCTION: SHH 0x10b51850
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b51bc0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0); if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); } if (c.Item_IsWeaponInHand(5, -1)) { c.CharEventManager_OverrideSequence("Axe_Counter_Down", 0); }) // FUNCTION: SHH 0x10b51be0












	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b51d10



	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b51d40


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(0, 17, -1), ) // FUNCTION: SHH 0x10b51d70
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(18, 18, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b51d90


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(19, 20, -1), ) // FUNCTION: SHH 0x10b51dd0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(21, 21, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b51df0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(22, 24, -1), ) // FUNCTION: SHH 0x10b51e20
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(25, 25, 0), c.GroundEffect(TString("Attachment_R"), false, 5);) // FUNCTION: SHH 0x10b51e40

	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(26, 26, 0), ) // FUNCTION: SHH 0x10b51e80
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(27, 27, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b51ea0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(28, -1, -1), ) // FUNCTION: SHH 0x10b51ed0
SCRIPT_SEQUENCE_TICK(seq_Pipe_Counter_Down, char_script_Human) // FUNCTION: SHH 0x10b51ef0
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Counter_Down)


// Counterattack after a dodge to the right, also for axes. The weapon can hit from tick 23 to 30.
short sq_idx_Pipe_Counter_Left;
SCRIPT_SEQUENCE(seq_Pipe_Counter_Left, char_script_Human, "Pipe_Counter_Left", sq_idx_Pipe_Counter_Left) // FUNCTION: SHH 0x10b51f60

SCRIPT_SEQUENCE_INIT(seq_Pipe_Counter_Left) // FUNCTION: SHH 0x10b51fb0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_CounterL";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Counter_Left) // FUNCTION: SHH 0x10b520a0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b52370
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0); if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); } if (c.Item_IsWeaponInHand(5, -1)) { c.CharEventManager_OverrideSequence("Axe_Counter_Left", 0); }) // FUNCTION: SHH 0x10b52390













	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b524c0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b524f0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b52520
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TFrameRangeCondition condition(20, 20, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b52540


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TFrameRangeCondition condition(21, 22, -1), ) // FUNCTION: SHH 0x10b52580
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TFrameRangeCondition condition(23, 23, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b525a0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TFrameRangeCondition condition(24, 29, -1), ) // FUNCTION: SHH 0x10b525d0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b525f0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b52620
SCRIPT_SEQUENCE_TICK(seq_Pipe_Counter_Left, char_script_Human) // FUNCTION: SHH 0x10b52640
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Counter_Left)


// Counterattack after a dodge to the left, also for axes. The weapon can hit from tick 23 to 30.
short sq_idx_Pipe_Counter_Right;
SCRIPT_SEQUENCE(seq_Pipe_Counter_Right, char_script_Human, "Pipe_Counter_Right", sq_idx_Pipe_Counter_Right) // FUNCTION: SHH 0x10b526b0

SCRIPT_SEQUENCE_INIT(seq_Pipe_Counter_Right) // FUNCTION: SHH 0x10b52700
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_CounterR";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Counter_Right) // FUNCTION: SHH 0x10b527f0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b52ac0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0); if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); } if (c.Item_IsWeaponInHand(5, -1)) { c.CharEventManager_OverrideSequence("Axe_Counter_Right", 0); }) // FUNCTION: SHH 0x10b52ae0













	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b52c10


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b52c40


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b52c70
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TFrameRangeCondition condition(20, 20, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b52c90


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TFrameRangeCondition condition(21, 22, -1), ) // FUNCTION: SHH 0x10b52cd0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TFrameRangeCondition condition(23, 23, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b52cf0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TFrameRangeCondition condition(24, 29, -1), ) // FUNCTION: SHH 0x10b52d20
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b52d40


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b52d70
SCRIPT_SEQUENCE_TICK(seq_Pipe_Counter_Right, char_script_Human) // FUNCTION: SHH 0x10b52d90
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Counter_Right)
