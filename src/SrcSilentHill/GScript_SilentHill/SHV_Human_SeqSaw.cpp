// SHV_Human_SeqSaw.cpp
#include "SHV_HumanCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
#include "StdDynArray.hpp"












// Standing idle with the saw, in a loop.
short sq_idx_Saw_Idle;
SCRIPT_SEQUENCE(seq_Saw_Idle, char_script_Human, "Saw_Idle", sq_idx_Saw_Idle) // FUNCTION: SHH 0x10b605c0

SCRIPT_SEQUENCE_INIT(seq_Saw_Idle) // FUNCTION: SHH 0x10b60610
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Saw_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Saw_Idle) // FUNCTION: SHH 0x10b60640

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b606e0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10b60700
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b60720
SCRIPT_SEQUENCE_TICK(seq_Saw_Idle, char_script_Human) // FUNCTION: SHH 0x10b60740

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Idle)


// One look around while standing with the saw, at a random speed of 0.5 to 0.8, then back to the idle.
short sq_idx_Saw_Idle_Look;
SCRIPT_SEQUENCE(seq_Saw_Idle_Look, char_script_Human, "Saw_Idle_Look", sq_idx_Saw_Idle_Look) // FUNCTION: SHH 0x10b60770

SCRIPT_SEQUENCE_INIT(seq_Saw_Idle_Look) // FUNCTION: SHH 0x10b607c0
	m_defaultCategory.Set(_sqcat_idle);


	m_animName = "ALX_Saw_Look";

SCRIPT_SEQUENCE_EVENTS(seq_Saw_Idle_Look) // FUNCTION: SHH 0x10b607f0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_Look, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdle_ForceLook = true; c.Anim_SetSpeed((float)c.giRandom(0, 3) * 0.1f + 0.5f, 0);) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdle_ForceLook = false;) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b608d0 // FUNCTION: SHH 0x10b608f0 // FUNCTION: SHH 0x10b60950 // FUNCTION: SHH 0x10b60970
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_Look, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b609a0
SCRIPT_SEQUENCE_TICK(seq_Saw_Idle_Look, char_script_Human) // FUNCTION: SHH 0x10b609c0

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Idle_Look)


// Raises the saw from the idle into the combat stance, turning towards the target, and leads into the stalk
// movement.
short sq_idx_Saw_Idle_ToStalk;
SCRIPT_SEQUENCE(seq_Saw_Idle_ToStalk, char_script_Human, "Saw_Idle_ToStalk", sq_idx_Saw_Idle_ToStalk) // FUNCTION: SHH 0x10b609f0

SCRIPT_SEQUENCE_INIT(seq_Saw_Idle_ToStalk) // FUNCTION: SHH 0x10b60a40
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Saw_IdleToStalk";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_Idle_ToStalk) // FUNCTION: SHH 0x10b60a80
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_ToStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Stalk, 0, 10, false); c.Nav_UpdateOmniBlend();) // FUNCTION: SHH 0x10b60b60 // FUNCTION: SHH 0x10b60b80 // FUNCTION: SHH 0x10b60ba0 // FUNCTION: SHH 0x10b60bc0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_ToStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), if (c.stalkTarget != 0 && c.GetTurnSpeed() > 0.0f) { c.Rotate_FaceTarget(c.stalkTarget, c.GetTurnSpeed(), 0, 0.0f); }) // FUNCTION: SHH 0x10b60c00
SCRIPT_SEQUENCE_TICK(seq_Saw_Idle_ToStalk, char_script_Human) // FUNCTION: SHH 0x10b60c60

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Idle_ToStalk)


// Lowers the saw from the combat stance and leads back to the idle.
short sq_idx_Saw_Idle_FromStalk;
SCRIPT_SEQUENCE(seq_Saw_Idle_FromStalk, char_script_Human, "Saw_Idle_FromStalk", sq_idx_Saw_Idle_FromStalk) // FUNCTION: SHH 0x10b60c90

SCRIPT_SEQUENCE_INIT(seq_Saw_Idle_FromStalk) // FUNCTION: SHH 0x10b60ce0
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Saw_StalkToIdle";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_Idle_FromStalk) // FUNCTION: SHH 0x10b60d20
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_FromStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b60e00 // FUNCTION: SHH 0x10b60e20 // FUNCTION: SHH 0x10b60e40 // FUNCTION: SHH 0x10b60e60
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_FromStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b60e90
SCRIPT_SEQUENCE_TICK(seq_Saw_Idle_FromStalk, char_script_Human) // FUNCTION: SHH 0x10b60eb0

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Idle_FromStalk)

// Walking and running with the saw in the forward half of the movement directions. Blends between ten clips:
// four directions and an idle, each for walking and running. Also plays the player's breathing sound when
// running.
short sq_idx_Saw_OmniNavF;
SCRIPT_SEQUENCE(seq_Saw_OmniNavF, char_script_Human, "Saw_OmniNavF", sq_idx_Saw_OmniNavF) // FUNCTION: SHH 0x10b60ee0

SCRIPT_SEQUENCE_INIT(seq_Saw_OmniNavF) // FUNCTION: SHH 0x10b60f30
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_Saw_WalkF, ALX_Saw_WalkFR, ALX_Saw_WalkB, ALX_Saw_WalkFL, ALX_Saw_Idle, \t\t\t\t\t\t\t\t\tALX_Saw_RunF_v2, ALX_Saw_RunFR_v2, ALX_Saw_RunB, ALX_Saw_RunFL_v2, ALX_Saw_Idle";
	m_style = 12;




SCRIPT_SEQUENCE_EVENTS(seq_Saw_OmniNavF) // FUNCTION: SHH 0x10b60f80
	SCRIPT_SEQUENCE_EVENT(seq_Saw_OmniNavF, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b61000
	SCRIPT_SEQUENCE_EVENT(seq_Saw_OmniNavF, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b61020
SCRIPT_SEQUENCE_TICK(seq_Saw_OmniNavF, char_script_Human) // FUNCTION: SHH 0x10b61040
	c.PlayBreathingSounds();
SCRIPT_SEQUENCE_INSTANCE(seq_Saw_OmniNavF)


// Walking and running with the saw in the backward half of the movement directions, blended in the same way.
short sq_idx_Saw_OmniNavB;
SCRIPT_SEQUENCE(seq_Saw_OmniNavB, char_script_Human, "Saw_OmniNavB", sq_idx_Saw_OmniNavB) // FUNCTION: SHH 0x10b61070

SCRIPT_SEQUENCE_INIT(seq_Saw_OmniNavB) // FUNCTION: SHH 0x10b610c0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_Saw_WalkF, ALX_Saw_WalkBR, ALX_Saw_WalkB, ALX_Saw_WalkBL, ALX_Saw_Idle, \t\t\t\t\t\t\t\t\tALX_Saw_RunF_v2, ALX_Saw_RunBR, ALX_Saw_RunB, ALX_Saw_RunBL, ALX_Saw_Idle";
	m_style = 12;




SCRIPT_SEQUENCE_EVENTS(seq_Saw_OmniNavB) // FUNCTION: SHH 0x10b61110
	SCRIPT_SEQUENCE_EVENT(seq_Saw_OmniNavB, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b61190
	SCRIPT_SEQUENCE_EVENT(seq_Saw_OmniNavB, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b611b0
SCRIPT_SEQUENCE_TICK(seq_Saw_OmniNavB, char_script_Human) // FUNCTION: SHH 0x10b611d0

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_OmniNavB)



// Turns left on the spot with the saw, in a loop. The animation's own movement is off meanwhile.
short sq_idx_Saw_TurnL;
SCRIPT_SEQUENCE(seq_Saw_TurnL, char_script_Human, "Saw_TurnL", sq_idx_Saw_TurnL) // FUNCTION: SHH 0x10b61200

SCRIPT_SEQUENCE_INIT(seq_Saw_TurnL) // FUNCTION: SHH 0x10b61250
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Saw_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_Saw_TurnL) // FUNCTION: SHH 0x10b61290
	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b61350
	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b61370


	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b613a0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b613d0
SCRIPT_SEQUENCE_TICK(seq_Saw_TurnL, char_script_Human) // FUNCTION: SHH 0x10b613f0

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_TurnL)


// Turns right on the spot with the saw, in a loop. The animation's own movement is off meanwhile.
short sq_idx_Saw_TurnR;
SCRIPT_SEQUENCE(seq_Saw_TurnR, char_script_Human, "Saw_TurnR", sq_idx_Saw_TurnR) // FUNCTION: SHH 0x10b61420

SCRIPT_SEQUENCE_INIT(seq_Saw_TurnR) // FUNCTION: SHH 0x10b61470
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Saw_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_Saw_TurnR) // FUNCTION: SHH 0x10b614b0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b61570
	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b61590


	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b615c0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b615f0
SCRIPT_SEQUENCE_TICK(seq_Saw_TurnR, char_script_Human) // FUNCTION: SHH 0x10b61610

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_TurnR)




























// Quarter and half turns on the spot to the left and right with the saw. The turn is spread evenly over the
// clip, but each step is cut to whole degrees, so the character can end up short of 90 or 180.
short sq_idx_Saw_TurnL90;
SCRIPT_SEQUENCE(seq_Saw_TurnL90, char_script_Human, "Saw_TurnL90", sq_idx_Saw_TurnL90) SCRIPT_SEQUENCE_INIT(seq_Saw_TurnL90) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Saw_TurnL90_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Saw_TurnL90) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL90, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL90, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(90 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Saw_TurnL90, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_TurnL90) short sq_idx_Saw_TurnL180; // FUNCTION: SHH 0x10b61640 // FUNCTION: SHH 0x10b61690 // FUNCTION: SHH 0x10b616c0 // FUNCTION: SHH 0x10b617a0 // FUNCTION: SHH 0x10b617c0 // FUNCTION: SHH 0x10b617e0 // FUNCTION: SHH 0x10b61800 // FUNCTION: SHH 0x10b61830 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b61880
SCRIPT_SEQUENCE(seq_Saw_TurnL180, char_script_Human, "Saw_TurnL180", sq_idx_Saw_TurnL180) SCRIPT_SEQUENCE_INIT(seq_Saw_TurnL180) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Saw_TurnL180_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Saw_TurnL180) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL180, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL180, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(180 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Saw_TurnL180, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_TurnL180) short sq_idx_Saw_TurnR90; // FUNCTION: SHH 0x10b618b0 // FUNCTION: SHH 0x10b61900 // FUNCTION: SHH 0x10b61930 // FUNCTION: SHH 0x10b61a10 // FUNCTION: SHH 0x10b61a30 // FUNCTION: SHH 0x10b61a50 // FUNCTION: SHH 0x10b61a70 // FUNCTION: SHH 0x10b61aa0 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b61af0
SCRIPT_SEQUENCE(seq_Saw_TurnR90, char_script_Human, "Saw_TurnR90", sq_idx_Saw_TurnR90) SCRIPT_SEQUENCE_INIT(seq_Saw_TurnR90) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Saw_TurnR90_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Saw_TurnR90) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR90, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR90, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(-90 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Saw_TurnR90, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_TurnR90) short sq_idx_Saw_TurnR180; // FUNCTION: SHH 0x10b61b20 // FUNCTION: SHH 0x10b61b70 // FUNCTION: SHH 0x10b61ba0 // FUNCTION: SHH 0x10b61c80 // FUNCTION: SHH 0x10b61ca0 // FUNCTION: SHH 0x10b61cc0 // FUNCTION: SHH 0x10b61ce0 // FUNCTION: SHH 0x10b61d10 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b61d60
SCRIPT_SEQUENCE(seq_Saw_TurnR180, char_script_Human, "Saw_TurnR180", sq_idx_Saw_TurnR180) SCRIPT_SEQUENCE_INIT(seq_Saw_TurnR180) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Saw_TurnR180_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Saw_TurnR180) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR180, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR180, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(-180 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Saw_TurnR180, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_TurnR180) // FUNCTION: SHH 0x10b61d90 // FUNCTION: SHH 0x10b61de0 // FUNCTION: SHH 0x10b61e10 // FUNCTION: SHH 0x10b61ef0 // FUNCTION: SHH 0x10b61f10 // FUNCTION: SHH 0x10b61f30 // FUNCTION: SHH 0x10b61f50 // FUNCTION: SHH 0x10b61f80 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b61fd0





// Moves in the combat stance with the saw. Blends between clips for four directions and one for standing still.
short sq_idx_Saw_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Saw_Omni_Stalk, char_script_Human, "Saw_Omni_Stalk", sq_idx_Saw_Omni_Stalk) // FUNCTION: SHH 0x10b62000

SCRIPT_SEQUENCE_INIT(seq_Saw_Omni_Stalk) // FUNCTION: SHH 0x10b62050
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);


	m_animName = "ALX_Saw_StalkF, ALX_Saw_StalkR, ALX_Saw_StalkB, ALX_Saw_StalkL, ALX_Saw_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_Omni_Stalk) // FUNCTION: SHH 0x10b62090
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Omni_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b62110
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Omni_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b62130
SCRIPT_SEQUENCE_TICK(seq_Saw_Omni_Stalk, char_script_Human) // FUNCTION: SHH 0x10b62150

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Omni_Stalk)



// Turns left on the spot in the combat stance with the saw. The animation's own movement is off meanwhile.
short sq_idx_Saw_TurnL_Stalk;
SCRIPT_SEQUENCE(seq_Saw_TurnL_Stalk, char_script_Human, "Saw_TurnL_Stalk", sq_idx_Saw_TurnL_Stalk) // FUNCTION: SHH 0x10b62180

SCRIPT_SEQUENCE_INIT(seq_Saw_TurnL_Stalk) // FUNCTION: SHH 0x10b621d0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Saw_Stalk_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_Saw_TurnL_Stalk) // FUNCTION: SHH 0x10b62210
	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b622d0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b622f0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b62320


	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b62350
SCRIPT_SEQUENCE_TICK(seq_Saw_TurnL_Stalk, char_script_Human) // FUNCTION: SHH 0x10b62370

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_TurnL_Stalk)


// Turns right on the spot in the combat stance with the saw. The animation's own movement is off meanwhile.
short sq_idx_Saw_TurnR_Stalk;
SCRIPT_SEQUENCE(seq_Saw_TurnR_Stalk, char_script_Human, "Saw_TurnR_Stalk", sq_idx_Saw_TurnR_Stalk) // FUNCTION: SHH 0x10b623a0

SCRIPT_SEQUENCE_INIT(seq_Saw_TurnR_Stalk) // FUNCTION: SHH 0x10b623f0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Saw_Stalk_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_Saw_TurnR_Stalk) // FUNCTION: SHH 0x10b62430
	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b624f0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b62510


	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b62540


	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b62570
SCRIPT_SEQUENCE_TICK(seq_Saw_TurnR_Stalk, char_script_Human) // FUNCTION: SHH 0x10b62590

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_TurnR_Stalk)








// Draws the saw, with the clip of the pipe. The item appears in the hand at tick 1, or on exit if that tick was
// never reached.
short sq_idx_Saw_Equip;
SCRIPT_SEQUENCE(seq_Saw_Equip, char_script_Human, "Saw_Equip", sq_idx_Saw_Equip) // FUNCTION: SHH 0x10b625c0

SCRIPT_SEQUENCE_INIT(seq_Saw_Equip) // FUNCTION: SHH 0x10b62610
	m_defaultCategory.Set(_sqcat_idle);


	m_animName = "ALX_Pipe_Draw";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_Equip) // FUNCTION: SHH 0x10b62650
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Equip, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_Equip, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Item_EquipSelected(false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_Equip, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_Equip, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Item_EquipSelected(false);) // FUNCTION: SHH 0x10b62790 // FUNCTION: SHH 0x10b627b0 // FUNCTION: SHH 0x10b627d0 // FUNCTION: SHH 0x10b627f0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Equip, char_script_Human, TFrameRangeCondition condition(2, 5, -1), ) // FUNCTION: SHH 0x10b62810
SCRIPT_SEQUENCE_TICK(seq_Saw_Equip, char_script_Human) // FUNCTION: SHH 0x10b62830

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Equip)

// Puts the saw away, with the clip of the pipe. The item leaves the hand when the sequence ends or is
// interrupted.
short sq_idx_Saw_Pack;
SCRIPT_SEQUENCE(seq_Saw_Pack, char_script_Human, "Saw_Pack", sq_idx_Saw_Pack) // FUNCTION: SHH 0x10b62860

SCRIPT_SEQUENCE_INIT(seq_Saw_Pack) // FUNCTION: SHH 0x10b628b0
	m_defaultCategory.Set(_sqcat_idle);


	m_animName = "ALX_Pipe_Stow";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_Pack) // FUNCTION: SHH 0x10b628f0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Pack, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_Pack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IV.PackTweenOut = true; c.bSawMotorIsOn = false; c.Item_UnequipSelected(false);) // FUNCTION: SHH 0x10b62990 // FUNCTION: SHH 0x10b629b0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Pack, char_script_Human, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x10b629f0
SCRIPT_SEQUENCE_TICK(seq_Saw_Pack, char_script_Human) // FUNCTION: SHH 0x10b62a10

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Pack)







// Stomps with the right foot; Alex does this to a swarm while he holds the saw. The foot can hit from tick 25
// to 27 and is 30% larger then.
short sq_idx_Saw_GroundStomp;
SCRIPT_SEQUENCE(seq_Saw_GroundStomp, char_script_Human, "Saw_GroundStomp", sq_idx_Saw_GroundStomp) // FUNCTION: SHH 0x10b62a40

SCRIPT_SEQUENCE_INIT(seq_Saw_GroundStomp) // FUNCTION: SHH 0x10b62a90
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_animName = "alx_saw_groundstomp";



SCRIPT_SEQUENCE_EVENTS(seq_Saw_GroundStomp) // FUNCTION: SHH 0x10b62ad0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b62d80
	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f);) // FUNCTION: SHH 0x10b62da0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b62df0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x10b62e20
	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TFrameRangeCondition condition(11, 11, 0), c.PlayDialogLine("ESP", 0, true, true, 0);) // FUNCTION: SHH 0x10b62e40


	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TFrameRangeCondition condition(12, 24, -1), ) // FUNCTION: SHH 0x10b62e70
	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TFrameRangeCondition condition(25, 25, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.3f, 1.3f);) // FUNCTION: SHH 0x10b62e90


	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TFrameRangeCondition condition(26, 26, 0), ) // FUNCTION: SHH 0x10b62ee0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TFrameRangeCondition condition(27, 27, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f);) // FUNCTION: SHH 0x10b62f00


	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TFrameRangeCondition condition(28, -1, -1), ) // FUNCTION: SHH 0x10b62f50
SCRIPT_SEQUENCE_TICK(seq_Saw_GroundStomp, char_script_Human) // FUNCTION: SHH 0x10b62f70

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_GroundStomp)








// First light swipe of the saw. Runs the saw's animation with sparks at the blade and smoke at the motor; the
// blade can hit from tick 25 to 35. Light attack at ticks 45 to 50 leads to the second swipe.
short sq_idx_Saw_Swipe_OpenerL;
SCRIPT_SEQUENCE(seq_Saw_Swipe_OpenerL, char_script_Human, "Saw_Swipe_OpenerL", sq_idx_Saw_Swipe_OpenerL) // FUNCTION: SHH 0x10b62fa0

SCRIPT_SEQUENCE_INIT(seq_Saw_Swipe_OpenerL) // FUNCTION: SHH 0x10b62ff0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_openerAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Saw_SwipeL_Opener";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Saw_Swipe_OpenerL) // FUNCTION: SHH 0x10b63060
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b634c0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawSwipe", 0.0f, 0.0f, 0.0f, false, 60.0f); }) // FUNCTION: SHH 0x10b634e0




	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b63770

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b637a0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(0, 5, -1), c.Anim_SetSpeed(0.8f, 0);) // FUNCTION: SHH 0x10b637d0

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(6, 11, -1), c.Anim_SetSpeed(0.6f, 0);) // FUNCTION: SHH 0x10b63800

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(12, 14, -1), c.Anim_SetSpeed(0.4f, 0);) // FUNCTION: SHH 0x10b63830

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(15, 17, -1), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x10b63860

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(18, 18, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b63890

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(19, 24, -1), ) // FUNCTION: SHH 0x10b638c0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(25, 25, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b638e0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(26, 34, -1), ) // FUNCTION: SHH 0x10b63930
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b63950

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(36, 44, -1), ) // FUNCTION: SHH 0x10b63980
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(45, 50, -1), c.AI_Blend(c.gbCommand_WasOn(5, 15, 0, 2), sq_idx_Saw_Swipe_LinkerR, 0, 10, false, 24); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10b639a0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10b63a10
SCRIPT_SEQUENCE_TICK(seq_Saw_Swipe_OpenerL, char_script_Human) // FUNCTION: SHH 0x10b63a30
	c.Melee_OfferPerfectDefense("Dodge_BL", 25, 28, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Swipe_OpenerL)

// Second light swipe of the saw; the blade can hit from tick 20 to 30. Heavy attack then continues with the
// heavy saw attack, in its low version against lurkers and ferals.
short sq_idx_Saw_Swipe_LinkerR;
SCRIPT_SEQUENCE(seq_Saw_Swipe_LinkerR, char_script_Human, "Saw_Swipe_LinkerR", sq_idx_Saw_Swipe_LinkerR) // FUNCTION: SHH 0x10b63a70

SCRIPT_SEQUENCE_INIT(seq_Saw_Swipe_LinkerR) // FUNCTION: SHH 0x10b63ac0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Saw_SwipeR_Combo";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Saw_Swipe_LinkerR) // FUNCTION: SHH 0x10b63b20
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b63ee0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawSwipe", 0.0f, 0.0f, 0.0f, false, 60.0f); }) // FUNCTION: SHH 0x10b63f00




	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b64190


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b641c0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(0, 5, -1), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x10b641f0

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(6, 10, -1), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10b64220

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(11, 12, -1), c.Anim_SetSpeed(0.35f, 0);) // FUNCTION: SHH 0x10b64250

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(13, 15, -1), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x10b64280

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b642b0

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x10b642e0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(20, 20, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b64300


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(21, 29, -1), ) // FUNCTION: SHH 0x10b64350
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER); c.Inventory_EnableOffensive(false, false); if (c.AI_GetTargetCharClass() == 14 || c.AI_GetTargetCharClass() == 12) { c.AI_Blend(c.gbCommand_WasOn(4, 25, 0, 2), sq_idx_Saw_HeavyEnder_Attempt_Low, 10, 10, false, 24); } else { c.AI_Blend(c.gbCommand_WasOn(4, 25, 0, 2), sq_idx_Saw_HeavyEnder_Attempt, 10, 10, false, 24); }) // FUNCTION: SHH 0x10b64370






	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b64430
SCRIPT_SEQUENCE_TICK(seq_Saw_Swipe_LinkerR, char_script_Human) // FUNCTION: SHH 0x10b64450
	c.Melee_OfferPerfectDefense("Dodge_B", 20, 22, 10);

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Swipe_LinkerR)

// Raises the saw for the heavy attack. Letting go of the button before tick 22 cancels it, unless the target is
// stunned. The blade can hit from tick 35 on. At the end, holding the button leads to the miss sequence.
short sq_idx_Saw_HeavyEnder_Attempt;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Attempt, char_script_Human, "Saw_HeavyEnder_Attempt", sq_idx_Saw_HeavyEnder_Attempt) // FUNCTION: SHH 0x10b64490

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Attempt) // FUNCTION: SHH 0x10b644e0
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Saw_Heavy_Attempt";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Attempt) // FUNCTION: SHH 0x10b64540
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b64810
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10b64830
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bSawInHeavyAttack = false; c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b64850


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.giCommand_On(4, 0) > 0) { c.Blend(sq_idx_Saw_HeavyEnder_Miss, 0, 10, false); } else { c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false); }) // FUNCTION: SHH 0x10b64880






	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x10b648e0

	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TFrameRangeCondition condition(16, 20, -1), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10b64910

	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TFrameRangeCondition condition(21, 21, 0), int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER);) // FUNCTION: SHH 0x10b64940

	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TFrameRangeCondition condition(22, 30, -1),
		c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f);
		c.PlayRumble("FallHeavy", 0.4f, 0.0f, 0.0f, false, 60.0f);
		c.Anim_SetSpeed(0.35f, 0);) // FUNCTION: SHH 0x10b64b50
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TFrameRangeCondition condition(31, 34, -1),
		c.StopRumble("FallHeavy");
		c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b64be0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TFrameRangeCondition condition(35, 35, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b64c20



	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TFrameRangeCondition condition(36, 50, -1), ) // FUNCTION: SHH 0x10b64c70
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Attempt, char_script_Human) // FUNCTION: SHH 0x10b64c90
	if (c.giCommand_On(4, 0) <= 0 && !c.Target_IsSqCat(_sqcat_stunned, -1)) { int iCurrFrame = c.Sequence_GetTick(0); c.StopRumble("FallHeavy"); if (iCurrFrame < 22) { c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false); } else { c.Anim_SetSpeed(1.0f, 0); } } c.Melee_OfferPerfectDefense("Dodge_BR", 35, 36, 30);











SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Attempt)

// Low version of the heavy saw attack, for ferals and lurkers. Letting go of the button before tick 22 always
// cancels it. The blade can hit from tick 35 on.
short sq_idx_Saw_HeavyEnder_Attempt_Low;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, "Saw_HeavyEnder_Attempt_Low", sq_idx_Saw_HeavyEnder_Attempt_Low) // FUNCTION: SHH 0x10b64d40

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Attempt_Low) // FUNCTION: SHH 0x10b64d90
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charFeral"));
	m_ScriptBinds.Add(TString("charLurker"));
	m_animName = "ALX_Saw_Heavy_Attempt_Low";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Attempt_Low) // FUNCTION: SHH 0x10b64e80
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b65100
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10b65120
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bSawInHeavyAttack = false; c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b65140


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.giCommand_On(4, 0) > 0) { c.Blend(sq_idx_Saw_HeavyEnder_Miss, 0, 10, false); } else { c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false); }) // FUNCTION: SHH 0x10b65170






	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x10b651d0

	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TFrameRangeCondition condition(16, 21, -1), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10b65200

	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TFrameRangeCondition condition(22, 30, -1), c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.PlayRumble("FallHeavy", 0.4f, 0.0f, 0.0f, false, 60.0f); c.Anim_SetSpeed(0.35f, 0);) // FUNCTION: SHH 0x10b65230




	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TFrameRangeCondition condition(31, 34, -1),
		c.StopRumble("FallHeavy");
		c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b654b0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b654f0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TFrameRangeCondition condition(36, 50, -1), ) // FUNCTION: SHH 0x10b65520
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human) // FUNCTION: SHH 0x10b65540
	if (c.giCommand_On(4, 0) <= 0) { int tick = c.Sequence_GetTick(0); c.StopRumble("FallHeavy"); if (tick < 22) { c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false); } else { c.Anim_SetSpeed(1.0f, 0); } } c.Melee_OfferPerfectDefense("Dodge_BLR", 35, 36, 30);











SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Attempt_Low)

// Keeps the saw running after a heavy attack that ended with the button still held, then lowers it. An AI
// character whose target is 80 degrees or more to one side at tick 25 turns to face it and swipes at that side.
// For the player the tested direction is never set, so whether he turns too is arbitrary.
short sq_idx_Saw_HeavyEnder_Miss;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Miss, char_script_Human, "Saw_HeavyEnder_Miss", sq_idx_Saw_HeavyEnder_Miss) // FUNCTION: SHH 0x10b655e0

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Miss) // FUNCTION: SHH 0x10b65630
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "GA_ALX_Saw_Heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Miss) // FUNCTION: SHH 0x10b65670
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Miss, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b65790
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Miss, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Saw_Heavy_Out", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true;) // FUNCTION: SHH 0x10b657b0




	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Miss, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bSawInHeavyAttack = false;) // FUNCTION: SHH 0x10b65800
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Miss, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) // FUNCTION: SHH 0x10b65820


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Miss, char_script_Human, TFrameRangeCondition condition(0, 24, -1), ) // FUNCTION: SHH 0x10b65850
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Miss, char_script_Human, TFrameRangeCondition condition(25, 25, 0), TVector vDir; c.AI_GetFacingToTarget(vDir); float fAngle = c.AI_GetAngleToFacing(vDir); if (fAngle <= -80.0) { c.Rotate_FaceTarget(c.stalkTarget, 200.0f, 0, 0.0f); if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID()) { c.Blend(sq_idx_Saw_Swipe_OpenerL, 0, 10, false); } } else if (fAngle >= 80.0) { c.Rotate_FaceTarget(c.stalkTarget, 200.0f, 0, 0.0f); if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID()) { c.Blend(sq_idx_Saw_Swipe_LinkerR, 0, 10, false); } }) // FUNCTION: SHH 0x10b65870















SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Miss, char_script_Human) // FUNCTION: SHH 0x10b659a0

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Miss)



// Lowers the saw after a heavy attack. Stops the cutting sounds at tick 7 and the smoke and sparks at tick 35.
short sq_idx_Saw_HeavyEnder_Out;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Out, char_script_Human, "Saw_HeavyEnder_Out", sq_idx_Saw_HeavyEnder_Out) // FUNCTION: SHH 0x10b659d0

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Out) // FUNCTION: SHH 0x10b65a20
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Saw_Heavy_Out";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Out) // FUNCTION: SHH 0x10b65a60
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b65c80
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Saw_Heavy_Out", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f);) // FUNCTION: SHH 0x10b65ca0

	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b65cf0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b65d20


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TFrameRangeCondition condition(0, 6, -1), ) // FUNCTION: SHH 0x10b65d50
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TFrameRangeCondition condition(7, 7, 0), c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop);) // FUNCTION: SHH 0x10b65d70


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TFrameRangeCondition condition(8, 34, -1), ) // FUNCTION: SHH 0x10b65db0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10b65dd0

	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TFrameRangeCondition condition(36, -1, -1), ) // FUNCTION: SHH 0x10b65e10
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Out, char_script_Human) // FUNCTION: SHH 0x10b65e30

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Out)








































// Heavy saw attack on a grabbed victim, one sequence for each kind: humans, axe heads, ferals, lurkers,
// needlers from two sides, nurses, siams and smogs. The attacker cannot be hurt meanwhile. Runs the saw's
// sounds, sparks and rumble, then lets go and lowers the saw.
short sq_idx_Saw_HeavyEnder_GA;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_GA, char_script_Human, "Saw_HeavyEnder_GA", sq_idx_Saw_HeavyEnder_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_GA) m_ScriptBinds.Add(TString("charAlex")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "GA_ALX_Saw_Heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); }) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_GA) short sq_idx_Saw_HeavyEnder_Axehead_GA; // FUNCTION: SHH 0x10b65e60 // FUNCTION: SHH 0x10b65eb0 // FUNCTION: SHH 0x10b65f70 // FUNCTION: SHH 0x10b66050 // FUNCTION: SHH 0x10b66070 // FUNCTION: SHH 0x10b663d0 // FUNCTION: SHH 0x10b66460 // FUNCTION: SHH 0x10b66490 // FUNCTION: SHH 0x10b664b0
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Axehead_GA, char_script_Human, "Saw_HeavyEnder_Axehead_GA", sq_idx_Saw_HeavyEnder_Axehead_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Axehead_GA) m_ScriptBinds.Add(TString("charAxehead")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ga_alx_saw_ahd_heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Axehead_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); }) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Axehead_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Axehead_GA) short sq_idx_Saw_HeavyEnder_Feral_GA; // FUNCTION: SHH 0x10b664e0 // FUNCTION: SHH 0x10b66530 // FUNCTION: SHH 0x10b665f0 // FUNCTION: SHH 0x10b666d0 // FUNCTION: SHH 0x10b666f0 // FUNCTION: SHH 0x10b66a50 // FUNCTION: SHH 0x10b66ae0 // FUNCTION: SHH 0x10b66b10 // FUNCTION: SHH 0x10b66b30
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Feral_GA, char_script_Human, "Saw_HeavyEnder_Feral_GA", sq_idx_Saw_HeavyEnder_Feral_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Feral_GA) m_ScriptBinds.Add(TString("charFeral")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ga_alx_saw_frl_heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Feral_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); }) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Feral_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Feral_GA) short sq_idx_Saw_HeavyEnder_Lurker_GA; // FUNCTION: SHH 0x10b66b60 // FUNCTION: SHH 0x10b66bb0 // FUNCTION: SHH 0x10b66c70 // FUNCTION: SHH 0x10b66d50 // FUNCTION: SHH 0x10b66d70 // FUNCTION: SHH 0x10b670d0 // FUNCTION: SHH 0x10b67160 // FUNCTION: SHH 0x10b67190 // FUNCTION: SHH 0x10b671b0
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Lurker_GA, char_script_Human, "Saw_HeavyEnder_Lurker_GA", sq_idx_Saw_HeavyEnder_Lurker_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Lurker_GA) m_ScriptBinds.Add(TString("charLurker")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ga_alx_saw_lrk_heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Lurker_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); }) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Lurker_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Lurker_GA) short sq_idx_Saw_HeavyEnder_NeedlerL_GA; // FUNCTION: SHH 0x10b671e0 // FUNCTION: SHH 0x10b67230 // FUNCTION: SHH 0x10b672f0 // FUNCTION: SHH 0x10b673d0 // FUNCTION: SHH 0x10b673f0 // FUNCTION: SHH 0x10b67750 // FUNCTION: SHH 0x10b677e0 // FUNCTION: SHH 0x10b67810 // FUNCTION: SHH 0x10b67830
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_NeedlerL_GA, char_script_Human, "Saw_HeavyEnder_NeedlerL_GA", sq_idx_Saw_HeavyEnder_NeedlerL_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_NeedlerL_GA) m_ScriptBinds.Add(TString("charNeedler")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ga_alx_saw_ndl_r_heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_NeedlerL_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); }) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_NeedlerL_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_NeedlerL_GA) short sq_idx_Saw_HeavyEnder_NeedlerR_GA; // FUNCTION: SHH 0x10b67860 // FUNCTION: SHH 0x10b678b0 // FUNCTION: SHH 0x10b67970 // FUNCTION: SHH 0x10b67a50 // FUNCTION: SHH 0x10b67a70 // FUNCTION: SHH 0x10b67dd0 // FUNCTION: SHH 0x10b67e60 // FUNCTION: SHH 0x10b67e90 // FUNCTION: SHH 0x10b67eb0
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_NeedlerR_GA, char_script_Human, "Saw_HeavyEnder_NeedlerR_GA", sq_idx_Saw_HeavyEnder_NeedlerR_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_NeedlerR_GA) m_ScriptBinds.Add(TString("charNeedler")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ga_alx_saw_ndl_l_heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_NeedlerR_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); }) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_NeedlerR_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_NeedlerR_GA) short sq_idx_Saw_HeavyEnder_Nurse_GA; // FUNCTION: SHH 0x10b67ee0 // FUNCTION: SHH 0x10b67f30 // FUNCTION: SHH 0x10b67ff0 // FUNCTION: SHH 0x10b680d0 // FUNCTION: SHH 0x10b680f0 // FUNCTION: SHH 0x10b68450 // FUNCTION: SHH 0x10b684e0 // FUNCTION: SHH 0x10b68510 // FUNCTION: SHH 0x10b68530
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Nurse_GA, char_script_Human, "Saw_HeavyEnder_Nurse_GA", sq_idx_Saw_HeavyEnder_Nurse_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Nurse_GA) m_ScriptBinds.Add(TString("charNurse")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ga_alx_saw_nrs_heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Nurse_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); }) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Nurse_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Nurse_GA) short sq_idx_Saw_HeavyEnder_Siam_GA; // FUNCTION: SHH 0x10b68560 // FUNCTION: SHH 0x10b685b0 // FUNCTION: SHH 0x10b68670 // FUNCTION: SHH 0x10b68750 // FUNCTION: SHH 0x10b68770 // FUNCTION: SHH 0x10b68ad0 // FUNCTION: SHH 0x10b68b60 // FUNCTION: SHH 0x10b68b90 // FUNCTION: SHH 0x10b68bb0
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Siam_GA, char_script_Human, "Saw_HeavyEnder_Siam_GA", sq_idx_Saw_HeavyEnder_Siam_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Siam_GA) m_ScriptBinds.Add(TString("charSiam")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ga_alx_saw_sam_heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Siam_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Siam_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Siam_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); }) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Siam_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Siam_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Siam_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Siam_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Siam_GA) short sq_idx_Saw_HeavyEnder_Smog_GA; // FUNCTION: SHH 0x10b68be0 // FUNCTION: SHH 0x10b68c30 // FUNCTION: SHH 0x10b68cf0 // FUNCTION: SHH 0x10b68dd0 // FUNCTION: SHH 0x10b68df0 // FUNCTION: SHH 0x10b69150 // FUNCTION: SHH 0x10b691e0 // FUNCTION: SHH 0x10b69210 // FUNCTION: SHH 0x10b69230
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Smog_GA, char_script_Human, "Saw_HeavyEnder_Smog_GA", sq_idx_Saw_HeavyEnder_Smog_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Smog_GA) m_ScriptBinds.Add(TString("charSmog")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ga_alx_saw_smg_heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Smog_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); }) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Smog_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Smog_GA) // FUNCTION: SHH 0x10b69260 // FUNCTION: SHH 0x10b692b0 // FUNCTION: SHH 0x10b69370 // FUNCTION: SHH 0x10b69450 // FUNCTION: SHH 0x10b69470 // FUNCTION: SHH 0x10b697d0 // FUNCTION: SHH 0x10b69860 // FUNCTION: SHH 0x10b69890 // FUNCTION: SHH 0x10b698b0










// Counterattack with the saw after a duck or a forward dodge. The blade can hit from tick 21 to 26. Unlike with
// the other weapons, nothing switches the blade or the sparks off if the counterattack is interrupted.
short sq_idx_Saw_Counter_Up;
SCRIPT_SEQUENCE(seq_Saw_Counter_Up, char_script_Human, "Saw_Counter_Up", sq_idx_Saw_Counter_Up) // FUNCTION: SHH 0x10b698e0

SCRIPT_SEQUENCE_INIT(seq_Saw_Counter_Up) // FUNCTION: SHH 0x10b69930
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Saw_CounterU";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Saw_Counter_Up) // FUNCTION: SHH 0x10b69990
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Up, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b69ba0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER);) // FUNCTION: SHH 0x10b69bc0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b69e00


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Up, char_script_Human, TFrameRangeCondition condition(0, 20, 10), ) // FUNCTION: SHH 0x10b69e30
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Up, char_script_Human, TFrameRangeCondition condition(21, 21, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b69e50


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Up, char_script_Human, TFrameRangeCondition condition(22, 25, -1), ) // FUNCTION: SHH 0x10b69e80
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Up, char_script_Human, TFrameRangeCondition condition(26, 26, 0), c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b69ea0



	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Up, char_script_Human, TFrameRangeCondition condition(27, -1, -1), ) // FUNCTION: SHH 0x10b69ef0
SCRIPT_SEQUENCE_TICK(seq_Saw_Counter_Up, char_script_Human) // FUNCTION: SHH 0x10b69f10
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Counter_Up)


// Counterattack with the saw after a backward dodge. The blade can hit from tick 21 to 26.
short sq_idx_Saw_Counter_Down;
SCRIPT_SEQUENCE(seq_Saw_Counter_Down, char_script_Human, "Saw_Counter_Down", sq_idx_Saw_Counter_Down) // FUNCTION: SHH 0x10b69f80

SCRIPT_SEQUENCE_INIT(seq_Saw_Counter_Down) // FUNCTION: SHH 0x10b69fd0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Saw_CounterD";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Saw_Counter_Down) // FUNCTION: SHH 0x10b6a030
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Down, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6a240
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER);) // FUNCTION: SHH 0x10b6a260


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6a4a0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Down, char_script_Human, TFrameRangeCondition condition(0, 20, -1), ) // FUNCTION: SHH 0x10b6a4d0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Down, char_script_Human, TFrameRangeCondition condition(21, 21, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b6a4f0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Down, char_script_Human, TFrameRangeCondition condition(22, 25, -1), ) // FUNCTION: SHH 0x10b6a520
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Down, char_script_Human, TFrameRangeCondition condition(26, 26, 0), c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b6a540



	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Down, char_script_Human, TFrameRangeCondition condition(27, -1, -1), ) // FUNCTION: SHH 0x10b6a590
SCRIPT_SEQUENCE_TICK(seq_Saw_Counter_Down, char_script_Human) // FUNCTION: SHH 0x10b6a5b0
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Counter_Down)


// Counterattack with the saw after a dodge to the right. The blade can hit from tick 28 to 34.
short sq_idx_Saw_Counter_Left;
SCRIPT_SEQUENCE(seq_Saw_Counter_Left, char_script_Human, "Saw_Counter_Left", sq_idx_Saw_Counter_Left) // FUNCTION: SHH 0x10b6a620

SCRIPT_SEQUENCE_INIT(seq_Saw_Counter_Left) // FUNCTION: SHH 0x10b6a670
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Saw_CounterR";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Saw_Counter_Left) // FUNCTION: SHH 0x10b6a6d0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6a8e0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER);) // FUNCTION: SHH 0x10b6a900


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6ab40


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Left, char_script_Human, TFrameRangeCondition condition(0, 27, -1), ) // FUNCTION: SHH 0x10b6ab70
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Left, char_script_Human, TFrameRangeCondition condition(28, 28, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b6ab90


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Left, char_script_Human, TFrameRangeCondition condition(29, 33, -1), ) // FUNCTION: SHH 0x10b6abc0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Left, char_script_Human, TFrameRangeCondition condition(34, 34, 0), c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b6abe0



	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Left, char_script_Human, TFrameRangeCondition condition(35, -1, -1), ) // FUNCTION: SHH 0x10b6ac30
SCRIPT_SEQUENCE_TICK(seq_Saw_Counter_Left, char_script_Human) // FUNCTION: SHH 0x10b6ac50
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Counter_Left)


// Counterattack with the saw after a dodge to the left. The blade can hit from tick 23 to 28.
short sq_idx_Saw_Counter_Right;
SCRIPT_SEQUENCE(seq_Saw_Counter_Right, char_script_Human, "Saw_Counter_Right", sq_idx_Saw_Counter_Right) // FUNCTION: SHH 0x10b6acc0

SCRIPT_SEQUENCE_INIT(seq_Saw_Counter_Right) // FUNCTION: SHH 0x10b6ad10
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Saw_CounterL";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Saw_Counter_Right) // FUNCTION: SHH 0x10b6ad70
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6af80
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER);) // FUNCTION: SHH 0x10b6afa0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6b1e0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Right, char_script_Human, TFrameRangeCondition condition(0, 22, -1), ) // FUNCTION: SHH 0x10b6b210
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Right, char_script_Human, TFrameRangeCondition condition(23, 23, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b6b230


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Right, char_script_Human, TFrameRangeCondition condition(24, 27, -1), ) // FUNCTION: SHH 0x10b6b260
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Right, char_script_Human, TFrameRangeCondition condition(28, 28, 0), c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b6b280



	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Right, char_script_Human, TFrameRangeCondition condition(29, -1, -1), ) // FUNCTION: SHH 0x10b6b2d0
SCRIPT_SEQUENCE_TICK(seq_Saw_Counter_Right, char_script_Human) // FUNCTION: SHH 0x10b6b2f0
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Counter_Right)













// Ducks under an attack with the saw without moving away. It also counts as a block for the first 16 ticks.
// From tick 15 on it can lead into the upward counterattack; outside the combat stance it ends at tick 40.
short sq_idx_Saw_Dodge_Duck;
SCRIPT_SEQUENCE(seq_Saw_Dodge_Duck, char_script_Human, "Saw_Dodge_Duck", sq_idx_Saw_Dodge_Duck) // FUNCTION: SHH 0x10b6b360

SCRIPT_SEQUENCE_INIT(seq_Saw_Dodge_Duck) // FUNCTION: SHH 0x10b6b3b0
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_saw_duck";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Saw_Dodge_Duck) // FUNCTION: SHH 0x10b6b410
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Duck, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6b5e0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b6b600



	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b6b640


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6b660


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b6b690
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b6b6b0

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(17, 39, -1), ) // FUNCTION: SHH 0x10b6b6e0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(40, -1, -1), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.BlendFromCommittedState(-1, 20); }) // FUNCTION: SHH 0x10b6b700


SCRIPT_SEQUENCE_TICK(seq_Saw_Dodge_Duck, char_script_Human) // FUNCTION: SHH 0x10b6b7a0
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	if (c.stalkTarget != 0 && c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 8)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 1000.0f, 0, 0.0f);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Dodge_Duck)


// Saw dodge whose direction is chosen on entry, from the stick and the directions that avoid the attack. Back,
// left and right switch to their own sequences at once; only the forward dodge plays here.
short sq_idx_Saw_Dodge_Omni;
SCRIPT_SEQUENCE(seq_Saw_Dodge_Omni, char_script_Human, "Saw_Dodge_Omni", sq_idx_Saw_Dodge_Omni) // FUNCTION: SHH 0x10b6b890

SCRIPT_SEQUENCE_INIT(seq_Saw_Dodge_Omni) // FUNCTION: SHH 0x10b6b8e0
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_saw_dodgef";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Saw_Dodge_Omni) // FUNCTION: SHH 0x10b6b940
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Omni, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6ba60
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.rDodgeNavAngle = 0.0f; const int iDodgeDir = c.Melee_SelectDodgeDirection(); c.bDirTransFromOmniDodge = (iDodgeDir != 1); if (c.bDirTransFromOmniDodge) { if (iDodgeDir == 2) { c.Blend(sq_idx_Saw_Dodge_Back, 0, 10, false); } else if (iDodgeDir == 3) { c.Blend(sq_idx_Saw_Dodge_Left, 0, 10, false); } else { c.Blend(sq_idx_Saw_Dodge_Right, 0, 10, false); } }) // FUNCTION: SHH 0x10b6ba80
















	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b6bb30


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6bb70


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0));) // FUNCTION: SHH 0x10b6bba0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(10, -1, -1), ) // FUNCTION: SHH 0x10b6bc20
SCRIPT_SEQUENCE_TICK(seq_Saw_Dodge_Omni, char_script_Human) // FUNCTION: SHH 0x10b6bc40
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Dodge_Omni)


// Dodges to the left with the saw, pushed twice as hard in combat, and counts as a block for the first 16
// ticks. Can lead into the right counterattack.
short sq_idx_Saw_Dodge_Left;
SCRIPT_SEQUENCE(seq_Saw_Dodge_Left, char_script_Human, "Saw_Dodge_Left", sq_idx_Saw_Dodge_Left) // FUNCTION: SHH 0x10b6bc90

SCRIPT_SEQUENCE_INIT(seq_Saw_Dodge_Left) // FUNCTION: SHH 0x10b6bce0
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_saw_dodgel";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Saw_Dodge_Left) // FUNCTION: SHH 0x10b6bd40
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6bec0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Left", 0); c.rDodgeNavAngle = -90.0f; if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b6bee0






	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b6bf40


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6bf80


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Left, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(-((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0)), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0 && 1) ? 1.0f : 0.0f) + 0.0));) // FUNCTION: SHH 0x10b6bfb0

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Left, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b6c090


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Left, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10b6c0c0
SCRIPT_SEQUENCE_TICK(seq_Saw_Dodge_Left, char_script_Human) // FUNCTION: SHH 0x10b6c0e0
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Dodge_Left)


// Dodges to the right with the saw, in the same way as to the left. Can lead into the left counterattack.
short sq_idx_Saw_Dodge_Right;
SCRIPT_SEQUENCE(seq_Saw_Dodge_Right, char_script_Human, "Saw_Dodge_Right", sq_idx_Saw_Dodge_Right) // FUNCTION: SHH 0x10b6c130

SCRIPT_SEQUENCE_INIT(seq_Saw_Dodge_Right) // FUNCTION: SHH 0x10b6c180
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_saw_DodgeR";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Saw_Dodge_Right) // FUNCTION: SHH 0x10b6c1e0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6c360
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Right", 0); c.rDodgeNavAngle = 90.0f; if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b6c380






	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b6c3e0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6c420


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Right, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0 && 1) ? 1.0f : 0.0f) + 0.0));) // FUNCTION: SHH 0x10b6c450

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Right, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b6c520

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Right, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10b6c550
SCRIPT_SEQUENCE_TICK(seq_Saw_Dodge_Right, char_script_Human) // FUNCTION: SHH 0x10b6c570
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Dodge_Right)


// Dodges forward with the saw. The push lasts only 10 ticks, not 16 as in the other directions. Can lead into
// the upward counterattack.
short sq_idx_Saw_Dodge_Forward;
SCRIPT_SEQUENCE(seq_Saw_Dodge_Forward, char_script_Human, "Saw_Dodge_Forward", sq_idx_Saw_Dodge_Forward) // FUNCTION: SHH 0x10b6c5c0

SCRIPT_SEQUENCE_INIT(seq_Saw_Dodge_Forward) // FUNCTION: SHH 0x10b6c610
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Saw_DodgeF";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Saw_Dodge_Forward) // FUNCTION: SHH 0x10b6c670
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Forward, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6c840
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Forward", 0); c.rDodgeNavAngle = 0.0f; if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b6c860







	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b6c8c0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6c900


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0));) // FUNCTION: SHH 0x10b6c930

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(10, 15, -1), ) // FUNCTION: SHH 0x10b6c9b0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b6c9d0

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10b6ca00
SCRIPT_SEQUENCE_TICK(seq_Saw_Dodge_Forward, char_script_Human) // FUNCTION: SHH 0x10b6ca20
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Dodge_Forward)

// Backward dodge with the saw in hand. Slides back and counts as a block for the first 16 ticks, can lead into
// the downward counterattack from tick 15 to 45, then returns to the normal state.
short sq_idx_Saw_Dodge_Back;
SCRIPT_SEQUENCE(seq_Saw_Dodge_Back, char_script_Human, "Saw_Dodge_Back", sq_idx_Saw_Dodge_Back) // FUNCTION: SHH 0x10b6ca70

SCRIPT_SEQUENCE_INIT(seq_Saw_Dodge_Back) // FUNCTION: SHH 0x10b6cac0
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_saw_DodgeB";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Saw_Dodge_Back) // FUNCTION: SHH 0x10b6cb20
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Back, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6cca0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Back", 0); c.rDodgeNavAngle = 180.0f; if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b6ccc0






	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b6cd20


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6cd60


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Back, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, -((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0)));) // FUNCTION: SHH 0x10b6cd90

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Back, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b6ce20

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Back, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10b6ce50
SCRIPT_SEQUENCE_TICK(seq_Saw_Dodge_Back, char_script_Human) // FUNCTION: SHH 0x10b6ce70
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Dodge_Back)
