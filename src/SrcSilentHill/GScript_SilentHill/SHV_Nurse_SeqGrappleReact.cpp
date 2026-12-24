// SHV_Nurse_SeqGrappleReact.cpp
#include "SHV_NurseCharacter.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"

// Alex's knife finisher seen from the nurse's side. She is immune to other damage, bleeds from the neck at
// frames 65 and 104, and dies when the clip ends.
short sq_idx_Alex_Finisher_Nurse_Knife_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, "Alex_Finisher_Nurse_Knife_GR", sq_idx_Alex_Finisher_Nurse_Knife_GR) // FUNCTION: SHH 0x10a2a8e0

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Nurse_Knife_GR) // FUNCTION: SHH 0x10a2a930
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "gr_alx_knife_nrs_finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Nurse_Knife_GR) // FUNCTION: SHH 0x10a2a990
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2ac60
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); c.bDoNotSetDeathAnimation = true; c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f); c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a2ac80





	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10a2acf0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.GrowingBound_Enable(false, 0, 0.1f);

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10a2ad20
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x10a2ad60
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TFrameRangeCondition condition(65, 65, 0), c.PlayDialogLine("DIE", 0, true, true, 0); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckBlood"), TIDStringLiteral("bind_neck"));) // FUNCTION: SHH 0x10a2ad80


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TFrameRangeCondition condition(66, 103, -1), ) // FUNCTION: SHH 0x10a2ae80
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TFrameRangeCondition condition(104, 104, 0), c.PlayDialogLine("DIE", 0, true, true, 0); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckFinish"), TIDStringLiteral("bind_neck"));) // FUNCTION: SHH 0x10a2aea0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TFrameRangeCondition condition(105, 156, -1), ) // FUNCTION: SHH 0x10a2afa0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TFrameRangeCondition condition(157, 157, 0), ) // FUNCTION: SHH 0x10a2afc0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TFrameRangeCondition condition(158, 238, -1), ) // FUNCTION: SHH 0x10a2afe0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse) // FUNCTION: SHH 0x10a2b000

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Nurse_Knife_GR)



// Alex's pipe finisher seen from the nurse's side. She is immune to other damage, bleeds from the head at frame
// 53 and from the neck at frame 166, and dies when the clip ends.
short sq_idx_Alex_Finisher_Nurse_Pipe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, "Alex_Finisher_Nurse_Pipe_GR", sq_idx_Alex_Finisher_Nurse_Pipe_GR) // FUNCTION: SHH 0x10a2b030

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Nurse_Pipe_GR) // FUNCTION: SHH 0x10a2b080
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "gr_alx_pipe_nrs_finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Nurse_Pipe_GR) // FUNCTION: SHH 0x10a2b0e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2b3b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 1.0f); c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a2b3d0





	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10a2b430
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a2b460


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TFrameRangeCondition condition(0, 52, -1), ) // FUNCTION: SHH 0x10a2b4a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TFrameRangeCondition condition(53, 53, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckBlood"), TIDStringLiteral("bind_head"));) // FUNCTION: SHH 0x10a2b4c0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TFrameRangeCondition condition(54, 59, -1), ) // FUNCTION: SHH 0x10a2b5b0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TFrameRangeCondition condition(60, 60, 0), ) // FUNCTION: SHH 0x10a2b5d0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TFrameRangeCondition condition(61, 165, -1), ) // FUNCTION: SHH 0x10a2b5f0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TFrameRangeCondition condition(166, 166, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckFinish"), TIDStringLiteral("bind_neck"));) // FUNCTION: SHH 0x10a2b610

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TFrameRangeCondition condition(167, 238, -1), ) // FUNCTION: SHH 0x10a2b700
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse) // FUNCTION: SHH 0x10a2b720

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Nurse_Pipe_GR)


// Alex's axe finisher seen from the nurse's side. The blow at frame 73 cuts off her head, and she counts as
// dead when the clip ends.
short sq_idx_Alex_Finisher_Nurse_Axe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse, "Alex_Finisher_Nurse_Axe_GR", sq_idx_Alex_Finisher_Nurse_Axe_GR) // FUNCTION: SHH 0x10a2b750

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Nurse_Axe_GR) // FUNCTION: SHH 0x10a2b7a0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "gr_alx_axe_nrs_finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Nurse_Axe_GR) // FUNCTION: SHH 0x10a2b800
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2b980


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a2b9a0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10a2b9e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10a2ba10
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse, TFrameRangeCondition condition(0, 72, -1), ) // FUNCTION: SHH 0x10a2ba30
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse, TFrameRangeCondition condition(73, 73, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NurseDecapAxe"), TIDStringLiteral("bind_neck"));) // FUNCTION: SHH 0x10a2ba50

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse, TFrameRangeCondition condition(74, -1, -1), ) // FUNCTION: SHH 0x10a2bb40
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse) // FUNCTION: SHH 0x10a2bb60

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Nurse_Axe_GR)

// Saw finisher seen from the nurse's side. She has a bleeding wound while the clip runs, and dies when it is
// left.
short sq_idx_Saw_HeavyEnder_Nurse_GR;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Nurse_GR, char_script_Nurse, "Saw_HeavyEnder_Nurse_GR", sq_idx_Saw_HeavyEnder_Nurse_GR) // FUNCTION: SHH 0x10a2bb90

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Nurse_GR) // FUNCTION: SHH 0x10a2bbe0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "gr_alx_saw_nrs_heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Nurse_GR) // FUNCTION: SHH 0x10a2bc30
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2bd10
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.AI_GetTargetCharClass() == 1) { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Player_Start"), TIDStringLiteral("bind_spine2")); } else { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Start"), TIDStringLiteral("bind_spine2")); } c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a2bd30









	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_End"), TIDStringLiteral("bind_spine2")); c.Damage_Kill();) // FUNCTION: SHH 0x10a2bf10



	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a2c010
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GR, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2c040
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Nurse_GR, char_script_Nurse) // FUNCTION: SHH 0x10a2c060

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Nurse_GR)
