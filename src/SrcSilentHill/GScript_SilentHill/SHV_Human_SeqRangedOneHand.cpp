// SHV_Human_SeqRangedOneHand.cpp
#include "SHV_HumanCharacter.h"
#include "SHV_SequenceCategories.h"
#include "StdDynArray.hpp"







// Standing idle with a pistol in the hand, in a loop.
short sq_idx_Pistol_Idle;
SCRIPT_SEQUENCE(seq_Pistol_Idle, char_script_Human, "Pistol_Idle", sq_idx_Pistol_Idle) // FUNCTION: SHH 0x10b55d00

SCRIPT_SEQUENCE_INIT(seq_Pistol_Idle) // FUNCTION: SHH 0x10b55d50
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Pistol_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Idle) // FUNCTION: SHH 0x10b55d80
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b55e00
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b55e20
SCRIPT_SEQUENCE_TICK(seq_Pistol_Idle, char_script_Human) // FUNCTION: SHH 0x10b55e40

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Idle)

// One look around while standing with a pistol, at a random speed of 0.5 to 0.8, then back to the idle. Uses
// the clip of the knife.
short sq_idx_Pistol_Idle_Look;
SCRIPT_SEQUENCE(seq_Pistol_Idle_Look, char_script_Human, "Pistol_Idle_Look", sq_idx_Pistol_Idle_Look) // FUNCTION: SHH 0x10b55e70

SCRIPT_SEQUENCE_INIT(seq_Pistol_Idle_Look) // FUNCTION: SHH 0x10b55ec0
	m_defaultCategory.Set(_sqcat_idle);


	m_animName = "ALX_Knife_Look";

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Idle_Look) // FUNCTION: SHH 0x10b55ef0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_Look, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdle_ForceLook = true; c.Anim_SetSpeed((float)c.giRandom(0, 3) * 0.1f + 0.5f, 0);) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdle_ForceLook = false;) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b55fd0 // FUNCTION: SHH 0x10b55ff0 // FUNCTION: SHH 0x10b56050 // FUNCTION: SHH 0x10b56070
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_Look, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b560a0
SCRIPT_SEQUENCE_TICK(seq_Pistol_Idle_Look, char_script_Human) // FUNCTION: SHH 0x10b560c0

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Idle_Look)


// Raises the pistol from the idle into the combat stance, turning towards the target, and leads into the stalk
// movement.
short sq_idx_Pistol_Idle_ToStalk;
SCRIPT_SEQUENCE(seq_Pistol_Idle_ToStalk, char_script_Human, "Pistol_Idle_ToStalk", sq_idx_Pistol_Idle_ToStalk) // FUNCTION: SHH 0x10b560f0

SCRIPT_SEQUENCE_INIT(seq_Pistol_Idle_ToStalk) // FUNCTION: SHH 0x10b56140
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Pistol_IdleToStalk";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Idle_ToStalk) // FUNCTION: SHH 0x10b56180
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_ToStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Stalk, 0, 10, false); c.Nav_UpdateOmniBlend();) // FUNCTION: SHH 0x10b56260 // FUNCTION: SHH 0x10b56280 // FUNCTION: SHH 0x10b562a0 // FUNCTION: SHH 0x10b562c0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_ToStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), if (c.stalkTarget != 0 && c.GetTurnSpeed() > 0.0f) { c.Rotate_FaceTarget(c.stalkTarget, c.GetTurnSpeed(), 0, 0.0f); }) // FUNCTION: SHH 0x10b56300
SCRIPT_SEQUENCE_TICK(seq_Pistol_Idle_ToStalk, char_script_Human) // FUNCTION: SHH 0x10b56360

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Idle_ToStalk)


// Lowers the pistol from the combat stance and leads back to the idle.
short sq_idx_Pistol_Idle_FromStalk;
SCRIPT_SEQUENCE(seq_Pistol_Idle_FromStalk, char_script_Human, "Pistol_Idle_FromStalk", sq_idx_Pistol_Idle_FromStalk) // FUNCTION: SHH 0x10b56390

SCRIPT_SEQUENCE_INIT(seq_Pistol_Idle_FromStalk) // FUNCTION: SHH 0x10b563e0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Pistol_StalkToIdle";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Idle_FromStalk) // FUNCTION: SHH 0x10b56420
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_FromStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b56500 // FUNCTION: SHH 0x10b56520 // FUNCTION: SHH 0x10b56540 // FUNCTION: SHH 0x10b56560
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_FromStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b56590
SCRIPT_SEQUENCE_TICK(seq_Pistol_Idle_FromStalk, char_script_Human) // FUNCTION: SHH 0x10b565b0

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Idle_FromStalk)


// Walking and running with a pistol in the forward half of the movement directions, with the clips of the
// knife. Also plays the player's breathing sound when running.
short sq_idx_Pistol_OmniNavF;
SCRIPT_SEQUENCE(seq_Pistol_OmniNavF, char_script_Human, "Pistol_OmniNavF", sq_idx_Pistol_OmniNavF) // FUNCTION: SHH 0x10b565e0

SCRIPT_SEQUENCE_INIT(seq_Pistol_OmniNavF) // FUNCTION: SHH 0x10b56630
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_Knife_WalkF, ALX_Knife_WalkFR, ALX_Knife_WalkB, ALX_Knife_WalkFL, ALX_Knife_Idle, \t\t\t\t\t\t\t\t\tALX_Knife_RunF_v2, ALX_Knife_RunFR_v2, ALX_Knife_RunB, ALX_Knife_RunFL_v2, ALX_Knife_Idle";
	m_style = 12;




SCRIPT_SEQUENCE_EVENTS(seq_Pistol_OmniNavF) // FUNCTION: SHH 0x10b56680
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_OmniNavF, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b56700
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_OmniNavF, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b56720
SCRIPT_SEQUENCE_TICK(seq_Pistol_OmniNavF, char_script_Human) // FUNCTION: SHH 0x10b56740
	c.PlayBreathingSounds();
SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_OmniNavF)

// Walking and running with a pistol in the backward half of the movement directions, with the clips of the
// knife.
short sq_idx_Pistol_OmniNavB;
SCRIPT_SEQUENCE(seq_Pistol_OmniNavB, char_script_Human, "Pistol_OmniNavB", sq_idx_Pistol_OmniNavB) // FUNCTION: SHH 0x10b56770

SCRIPT_SEQUENCE_INIT(seq_Pistol_OmniNavB) // FUNCTION: SHH 0x10b567c0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_Knife_WalkF, ALX_Knife_WalkBR, ALX_Knife_WalkB, ALX_Knife_WalkBL, ALX_Knife_Idle, \t\t\t\t\t\t\t\t\tALX_Knife_RunF_v2, ALX_Knife_RunBR, ALX_Knife_RunB, ALX_Knife_RunBL, ALX_Knife_Idle";
	m_style = 12;




SCRIPT_SEQUENCE_EVENTS(seq_Pistol_OmniNavB) // FUNCTION: SHH 0x10b56810
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_OmniNavB, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b56890
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_OmniNavB, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b568b0
SCRIPT_SEQUENCE_TICK(seq_Pistol_OmniNavB, char_script_Human) // FUNCTION: SHH 0x10b568d0

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_OmniNavB)


// Turns left on the spot with a pistol, in a loop, with the clip of the knife. The animation's own movement is
// off meanwhile.
short sq_idx_Pistol_TurnL;
SCRIPT_SEQUENCE(seq_Pistol_TurnL, char_script_Human, "Pistol_TurnL", sq_idx_Pistol_TurnL) // FUNCTION: SHH 0x10b56900

SCRIPT_SEQUENCE_INIT(seq_Pistol_TurnL) // FUNCTION: SHH 0x10b56950
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Knife_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_TurnL) // FUNCTION: SHH 0x10b56990
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b56a50
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b56a70


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b56aa0


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b56ad0
SCRIPT_SEQUENCE_TICK(seq_Pistol_TurnL, char_script_Human) // FUNCTION: SHH 0x10b56af0

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_TurnL)

// Turns right on the spot with a pistol, in a loop, with the clip of the knife. The animation's own movement is
// off meanwhile.
short sq_idx_Pistol_TurnR;
SCRIPT_SEQUENCE(seq_Pistol_TurnR, char_script_Human, "Pistol_TurnR", sq_idx_Pistol_TurnR) // FUNCTION: SHH 0x10b56b20

SCRIPT_SEQUENCE_INIT(seq_Pistol_TurnR) // FUNCTION: SHH 0x10b56b70
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Knife_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_TurnR) // FUNCTION: SHH 0x10b56bb0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b56c70
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b56c90


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b56cc0


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b56cf0
SCRIPT_SEQUENCE_TICK(seq_Pistol_TurnR, char_script_Human) // FUNCTION: SHH 0x10b56d10

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_TurnR)







// Hits with the pistol or the laser in the hand, as the heavy attack of these weapons. Plays slowed down
// throughout, and slowest until tick 12; the weapon can hit from tick 35 to 41.
short sq_idx_Pistol_Whip;
SCRIPT_SEQUENCE(seq_Pistol_Whip, char_script_Human, "Pistol_Whip", sq_idx_Pistol_Whip) // FUNCTION: SHH 0x10b56d40

SCRIPT_SEQUENCE_INIT(seq_Pistol_Whip) // FUNCTION: SHH 0x10b56d90
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_animName = "ALX_Pistol_Melee_Whip";





SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Whip) // FUNCTION: SHH 0x10b56dd0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b57080
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b570a0


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.SetSqCat(7, false);
		c.IV.InMeleeSqCat = false;

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b570d0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TFrameRangeCondition condition(0, 12, -1), c.Anim_SetSpeed(0.55f, 0);) // FUNCTION: SHH 0x10b57110

	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TFrameRangeCondition condition(13, 24, -1), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x10b57140

	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TFrameRangeCondition condition(25, 34, -1), ) // FUNCTION: SHH 0x10b57170
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b57190

	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TFrameRangeCondition condition(36, 40, -1), ) // FUNCTION: SHH 0x10b571c0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TFrameRangeCondition condition(41, 41, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b571e0

	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TFrameRangeCondition condition(42, 60, -1), ) // FUNCTION: SHH 0x10b57210
SCRIPT_SEQUENCE_TICK(seq_Pistol_Whip, char_script_Human) // FUNCTION: SHH 0x10b57230

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Whip)







// Default movement while aiming, with the pistol clips. Blends between clips for four directions and one for
// standing still.
short sq_idx_Pistol_Aim_OmniNav;
SCRIPT_SEQUENCE(seq_Pistol_Aim_OmniNav, char_script_Human, "Pistol_Aim_OmniNav", sq_idx_Pistol_Aim_OmniNav) // FUNCTION: SHH 0x10b57260

SCRIPT_SEQUENCE_INIT(seq_Pistol_Aim_OmniNav) // FUNCTION: SHH 0x10b572b0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Pistol_StalkF, ALX_Pistol_StalkR, ALX_Pistol_StalkB, ALX_Pistol_StalkL, ALX_Pistol_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Aim_OmniNav) // FUNCTION: SHH 0x10b57300
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_OmniNav, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b57380
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_OmniNav, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b573a0
SCRIPT_SEQUENCE_TICK(seq_Pistol_Aim_OmniNav, char_script_Human) // FUNCTION: SHH 0x10b573c0

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Aim_OmniNav)
// Holds the aiming pose of the pistol in an endless, fully committed loop. No script code starts it.
short sq_idx_Pistol_Idle_Hack;
SCRIPT_SEQUENCE(seq_Pistol_Idle_Hack, char_script_Human, "Pistol_Idle_Hack", sq_idx_Pistol_Idle_Hack) // FUNCTION: SHH 0x10b573f0
SCRIPT_SEQUENCE_INIT(seq_Pistol_Idle_Hack) // FUNCTION: SHH 0x10b57440
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "ALX_Pistol_stalk_Idle";
SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Idle_Hack) // FUNCTION: SHH 0x10b57470
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_Hack, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_Hack, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b574f0 // FUNCTION: SHH 0x10b57510
SCRIPT_SEQUENCE_TICK(seq_Pistol_Idle_Hack, char_script_Human) // FUNCTION: SHH 0x10b57530
SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Idle_Hack)


// Turns left on the spot while aiming a pistol. Both the movement and the rotation of the animation are off
// meanwhile.
short sq_idx_Pistol_Aim_TurnL;
SCRIPT_SEQUENCE(seq_Pistol_Aim_TurnL, char_script_Human, "Pistol_Aim_TurnL", sq_idx_Pistol_Aim_TurnL) // FUNCTION: SHH 0x10b57560

SCRIPT_SEQUENCE_INIT(seq_Pistol_Aim_TurnL) // FUNCTION: SHH 0x10b575b0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Pistol_Stalk_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Aim_TurnL) // FUNCTION: SHH 0x10b575f0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b576b0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Anim_Translate(false, false, false);

		c.Anim_Translate(false, false, true);) // FUNCTION: SHH 0x10b576d0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Anim_Translate(true, false, false);

		c.Anim_Translate(true, false, true);) // FUNCTION: SHH 0x10b57710
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b57750
SCRIPT_SEQUENCE_TICK(seq_Pistol_Aim_TurnL, char_script_Human) // FUNCTION: SHH 0x10b57770

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Aim_TurnL)

// Turns right on the spot while aiming a pistol. Both the movement and the rotation of the animation are off
// meanwhile.
short sq_idx_Pistol_Aim_TurnR;
SCRIPT_SEQUENCE(seq_Pistol_Aim_TurnR, char_script_Human, "Pistol_Aim_TurnR", sq_idx_Pistol_Aim_TurnR) // FUNCTION: SHH 0x10b577a0

SCRIPT_SEQUENCE_INIT(seq_Pistol_Aim_TurnR) // FUNCTION: SHH 0x10b577f0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Pistol_Stalk_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Aim_TurnR) // FUNCTION: SHH 0x10b57830
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b578f0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Anim_Translate(false, false, false);

		c.Anim_Translate(false, false, true);) // FUNCTION: SHH 0x10b57910
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Anim_Translate(true, false, false);

		c.Anim_Translate(true, false, true);) // FUNCTION: SHH 0x10b57950
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b57990
SCRIPT_SEQUENCE_TICK(seq_Pistol_Aim_TurnR, char_script_Human) // FUNCTION: SHH 0x10b579b0

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Aim_TurnR)





// Recoil of a pistol shot, added on top of the aiming pose. The pistol plays its own firing animation as well.
short sq_idx_Pistol_Fire;
SCRIPT_SEQUENCE(seq_Pistol_Fire, char_script_Human, "Pistol_Fire", sq_idx_Pistol_Fire) // FUNCTION: SHH 0x10b579e0

SCRIPT_SEQUENCE_INIT(seq_Pistol_Fire) // FUNCTION: SHH 0x10b57a30
	m_defaultCategory.Set(_sqcat_recoil);


	m_animName = "ALX_Pistol_Fire_Light";
	m_style = 1;
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Fire) // FUNCTION: SHH 0x10b57a70
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Fire, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b57b10
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Fire, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Pistol_Fire_Light", c.IV.Current_PickupID, 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b57b30


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Fire, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b57b70
SCRIPT_SEQUENCE_TICK(seq_Pistol_Fire, char_script_Human) // FUNCTION: SHH 0x10b57b90

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Fire)







// Draws the pistol. The item appears in the hand at tick 1, or on exit if that tick was never reached. The
// scripts always ask for this sequence; other weapons replace it with their own.
short sq_idx_Pistol_Equip;
SCRIPT_SEQUENCE(seq_Pistol_Equip, char_script_Human, "Pistol_Equip", sq_idx_Pistol_Equip) // FUNCTION: SHH 0x10b57bc0

SCRIPT_SEQUENCE_INIT(seq_Pistol_Equip) // FUNCTION: SHH 0x10b57c10
	m_defaultCategory.Set(_sqcat_idle);


	m_animName = "ALX_Pistol_Draw";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Equip) // FUNCTION: SHH 0x10b57c50
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Equip, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Equip, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Item_EquipSelected(false);) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Equip, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Equip, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Item_EquipSelected(false);) // FUNCTION: SHH 0x10b57d90 // FUNCTION: SHH 0x10b57db0 // FUNCTION: SHH 0x10b57dd0 // FUNCTION: SHH 0x10b57df0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Equip, char_script_Human, TFrameRangeCondition condition(2, 5, -1), ) // FUNCTION: SHH 0x10b57e10
SCRIPT_SEQUENCE_TICK(seq_Pistol_Equip, char_script_Human) // FUNCTION: SHH 0x10b57e30

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Equip)

// Puts the pistol away; the item leaves the hand at the end. Like the draw, it stands for every weapon and is
// replaced by theirs.
short sq_idx_Pistol_Pack;
SCRIPT_SEQUENCE(seq_Pistol_Pack, char_script_Human, "Pistol_Pack", sq_idx_Pistol_Pack) // FUNCTION: SHH 0x10b57e60

SCRIPT_SEQUENCE_INIT(seq_Pistol_Pack) // FUNCTION: SHH 0x10b57eb0
	m_defaultCategory.Set(_sqcat_idle);


	m_animName = "ALX_Pistol_Stow";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Pack) // FUNCTION: SHH 0x10b57ef0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Pack, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Pack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IV.PackTweenOut = true; c.bSawMotorIsOn = false; c.Item_UnequipSelected(false);) // FUNCTION: SHH 0x10b57f90 // FUNCTION: SHH 0x10b57fb0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Pack, char_script_Human, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x10b57ff0
SCRIPT_SEQUENCE_TICK(seq_Pistol_Pack, char_script_Human) // FUNCTION: SHH 0x10b58010

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Pack)

// Reloads the pistol outside the aiming mode. The ammo is only added at tick 50, so an earlier interruption
// adds none. The other hand is not held to the weapon meanwhile.
short sq_idx_Pistol_Reload_3rd;
SCRIPT_SEQUENCE(seq_Pistol_Reload_3rd, char_script_Human, "Pistol_Reload_3rd", sq_idx_Pistol_Reload_3rd) // FUNCTION: SHH 0x10b58040

SCRIPT_SEQUENCE_INIT(seq_Pistol_Reload_3rd) // FUNCTION: SHH 0x10b58090
	m_defaultCategory.Set(_sqcat_idle);

	m_animName = "ALX_Pistol_Idle_Reload";
	m_speed = 1.0f;
	m_boneGroup = 1;


SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Reload_3rd) // FUNCTION: SHH 0x10b580d0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_3rd, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b58230
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_3rd, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.TwoHandWeaponIK_Enable(false);

		c.Inventory_PlayAnimation("pistol_stalk_idle_reload", c.IV.Current_PickupID, 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b58250
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_3rd, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 6) { c.TwoHandWeaponIK_Enable(true); }) // FUNCTION: SHH 0x10b582a0



	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_3rd, char_script_Human, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10b58340
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_3rd, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Weapon_ReloadAmmo(false);) // FUNCTION: SHH 0x10b58360


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_3rd, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10b58390
SCRIPT_SEQUENCE_TICK(seq_Pistol_Reload_3rd, char_script_Human) // FUNCTION: SHH 0x10b583b0

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Reload_3rd)


// Reloads the pistol while aiming. The ammo is only added at tick 50, so an earlier interruption adds none. On
// exit, both hands are tied to the weapon again if the character is still aiming.
short sq_idx_Pistol_Reload_1st;
SCRIPT_SEQUENCE(seq_Pistol_Reload_1st, char_script_Human, "Pistol_Reload_1st", sq_idx_Pistol_Reload_1st) // FUNCTION: SHH 0x10b583e0

SCRIPT_SEQUENCE_INIT(seq_Pistol_Reload_1st) // FUNCTION: SHH 0x10b58430
	m_defaultCategory.Set(_sqcat_idle);


	m_animName = "ALX_Pistol_Stalk_Idle_Reload";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Reload_1st) // FUNCTION: SHH 0x10b58470
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_1st, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b585d0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_1st, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.TwoHandWeaponIK_Enable(false);

		c.Inventory_PlayAnimation("pistol_stalk_idle_reload", c.IV.Current_PickupID, 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b585f0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_1st, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 6) { c.TwoHandWeaponIK_Enable(true); }) // FUNCTION: SHH 0x10b58640



	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_1st, char_script_Human, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10b586e0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_1st, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Weapon_ReloadAmmo(false);) // FUNCTION: SHH 0x10b58700


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_1st, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10b58730
SCRIPT_SEQUENCE_TICK(seq_Pistol_Reload_1st, char_script_Human) // FUNCTION: SHH 0x10b58750

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Reload_1st)
