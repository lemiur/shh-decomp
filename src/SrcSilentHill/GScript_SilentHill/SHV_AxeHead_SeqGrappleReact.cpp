// SHV_AxeHead_SeqGrappleReact.cpp
#include "SHV_AxeHeadCharacter.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"


// The AxeHead's side of Alex's pipe finisher. It takes two bleeding pipe blows and a last one to the neck, ends
// up lying face down, and dies when the clip is over.
short sq_idx_Alex_Finisher_AxeHead_Pipe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, "Alex_Finisher_AxeHead_Pipe_GR", sq_idx_Alex_Finisher_AxeHead_Pipe_GR) // FUNCTION: SHH 0x10997e60

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_AxeHead_Pipe_GR) // FUNCTION: SHH 0x10997eb0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "GR_ALX_Pipe_AHD_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_AxeHead_Pipe_GR) // FUNCTION: SHH 0x10997f10
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109981c0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x109981e0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.ClearImmunity(0); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("CleanBloodFromScreen"), TIDStringLiteral("bind_spine2")); c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10998220




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(0, 41, -1), ) // FUNCTION: SHH 0x10998320
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(42, 42, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("PipeBlood"), TIDStringLiteral("bind_spine4"));) // FUNCTION: SHH 0x10998340


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(43, 97, -1), ) // FUNCTION: SHH 0x10998430
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(98, 98, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("PipeBlood"), TIDStringLiteral("bind_spine4"));) // FUNCTION: SHH 0x10998450


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(99, 166, -1), ) // FUNCTION: SHH 0x10998540
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(167, 167, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("PipeFinish"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10998560


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(168, 250, -1), ) // FUNCTION: SHH 0x10998650
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead) // FUNCTION: SHH 0x10998670

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_AxeHead_Pipe_GR)



static bool bGrappleGuard = false;
short sq_idx_Alex_Finisher_AxeHead_Knife_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, "Alex_Finisher_AxeHead_Knife_GR", sq_idx_Alex_Finisher_AxeHead_Knife_GR) // FUNCTION: SHH 0x109986a0
// The AxeHead's side of Alex's knife finisher: its neck is cut, its head comes off, and then it dies.
SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_AxeHead_Knife_GR) // FUNCTION: SHH 0x109986f0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "GR_ALX_Knife_AHD_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_AxeHead_Knife_GR) // FUNCTION: SHH 0x10998750
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10998a00
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); bGrappleGuard = false;) // FUNCTION: SHH 0x10998a20



	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.ClearImmunity(0); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("CleanBloodFromScreen"), TIDStringLiteral("bind_spine2")); c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10998a60




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x10998b60
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(45, 45, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("neckslice"), TIDStringLiteral("bind_neck2"));) // FUNCTION: SHH 0x10998b80

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(46, 85, -1), ) // FUNCTION: SHH 0x10998c70
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(86, 86, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_AXEHEADSMASH")); c.FX_CreateDecal("AxeheadSmash", TAttachmentInfo(c.GetMyID(), TIDString("bind_tongue2"), 0.0f, 0.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_tongue3"), false, 0); c.FX_SetOffset(c.fxBodyFall, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10998c90






	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(86, 133, -1), ) // FUNCTION: SHH 0x10998f50
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(134, 134, 0), if (!bGrappleGuard) { c.Grapple_FlipAttackerAndDefender(); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Dismember"), TIDStringLiteral("bind_neck2")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("BodyBlood"), TIDStringLiteral("bind_neck1")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("HeadBlood"), TIDStringLiteral("bind_head")); bGrappleGuard = true; }) // FUNCTION: SHH 0x10998f70








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(135, -1, -1), ) // FUNCTION: SHH 0x10999220
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead) // FUNCTION: SHH 0x10999240

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_AxeHead_Knife_GR)


// The AxeHead's side of Alex's axe finisher: two blows to the neck and a third that takes the head off. From
// then on blood drips from the neck every 31 ticks, until the clip is over and the AxeHead dies.
short sq_idx_Alex_Finisher_AxeHead_Axe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, "Alex_Finisher_AxeHead_Axe_GR", sq_idx_Alex_Finisher_AxeHead_Axe_GR) // FUNCTION: SHH 0x10999270

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_AxeHead_Axe_GR) // FUNCTION: SHH 0x109992c0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "GR_ALX_Axe_AHD_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_AxeHead_Axe_GR) // FUNCTION: SHH 0x10999320
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109995d0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x109995f0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.ClearImmunity(0); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("CleanBloodFromScreen"), TIDStringLiteral("bind_spine2")); c.Grapple_Release(); c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10999630





	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x10999740
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(45, 45, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("FinisherAxeStrike1"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10999760

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(46, 131, -1), ) // FUNCTION: SHH 0x10999850
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(132, 132, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("FinisherAxeStrike2"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10999870

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(133, 201, -1), ) // FUNCTION: SHH 0x10999960
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(202, 202, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("DismemberHead"), TIDStringLiteral("bind_neck2")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("BodyBlood"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10999980



	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(201, -1, -1), ) // FUNCTION: SHH 0x10999b20
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead) // FUNCTION: SHH 0x10999b40
	int iTick = c.Sequence_GetTick(0);
	if (iTick > 205 && (iTick % 31) == 0)
	{
		GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("BloodDrip"), TIDStringLiteral("bind_neck2"));
		GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("BloodDrip"), TIDStringLiteral("bind_neck1"));
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_AxeHead_Axe_GR)

// The AxeHead's side of the heavy saw attack. The saw wound effect runs for the whole sequence, with its own
// version when Alex is the target it faces, and leaving the sequence deals deadly damage.
short sq_idx_Saw_HeavyEnder_Axehead_GR;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, "Saw_HeavyEnder_Axehead_GR", sq_idx_Saw_HeavyEnder_Axehead_GR) // FUNCTION: SHH 0x10999d20

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Axehead_GR) // FUNCTION: SHH 0x10999d70
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "gr_alx_saw_ahd_heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Axehead_GR) // FUNCTION: SHH 0x10999dc0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10999ea0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); if (c.AI_GetTargetCharClass() == 1) { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Player_Start"), TIDStringLiteral("bind_spine4")); } else { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Start"), TIDStringLiteral("bind_spine4")); }) // FUNCTION: SHH 0x10999ec0









	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_End"), TIDStringLiteral("bind_spine4")); c.Damage_Kill();) // FUNCTION: SHH 0x1099a0a0



	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099a1a0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099a1d0
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead) // FUNCTION: SHH 0x1099a1f0

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Axehead_GR)
