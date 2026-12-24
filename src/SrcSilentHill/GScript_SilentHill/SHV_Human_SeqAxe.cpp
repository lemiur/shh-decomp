// SHV_Human_SeqAxe.cpp
#include "SHV_HumanCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
#include "StdDynArray.hpp"




















// Light axe chop at a target on the ground, using the pipe's ground clip. It can do damage from frame 26 to 33;
// a hit shakes the screen. Returns to normal behaviour when the clip ends.
short sq_idx_Axe_Ground_QuickChop;
SCRIPT_SEQUENCE(seq_Axe_Ground_QuickChop, char_script_Human, "Axe_Ground_QuickChop", sq_idx_Axe_Ground_QuickChop) // FUNCTION: SHH 0x10afdac0

SCRIPT_SEQUENCE_INIT(seq_Axe_Ground_QuickChop) // FUNCTION: SHH 0x10afdb10
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Ground_QuickChop) // FUNCTION: SHH 0x10afdc00
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10afded0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10afdef0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10afdf60


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10afdf90


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10afdfc0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TFrameRangeCondition condition(13, 13, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10afdfe0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TFrameRangeCondition condition(14, 25, -1), ) // FUNCTION: SHH 0x10afe020
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TFrameRangeCondition condition(26, 26, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10afe040


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TFrameRangeCondition condition(27, 32, -1), ) // FUNCTION: SHH 0x10afe070
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TFrameRangeCondition condition(33, 33, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10afe090


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x10afe0c0
SCRIPT_SEQUENCE_TICK(seq_Axe_Ground_QuickChop, char_script_Human) // FUNCTION: SHH 0x10afe0e0

SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Ground_QuickChop)

// Heavy axe chop at a target on the ground. Holding the heavy attack button slows the wind-up and charges the
// blow. Turns toward the homing target from tick 15 on, unless that is a Swarm.
short sq_idx_Axe_Ground_QuickChop_Heavy;
SCRIPT_SEQUENCE(seq_Axe_Ground_QuickChop_Heavy, char_script_Human, "Axe_Ground_QuickChop_Heavy", sq_idx_Axe_Ground_QuickChop_Heavy) // FUNCTION: SHH 0x10afe110

SCRIPT_SEQUENCE_INIT(seq_Axe_Ground_QuickChop_Heavy) // FUNCTION: SHH 0x10afe160
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Ground_QuickChop_Heavy) // FUNCTION: SHH 0x10afe250
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop_Heavy, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10afe330
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10afe350


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearLabel();

		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10afe3c0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearLabel();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10afe3f0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop_Heavy, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.Melee_ChargeUpAttack("Charged_Axe_Ground_Heavy", 3, 10, 35, 0.075f, 0.75f, 0.1f); const int iAnimTick = c.Anim_GetTick(0); switch (iAnimTick) { case 13: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 26: c.Inventory_EnableOffensive(true, false); break; case 33: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10afe420









SCRIPT_SEQUENCE_TICK(seq_Axe_Ground_QuickChop_Heavy, char_script_Human) // FUNCTION: SHH 0x10afe4d0
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Ground_QuickChop_Heavy)


// Overhead axe smash at a target on the ground, using the pipe's clip. Raises dust and shakes the screen at
// frame 40, whether it hits or not. Returns to normal behaviour when the clip ends.
short sq_idx_Axe_Ground_HardChop;
SCRIPT_SEQUENCE(seq_Axe_Ground_HardChop, char_script_Human, "Axe_Ground_HardChop", sq_idx_Axe_Ground_HardChop) // FUNCTION: SHH 0x10afe560

SCRIPT_SEQUENCE_INIT(seq_Axe_Ground_HardChop) // FUNCTION: SHH 0x10afe5b0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_OverHeadSmash";
	m_speed = 0.93f;



SCRIPT_SEQUENCE_EVENTS(seq_Axe_Ground_HardChop) // FUNCTION: SHH 0x10afe6a0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10afe970
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10afe990


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10afea00


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10afea30


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10afea60
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TFrameRangeCondition condition(13, 13, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10afea80


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TFrameRangeCondition condition(14, 34, -1), ) // FUNCTION: SHH 0x10afeac0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10afeae0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TFrameRangeCondition condition(36, 39, -1), ) // FUNCTION: SHH 0x10afeb10
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TFrameRangeCondition condition(40, 40, 0), c.FX_ScreenShake(0, 0.5f, 7.0f, 25.0f, 0.2f); c.FX_SpawnTransient(c.fxGroundAttackDust, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxGroundAttackDust, TIDStringLiteral("bind_rightHand"), false, 0); c.FX_SendEvent(c.fxGroundAttackDust, PEM_TRIGGER); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10afeb30



	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x10afec50
SCRIPT_SEQUENCE_TICK(seq_Axe_Ground_HardChop, char_script_Human) // FUNCTION: SHH 0x10afec70

SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Ground_HardChop)





// Axe chop at the Asphyxia's tail, started by the light and by the heavy attack command. It can do damage from
// frame 26 to 33; a hit shakes the screen.
short sq_idx_Axe_Tail_QuickChop;
SCRIPT_SEQUENCE(seq_Axe_Tail_QuickChop, char_script_Human, "Axe_Tail_QuickChop", sq_idx_Axe_Tail_QuickChop) // FUNCTION: SHH 0x10afeca0

SCRIPT_SEQUENCE_INIT(seq_Axe_Tail_QuickChop) // FUNCTION: SHH 0x10afecf0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Tail_QuickChop) // FUNCTION: SHH 0x10afede0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10aff0b0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10aff0d0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10aff140


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aff170


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10aff1a0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TFrameRangeCondition condition(13, 13, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10aff1c0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TFrameRangeCondition condition(14, 25, -1), ) // FUNCTION: SHH 0x10aff200
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TFrameRangeCondition condition(26, 26, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10aff220


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TFrameRangeCondition condition(27, 32, -1), ) // FUNCTION: SHH 0x10aff250
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TFrameRangeCondition condition(33, 33, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10aff270


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x10aff2a0
SCRIPT_SEQUENCE_TICK(seq_Axe_Tail_QuickChop, char_script_Human) // FUNCTION: SHH 0x10aff2c0

SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Tail_QuickChop)

// Heavy axe chop at the Asphyxia's tail, charged by holding the heavy attack button. Turns toward the homing
// target from tick 15 on, unless it is a Swarm. The attack code starts Axe_Tail_QuickChop in its place.
short sq_idx_Axe_Tail_QuickChop_Heavy;
SCRIPT_SEQUENCE(seq_Axe_Tail_QuickChop_Heavy, char_script_Human, "Axe_Tail_QuickChop_Heavy", sq_idx_Axe_Tail_QuickChop_Heavy) // FUNCTION: SHH 0x10aff2f0

SCRIPT_SEQUENCE_INIT(seq_Axe_Tail_QuickChop_Heavy) // FUNCTION: SHH 0x10aff340
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Tail_QuickChop_Heavy) // FUNCTION: SHH 0x10aff430
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop_Heavy, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10aff510
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10aff530


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearLabel();

		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10aff5a0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearLabel();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aff5d0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop_Heavy, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.Melee_ChargeUpAttack("Charged_Axe_Tail_Heavy", 3, 10, 35, 0.075f, 0.75f, 0.1f); const int iAnimTick = c.Anim_GetTick(0); switch (iAnimTick) { case 13: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 26: c.Inventory_EnableOffensive(true, false); break; case 33: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10aff600









SCRIPT_SEQUENCE_TICK(seq_Axe_Tail_QuickChop_Heavy, char_script_Human) // FUNCTION: SHH 0x10aff6b0
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Tail_QuickChop_Heavy)








// First light axe swing, to the left. In a short slow part after the hit (frames 46 to 49) it can lead into
// Axe_Light_2 or Axe_Heavy_2, if those moves are unlocked, or into a finisher or a dodge. The target may dodge
// it perfectly from frame 21 to 41.
short sq_idx_Axe_Light_1;
SCRIPT_SEQUENCE(seq_Axe_Light_1, char_script_Human, "Axe_Light_1", sq_idx_Axe_Light_1) // FUNCTION: SHH 0x10aff740

SCRIPT_SEQUENCE_INIT(seq_Axe_Light_1) // FUNCTION: SHH 0x10aff790
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_openerAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_Light_Atk1";
	m_speed = 1.2f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Light_1) // FUNCTION: SHH 0x10aff890
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10affbb0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10affbd0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10affc40


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10affc70


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TFrameRangeCondition condition(0, 32, -1), ) // FUNCTION: SHH 0x10affca0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TFrameRangeCondition condition(33, 33, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10affcc0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TFrameRangeCondition condition(34, 37, -1), ) // FUNCTION: SHH 0x10affd00
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TFrameRangeCondition condition(38, 38, 0),
		c.Anim_SetSpeed(1.0f, 0);

		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10affd20
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TFrameRangeCondition condition(39, 44, -1), ) // FUNCTION: SHH 0x10affd60
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TFrameRangeCondition condition(45, 45, 0), c.GroundEffect(TString("Attachment_R"), false, 6); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10affd80



	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TFrameRangeCondition condition(46, 49, -1), c.Anim_SetSpeed(0.2f, 0); c.Melee_OfferFinishers(); if (c.Melee_IsMoveUnlocked(5, 2)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Axe_Light_2, 0, 10, false, 24); } if (c.Melee_IsMoveUnlocked(5, 1)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Axe_Heavy_2, 0, 10, false, 24); } c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10affdd0












	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TFrameRangeCondition condition(50, -1, -1), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10affea0

SCRIPT_SEQUENCE_TICK(seq_Axe_Light_1, char_script_Human) // FUNCTION: SHH 0x10affed0
	c.Melee_OfferPerfectDefense("Dodge_L", 36, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Light_1)

// Second light axe swing, to the right. In a short slow part after the hit (frames 60 to 63) it can lead into
// Axe_Heavy_3, if heavy attacks are unlocked, or into a finisher or a dodge.
short sq_idx_Axe_Light_2;
SCRIPT_SEQUENCE(seq_Axe_Light_2, char_script_Human, "Axe_Light_2", sq_idx_Axe_Light_2) // FUNCTION: SHH 0x10afff10

SCRIPT_SEQUENCE_INIT(seq_Axe_Light_2) // FUNCTION: SHH 0x10afff60
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_Light_Atk2";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Light_2) // FUNCTION: SHH 0x10b00050
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b003c0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b003e0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b00450


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b00480


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x10b004b0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(35, 35, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b004d0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(36, 37, -1), ) // FUNCTION: SHH 0x10b00510
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(38, 38, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b00530


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(39, 42, -1), ) // FUNCTION: SHH 0x10b00560
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(43, 43, 0), c.GroundEffect(TString("Attachment_R"), false, 6); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b00580



	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(44, 59, -1), ) // FUNCTION: SHH 0x10b005d0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(60, 63, -1), c.Anim_SetSpeed(0.2f, 0); c.Melee_OfferFinishers(); if (c.Melee_IsMoveUnlocked(5, 1)) { c.AI_Blend(c.gbCommand_WasOn(4, 20, 0, 2), sq_idx_Axe_Heavy_3, 0, 10, false, 24); } c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b005f0









	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(64, -1, -1), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b00680

SCRIPT_SEQUENCE_TICK(seq_Axe_Light_2, char_script_Human) // FUNCTION: SHH 0x10b006b0
	c.Melee_OfferPerfectDefense("Dodge_R", 36, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Light_2)


// Heavy axe swing as an opening attack. Holding the heavy attack button slows the wind-up; 50 ticks of it make
// a charged blow. Turns toward the homing target from tick 15 on, unless that is a Swarm. It has no follow-up.
short sq_idx_Axe_Heavy_1;
SCRIPT_SEQUENCE(seq_Axe_Heavy_1, char_script_Human, "Axe_Heavy_1", sq_idx_Axe_Heavy_1) // FUNCTION: SHH 0x10b006f0

SCRIPT_SEQUENCE_INIT(seq_Axe_Heavy_1) // FUNCTION: SHH 0x10b00740
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_openerAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_Heavy_Swing";
	m_speed = 1.1f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Heavy_1) // FUNCTION: SHH 0x10b00840
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b00ca0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b00cc0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10b00d30
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b00d60


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(0, 25, -1), ) // FUNCTION: SHH 0x10b00d90
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(26, 50, -1), c.Melee_ChargeUpAttack("Charged_Axe_Heavy", 38, 50, 50, 0.075f, 1.0f, 0.1f);) // FUNCTION: SHH 0x10b00db0

	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(51, 51, 0), c.Anim_SetSpeed(1.3f, 0);) // FUNCTION: SHH 0x10b00e00

	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(52, 56, -1), ) // FUNCTION: SHH 0x10b00e30
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(57, 57, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b00e50

	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(58, 59, -1), ) // FUNCTION: SHH 0x10b00e90
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(60, 60, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b00eb0

	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(61, 66, -1), ) // FUNCTION: SHH 0x10b00ee0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(67, 67, 0), c.GroundEffect(TString("Attachment_R"), false, 6);) // FUNCTION: SHH 0x10b00f00

	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(68, 68, 0), ) // FUNCTION: SHH 0x10b00f40
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(69, 69, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b00f60

	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(70, -1, -1), ) // FUNCTION: SHH 0x10b00f90
SCRIPT_SEQUENCE_TICK(seq_Axe_Heavy_1, char_script_Human) // FUNCTION: SHH 0x10b00fb0
	c.Melee_OfferPerfectDefense("Dodge_BLR", 30, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Heavy_1)

// Heavy axe swing to the left that follows Axe_Light_1. Can be charged by holding the heavy attack button in
// the wind-up. Turns toward the homing target, unless that is a Swarm.
short sq_idx_Axe_Heavy_2;
SCRIPT_SEQUENCE(seq_Axe_Heavy_2, char_script_Human, "Axe_Heavy_2", sq_idx_Axe_Heavy_2) // FUNCTION: SHH 0x10b01050

SCRIPT_SEQUENCE_INIT(seq_Axe_Heavy_2) // FUNCTION: SHH 0x10b010a0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_Heavy_Atk1";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Heavy_2) // FUNCTION: SHH 0x10b01190
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b013b0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b013d0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10b01440
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b01470


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TFrameRangeCondition condition(0, 49, -1), c.Melee_ChargeUpAttack("Charged_Axe_Heavy", 22, 32, 50, 0.075f, 1.0f, 0.1f); switch (c.Sequence_GetTick(0)) { case 33: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 35: c.Inventory_EnableOffensive(true, false); break; case 42: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10b014a0









	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Anim_SetSpeed(0.2f, 0);) // FUNCTION: SHH 0x10b01550


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TFrameRangeCondition condition(51, 52, -1), ) // FUNCTION: SHH 0x10b01580
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TFrameRangeCondition condition(53, 53, 0), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b015a0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x10b015d0
SCRIPT_SEQUENCE_TICK(seq_Axe_Heavy_2, char_script_Human) // FUNCTION: SHH 0x10b015f0
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 22 && c.Sequence_GetTick(0) <= 32)
	{
		c.Anim_SetSpeed(0.93f, 0);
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


SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Heavy_2)

// Heavy downward axe swing that ends the combo after Axe_Light_2. Can be charged by holding the heavy attack
// button early in the clip. Turns toward the homing target, unless that is a Swarm.
short sq_idx_Axe_Heavy_3;
SCRIPT_SEQUENCE(seq_Axe_Heavy_3, char_script_Human, "Axe_Heavy_3", sq_idx_Axe_Heavy_3) // FUNCTION: SHH 0x10b016d0

SCRIPT_SEQUENCE_INIT(seq_Axe_Heavy_3) // FUNCTION: SHH 0x10b01720
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_Heavy_Atk2";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Heavy_3) // FUNCTION: SHH 0x10b01810
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b01a30
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b01a50


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10b01ac0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b01af0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TFrameRangeCondition condition(0, 49, -1), c.Melee_ChargeUpAttack("Charged_Axe_Heavy", 7, 16, 50, 0.075f, 1.0f, 0.1f); switch (c.Sequence_GetTick(0)) { case 20: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 40: c.Inventory_EnableOffensive(true, false); break; case 48: c.Inventory_EnableOffensive(false, false); c.GroundEffect(TString("Attachment_R"), false, 6); break; }) // FUNCTION: SHH 0x10b01b20









	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Anim_SetSpeed(0.2f, 0);) // FUNCTION: SHH 0x10b01bf0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TFrameRangeCondition condition(51, 52, -1), ) // FUNCTION: SHH 0x10b01c20
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TFrameRangeCondition condition(53, 53, 0), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b01c40


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x10b01c70
SCRIPT_SEQUENCE_TICK(seq_Axe_Heavy_3, char_script_Human) // FUNCTION: SHH 0x10b01c90
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 7 && c.Sequence_GetTick(0) <= 16)
	{
		c.Anim_SetSpeed(0.93f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_B", 25, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Heavy_3)






// Ducks under an attack with the axe in hand, and counts as blocking up to frame 16 for Alex. From tick 15 to
// 45 an attack command can start a counter. Outside the stalk state it ends at frame 40.
short sq_idx_Axe_Dodge_Duck;
SCRIPT_SEQUENCE(seq_Axe_Dodge_Duck, char_script_Human, "Axe_Dodge_Duck", sq_idx_Axe_Dodge_Duck) // FUNCTION: SHH 0x10b01d70

SCRIPT_SEQUENCE_INIT(seq_Axe_Dodge_Duck) // FUNCTION: SHH 0x10b01dc0
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Duck";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Axe_Dodge_Duck) // FUNCTION: SHH 0x10b01eb0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Duck, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b02080
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b020a0



	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b020e0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b02100


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b02130
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b02150

	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(17, 39, -1), ) // FUNCTION: SHH 0x10b02180
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(40, -1, -1), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.BlendFromCommittedState(-1, 20); }) // FUNCTION: SHH 0x10b021a0


SCRIPT_SEQUENCE_TICK(seq_Axe_Dodge_Duck, char_script_Human) // FUNCTION: SHH 0x10b02240
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	if (c.stalkTarget != 0 && c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 8)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 1000.0f, 0, 0.0f);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Dodge_Duck)

// Dodge that picks its own direction from the stick and the attack: forward is played here, the others pass to
// Axe_Dodge_Back, Axe_Dodge_Left or Axe_Dodge_Right.
short sq_idx_Axe_Dodge_Omni;
SCRIPT_SEQUENCE(seq_Axe_Dodge_Omni, char_script_Human, "Axe_Dodge_Omni", sq_idx_Axe_Dodge_Omni) // FUNCTION: SHH 0x10b02330

SCRIPT_SEQUENCE_INIT(seq_Axe_Dodge_Omni) // FUNCTION: SHH 0x10b02380
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_DodgeF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Axe_Dodge_Omni) // FUNCTION: SHH 0x10b02470
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Omni, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b025f0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.rDodgeNavAngle = 0.0f; const int iDodgeDir = c.Melee_SelectDodgeDirection(); c.bDirTransFromOmniDodge = (iDodgeDir != 1); if (c.bDirTransFromOmniDodge) { c.bUsingAutoDodge = true; if (iDodgeDir == 2) { c.Blend(sq_idx_Axe_Dodge_Back, 0, 10, false); } else if (iDodgeDir == 3) { c.Blend(sq_idx_Axe_Dodge_Left, 0, 10, false); } else { c.Blend(sq_idx_Axe_Dodge_Right, 0, 10, false); } }) // FUNCTION: SHH 0x10b02610


















	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b026c0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b02700


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0));) // FUNCTION: SHH 0x10b02730


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(10, 34, -1), ) // FUNCTION: SHH 0x10b027b0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(35, -1, -1), ) // FUNCTION: SHH 0x10b027d0
SCRIPT_SEQUENCE_TICK(seq_Axe_Dodge_Omni, char_script_Human) // FUNCTION: SHH 0x10b027f0
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);

SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Dodge_Omni)


































// Dodges to the left with the axe in hand while turning toward the stalk target. For Alex it counts as blocking
// up to frame 16, unless Axe_Dodge_Omni chose it. From tick 15 to 45 an attack command can start a counter.
short sq_idx_Axe_Dodge_Left;
SCRIPT_SEQUENCE(seq_Axe_Dodge_Left, char_script_Human, "Axe_Dodge_Left", sq_idx_Axe_Dodge_Left) SCRIPT_SEQUENCE_INIT(seq_Axe_Dodge_Left) m_defaultCategory.Set(_sqcat_dodge); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_leftAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); m_animName = "ALX_Pipe_DodgeL"; SCRIPT_SEQUENCE_EVENTS(seq_Axe_Dodge_Left) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Left", 0); c.rDodgeNavAngle = -90.0f; if (c.bAllowBlockingDuckTest && !c.bUsingAutoDodge) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.bUsingAutoDodge = false; c.Melee_DefenseHandleExit();) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Left, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(-((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0)), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0 && 1) ? 1.0f : 0.0f) + 0.0));) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Left, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Left, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Axe_Dodge_Left, char_script_Human) c.Melee_DefenseOfferAttacks(15, 45, 4); c.Melee_DefenseOfferEarlyExit(-1); c.Melee_DefenseRotateScaled(false); SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Dodge_Left) // FUNCTION: SHH 0x10b02840 // FUNCTION: SHH 0x10b02890 // FUNCTION: SHH 0x10b02970 // FUNCTION: SHH 0x10b02af0 // FUNCTION: SHH 0x10b02b10 // FUNCTION: SHH 0x10b02b80 // FUNCTION: SHH 0x10b02bc0 // FUNCTION: SHH 0x10b02bf0 // FUNCTION: SHH 0x10b02cd0 // FUNCTION: SHH 0x10b02d00 // FUNCTION: SHH 0x10b02d20
short sq_idx_Axe_Dodge_Right;
SCRIPT_SEQUENCE(seq_Axe_Dodge_Right, char_script_Human, "Axe_Dodge_Right", sq_idx_Axe_Dodge_Right) SCRIPT_SEQUENCE_INIT(seq_Axe_Dodge_Right) m_defaultCategory.Set(_sqcat_dodge); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_rightAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); m_animName = "ALX_Pipe_DodgeR"; SCRIPT_SEQUENCE_EVENTS(seq_Axe_Dodge_Right) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Right", 0); c.rDodgeNavAngle = 90.0f; if (c.bAllowBlockingDuckTest && !c.bUsingAutoDodge) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.bUsingAutoDodge = false; c.Melee_DefenseHandleExit();) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Right, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0 && 1) ? 1.0f : 0.0f) + 0.0));) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Right, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Right, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Axe_Dodge_Right, char_script_Human) c.Melee_DefenseOfferAttacks(15, 45, 4); c.Melee_DefenseOfferEarlyExit(-1); c.Melee_DefenseRotateScaled(false); SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Dodge_Right) // FUNCTION: SHH 0x10b02d70 // FUNCTION: SHH 0x10b02dc0 // FUNCTION: SHH 0x10b02ea0 // FUNCTION: SHH 0x10b03020 // FUNCTION: SHH 0x10b03040 // FUNCTION: SHH 0x10b030b0 // FUNCTION: SHH 0x10b030f0 // FUNCTION: SHH 0x10b03120 // FUNCTION: SHH 0x10b031f0 // FUNCTION: SHH 0x10b03220 // FUNCTION: SHH 0x10b03240
short sq_idx_Axe_Dodge_Forward;
SCRIPT_SEQUENCE(seq_Axe_Dodge_Forward, char_script_Human, "Axe_Dodge_Forward", sq_idx_Axe_Dodge_Forward) SCRIPT_SEQUENCE_INIT(seq_Axe_Dodge_Forward) m_defaultCategory.Set(_sqcat_dodge); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_upAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); m_animName = "ALX_Pipe_DodgeF"; SCRIPT_SEQUENCE_EVENTS(seq_Axe_Dodge_Forward) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Forward, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Forward", 0); c.rDodgeNavAngle = 0.0f; if (c.bAllowBlockingDuckTest && !c.bUsingAutoDodge) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.bUsingAutoDodge = false; c.Melee_DefenseHandleExit();) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0));) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Axe_Dodge_Forward, char_script_Human) c.Melee_DefenseOfferAttacks(15, 45, 4); c.Melee_DefenseOfferEarlyExit(-1); c.Melee_DefenseRotateScaled(false); SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Dodge_Forward) // FUNCTION: SHH 0x10b03290 // FUNCTION: SHH 0x10b032e0 // FUNCTION: SHH 0x10b033c0 // FUNCTION: SHH 0x10b03540 // FUNCTION: SHH 0x10b03560 // FUNCTION: SHH 0x10b035d0 // FUNCTION: SHH 0x10b03610 // FUNCTION: SHH 0x10b03640 // FUNCTION: SHH 0x10b036c0 // FUNCTION: SHH 0x10b036f0 // FUNCTION: SHH 0x10b03710
short sq_idx_Axe_Dodge_Back;
SCRIPT_SEQUENCE(seq_Axe_Dodge_Back, char_script_Human, "Axe_Dodge_Back", sq_idx_Axe_Dodge_Back) SCRIPT_SEQUENCE_INIT(seq_Axe_Dodge_Back) m_defaultCategory.Set(_sqcat_dodge); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_downAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); m_animName = "ALX_Pipe_DodgeB"; SCRIPT_SEQUENCE_EVENTS(seq_Axe_Dodge_Back) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Back", 0); c.rDodgeNavAngle = 180.0f; if (c.bAllowBlockingDuckTest && !c.bUsingAutoDodge) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.bUsingAutoDodge = false; c.Melee_DefenseHandleExit();) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Back, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, -((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0)));) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Back, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Back, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Axe_Dodge_Back, char_script_Human) c.Melee_DefenseOfferAttacks(15, 45, 4); c.Melee_DefenseOfferEarlyExit(-1); c.Melee_DefenseRotateScaled(false); SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Dodge_Back) // FUNCTION: SHH 0x10b03760 // FUNCTION: SHH 0x10b037b0 // FUNCTION: SHH 0x10b03890 // FUNCTION: SHH 0x10b03a10 // FUNCTION: SHH 0x10b03a30 // FUNCTION: SHH 0x10b03aa0 // FUNCTION: SHH 0x10b03ae0 // FUNCTION: SHH 0x10b03b10 // FUNCTION: SHH 0x10b03ba0 // FUNCTION: SHH 0x10b03bd0 // FUNCTION: SHH 0x10b03bf0







// Counterattack with the axe, an upward swing that can do damage from frame 15 to 25. Turns toward the stalk
// target from tick 10 on.
short sq_idx_Axe_Counter_Up;
SCRIPT_SEQUENCE(seq_Axe_Counter_Up, char_script_Human, "Axe_Counter_Up", sq_idx_Axe_Counter_Up) // FUNCTION: SHH 0x10b03c40

SCRIPT_SEQUENCE_INIT(seq_Axe_Counter_Up) // FUNCTION: SHH 0x10b03c90
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_CounterU";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Counter_Up) // FUNCTION: SHH 0x10b03d80
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Up, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b03f90
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b03fb0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b03fe0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Up, char_script_Human, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x10b04010
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Up, char_script_Human, TFrameRangeCondition condition(15, 15, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b04030


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Up, char_script_Human, TFrameRangeCondition condition(16, 24, -1), ) // FUNCTION: SHH 0x10b04060
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Up, char_script_Human, TFrameRangeCondition condition(25, 25, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b04080


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Up, char_script_Human, TFrameRangeCondition condition(26, -1, -1), ) // FUNCTION: SHH 0x10b040b0
SCRIPT_SEQUENCE_TICK(seq_Axe_Counter_Up, char_script_Human) // FUNCTION: SHH 0x10b040d0
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Counter_Up)

// Counterattack with the axe, a downward swing that can do damage from frame 18 to 30. Turns toward the stalk
// target from tick 10 on.
short sq_idx_Axe_Counter_Down;
SCRIPT_SEQUENCE(seq_Axe_Counter_Down, char_script_Human, "Axe_Counter_Down", sq_idx_Axe_Counter_Down) // FUNCTION: SHH 0x10b04140

SCRIPT_SEQUENCE_INIT(seq_Axe_Counter_Down) // FUNCTION: SHH 0x10b04190
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_CounterD";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Counter_Down) // FUNCTION: SHH 0x10b04280
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Down, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b04490
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b044b0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b044e0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Down, char_script_Human, TFrameRangeCondition condition(0, 17, -1), ) // FUNCTION: SHH 0x10b04510
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Down, char_script_Human, TFrameRangeCondition condition(18, 18, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b04530


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Down, char_script_Human, TFrameRangeCondition condition(19, 29, -1), ) // FUNCTION: SHH 0x10b04560
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Down, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b04580


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Down, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b045b0
SCRIPT_SEQUENCE_TICK(seq_Axe_Counter_Down, char_script_Human) // FUNCTION: SHH 0x10b045d0
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Counter_Down)

// Counterattack with the axe, a swing to the left that can do damage from frame 20 to 30. Turns toward the
// stalk target from tick 10 on.
short sq_idx_Axe_Counter_Left;
SCRIPT_SEQUENCE(seq_Axe_Counter_Left, char_script_Human, "Axe_Counter_Left", sq_idx_Axe_Counter_Left) // FUNCTION: SHH 0x10b04640

SCRIPT_SEQUENCE_INIT(seq_Axe_Counter_Left) // FUNCTION: SHH 0x10b04690
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_CounterL";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Counter_Left) // FUNCTION: SHH 0x10b04780
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b04990
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b049b0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b049e0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Left, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b04a10
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Left, char_script_Human, TFrameRangeCondition condition(20, 20, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b04a30


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Left, char_script_Human, TFrameRangeCondition condition(21, 29, -1), ) // FUNCTION: SHH 0x10b04a60
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Left, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b04a80


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Left, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b04ab0
SCRIPT_SEQUENCE_TICK(seq_Axe_Counter_Left, char_script_Human) // FUNCTION: SHH 0x10b04ad0
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Counter_Left)

// Counterattack with the axe, a swing to the right that can do damage from frame 15 to 30. Turns toward the
// stalk target from tick 10 on.
short sq_idx_Axe_Counter_Right;
SCRIPT_SEQUENCE(seq_Axe_Counter_Right, char_script_Human, "Axe_Counter_Right", sq_idx_Axe_Counter_Right) // FUNCTION: SHH 0x10b04b40

SCRIPT_SEQUENCE_INIT(seq_Axe_Counter_Right) // FUNCTION: SHH 0x10b04b90
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_CounterR";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Counter_Right) // FUNCTION: SHH 0x10b04c80
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b04e90
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b04eb0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b04ee0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Right, char_script_Human, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x10b04f10
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Right, char_script_Human, TFrameRangeCondition condition(15, 15, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b04f30


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Right, char_script_Human, TFrameRangeCondition condition(16, 29, -1), ) // FUNCTION: SHH 0x10b04f60
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Right, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b04f80


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Right, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b04fb0
SCRIPT_SEQUENCE_TICK(seq_Axe_Counter_Right, char_script_Human) // FUNCTION: SHH 0x10b04fd0
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Counter_Right)
