// SHV_Human_SeqKnife.cpp
#include "SHV_HumanCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
#include "StdDynArray.hpp"


















// Standing idle with a knife in the hand, in a loop.
short sq_idx_Knife_Idle;
SCRIPT_SEQUENCE(seq_Knife_Idle, char_script_Human, "Knife_Idle", sq_idx_Knife_Idle) // FUNCTION: SHH 0x10b34da0

SCRIPT_SEQUENCE_INIT(seq_Knife_Idle) // FUNCTION: SHH 0x10b34df0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Knife_Idle) // FUNCTION: SHH 0x10b34e20
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b34ea0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b34ec0
SCRIPT_SEQUENCE_TICK(seq_Knife_Idle, char_script_Human) // FUNCTION: SHH 0x10b34ee0

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Idle)


// One look around while standing with a knife, at a random speed of 0.5 to 0.8, then back to the knife idle.
short sq_idx_Knife_Idle_Look;
SCRIPT_SEQUENCE(seq_Knife_Idle_Look, char_script_Human, "Knife_Idle_Look", sq_idx_Knife_Idle_Look) // FUNCTION: SHH 0x10b34f10

SCRIPT_SEQUENCE_INIT(seq_Knife_Idle_Look) // FUNCTION: SHH 0x10b34f60
	m_defaultCategory.Set(_sqcat_idle);

	m_animName = "ALX_Knife_Look";

SCRIPT_SEQUENCE_EVENTS(seq_Knife_Idle_Look) // FUNCTION: SHH 0x10b34f90
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_Look, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdle_ForceLook = true; c.Anim_SetSpeed((float)c.giRandom(0, 3) * 0.1f + 0.5f, 0);) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdle_ForceLook = false;) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b35070 // FUNCTION: SHH 0x10b35090 // FUNCTION: SHH 0x10b350f0 // FUNCTION: SHH 0x10b35110
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_Look, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b35140
SCRIPT_SEQUENCE_TICK(seq_Knife_Idle_Look, char_script_Human) // FUNCTION: SHH 0x10b35160

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Idle_Look)


// Raises the knife from the idle into the combat stance, turning towards the target, and leads into the stalk
// movement.
short sq_idx_Knife_Idle_ToStalk;
SCRIPT_SEQUENCE(seq_Knife_Idle_ToStalk, char_script_Human, "Knife_Idle_ToStalk", sq_idx_Knife_Idle_ToStalk) // FUNCTION: SHH 0x10b35190

SCRIPT_SEQUENCE_INIT(seq_Knife_Idle_ToStalk) // FUNCTION: SHH 0x10b351e0
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Knife_IdleToStalk";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Knife_Idle_ToStalk) // FUNCTION: SHH 0x10b35220
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_ToStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Stalk, 0, 10, false); c.Nav_UpdateOmniBlend();) // FUNCTION: SHH 0x10b35300 // FUNCTION: SHH 0x10b35320 // FUNCTION: SHH 0x10b35340 // FUNCTION: SHH 0x10b35360
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_ToStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), if (c.stalkTarget != 0 && c.GetTurnSpeed() > 0.0f) { c.Rotate_FaceTarget(c.stalkTarget, c.GetTurnSpeed(), 0, 0.0f); }) // FUNCTION: SHH 0x10b353a0
SCRIPT_SEQUENCE_TICK(seq_Knife_Idle_ToStalk, char_script_Human) // FUNCTION: SHH 0x10b35400

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Idle_ToStalk)


// Lowers the knife from the combat stance and leads back to the knife idle.
short sq_idx_Knife_Idle_FromStalk;
SCRIPT_SEQUENCE(seq_Knife_Idle_FromStalk, char_script_Human, "Knife_Idle_FromStalk", sq_idx_Knife_Idle_FromStalk) // FUNCTION: SHH 0x10b35430

SCRIPT_SEQUENCE_INIT(seq_Knife_Idle_FromStalk) // FUNCTION: SHH 0x10b35480
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Knife_StalkToIdle";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Knife_Idle_FromStalk) // FUNCTION: SHH 0x10b354c0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_FromStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b355a0 // FUNCTION: SHH 0x10b355c0 // FUNCTION: SHH 0x10b355e0 // FUNCTION: SHH 0x10b35600
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_FromStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b35630
SCRIPT_SEQUENCE_TICK(seq_Knife_Idle_FromStalk, char_script_Human) // FUNCTION: SHH 0x10b35650

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Idle_FromStalk)

// Walking and running with a knife in the forward half of the movement directions. Blends between ten clips:
// four directions and an idle, each for walking and running. Also plays the player's breathing sound when
// running.
short sq_idx_Knife_OmniNavF;
SCRIPT_SEQUENCE(seq_Knife_OmniNavF, char_script_Human, "Knife_OmniNavF", sq_idx_Knife_OmniNavF) // FUNCTION: SHH 0x10b35680

SCRIPT_SEQUENCE_INIT(seq_Knife_OmniNavF) // FUNCTION: SHH 0x10b356d0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_Knife_WalkF, ALX_Knife_WalkFR, ALX_Knife_WalkB, ALX_Knife_WalkFL, ALX_Knife_Idle, \t\t\t\t\t\t\t\t\tALX_Knife_RunF_v2, ALX_Knife_RunFR_v2, ALX_Knife_RunB, ALX_Knife_RunFL_v2, ALX_Knife_Idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Knife_OmniNavF) // FUNCTION: SHH 0x10b35720
	SCRIPT_SEQUENCE_EVENT(seq_Knife_OmniNavF, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b357a0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_OmniNavF, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b357c0
SCRIPT_SEQUENCE_TICK(seq_Knife_OmniNavF, char_script_Human) // FUNCTION: SHH 0x10b357e0
	c.PlayBreathingSounds();

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_OmniNavF)


// Walking and running with a knife in the backward half of the movement directions, blended in the same way.
short sq_idx_Knife_OmniNavB;
SCRIPT_SEQUENCE(seq_Knife_OmniNavB, char_script_Human, "Knife_OmniNavB", sq_idx_Knife_OmniNavB) // FUNCTION: SHH 0x10b35810

SCRIPT_SEQUENCE_INIT(seq_Knife_OmniNavB) // FUNCTION: SHH 0x10b35860
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_Knife_WalkF, ALX_Knife_WalkBR, ALX_Knife_WalkB, ALX_Knife_WalkBL, ALX_Knife_Idle, \t\t\t\t\t\t\t\t\tALX_Knife_RunF_v2, ALX_Knife_RunBR, ALX_Knife_RunB, ALX_Knife_RunBL, ALX_Knife_Idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Knife_OmniNavB) // FUNCTION: SHH 0x10b358b0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_OmniNavB, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b35930
	SCRIPT_SEQUENCE_EVENT(seq_Knife_OmniNavB, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b35950
SCRIPT_SEQUENCE_TICK(seq_Knife_OmniNavB, char_script_Human) // FUNCTION: SHH 0x10b35970

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_OmniNavB)



// Turns left on the spot with the knife, in a loop. The movement stored in the animation is off meanwhile.
short sq_idx_Knife_TurnL;
SCRIPT_SEQUENCE(seq_Knife_TurnL, char_script_Human, "Knife_TurnL", sq_idx_Knife_TurnL) // FUNCTION: SHH 0x10b359a0

SCRIPT_SEQUENCE_INIT(seq_Knife_TurnL) // FUNCTION: SHH 0x10b359f0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_Knife_TurnL) // FUNCTION: SHH 0x10b35a30
	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b35af0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b35b10


	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b35b40


	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b35b70
SCRIPT_SEQUENCE_TICK(seq_Knife_TurnL, char_script_Human) // FUNCTION: SHH 0x10b35b90

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_TurnL)


// Turns right on the spot with the knife, in a loop. The movement stored in the animation is off meanwhile.
short sq_idx_Knife_TurnR;
SCRIPT_SEQUENCE(seq_Knife_TurnR, char_script_Human, "Knife_TurnR", sq_idx_Knife_TurnR) // FUNCTION: SHH 0x10b35bc0

SCRIPT_SEQUENCE_INIT(seq_Knife_TurnR) // FUNCTION: SHH 0x10b35c10
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_Knife_TurnR) // FUNCTION: SHH 0x10b35c50
	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b35d10
	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b35d30


	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b35d60


	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b35d90
SCRIPT_SEQUENCE_TICK(seq_Knife_TurnR, char_script_Human) // FUNCTION: SHH 0x10b35db0

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_TurnR)



// Moves in the combat stance with a knife. Blends between clips for four directions and one for standing still.
short sq_idx_Knife_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Knife_Omni_Stalk, char_script_Human, "Knife_Omni_Stalk", sq_idx_Knife_Omni_Stalk) // FUNCTION: SHH 0x10b35de0

SCRIPT_SEQUENCE_INIT(seq_Knife_Omni_Stalk) // FUNCTION: SHH 0x10b35e30
	m_defaultCategory.Set(_sqcat_stalk);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ALX_Knife_StalkF, ALX_Knife_StalkR, ALX_Knife_StalkB, ALX_Knife_StalkL, ALX_Knife_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Knife_Omni_Stalk) // FUNCTION: SHH 0x10b35e70
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Omni_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b35ef0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Omni_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b35f10
SCRIPT_SEQUENCE_TICK(seq_Knife_Omni_Stalk, char_script_Human) // FUNCTION: SHH 0x10b35f30

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Omni_Stalk)



// Turns left on the spot in the combat stance with a knife. The animation's own movement is off meanwhile.
short sq_idx_Knife_TurnL_Stalk;
SCRIPT_SEQUENCE(seq_Knife_TurnL_Stalk, char_script_Human, "Knife_TurnL_Stalk", sq_idx_Knife_TurnL_Stalk) // FUNCTION: SHH 0x10b35f60

SCRIPT_SEQUENCE_INIT(seq_Knife_TurnL_Stalk) // FUNCTION: SHH 0x10b35fb0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_Stalk_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_Knife_TurnL_Stalk) // FUNCTION: SHH 0x10b35ff0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnL_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b360b0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnL_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b360d0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnL_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b36100


	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnL_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b36130
SCRIPT_SEQUENCE_TICK(seq_Knife_TurnL_Stalk, char_script_Human) // FUNCTION: SHH 0x10b36150

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_TurnL_Stalk)


// Turns right on the spot in the combat stance with a knife. The animation's own movement is off meanwhile.
short sq_idx_Knife_TurnR_Stalk;
SCRIPT_SEQUENCE(seq_Knife_TurnR_Stalk, char_script_Human, "Knife_TurnR_Stalk", sq_idx_Knife_TurnR_Stalk) // FUNCTION: SHH 0x10b36180

SCRIPT_SEQUENCE_INIT(seq_Knife_TurnR_Stalk) // FUNCTION: SHH 0x10b361d0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_Stalk_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_Knife_TurnR_Stalk) // FUNCTION: SHH 0x10b36210
	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnR_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b362d0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnR_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b362f0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnR_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b36320


	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnR_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b36350
SCRIPT_SEQUENCE_TICK(seq_Knife_TurnR_Stalk, char_script_Human) // FUNCTION: SHH 0x10b36370

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_TurnR_Stalk)








// Draws the knife. The selected item appears in the hand at tick 1, or on exit if that tick was never reached.
short sq_idx_Knife_Equip;
SCRIPT_SEQUENCE(seq_Knife_Equip, char_script_Human, "Knife_Equip", sq_idx_Knife_Equip) // FUNCTION: SHH 0x10b363a0

SCRIPT_SEQUENCE_INIT(seq_Knife_Equip) // FUNCTION: SHH 0x10b363f0
	m_defaultCategory.Set(_sqcat_idle);

	m_animName = "ALX_Knife_Draw";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Knife_Equip) // FUNCTION: SHH 0x10b36430
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Equip, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Knife_Equip, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Item_EquipSelected(false);) SCRIPT_SEQUENCE_EVENT(seq_Knife_Equip, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Knife_Equip, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Item_EquipSelected(false);) // FUNCTION: SHH 0x10b36570 // FUNCTION: SHH 0x10b36590 // FUNCTION: SHH 0x10b365b0 // FUNCTION: SHH 0x10b365d0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Equip, char_script_Human, TFrameRangeCondition condition(2, 5, -1), ) // FUNCTION: SHH 0x10b365f0
SCRIPT_SEQUENCE_TICK(seq_Knife_Equip, char_script_Human) // FUNCTION: SHH 0x10b36610

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Equip)


// Puts the knife away. The item leaves the hand when the sequence ends or is interrupted.
short sq_idx_Knife_Pack;
SCRIPT_SEQUENCE(seq_Knife_Pack, char_script_Human, "Knife_Pack", sq_idx_Knife_Pack) // FUNCTION: SHH 0x10b36640

SCRIPT_SEQUENCE_INIT(seq_Knife_Pack) // FUNCTION: SHH 0x10b36690
	m_defaultCategory.Set(_sqcat_idle);

	m_animName = "ALX_Knife_Stow";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Knife_Pack) // FUNCTION: SHH 0x10b366d0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Pack, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Knife_Pack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IV.PackTweenOut = true; c.bSawMotorIsOn = false; c.Item_UnequipSelected(false);) // FUNCTION: SHH 0x10b36770 // FUNCTION: SHH 0x10b36790
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Pack, char_script_Human, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x10b367d0
SCRIPT_SEQUENCE_TICK(seq_Knife_Pack, char_script_Human) // FUNCTION: SHH 0x10b367f0

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Pack)








// Light knife slash at a target on the ground. The blade can hit from tick 14 to 18.
short sq_idx_Knife_Ground_Slash;
SCRIPT_SEQUENCE(seq_Knife_Ground_Slash, char_script_Human, "Knife_Ground_Slash", sq_idx_Knife_Ground_Slash) // FUNCTION: SHH 0x10b36820

SCRIPT_SEQUENCE_INIT(seq_Knife_Ground_Slash) // FUNCTION: SHH 0x10b36870
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Ground_Slash";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Ground_Slash) // FUNCTION: SHH 0x10b368d0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b36b80
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b36ba0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b36bd0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x10b36c00

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TFrameRangeCondition condition(9, 9, 0), ) // FUNCTION: SHH 0x10b36c20
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TFrameRangeCondition condition(10, 13, -1), ) // FUNCTION: SHH 0x10b36c40
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TFrameRangeCondition condition(14, 14, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b36c60


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TFrameRangeCondition condition(15, 17, -1), ) // FUNCTION: SHH 0x10b36c90
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TFrameRangeCondition condition(18, 18, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b36cb0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TFrameRangeCondition condition(19, -1, -1), ) // FUNCTION: SHH 0x10b36ce0
SCRIPT_SEQUENCE_TICK(seq_Knife_Ground_Slash, char_script_Human) // FUNCTION: SHH 0x10b36d00

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Ground_Slash)

// Heavy version of the ground slash, with the same clip. Holding heavy attack slows the wind-up to charge it.
// Turns towards the target from tick 15 on, unless that is a swarm.
short sq_idx_Knife_Ground_Slash_Heavy;
SCRIPT_SEQUENCE(seq_Knife_Ground_Slash_Heavy, char_script_Human, "Knife_Ground_Slash_Heavy", sq_idx_Knife_Ground_Slash_Heavy) // FUNCTION: SHH 0x10b36d30

SCRIPT_SEQUENCE_INIT(seq_Knife_Ground_Slash_Heavy) // FUNCTION: SHH 0x10b36d80
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Ground_Slash";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Ground_Slash_Heavy) // FUNCTION: SHH 0x10b36de0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash_Heavy, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b36ee0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearLabel();

		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b36f00
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearLabel();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b36f30
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash_Heavy, char_script_Human, TFrameRangeCondition condition(0, 9, 15), c.Melee_ChargeUpAttack("Charged_Knife_Ground_Heavy", 3, 10, 35, 0.075f, 1.0f, 0.1f);) // FUNCTION: SHH 0x10b36f60


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash_Heavy, char_script_Human, TFrameRangeCondition condition(10, -1, -1), c.Melee_ChargeUpAttack("Charged_Knife_Ground_Heavy", 3, 10, 35, 0.075f, 1.0f, 0.1f); const int iAnimTick = c.Anim_GetTick(0); switch (iAnimTick) { case 10: if (c.giRandom(1, 10) <= 5) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 14: c.Inventory_EnableOffensive(true, false); break; case 18: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10b36fb0









SCRIPT_SEQUENCE_TICK(seq_Knife_Ground_Slash_Heavy, char_script_Human) // FUNCTION: SHH 0x10b37060
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Ground_Slash_Heavy)



// Light slash at Asphyxia's tail, with the clip of the ground slash. The blade can hit from tick 14 to 18.
short sq_idx_Knife_Tail_Slash;
SCRIPT_SEQUENCE(seq_Knife_Tail_Slash, char_script_Human, "Knife_Tail_Slash", sq_idx_Knife_Tail_Slash) // FUNCTION: SHH 0x10b370f0

SCRIPT_SEQUENCE_INIT(seq_Knife_Tail_Slash) // FUNCTION: SHH 0x10b37140
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Ground_Slash";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Tail_Slash) // FUNCTION: SHH 0x10b371a0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b37450
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b37470


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b374a0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x10b374d0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TFrameRangeCondition condition(9, 9, 0), if (c.giRandom(1, 10) <= 5) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b374f0

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TFrameRangeCondition condition(10, 13, -1), ) // FUNCTION: SHH 0x10b37530
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TFrameRangeCondition condition(14, 14, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b37550


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TFrameRangeCondition condition(15, 17, -1), ) // FUNCTION: SHH 0x10b37580
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TFrameRangeCondition condition(18, 18, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b375a0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TFrameRangeCondition condition(19, -1, -1), ) // FUNCTION: SHH 0x10b375d0
SCRIPT_SEQUENCE_TICK(seq_Knife_Tail_Slash, char_script_Human) // FUNCTION: SHH 0x10b375f0

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Tail_Slash)


// Heavy slash at Asphyxia's tail. Can be charged by holding heavy attack, like the heavy ground slash.
short sq_idx_Knife_Tail_Slash_Heavy;
SCRIPT_SEQUENCE(seq_Knife_Tail_Slash_Heavy, char_script_Human, "Knife_Tail_Slash_Heavy", sq_idx_Knife_Tail_Slash_Heavy) // FUNCTION: SHH 0x10b37620

SCRIPT_SEQUENCE_INIT(seq_Knife_Tail_Slash_Heavy) // FUNCTION: SHH 0x10b37670
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Ground_Slash";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Tail_Slash_Heavy) // FUNCTION: SHH 0x10b376d0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash_Heavy, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b377d0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearLabel();

		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b377f0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearLabel();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b37820
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash_Heavy, char_script_Human, TFrameRangeCondition condition(0, 9, 15), c.Melee_ChargeUpAttack("Charged_Knife_Tail_Heavy", 3, 10, 35, 0.075f, 1.0f, 0.1f);) // FUNCTION: SHH 0x10b37850


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash_Heavy, char_script_Human, TFrameRangeCondition condition(10, -1, -1), c.Melee_ChargeUpAttack("Charged_Knife_Tail_Heavy", 3, 10, 35, 0.075f, 1.0f, 0.1f); const int iAnimTick = c.Anim_GetTick(0); switch (iAnimTick) { case 10: if (c.giRandom(1, 10) <= 5) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 14: c.Inventory_EnableOffensive(true, false); break; case 18: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10b378a0









SCRIPT_SEQUENCE_TICK(seq_Knife_Tail_Slash_Heavy, char_script_Human) // FUNCTION: SHH 0x10b37950
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Tail_Slash_Heavy)




// Stomps with the right foot; Alex does this to a swarm while he holds a knife. The foot can hit from tick 23
// to 26 and is 30% larger then.
short sq_idx_Knife_GroundStomp;
SCRIPT_SEQUENCE(seq_Knife_GroundStomp, char_script_Human, "Knife_GroundStomp", sq_idx_Knife_GroundStomp) // FUNCTION: SHH 0x10b379e0

SCRIPT_SEQUENCE_INIT(seq_Knife_GroundStomp) // FUNCTION: SHH 0x10b37a30
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_knife_groundstomp";


SCRIPT_SEQUENCE_EVENTS(seq_Knife_GroundStomp) // FUNCTION: SHH 0x10b37a70
	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b37d20
	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f);) // FUNCTION: SHH 0x10b37d40


	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b37d90


	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x10b37dc0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TFrameRangeCondition condition(11, 11, 0), if (c.giRandom(1, 10) <= 5) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b37de0

	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TFrameRangeCondition condition(12, 22, -1), ) // FUNCTION: SHH 0x10b37e20
	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TFrameRangeCondition condition(23, 23, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.3f, 1.3f);) // FUNCTION: SHH 0x10b37e40


	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TFrameRangeCondition condition(24, 25, -1), ) // FUNCTION: SHH 0x10b37e90
	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TFrameRangeCondition condition(26, 26, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f);) // FUNCTION: SHH 0x10b37eb0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TFrameRangeCondition condition(27, -1, -1), ) // FUNCTION: SHH 0x10b37f00
SCRIPT_SEQUENCE_TICK(seq_Knife_GroundStomp, char_script_Human) // FUNCTION: SHH 0x10b37f20

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_GroundStomp)



// First light slash of the knife combo. Slows down at ticks 23 to 27 to give time for the next input: light
// attack leads to the second slash, heavy attack to the second ender if heavy attacks are unlocked. Offers the
// target a perfect dodge around the moment of the hit.
short sq_idx_Knife_Opener;
SCRIPT_SEQUENCE(seq_Knife_Opener, char_script_Human, "Knife_Opener", sq_idx_Knife_Opener) // FUNCTION: SHH 0x10b37f50

SCRIPT_SEQUENCE_INIT(seq_Knife_Opener) // FUNCTION: SHH 0x10b37fa0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_openerAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Opener";
	m_speed = 1.1f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Opener) // FUNCTION: SHH 0x10b38010
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b38380
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_TimeFreeze"), 0);) // FUNCTION: SHH 0x10b383a0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b38410
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b38450


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(0, 6, -1), ) // FUNCTION: SHH 0x10b38480
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(7, 7, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b384a0

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(8, 13, -1), ) // FUNCTION: SHH 0x10b384e0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(14, 14, 0),

		c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f);) // FUNCTION: SHH 0x10b38500
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(15, 21, -1), ) // FUNCTION: SHH 0x10b38540
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(22, 22, 0),


		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b38560
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(23, 27, -1), c.Anim_SetSpeed(0.2f, 0); c.Melee_OfferFinishers(); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Knife_Combo2, 0, 10, false, 24); if (c.Melee_IsMoveUnlocked(2, 1)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Knife_Ender2, 0, 10, false, 24); } c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b385a0











	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(28, 28, 0), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b38650


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(29, -1, -1), ) // FUNCTION: SHH 0x10b38680
SCRIPT_SEQUENCE_TICK(seq_Knife_Opener, char_script_Human) // FUNCTION: SHH 0x10b386a0
	c.Melee_OfferPerfectDefense("Dodge_L", 14, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Opener)

// Second slash of the combo. Light attack continues with the third slash and heavy attack with the third ender,
// each only if that move is unlocked.
short sq_idx_Knife_Combo2;
SCRIPT_SEQUENCE(seq_Knife_Combo2, char_script_Human, "Knife_Combo2", sq_idx_Knife_Combo2) // FUNCTION: SHH 0x10b386e0

SCRIPT_SEQUENCE_INIT(seq_Knife_Combo2) // FUNCTION: SHH 0x10b38730
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Combo2_v3";
	m_speed = 1.1f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Combo2) // FUNCTION: SHH 0x10b38790
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b38b50
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_TimeFreeze"), 0);) // FUNCTION: SHH 0x10b38b70


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b38be0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b38c20


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x10b38c50
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(9, 9, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b38c70

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(10, 13, -1), ) // FUNCTION: SHH 0x10b38cb0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(14, 14, 0),

		c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f);) // FUNCTION: SHH 0x10b38cd0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(15, 17, -1), ) // FUNCTION: SHH 0x10b38d10
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(18, 18, 0),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b38d30
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(19, 23, -1), ) // FUNCTION: SHH 0x10b38d70
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(24, 28, -1), c.Anim_SetSpeed(0.2f, 0); c.Melee_OfferFinishers(); if (c.Melee_IsMoveUnlocked(2, 2)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Knife_Combo3, 0, 10, false, 24); } if (c.Melee_IsMoveUnlocked(2, 1)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Knife_Ender3, 0, 10, false, 24); } c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b38d90












	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(29, 29, 0), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b38e60


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(30, -1, -1), ) // FUNCTION: SHH 0x10b38e90
SCRIPT_SEQUENCE_TICK(seq_Knife_Combo2, char_script_Human) // FUNCTION: SHH 0x10b38eb0
	c.Melee_OfferPerfectDefense("Dodge_R", 14, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Combo2)


// Third and last light slash of the combo. Heavy attack leads to the fourth ender, if it is unlocked.
short sq_idx_Knife_Combo3;
SCRIPT_SEQUENCE(seq_Knife_Combo3, char_script_Human, "Knife_Combo3", sq_idx_Knife_Combo3) // FUNCTION: SHH 0x10b38ef0

SCRIPT_SEQUENCE_INIT(seq_Knife_Combo3) // FUNCTION: SHH 0x10b38f40
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Combo3_v2";
	m_speed = 1.1f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Combo3) // FUNCTION: SHH 0x10b38fa0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b39360
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_TimeFreeze"), 0);) // FUNCTION: SHH 0x10b39380


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b393f0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b39430


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x10b39460
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(6, 6, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b39480

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(7, 13, -1), ) // FUNCTION: SHH 0x10b394c0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(14, 14, 0),

		c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f);) // FUNCTION: SHH 0x10b394e0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(15, 19, -1), ) // FUNCTION: SHH 0x10b39520
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(20, 20, 0),
		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b39540
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(21, 22, -1), ) // FUNCTION: SHH 0x10b39580
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(23, 27, -1), c.Anim_SetSpeed(0.2f, 0); c.Melee_OfferFinishers(); if (c.Melee_IsMoveUnlocked(2, 1)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Knife_Ender4, 0, 10, false, 24); } c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b395a0









	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(28, 28, 0), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b39630


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(27, -1, -1), ) // FUNCTION: SHH 0x10b39660
SCRIPT_SEQUENCE_TICK(seq_Knife_Combo3, char_script_Human) // FUNCTION: SHH 0x10b39680
	c.Melee_OfferPerfectDefense("Dodge_L", 14, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Combo3)

// Heavy knife attack from a standing start, without a combo before it. Holding the button slows the wind-up to
// charge the blow; letting go speeds it up again.
short sq_idx_Knife_Ender1;
SCRIPT_SEQUENCE(seq_Knife_Ender1, char_script_Human, "Knife_Ender1", sq_idx_Knife_Ender1) // FUNCTION: SHH 0x10b396c0

SCRIPT_SEQUENCE_INIT(seq_Knife_Ender1) // FUNCTION: SHH 0x10b39710
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_openerAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Ender";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Ender1) // FUNCTION: SHH 0x10b39770
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b39830
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.Inventory_CapsuleScale(1.0f, 1.0f); c.ClearLabel();) // FUNCTION: SHH 0x10b39850
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b39890


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender1, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.Melee_ChargeUpAttack("Charged_Knife_Ender", 6, 16, 45, 0.075f, 1.1f, 0.1f); int i = c.Sequence_GetTick(0); switch (i) { case 17: if (c.giRandom(1, 10) <= 5) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 18: c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f); break; case 26: c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f); break; } if (i >= 25 && i <= 29) { c.Anim_SetSpeed(0.35f, 0); } else if (i == 30) { c.Anim_SetSpeed(1.1f, 0); }) // FUNCTION: SHH 0x10b398c0














SCRIPT_SEQUENCE_TICK(seq_Knife_Ender1, char_script_Human) // FUNCTION: SHH 0x10b399e0
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 6 && c.Sequence_GetTick(0) <= 16)
	{
		c.Anim_SetSpeed(1.1f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_L", 18, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Ender1)


// Heavy finish after the first slash of the combo. Can be charged; the blade can hit from tick 20 to 27.
short sq_idx_Knife_Ender2;
SCRIPT_SEQUENCE(seq_Knife_Ender2, char_script_Human, "Knife_Ender2", sq_idx_Knife_Ender2) // FUNCTION: SHH 0x10b39ac0

SCRIPT_SEQUENCE_INIT(seq_Knife_Ender2) // FUNCTION: SHH 0x10b39b10
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Ender_L";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Ender2) // FUNCTION: SHH 0x10b39b70
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b39c30
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.Inventory_CapsuleScale(1.0f, 1.0f); c.ClearLabel();) // FUNCTION: SHH 0x10b39c50
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b39c90


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender2, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.Melee_ChargeUpAttack("Charged_Knife_Ender", 6, 16, 45, 0.075f, 1.1f, 0.1f); int i = c.Sequence_GetTick(0); switch (i) { case 17: if (c.giRandom(1, 10) <= 5) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 20: c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f); break; case 27: c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f); break; }) // FUNCTION: SHH 0x10b39cc0









SCRIPT_SEQUENCE_TICK(seq_Knife_Ender2, char_script_Human) // FUNCTION: SHH 0x10b39da0
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 6 && c.Sequence_GetTick(0) <= 16)
	{
		c.Anim_SetSpeed(1.1f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_L", 20, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Ender2)


// Heavy finish after the second slash of the combo. Can be charged; the blade can hit from tick 27 to 33.
short sq_idx_Knife_Ender3;
SCRIPT_SEQUENCE(seq_Knife_Ender3, char_script_Human, "Knife_Ender3", sq_idx_Knife_Ender3) // FUNCTION: SHH 0x10b39e80

SCRIPT_SEQUENCE_INIT(seq_Knife_Ender3) // FUNCTION: SHH 0x10b39ed0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Ender2";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Ender3) // FUNCTION: SHH 0x10b39f30
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b39ff0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.Inventory_CapsuleScale(1.0f, 1.0f); c.ClearLabel();) // FUNCTION: SHH 0x10b3a010
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3a050


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender3, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.Melee_ChargeUpAttack("Charged_Knife_Ender", 6, 16, 45, 0.075f, 1.1f, 0.1f); int i = c.Sequence_GetTick(0); switch (i) { case 17: if (c.giRandom(1, 10) <= 5) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 27: c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f); break; case 33: c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f); break; }) // FUNCTION: SHH 0x10b3a080









SCRIPT_SEQUENCE_TICK(seq_Knife_Ender3, char_script_Human) // FUNCTION: SHH 0x10b3a160
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 6 && c.Sequence_GetTick(0) <= 16)
	{
		c.Anim_SetSpeed(1.1f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_L", 27, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Ender3)


// Heavy finish after the third slash of the combo. Its charge phase comes later, at ticks 16 to 25.
short sq_idx_Knife_Ender4;
SCRIPT_SEQUENCE(seq_Knife_Ender4, char_script_Human, "Knife_Ender4", sq_idx_Knife_Ender4) // FUNCTION: SHH 0x10b3a240

SCRIPT_SEQUENCE_INIT(seq_Knife_Ender4) // FUNCTION: SHH 0x10b3a290
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Ender2_L";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Ender4) // FUNCTION: SHH 0x10b3a2f0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender4, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3a3b0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender4, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.Inventory_CapsuleScale(1.0f, 1.0f); c.ClearLabel();) // FUNCTION: SHH 0x10b3a3d0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender4, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3a410


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender4, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.Melee_ChargeUpAttack("Charged_Knife_Ender", 16, 25, 40, 0.075f, 1.1f, 0.1f); int i = c.Sequence_GetTick(0); switch (i) { case 27: c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f); break; case 30: if (c.giRandom(1, 10) <= 5) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 33: c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f); break; }) // FUNCTION: SHH 0x10b3a440









SCRIPT_SEQUENCE_TICK(seq_Knife_Ender4, char_script_Human) // FUNCTION: SHH 0x10b3a520
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 16 && c.Sequence_GetTick(0) <= 25)
	{
		c.Anim_SetSpeed(1.1f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_L", 27, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Ender4)
















// Ducks under an attack without moving away. For Alex it also counts as a block for the first 16 ticks. From
// tick 15 on it can lead into the upward counterattack; outside the combat stance it ends at tick 40.
short sq_idx_Knife_Dodge_Duck;
SCRIPT_SEQUENCE(seq_Knife_Dodge_Duck, char_script_Human, "Knife_Dodge_Duck", sq_idx_Knife_Dodge_Duck) // FUNCTION: SHH 0x10b3a600

SCRIPT_SEQUENCE_INIT(seq_Knife_Dodge_Duck) // FUNCTION: SHH 0x10b3a650
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Duck";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Dodge_Duck) // FUNCTION: SHH 0x10b3a6b0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3a930
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b3a950



	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b3a990


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3a9b0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b3a9e0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b3aa00

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(17, 25, -1), ) // FUNCTION: SHH 0x10b3aa30
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(26, 26, 0), c.CurSequence_SetCategory(37, false, -1);) // FUNCTION: SHH 0x10b3aa50

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(27, 39, -1), ) // FUNCTION: SHH 0x10b3aa80
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(40, -1, -1), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.BlendFromCommittedState(-1, 20); }) // FUNCTION: SHH 0x10b3aaa0


SCRIPT_SEQUENCE_TICK(seq_Knife_Dodge_Duck, char_script_Human) // FUNCTION: SHH 0x10b3ab40
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	if (c.stalkTarget != 0 && c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 8)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 1000.0f, 0, 0.0f);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Dodge_Duck)

// Dodge whose direction is chosen on entry, from the stick and the directions that avoid the attack. Back, left
// and right switch to their own sequences at once; only the forward dodge plays here.
short sq_idx_Knife_Dodge_Omni;
SCRIPT_SEQUENCE(seq_Knife_Dodge_Omni, char_script_Human, "Knife_Dodge_Omni", sq_idx_Knife_Dodge_Omni) // FUNCTION: SHH 0x10b3ac30

SCRIPT_SEQUENCE_INIT(seq_Knife_Dodge_Omni) // FUNCTION: SHH 0x10b3ac80
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_DodgeF";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Dodge_Omni) // FUNCTION: SHH 0x10b3ace0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Omni, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3ae00
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.rDodgeNavAngle = 0.0f; const int iDodgeDir = c.Melee_SelectDodgeDirection(); c.bDirTransFromOmniDodge = (iDodgeDir != 1); if (c.bDirTransFromOmniDodge) { if (iDodgeDir == 2) { c.Blend(sq_idx_Knife_Dodge_Back, 0, 10, false); } else if (iDodgeDir == 3) { c.Blend(sq_idx_Knife_Dodge_Left, 0, 10, false); } else { c.Blend(sq_idx_Knife_Dodge_Right, 0, 10, false); } }) // FUNCTION: SHH 0x10b3ae20
















	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b3aed0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3af10


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0));) // FUNCTION: SHH 0x10b3af40


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(10, -1, -1), ) // FUNCTION: SHH 0x10b3afc0
SCRIPT_SEQUENCE_TICK(seq_Knife_Dodge_Omni, char_script_Human) // FUNCTION: SHH 0x10b3afe0
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Dodge_Omni)


// Dodges to the left, pushed twice as hard while the combat button is held with a target. Can lead into the
// right counterattack, or into a tail slash against Asphyxia.
short sq_idx_Knife_Dodge_Left;
SCRIPT_SEQUENCE(seq_Knife_Dodge_Left, char_script_Human, "Knife_Dodge_Left", sq_idx_Knife_Dodge_Left) // FUNCTION: SHH 0x10b3b030

SCRIPT_SEQUENCE_INIT(seq_Knife_Dodge_Left) // FUNCTION: SHH 0x10b3b080
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_DodgeL";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Dodge_Left) // FUNCTION: SHH 0x10b3b0e0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3b300
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Left", 0); c.rDodgeNavAngle = -90.0f; if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b3b320






	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b3b380


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3b3c0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(-((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0)), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0 && 1) ? 1.0f : 0.0f) + 0.0));) // FUNCTION: SHH 0x10b3b3f0

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b3b4d0

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TFrameRangeCondition condition(17, 30, -1), ) // FUNCTION: SHH 0x10b3b500
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TFrameRangeCondition condition(31, 31, 0), c.CurSequence_SetCategory(37, false, -1);) // FUNCTION: SHH 0x10b3b520

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TFrameRangeCondition condition(32, -1, -1), ) // FUNCTION: SHH 0x10b3b550
SCRIPT_SEQUENCE_TICK(seq_Knife_Dodge_Left, char_script_Human) // FUNCTION: SHH 0x10b3b570
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Dodge_Left)

// Dodges to the right, pushed twice as hard while the combat button is held with a target. Can lead into the
// left counterattack.
short sq_idx_Knife_Dodge_Right;
SCRIPT_SEQUENCE(seq_Knife_Dodge_Right, char_script_Human, "Knife_Dodge_Right", sq_idx_Knife_Dodge_Right) // FUNCTION: SHH 0x10b3b5c0

SCRIPT_SEQUENCE_INIT(seq_Knife_Dodge_Right) // FUNCTION: SHH 0x10b3b610
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_DodgeR";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Dodge_Right) // FUNCTION: SHH 0x10b3b670
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3b890
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Right", 0); c.rDodgeNavAngle = 90.0f; if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b3b8b0






	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b3b910


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3b950


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0 && 1) ? 1.0f : 0.0f) + 0.0));) // FUNCTION: SHH 0x10b3b980

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b3ba50

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TFrameRangeCondition condition(17, 29, -1), ) // FUNCTION: SHH 0x10b3ba80
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.CurSequence_SetCategory(37, false, -1);) // FUNCTION: SHH 0x10b3baa0

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b3bad0
SCRIPT_SEQUENCE_TICK(seq_Knife_Dodge_Right, char_script_Human) // FUNCTION: SHH 0x10b3baf0
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Dodge_Right)


// Dodges forward, pushed harder in combat. Can lead into the upward counterattack.
short sq_idx_Knife_Dodge_Forward;
SCRIPT_SEQUENCE(seq_Knife_Dodge_Forward, char_script_Human, "Knife_Dodge_Forward", sq_idx_Knife_Dodge_Forward) // FUNCTION: SHH 0x10b3bb40

SCRIPT_SEQUENCE_INIT(seq_Knife_Dodge_Forward) // FUNCTION: SHH 0x10b3bb90
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_DodgeF";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Dodge_Forward) // FUNCTION: SHH 0x10b3bbf0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3be70
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Forward", 0); c.rDodgeNavAngle = 0.0f; if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b3be90







	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b3bef0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3bf30


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0));) // FUNCTION: SHH 0x10b3bf60

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(10, 15, -1), ) // FUNCTION: SHH 0x10b3bfe0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b3c000

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(17, 27, -1), ) // FUNCTION: SHH 0x10b3c030
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(28, 28, 0), c.CurSequence_SetCategory(37, false, -1);) // FUNCTION: SHH 0x10b3c050

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(29, -1, -1), ) // FUNCTION: SHH 0x10b3c080
SCRIPT_SEQUENCE_TICK(seq_Knife_Dodge_Forward, char_script_Human) // FUNCTION: SHH 0x10b3c0a0
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Dodge_Forward)


// Dodges backward, pushed harder in combat. Can lead into the downward counterattack.
short sq_idx_Knife_Dodge_Back;
SCRIPT_SEQUENCE(seq_Knife_Dodge_Back, char_script_Human, "Knife_Dodge_Back", sq_idx_Knife_Dodge_Back) // FUNCTION: SHH 0x10b3c0f0

SCRIPT_SEQUENCE_INIT(seq_Knife_Dodge_Back) // FUNCTION: SHH 0x10b3c140
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_DodgeB";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Dodge_Back) // FUNCTION: SHH 0x10b3c1a0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3c3c0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Back", 0); c.rDodgeNavAngle = 180.0f; if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b3c3e0






	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b3c440


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3c480


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, -((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0)));) // FUNCTION: SHH 0x10b3c4b0

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b3c540

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TFrameRangeCondition condition(17, 29, -1), ) // FUNCTION: SHH 0x10b3c570
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.CurSequence_SetCategory(37, false, -1);) // FUNCTION: SHH 0x10b3c590

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b3c5c0
SCRIPT_SEQUENCE_TICK(seq_Knife_Dodge_Back, char_script_Human) // FUNCTION: SHH 0x10b3c5e0
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Dodge_Back)







// Counterattack with the knife after a duck or a forward dodge. Puts the character into the combat stance if
// needed; the blade can hit from tick 10 to 16.
short sq_idx_Knife_Counter_Up;
SCRIPT_SEQUENCE(seq_Knife_Counter_Up, char_script_Human, "Knife_Counter_Up", sq_idx_Knife_Counter_Up) // FUNCTION: SHH 0x10b3c630

SCRIPT_SEQUENCE_INIT(seq_Knife_Counter_Up) // FUNCTION: SHH 0x10b3c680
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_CounterU";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Counter_Up) // FUNCTION: SHH 0x10b3c6e0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3c9b0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); }) // FUNCTION: SHH 0x10b3c9d0



	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b3ca70
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3cab0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TFrameRangeCondition condition(0, 6, -1), ) // FUNCTION: SHH 0x10b3cae0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TFrameRangeCondition condition(7, 7, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b3cb00


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TFrameRangeCondition condition(8, 9, -1), ) // FUNCTION: SHH 0x10b3cb40
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TFrameRangeCondition condition(10, 10, 0),

		c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f);) // FUNCTION: SHH 0x10b3cb60
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TFrameRangeCondition condition(11, 15, -1), ) // FUNCTION: SHH 0x10b3cba0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TFrameRangeCondition condition(16, 16, 0),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b3cbc0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10b3cc00
SCRIPT_SEQUENCE_TICK(seq_Knife_Counter_Up, char_script_Human) // FUNCTION: SHH 0x10b3cc20
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Counter_Up)


// Counterattack with the knife after a backward dodge.
short sq_idx_Knife_Counter_Down;
SCRIPT_SEQUENCE(seq_Knife_Counter_Down, char_script_Human, "Knife_Counter_Down", sq_idx_Knife_Counter_Down) // FUNCTION: SHH 0x10b3cc90

SCRIPT_SEQUENCE_INIT(seq_Knife_Counter_Down) // FUNCTION: SHH 0x10b3cce0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_CounterD";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Counter_Down) // FUNCTION: SHH 0x10b3cd40
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3d010
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); }) // FUNCTION: SHH 0x10b3d030



	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b3d0d0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3d110


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TFrameRangeCondition condition(0, 17, -1), ) // FUNCTION: SHH 0x10b3d140
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TFrameRangeCondition condition(18, 18, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b3d160

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TFrameRangeCondition condition(19, 20, -1), ) // FUNCTION: SHH 0x10b3d1a0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TFrameRangeCondition condition(21, 21, 0),

		c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f);) // FUNCTION: SHH 0x10b3d1c0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TFrameRangeCondition condition(22, 26, -1), ) // FUNCTION: SHH 0x10b3d200
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TFrameRangeCondition condition(27, 27, 0),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b3d220
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TFrameRangeCondition condition(28, -1, -1), ) // FUNCTION: SHH 0x10b3d260
SCRIPT_SEQUENCE_TICK(seq_Knife_Counter_Down, char_script_Human) // FUNCTION: SHH 0x10b3d280
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Counter_Down)


// Counterattack with the knife after a dodge to the right. The blade can hit from tick 12 to 21.
short sq_idx_Knife_Counter_Left;
SCRIPT_SEQUENCE(seq_Knife_Counter_Left, char_script_Human, "Knife_Counter_Left", sq_idx_Knife_Counter_Left) // FUNCTION: SHH 0x10b3d2f0

SCRIPT_SEQUENCE_INIT(seq_Knife_Counter_Left) // FUNCTION: SHH 0x10b3d340
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_CounterR";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Counter_Left) // FUNCTION: SHH 0x10b3d3a0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3d670
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); }) // FUNCTION: SHH 0x10b3d690



	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b3d730
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3d770


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x10b3d7a0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TFrameRangeCondition condition(9, 9, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b3d7c0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TFrameRangeCondition condition(10, 11, -1), ) // FUNCTION: SHH 0x10b3d800
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TFrameRangeCondition condition(12, 12, 0),

		c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f);) // FUNCTION: SHH 0x10b3d820
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TFrameRangeCondition condition(13, 20, -1), ) // FUNCTION: SHH 0x10b3d860
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TFrameRangeCondition condition(21, 21, 0),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b3d880
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TFrameRangeCondition condition(22, -1, -1), ) // FUNCTION: SHH 0x10b3d8c0
SCRIPT_SEQUENCE_TICK(seq_Knife_Counter_Left, char_script_Human) // FUNCTION: SHH 0x10b3d8e0
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Counter_Left)


// Counterattack with the knife after a dodge to the left. The blade can hit from tick 15 to 23.
short sq_idx_Knife_Counter_Right;
SCRIPT_SEQUENCE(seq_Knife_Counter_Right, char_script_Human, "Knife_Counter_Right", sq_idx_Knife_Counter_Right) // FUNCTION: SHH 0x10b3d950

SCRIPT_SEQUENCE_INIT(seq_Knife_Counter_Right) // FUNCTION: SHH 0x10b3d9a0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_CounterL";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Counter_Right) // FUNCTION: SHH 0x10b3da00
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3dcd0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); }) // FUNCTION: SHH 0x10b3dcf0



	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b3dd90
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3ddd0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TFrameRangeCondition condition(0, 11, -1), ) // FUNCTION: SHH 0x10b3de00
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TFrameRangeCondition condition(12, 12, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b3de20


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TFrameRangeCondition condition(13, 14, -1), ) // FUNCTION: SHH 0x10b3de60
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TFrameRangeCondition condition(15, 15, 0),

		c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f);) // FUNCTION: SHH 0x10b3de80
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TFrameRangeCondition condition(16, 22, -1), ) // FUNCTION: SHH 0x10b3dec0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TFrameRangeCondition condition(23, 23, 0),
		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b3dee0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TFrameRangeCondition condition(24, -1, -1), ) // FUNCTION: SHH 0x10b3df20
SCRIPT_SEQUENCE_TICK(seq_Knife_Counter_Right, char_script_Human) // FUNCTION: SHH 0x10b3df40
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Counter_Right)
