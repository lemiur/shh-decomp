// SHV_Human_SeqNavigation.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"
#include "StdDynArray.hpp"
// Declared ahead of its definition in retail: its .bss order shows it (the Xbox 360 build agrees). The form is inferred.
namespace seq_TurnL_Tread_namespace { struct seq_TurnL_Tread; }








// Default standing idle with empty hands, in a loop. Weapons replace this and the other default movements with
// their own versions.
short sq_idx_Idle;
SCRIPT_SEQUENCE(seq_Idle, char_script_Human, "Idle", sq_idx_Idle) // FUNCTION: SHH 0x10b40430

SCRIPT_SEQUENCE_INIT(seq_Idle) // FUNCTION: SHH 0x10b40480
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "alx_unarmed_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Idle) // FUNCTION: SHH 0x10b404b0
	SCRIPT_SEQUENCE_EVENT(seq_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b40530
	SCRIPT_SEQUENCE_EVENT(seq_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b40550
SCRIPT_SEQUENCE_TICK(seq_Idle, char_script_Human) // FUNCTION: SHH 0x10b40570

SCRIPT_SEQUENCE_INSTANCE(seq_Idle)


// One look around while standing, at a random speed of 0.5 to 0.8, then back to the idle. Uses the clip of the
// knife.
short sq_idx_Idle_Look;
SCRIPT_SEQUENCE(seq_Idle_Look, char_script_Human, "Idle_Look", sq_idx_Idle_Look) // FUNCTION: SHH 0x10b405a0

SCRIPT_SEQUENCE_INIT(seq_Idle_Look) // FUNCTION: SHH 0x10b405f0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ALX_Knife_Look";

SCRIPT_SEQUENCE_EVENTS(seq_Idle_Look) // FUNCTION: SHH 0x10b40620
	SCRIPT_SEQUENCE_EVENT(seq_Idle_Look, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdle_ForceLook = true; c.Anim_SetSpeed((float)c.giRandom(0, 3) * 0.1f + 0.5f, 0);) SCRIPT_SEQUENCE_EVENT(seq_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdle_ForceLook = false;) SCRIPT_SEQUENCE_EVENT(seq_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b40700 // FUNCTION: SHH 0x10b40720 // FUNCTION: SHH 0x10b40780 // FUNCTION: SHH 0x10b407a0
	SCRIPT_SEQUENCE_EVENT(seq_Idle_Look, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b407d0
SCRIPT_SEQUENCE_TICK(seq_Idle_Look, char_script_Human) // FUNCTION: SHH 0x10b407f0

SCRIPT_SEQUENCE_INSTANCE(seq_Idle_Look)


// Goes from the idle into the combat stance while turning towards the target, then leads into the stalk
// movement.
short sq_idx_Idle_ToStalk;
SCRIPT_SEQUENCE(seq_Idle_ToStalk, char_script_Human, "Idle_ToStalk", sq_idx_Idle_ToStalk) // FUNCTION: SHH 0x10b40820

SCRIPT_SEQUENCE_INIT(seq_Idle_ToStalk) // FUNCTION: SHH 0x10b40870
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Knife_IdleToStalk";

SCRIPT_SEQUENCE_EVENTS(seq_Idle_ToStalk) // FUNCTION: SHH 0x10b408a0
	SCRIPT_SEQUENCE_EVENT(seq_Idle_ToStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Stalk, 0, 10, false); c.Nav_UpdateOmniBlend();) // FUNCTION: SHH 0x10b40980 // FUNCTION: SHH 0x10b409a0 // FUNCTION: SHH 0x10b409c0 // FUNCTION: SHH 0x10b409e0
	SCRIPT_SEQUENCE_EVENT(seq_Idle_ToStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), if (c.stalkTarget != 0 && c.GetTurnSpeed() > 0.0f) { c.Rotate_FaceTarget(c.stalkTarget, c.GetTurnSpeed(), 0, 0.0f); }) // FUNCTION: SHH 0x10b40a20
SCRIPT_SEQUENCE_TICK(seq_Idle_ToStalk, char_script_Human) // FUNCTION: SHH 0x10b40a80

SCRIPT_SEQUENCE_INSTANCE(seq_Idle_ToStalk)


// Relaxes from the combat stance and leads back to the idle.
short sq_idx_Idle_FromStalk;
SCRIPT_SEQUENCE(seq_Idle_FromStalk, char_script_Human, "Idle_FromStalk", sq_idx_Idle_FromStalk) // FUNCTION: SHH 0x10b40ab0

SCRIPT_SEQUENCE_INIT(seq_Idle_FromStalk) // FUNCTION: SHH 0x10b40b00
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Knife_StalkToIdle";

SCRIPT_SEQUENCE_EVENTS(seq_Idle_FromStalk) // FUNCTION: SHH 0x10b40b30
	SCRIPT_SEQUENCE_EVENT(seq_Idle_FromStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b40c10 // FUNCTION: SHH 0x10b40c30 // FUNCTION: SHH 0x10b40c50 // FUNCTION: SHH 0x10b40c70
	SCRIPT_SEQUENCE_EVENT(seq_Idle_FromStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b40ca0
SCRIPT_SEQUENCE_TICK(seq_Idle_FromStalk, char_script_Human) // FUNCTION: SHH 0x10b40cc0

SCRIPT_SEQUENCE_INSTANCE(seq_Idle_FromStalk)


// Default walking and running in the forward half of the movement directions. Blends between ten clips: four
// directions and an idle, each for walking and running. Also plays the player's breathing sound when running.
short sq_idx_Omni_NavigationF;
SCRIPT_SEQUENCE(seq_Omni_NavigationF, char_script_Human, "Omni_NavigationF", sq_idx_Omni_NavigationF) // FUNCTION: SHH 0x10b40cf0

SCRIPT_SEQUENCE_INIT(seq_Omni_NavigationF) // FUNCTION: SHH 0x10b40d40
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "alx_unarmed_walkf, alx_unarmed_walkfr, alx_unarmed_walkb, alx_unarmed_walkfl, alx_unarmed_idle, \t\t\t\t\t\t\t\t\talx_unarmed_runf, alx_unarmed_runfr, alx_unarmed_runb, alx_unarmed_runfl, alx_unarmed_idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Omni_NavigationF) // FUNCTION: SHH 0x10b40d90
	SCRIPT_SEQUENCE_EVENT(seq_Omni_NavigationF, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b40e10
	SCRIPT_SEQUENCE_EVENT(seq_Omni_NavigationF, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b40e30
SCRIPT_SEQUENCE_TICK(seq_Omni_NavigationF, char_script_Human) // FUNCTION: SHH 0x10b40e50
	c.PlayBreathingSounds();
SCRIPT_SEQUENCE_INSTANCE(seq_Omni_NavigationF)


// Default walking and running in the backward half of the movement directions, blended like Omni_NavigationF.
short sq_idx_Omni_NavigationB;
SCRIPT_SEQUENCE(seq_Omni_NavigationB, char_script_Human, "Omni_NavigationB", sq_idx_Omni_NavigationB) // FUNCTION: SHH 0x10b40e80

SCRIPT_SEQUENCE_INIT(seq_Omni_NavigationB) // FUNCTION: SHH 0x10b40ed0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "alx_unarmed_walkf, alx_unarmed_walkbr, alx_unarmed_walkb, alx_unarmed_walkbl, alx_unarmed_idle, \t\t\t\t\t\t\t\t\talx_unarmed_runf, alx_unarmed_runbr, alx_unarmed_runb, alx_unarmed_runbl, alx_unarmed_idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Omni_NavigationB) // FUNCTION: SHH 0x10b40f20
	SCRIPT_SEQUENCE_EVENT(seq_Omni_NavigationB, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b40fa0
	SCRIPT_SEQUENCE_EVENT(seq_Omni_NavigationB, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b40fc0
SCRIPT_SEQUENCE_TICK(seq_Omni_NavigationB, char_script_Human) // FUNCTION: SHH 0x10b40fe0

SCRIPT_SEQUENCE_INSTANCE(seq_Omni_NavigationB)



// Turns left on the spot with empty hands, in a loop. The animation's own movement is off meanwhile.
short sq_idx_TurnL;
SCRIPT_SEQUENCE(seq_TurnL, char_script_Human, "TurnL", sq_idx_TurnL) // FUNCTION: SHH 0x10b41010

SCRIPT_SEQUENCE_INIT(seq_TurnL) // FUNCTION: SHH 0x10b41060
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "alx_unarmed_turnl";

SCRIPT_SEQUENCE_EVENTS(seq_TurnL) // FUNCTION: SHH 0x10b410a0
	SCRIPT_SEQUENCE_EVENT(seq_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b41160
	SCRIPT_SEQUENCE_EVENT(seq_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b41180


	SCRIPT_SEQUENCE_EVENT(seq_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b411b0


	SCRIPT_SEQUENCE_EVENT(seq_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b411e0
SCRIPT_SEQUENCE_TICK(seq_TurnL, char_script_Human) // FUNCTION: SHH 0x10b41200

SCRIPT_SEQUENCE_INSTANCE(seq_TurnL)


// Turns right on the spot with empty hands, in a loop. The animation's own movement is off meanwhile.
short sq_idx_TurnR;
SCRIPT_SEQUENCE(seq_TurnR, char_script_Human, "TurnR", sq_idx_TurnR) // FUNCTION: SHH 0x10b41230

SCRIPT_SEQUENCE_INIT(seq_TurnR) // FUNCTION: SHH 0x10b41280
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "alx_unarmed_turnr";

SCRIPT_SEQUENCE_EVENTS(seq_TurnR) // FUNCTION: SHH 0x10b412c0
	SCRIPT_SEQUENCE_EVENT(seq_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b41380
	SCRIPT_SEQUENCE_EVENT(seq_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b413a0


	SCRIPT_SEQUENCE_EVENT(seq_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b413d0


	SCRIPT_SEQUENCE_EVENT(seq_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b41400
SCRIPT_SEQUENCE_TICK(seq_TurnR, char_script_Human) // FUNCTION: SHH 0x10b41420

SCRIPT_SEQUENCE_INSTANCE(seq_TurnR)





// Idle of an injured character, in a loop. The hurt sequences replace the normal ones below 25% health or
// inside certain level areas, but not during a conversation.
short sq_idx_Hurt_Idle;
SCRIPT_SEQUENCE(seq_Hurt_Idle, char_script_Human, "Hurt_Idle", sq_idx_Hurt_Idle) // FUNCTION: SHH 0x10b41450

SCRIPT_SEQUENCE_INIT(seq_Hurt_Idle) // FUNCTION: SHH 0x10b414a0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ALX_DAM_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Hurt_Idle) // FUNCTION: SHH 0x10b414d0
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b41550
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b41570
SCRIPT_SEQUENCE_TICK(seq_Hurt_Idle, char_script_Human) // FUNCTION: SHH 0x10b41590

SCRIPT_SEQUENCE_INSTANCE(seq_Hurt_Idle)


// Look around for an injured character. Never played: when hurt, the idle code picks the hurt idle instead.
short sq_idx_Hurt_Idle_Look;
SCRIPT_SEQUENCE(seq_Hurt_Idle_Look, char_script_Human, "Hurt_Idle_Look", sq_idx_Hurt_Idle_Look) // FUNCTION: SHH 0x10b415c0

SCRIPT_SEQUENCE_INIT(seq_Hurt_Idle_Look) // FUNCTION: SHH 0x10b41610
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Knife_Look";

SCRIPT_SEQUENCE_EVENTS(seq_Hurt_Idle_Look) // FUNCTION: SHH 0x10b41640
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_Look, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdle_ForceLook = true; c.Anim_SetSpeed((float)c.giRandom(0, 3) * 0.1f + 0.5f, 0);) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdle_ForceLook = false;) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b41720 // FUNCTION: SHH 0x10b41740 // FUNCTION: SHH 0x10b417a0 // FUNCTION: SHH 0x10b417c0
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_Look, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b417f0
SCRIPT_SEQUENCE_TICK(seq_Hurt_Idle_Look, char_script_Human) // FUNCTION: SHH 0x10b41810

SCRIPT_SEQUENCE_INSTANCE(seq_Hurt_Idle_Look)



// Goes from the hurt idle into the combat stance. Same clip and behavior as the uninjured version.
short sq_idx_Hurt_Idle_ToStalk;
SCRIPT_SEQUENCE(seq_Hurt_Idle_ToStalk, char_script_Human, "Hurt_Idle_ToStalk", sq_idx_Hurt_Idle_ToStalk) // FUNCTION: SHH 0x10b41840

SCRIPT_SEQUENCE_INIT(seq_Hurt_Idle_ToStalk) // FUNCTION: SHH 0x10b41890
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_IdleToStalk";

SCRIPT_SEQUENCE_EVENTS(seq_Hurt_Idle_ToStalk) // FUNCTION: SHH 0x10b418c0
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_ToStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Stalk, 0, 10, false); c.Nav_UpdateOmniBlend();) // FUNCTION: SHH 0x10b419a0 // FUNCTION: SHH 0x10b419c0 // FUNCTION: SHH 0x10b419e0 // FUNCTION: SHH 0x10b41a00
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_ToStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), if (c.stalkTarget != 0 && c.GetTurnSpeed() > 0.0f) { c.Rotate_FaceTarget(c.stalkTarget, c.GetTurnSpeed(), 0, 0.0f); }) // FUNCTION: SHH 0x10b41a40
SCRIPT_SEQUENCE_TICK(seq_Hurt_Idle_ToStalk, char_script_Human) // FUNCTION: SHH 0x10b41aa0

SCRIPT_SEQUENCE_INSTANCE(seq_Hurt_Idle_ToStalk)


// Leaves the combat stance when injured. Same clip as the uninjured version.
short sq_idx_Hurt_Idle_FromStalk;
SCRIPT_SEQUENCE(seq_Hurt_Idle_FromStalk, char_script_Human, "Hurt_Idle_FromStalk", sq_idx_Hurt_Idle_FromStalk) // FUNCTION: SHH 0x10b41ad0

SCRIPT_SEQUENCE_INIT(seq_Hurt_Idle_FromStalk) // FUNCTION: SHH 0x10b41b20
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_StalkToIdle";

SCRIPT_SEQUENCE_EVENTS(seq_Hurt_Idle_FromStalk) // FUNCTION: SHH 0x10b41b50
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_FromStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b41c30 // FUNCTION: SHH 0x10b41c50 // FUNCTION: SHH 0x10b41c70 // FUNCTION: SHH 0x10b41c90
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_FromStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b41cc0
SCRIPT_SEQUENCE_TICK(seq_Hurt_Idle_FromStalk, char_script_Human) // FUNCTION: SHH 0x10b41ce0

SCRIPT_SEQUENCE_INSTANCE(seq_Hurt_Idle_FromStalk)


// Walking and running of an injured character in the forward half of the directions. The clip for running
// backward is the walking one.
short sq_idx_Hurt_Omni_NavigationF;
SCRIPT_SEQUENCE(seq_Hurt_Omni_NavigationF, char_script_Human, "Hurt_Omni_NavigationF", sq_idx_Hurt_Omni_NavigationF) // FUNCTION: SHH 0x10b41d10

SCRIPT_SEQUENCE_INIT(seq_Hurt_Omni_NavigationF) // FUNCTION: SHH 0x10b41d60
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_DAM_WalkF, ALX_DAM_WalkFR, ALX_DAM_WalkB, ALX_DAM_WalkFL, ALX_DAM_Idle, \t\t\t\t\t\t\t\t\tALX_DAM_RunF, ALX_DAM_RunFR, ALX_DAM_WalkB, ALX_DAM_RunFL, ALX_DAM_Idle";
	m_style = 12;





SCRIPT_SEQUENCE_EVENTS(seq_Hurt_Omni_NavigationF) // FUNCTION: SHH 0x10b41db0
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Omni_NavigationF, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b41e30
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Omni_NavigationF, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b41e50
SCRIPT_SEQUENCE_TICK(seq_Hurt_Omni_NavigationF, char_script_Human) // FUNCTION: SHH 0x10b41e70

SCRIPT_SEQUENCE_INSTANCE(seq_Hurt_Omni_NavigationF)

// Movement of an injured character in the backward half of the directions. All backward clips are walks, also
// at running speed.
short sq_idx_Hurt_Omni_NavigationB;
SCRIPT_SEQUENCE(seq_Hurt_Omni_NavigationB, char_script_Human, "Hurt_Omni_NavigationB", sq_idx_Hurt_Omni_NavigationB) // FUNCTION: SHH 0x10b41ea0

SCRIPT_SEQUENCE_INIT(seq_Hurt_Omni_NavigationB) // FUNCTION: SHH 0x10b41ef0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_DAM_WalkF, ALX_DAM_WalkBR, ALX_DAM_WalkB, ALX_DAM_WalkBL, ALX_DAM_Idle, \t\t\t\t\t\t\t\t\tALX_DAM_RunF, ALX_DAM_WalkBR, ALX_DAM_WalkB, ALX_DAM_WalkBL, ALX_DAM_Idle";
	m_style = 12;





SCRIPT_SEQUENCE_EVENTS(seq_Hurt_Omni_NavigationB) // FUNCTION: SHH 0x10b41f40
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Omni_NavigationB, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b41fc0
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Omni_NavigationB, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b41fe0
SCRIPT_SEQUENCE_TICK(seq_Hurt_Omni_NavigationB, char_script_Human) // FUNCTION: SHH 0x10b42000

SCRIPT_SEQUENCE_INSTANCE(seq_Hurt_Omni_NavigationB)



// Turns left on the spot when injured, in a loop. The animation's own movement is off meanwhile.
short sq_idx_Hurt_TurnL;
SCRIPT_SEQUENCE(seq_Hurt_TurnL, char_script_Human, "Hurt_TurnL", sq_idx_Hurt_TurnL) // FUNCTION: SHH 0x10b42030

SCRIPT_SEQUENCE_INIT(seq_Hurt_TurnL) // FUNCTION: SHH 0x10b42080
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_DAM_TurnL_InPlace";

SCRIPT_SEQUENCE_EVENTS(seq_Hurt_TurnL) // FUNCTION: SHH 0x10b420c0
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b42180
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b421a0


	SCRIPT_SEQUENCE_EVENT(seq_Hurt_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b421d0


	SCRIPT_SEQUENCE_EVENT(seq_Hurt_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b42200
SCRIPT_SEQUENCE_TICK(seq_Hurt_TurnL, char_script_Human) // FUNCTION: SHH 0x10b42220

SCRIPT_SEQUENCE_INSTANCE(seq_Hurt_TurnL)


// Turns right on the spot when injured, in a loop. The animation's own movement is off meanwhile.
short sq_idx_Hurt_TurnR;
SCRIPT_SEQUENCE(seq_Hurt_TurnR, char_script_Human, "Hurt_TurnR", sq_idx_Hurt_TurnR) // FUNCTION: SHH 0x10b42250

SCRIPT_SEQUENCE_INIT(seq_Hurt_TurnR) // FUNCTION: SHH 0x10b422a0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_DAM_TurnR_InPlace";

SCRIPT_SEQUENCE_EVENTS(seq_Hurt_TurnR) // FUNCTION: SHH 0x10b422e0
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b423a0
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b423c0


	SCRIPT_SEQUENCE_EVENT(seq_Hurt_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b423f0


	SCRIPT_SEQUENCE_EVENT(seq_Hurt_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b42420
SCRIPT_SEQUENCE_TICK(seq_Hurt_TurnR, char_script_Human) // FUNCTION: SHH 0x10b42440

SCRIPT_SEQUENCE_INSTANCE(seq_Hurt_TurnR)





// Default movement in the combat stance. It borrows the knife clips and blends between four directions and one
// clip for standing still.
short sq_idx_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Omni_Stalk, char_script_Human, "Omni_Stalk", sq_idx_Omni_Stalk) // FUNCTION: SHH 0x10b42470

SCRIPT_SEQUENCE_INIT(seq_Omni_Stalk) // FUNCTION: SHH 0x10b424c0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);

	m_animName = "ALX_Knife_StalkF, ALX_Knife_StalkR, ALX_Knife_StalkB, ALX_Knife_StalkL, ALX_Knife_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Omni_Stalk) // FUNCTION: SHH 0x10b42500
	SCRIPT_SEQUENCE_EVENT(seq_Omni_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b42580
	SCRIPT_SEQUENCE_EVENT(seq_Omni_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b425a0
SCRIPT_SEQUENCE_TICK(seq_Omni_Stalk, char_script_Human) // FUNCTION: SHH 0x10b425c0

SCRIPT_SEQUENCE_INSTANCE(seq_Omni_Stalk)


// Default left turn on the spot in the combat stance, with the knife clip.
short sq_idx_TurnL_Stalk;
SCRIPT_SEQUENCE(seq_TurnL_Stalk, char_script_Human, "TurnL_Stalk", sq_idx_TurnL_Stalk) // FUNCTION: SHH 0x10b425f0

SCRIPT_SEQUENCE_INIT(seq_TurnL_Stalk) // FUNCTION: SHH 0x10b42640
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_Stalk_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_TurnL_Stalk) // FUNCTION: SHH 0x10b42680
	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b42740
	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b42760


	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b42790


	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b427c0
SCRIPT_SEQUENCE_TICK(seq_TurnL_Stalk, char_script_Human) // FUNCTION: SHH 0x10b427e0

SCRIPT_SEQUENCE_INSTANCE(seq_TurnL_Stalk)


// Default right turn on the spot in the combat stance, with the knife clip.
short sq_idx_TurnR_Stalk;
SCRIPT_SEQUENCE(seq_TurnR_Stalk, char_script_Human, "TurnR_Stalk", sq_idx_TurnR_Stalk) // FUNCTION: SHH 0x10b42810

SCRIPT_SEQUENCE_INIT(seq_TurnR_Stalk) // FUNCTION: SHH 0x10b42860
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_Stalk_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_TurnR_Stalk) // FUNCTION: SHH 0x10b428a0
	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b42960
	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b42980


	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b429b0


	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b429e0
SCRIPT_SEQUENCE_TICK(seq_TurnR_Stalk, char_script_Human) // FUNCTION: SHH 0x10b42a00

SCRIPT_SEQUENCE_INSTANCE(seq_TurnR_Stalk)






// Wades through water. Uses the same slow clips as the movement in the combat stance.
short sq_idx_Omni_Wade;
SCRIPT_SEQUENCE(seq_Omni_Wade, char_script_Human, "Omni_Wade", sq_idx_Omni_Wade) // FUNCTION: SHH 0x10b42a30

SCRIPT_SEQUENCE_INIT(seq_Omni_Wade) // FUNCTION: SHH 0x10b42a80
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Knife_StalkF, ALX_Knife_StalkR, ALX_Knife_StalkB, ALX_Knife_StalkL, ALX_Knife_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Omni_Wade) // FUNCTION: SHH 0x10b42ab0
	SCRIPT_SEQUENCE_EVENT(seq_Omni_Wade, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b42b30
	SCRIPT_SEQUENCE_EVENT(seq_Omni_Wade, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b42b50
SCRIPT_SEQUENCE_TICK(seq_Omni_Wade, char_script_Human) // FUNCTION: SHH 0x10b42b70

SCRIPT_SEQUENCE_INSTANCE(seq_Omni_Wade)


// Turns left on the spot in water, with the clip of the combat stance.
short sq_idx_TurnL_Wade;
SCRIPT_SEQUENCE(seq_TurnL_Wade, char_script_Human, "TurnL_Wade", sq_idx_TurnL_Wade) // FUNCTION: SHH 0x10b42ba0

SCRIPT_SEQUENCE_INIT(seq_TurnL_Wade) // FUNCTION: SHH 0x10b42bf0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Knife_Stalk_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_TurnL_Wade) // FUNCTION: SHH 0x10b42c20
	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Wade, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b42ce0
	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Wade, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b42d00


	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Wade, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b42d30


	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Wade, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b42d60
SCRIPT_SEQUENCE_TICK(seq_TurnL_Wade, char_script_Human) // FUNCTION: SHH 0x10b42d80

SCRIPT_SEQUENCE_INSTANCE(seq_TurnL_Wade)


// Turns right on the spot in water, with the clip of the combat stance.
short sq_idx_TurnR_Wade;
SCRIPT_SEQUENCE(seq_TurnR_Wade, char_script_Human, "TurnR_Wade", sq_idx_TurnR_Wade) // FUNCTION: SHH 0x10b42db0

SCRIPT_SEQUENCE_INIT(seq_TurnR_Wade) // FUNCTION: SHH 0x10b42e00
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Knife_Stalk_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_TurnR_Wade) // FUNCTION: SHH 0x10b42e30
	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Wade, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b42ef0
	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Wade, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b42f10


	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Wade, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b42f40


	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Wade, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b42f70
SCRIPT_SEQUENCE_TICK(seq_TurnR_Wade, char_script_Human) // FUNCTION: SHH 0x10b42f90

SCRIPT_SEQUENCE_INSTANCE(seq_TurnR_Wade)






// Meant for treading water, with the clips of the combat stance. No state of the character ever starts it.
short sq_idx_Omni_Tread;
SCRIPT_SEQUENCE(seq_Omni_Tread, char_script_Human, "Omni_Tread", sq_idx_Omni_Tread) // FUNCTION: SHH 0x10b42fc0

SCRIPT_SEQUENCE_INIT(seq_Omni_Tread) // FUNCTION: SHH 0x10b43010
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Knife_StalkF, ALX_Knife_StalkR, ALX_Knife_StalkB, ALX_Knife_StalkL, ALX_Knife_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Omni_Tread) // FUNCTION: SHH 0x10b43040
	SCRIPT_SEQUENCE_EVENT(seq_Omni_Tread, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b430c0
	SCRIPT_SEQUENCE_EVENT(seq_Omni_Tread, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b430e0
SCRIPT_SEQUENCE_TICK(seq_Omni_Tread, char_script_Human) // FUNCTION: SHH 0x10b43100

SCRIPT_SEQUENCE_INSTANCE(seq_Omni_Tread)


// Left turn for treading water. Not used by any state, like the movement above.
short sq_idx_TurnL_Tread;
SCRIPT_SEQUENCE(seq_TurnL_Tread, char_script_Human, "TurnL_Tread", sq_idx_TurnL_Tread) // FUNCTION: SHH 0x10b43130

SCRIPT_SEQUENCE_INIT(seq_TurnL_Tread) // FUNCTION: SHH 0x10b43180
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Knife_Stalk_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_TurnL_Tread) // FUNCTION: SHH 0x10b431b0
	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Tread, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b43270
	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Tread, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b43290


	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Tread, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b432c0


	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Tread, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b432f0
SCRIPT_SEQUENCE_TICK(seq_TurnL_Tread, char_script_Human) // FUNCTION: SHH 0x10b43310

SCRIPT_SEQUENCE_INSTANCE(seq_TurnL_Tread)


// Right turn for treading water. Not used by any state either.
short sq_idx_TurnR_Tread;
SCRIPT_SEQUENCE(seq_TurnR_Tread, char_script_Human, "TurnR_Tread", sq_idx_TurnR_Tread) // FUNCTION: SHH 0x10b43340

SCRIPT_SEQUENCE_INIT(seq_TurnR_Tread) // FUNCTION: SHH 0x10b43390
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Knife_Stalk_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_TurnR_Tread) // FUNCTION: SHH 0x10b433c0
	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Tread, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b43480
	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Tread, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b434a0


	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Tread, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b434d0


	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Tread, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b43500
SCRIPT_SEQUENCE_TICK(seq_TurnR_Tread, char_script_Human) // FUNCTION: SHH 0x10b43520

SCRIPT_SEQUENCE_INSTANCE(seq_TurnR_Tread)








// Dodge roll whose direction is chosen on entry, from the stick and the directions that avoid the attack. Back,
// left and right switch to their own sequences at once; only the forward roll plays here. Turns on the roll
// camera, which goes off again at tick 75.
short sq_idx_DodgeRoll_Omni;
SCRIPT_SEQUENCE(seq_DodgeRoll_Omni, char_script_Human, "DodgeRoll_Omni", sq_idx_DodgeRoll_Omni) // FUNCTION: SHH 0x10b43550

SCRIPT_SEQUENCE_INIT(seq_DodgeRoll_Omni) // FUNCTION: SHH 0x10b435a0
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_dodge_rollf";
	m_speed = 1.25f;


SCRIPT_SEQUENCE_EVENTS(seq_DodgeRoll_Omni) // FUNCTION: SHH 0x10b43600
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Omni, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b43720
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bLockFlashlightAlexRel = true; c.bForceDodgeCamOff = false; c.rDodgeNavAngle = 0.0f; const int iDodgeDir = c.Melee_SelectDodgeDirection(); c.bDirTransFromOmniDodge = (iDodgeDir != 1); if (c.bDirTransFromOmniDodge) { if (iDodgeDir == 2) { c.Blend(sq_idx_DodgeRoll_Backward, 0, 10, false); } else if (iDodgeDir == 3) { c.Blend(sq_idx_DodgeRoll_Left, 0, 10, false); } else { c.Blend(sq_idx_DodgeRoll_Right, 0, 10, false); } }) // FUNCTION: SHH 0x10b43740




















	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLockFlashlightAlexRel = false; c.bForceDodgeCamOff = true; c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b43800




	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b43850


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Omni, char_script_Human, TFrameRangeCondition condition(0, 74, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b43880


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Omni, char_script_Human, TFrameRangeCondition condition(75, -1, -1), c.bForceDodgeCamOff = true;) // FUNCTION: SHH 0x10b438a0

SCRIPT_SEQUENCE_TICK(seq_DodgeRoll_Omni, char_script_Human) // FUNCTION: SHH 0x10b438c0
	c.Melee_DefenseOfferAttacks(60, 80, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(true);

SCRIPT_SEQUENCE_INSTANCE(seq_DodgeRoll_Omni)







// Rolls forward to dodge. As Alex the player can steer the roll. It makes a faint noise for the AI and raises
// dust or a splash at tick 24. Counterattacks are offered from tick 60 to 80 while the targeting button is
// held. From tick 75 on, moving or holding almost any button ends it.
short sq_idx_DodgeRoll_Forward;
SCRIPT_SEQUENCE(seq_DodgeRoll_Forward, char_script_Human, "DodgeRoll_Forward", sq_idx_DodgeRoll_Forward) // FUNCTION: SHH 0x10b43910

SCRIPT_SEQUENCE_INIT(seq_DodgeRoll_Forward) // FUNCTION: SHH 0x10b43960
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_dodge_rollf";
	m_speed = 1.25f;


SCRIPT_SEQUENCE_EVENTS(seq_DodgeRoll_Forward) // FUNCTION: SHH 0x10b439c0
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Forward, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b43b90
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bLockFlashlightAlexRel = true; c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.bForceDodgeCamOff = false; c.rDodgeNavAngle = 0.0f;) // FUNCTION: SHH 0x10b43bb0








	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLockFlashlightAlexRel = false; c.bForceDodgeCamOff = true; c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b43c10



	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b43c60


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Forward, char_script_Human, TFrameRangeCondition condition(0, 23, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b43c90

	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Forward, char_script_Human, TFrameRangeCondition condition(24, 24, 0), c.GroundEffect(TString("bind_root"), true, 3); c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b43cb0



	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Forward, char_script_Human, TFrameRangeCondition condition(25, 74, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b43cf0


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Forward, char_script_Human, TFrameRangeCondition condition(75, -1, -1), c.bForceDodgeCamOff = true;) // FUNCTION: SHH 0x10b43d10

SCRIPT_SEQUENCE_TICK(seq_DodgeRoll_Forward, char_script_Human) // FUNCTION: SHH 0x10b43d30
	c.Melee_DefenseOfferAttacks(60, 80, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(true);

SCRIPT_SEQUENCE_INSTANCE(seq_DodgeRoll_Forward)

// Rolls backward to dodge. The roll camera goes off at tick 55, and moving or holding almost any button ends
// the roll from tick 60 on. Both come earlier than in the other rolls.
short sq_idx_DodgeRoll_Backward;
SCRIPT_SEQUENCE(seq_DodgeRoll_Backward, char_script_Human, "DodgeRoll_Backward", sq_idx_DodgeRoll_Backward) // FUNCTION: SHH 0x10b43d80

SCRIPT_SEQUENCE_INIT(seq_DodgeRoll_Backward) // FUNCTION: SHH 0x10b43dd0
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "IMS_ALX_Dodge_RollB";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_DodgeRoll_Backward) // FUNCTION: SHH 0x10b43e30
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b440b0
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bLockFlashlightAlexRel = true; c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.bForceDodgeCamOff = false; c.rDodgeNavAngle = 180.0f;) // FUNCTION: SHH 0x10b440d0








	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLockFlashlightAlexRel = false; c.bForceDodgeCamOff = true; c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b44130



	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b44180


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TFrameRangeCondition condition(0, 23, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b441b0

	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TFrameRangeCondition condition(24, 24, 0), c.GroundEffect(TString("bind_root"), true, 3); c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b441d0



	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TFrameRangeCondition condition(25, 54, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b44210

	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TFrameRangeCondition condition(55, 55, 0),
		c.Nav_DodgeRollControl();
		c.bForceDodgeCamOff = true;) // FUNCTION: SHH 0x10b44230
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TFrameRangeCondition condition(56, 74, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b44260

	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TFrameRangeCondition condition(75, -1, -1), ) // FUNCTION: SHH 0x10b44280
SCRIPT_SEQUENCE_TICK(seq_DodgeRoll_Backward, char_script_Human) // FUNCTION: SHH 0x10b442a0
	c.Melee_DefenseOfferAttacks(60, 80, 4);
	c.Melee_DefenseOfferEarlyExit(60);
	c.Melee_DefenseRotateScaled(true);

SCRIPT_SEQUENCE_INSTANCE(seq_DodgeRoll_Backward)


// Rolls to the left to dodge. Raises dust or a splash at tick 48.
short sq_idx_DodgeRoll_Left;
SCRIPT_SEQUENCE(seq_DodgeRoll_Left, char_script_Human, "DodgeRoll_Left", sq_idx_DodgeRoll_Left) // FUNCTION: SHH 0x10b442f0

SCRIPT_SEQUENCE_INIT(seq_DodgeRoll_Left) // FUNCTION: SHH 0x10b44340
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_dodge_rolll";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_DodgeRoll_Left) // FUNCTION: SHH 0x10b443a0
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b44570
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bLockFlashlightAlexRel = true; c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.bForceDodgeCamOff = false; c.rDodgeNavAngle = -90.0f;) // FUNCTION: SHH 0x10b44590








	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLockFlashlightAlexRel = false; c.bForceDodgeCamOff = true; c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b445f0



	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b44640


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Left, char_script_Human, TFrameRangeCondition condition(0, 47, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b44670

	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Left, char_script_Human, TFrameRangeCondition condition(48, 48, 0), c.GroundEffect(TString("bind_root"), true, 3); c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b44690



	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Left, char_script_Human, TFrameRangeCondition condition(49, 74, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b446d0


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Left, char_script_Human, TFrameRangeCondition condition(75, -1, -1), c.bForceDodgeCamOff = true;) // FUNCTION: SHH 0x10b446f0

SCRIPT_SEQUENCE_TICK(seq_DodgeRoll_Left, char_script_Human) // FUNCTION: SHH 0x10b44710
	c.Melee_DefenseOfferAttacks(60, 80, 5);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(true);

SCRIPT_SEQUENCE_INSTANCE(seq_DodgeRoll_Left)


// Rolls to the right to dodge, played 25% faster than the roll to the left.
short sq_idx_DodgeRoll_Right;
SCRIPT_SEQUENCE(seq_DodgeRoll_Right, char_script_Human, "DodgeRoll_Right", sq_idx_DodgeRoll_Right) // FUNCTION: SHH 0x10b44760

SCRIPT_SEQUENCE_INIT(seq_DodgeRoll_Right) // FUNCTION: SHH 0x10b447b0
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_dodge_rollr";
	m_speed = 1.25f;


SCRIPT_SEQUENCE_EVENTS(seq_DodgeRoll_Right) // FUNCTION: SHH 0x10b44810
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b449e0
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bLockFlashlightAlexRel = true; c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.bForceDodgeCamOff = false; c.rDodgeNavAngle = 90.0f;) // FUNCTION: SHH 0x10b44a00








	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLockFlashlightAlexRel = false; c.bForceDodgeCamOff = true; c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b44a60



	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b44ab0


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Right, char_script_Human, TFrameRangeCondition condition(0, 47, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b44ae0

	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Right, char_script_Human, TFrameRangeCondition condition(48, 48, 0), c.GroundEffect(TString("bind_root"), true, 3); c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b44b00



	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Right, char_script_Human, TFrameRangeCondition condition(49, 74, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b44b40


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Right, char_script_Human, TFrameRangeCondition condition(75, -1, -1), c.bForceDodgeCamOff = true;) // FUNCTION: SHH 0x10b44b60

SCRIPT_SEQUENCE_TICK(seq_DodgeRoll_Right, char_script_Human) // FUNCTION: SHH 0x10b44b80
	c.Melee_DefenseOfferAttacks(60, 80, 5);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(true);

SCRIPT_SEQUENCE_INSTANCE(seq_DodgeRoll_Right)
