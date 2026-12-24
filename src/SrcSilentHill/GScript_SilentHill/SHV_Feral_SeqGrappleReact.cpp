// SHV_Feral_SeqGrappleReact.cpp
#include "SHV_FeralCharacter.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "ICameraAnim.h"


// Alex kills the Feral with the knife: its head is cut off at frame 102 and comes flying off at frame 162. It
// is immune to other damage meanwhile and dies at the end of the clip.
short sq_idx_Alex_Finisher_Feral_Knife_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, "Alex_Finisher_Feral_Knife_GR", sq_idx_Alex_Finisher_Feral_Knife_GR) // FUNCTION: SHH 0x109703e0

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Feral_Knife_GR) // FUNCTION: SHH 0x10970430
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "GR_ALX_Knife_FRL_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Feral_Knife_GR) // FUNCTION: SHH 0x10970490
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10970740
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);

		c.SnapFriction();) // FUNCTION: SHH 0x10970760
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);
		c.Grapple_Release();


		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x109707a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TFrameRangeCondition condition(0, 101, -1), ) // FUNCTION: SHH 0x109707e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TFrameRangeCondition condition(102, 102, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Decap"), TIDStringLiteral("neck1"));) // FUNCTION: SHH 0x10970800

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TFrameRangeCondition condition(103, 109, -1), ) // FUNCTION: SHH 0x109708f0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TFrameRangeCondition condition(110, 110, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("HeadBlood"), TIDStringLiteral("head"));) // FUNCTION: SHH 0x10970910

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TFrameRangeCondition condition(111, 161, -1), ) // FUNCTION: SHH 0x10970a00
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TFrameRangeCondition condition(162, 162, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("FlyingHead"), TIDStringLiteral("head"));) // FUNCTION: SHH 0x10970a20

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TFrameRangeCondition condition(163, -1, -1), ) // FUNCTION: SHH 0x10970b10
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral) // FUNCTION: SHH 0x10970b30

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Feral_Knife_GR)


// Alex kills the Feral with the pipe, with blows to the jaw at frames 20 and 83. It is immune to other damage
// meanwhile and dies at the end of the clip.
short sq_idx_Alex_Finisher_Feral_Pipe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, "Alex_Finisher_Feral_Pipe_GR", sq_idx_Alex_Finisher_Feral_Pipe_GR) // FUNCTION: SHH 0x10970b60

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Feral_Pipe_GR) // FUNCTION: SHH 0x10970bb0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "GR_ALX_Pipe_FRL_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Feral_Pipe_GR) // FUNCTION: SHH 0x10970c10
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10970e20
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);

		c.SnapFriction();) // FUNCTION: SHH 0x10970e40
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);
		c.Grapple_Release();


		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10970e80
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10970ec0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, TFrameRangeCondition condition(20, 20, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("PipeSmash"), TIDStringLiteral("jaw"));) // FUNCTION: SHH 0x10970ee0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, TFrameRangeCondition condition(21, 82, -1), ) // FUNCTION: SHH 0x10970fd0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, TFrameRangeCondition condition(83, 83, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("PipeFinish"), TIDStringLiteral("jaw"));) // FUNCTION: SHH 0x10970ff0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, TFrameRangeCondition condition(84, -1, -1), ) // FUNCTION: SHH 0x109710e0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral) // FUNCTION: SHH 0x10971100

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Feral_Pipe_GR)









































// Alex kills the Feral with the axe, seen through an animated camera. Its head is cut off at frame 63, and it
// dies at the end of the clip.
short sq_idx_Alex_Finisher_Feral_Axe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Feral_Axe_GR, char_script_Feral, "Alex_Finisher_Feral_Axe_GR", sq_idx_Alex_Finisher_Feral_Axe_GR) // FUNCTION: SHH 0x10971130

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Feral_Axe_GR) // FUNCTION: SHH 0x10971180
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "GR_ALX_Axe_FRL_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Feral_Axe_GR) // FUNCTION: SHH 0x109711e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10971340
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_ALX_Axe_FRL_Finisher_Cam); c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, 0.1f, 0.0f, false, ITP_LINEAR); c.AnimCam_Play(pathSet); c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10971360





	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);
		c.AnimCam_Stop();
		c.Grapple_Release();

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10971430
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GR, char_script_Feral, TFrameRangeCondition condition(0, 62, -1), ) // FUNCTION: SHH 0x10971470
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GR, char_script_Feral, TFrameRangeCondition condition(63, 63, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Decap"), TIDStringLiteral("neck1")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("HeadBlood"), TIDStringLiteral("head"));) // FUNCTION: SHH 0x10971490


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GR, char_script_Feral, TFrameRangeCondition condition(64, -1, -1), ) // FUNCTION: SHH 0x10971630
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Feral_Axe_GR, char_script_Feral) // FUNCTION: SHH 0x10971650

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Feral_Axe_GR)


// The Feral is sawn open at the neck by a heavy saw attack. It is immune to other damage meanwhile, and takes
// 999 damage when the sequence ends, even if it is cut short.
short sq_idx_Saw_HeavyEnder_Feral_GR;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Feral_GR, char_script_Feral, "Saw_HeavyEnder_Feral_GR", sq_idx_Saw_HeavyEnder_Feral_GR) // FUNCTION: SHH 0x10971680

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Feral_GR) // FUNCTION: SHH 0x109716d0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "gr_alx_saw_frl_heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Feral_GR) // FUNCTION: SHH 0x10971720
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10971800
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.AI_GetTargetCharClass() == 1) { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Player_Start"), TIDStringLiteral("neck1")); } else { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Start"), TIDStringLiteral("neck1")); } c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10971820









	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_End"), TIDStringLiteral("neck1")); c.Damage(999.0f, 0);) // FUNCTION: SHH 0x10971a00



	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10971b00
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10971b30
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Feral_GR, char_script_Feral) // FUNCTION: SHH 0x10971b50

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Feral_GR)
