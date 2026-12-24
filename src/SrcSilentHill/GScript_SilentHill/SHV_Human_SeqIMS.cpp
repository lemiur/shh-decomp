// SHV_Human_SeqIMS.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "IWoundManager.h"
#include "ICameraAnim.h"
#include "AIBrain.h"
#include "SHV_ScriptMessage.h"
#include "StdMathTrig.h"
// Declared ahead of its definition in retail: its .bss order shows it (the Xbox 360 build agrees). The form is inferred.
namespace seq_Sentinel_Struggle_Fail_namespace { struct seq_Sentinel_Struggle_Fail; }








// Stands still in the knife idle, fully committed, while the character uses an interactive mesh. Nothing in the
// sequence itself leads on.
short sq_idx_IMS_Idle;
SCRIPT_SEQUENCE(seq_IMS_Idle, char_script_Human, "IMS_Idle", sq_idx_IMS_Idle) // FUNCTION: SHH 0x10b13090

SCRIPT_SEQUENCE_INIT(seq_IMS_Idle) // FUNCTION: SHH 0x10b130e0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Idle) // FUNCTION: SHH 0x10b13130
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b131b0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b131d0
SCRIPT_SEQUENCE_TICK(seq_IMS_Idle, char_script_Human) // FUNCTION: SHH 0x10b131f0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Idle)








// Pulls a lever, with its own camera path. The character is immune to hits until the clip ends, then returns to
// normal behaviour.
short sq_idx_Lever_Pull;
SCRIPT_SEQUENCE(seq_Lever_Pull, char_script_Human, "Lever_Pull", sq_idx_Lever_Pull) // FUNCTION: SHH 0x10b13220

SCRIPT_SEQUENCE_INIT(seq_Lever_Pull) // FUNCTION: SHH 0x10b13270
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_lever_pull";

SCRIPT_SEQUENCE_EVENTS(seq_Lever_Pull) // FUNCTION: SHH 0x10b132a0
	SCRIPT_SEQUENCE_EVENT(seq_Lever_Pull, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b13360
	SCRIPT_SEQUENCE_EVENT(seq_Lever_Pull, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.AnimCam_StandardPlay(c.CAM_ims_alx_lever_pull_cam, 0.5f, 0.5f, true, ITP_SLOWFASTSLOW, true);) // FUNCTION: SHH 0x10b13380



	SCRIPT_SEQUENCE_EVENT(seq_Lever_Pull, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.ClearImmunity(0);) // FUNCTION: SHH 0x10b133f0
	SCRIPT_SEQUENCE_EVENT(seq_Lever_Pull, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b13420
SCRIPT_SEQUENCE_TICK(seq_Lever_Pull, char_script_Human) // FUNCTION: SHH 0x10b13440

SCRIPT_SEQUENCE_INSTANCE(seq_Lever_Pull)

// Pulls the electric lever, immune to hits until the clip ends, then returns to normal behaviour. A random
// camera path plays, but only if the character's stalk target is Alex.
short sq_idx_Electric_Lever_Pull;
SCRIPT_SEQUENCE(seq_Electric_Lever_Pull, char_script_Human, "Electric_Lever_Pull", sq_idx_Electric_Lever_Pull) // FUNCTION: SHH 0x10b13470

SCRIPT_SEQUENCE_INIT(seq_Electric_Lever_Pull) // FUNCTION: SHH 0x10b134c0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_ElecLever_Pull";

SCRIPT_SEQUENCE_EVENTS(seq_Electric_Lever_Pull) // FUNCTION: SHH 0x10b134f0
	SCRIPT_SEQUENCE_EVENT(seq_Electric_Lever_Pull, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b135b0
	SCRIPT_SEQUENCE_EVENT(seq_Electric_Lever_Pull, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.AnimCam_RandomPlay(c.IMS_ALX_ElecLever_Pull_cam, 0.5f, 0.5f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x10b135d0



	SCRIPT_SEQUENCE_EVENT(seq_Electric_Lever_Pull, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.ClearImmunity(0);) // FUNCTION: SHH 0x10b13640
	SCRIPT_SEQUENCE_EVENT(seq_Electric_Lever_Pull, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b13670
SCRIPT_SEQUENCE_TICK(seq_Electric_Lever_Pull, char_script_Human) // FUNCTION: SHH 0x10b13690

SCRIPT_SEQUENCE_INSTANCE(seq_Electric_Lever_Pull)

// Takes hold of a valve and hides the held weapon at once, then asks the valve for its "Turn" state.
short sq_idx_ValveTurn_In;
SCRIPT_SEQUENCE(seq_ValveTurn_In, char_script_Human, "ValveTurn_In", sq_idx_ValveTurn_In) // FUNCTION: SHH 0x10b136c0

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_In) // FUNCTION: SHH 0x10b13710
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_valve_turn_in";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_In) // FUNCTION: SHH 0x10b13740
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b13800
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_FadeDown(-1.0f);

		c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b13820
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b13860









	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b13890
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_In, char_script_Human) // FUNCTION: SHH 0x10b138b0

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_In)

// Tries to turn a valve that is stuck: the turning clip gets slower and slower up to frame 75. The interaction
// is then broken off and ValveTurn_Out follows.
short sq_idx_ValveTurn_Stuck;
SCRIPT_SEQUENCE(seq_ValveTurn_Stuck, char_script_Human, "ValveTurn_Stuck", sq_idx_ValveTurn_Stuck) // FUNCTION: SHH 0x10b138e0

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_Stuck) // FUNCTION: SHH 0x10b13930
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_Stuck) // FUNCTION: SHH 0x10b13960

	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Stuck, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b13a20
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Stuck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10b13a40
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Stuck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.IMS_Interrupt();
		c.Blend(sq_idx_ValveTurn_Out, 0, 10, false);) // FUNCTION: SHH 0x10b13a60
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Stuck, char_script_Human, TFrameRangeCondition condition(0, 75, -1), ) // FUNCTION: SHH 0x10b13aa0
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_Stuck, char_script_Human) // FUNCTION: SHH 0x10b13ac0
	c.Anim_SetSpeed((1.0f - ((float)c.Anim_GetTick(0) * 0.01f)), 0);

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_Stuck)

// Waits with the hands on the valve. The light attack command starts the turn; the dodge command, or 15 seconds
// of waiting, lets go through ValveTurn_Out.
short sq_idx_ValveTurn_Idle;
SCRIPT_SEQUENCE(seq_ValveTurn_Idle, char_script_Human, "ValveTurn_Idle", sq_idx_ValveTurn_Idle) // FUNCTION: SHH 0x10b13b30

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_Idle) // FUNCTION: SHH 0x10b13b80
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_valve_turn_idle";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_Idle) // FUNCTION: SHH 0x10b13bc0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b13c60
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0;) // FUNCTION: SHH 0x10b13c80


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b13cb0
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_Idle, char_script_Human) // FUNCTION: SHH 0x10b13cd0
	c.tTimeInIMSTimer++; if (c.tTimeInIMSTimer.time > 15.0f) { c.IMS_Interrupt(); c.Blend(sq_idx_ValveTurn_Out, 0, 10, false); } if (c.gbCommand_WasOn(5, 5, 0, 2)) { c.IMS_SwitchState("Turn", "attachmentPoint1", false); } else { if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_Interrupt(); c.Blend(sq_idx_ValveTurn_Out, 0, 10, false); } }















SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_Idle)

// First part of turning a valve, with the opening sound of the gate in the sewer and lair maps. A "OneRotate"
// valve is finished after it. Others go on to HandSwitch1, unless the dodge command lets go first.
short sq_idx_ValveTurn_Rotate;
SCRIPT_SEQUENCE(seq_ValveTurn_Rotate, char_script_Human, "ValveTurn_Rotate", sq_idx_ValveTurn_Rotate) // FUNCTION: SHH 0x10b13db0

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_Rotate) // FUNCTION: SHH 0x10b13e00
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_Rotate) // FUNCTION: SHH 0x10b13e30

	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b13ef0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.IsMap("m06_SGTown3b")) { c.SoundStop(c.sfxSewer_Door_Close); c.SoundPlay(c.sfxSewer_Door_Open, 1.0f); } else { if (c.IsMap("m14_lair")) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } }) // FUNCTION: SHH 0x10b13f10











	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if ((c.IMS_TypeName() == TIDStringLiteral("OneRotate"))) { c.IMS_SwitchState("OutNew", "attachmentPoint1", false); c.Inventory_FadeUp(-1.0f); c.BlendFromCommittedState(-1, -1); } else { c.IMS_SwitchState("HandSwitch1", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b13fb0









	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate, char_script_Human, TFrameRangeCondition condition(0, 130, -1), ) // FUNCTION: SHH 0x10b14100
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_Rotate, char_script_Human) // FUNCTION: SHH 0x10b14120
	if (c.IMS_TypeName() != TIDStringLiteral("OneRotate"))
	{
		if (c.gbCommand_WasOn(6, 0, 0, 2))
		{
			c.IMS_Interrupt();
			c.Blend(sq_idx_ValveTurn_Out, 0, 10, false);
		}
	}

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_Rotate)

// Moves the hands around the valve after the first turn, then asks the valve for "Turn2". The dodge command
// lets go.
short sq_idx_ValveTurn_HandSwitch1;
SCRIPT_SEQUENCE(seq_ValveTurn_HandSwitch1, char_script_Human, "ValveTurn_HandSwitch1", sq_idx_ValveTurn_HandSwitch1) // FUNCTION: SHH 0x10b14270

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_HandSwitch1) // FUNCTION: SHH 0x10b142c0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_HandSwitch1) // FUNCTION: SHH 0x10b142f0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_HandSwitch1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b143b0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_HandSwitch1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b143d0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_HandSwitch1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn2", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b143f0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_HandSwitch1, char_script_Human, TFrameRangeCondition condition(130, 248, -1), ) // FUNCTION: SHH 0x10b14420
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_HandSwitch1, char_script_Human) // FUNCTION: SHH 0x10b14440
	if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_Interrupt(); c.Blend(sq_idx_ValveTurn_Out, 0, 10, false); }





SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_HandSwitch1)


// Second part of turning a valve, then on to the second change of hands. The dodge command lets go.
short sq_idx_ValveTurn_Rotate2;
SCRIPT_SEQUENCE(seq_ValveTurn_Rotate2, char_script_Human, "ValveTurn_Rotate2", sq_idx_ValveTurn_Rotate2) // FUNCTION: SHH 0x10b144a0

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_Rotate2) // FUNCTION: SHH 0x10b144f0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_Rotate2) // FUNCTION: SHH 0x10b14520
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b145c0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("HandSwitch2", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b145e0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate2, char_script_Human, TFrameRangeCondition condition(248, 380, -1), ) // FUNCTION: SHH 0x10b14610
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_Rotate2, char_script_Human) // FUNCTION: SHH 0x10b14630
	if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_Interrupt(); c.Blend(sq_idx_ValveTurn_Out, 0, 10, false); }






SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_Rotate2)

// Moves the hands around the valve after the second turn, then asks the valve for "Turn3". The dodge command
// lets go.
short sq_idx_ValveTurn_HandSwitch2;
SCRIPT_SEQUENCE(seq_ValveTurn_HandSwitch2, char_script_Human, "ValveTurn_HandSwitch2", sq_idx_ValveTurn_HandSwitch2) // FUNCTION: SHH 0x10b14690

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_HandSwitch2) // FUNCTION: SHH 0x10b146e0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_HandSwitch2) // FUNCTION: SHH 0x10b14710
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_HandSwitch2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b147d0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_HandSwitch2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b147f0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_HandSwitch2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn3", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b14810


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_HandSwitch2, char_script_Human, TFrameRangeCondition condition(420, -1, -1), ) // FUNCTION: SHH 0x10b14840
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_HandSwitch2, char_script_Human) // FUNCTION: SHH 0x10b14860
	if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_Interrupt(); c.Blend(sq_idx_ValveTurn_Out, 0, 10, false); }






SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_HandSwitch2)

// Third and last part of turning a valve; reuses the frames of the first. A "CrankRotate" valve is then held
// open; from any other the character lets go. The dodge command lets go early.
short sq_idx_ValveTurn_Rotate3;
SCRIPT_SEQUENCE(seq_ValveTurn_Rotate3, char_script_Human, "ValveTurn_Rotate3", sq_idx_ValveTurn_Rotate3) // FUNCTION: SHH 0x10b148c0

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_Rotate3) // FUNCTION: SHH 0x10b14910
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_Rotate3) // FUNCTION: SHH 0x10b14940
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b14a80
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if ((c.IMS_TypeName() != TIDStringLiteral("CrankRotate"))) { c.IMS_SwitchState("OutNew", "attachmentPoint1", false); c.Blend(sq_idx_ValveTurn_Out, 0, 10, false); } else { c.IMS_SwitchState("HoldOpen", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b14aa0








	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate3, char_script_Human, TFrameRangeCondition condition(0, 65, -1), ) // FUNCTION: SHH 0x10b14be0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate3, char_script_Human, TFrameRangeCondition condition(66, 66, 0), ) // FUNCTION: SHH 0x10b14c00
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate3, char_script_Human, TFrameRangeCondition condition(67, 130, -1), ) // FUNCTION: SHH 0x10b14c20
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_Rotate3, char_script_Human) // FUNCTION: SHH 0x10b14c40
	if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_Interrupt(); c.Blend(sq_idx_ValveTurn_Out, 0, 10, false); }





SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_Rotate3)

// Holds the valve open for up to 15 seconds, moving very slowly backward through the turning clip. Lets go
// through ValveTurn_Out earlier if the valve reaches its "OutNew" state.
short sq_idx_ValveTurn_Hold_Open;
SCRIPT_SEQUENCE(seq_ValveTurn_Hold_Open, char_script_Human, "ValveTurn_Hold_Open", sq_idx_ValveTurn_Hold_Open) // FUNCTION: SHH 0x10b14ca0

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_Hold_Open) // FUNCTION: SHH 0x10b14cf0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Valve_Turn";
	m_speed = 0.01f;

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_Hold_Open) // FUNCTION: SHH 0x10b14d30
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Hold_Open, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b14e10
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0.0f;) // FUNCTION: SHH 0x10b14e30


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.IMS_SwitchState("OutNew", "attachmentPoint1", false);



		c.Blend(sq_idx_ValveTurn_Out, 0, 10, false);) // FUNCTION: SHH 0x10b14e60
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.IsMap("m06_SGTown3b")) { c.SoundStop(c.sfxSewer_Door_Open); c.SoundPlay(c.sfxSewer_Door_Close, 1.0f); } else { if (c.IsMap("m14_lair")) { c.SoundStop(c.sfxLair_Gate_Open); c.SoundPlay(c.sfxLair_Gate_Close, 1.0f); } } c.tTimeInIMSTimer = 0.0f;) // FUNCTION: SHH 0x10b14ea0










	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Hold_Open, char_script_Human, TFrameRangeCondition condition(130, 115, -1), ) // FUNCTION: SHH 0x10b14f50
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_Hold_Open, char_script_Human) // FUNCTION: SHH 0x10b14f70
	c.tTimeInIMSTimer++;
	if (c.tTimeInIMSTimer.time > 15.0f)
	{
		c.IMS_SwitchState("OutNew", "attachmentPoint1", false);
		c.Blend(sq_idx_ValveTurn_Out, 0, 10, false);
	}
	if ((c.IMS_StateName() == TIDStringLiteral("OutNew")))
	{
		c.Blend(sq_idx_ValveTurn_Out, 0, 10, false);
	}


SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_Hold_Open)

// Lets go of the valve, ends the interaction and brings the held weapon back. Plays the closing sound of the
// gate in the sewer and lair maps.
short sq_idx_ValveTurn_Out;
SCRIPT_SEQUENCE(seq_ValveTurn_Out, char_script_Human, "ValveTurn_Out", sq_idx_ValveTurn_Out) // FUNCTION: SHH 0x10b150f0

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_Out) // FUNCTION: SHH 0x10b15140
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_valve_turn_out";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_Out) // FUNCTION: SHH 0x10b15170
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b15250
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.IsMap("m06_SGTown3b")) { c.SoundStop(c.sfxSewer_Door_Open); c.SoundPlay(c.sfxSewer_Door_Close, 1.0f); } else { if (c.IsMap("m14_lair")) { c.SoundStop(c.sfxLair_Gate_Open); c.SoundPlay(c.sfxLair_Gate_Close, 1.0f); } } if ((c.IMS_TypeName() == TIDStringLiteral("Nightmaredoor"))) { c.AnimCam_StandardPlay(c.IMS_NMD_Out_CAM, 0.0f, 0.0f, false, ITP_NONE, true); } c.IMS_ClearIMS();) // FUNCTION: SHH 0x10b15270

















	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b15420


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_FadeUp(-1.0f);

		c.AnimCam_Stop();) // FUNCTION: SHH 0x10b15450
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Out, char_script_Human, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x10b15480
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_Out, char_script_Human) // FUNCTION: SHH 0x10b154a0

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_Out)

// Turns the valve of the nightmare door in one go, with a camera path of its own, then asks the valve for its
// "OutNew" state.
short sq_idx_ValveTurn_NightmareDoor;
SCRIPT_SEQUENCE(seq_ValveTurn_NightmareDoor, char_script_Human, "ValveTurn_NightmareDoor", sq_idx_ValveTurn_NightmareDoor) // FUNCTION: SHH 0x10b154d0

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_NightmareDoor) // FUNCTION: SHH 0x10b15520
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_NightmareDoor) // FUNCTION: SHH 0x10b15550
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_NightmareDoor, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b15610
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_NightmareDoor, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_NMD_Turn_CAM, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b15630


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_NightmareDoor, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("OutNew", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b15670



	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_NightmareDoor, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b156a0
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_NightmareDoor, char_script_Human) // FUNCTION: SHH 0x10b156c0






SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_NightmareDoor)

// Takes hold of a crank that is turned by pressing a button repeatedly. The Sheriff, and any user of a
// "OneRotate" or "NightmareDoor" valve, starts turning at once; others wait in the idle first.
short sq_idx_ValveTurnMash_In;
SCRIPT_SEQUENCE(seq_ValveTurnMash_In, char_script_Human, "ValveTurnMash_In", sq_idx_ValveTurnMash_In) // FUNCTION: SHH 0x10b156f0

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_In) // FUNCTION: SHH 0x10b15740
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_in";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_In) // FUNCTION: SHH 0x10b15770
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b15830
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_FadeDown(-1.0f);
		c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b15850
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.GetCharacterClass(0) == 3 || c.IMS_TypeName() == TIDStringLiteral("OneRotate") || c.IMS_TypeName() == TIDStringLiteral("NightmareDoor")) { c.IMS_SwitchState("Turn", "attachmentPoint1", false); } else { c.IMS_SwitchState("Idle", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b15890








	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b15b40
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_In, char_script_Human) // FUNCTION: SHH 0x10b15b60


SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_In)

// Waits at the crank with the button prompt. Two presses start the turn, but the counter is not cleared on
// entry, so presses from earlier use count too. Dodge or 15 seconds of waiting leads to ValveTurnMash_Out.
short sq_idx_ValveTurnMash_Idle;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Idle, char_script_Human, "ValveTurnMash_Idle", sq_idx_ValveTurnMash_Idle) // FUNCTION: SHH 0x10b15b90

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Idle) // FUNCTION: SHH 0x10b15be0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_idle";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Idle) // FUNCTION: SHH 0x10b15c20
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b15ce0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0; c.DisplayButtonPressPrompt(true, 0);) // FUNCTION: SHH 0x10b15d00



	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b15d40


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b15d70
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Idle, char_script_Human) // FUNCTION: SHH 0x10b15d90
	c.tTimeInIMSTimer++;
	if (c.tTimeInIMSTimer.time > 15.0f)
	{
		c.IMS_Interrupt();
		c.Blend(sq_idx_ValveTurnMash_Out, 0, 10, false);
	}
	if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2))
	{
		c.iButtonPressCounter = c.iButtonPressCounter + 1;
	}
	if (c.iButtonPressCounter >= 2)
	{
		c.IMS_SwitchState("Turn", "attachmentPoint1", false);
	}
	if (c.gbCommand_WasOn(6, 5, 0, 2))
	{
		c.IMS_Interrupt();
		c.Blend(sq_idx_ValveTurnMash_Out, 0, 10, false);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Idle)

























// First turn of the crank. Repeated presses of the light attack button speed it up; without them it slows to a
// stop and runs back (ValveTurnMash_RotateReverse). A "OneRotate" valve is finished after it, others go on to
// the second turn. The dodge command lets go.
short sq_idx_ValveTurnMash_Rotate;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Rotate, char_script_Human, "ValveTurnMash_Rotate", sq_idx_ValveTurnMash_Rotate) // FUNCTION: SHH 0x10b15e80

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Rotate) // FUNCTION: SHH 0x10b15ed0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Rotate) // FUNCTION: SHH 0x10b15f00

	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b15fe0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_MeshAnimation("ims_crankvalve_turn", false, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.DisplayButtonPressPrompt(true, 0); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankB); c.SoundPlay(c.sfxSewer_Door_CrankF, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } }) // FUNCTION: SHH 0x10b16000




	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b16270


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if ((c.IMS_TypeName() == TIDStringLiteral("OneRotate"))) { c.DisplayButtonPressPrompt(false, -1); c.IMS_SwitchState("Out", "attachmentPoint1", false); c.BlendFromCommittedState(-1, -1); } else { c.IMS_SwitchState("Turn2", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b162a0









	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b163e0
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Rotate, char_script_Human) // FUNCTION: SHH 0x10b16400
	c.Valve_TurnStruggle();

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Rotate)

// Second turn of the crank, driven by repeated button presses like the first. Runs back through
// ValveTurnMash_Rotate2Reverse if they stop, or goes on to the third turn.
short sq_idx_ValveTurnMash_Rotate2;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Rotate2, char_script_Human, "ValveTurnMash_Rotate2", sq_idx_ValveTurnMash_Rotate2) // FUNCTION: SHH 0x10b16430

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Rotate2) // FUNCTION: SHH 0x10b16480
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Rotate2) // FUNCTION: SHH 0x10b164b0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b16590
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_MeshAnimation("ims_crankvalve_turn", false, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.DisplayButtonPressPrompt(true, 0); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankB); c.SoundPlay(c.sfxSewer_Door_CrankF, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } }) // FUNCTION: SHH 0x10b165b0




	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b16820


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn3", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b16850


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b16880
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Rotate2, char_script_Human) // FUNCTION: SHH 0x10b168a0
	c.Valve_TurnStruggle();

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Rotate2)

// Third turn of the crank, driven by repeated button presses. A "CrankRotate" valve is held open afterwards;
// from any other the character lets go through ValveTurnMash_Out.
short sq_idx_ValveTurnMash_Rotate3;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Rotate3, char_script_Human, "ValveTurnMash_Rotate3", sq_idx_ValveTurnMash_Rotate3) // FUNCTION: SHH 0x10b168d0

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Rotate3) // FUNCTION: SHH 0x10b16920
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Rotate3) // FUNCTION: SHH 0x10b16950
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b16a30
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_MeshAnimation("ims_crankvalve_turn", false, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.DisplayButtonPressPrompt(true, 0); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankB); c.SoundPlay(c.sfxSewer_Door_CrankF, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } }) // FUNCTION: SHH 0x10b16a50




	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b16cc0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if ((c.IMS_TypeName() != TIDStringLiteral("CrankRotate"))) { c.DisplayButtonPressPrompt(false, -1); c.IMS_SwitchState("Out", "attachmentPoint1", false); c.Blend(sq_idx_ValveTurnMash_Out, 0, 10, false); } else { c.IMS_SwitchState("HoldOpen", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b16cf0









	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b16e40
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Rotate3, char_script_Human) // FUNCTION: SHH 0x10b16e60
	c.Valve_TurnStruggle();

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Rotate3)

// The crank runs back through its first turn when the button presses stop. Pressing again slows it and turns it
// forward; if it gets back to the start, the character lets go through ValveTurnMash_Out_Early.
short sq_idx_ValveTurnMash_RotateReverse;
SCRIPT_SEQUENCE(seq_ValveTurnMash_RotateReverse, char_script_Human, "ValveTurnMash_RotateReverse", sq_idx_ValveTurnMash_RotateReverse) // FUNCTION: SHH 0x10b16e90

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_RotateReverse) // FUNCTION: SHH 0x10b16ee0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_RotateReverse) // FUNCTION: SHH 0x10b16f10

	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_RotateReverse, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b170e0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_RotateReverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_MeshAnimation("ims_crankvalve_turn", true, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.iButtonPressCounter = 0; c.DisplayButtonPressPrompt(true, 0); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankF); c.SoundPlay(c.sfxSewer_Door_CrankB, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Open); c.SoundPlay(c.sfxLair_Gate_Close, 1.0f); } }) // FUNCTION: SHH 0x10b17100





	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_RotateReverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b17380


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_RotateReverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.DisplayButtonPressPrompt(false, -1);
		c.IMS_SwitchState("OutEarly", "attachmentPoint1", false);

		c.Blend(sq_idx_ValveTurnMash_Out_Early, 0, 10, false);) // FUNCTION: SHH 0x10b173b0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_RotateReverse, char_script_Human, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x10b17400
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_RotateReverse, char_script_Human, TFrameRangeCondition condition(0, 0, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b17420

	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_RotateReverse, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10b17450
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_RotateReverse, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10b17470
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_RotateReverse, char_script_Human) // FUNCTION: SHH 0x10b17490
	c.Valve_TurnStruggleReverse();

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_RotateReverse)

// The crank runs back through its second turn, then on into the first (ValveTurnMash_RotateReverse), unless new
// button presses stop it and turn it forward again.
short sq_idx_ValveTurnMash_Rotate2Reverse;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Rotate2Reverse, char_script_Human, "ValveTurnMash_Rotate2Reverse", sq_idx_ValveTurnMash_Rotate2Reverse) // FUNCTION: SHH 0x10b174c0

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Rotate2Reverse) // FUNCTION: SHH 0x10b17510
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Rotate2Reverse) // FUNCTION: SHH 0x10b17540
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2Reverse, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b17620
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2Reverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_MeshAnimation("ims_crankvalve_turn", true, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.DisplayButtonPressPrompt(true, 0); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankF); c.SoundPlay(c.sfxSewer_Door_CrankB, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Open); c.SoundPlay(c.sfxLair_Gate_Close, 1.0f); } }) // FUNCTION: SHH 0x10b17640




	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2Reverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b178b0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2Reverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("TurnReverse", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b178e0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2Reverse, char_script_Human, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x10b17910
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Rotate2Reverse, char_script_Human) // FUNCTION: SHH 0x10b17930
	c.Valve_TurnStruggleReverse();

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Rotate2Reverse)

// The crank runs back through its third turn, then on into the second (ValveTurnMash_Rotate2Reverse), unless
// new button presses stop it and turn it forward again.
short sq_idx_ValveTurnMash_Rotate3Reverse;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Rotate3Reverse, char_script_Human, "ValveTurnMash_Rotate3Reverse", sq_idx_ValveTurnMash_Rotate3Reverse) // FUNCTION: SHH 0x10b17960

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Rotate3Reverse) // FUNCTION: SHH 0x10b179b0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Rotate3Reverse) // FUNCTION: SHH 0x10b179e0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3Reverse, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b17ac0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3Reverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_MeshAnimation("ims_crankvalve_turn", true, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.DisplayButtonPressPrompt(true, 0); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankF); c.SoundPlay(c.sfxSewer_Door_CrankB, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Open); c.SoundPlay(c.sfxLair_Gate_Close, 1.0f); } }) // FUNCTION: SHH 0x10b17ae0




	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3Reverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b17d50


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3Reverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn2Reverse", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b17d80


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3Reverse, char_script_Human, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x10b17db0
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Rotate3Reverse, char_script_Human) // FUNCTION: SHH 0x10b17dd0
	c.Valve_TurnStruggleReverse();

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Rotate3Reverse)

// Holds the fully turned crank for up to 15 seconds, or until the valve reaches its "Out" state. Then breaks
// off the interaction and lets go through ValveTurnMash_Out_Early.
short sq_idx_ValveTurnMash_Hold_Open;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Hold_Open, char_script_Human, "ValveTurnMash_Hold_Open", sq_idx_ValveTurnMash_Hold_Open) // FUNCTION: SHH 0x10b17e00

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Hold_Open) // FUNCTION: SHH 0x10b17e50
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ims_alx_crankvalve_hold";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Hold_Open) // FUNCTION: SHH 0x10b17ea0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Hold_Open, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b17f60
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0.0f; c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b17f80



	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tTimeInIMSTimer = 0.0f;) // FUNCTION: SHH 0x10b17fc0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Hold_Open, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b17ff0
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Hold_Open, char_script_Human) // FUNCTION: SHH 0x10b18010
	c.tTimeInIMSTimer++;
	if (c.tTimeInIMSTimer.time > 15.0f)
	{
		c.IMS_Interrupt();
		c.Blend(sq_idx_ValveTurnMash_Out_Early, 0, 10, false);
	}
	if ((c.IMS_StateName() == TIDStringLiteral("Out")))
	{
		c.IMS_Interrupt();
		c.Blend(sq_idx_ValveTurnMash_Out_Early, 0, 10, false);
	}


SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Hold_Open)


// Lets go of the crank, ends the interaction and brings the held weapon back. Then returns to normal behaviour.
short sq_idx_ValveTurnMash_Out;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Out, char_script_Human, "ValveTurnMash_Out", sq_idx_ValveTurnMash_Out) // FUNCTION: SHH 0x10b18190

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Out) // FUNCTION: SHH 0x10b181e0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_out";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Out) // FUNCTION: SHH 0x10b18210
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b182f0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); if ((c.IMS_TypeName() == TIDStringLiteral("Nightmaredoor"))) { c.AnimCam_StandardPlay(c.IMS_NMD_Out_CAM, 0.0f, 0.0f, false, ITP_NONE, true); } c.IMS_ClearIMS();) // FUNCTION: SHH 0x10b18310








	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b18450


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_FadeUp(-1.0f);

		c.AnimCam_Stop();) // FUNCTION: SHH 0x10b18480
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b184b0
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Out, char_script_Human) // FUNCTION: SHH 0x10b184d0

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Out)

// Lets go of the crank after it has run back or was held open. Same clip as ValveTurnMash_Out, but it does not
// end the interaction itself.
short sq_idx_ValveTurnMash_Out_Early;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Out_Early, char_script_Human, "ValveTurnMash_Out_Early", sq_idx_ValveTurnMash_Out_Early) // FUNCTION: SHH 0x10b18500

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Out_Early) // FUNCTION: SHH 0x10b18550
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_out";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Out_Early) // FUNCTION: SHH 0x10b18580
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b18660
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b18680



	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b186b0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_FadeUp(-1.0f);

		c.AnimCam_Stop();) // FUNCTION: SHH 0x10b186e0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b18710
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Out_Early, char_script_Human) // FUNCTION: SHH 0x10b18730

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Out_Early)






// Takes hold of a weak wall, with a camera path chosen at random. Then shows the button prompt and waits in the
// idle.
short sq_idx_WallTearDown_In;
SCRIPT_SEQUENCE(seq_WallTearDown_In, char_script_Human, "WallTearDown_In", sq_idx_WallTearDown_In) // FUNCTION: SHH 0x10b18760

SCRIPT_SEQUENCE_INIT(seq_WallTearDown_In) // FUNCTION: SHH 0x10b187b0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_WeakWall_In";

SCRIPT_SEQUENCE_EVENTS(seq_WallTearDown_In) // FUNCTION: SHH 0x10b187e0
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b188a0
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.nLastCameraPath = c.AnimCam_RandomPlay(c.ims_alx_weakwall_in_cam, 0.0f, 0.0f, false, ITP_SLOWFASTSLOW, true); c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b188c0



	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Hud_TriggerStrugglePrompt(5);

		c.IMS_SwitchState("Idle", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b18910
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b18950
SCRIPT_SEQUENCE_TICK(seq_WallTearDown_In, char_script_Human) // FUNCTION: SHH 0x10b18970

SCRIPT_SEQUENCE_INSTANCE(seq_WallTearDown_In)

// Waits with the hands on the weak wall. The light attack command starts a tug; the dodge command, or 15
// seconds of waiting, lets go.
short sq_idx_WallTearDown_Idle;
SCRIPT_SEQUENCE(seq_WallTearDown_Idle, char_script_Human, "WallTearDown_Idle", sq_idx_WallTearDown_Idle) // FUNCTION: SHH 0x10b189a0

SCRIPT_SEQUENCE_INIT(seq_WallTearDown_Idle) // FUNCTION: SHH 0x10b189f0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_WeakWall_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_WallTearDown_Idle) // FUNCTION: SHH 0x10b18a30
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b18af0
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0; c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ims_alx_weakwall_idle_cam, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, true); c.AnimCam_SetLooping(true);) // FUNCTION: SHH 0x10b18b10




	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		if (!c.IMS_IsUsingIMS(0)) c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b18b80





	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b18bb0
SCRIPT_SEQUENCE_TICK(seq_WallTearDown_Idle, char_script_Human) // FUNCTION: SHH 0x10b18bd0
	c.tTimeInIMSTimer++; if (c.tTimeInIMSTimer.time > 15.0f) { c.IMS_SwitchState("Out", "attachmentPoint1", false); } if (c.gbCommand_WasOn(5, 5, 0, 2)) { c.IMS_SwitchState("Tug", "attachmentPoint1", false); } else { if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_SwitchState("Out", "attachmentPoint1", false); } }










SCRIPT_SEQUENCE_INSTANCE(seq_WallTearDown_Idle)

// One tug at the weak wall. If the light attack button is pressed again by frame 12 it becomes the struggle,
// otherwise it falls back to the idle.
short sq_idx_WallTearDown_Tug;
SCRIPT_SEQUENCE(seq_WallTearDown_Tug, char_script_Human, "WallTearDown_Tug", sq_idx_WallTearDown_Tug) // FUNCTION: SHH 0x10b18c90

SCRIPT_SEQUENCE_INIT(seq_WallTearDown_Tug) // FUNCTION: SHH 0x10b18ce0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_WeakWall_Tug";

SCRIPT_SEQUENCE_EVENTS(seq_WallTearDown_Tug) // FUNCTION: SHH 0x10b18d10
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Tug, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b18e90
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0; c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ims_alx_weakwall_tug_cam, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x10b18eb0



	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		if (!c.IMS_IsUsingIMS(0)) c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b18f10





	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Idle", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b18f40


	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Tug, char_script_Human, TFrameRangeCondition condition(0, 11, -1), ) // FUNCTION: SHH 0x10b18f70
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Tug, char_script_Human, TFrameRangeCondition condition(12, 12, 0), if (c.iButtonPressCounter >= 1) { c.IMS_SwitchState("Struggle", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b18f90



	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Tug, char_script_Human, TFrameRangeCondition condition(13, -1, -1), ) // FUNCTION: SHH 0x10b18fd0
SCRIPT_SEQUENCE_TICK(seq_WallTearDown_Tug, char_script_Human) // FUNCTION: SHH 0x10b18ff0
	if (c.gbCommand_WasOn(5, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }


SCRIPT_SEQUENCE_INSTANCE(seq_WallTearDown_Tug)

// Keeps pulling at the weak wall as long as the light attack button is pressed at least every 15 ticks,
// otherwise it drops back into the tug. At the end the wall breaks.
short sq_idx_WallTearDown_Struggle;
SCRIPT_SEQUENCE(seq_WallTearDown_Struggle, char_script_Human, "WallTearDown_Struggle", sq_idx_WallTearDown_Struggle) // FUNCTION: SHH 0x10b19040

SCRIPT_SEQUENCE_INIT(seq_WallTearDown_Struggle) // FUNCTION: SHH 0x10b19090
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_WeakWall_Struggle";

SCRIPT_SEQUENCE_EVENTS(seq_WallTearDown_Struggle) // FUNCTION: SHH 0x10b190c0
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Struggle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b191a0
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ims_alx_weakwall_struggle_cam, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, true); c.SoundPlay(c.sfxBrick_Struggle, 1.0f);) // FUNCTION: SHH 0x10b191c0



	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (!c.IMS_IsUsingIMS(0)) { c.Hud_UntriggerStrugglePrompt(); } c.SoundStop(c.sfxBrick_Struggle);) // FUNCTION: SHH 0x10b19230








	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Break", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b19280


	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Struggle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b192b0
SCRIPT_SEQUENCE_TICK(seq_WallTearDown_Struggle, char_script_Human) // FUNCTION: SHH 0x10b192d0
	if (c.Sequence_GetTick(0) > 15 && !c.gbCommand_WasOn(5, 15, 0, 2)) { c.Blend(sq_idx_WallTearDown_Tug, 13, 12, false); }


SCRIPT_SEQUENCE_INSTANCE(seq_WallTearDown_Struggle)

// The wall gives way. From here an interruption lets the wall's animation play on to the end instead of
// rewinding it. Then returns to normal behaviour.
short sq_idx_WallTearDown_Break;
SCRIPT_SEQUENCE(seq_WallTearDown_Break, char_script_Human, "WallTearDown_Break", sq_idx_WallTearDown_Break) // FUNCTION: SHH 0x10b19340

SCRIPT_SEQUENCE_INIT(seq_WallTearDown_Break) // FUNCTION: SHH 0x10b19390
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_weakwall_break";

SCRIPT_SEQUENCE_EVENTS(seq_WallTearDown_Break) // FUNCTION: SHH 0x10b193c0
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Break, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b194a0
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Break, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1); c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ims_alx_weakwall_break_cam, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, true); c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b194c0




	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Break, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		if (!c.IMS_IsUsingIMS(0)) c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b19520





	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Break, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b19550


	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Break, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b19580
SCRIPT_SEQUENCE_TICK(seq_WallTearDown_Break, char_script_Human) // FUNCTION: SHH 0x10b195a0

SCRIPT_SEQUENCE_INSTANCE(seq_WallTearDown_Break)


// Lets go of the weak wall without breaking it, takes the button prompt away, and returns to normal behaviour.
short sq_idx_WallTearDown_Out;
SCRIPT_SEQUENCE(seq_WallTearDown_Out, char_script_Human, "WallTearDown_Out", sq_idx_WallTearDown_Out) // FUNCTION: SHH 0x10b195d0

SCRIPT_SEQUENCE_INIT(seq_WallTearDown_Out) // FUNCTION: SHH 0x10b19620
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "IMS_ALX_WeakWall_Out";

SCRIPT_SEQUENCE_EVENTS(seq_WallTearDown_Out) // FUNCTION: SHH 0x10b19650
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b19710
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Hud_UntriggerStrugglePrompt(); c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ims_alx_weakwall_out_cam, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, true); c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x10b19730




	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b19790


	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Out, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b197c0
SCRIPT_SEQUENCE_TICK(seq_WallTearDown_Out, char_script_Human) // FUNCTION: SHH 0x10b197e0

SCRIPT_SEQUENCE_INSTANCE(seq_WallTearDown_Out)








// Sets the pipe in place to pry something open, then waits in the idle. An interruption rewinds the mesh from
// here until the pry succeeds.
short sq_idx_PipePry_In;
SCRIPT_SEQUENCE(seq_PipePry_In, char_script_Human, "PipePry_In", sq_idx_PipePry_In) // FUNCTION: SHH 0x10b19810

SCRIPT_SEQUENCE_INIT(seq_PipePry_In) // FUNCTION: SHH 0x10b19860
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Pry_In";

SCRIPT_SEQUENCE_EVENTS(seq_PipePry_In) // FUNCTION: SHH 0x10b19890
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b19950
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(0); c.AnimCam_StandardPlay(c.IMS_ALX_Pry_In_CAM, 0.5f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x10b19970



	SCRIPT_SEQUENCE_EVENT(seq_PipePry_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Idle", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b199c0


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b199f0
SCRIPT_SEQUENCE_TICK(seq_PipePry_In, char_script_Human) // FUNCTION: SHH 0x10b19a10

SCRIPT_SEQUENCE_INSTANCE(seq_PipePry_In)

// Waits with the pipe in place and shows the button prompt. The light attack command starts a tug; the dodge
// command, or 15 seconds of waiting, lets go.
short sq_idx_PipePry_Idle;
SCRIPT_SEQUENCE(seq_PipePry_Idle, char_script_Human, "PipePry_Idle", sq_idx_PipePry_Idle) // FUNCTION: SHH 0x10b19a40

SCRIPT_SEQUENCE_INIT(seq_PipePry_Idle) // FUNCTION: SHH 0x10b19a90
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Pry_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_PipePry_Idle) // FUNCTION: SHH 0x10b19ad0
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b19b90
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0; c.AnimCam_StandardPlay(c.IMS_ALX_Pry_Idle_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true); c.AnimCam_SetLooping(true); c.Hud_TriggerStrugglePrompt(5);) // FUNCTION: SHH 0x10b19bb0





	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b19c20


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b19c40
SCRIPT_SEQUENCE_TICK(seq_PipePry_Idle, char_script_Human) // FUNCTION: SHH 0x10b19c60
	c.tTimeInIMSTimer++; if (c.tTimeInIMSTimer.time > 15.0f) { c.IMS_SwitchState("Out", "attachmentPoint1", false); } if (c.gbCommand_WasOn(5, 5, 0, 2)) { c.IMS_SwitchState("Tug", "attachmentPoint1", false); } else { if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_SwitchState("Out", "attachmentPoint1", false); } }










SCRIPT_SEQUENCE_INSTANCE(seq_PipePry_Idle)

// One tug at the pipe. If the light attack button is pressed during the first 24 frames it becomes the
// struggle, otherwise it falls back to the idle.
short sq_idx_PipePry_Tug;
SCRIPT_SEQUENCE(seq_PipePry_Tug, char_script_Human, "PipePry_Tug", sq_idx_PipePry_Tug) // FUNCTION: SHH 0x10b19d20

SCRIPT_SEQUENCE_INIT(seq_PipePry_Tug) // FUNCTION: SHH 0x10b19d70
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Pry_Tug";

SCRIPT_SEQUENCE_EVENTS(seq_PipePry_Tug) // FUNCTION: SHH 0x10b19da0
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Tug, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b19f20
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Hud_TriggerStrugglePrompt(5); c.iButtonPressCounter = 0; c.AnimCam_StandardPlay(c.IMS_ALX_Pry_Tug_CAM, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b19f40




	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b19f90


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Idle", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b19fb0


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Tug, char_script_Human, TFrameRangeCondition condition(0, 23, -1), ) // FUNCTION: SHH 0x10b19fe0
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Tug, char_script_Human, TFrameRangeCondition condition(24, 24, 0), if (c.iButtonPressCounter >= 1) { c.IMS_SwitchState("Struggle", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b1a000



	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Tug, char_script_Human, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x10b1a040
SCRIPT_SEQUENCE_TICK(seq_PipePry_Tug, char_script_Human) // FUNCTION: SHH 0x10b1a060
	if (c.gbCommand_WasOn(5, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }


SCRIPT_SEQUENCE_INSTANCE(seq_PipePry_Tug)

// Keeps prying as long as the light attack button is pressed at least every 15 ticks, otherwise it drops back
// into the tug. At the end it asks for the "Pry" state.
short sq_idx_PipePry_Struggle;
SCRIPT_SEQUENCE(seq_PipePry_Struggle, char_script_Human, "PipePry_Struggle", sq_idx_PipePry_Struggle) // FUNCTION: SHH 0x10b1a0b0

SCRIPT_SEQUENCE_INIT(seq_PipePry_Struggle) // FUNCTION: SHH 0x10b1a100
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Pry_Struggle";

SCRIPT_SEQUENCE_EVENTS(seq_PipePry_Struggle) // FUNCTION: SHH 0x10b1a130
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Struggle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1a210
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_ALX_Pry_Struggle_CAM, 0.0f, 0.0f, false, ITP_NONE, true); c.Hud_TriggerStrugglePrompt(5);) // FUNCTION: SHH 0x10b1a230



	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b1a280


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Pry", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b1a2a0


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Struggle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1a2d0
SCRIPT_SEQUENCE_TICK(seq_PipePry_Struggle, char_script_Human) // FUNCTION: SHH 0x10b1a2f0
	if (c.Sequence_GetTick(0) > 15 && !c.gbCommand_WasOn(5, 15, 0, 2)) { c.Blend(sq_idx_PipePry_Tug, 25, 12, false); }


SCRIPT_SEQUENCE_INSTANCE(seq_PipePry_Struggle)

// The pry succeeds, with a camera path of its own. From here an interruption lets the mesh play on to the end.
// Then returns to normal behaviour.
short sq_idx_PipePry_Pry;
SCRIPT_SEQUENCE(seq_PipePry_Pry, char_script_Human, "PipePry_Pry", sq_idx_PipePry_Pry) // FUNCTION: SHH 0x10b1a360

SCRIPT_SEQUENCE_INIT(seq_PipePry_Pry) // FUNCTION: SHH 0x10b1a3b0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Pry";

SCRIPT_SEQUENCE_EVENTS(seq_PipePry_Pry) // FUNCTION: SHH 0x10b1a3e0
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Pry, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1a4a0
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Pry, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1); c.AnimCam_StandardPlay(c.IMS_ALX_Pry_CAM, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1a4c0



	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Pry, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b1a510


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Pry, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1a540
SCRIPT_SEQUENCE_TICK(seq_PipePry_Pry, char_script_Human) // FUNCTION: SHH 0x10b1a560

SCRIPT_SEQUENCE_INSTANCE(seq_PipePry_Pry)


// Takes the pipe away without having pried anything open, then returns to normal behaviour.
short sq_idx_PipePry_Out;
SCRIPT_SEQUENCE(seq_PipePry_Out, char_script_Human, "PipePry_Out", sq_idx_PipePry_Out) // FUNCTION: SHH 0x10b1a590

SCRIPT_SEQUENCE_INIT(seq_PipePry_Out) // FUNCTION: SHH 0x10b1a5e0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Pry_Out";

SCRIPT_SEQUENCE_EVENTS(seq_PipePry_Out) // FUNCTION: SHH 0x10b1a610
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1a6d0
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_ALX_Pry_Out_CAM, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1a6f0


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b1a730


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Out, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1a760
SCRIPT_SEQUENCE_TICK(seq_PipePry_Out, char_script_Human) // FUNCTION: SHH 0x10b1a780

SCRIPT_SEQUENCE_INSTANCE(seq_PipePry_Out)








// Stabs into the flesh wall. On a mesh of type "FleshWall" there is blood and a sound at frame 31, then the
// button prompt and the idle; any other type goes straight on to the "Cut" state.
short sq_idx_FleshWall_In;
SCRIPT_SEQUENCE(seq_FleshWall_In, char_script_Human, "FleshWall_In", sq_idx_FleshWall_In) // FUNCTION: SHH 0x10b1a7b0

SCRIPT_SEQUENCE_INIT(seq_FleshWall_In) // FUNCTION: SHH 0x10b1a800
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Fleshwall_In";

SCRIPT_SEQUENCE_EVENTS(seq_FleshWall_In) // FUNCTION: SHH 0x10b1a830
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1a990
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(0); c.AnimCam_StandardPlay(c.ims_alx_fleshwall_in_cam, 0.5f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1a9b0



	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if ((c.IMS_TypeName() != TIDStringLiteral("FleshWall"))) { c.IMS_SwitchState("Cut", "attachmentPoint1", false); } else { c.IMS_SwitchState("Idle", "attachmentPoint1", false); c.Hud_TriggerStrugglePrompt(5); }) // FUNCTION: SHH 0x10b1aa00















	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_In, char_script_Human, TFrameRangeCondition condition(0, 30, -1), ) // FUNCTION: SHH 0x10b1ab40
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_In, char_script_Human, TFrameRangeCondition condition(31, 31, 0), if ((c.IMS_TypeName() == TIDStringLiteral("FleshWall"))) { c.SoundPlay(c.sfxFleshWall_Idle, 1.0f); c.FX_SpawnTransient(c.fxIMSFleshWallIn, TIDStringLiteral("IDS_FX_BLOOD_IMPACT_STAB01")); c.FX_AttachBone(c.fxIMSFleshWallIn, TIDStringLiteral("Attachment_R"), false, 0); c.FX_SendEvent(c.fxIMSFleshWallIn, PEM_TRIGGER); }) // FUNCTION: SHH 0x10b1ab60







	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_In, char_script_Human, TFrameRangeCondition condition(32, -1, -1), ) // FUNCTION: SHH 0x10b1ad20
SCRIPT_SEQUENCE_TICK(seq_FleshWall_In, char_script_Human) // FUNCTION: SHH 0x10b1ad40

SCRIPT_SEQUENCE_INSTANCE(seq_FleshWall_In)

// Waits with the blade in the flesh wall. The light attack command starts a tug; the dodge command, or 15
// seconds of waiting, lets go. A "FleshWall" mesh keeps its idle sound playing.
short sq_idx_FleshWall_Idle;
SCRIPT_SEQUENCE(seq_FleshWall_Idle, char_script_Human, "FleshWall_Idle", sq_idx_FleshWall_Idle) // FUNCTION: SHH 0x10b1ad70

SCRIPT_SEQUENCE_INIT(seq_FleshWall_Idle) // FUNCTION: SHH 0x10b1adc0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Fleshwall_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_FleshWall_Idle) // FUNCTION: SHH 0x10b1ae00
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1aee0
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.ims_alx_fleshwall_idle_cam, 0.0f, 0.0f, false, ITP_NONE, true); c.tTimeInIMSTimer = 0;) // FUNCTION: SHH 0x10b1af00




	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		if (!c.IMS_IsUsingIMS(0)) c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b1af50





	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.AnimCam_StandardPlay(c.ims_alx_fleshwall_idle_cam, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1af80


	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1afc0
SCRIPT_SEQUENCE_TICK(seq_FleshWall_Idle, char_script_Human) // FUNCTION: SHH 0x10b1afe0
	if (c.IMS_TypeName() == TIDStringLiteral("FleshWall"))
	{
		if (!c.SoundIsPlaying(c.sfxFleshWall_Idle))
		{
			c.SoundPlay(c.sfxFleshWall_Idle, 1.0f);
		}
	}
	c.tTimeInIMSTimer++;
	if (c.tTimeInIMSTimer.time > 15.0f)
	{
		c.IMS_SwitchState("Out", "attachmentPoint1", false);
	}
	if (c.gbCommand_WasOn(5, 5, 0, 2))
	{
		c.IMS_SwitchState("Tug", "attachmentPoint1", false);
	}
	else
	{
		if (c.gbCommand_WasOn(6, 5, 0, 2))
		{
			c.IMS_SwitchState("Out", "attachmentPoint1", false);
		}
	}
SCRIPT_SEQUENCE_INSTANCE(seq_FleshWall_Idle)

// One tug at the flesh wall. If the light attack button is pressed during the first 16 frames it becomes the
// struggle, otherwise it falls back to the idle.
short sq_idx_FleshWall_Tug;
SCRIPT_SEQUENCE(seq_FleshWall_Tug, char_script_Human, "FleshWall_Tug", sq_idx_FleshWall_Tug) // FUNCTION: SHH 0x10b1b1c0

SCRIPT_SEQUENCE_INIT(seq_FleshWall_Tug) // FUNCTION: SHH 0x10b1b210
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Fleshwall_Tug";

SCRIPT_SEQUENCE_EVENTS(seq_FleshWall_Tug) // FUNCTION: SHH 0x10b1b240
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Tug, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1b3c0
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_ALX_FleshWall_Tug_CAM, 0.0f, 0.0f, false, ITP_NONE, true); c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b1b3e0






	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		if (!c.IMS_IsUsingIMS(0)) c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b1b430





	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Idle", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b1b460


	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Tug, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b1b490
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Tug, char_script_Human, TFrameRangeCondition condition(16, 16, 0), if (c.iButtonPressCounter >= 1) { c.IMS_SwitchState("Struggle", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b1b4b0



	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Tug, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10b1b4f0
SCRIPT_SEQUENCE_TICK(seq_FleshWall_Tug, char_script_Human) // FUNCTION: SHH 0x10b1b510
	if (c.gbCommand_WasOn(5, 0, 0, 2))
	{
		c.iButtonPressCounter = c.iButtonPressCounter + 1;
	}
	if (c.IMS_TypeName() == TIDStringLiteral("FleshWall"))
	{
		if (!c.SoundIsPlaying(c.sfxFleshWall_Idle))
		{
			c.SoundPlay(c.sfxFleshWall_Idle, 1.0f);
		}
	}
SCRIPT_SEQUENCE_INSTANCE(seq_FleshWall_Tug)

// Keeps cutting at the flesh wall as long as the light attack button is pressed at least every 15 ticks,
// otherwise it drops back into the tug. At the end it asks for the "Cut" state.
short sq_idx_FleshWall_Struggle;
SCRIPT_SEQUENCE(seq_FleshWall_Struggle, char_script_Human, "FleshWall_Struggle", sq_idx_FleshWall_Struggle) // FUNCTION: SHH 0x10b1b680

SCRIPT_SEQUENCE_INIT(seq_FleshWall_Struggle) // FUNCTION: SHH 0x10b1b6d0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Fleshwall_Struggle";

SCRIPT_SEQUENCE_EVENTS(seq_FleshWall_Struggle) // FUNCTION: SHH 0x10b1b700
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Struggle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1b7e0
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_ALX_FleshWall_Struggle_CAM, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1b800




	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		if (!c.IMS_IsUsingIMS(0)) c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b1b840





	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.SoundStop(c.sfxFleshWall_Idle); c.IMS_SwitchState("Cut", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b1b870




	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Struggle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1b8b0
SCRIPT_SEQUENCE_TICK(seq_FleshWall_Struggle, char_script_Human) // FUNCTION: SHH 0x10b1b8d0
	if (c.Sequence_GetTick(0) > 15 && !c.gbCommand_WasOn(5, 15, 0, 2))
	{
		c.Blend(sq_idx_FleshWall_Tug, 17, 12, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_FleshWall_Struggle)

// Cuts through the flesh wall while immune to hits, then returns to normal behaviour. On a mesh of type
// "FleshWall" blood sprays out, and at frame 14 it leaves a mark on the character.
short sq_idx_FleshWall_Cut;
SCRIPT_SEQUENCE(seq_FleshWall_Cut, char_script_Human, "FleshWall_Cut", sq_idx_FleshWall_Cut) // FUNCTION: SHH 0x10b1b940

SCRIPT_SEQUENCE_INIT(seq_FleshWall_Cut) // FUNCTION: SHH 0x10b1b990
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Fleshwall_Cut";

SCRIPT_SEQUENCE_EVENTS(seq_FleshWall_Cut) // FUNCTION: SHH 0x10b1b9c0
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Cut, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1bb40
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Cut, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.Hud_UntriggerStrugglePrompt(); c.AnimCam_StandardPlay(c.ims_alx_fleshwall_cut_cam, 0.0f, 0.0f, false, ITP_NONE, true); c.IMS_SetInterruptionMode(1); if ((c.IMS_TypeName() == TIDStringLiteral("FleshWall"))) { c.FX_SpawnTransient(c.fxIMSFleshWallCut, TIDStringLiteral("IDS_FX_BLOOD_TEAR01")); c.FX_AttachBone(c.fxIMSFleshWallCut, TIDStringLiteral("Attachment_R"), false, 0); c.FX_SendEvent(c.fxIMSFleshWallCut, PEM_TRIGGER); }) // FUNCTION: SHH 0x10b1bb60















	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Cut, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b1bd60


	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Cut, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b1bd80


	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Cut, char_script_Human, TFrameRangeCondition condition(0, 13, -1), ) // FUNCTION: SHH 0x10b1bdb0
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Cut, char_script_Human, TFrameRangeCondition condition(14, 14, 0), if (c.IMS_TypeName() == TIDStringLiteral("FleshWall")) { c.FX_SendEvent(c.fxIMSFleshWallCut, PEM_FINISH); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("FleshWallCut"), TIDStringLiteral("bind_spine4")); }) // FUNCTION: SHH 0x10b1bdd0





	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Cut, char_script_Human, TFrameRangeCondition condition(15, -1, -1), ) // FUNCTION: SHH 0x10b1bfa0
SCRIPT_SEQUENCE_TICK(seq_FleshWall_Cut, char_script_Human) // FUNCTION: SHH 0x10b1bfc0

SCRIPT_SEQUENCE_INSTANCE(seq_FleshWall_Cut)

// Pulls the blade out of the flesh wall without cutting it, then returns to normal behaviour. On a "FleshWall"
// mesh there is blood at frame 20 and the idle sound stops.
short sq_idx_FleshWall_Out;
SCRIPT_SEQUENCE(seq_FleshWall_Out, char_script_Human, "FleshWall_Out", sq_idx_FleshWall_Out) // FUNCTION: SHH 0x10b1bff0

SCRIPT_SEQUENCE_INIT(seq_FleshWall_Out) // FUNCTION: SHH 0x10b1c040
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Fleshwall_Out";

SCRIPT_SEQUENCE_EVENTS(seq_FleshWall_Out) // FUNCTION: SHH 0x10b1c070
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1c1d0
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Hud_UntriggerStrugglePrompt(); c.AnimCam_StandardPlay(c.ims_alx_fleshwall_out_cam, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1c1f0





	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b1c240


	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Out, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b1c270
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Out, char_script_Human, TFrameRangeCondition condition(20, 20, 0), if ((c.IMS_TypeName() == TIDStringLiteral("FleshWall"))) { c.SoundStop(c.sfxFleshWall_Idle); c.FX_SpawnTransient(c.fxIMSFleshWallOut, TIDStringLiteral("IDS_FX_BLOOD_REMOVE01")); c.FX_AttachBone(c.fxIMSFleshWallOut, TIDStringLiteral("Attachment_R"), false, 0); c.FX_SendEvent(c.fxIMSFleshWallOut, PEM_TRIGGER); }) // FUNCTION: SHH 0x10b1c290







	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Out, char_script_Human, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x10b1c450
SCRIPT_SEQUENCE_TICK(seq_FleshWall_Out, char_script_Human) // FUNCTION: SHH 0x10b1c470

SCRIPT_SEQUENCE_INSTANCE(seq_FleshWall_Out)








// First axe swing at a boarded door, then on to AxeWallSmashIdle1. If broken off before the hit at frame 56 the
// boards rewind, after it their animation plays on to the end.
short sq_idx_AxeWallSmash1;
SCRIPT_SEQUENCE(seq_AxeWallSmash1, char_script_Human, "AxeWallSmash1", sq_idx_AxeWallSmash1) // FUNCTION: SHH 0x10b1c4a0

SCRIPT_SEQUENCE_INIT(seq_AxeWallSmash1) // FUNCTION: SHH 0x10b1c4f0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_BoardedDoor_Swing1";

SCRIPT_SEQUENCE_EVENTS(seq_AxeWallSmash1) // FUNCTION: SHH 0x10b1c520
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1c730
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(0); c.AnimCam_StandardPlay(c.IMS_BoardedDoor_Swing1_Cam, 0.5f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1c750



	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Idle1", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b1c7a0


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash1, char_script_Human, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10b1c7d0
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash1, char_script_Human, TFrameRangeCondition condition(36, 36, 0), c.PlayDialogLine("EJP", 0, false, false, 0);) // FUNCTION: SHH 0x10b1c7f0

	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash1, char_script_Human, TFrameRangeCondition condition(37, 55, -1), ) // FUNCTION: SHH 0x10b1c820
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash1, char_script_Human, TFrameRangeCondition condition(56, 56, 0), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x10b1c840

	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash1, char_script_Human, TFrameRangeCondition condition(57, -1, -1), ) // FUNCTION: SHH 0x10b1c860
SCRIPT_SEQUENCE_TICK(seq_AxeWallSmash1, char_script_Human) // FUNCTION: SHH 0x10b1c880

SCRIPT_SEQUENCE_INSTANCE(seq_AxeWallSmash1)

// Waits for the second swing at the boarded door and shows the "hack" message. The light attack command swings;
// the dodge command, or 15 seconds of waiting, leaves with the door set to go on from swing 2.
short sq_idx_AxeWallSmashIdle1;
SCRIPT_SEQUENCE(seq_AxeWallSmashIdle1, char_script_Human, "AxeWallSmashIdle1", sq_idx_AxeWallSmashIdle1) // FUNCTION: SHH 0x10b1c8b0

SCRIPT_SEQUENCE_INIT(seq_AxeWallSmashIdle1) // FUNCTION: SHH 0x10b1c900
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ims_alx_boardeddoor_idle";

SCRIPT_SEQUENCE_EVENTS(seq_AxeWallSmashIdle1) // FUNCTION: SHH 0x10b1c940
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1ca20
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0; c.AnimCam_StandardPlay(c.IMS_BoardedDoor_Idle_Cam, 0.0f, 0.0f, false, ITP_NONE, true); c.Hud_TriggerTextMessage(TIDStringLiteral("IDS_HACK_EQUIPPED"), -1.0f); c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b1ca40





	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerTextMessage(TIDStringLiteral("IDS_HACK_EQUIPPED"));) // FUNCTION: SHH 0x10b1cb20


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.AnimCam_PlayLast(); }) // FUNCTION: SHH 0x10b1cbb0


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle1, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1cc00
SCRIPT_SEQUENCE_TICK(seq_AxeWallSmashIdle1, char_script_Human) // FUNCTION: SHH 0x10b1cc20
	c.tTimeInIMSTimer++; if (c.tTimeInIMSTimer.time > 15.0f) { c.IMS_Change("Swing2", 0, false); c.BlendFromCommittedState(-1, -1); } if (c.gbCommand_WasOn(5, 5, 0, 2)) { c.IMS_SwitchState("Swing2", "attachmentPoint1", false); } else { if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_Change("Swing2", 0, false); c.BlendFromCommittedState(-1, -1); } }














SCRIPT_SEQUENCE_INSTANCE(seq_AxeWallSmashIdle1)

// Second axe swing at a boarded door, then on to AxeWallSmashIdle2. From frame 61 an interruption no longer
// rewinds the boards.
short sq_idx_AxeWallSmash2;
SCRIPT_SEQUENCE(seq_AxeWallSmash2, char_script_Human, "AxeWallSmash2", sq_idx_AxeWallSmash2) // FUNCTION: SHH 0x10b1ccf0

SCRIPT_SEQUENCE_INIT(seq_AxeWallSmash2) // FUNCTION: SHH 0x10b1cd40
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_BoardedDoor_Swing2";

SCRIPT_SEQUENCE_EVENTS(seq_AxeWallSmash2) // FUNCTION: SHH 0x10b1cd70
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1cf80
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_BoardedDoor_Swing2_Cam, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1cfa0


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Idle2", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b1cfe0


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash2, char_script_Human, TFrameRangeCondition condition(0, 40, -1), ) // FUNCTION: SHH 0x10b1d010
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash2, char_script_Human, TFrameRangeCondition condition(41, 41, 0), c.PlayDialogLine("EJP", 0, false, false, 0);) // FUNCTION: SHH 0x10b1d030

	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash2, char_script_Human, TFrameRangeCondition condition(42, 60, -1), ) // FUNCTION: SHH 0x10b1d060
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash2, char_script_Human, TFrameRangeCondition condition(61, 61, 0), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x10b1d080

	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash2, char_script_Human, TFrameRangeCondition condition(62, -1, -1), ) // FUNCTION: SHH 0x10b1d0a0
SCRIPT_SEQUENCE_TICK(seq_AxeWallSmash2, char_script_Human) // FUNCTION: SHH 0x10b1d0c0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeWallSmash2)

// Waits for the third swing at the boarded door and shows the "hack" message. The light attack command swings;
// the dodge command, or 15 seconds of waiting, leaves with the door set to go on from swing 3.
short sq_idx_AxeWallSmashIdle2;
SCRIPT_SEQUENCE(seq_AxeWallSmashIdle2, char_script_Human, "AxeWallSmashIdle2", sq_idx_AxeWallSmashIdle2) // FUNCTION: SHH 0x10b1d0f0

SCRIPT_SEQUENCE_INIT(seq_AxeWallSmashIdle2) // FUNCTION: SHH 0x10b1d140
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ims_alx_boardeddoor_idle";

SCRIPT_SEQUENCE_EVENTS(seq_AxeWallSmashIdle2) // FUNCTION: SHH 0x10b1d180
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1d260
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0; c.AnimCam_StandardPlay(c.IMS_BoardedDoor_Idle_Cam, 0.0f, 0.0f, false, ITP_NONE, true); c.Hud_TriggerTextMessage(TIDStringLiteral("IDS_HACK_EQUIPPED"), -1.0f); c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b1d280





	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerTextMessage(TIDStringLiteral("IDS_HACK_EQUIPPED"));) // FUNCTION: SHH 0x10b1d360


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.AnimCam_PlayLast(); }) // FUNCTION: SHH 0x10b1d3f0


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle2, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1d440
SCRIPT_SEQUENCE_TICK(seq_AxeWallSmashIdle2, char_script_Human) // FUNCTION: SHH 0x10b1d460
	c.tTimeInIMSTimer++; if (c.tTimeInIMSTimer.time > 15.0f) { c.IMS_Change("Swing3", 0, false); c.BlendFromCommittedState(-1, -1); } if (c.gbCommand_WasOn(5, 5, 0, 2)) { c.IMS_SwitchState("Swing3", "attachmentPoint1", false); } else { if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_Change("Swing3", 0, false); c.BlendFromCommittedState(-1, -1); } }















SCRIPT_SEQUENCE_INSTANCE(seq_AxeWallSmashIdle2)

// Third and last axe swing at a boarded door, then back to normal behaviour. From frame 61 an interruption no
// longer rewinds the boards.
short sq_idx_AxeWallSmash3;
SCRIPT_SEQUENCE(seq_AxeWallSmash3, char_script_Human, "AxeWallSmash3", sq_idx_AxeWallSmash3) // FUNCTION: SHH 0x10b1d530

SCRIPT_SEQUENCE_INIT(seq_AxeWallSmash3) // FUNCTION: SHH 0x10b1d580
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_BoardedDoor_Swing3";

SCRIPT_SEQUENCE_EVENTS(seq_AxeWallSmash3) // FUNCTION: SHH 0x10b1d5b0
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1d7c0
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_BoardedDoor_Swing3_Cam, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1d7e0


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b1d820


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash3, char_script_Human, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x10b1d850
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash3, char_script_Human, TFrameRangeCondition condition(40, 40, 0), c.PlayDialogLine("EJP", 0, false, false, 0);) // FUNCTION: SHH 0x10b1d870

	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash3, char_script_Human, TFrameRangeCondition condition(41, 60, -1), ) // FUNCTION: SHH 0x10b1d8a0
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash3, char_script_Human, TFrameRangeCondition condition(61, 61, 0), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x10b1d8c0

	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash3, char_script_Human, TFrameRangeCondition condition(62, -1, -1), ) // FUNCTION: SHH 0x10b1d8e0
SCRIPT_SEQUENCE_TICK(seq_AxeWallSmash3, char_script_Human) // FUNCTION: SHH 0x10b1d900

SCRIPT_SEQUENCE_INSTANCE(seq_AxeWallSmash3)


// Plays the boarded door idle once with its camera, then returns to normal behaviour.
short sq_idx_AxeWallSmashOut;
SCRIPT_SEQUENCE(seq_AxeWallSmashOut, char_script_Human, "AxeWallSmashOut", sq_idx_AxeWallSmashOut) // FUNCTION: SHH 0x10b1d930

SCRIPT_SEQUENCE_INIT(seq_AxeWallSmashOut) // FUNCTION: SHH 0x10b1d980
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_boardeddoor_idle";

SCRIPT_SEQUENCE_EVENTS(seq_AxeWallSmashOut) // FUNCTION: SHH 0x10b1d9b0
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashOut, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1da70
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashOut, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_BoardedDoor_Idle_Cam, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1da90


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashOut, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b1dad0


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashOut, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1db00
SCRIPT_SEQUENCE_TICK(seq_AxeWallSmashOut, char_script_Human) // FUNCTION: SHH 0x10b1db20

SCRIPT_SEQUENCE_INSTANCE(seq_AxeWallSmashOut)












// Reaches into the hole for the rabbit doll with the held weapon hidden, then goes on to the struggle. The
// camera path ignores collision.
short sq_idx_HoleStruggle_In;
SCRIPT_SEQUENCE(seq_HoleStruggle_In, char_script_Human, "HoleStruggle_In", sq_idx_HoleStruggle_In) // FUNCTION: SHH 0x10b1db50

SCRIPT_SEQUENCE_INIT(seq_HoleStruggle_In) // FUNCTION: SHH 0x10b1dba0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_bunnyreach";

SCRIPT_SEQUENCE_EVENTS(seq_HoleStruggle_In) // FUNCTION: SHH 0x10b1dbd0
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1dc90
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_FadeDown(-1.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_hole_reach_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b1dcb0










	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Struggle", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b1de30


	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1de60
SCRIPT_SEQUENCE_TICK(seq_HoleStruggle_In, char_script_Human) // FUNCTION: SHH 0x10b1de80

SCRIPT_SEQUENCE_INSTANCE(seq_HoleStruggle_In)

// Something in the hole holds the arm. The prompt appears at frame 30; from tick 166 on the button must be
// pressed at least every 15 ticks. One gap leads to the "Fail" state at the end, otherwise "Success" follows.
short sq_idx_HoleStruggle_Struggle;
SCRIPT_SEQUENCE(seq_HoleStruggle_Struggle, char_script_Human, "HoleStruggle_Struggle", sq_idx_HoleStruggle_Struggle) // FUNCTION: SHH 0x10b1deb0

SCRIPT_SEQUENCE_INIT(seq_HoleStruggle_Struggle) // FUNCTION: SHH 0x10b1df00
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_struggle";

SCRIPT_SEQUENCE_EVENTS(seq_HoleStruggle_Struggle) // FUNCTION: SHH 0x10b1df30
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Struggle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1e0b0
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bInCoughLayer = false; if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_hole_struggle_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b1e0d0










	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.DisplayButtonPressPrompt(false, -1);

		c.bInCoughLayer = false;) // FUNCTION: SHH 0x10b1e250
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bInCoughLayer) { c.IMS_SwitchState("Fail", "attachmentPoint1", false); } else { c.IMS_SwitchState("Success", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b1e280






	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Struggle, char_script_Human, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x10b1e2d0
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Struggle, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.DisplayButtonPressPrompt(true, -1);) // FUNCTION: SHH 0x10b1e2f0

	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Struggle, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b1e320
SCRIPT_SEQUENCE_TICK(seq_HoleStruggle_Struggle, char_script_Human) // FUNCTION: SHH 0x10b1e340
	int iAnimTick = c.Sequence_GetTick(0);
	switch (iAnimTick)
	{
	case 0:
		c.PlayDialogLine("EJP", 0, false, false, 0);
	case 8:
		c.PlayDialogLine("EHG", 0, false, false, 0);
		c.PlayRumble("FallHeavy", 0.0f, 0.0f, 0.0f, false, 60.0f);
		break;
	case 60:
		c.PlayDialogLine("EHG", 0, false, false, 0);
		c.PlayRumble("FallLite", 0.0f, 0.0f, 0.0f, false, 60.0f);
		break;
	case 160:
		c.PlayDialogLine("EHG", 0, false, false, 0);
		c.PlayRumble("Heartbeat4", 0.0f, 0.0f, 0.0f, false, 60.0f);
		break;
	case 250:
		c.PlayDialogLine("EJP", 0, false, false, 0);
		c.PlayRumble("FallHeavy", 0.0f, 0.0f, 0.0f, false, 60.0f);
		break;
	}
	if (c.Sequence_GetTick(0) > 165 && !c.gbCommand_WasOn(c.iButtonPressID, 15, 0, 2))
	{
		c.bInCoughLayer = true;
		c.DisplayButtonPressPrompt(false, -1);
	}




SCRIPT_SEQUENCE_INSTANCE(seq_HoleStruggle_Struggle)

// Pulls the arm out of the hole with the rabbit doll in hand, then returns to normal behaviour. The doll is
// swapped for the selected weapon when the sequence ends.
short sq_idx_HoleStruggle_Success;
SCRIPT_SEQUENCE(seq_HoleStruggle_Success, char_script_Human, "HoleStruggle_Success", sq_idx_HoleStruggle_Success) // FUNCTION: SHH 0x10b1e620

SCRIPT_SEQUENCE_INIT(seq_HoleStruggle_Success) // FUNCTION: SHH 0x10b1e670
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_strug_bunnysucc";

SCRIPT_SEQUENCE_EVENTS(seq_HoleStruggle_Success) // FUNCTION: SHH 0x10b1e6a0
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Success, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1e820
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Success, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_FadeUp(-1.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_hole_strug_bunnysucc_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); } c.Inventory_EquipID(c.Weapon_GetID("M01_Bunny"), true, 0, 0); c.Inventory_EquipID(c.Weapon_GetID("M01_Bunny"), true, 0, 0);) // FUNCTION: SHH 0x10b1e840














	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Success, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EquipID(c.IV.Selected_PickupID, true, 0, false); c.Inventory_EquipID(c.IV.Selected_PickupID, true, 0, false);) // FUNCTION: SHH 0x10b1ea00




	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Success, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b1ea50


	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Success, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10b1ea80
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Success, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Inventory_PlayAnimation("ims_rby_hole_strug_bunnysucc", c.Weapon_GetID("M01_Bunny"), 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b1eaa0


	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Success, char_script_Human, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x10b1eaf0
SCRIPT_SEQUENCE_TICK(seq_HoleStruggle_Success, char_script_Human) // FUNCTION: SHH 0x10b1eb10

SCRIPT_SEQUENCE_INSTANCE(seq_HoleStruggle_Success)

// Loses the struggle at the hole: the right arm is torn off at frame 19 and the character dies at frame 70. The
// usual death animation is held back.
short sq_idx_HoleStruggle_Fail;
SCRIPT_SEQUENCE(seq_HoleStruggle_Fail, char_script_Human, "HoleStruggle_Fail", sq_idx_HoleStruggle_Fail) // FUNCTION: SHH 0x10b1eb40

SCRIPT_SEQUENCE_INIT(seq_HoleStruggle_Fail) // FUNCTION: SHH 0x10b1eb90
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_strug_fail1";

SCRIPT_SEQUENCE_EVENTS(seq_HoleStruggle_Fail) // FUNCTION: SHH 0x10b1ebc0
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1ee20
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_hole_strug_fail1_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b1ee40









	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b1efb0


	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TFrameRangeCondition condition(0, 0, 0), c.PlayDialogLine("PGH", 0, false, false, 0);) // FUNCTION: SHH 0x10b1efe0

	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TFrameRangeCondition condition(1, 18, -1), ) // FUNCTION: SHH 0x10b1f010
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TFrameRangeCondition condition(19, 19, 0), c.PlayDialogLine("SCM", 0, false, false, 0); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x7000000, TIDStringLiteral("ArmTornOff"), TIDStringLiteral("bind_rightArmRoll1"));) // FUNCTION: SHH 0x10b1f030


	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TFrameRangeCondition condition(20, 69, -1), ) // FUNCTION: SHH 0x10b1f130
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TFrameRangeCondition condition(70, 70, 0),
		c.bDoNotSetDeathAnimation = true;
		c.IMS_ClearIMS();
		c.Damage_Kill();) // FUNCTION: SHH 0x10b1f150
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TFrameRangeCondition condition(71, -1, -1), ) // FUNCTION: SHH 0x10b1f180
SCRIPT_SEQUENCE_TICK(seq_HoleStruggle_Fail, char_script_Human) // FUNCTION: SHH 0x10b1f1a0

SCRIPT_SEQUENCE_INSTANCE(seq_HoleStruggle_Fail)








// Reaches into the Sentinel's hole with the held weapon hidden. If the type is "SentinelSolved" it plays a
// sound and goes on to the "Solved" state, otherwise the struggle follows.
short sq_idx_Sentinel_Struggle_In;
SCRIPT_SEQUENCE(seq_Sentinel_Struggle_In, char_script_Human, "Sentinel_Struggle_In", sq_idx_Sentinel_Struggle_In) // FUNCTION: SHH 0x10b1f1d0

SCRIPT_SEQUENCE_INIT(seq_Sentinel_Struggle_In) // FUNCTION: SHH 0x10b1f220
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_reach";

SCRIPT_SEQUENCE_EVENTS(seq_Sentinel_Struggle_In) // FUNCTION: SHH 0x10b1f250
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1f330
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.IMS_TypeName() == TIDStringLiteral("SentinelSolved")) { c.SoundPlay(c.sfxSentinelSolvedEnter, 1.0f); } c.Inventory_FadeDown(-1.0f); c.IMS_SetInterruptionMode(0); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_Sentinel_reach_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b1f350














	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_FadeUp(-1.0f);) // FUNCTION: SHH 0x10b1f610


	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if ((c.IMS_TypeName() == TIDStringLiteral("SentinelSolved"))) { c.IMS_SwitchState("Solved", "sentinelAttachmentPoint", false); } else { c.IMS_SwitchState("Struggle", "sentinelAttachmentPoint", false); }) // FUNCTION: SHH 0x10b1f640





	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1f770
SCRIPT_SEQUENCE_TICK(seq_Sentinel_Struggle_In, char_script_Human) // FUNCTION: SHH 0x10b1f790

SCRIPT_SEQUENCE_INSTANCE(seq_Sentinel_Struggle_In)

// Struggle with the Sentinel: more than 7 button presses by frame 100, 14 by 200, 20 by 281 or 25 by the end
// win it. Each earlier miss costs up to 25 health but never kills; missing the last leads to "Fail".
short sq_idx_Sentinel_Struggle;
SCRIPT_SEQUENCE(seq_Sentinel_Struggle, char_script_Human, "Sentinel_Struggle", sq_idx_Sentinel_Struggle) // FUNCTION: SHH 0x10b1f7c0

SCRIPT_SEQUENCE_INIT(seq_Sentinel_Struggle) // FUNCTION: SHH 0x10b1f810
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_struggle";
	m_speed = 0.8f;

SCRIPT_SEQUENCE_EVENTS(seq_Sentinel_Struggle) // FUNCTION: SHH 0x10b1f850
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1fbc0
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0; c.IMS_SetInterruptionMode(0); c.Inventory_FadeDown(-1.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_hole_struggle_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b1fbe0












	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxSentinelStruggleLoop); c.Hud_UntriggerTextMessage(TIDStringLiteral("IDS_GURNEY_STRUGGLE")); c.DisplayButtonPressPrompt(false, -1); c.Inventory_FadeUp(-1.0f);) // FUNCTION: SHH 0x10b1fd80





	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.iButtonPressCounter > 25) { c.IMS_SwitchState("Success", "sentinelAttachmentPoint", false); } else { c.IMS_SwitchState("Fail", "sentinelAttachmentPoint", false); }) // FUNCTION: SHH 0x10b1fe40





	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x10b1fe90
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.DisplayButtonPressPrompt(true, -1);) // FUNCTION: SHH 0x10b1feb0

	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(31, 99, -1), ) // FUNCTION: SHH 0x10b1fee0
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(100, 100, 0), if (c.iButtonPressCounter > 7) { c.IMS_SwitchState("Success", "sentinelAttachmentPoint", false); } else { float damage = MMin(25.0f, (float)(c.Health_GetPoints() - 1.0)); c.Damage(damage, 0); }) // FUNCTION: SHH 0x10b1ff00









	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(101, 199, -1), ) // FUNCTION: SHH 0x10b1ff90
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(200, 200, 0), if (c.iButtonPressCounter > 14) { c.IMS_SwitchState("Success", "sentinelAttachmentPoint", false); } else { float damage = MMin(25.0f, (float)(c.Health_GetPoints() - 1.0)); c.Damage(damage, 0); }) // FUNCTION: SHH 0x10b1ffb0









	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(201, 280, -1), ) // FUNCTION: SHH 0x10b20040
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(281, 281, 0), if (c.iButtonPressCounter > 20) { c.IMS_SwitchState("Success", "sentinelAttachmentPoint", false); } else { float damage = MMin(25.0f, (float)(c.Health_GetPoints() - 1.0)); c.Damage(damage, 0); }) // FUNCTION: SHH 0x10b20060










	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(282, -1, -1), ) // FUNCTION: SHH 0x10b200f0
SCRIPT_SEQUENCE_TICK(seq_Sentinel_Struggle, char_script_Human) // FUNCTION: SHH 0x10b20110
	if (!c.SoundIsPlaying(c.sfxSentinelStruggleLoop)) { c.SoundPlay(c.sfxSentinelStruggleLoop, 1.0f); }
	if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter++; }
	int iAnimTick = c.Sequence_GetTick(0);
	switch (iAnimTick)
	{
	case 10: c.PlayRumble("FallHeavy", 0.0f, 0.0f, 0.0f, false, 60.0f); break;
	case 60: c.PlayRumble("FallLite", 0.0f, 0.0f, 0.0f, false, 60.0f); break;
	case 160: c.PlayRumble("Heartbeat4", 0.0f, 0.0f, 0.0f, false, 60.0f); break;
	case 250: c.PlayRumble("FallHeavy", 0.0f, 0.0f, 0.0f, false, 60.0f); break;
	}














SCRIPT_SEQUENCE_INSTANCE(seq_Sentinel_Struggle)


// Pulls the arm free of the Sentinel, then returns to normal behaviour. The held weapon is hidden meanwhile.
short sq_idx_Sentinel_Struggle_Success;
SCRIPT_SEQUENCE(seq_Sentinel_Struggle_Success, char_script_Human, "Sentinel_Struggle_Success", sq_idx_Sentinel_Struggle_Success) // FUNCTION: SHH 0x10b20390

SCRIPT_SEQUENCE_INIT(seq_Sentinel_Struggle_Success) // FUNCTION: SHH 0x10b203e0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_strug_succ";

SCRIPT_SEQUENCE_EVENTS(seq_Sentinel_Struggle_Success) // FUNCTION: SHH 0x10b20410
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Success, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b204f0
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Success, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); c.Inventory_FadeDown(-1.0f); c.IMS_SetInterruptionMode(0); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.ims_alx_hole_strug_succ_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b20510











	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Success, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_FadeUp(-1.0f);) // FUNCTION: SHH 0x10b206b0


	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Success, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b206e0


	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Success, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b20710
SCRIPT_SEQUENCE_TICK(seq_Sentinel_Struggle_Success, char_script_Human) // FUNCTION: SHH 0x10b20730

SCRIPT_SEQUENCE_INSTANCE(seq_Sentinel_Struggle_Success)

// Loses the struggle with the Sentinel: the right arm is torn off at frame 19 and the character dies at frame
// 74, or earlier if the sequence is left before that.
short sq_idx_Sentinel_Struggle_Fail;
SCRIPT_SEQUENCE(seq_Sentinel_Struggle_Fail, char_script_Human, "Sentinel_Struggle_Fail", sq_idx_Sentinel_Struggle_Fail) // FUNCTION: SHH 0x10b20760

SCRIPT_SEQUENCE_INIT(seq_Sentinel_Struggle_Fail) // FUNCTION: SHH 0x10b207b0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_strug_fail1";

SCRIPT_SEQUENCE_EVENTS(seq_Sentinel_Struggle_Fail) // FUNCTION: SHH 0x10b207e0
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b20a40
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.Inventory_FadeDown(-1.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_hole_strug_fail1_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b20a60












	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = true;
		c.IMS_ClearIMS();

		c.Damage_Kill();) // FUNCTION: SHH 0x10b20c10
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TFrameRangeCondition condition(0, 0, 0), c.PlayDialogLine("PGH", 0, false, false, 0);) // FUNCTION: SHH 0x10b20c40

	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TFrameRangeCondition condition(1, 18, -1), ) // FUNCTION: SHH 0x10b20c70
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TFrameRangeCondition condition(19, 19, 0), c.PlayDialogLine("SCM", 0, false, false, 0); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x7000000, TIDStringLiteral("ArmTornOff"), TIDStringLiteral("bind_rightArmRoll1"));) // FUNCTION: SHH 0x10b20c90


	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TFrameRangeCondition condition(20, 73, -1), ) // FUNCTION: SHH 0x10b20d90
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TFrameRangeCondition condition(74, 74, 0),
		c.bDoNotSetDeathAnimation = true;
		c.IMS_ClearIMS();
		c.Damage_Kill();) SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TFrameRangeCondition condition(75, -1, -1), ) // FUNCTION: SHH 0x10b20db0 // FUNCTION: SHH 0x10b20de0
SCRIPT_SEQUENCE_TICK(seq_Sentinel_Struggle_Fail, char_script_Human) // FUNCTION: SHH 0x10b20e00

SCRIPT_SEQUENCE_INSTANCE(seq_Sentinel_Struggle_Fail)

// Activates the Sentinel once it is solved, with the held weapon hidden, then returns to normal behaviour.
short sq_idx_Sentinel_Solved;
SCRIPT_SEQUENCE(seq_Sentinel_Solved, char_script_Human, "Sentinel_Solved", sq_idx_Sentinel_Solved) // FUNCTION: SHH 0x10b20e30

SCRIPT_SEQUENCE_INIT(seq_Sentinel_Solved) // FUNCTION: SHH 0x10b20e80
	m_ScriptBinds.Add(TString("imsBunnyHoleStruggle"));
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_hole_activatesucc";


SCRIPT_SEQUENCE_EVENTS(seq_Sentinel_Solved) // FUNCTION: SHH 0x10b20f10
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Solved, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b20ff0
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Solved, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_FadeDown(-1.0f);) // FUNCTION: SHH 0x10b21010


	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Solved, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_FadeUp(-1.0f);) // FUNCTION: SHH 0x10b21040


	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Solved, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Inventory_FadeUp(-1.0f);

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b21070
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Solved, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b210b0
SCRIPT_SEQUENCE_TICK(seq_Sentinel_Solved, char_script_Human) // FUNCTION: SHH 0x10b210d0

SCRIPT_SEQUENCE_INSTANCE(seq_Sentinel_Solved)







// Reaches into the hole for the key with the held weapon hidden, then goes on to the struggle. The camera path
// ignores collision.
short sq_idx_KeyGrab_In;
SCRIPT_SEQUENCE(seq_KeyGrab_In, char_script_Human, "KeyGrab_In", sq_idx_KeyGrab_In) // FUNCTION: SHH 0x10b21100

SCRIPT_SEQUENCE_INIT(seq_KeyGrab_In) // FUNCTION: SHH 0x10b21150
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_reach";

SCRIPT_SEQUENCE_EVENTS(seq_KeyGrab_In) // FUNCTION: SHH 0x10b21180
	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b21240
	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_FadeDown(-1.0f); c.IMS_SetInterruptionMode(0); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_Sentinel_reach_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b21260











	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Struggle", "AttachmentPoint1", false);) // FUNCTION: SHH 0x10b213f0


	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b21420
SCRIPT_SEQUENCE_TICK(seq_KeyGrab_In, char_script_Human) // FUNCTION: SHH 0x10b21440

SCRIPT_SEQUENCE_INSTANCE(seq_KeyGrab_In)

// Pulls at the key in the hole. No button is asked for and it cannot fail: the "Success" state follows by
// itself.
short sq_idx_KeyGrab_Struggle;
SCRIPT_SEQUENCE(seq_KeyGrab_Struggle, char_script_Human, "KeyGrab_Struggle", sq_idx_KeyGrab_Struggle) // FUNCTION: SHH 0x10b21470

SCRIPT_SEQUENCE_INIT(seq_KeyGrab_Struggle) // FUNCTION: SHH 0x10b214c0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_struggle";
	m_speed = 0.8f;

SCRIPT_SEQUENCE_EVENTS(seq_KeyGrab_Struggle) // FUNCTION: SHH 0x10b21500
	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Struggle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b215c0
	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(0); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_hole_struggle_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b215e0










	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Success", "AttachmentPoint1", false);) // FUNCTION: SHH 0x10b21760


	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Struggle, char_script_Human, TFrameRangeCondition condition(0, 100, -1), ) // FUNCTION: SHH 0x10b21790
SCRIPT_SEQUENCE_TICK(seq_KeyGrab_Struggle, char_script_Human) // FUNCTION: SHH 0x10b217b0
	const int iAnimTick = c.Sequence_GetTick(0);
	switch (iAnimTick)
	{
	case 10:
		c.PlayRumble("FallHeavy", 0.0f, 0.0f, 0.0f, false, 60.0f);
		break;
	case 60:
		c.PlayRumble("FallLite", 0.0f, 0.0f, 0.0f, false, 60.0f);
		break;
	}



SCRIPT_SEQUENCE_INSTANCE(seq_KeyGrab_Struggle)

// Pulls the arm out of the hole with the special key in hand, then returns to normal behaviour. The key is
// swapped for the selected weapon when the sequence ends.
short sq_idx_KeyGrab_Finish;
SCRIPT_SEQUENCE(seq_KeyGrab_Finish, char_script_Human, "KeyGrab_Finish", sq_idx_KeyGrab_Finish) // FUNCTION: SHH 0x10b21860

SCRIPT_SEQUENCE_INIT(seq_KeyGrab_Finish) // FUNCTION: SHH 0x10b218b0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_strug_keysucc";

SCRIPT_SEQUENCE_EVENTS(seq_KeyGrab_Finish) // FUNCTION: SHH 0x10b218e0
	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Finish, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b219c0
	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Finish, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBH", 0, false, false, 0); c.Inventory_FadeUp(-1.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.ims_alx_hole_strug_keysucc_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); } c.Inventory_EquipID(c.Weapon_GetID("M05_SpecialKey"), true, 0, 0); c.Inventory_EquipID(c.Weapon_GetID("M05_SpecialKey"), true, 0, 0);) // FUNCTION: SHH 0x10b219e0














	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Finish, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EquipID(c.IV.Selected_PickupID, true, 0, false); c.Inventory_EquipID(c.IV.Selected_PickupID, true, 0, false);) // FUNCTION: SHH 0x10b21bb0




	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Finish, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b21c00


	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Finish, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b21c30
SCRIPT_SEQUENCE_TICK(seq_KeyGrab_Finish, char_script_Human) // FUNCTION: SHH 0x10b21c50

SCRIPT_SEQUENCE_INSTANCE(seq_KeyGrab_Finish)







// Pushes a heavy object. The character is immune to hits until frame 260; there the interaction is broken off
// and the object's animation plays on to its end.
short sq_idx_Push_Object;
SCRIPT_SEQUENCE(seq_Push_Object, char_script_Human, "Push_Object", sq_idx_Push_Object) // FUNCTION: SHH 0x10b21c80

SCRIPT_SEQUENCE_INIT(seq_Push_Object) // FUNCTION: SHH 0x10b21cd0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_push_4fth_6ft";

SCRIPT_SEQUENCE_EVENTS(seq_Push_Object) // FUNCTION: SHH 0x10b21d00
	SCRIPT_SEQUENCE_EVENT(seq_Push_Object, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b21e60
	SCRIPT_SEQUENCE_EVENT(seq_Push_Object, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.AnimCam_StandardPlay(c.CAM_ims_alx_push_4fth_6ft_cam, 0.5f, 0.0f, false, ITP_SLOWFASTSLOW, true);) // FUNCTION: SHH 0x10b21e80



	SCRIPT_SEQUENCE_EVENT(seq_Push_Object, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b21ee0


	SCRIPT_SEQUENCE_EVENT(seq_Push_Object, char_script_Human, TFrameRangeCondition condition(0, 259, -1), ) // FUNCTION: SHH 0x10b21f10
	SCRIPT_SEQUENCE_EVENT(seq_Push_Object, char_script_Human, TFrameRangeCondition condition(260, 260, 0),
		c.IMS_Interrupt(1);

		c.ClearImmunity(0);) // FUNCTION: SHH 0x10b21f30
	SCRIPT_SEQUENCE_EVENT(seq_Push_Object, char_script_Human, TFrameRangeCondition condition(261, -1, -1), ) // FUNCTION: SHH 0x10b21f60
SCRIPT_SEQUENCE_TICK(seq_Push_Object, char_script_Human) // FUNCTION: SHH 0x10b21f80

SCRIPT_SEQUENCE_INSTANCE(seq_Push_Object)

// Fear reaction at the metal cage, with its own camera path. The character is immune to hits until the clip
// ends. At frame 260 the mesh is told that the character has gone to Knife_Idle.
short sq_idx_MetalCage_FreakOut;
SCRIPT_SEQUENCE(seq_MetalCage_FreakOut, char_script_Human, "MetalCage_FreakOut", sq_idx_MetalCage_FreakOut) // FUNCTION: SHH 0x10b21fb0

SCRIPT_SEQUENCE_INIT(seq_MetalCage_FreakOut) // FUNCTION: SHH 0x10b22000
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_push_fearreact";

SCRIPT_SEQUENCE_EVENTS(seq_MetalCage_FreakOut) // FUNCTION: SHH 0x10b22030
	SCRIPT_SEQUENCE_EVENT(seq_MetalCage_FreakOut, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b22190
	SCRIPT_SEQUENCE_EVENT(seq_MetalCage_FreakOut, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.AnimCam_StandardPlay(c.CAM_ims_alx_push_freakout, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b221b0



	SCRIPT_SEQUENCE_EVENT(seq_MetalCage_FreakOut, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.ClearImmunity(0);) // FUNCTION: SHH 0x10b22210
	SCRIPT_SEQUENCE_EVENT(seq_MetalCage_FreakOut, char_script_Human, TFrameRangeCondition condition(0, 259, -1), ) // FUNCTION: SHH 0x10b22240
	SCRIPT_SEQUENCE_EVENT(seq_MetalCage_FreakOut, char_script_Human, TFrameRangeCondition condition(260, 260, 0), c.IMS_NotifyCharacterTrans("Knife_Idle");) // FUNCTION: SHH 0x10b22260


	SCRIPT_SEQUENCE_EVENT(seq_MetalCage_FreakOut, char_script_Human, TFrameRangeCondition condition(261, -1, -1), ) // FUNCTION: SHH 0x10b22290
SCRIPT_SEQUENCE_TICK(seq_MetalCage_FreakOut, char_script_Human) // FUNCTION: SHH 0x10b222b0

SCRIPT_SEQUENCE_INSTANCE(seq_MetalCage_FreakOut)
















// Opens a door on the left; only the first 35 frames of the clip, stretched over 90 ticks. The player is immune
// to hits meanwhile.
short sq_idx_Door_LoadingLeft;
SCRIPT_SEQUENCE(seq_Door_LoadingLeft, char_script_Human, "Door_LoadingLeft", sq_idx_Door_LoadingLeft) // FUNCTION: SHH 0x10b222e0

SCRIPT_SEQUENCE_INIT(seq_Door_LoadingLeft) // FUNCTION: SHH 0x10b22330
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_Open";

SCRIPT_SEQUENCE_EVENTS(seq_Door_LoadingLeft) // FUNCTION: SHH 0x10b22360
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b22440
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b22460






	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b224d0
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b22500


	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft, char_script_Human, TFrameRangeCondition condition(0, 35, 90), ) // FUNCTION: SHH 0x10b22530
SCRIPT_SEQUENCE_TICK(seq_Door_LoadingLeft, char_script_Human) // FUNCTION: SHH 0x10b22550

SCRIPT_SEQUENCE_INSTANCE(seq_Door_LoadingLeft)


// Opens a door on the right; only the first 35 frames of the clip, stretched over 90 ticks. The player is
// immune to hits meanwhile.
short sq_idx_Door_LoadingRight;
SCRIPT_SEQUENCE(seq_Door_LoadingRight, char_script_Human, "Door_LoadingRight", sq_idx_Door_LoadingRight) // FUNCTION: SHH 0x10b22580

SCRIPT_SEQUENCE_INIT(seq_Door_LoadingRight) // FUNCTION: SHH 0x10b225d0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Open";

SCRIPT_SEQUENCE_EVENTS(seq_Door_LoadingRight) // FUNCTION: SHH 0x10b22600
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b226e0
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b22700






	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b22770
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b227a0


	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight, char_script_Human, TFrameRangeCondition condition(0, 35, 90), ) // FUNCTION: SHH 0x10b227d0
SCRIPT_SEQUENCE_TICK(seq_Door_LoadingRight, char_script_Human) // FUNCTION: SHH 0x10b227f0

SCRIPT_SEQUENCE_INSTANCE(seq_Door_LoadingRight)





// Opens a door on the left. Another tap of the action button by frame 15, or an AI character in a hurry, turns
// it into Door_ShoveOpenLeft if the door has the "shovable" profile. The player is immune to hits meanwhile.
short sq_idx_Door_OpenLeft;
SCRIPT_SEQUENCE(seq_Door_OpenLeft, char_script_Human, "Door_OpenLeft", sq_idx_Door_OpenLeft) // FUNCTION: SHH 0x10b22820

SCRIPT_SEQUENCE_INIT(seq_Door_OpenLeft) // FUNCTION: SHH 0x10b22870
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_Open";

SCRIPT_SEQUENCE_EVENTS(seq_Door_OpenLeft) // FUNCTION: SHH 0x10b228a0
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b22a20
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIMS_ForceDoubleTap = false; if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b22a40






	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bIMS_ForceDoubleTap = false; c.ClearImmunity(0);) // FUNCTION: SHH 0x10b22ab0


	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b22ae0


	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft, char_script_Human, TFrameRangeCondition condition(5, 5, 0), if (c.bActionDoubleTap) { c.bIMS_ForceDoubleTap = true; } c.Command_IgnoreUntilReleased(34);) // FUNCTION: SHH 0x10b22b10





	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft, char_script_Human, TFrameRangeCondition condition(6, 15, 15), if (c.bIMS_ForceDoubleTap || c.bActionDoubleTap || c.gbCommand_WasOn(34, 0, 0, 2)) { if (c.IMS_IsProfile("shovable")) { c.bIMS_DoorShoveOpen = true; c.Blend(sq_idx_Door_ShoveOpenLeft, c.Sequence_GetTick(0), 10, false); c.IMS_SwitchState("Closed", "ATT_INTERACT_FRONT", true); } }) // FUNCTION: SHH 0x10b22b50










	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft, char_script_Human, TFrameRangeCondition condition(16, 70, -1), ) // FUNCTION: SHH 0x10b22bf0
SCRIPT_SEQUENCE_TICK(seq_Door_OpenLeft, char_script_Human) // FUNCTION: SHH 0x10b22c10
	if (c.Sequence_GetTick(0) < 15 && c.bActionDoubleTap) { c.bIMS_ForceDoubleTap = true; }
	if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID())
	{
		if (c.AI_GetBrain().Get_MoveUrgency() == MOVEURGENCY_Run) { c.bIMS_ForceDoubleTap = true; }
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Door_OpenLeft)

// Opens a door on the right. Another tap of the action button by frame 15, or an AI character in a hurry, turns
// it into Door_ShoveOpenRight if the door has the "shovable" profile.
short sq_idx_Door_OpenRight;
SCRIPT_SEQUENCE(seq_Door_OpenRight, char_script_Human, "Door_OpenRight", sq_idx_Door_OpenRight) // FUNCTION: SHH 0x10b22cb0

SCRIPT_SEQUENCE_INIT(seq_Door_OpenRight) // FUNCTION: SHH 0x10b22d00
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Open";

SCRIPT_SEQUENCE_EVENTS(seq_Door_OpenRight) // FUNCTION: SHH 0x10b22d30
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b22eb0
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIMS_ForceDoubleTap = false; if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b22ed0






	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bIMS_ForceDoubleTap = false; c.ClearImmunity(0);) // FUNCTION: SHH 0x10b22f40


	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b22f70


	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight, char_script_Human, TFrameRangeCondition condition(5, 5, 0), if (c.bActionDoubleTap) { c.bIMS_ForceDoubleTap = true; } c.Command_IgnoreUntilReleased(34);) // FUNCTION: SHH 0x10b22fa0





	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight, char_script_Human, TFrameRangeCondition condition(6, 15, 15), if (c.bIMS_ForceDoubleTap || c.bActionDoubleTap || c.gbCommand_WasOn(34, 0, 0, 2)) { if (c.IMS_IsProfile("shovable")) { c.bIMS_DoorShoveOpen = true; c.Blend(sq_idx_Door_ShoveOpenRight, c.Sequence_GetTick(0), 10, false); c.IMS_SwitchState("Closed", "ATT_INTERACT_BACK", true); } }) // FUNCTION: SHH 0x10b22fe0










	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight, char_script_Human, TFrameRangeCondition condition(16, 70, -1), ) // FUNCTION: SHH 0x10b23080
SCRIPT_SEQUENCE_TICK(seq_Door_OpenRight, char_script_Human) // FUNCTION: SHH 0x10b230a0
	if (c.Sequence_GetTick(0) < 15 && c.bActionDoubleTap) { c.bIMS_ForceDoubleTap = true; }
	if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID())
	{
		if (c.AI_GetBrain().Get_MoveUrgency() == MOVEURGENCY_Run) { c.bIMS_ForceDoubleTap = true; }
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Door_OpenRight)

// Tries a door on the left that does not open, then returns to normal behaviour. The player is immune to hits
// meanwhile.
short sq_idx_Door_FailLeft;
SCRIPT_SEQUENCE(seq_Door_FailLeft, char_script_Human, "Door_FailLeft", sq_idx_Door_FailLeft) // FUNCTION: SHH 0x10b23140

SCRIPT_SEQUENCE_INIT(seq_Door_FailLeft) // FUNCTION: SHH 0x10b23190
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_Open_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_Door_FailLeft) // FUNCTION: SHH 0x10b231c0
	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b232a0
	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b232c0





	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b23320


	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b23340


	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft, char_script_Human, TFrameRangeCondition condition(0, 70, -1), ) // FUNCTION: SHH 0x10b23370
SCRIPT_SEQUENCE_TICK(seq_Door_FailLeft, char_script_Human) // FUNCTION: SHH 0x10b23390

SCRIPT_SEQUENCE_INSTANCE(seq_Door_FailLeft)

// Tries a door on the right that does not open, then returns to normal behaviour. The player is immune to hits
// meanwhile.
short sq_idx_Door_FailRight;
SCRIPT_SEQUENCE(seq_Door_FailRight, char_script_Human, "Door_FailRight", sq_idx_Door_FailRight) // FUNCTION: SHH 0x10b233c0

SCRIPT_SEQUENCE_INIT(seq_Door_FailRight) // FUNCTION: SHH 0x10b23410
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Open_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_Door_FailRight) // FUNCTION: SHH 0x10b23440
	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b23520
	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b23540





	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b235a0


	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b235c0


	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight, char_script_Human, TFrameRangeCondition condition(0, 70, -1), ) // FUNCTION: SHH 0x10b235f0
SCRIPT_SEQUENCE_TICK(seq_Door_FailRight, char_script_Human) // FUNCTION: SHH 0x10b23610

SCRIPT_SEQUENCE_INSTANCE(seq_Door_FailRight)







// Pushes open a door on the left; only the first 35 frames of the clip, stretched over 90 ticks. The player is
// immune to hits meanwhile.
short sq_idx_Door_LoadingLeft_Push;
SCRIPT_SEQUENCE(seq_Door_LoadingLeft_Push, char_script_Human, "Door_LoadingLeft_Push", sq_idx_Door_LoadingLeft_Push) // FUNCTION: SHH 0x10b23640

SCRIPT_SEQUENCE_INIT(seq_Door_LoadingLeft_Push) // FUNCTION: SHH 0x10b23690
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_PushOpen";

SCRIPT_SEQUENCE_EVENTS(seq_Door_LoadingLeft_Push) // FUNCTION: SHH 0x10b236c0
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft_Push, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b237a0
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b237c0






	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b23830
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b23860


	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft_Push, char_script_Human, TFrameRangeCondition condition(0, 35, 90), ) // FUNCTION: SHH 0x10b23890
SCRIPT_SEQUENCE_TICK(seq_Door_LoadingLeft_Push, char_script_Human) // FUNCTION: SHH 0x10b238b0

SCRIPT_SEQUENCE_INSTANCE(seq_Door_LoadingLeft_Push)


// Pushes open a door on the right; only the first 35 frames of the clip, stretched over 90 ticks. The player is
// immune to hits meanwhile.
short sq_idx_Door_LoadingRight_Push;
SCRIPT_SEQUENCE(seq_Door_LoadingRight_Push, char_script_Human, "Door_LoadingRight_Push", sq_idx_Door_LoadingRight_Push) // FUNCTION: SHH 0x10b238e0

SCRIPT_SEQUENCE_INIT(seq_Door_LoadingRight_Push) // FUNCTION: SHH 0x10b23930
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_PushOpen";

SCRIPT_SEQUENCE_EVENTS(seq_Door_LoadingRight_Push) // FUNCTION: SHH 0x10b23960
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight_Push, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b23a40
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b23a60






	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b23ad0
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b23b00


	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight_Push, char_script_Human, TFrameRangeCondition condition(0, 35, 90), ) // FUNCTION: SHH 0x10b23b30
SCRIPT_SEQUENCE_TICK(seq_Door_LoadingRight_Push, char_script_Human) // FUNCTION: SHH 0x10b23b50

SCRIPT_SEQUENCE_INSTANCE(seq_Door_LoadingRight_Push)

// Pushes open a door on the left. A second action tap, or a running AI, makes it a shove if it is "shovable".
short sq_idx_Door_OpenLeft_Push;
SCRIPT_SEQUENCE(seq_Door_OpenLeft_Push, char_script_Human, "Door_OpenLeft_Push", sq_idx_Door_OpenLeft_Push) // FUNCTION: SHH 0x10b23b80

SCRIPT_SEQUENCE_INIT(seq_Door_OpenLeft_Push) // FUNCTION: SHH 0x10b23bd0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_PushOpen";

SCRIPT_SEQUENCE_EVENTS(seq_Door_OpenLeft_Push) // FUNCTION: SHH 0x10b23c00
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft_Push, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b23dd0
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIMS_ForceDoubleTap = false; if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b23df0






	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b23e60
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b23e90


	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft_Push, char_script_Human, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10b23ec0
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft_Push, char_script_Human, TFrameRangeCondition condition(5, 5, 0), if (c.bActionDoubleTap) { c.bIMS_ForceDoubleTap = true; } c.Command_IgnoreUntilReleased(34);) // FUNCTION: SHH 0x10b23ee0





	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft_Push, char_script_Human, TFrameRangeCondition condition(6, 15, 15), if (c.bIMS_ForceDoubleTap || c.bActionDoubleTap || c.gbCommand_WasOn(34, 0, 0, 2)) { if (c.IMS_IsProfile("shovable")) { c.bIMS_DoorShoveOpen = true; c.Blend(sq_idx_Door_ShoveOpenLeft, c.Sequence_GetTick(0), 10, false); c.IMS_SwitchState("Closed", "ATT_INTERACT_FRONT", true); } }) // FUNCTION: SHH 0x10b23f20











	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft_Push, char_script_Human, TFrameRangeCondition condition(16, 70, -1), ) // FUNCTION: SHH 0x10b23fc0
SCRIPT_SEQUENCE_TICK(seq_Door_OpenLeft_Push, char_script_Human) // FUNCTION: SHH 0x10b23fe0
	if (c.Sequence_GetTick(0) < 15 && c.bActionDoubleTap) { c.bIMS_ForceDoubleTap = true; }
	if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID())
	{
		if (c.AI_GetBrain().Get_MoveUrgency() == MOVEURGENCY_Run) { c.bIMS_ForceDoubleTap = true; }
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Door_OpenLeft_Push)

// Pushes open a door on the right. A second tap of the action button by frame 15, or an AI character in a
// hurry, turns it into Door_ShoveOpenRight if the door has the "shovable" profile.
short sq_idx_Door_OpenRight_Push;
SCRIPT_SEQUENCE(seq_Door_OpenRight_Push, char_script_Human, "Door_OpenRight_Push", sq_idx_Door_OpenRight_Push) // FUNCTION: SHH 0x10b24080

SCRIPT_SEQUENCE_INIT(seq_Door_OpenRight_Push) // FUNCTION: SHH 0x10b240d0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_PushOpen";

SCRIPT_SEQUENCE_EVENTS(seq_Door_OpenRight_Push) // FUNCTION: SHH 0x10b24100
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight_Push, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b242d0
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIMS_ForceDoubleTap = false; if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b242f0






	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bIMS_ForceDoubleTap = false; c.ClearImmunity(0);) // FUNCTION: SHH 0x10b24360


	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b24390


	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight_Push, char_script_Human, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10b243c0
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight_Push, char_script_Human, TFrameRangeCondition condition(5, 5, 0), if (c.bActionDoubleTap) { c.bIMS_ForceDoubleTap = true; } c.Command_IgnoreUntilReleased(34);) // FUNCTION: SHH 0x10b243e0





	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight_Push, char_script_Human, TFrameRangeCondition condition(6, 15, 15), if (c.bIMS_ForceDoubleTap || c.bActionDoubleTap || c.gbCommand_WasOn(34, 0, 0, 2)) { if (c.IMS_IsProfile("shovable")) { c.bIMS_DoorShoveOpen = true; c.Blend(sq_idx_Door_ShoveOpenRight, c.Sequence_GetTick(0), 10, false); c.IMS_SwitchState("Closed", "ATT_INTERACT_BACK", true); } }) // FUNCTION: SHH 0x10b24420










	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight_Push, char_script_Human, TFrameRangeCondition condition(16, 70, -1), ) // FUNCTION: SHH 0x10b244c0
SCRIPT_SEQUENCE_TICK(seq_Door_OpenRight_Push, char_script_Human) // FUNCTION: SHH 0x10b244e0
	if (c.Sequence_GetTick(0) < 15 && c.bActionDoubleTap) { c.bIMS_ForceDoubleTap = true; }
	if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID())
	{
		if (c.AI_GetBrain().Get_MoveUrgency() == MOVEURGENCY_Run) { c.bIMS_ForceDoubleTap = true; }
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Door_OpenRight_Push)

// Pushes against a door on the left that does not open, then returns to normal behaviour. The player is immune
// to hits meanwhile.
short sq_idx_Door_FailLeft_Push;
SCRIPT_SEQUENCE(seq_Door_FailLeft_Push, char_script_Human, "Door_FailLeft_Push", sq_idx_Door_FailLeft_Push) // FUNCTION: SHH 0x10b24580

SCRIPT_SEQUENCE_INIT(seq_Door_FailLeft_Push) // FUNCTION: SHH 0x10b245d0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_PushoOpen_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_Door_FailLeft_Push) // FUNCTION: SHH 0x10b24600
	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft_Push, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b246e0
	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b24700





	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b24760


	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b24780


	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft_Push, char_script_Human, TFrameRangeCondition condition(0, 70, -1), ) // FUNCTION: SHH 0x10b247b0
SCRIPT_SEQUENCE_TICK(seq_Door_FailLeft_Push, char_script_Human) // FUNCTION: SHH 0x10b247d0

SCRIPT_SEQUENCE_INSTANCE(seq_Door_FailLeft_Push)

// Pushes against a door on the right that does not open, then returns to normal behaviour. The player is immune
// to hits meanwhile.
short sq_idx_Door_FailRight_Push;
SCRIPT_SEQUENCE(seq_Door_FailRight_Push, char_script_Human, "Door_FailRight_Push", sq_idx_Door_FailRight_Push) // FUNCTION: SHH 0x10b24800

SCRIPT_SEQUENCE_INIT(seq_Door_FailRight_Push) // FUNCTION: SHH 0x10b24850
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_PushOpen_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_Door_FailRight_Push) // FUNCTION: SHH 0x10b24880
	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight_Push, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b24960
	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b24980





	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b249e0


	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b24a00


	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight_Push, char_script_Human, TFrameRangeCondition condition(0, 70, -1), ) // FUNCTION: SHH 0x10b24a30
SCRIPT_SEQUENCE_TICK(seq_Door_FailRight_Push, char_script_Human) // FUNCTION: SHH 0x10b24a50

SCRIPT_SEQUENCE_INSTANCE(seq_Door_FailRight_Push)








// Shoves a door on the left open. The player is immune to hits meanwhile. From frame 56 on, moving, turning the
// camera or giving a command such as an attack ends the clip early.
short sq_idx_Door_ShoveOpenLeft;
SCRIPT_SEQUENCE(seq_Door_ShoveOpenLeft, char_script_Human, "Door_ShoveOpenLeft", sq_idx_Door_ShoveOpenLeft) // FUNCTION: SHH 0x10b24a80

SCRIPT_SEQUENCE_INIT(seq_Door_ShoveOpenLeft) // FUNCTION: SHH 0x10b24ad0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_Shove";

SCRIPT_SEQUENCE_EVENTS(seq_Door_ShoveOpenLeft) // FUNCTION: SHH 0x10b24b00
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenLeft, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b24c20
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b24c40





	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.bIMS_DoorShoveOpen = false;) // FUNCTION: SHH 0x10b24ca0
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b24cd0


	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenLeft, char_script_Human, TFrameRangeCondition condition(0, 55, -1), ) // FUNCTION: SHH 0x10b24d00
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenLeft, char_script_Human, TFrameRangeCondition condition(56, 90, -1), if (c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || !(c.replicatedControls.ctrlCameraSpeed <= 0.1f)) { c.BlendFromCommittedState(-1, 15); }) // FUNCTION: SHH 0x10b24d20


SCRIPT_SEQUENCE_TICK(seq_Door_ShoveOpenLeft, char_script_Human) // FUNCTION: SHH 0x10b24e30

SCRIPT_SEQUENCE_INSTANCE(seq_Door_ShoveOpenLeft)

// Shoves a door on the right open. The player is immune to hits meanwhile. From frame 36 on, moving, turning
// the camera or giving a command such as an attack ends the clip early.
short sq_idx_Door_ShoveOpenRight;
SCRIPT_SEQUENCE(seq_Door_ShoveOpenRight, char_script_Human, "Door_ShoveOpenRight", sq_idx_Door_ShoveOpenRight) // FUNCTION: SHH 0x10b24e60

SCRIPT_SEQUENCE_INIT(seq_Door_ShoveOpenRight) // FUNCTION: SHH 0x10b24eb0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Shove";

SCRIPT_SEQUENCE_EVENTS(seq_Door_ShoveOpenRight) // FUNCTION: SHH 0x10b24ee0
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenRight, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b25000
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b25020





	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.bIMS_DoorShoveOpen = false;) // FUNCTION: SHH 0x10b25080
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b250b0


	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenRight, char_script_Human, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10b250e0
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenRight, char_script_Human, TFrameRangeCondition condition(36, 90, -1), if (c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || !(c.replicatedControls.ctrlCameraSpeed <= 0.1f)) { c.BlendFromCommittedState(-1, 15); }) // FUNCTION: SHH 0x10b25100


SCRIPT_SEQUENCE_TICK(seq_Door_ShoveOpenRight, char_script_Human) // FUNCTION: SHH 0x10b25210

SCRIPT_SEQUENCE_INSTANCE(seq_Door_ShoveOpenRight)


// Shoves a door on the left that does not give way, then returns to normal behaviour. The player is immune to
// hits meanwhile.
short sq_idx_Door_ShoveFailLeft;
SCRIPT_SEQUENCE(seq_Door_ShoveFailLeft, char_script_Human, "Door_ShoveFailLeft", sq_idx_Door_ShoveFailLeft) // FUNCTION: SHH 0x10b25240

SCRIPT_SEQUENCE_INIT(seq_Door_ShoveFailLeft) // FUNCTION: SHH 0x10b25290
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_Shove_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_Door_ShoveFailLeft) // FUNCTION: SHH 0x10b252c0
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailLeft, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b253a0
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b253c0





	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b25420


	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b25440


	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailLeft, char_script_Human, TFrameRangeCondition condition(0, 100, -1), ) // FUNCTION: SHH 0x10b25470
SCRIPT_SEQUENCE_TICK(seq_Door_ShoveFailLeft, char_script_Human) // FUNCTION: SHH 0x10b25490

SCRIPT_SEQUENCE_INSTANCE(seq_Door_ShoveFailLeft)

// Shoves a door on the right that does not give way, then returns to normal behaviour. The player is immune to
// hits meanwhile.
short sq_idx_Door_ShoveFailRight;
SCRIPT_SEQUENCE(seq_Door_ShoveFailRight, char_script_Human, "Door_ShoveFailRight", sq_idx_Door_ShoveFailRight) // FUNCTION: SHH 0x10b254c0

SCRIPT_SEQUENCE_INIT(seq_Door_ShoveFailRight) // FUNCTION: SHH 0x10b25510
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Shove_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_Door_ShoveFailRight) // FUNCTION: SHH 0x10b25540
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailRight, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b25620
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b25640





	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b256a0


	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b256c0


	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailRight, char_script_Human, TFrameRangeCondition condition(0, 80, -1), ) // FUNCTION: SHH 0x10b256f0
SCRIPT_SEQUENCE_TICK(seq_Door_ShoveFailRight, char_script_Human) // FUNCTION: SHH 0x10b25710

SCRIPT_SEQUENCE_INSTANCE(seq_Door_ShoveFailRight)


// Opens a door with the dagger, shown through a fixed camera path. The player is immune to hits meanwhile.
short sq_idx_Door_Open_Dagger;
SCRIPT_SEQUENCE(seq_Door_Open_Dagger, char_script_Human, "Door_Open_Dagger", sq_idx_Door_Open_Dagger) // FUNCTION: SHH 0x10b25740

SCRIPT_SEQUENCE_INIT(seq_Door_Open_Dagger) // FUNCTION: SHH 0x10b25790
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Dagger";

SCRIPT_SEQUENCE_EVENTS(seq_Door_Open_Dagger) // FUNCTION: SHH 0x10b257c0
	SCRIPT_SEQUENCE_EVENT(seq_Door_Open_Dagger, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b258a0
	SCRIPT_SEQUENCE_EVENT(seq_Door_Open_Dagger, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.IMS_ALX_Dagger_Cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 1, 0.0f, 0.0f, false, ITP_LINEAR)); c.AnimCam_Play(pathSet); } if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b258c0












	SCRIPT_SEQUENCE_EVENT(seq_Door_Open_Dagger, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b25a30


	SCRIPT_SEQUENCE_EVENT(seq_Door_Open_Dagger, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b25a50


	SCRIPT_SEQUENCE_EVENT(seq_Door_Open_Dagger, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b25a80
SCRIPT_SEQUENCE_TICK(seq_Door_Open_Dagger, char_script_Human) // FUNCTION: SHH 0x10b25aa0

SCRIPT_SEQUENCE_INSTANCE(seq_Door_Open_Dagger)


// Uses the ceremonial dagger in level M13. Same clip, camera path and immunity as Door_Open_Dagger.
short sq_idx_Ceremonial_Dagger_M13;
SCRIPT_SEQUENCE(seq_Ceremonial_Dagger_M13, char_script_Human, "Ceremonial_Dagger_M13", sq_idx_Ceremonial_Dagger_M13) // FUNCTION: SHH 0x10b25ad0

SCRIPT_SEQUENCE_INIT(seq_Ceremonial_Dagger_M13) // FUNCTION: SHH 0x10b25b20
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Dagger";

SCRIPT_SEQUENCE_EVENTS(seq_Ceremonial_Dagger_M13) // FUNCTION: SHH 0x10b25b50
	SCRIPT_SEQUENCE_EVENT(seq_Ceremonial_Dagger_M13, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b25c30
	SCRIPT_SEQUENCE_EVENT(seq_Ceremonial_Dagger_M13, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.IMS_ALX_Dagger_Cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 1, 0.0f, 0.0f, false, ITP_LINEAR)); c.AnimCam_Play(pathSet); } if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b25c50












	SCRIPT_SEQUENCE_EVENT(seq_Ceremonial_Dagger_M13, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b25dc0


	SCRIPT_SEQUENCE_EVENT(seq_Ceremonial_Dagger_M13, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b25de0


	SCRIPT_SEQUENCE_EVENT(seq_Ceremonial_Dagger_M13, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b25e10
SCRIPT_SEQUENCE_TICK(seq_Ceremonial_Dagger_M13, char_script_Human) // FUNCTION: SHH 0x10b25e30

SCRIPT_SEQUENCE_INSTANCE(seq_Ceremonial_Dagger_M13)







// Unlocks a door on the left, with the lock sound at frame 41, then returns to normal behaviour. The player is
// immune to hits meanwhile.
short sq_idx_Door_UnlockLeft;
SCRIPT_SEQUENCE(seq_Door_UnlockLeft, char_script_Human, "Door_UnlockLeft", sq_idx_Door_UnlockLeft) // FUNCTION: SHH 0x10b25e60

SCRIPT_SEQUENCE_INIT(seq_Door_UnlockLeft) // FUNCTION: SHH 0x10b25eb0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_Unlock";

SCRIPT_SEQUENCE_EVENTS(seq_Door_UnlockLeft) // FUNCTION: SHH 0x10b25ee0
	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockLeft, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b26060
	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b26080





	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b260e0


	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b26100


	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockLeft, char_script_Human, TFrameRangeCondition condition(0, 40, -1), ) // FUNCTION: SHH 0x10b26130
	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockLeft, char_script_Human, TFrameRangeCondition condition(41, 41, 0), c.SoundPlay(c.sfxDoorUnlock, 1.0f);) // FUNCTION: SHH 0x10b26150

	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockLeft, char_script_Human, TFrameRangeCondition condition(42, -1, -1), ) // FUNCTION: SHH 0x10b26180
SCRIPT_SEQUENCE_TICK(seq_Door_UnlockLeft, char_script_Human) // FUNCTION: SHH 0x10b261a0

SCRIPT_SEQUENCE_INSTANCE(seq_Door_UnlockLeft)

// Unlocks a door on the right, with the lock sound at frame 41, then returns to normal behaviour. The player is
// immune to hits meanwhile.
short sq_idx_Door_UnlockRight;
SCRIPT_SEQUENCE(seq_Door_UnlockRight, char_script_Human, "Door_UnlockRight", sq_idx_Door_UnlockRight) // FUNCTION: SHH 0x10b261d0

SCRIPT_SEQUENCE_INIT(seq_Door_UnlockRight) // FUNCTION: SHH 0x10b26220
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Unlock";

SCRIPT_SEQUENCE_EVENTS(seq_Door_UnlockRight) // FUNCTION: SHH 0x10b26250
	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockRight, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b263d0
	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b263f0





	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b26450


	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b26470


	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockRight, char_script_Human, TFrameRangeCondition condition(0, 40, -1), ) // FUNCTION: SHH 0x10b264a0
	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockRight, char_script_Human, TFrameRangeCondition condition(41, 41, 0), c.SoundPlay(c.sfxDoorUnlock, 1.0f);) // FUNCTION: SHH 0x10b264c0

	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockRight, char_script_Human, TFrameRangeCondition condition(42, -1, -1), ) // FUNCTION: SHH 0x10b264f0
SCRIPT_SEQUENCE_TICK(seq_Door_UnlockRight, char_script_Human) // FUNCTION: SHH 0x10b26510

SCRIPT_SEQUENCE_INSTANCE(seq_Door_UnlockRight)



// Checks a door on the right and finds it safe, then returns to normal behaviour. The player is immune to hits
// meanwhile.
short sq_idx_Door_CheckRight_Safe;
SCRIPT_SEQUENCE(seq_Door_CheckRight_Safe, char_script_Human, "Door_CheckRight_Safe", sq_idx_Door_CheckRight_Safe) // FUNCTION: SHH 0x10b26540

SCRIPT_SEQUENCE_INIT(seq_Door_CheckRight_Safe) // FUNCTION: SHH 0x10b26590
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Check_Safe";

SCRIPT_SEQUENCE_EVENTS(seq_Door_CheckRight_Safe) // FUNCTION: SHH 0x10b265c0
	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Safe, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b266a0
	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Safe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b266c0





	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Safe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b26720


	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Safe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b26740


	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Safe, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b26770
SCRIPT_SEQUENCE_TICK(seq_Door_CheckRight_Safe, char_script_Human) // FUNCTION: SHH 0x10b26790

SCRIPT_SEQUENCE_INSTANCE(seq_Door_CheckRight_Safe)


// Checks a door on the right and finds it unsafe, then returns to normal behaviour. The player is immune to
// hits meanwhile.
short sq_idx_Door_CheckRight_Unsafe;
SCRIPT_SEQUENCE(seq_Door_CheckRight_Unsafe, char_script_Human, "Door_CheckRight_Unsafe", sq_idx_Door_CheckRight_Unsafe) // FUNCTION: SHH 0x10b267c0

SCRIPT_SEQUENCE_INIT(seq_Door_CheckRight_Unsafe) // FUNCTION: SHH 0x10b26810
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Check_Unsafe";

SCRIPT_SEQUENCE_EVENTS(seq_Door_CheckRight_Unsafe) // FUNCTION: SHH 0x10b26840
	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Unsafe, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b26920
	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Unsafe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b26940





	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Unsafe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b269a0


	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Unsafe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b269c0



	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Unsafe, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b269f0
SCRIPT_SEQUENCE_TICK(seq_Door_CheckRight_Unsafe, char_script_Human) // FUNCTION: SHH 0x10b26a10

SCRIPT_SEQUENCE_INSTANCE(seq_Door_CheckRight_Unsafe)



// Takes hold of a door on the right, then goes on to one of the two hold loops at random. The player is immune
// to hits meanwhile.
short sq_idx_Door_HoldRight_In;
SCRIPT_SEQUENCE(seq_Door_HoldRight_In, char_script_Human, "Door_HoldRight_In", sq_idx_Door_HoldRight_In) // FUNCTION: SHH 0x10b26a40

SCRIPT_SEQUENCE_INIT(seq_Door_HoldRight_In) // FUNCTION: SHH 0x10b26a90
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Hold_In";

SCRIPT_SEQUENCE_EVENTS(seq_Door_HoldRight_In) // FUNCTION: SHH 0x10b26ac0
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b26ba0
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b26bc0





	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b26c20


	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.giRandom(0, 1)) { c.IMS_SwitchState("HoldLoop1", "ATT_INTERACT_BACK", false); } else { c.IMS_SwitchState("HoldLoop2", "ATT_INTERACT_BACK", false); }) // FUNCTION: SHH 0x10b26c40





	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b26c90
SCRIPT_SEQUENCE_TICK(seq_Door_HoldRight_In, char_script_Human) // FUNCTION: SHH 0x10b26cb0

SCRIPT_SEQUENCE_INSTANCE(seq_Door_HoldRight_In)


// First variant of holding the door on the right. Despite the name it plays once, then lets go through the
// "HoldOut" state.
short sq_idx_Door_HoldRight_Loop1;
SCRIPT_SEQUENCE(seq_Door_HoldRight_Loop1, char_script_Human, "Door_HoldRight_Loop1", sq_idx_Door_HoldRight_Loop1) // FUNCTION: SHH 0x10b26ce0

SCRIPT_SEQUENCE_INIT(seq_Door_HoldRight_Loop1) // FUNCTION: SHH 0x10b26d30
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Hold_Loop1";

SCRIPT_SEQUENCE_EVENTS(seq_Door_HoldRight_Loop1) // FUNCTION: SHH 0x10b26d60
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b26e40
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b26e60





	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b26ec0

	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("HoldOut", "ATT_INTERACT_BACK", false);) // FUNCTION: SHH 0x10b26ee0


	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop1, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b26f10
SCRIPT_SEQUENCE_TICK(seq_Door_HoldRight_Loop1, char_script_Human) // FUNCTION: SHH 0x10b26f30

SCRIPT_SEQUENCE_INSTANCE(seq_Door_HoldRight_Loop1)


// Second variant of holding the door on the right. Despite the name it plays once, then lets go through the
// "HoldOut" state.
short sq_idx_Door_HoldRight_Loop2;
SCRIPT_SEQUENCE(seq_Door_HoldRight_Loop2, char_script_Human, "Door_HoldRight_Loop2", sq_idx_Door_HoldRight_Loop2) // FUNCTION: SHH 0x10b26f60

SCRIPT_SEQUENCE_INIT(seq_Door_HoldRight_Loop2) // FUNCTION: SHH 0x10b26fb0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Hold_Loop2";

SCRIPT_SEQUENCE_EVENTS(seq_Door_HoldRight_Loop2) // FUNCTION: SHH 0x10b26fe0
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b270c0
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b270e0





	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b27140

	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("HoldOut", "ATT_INTERACT_BACK", false);) // FUNCTION: SHH 0x10b27160


	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop2, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b27190
SCRIPT_SEQUENCE_TICK(seq_Door_HoldRight_Loop2, char_script_Human) // FUNCTION: SHH 0x10b271b0

SCRIPT_SEQUENCE_INSTANCE(seq_Door_HoldRight_Loop2)


// Lets go of the door on the right. The door then becomes a closed two-way door, and the character returns to
// normal behaviour.
short sq_idx_Door_HoldRight_Out;
SCRIPT_SEQUENCE(seq_Door_HoldRight_Out, char_script_Human, "Door_HoldRight_Out", sq_idx_Door_HoldRight_Out) // FUNCTION: SHH 0x10b271e0

SCRIPT_SEQUENCE_INIT(seq_Door_HoldRight_Out) // FUNCTION: SHH 0x10b27230
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Hold_Out";

SCRIPT_SEQUENCE_EVENTS(seq_Door_HoldRight_Out) // FUNCTION: SHH 0x10b27260
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b27340
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b27360





	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.IMS_Change("Closed", "TwoWayDoor", false);

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b273c0
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b27400


	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Out, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b27420
SCRIPT_SEQUENCE_TICK(seq_Door_HoldRight_Out, char_script_Human) // FUNCTION: SHH 0x10b27440

SCRIPT_SEQUENCE_INSTANCE(seq_Door_HoldRight_Out)


















































































































































































// Opens the door to a boss fight, with its own camera path. The player is immune to hits until the sequence
// ends. The flashlight is only marked as suspended, which has no effect.
short sq_idx_BossDoor_Open;
SCRIPT_SEQUENCE(seq_BossDoor_Open, char_script_Human, "BossDoor_Open", sq_idx_BossDoor_Open) // FUNCTION: SHH 0x10b27470

SCRIPT_SEQUENCE_INIT(seq_BossDoor_Open) // FUNCTION: SHH 0x10b274c0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_Helldoor_ALX_OpenIn";

SCRIPT_SEQUENCE_EVENTS(seq_BossDoor_Open) // FUNCTION: SHH 0x10b274f0
	SCRIPT_SEQUENCE_EVENT(seq_BossDoor_Open, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b275d0
	SCRIPT_SEQUENCE_EVENT(seq_BossDoor_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } c.Flashlight_Suspend(); c.AnimCam_StandardPlay(c.CAM_ims_helldoor_alx_openin_cam, 0.5f, 0.5f, true, ITP_SLOWFASTSLOW, true);) // FUNCTION: SHH 0x10b275f0







	SCRIPT_SEQUENCE_EVENT(seq_BossDoor_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.Flashlight_Release();) // FUNCTION: SHH 0x10b27690
	SCRIPT_SEQUENCE_EVENT(seq_BossDoor_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b276c0


	SCRIPT_SEQUENCE_EVENT(seq_BossDoor_Open, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b276f0
SCRIPT_SEQUENCE_TICK(seq_BossDoor_Open, char_script_Human) // FUNCTION: SHH 0x10b27710

SCRIPT_SEQUENCE_INSTANCE(seq_BossDoor_Open)







// Vaults over an obstacle three feet high, immune to hits. The left leg can hurt others from frame 19 to 31 and
// the right leg from 31 to 43. From frame 60 on, moving or giving a command ends the clip early. The camera
// path is chosen at random.
short sq_idx_Vault_ThreeFeet;
SCRIPT_SEQUENCE(seq_Vault_ThreeFeet, char_script_Human, "Vault_ThreeFeet", sq_idx_Vault_ThreeFeet) // FUNCTION: SHH 0x10b27740

SCRIPT_SEQUENCE_INIT(seq_Vault_ThreeFeet) // FUNCTION: SHH 0x10b27790
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Vault";

SCRIPT_SEQUENCE_EVENTS(seq_Vault_ThreeFeet) // FUNCTION: SHH 0x10b277d0
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b27af0
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.AnimCam_RandomPlay(c.CAM_ims_alx_vault_cam, 0.0f, 0.0f, false, ITP_SLOWFASTSLOW, true); TFloatMessage message(6, 2.0f); c.SendMessageToCamera(6, &message);) // FUNCTION: SHH 0x10b27b10





	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b27ba0


	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b27bd0


	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TFrameRangeCondition condition(0, 18, -1), ) // FUNCTION: SHH 0x10b27bf0
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TFrameRangeCondition condition(19, 19, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftLeg, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true);) // FUNCTION: SHH 0x10b27c10


	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TFrameRangeCondition condition(20, 30, -1), ) // FUNCTION: SHH 0x10b27c50
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TFrameRangeCondition condition(31, 31, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftLeg, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightLeg, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true);) // FUNCTION: SHH 0x10b27c70



	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TFrameRangeCondition condition(32, 42, -1), ) // FUNCTION: SHH 0x10b27ce0
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TFrameRangeCondition condition(43, 43, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightLeg, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false);) // FUNCTION: SHH 0x10b27d00


	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TFrameRangeCondition condition(44, 59, -1), ) // FUNCTION: SHH 0x10b27d40
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TFrameRangeCondition condition(60, 75, -1), if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b27d60


SCRIPT_SEQUENCE_TICK(seq_Vault_ThreeFeet, char_script_Human) // FUNCTION: SHH 0x10b27e50

SCRIPT_SEQUENCE_INSTANCE(seq_Vault_ThreeFeet)

// Vaults through a window three feet high. Like Vault_ThreeFeet, but the camera path depends on the present
// view instead of chance. Immune to hits, and the legs can hurt others on the way.
short sq_idx_Vault_ThreeFeet_Window;
SCRIPT_SEQUENCE(seq_Vault_ThreeFeet_Window, char_script_Human, "Vault_ThreeFeet_Window", sq_idx_Vault_ThreeFeet_Window) // FUNCTION: SHH 0x10b27e80

SCRIPT_SEQUENCE_INIT(seq_Vault_ThreeFeet_Window) // FUNCTION: SHH 0x10b27ed0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);


	m_animName = "IMS_ALX_Vault";

SCRIPT_SEQUENCE_EVENTS(seq_Vault_ThreeFeet_Window) // FUNCTION: SHH 0x10b27f10
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b28230
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.AnimCam_StandardPlay(c.CAM_ims_alx_vault_cam, 0.5f, 0.5f, true, ITP_SLOWFASTSLOW, true);) // FUNCTION: SHH 0x10b28250



	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b282c0


	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b282f0


	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TFrameRangeCondition condition(0, 18, -1), ) // FUNCTION: SHH 0x10b28310
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TFrameRangeCondition condition(19, 19, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftLeg, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true);) // FUNCTION: SHH 0x10b28330


	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TFrameRangeCondition condition(20, 30, -1), ) // FUNCTION: SHH 0x10b28370
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TFrameRangeCondition condition(31, 31, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftLeg, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightLeg, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true);) // FUNCTION: SHH 0x10b28390



	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TFrameRangeCondition condition(32, 42, -1), ) // FUNCTION: SHH 0x10b28400
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TFrameRangeCondition condition(43, 43, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightLeg, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false);) // FUNCTION: SHH 0x10b28420


	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TFrameRangeCondition condition(44, 59, -1), ) // FUNCTION: SHH 0x10b28460
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TFrameRangeCondition condition(60, -1, -1), if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b28480


SCRIPT_SEQUENCE_TICK(seq_Vault_ThreeFeet_Window, char_script_Human) // FUNCTION: SHH 0x10b28570

SCRIPT_SEQUENCE_INSTANCE(seq_Vault_ThreeFeet_Window)








// Jumps over a gap of six feet, immune to hits. From frame 42 on, moving or giving a command ends the clip
// early; with the knife or with empty hands it always ends there.
short sq_idx_GapJump_SixFeet;
SCRIPT_SEQUENCE(seq_GapJump_SixFeet, char_script_Human, "GapJump_SixFeet", sq_idx_GapJump_SixFeet) // FUNCTION: SHH 0x10b285a0

SCRIPT_SEQUENCE_INIT(seq_GapJump_SixFeet) // FUNCTION: SHH 0x10b285f0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Gap_6ft_Jump";

SCRIPT_SEQUENCE_EVENTS(seq_GapJump_SixFeet) // FUNCTION: SHH 0x10b28630
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_SixFeet, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b28800
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_SixFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b28820



	SCRIPT_SEQUENCE_EVENT(seq_GapJump_SixFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b28860


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_SixFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b28890


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_SixFeet, char_script_Human, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10b288b0
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_SixFeet, char_script_Human, TFrameRangeCondition condition(13, 13, 0), int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); }) // FUNCTION: SHH 0x10b288d0

	SCRIPT_SEQUENCE_EVENT(seq_GapJump_SixFeet, char_script_Human, TFrameRangeCondition condition(14, 41, -1), ) // FUNCTION: SHH 0x10b28940
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_SixFeet, char_script_Human, TFrameRangeCondition condition(42, -1, -1), if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.BlendFromCommittedState(-1, -1); } if (c.Item_IsWeaponInHand(2, -1) || !c.Weapon_IsAnythingHeld(-1)) { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b28960




SCRIPT_SEQUENCE_TICK(seq_GapJump_SixFeet, char_script_Human) // FUNCTION: SHH 0x10b28a80

SCRIPT_SEQUENCE_INSTANCE(seq_GapJump_SixFeet)

// Jumps over a gap of twelve feet and just catches the far edge. Immune to hits. The button prompt appears at
// frame 135, then the hanging loop of the side in use follows.
short sq_idx_GapJump_TwelveFeet;
SCRIPT_SEQUENCE(seq_GapJump_TwelveFeet, char_script_Human, "GapJump_TwelveFeet", sq_idx_GapJump_TwelveFeet) // FUNCTION: SHH 0x10b28ab0

SCRIPT_SEQUENCE_INIT(seq_GapJump_TwelveFeet) // FUNCTION: SHH 0x10b28b00
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);
	m_animName = "IMS_ALX_Gap_12ft_jumpland";

SCRIPT_SEQUENCE_EVENTS(seq_GapJump_TwelveFeet) // FUNCTION: SHH 0x10b28b40
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b28e10
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b28e30



	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b28e70


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if ((c.IMS_AttachmentName() == TIDStringLiteral("attachmentPoint1"))) { c.IMS_SwitchState("Hang_1", "attachmentPoint1", false); } else { c.IMS_SwitchState("Hang_2", "attachmentPoint2", false); }) // FUNCTION: SHH 0x10b28e90





	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b28fc0
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TFrameRangeCondition condition(20, 20, 0), int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); }) // FUNCTION: SHH 0x10b28fe0

	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TFrameRangeCondition condition(21, 65, -1), ) // FUNCTION: SHH 0x10b29050
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TFrameRangeCondition condition(66, 66, 0), int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); }) // FUNCTION: SHH 0x10b29070

	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TFrameRangeCondition condition(67, 134, -1), ) // FUNCTION: SHH 0x10b290e0
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TFrameRangeCondition condition(135, 135, 0), c.DisplayButtonPressPrompt(true, 0);) // FUNCTION: SHH 0x10b29100

	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TFrameRangeCondition condition(136, -1, -1), ) // FUNCTION: SHH 0x10b29130
SCRIPT_SEQUENCE_TICK(seq_GapJump_TwelveFeet, char_script_Human) // FUNCTION: SHH 0x10b29150

SCRIPT_SEQUENCE_INSTANCE(seq_GapJump_TwelveFeet)

// Hangs from the edge after the long jump until the player climbs up by pressing the prompted button quickly.
// Each press counts up, a pause of 12 ticks makes the count fall, and nine are needed.
short sq_idx_GapJump_TwelveFeet_Hang;
SCRIPT_SEQUENCE(seq_GapJump_TwelveFeet_Hang, char_script_Human, "GapJump_TwelveFeet_Hang", sq_idx_GapJump_TwelveFeet_Hang) // FUNCTION: SHH 0x10b29180

SCRIPT_SEQUENCE_INIT(seq_GapJump_TwelveFeet_Hang) // FUNCTION: SHH 0x10b291d0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);
	m_animName = "IMS_ALX_Jump_12ft_HangIdle";

SCRIPT_SEQUENCE_EVENTS(seq_GapJump_TwelveFeet_Hang) // FUNCTION: SHH 0x10b29220
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Hang, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b29300
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Hang, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b29320


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Hang, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.iButtonPressCounter = 0; c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b29360





	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Hang, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // FUNCTION: SHH 0x10b293a0
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Hang, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b293c0
SCRIPT_SEQUENCE_TICK(seq_GapJump_TwelveFeet_Hang, char_script_Human) // FUNCTION: SHH 0x10b293e0
	if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; } if (!c.gbCommand_WasOn(c.iButtonPressID, 12, 0, 2) && c.iButtonPressCounter > 0) { c.iButtonPressCounter = c.iButtonPressCounter - 1; } if (c.iButtonPressCounter >= 9) { if ((c.IMS_AttachmentName() == TIDStringLiteral("attachmentPoint1"))) { c.IMS_SwitchState("Climb_1", "attachmentPoint1", false); } else { c.IMS_SwitchState("Climb_2", "attachmentPoint2", false); } }
















SCRIPT_SEQUENCE_INSTANCE(seq_GapJump_TwelveFeet_Hang)


// Climbs up over the edge after hanging from it, immune to hits. Then returns to normal behaviour.
short sq_idx_GapJump_TwelveFeet_Climb;
SCRIPT_SEQUENCE(seq_GapJump_TwelveFeet_Climb, char_script_Human, "GapJump_TwelveFeet_Climb", sq_idx_GapJump_TwelveFeet_Climb) // FUNCTION: SHH 0x10b29590

SCRIPT_SEQUENCE_INIT(seq_GapJump_TwelveFeet_Climb) // FUNCTION: SHH 0x10b295e0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);
	m_animName = "IMS_ALX_Jump_12ft_Climbup";

SCRIPT_SEQUENCE_EVENTS(seq_GapJump_TwelveFeet_Climb) // FUNCTION: SHH 0x10b29620
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Climb, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b29700
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Climb, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b29720


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Climb, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b29760



	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Climb, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b29780


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Climb, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b297b0
SCRIPT_SEQUENCE_TICK(seq_GapJump_TwelveFeet_Climb, char_script_Human) // FUNCTION: SHH 0x10b297d0

SCRIPT_SEQUENCE_INSTANCE(seq_GapJump_TwelveFeet_Climb)


// Better version of the twelve-foot jump that lands on the far side without hanging from the edge. Immune to
// hits until it returns to normal behaviour.
short sq_idx_GapJump_TwelveFeet_Fast;
SCRIPT_SEQUENCE(seq_GapJump_TwelveFeet_Fast, char_script_Human, "GapJump_TwelveFeet_Fast", sq_idx_GapJump_TwelveFeet_Fast) // FUNCTION: SHH 0x10b29800

SCRIPT_SEQUENCE_INIT(seq_GapJump_TwelveFeet_Fast) // FUNCTION: SHH 0x10b29850
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);
	m_animName = "IMS_ALX_Gap_12ft_Jump_Better";

SCRIPT_SEQUENCE_EVENTS(seq_GapJump_TwelveFeet_Fast) // FUNCTION: SHH 0x10b29890
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b29ab0
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b29ad0


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b29b10


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b29b30


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TFrameRangeCondition condition(0, 7, -1), ) // FUNCTION: SHH 0x10b29b60
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TFrameRangeCondition condition(8, 8, 0), int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); }) // FUNCTION: SHH 0x10b29b80

	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TFrameRangeCondition condition(9, 55, -1), ) // FUNCTION: SHH 0x10b29bf0
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TFrameRangeCondition condition(56, 56, 0), int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); }) // FUNCTION: SHH 0x10b29c10

	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TFrameRangeCondition condition(57, -1, -1), ) // FUNCTION: SHH 0x10b29c80
SCRIPT_SEQUENCE_TICK(seq_GapJump_TwelveFeet_Fast, char_script_Human) // FUNCTION: SHH 0x10b29ca0

SCRIPT_SEQUENCE_INSTANCE(seq_GapJump_TwelveFeet_Fast)







// Crouches to get through a passage four feet high, immune to hits. The player sees it through a camera path
// that ignores collision.
short sq_idx_Crouch_FourFeet;
SCRIPT_SEQUENCE(seq_Crouch_FourFeet, char_script_Human, "Crouch_FourFeet", sq_idx_Crouch_FourFeet) // FUNCTION: SHH 0x10b29cd0

SCRIPT_SEQUENCE_INIT(seq_Crouch_FourFeet) // FUNCTION: SHH 0x10b29d20
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Crouch";

SCRIPT_SEQUENCE_EVENTS(seq_Crouch_FourFeet) // FUNCTION: SHH 0x10b29d60
	SCRIPT_SEQUENCE_EVENT(seq_Crouch_FourFeet, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b29e40
	SCRIPT_SEQUENCE_EVENT(seq_Crouch_FourFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_crouch_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 1, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); TFloatMessage message(6, 2.0f); c.SendMessageToCamera(6, &message); }) // FUNCTION: SHH 0x10b29e60











	SCRIPT_SEQUENCE_EVENT(seq_Crouch_FourFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2a020


	SCRIPT_SEQUENCE_EVENT(seq_Crouch_FourFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2a050


	SCRIPT_SEQUENCE_EVENT(seq_Crouch_FourFeet, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b2a070
SCRIPT_SEQUENCE_TICK(seq_Crouch_FourFeet, char_script_Human) // FUNCTION: SHH 0x10b2a090

SCRIPT_SEQUENCE_INSTANCE(seq_Crouch_FourFeet)






































// Climbs up a ledge four feet high, immune to hits. From frame 72 on, moving or giving a command ends the clip
// early; with the knife or with empty hands it always ends there.
short sq_idx_Ledge_4ftUp;
SCRIPT_SEQUENCE(seq_Ledge_4ftUp, char_script_Human, "Ledge_4ftUp", sq_idx_Ledge_4ftUp) // FUNCTION: SHH 0x10b2a0c0

SCRIPT_SEQUENCE_INIT(seq_Ledge_4ftUp) // FUNCTION: SHH 0x10b2a110
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);
	m_animName = "IMS_ALX_Ledge_4ft_Up";

SCRIPT_SEQUENCE_EVENTS(seq_Ledge_4ftUp) // FUNCTION: SHH 0x10b2a150
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2a320
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b2a340


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2a380


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2a3a0


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftUp, char_script_Human, TFrameRangeCondition condition(0, 1, -1), ) // FUNCTION: SHH 0x10b2a3d0
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftUp, char_script_Human, TFrameRangeCondition condition(2, 2, 0), int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); }) // FUNCTION: SHH 0x10b2a3f0

	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftUp, char_script_Human, TFrameRangeCondition condition(3, 71, -1), ) // FUNCTION: SHH 0x10b2a460
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftUp, char_script_Human, TFrameRangeCondition condition(72, -1, -1), if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.BlendFromCommittedState(-1, -1); } if (c.Item_IsWeaponInHand(2, -1) || !c.Weapon_IsAnythingHeld(-1)) { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b2a480




SCRIPT_SEQUENCE_TICK(seq_Ledge_4ftUp, char_script_Human) // FUNCTION: SHH 0x10b2a5a0

SCRIPT_SEQUENCE_INSTANCE(seq_Ledge_4ftUp)

// Climbs down a ledge four feet high, immune to hits, and lands at frame 21. From frame 64 on, moving or giving
// a command ends the clip early.
short sq_idx_Ledge_4ftDown;
SCRIPT_SEQUENCE(seq_Ledge_4ftDown, char_script_Human, "Ledge_4ftDown", sq_idx_Ledge_4ftDown) // FUNCTION: SHH 0x10b2a5d0

SCRIPT_SEQUENCE_INIT(seq_Ledge_4ftDown) // FUNCTION: SHH 0x10b2a620
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);
	m_animName = "IMS_ALX_Ledge_4ft_Down";

SCRIPT_SEQUENCE_EVENTS(seq_Ledge_4ftDown) // FUNCTION: SHH 0x10b2a660
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2a830
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b2a850


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2a890


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2a8b0


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftDown, char_script_Human, TFrameRangeCondition condition(0, 20, -1), ) // FUNCTION: SHH 0x10b2a8e0
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftDown, char_script_Human, TFrameRangeCondition condition(21, 21, 0), c.GroundEffect(TString("bind_rightfoot"), false, 4); int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); }) // FUNCTION: SHH 0x10b2a900


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftDown, char_script_Human, TFrameRangeCondition condition(22, 63, -1), ) // FUNCTION: SHH 0x10b2a990
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftDown, char_script_Human, TFrameRangeCondition condition(64, -1, -1), if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b2a9b0






SCRIPT_SEQUENCE_TICK(seq_Ledge_4ftDown, char_script_Human) // FUNCTION: SHH 0x10b2aaa0

SCRIPT_SEQUENCE_INSTANCE(seq_Ledge_4ftDown)


// Climbs up a ledge eight feet high, immune to hits, with a camera path chosen at random. From frame 151 on,
// moving or giving a command ends the clip early; with the knife or with empty hands it always ends there.
short sq_idx_Ledge_8ftUp;
SCRIPT_SEQUENCE(seq_Ledge_8ftUp, char_script_Human, "Ledge_8ftUp", sq_idx_Ledge_8ftUp) // FUNCTION: SHH 0x10b2aad0

SCRIPT_SEQUENCE_INIT(seq_Ledge_8ftUp) // FUNCTION: SHH 0x10b2ab20
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Ledge_8ft_Up";

SCRIPT_SEQUENCE_EVENTS(seq_Ledge_8ftUp) // FUNCTION: SHH 0x10b2ab60
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2ad30
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.AnimCam_RandomPlay(c.ims_alx_ledge_8ft_up_cam, 0.0f, 0.0f, true, ITP_SLOWFASTSLOW, true); TFloatMessage message(6, 2.0f); c.SendMessageToCamera(6, &message);) // FUNCTION: SHH 0x10b2ad50





	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2ade0


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2ae00


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftUp, char_script_Human, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10b2ae30
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftUp, char_script_Human, TFrameRangeCondition condition(13, 13, 0), int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); }) // FUNCTION: SHH 0x10b2ae50

	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftUp, char_script_Human, TFrameRangeCondition condition(14, 150, -1), ) // FUNCTION: SHH 0x10b2aec0
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftUp, char_script_Human, TFrameRangeCondition condition(151, -1, -1), if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.BlendFromCommittedState(-1, -1); } if (c.Item_IsWeaponInHand(2, -1) || !c.Weapon_IsAnythingHeld(-1)) { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b2aee0




SCRIPT_SEQUENCE_TICK(seq_Ledge_8ftUp, char_script_Human) // FUNCTION: SHH 0x10b2b000

SCRIPT_SEQUENCE_INSTANCE(seq_Ledge_8ftUp)


// Climbs down a ledge eight feet high, immune to hits, with a camera path chosen at random. Lands at frame 49.
short sq_idx_Ledge_8ftDown;
SCRIPT_SEQUENCE(seq_Ledge_8ftDown, char_script_Human, "Ledge_8ftDown", sq_idx_Ledge_8ftDown) // FUNCTION: SHH 0x10b2b030

SCRIPT_SEQUENCE_INIT(seq_Ledge_8ftDown) // FUNCTION: SHH 0x10b2b080
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Ledge_8ft_Down";

SCRIPT_SEQUENCE_EVENTS(seq_Ledge_8ftDown) // FUNCTION: SHH 0x10b2b0c0
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2b240
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.AnimCam_RandomPlay(c.ims_alx_ledge_8ft_down_cam, 0.0f, 0.0f, false, ITP_SLOWFASTSLOW, true);) // FUNCTION: SHH 0x10b2b260



	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2b2c0


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2b2e0


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftDown, char_script_Human, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x10b2b310
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftDown, char_script_Human, TFrameRangeCondition condition(49, 49, 0), int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); } c.GroundEffect(TString("bind_rightfoot"), false, 4);) // FUNCTION: SHH 0x10b2b330


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftDown, char_script_Human, TFrameRangeCondition condition(50, -1, -1), ) // FUNCTION: SHH 0x10b2b3c0
SCRIPT_SEQUENCE_TICK(seq_Ledge_8ftDown, char_script_Human) // FUNCTION: SHH 0x10b2b3e0

SCRIPT_SEQUENCE_INSTANCE(seq_Ledge_8ftDown)


// Climbs down a ledge twelve feet high, immune to hits, and lands at frame 147. The player sees it through one
// of three camera paths that ignore collision.
short sq_idx_Ledge_12ftDown;
SCRIPT_SEQUENCE(seq_Ledge_12ftDown, char_script_Human, "Ledge_12ftDown", sq_idx_Ledge_12ftDown) // FUNCTION: SHH 0x10b2b410

SCRIPT_SEQUENCE_INIT(seq_Ledge_12ftDown) // FUNCTION: SHH 0x10b2b460
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Ledge_12ft_Down";

SCRIPT_SEQUENCE_EVENTS(seq_Ledge_12ftDown) // FUNCTION: SHH 0x10b2b4a0
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2b620
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.ims_alx_ledge_12ft_down_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 1, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 2, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); pathSet.GetPotentialPath(1).SetCheckCollision(false); pathSet.GetPotentialPath(2).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b2b640













	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2b960


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2b980

	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown, char_script_Human, TFrameRangeCondition condition(0, 146, -1), ) // FUNCTION: SHH 0x10b2b9b0
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown, char_script_Human, TFrameRangeCondition condition(147, 147, 0), c.GroundEffect(TString("bind_rightfoot"), false, 4); c.PlayDialogLine("EJP", 0, false, false, 0);) // FUNCTION: SHH 0x10b2b9d0


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown, char_script_Human, TFrameRangeCondition condition(148, -1, -1), ) // FUNCTION: SHH 0x10b2ba20
SCRIPT_SEQUENCE_TICK(seq_Ledge_12ftDown, char_script_Human) // FUNCTION: SHH 0x10b2ba40

SCRIPT_SEQUENCE_INSTANCE(seq_Ledge_12ftDown)


// Second version of Ledge_12ftDown, with its own clip and camera paths. Lands at frame 133.
short sq_idx_Ledge_12ftDown_v2;
SCRIPT_SEQUENCE(seq_Ledge_12ftDown_v2, char_script_Human, "Ledge_12ftDown_v2", sq_idx_Ledge_12ftDown_v2) // FUNCTION: SHH 0x10b2ba70

SCRIPT_SEQUENCE_INIT(seq_Ledge_12ftDown_v2) // FUNCTION: SHH 0x10b2bac0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);
	m_animName = "IMS_ALX_Ledge_12ft_Down_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Ledge_12ftDown_v2) // FUNCTION: SHH 0x10b2bb00
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown_v2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2bc80
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown_v2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.ims_alx_ledge_12ft_down_v2_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 1, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 2, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); pathSet.GetPotentialPath(1).SetCheckCollision(false); pathSet.GetPotentialPath(2).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b2bca0













	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown_v2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2bfc0


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown_v2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2bfe0


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown_v2, char_script_Human, TFrameRangeCondition condition(0, 132, -1), ) // FUNCTION: SHH 0x10b2c010
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown_v2, char_script_Human, TFrameRangeCondition condition(133, 133, 0), c.GroundEffect(TString("bind_rightfoot"), false, 4); c.PlayDialogLine("EJP", 0, false, false, 0);) // FUNCTION: SHH 0x10b2c030


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown_v2, char_script_Human, TFrameRangeCondition condition(134, -1, -1), ) // FUNCTION: SHH 0x10b2c080
SCRIPT_SEQUENCE_TICK(seq_Ledge_12ftDown_v2, char_script_Human) // FUNCTION: SHH 0x10b2c0a0

SCRIPT_SEQUENCE_INSTANCE(seq_Ledge_12ftDown_v2)







// Climbs up a ladder of twelve feet, immune to hits and with the held weapon hidden. The clip speeds up to one
// and a half times normal speed at the middle and slows down again toward the end. The camera path is chosen at
// random.
short sq_idx_Ladder_12ftUp;
SCRIPT_SEQUENCE(seq_Ladder_12ftUp, char_script_Human, "Ladder_12ftUp", sq_idx_Ladder_12ftUp) // FUNCTION: SHH 0x10b2c0d0

SCRIPT_SEQUENCE_INIT(seq_Ladder_12ftUp) // FUNCTION: SHH 0x10b2c120
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Ladder_12ft_ClimbUp";

SCRIPT_SEQUENCE_EVENTS(seq_Ladder_12ftUp) // FUNCTION: SHH 0x10b2c160
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2c240
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_RandomPlay(c.ims_alx_ladder_12ft_climbup_cam, 0.0f, 0.0f, false, ITP_SLOWFASTSLOW, true); TFloatMessage message(6, 2.0f); c.SendMessageToCamera(6, &message); c.Inventory_FadeDown(-1.0f); c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10b2c260







	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_FadeUp(-1.0f);

		c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2c300
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2c340


	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftUp, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b2c370

SCRIPT_SEQUENCE_TICK(seq_Ladder_12ftUp, char_script_Human) // FUNCTION: SHH 0x10b2c3a0

SCRIPT_SEQUENCE_INSTANCE(seq_Ladder_12ftUp)

// Climbs down a ladder of twelve feet, immune to hits and with the held weapon hidden. The clip is fastest at
// the middle. The camera path starts at frame 16.
short sq_idx_Ladder_12ftDown;
SCRIPT_SEQUENCE(seq_Ladder_12ftDown, char_script_Human, "Ladder_12ftDown", sq_idx_Ladder_12ftDown) // FUNCTION: SHH 0x10b2c3d0

SCRIPT_SEQUENCE_INIT(seq_Ladder_12ftDown) // FUNCTION: SHH 0x10b2c420
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Ladder_12ft_ClimbDown";

SCRIPT_SEQUENCE_EVENTS(seq_Ladder_12ftDown) // FUNCTION: SHH 0x10b2c460
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2c5e0
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_FadeDown(-1.0f);

		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b2c600
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_FadeUp(-1.0f);

		c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2c650
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2c690


	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftDown, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b2c6c0

	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftDown, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.IMS_LadderSpeedScaler(0.5f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.ims_alx_ladder_12ft_climbdown_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 1, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 2, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); pathSet.GetPotentialPath(1).SetCheckCollision(false); pathSet.GetPotentialPath(2).SetCheckCollision(false); c.AnimCam_Play(pathSet); TFloatMessage message(6, 2.0f); c.SendMessageToCamera(6, &message); }) // FUNCTION: SHH 0x10b2c6f0














	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftDown, char_script_Human, TFrameRangeCondition condition(17, -1, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b2ca30

SCRIPT_SEQUENCE_TICK(seq_Ladder_12ftDown, char_script_Human) // FUNCTION: SHH 0x10b2ca60

SCRIPT_SEQUENCE_INSTANCE(seq_Ladder_12ftDown)


// Climbs up a ladder of twenty feet, immune to hits and with the held weapon hidden. The clip is fastest at the
// middle, and the camera path is chosen at random.
short sq_idx_Ladder_20ftUp;
SCRIPT_SEQUENCE(seq_Ladder_20ftUp, char_script_Human, "Ladder_20ftUp", sq_idx_Ladder_20ftUp) // FUNCTION: SHH 0x10b2ca90

SCRIPT_SEQUENCE_INIT(seq_Ladder_20ftUp) // FUNCTION: SHH 0x10b2cae0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Ladder_20ft_ClimbUp";

SCRIPT_SEQUENCE_EVENTS(seq_Ladder_20ftUp) // FUNCTION: SHH 0x10b2cb20
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2cc00
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_RandomPlay(c.ims_alx_ladder_20ft_climbup_cam, 0.0f, 0.0f, false, ITP_SLOWFASTSLOW, true); TFloatMessage message(6, 2.0f); c.SendMessageToCamera(6, &message); c.Inventory_FadeDown(-1.0f); c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10b2cc20







	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_FadeUp(-1.0f);

		c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2ccc0
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2cd00


	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftUp, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b2cd30

SCRIPT_SEQUENCE_TICK(seq_Ladder_20ftUp, char_script_Human) // FUNCTION: SHH 0x10b2cd60

SCRIPT_SEQUENCE_INSTANCE(seq_Ladder_20ftUp)

// Climbs down a ladder of twenty feet, immune to hits and with the held weapon hidden. The clip is fastest at
// the middle. The camera path starts at frame 16.
short sq_idx_Ladder_20ftDown;
SCRIPT_SEQUENCE(seq_Ladder_20ftDown, char_script_Human, "Ladder_20ftDown", sq_idx_Ladder_20ftDown) // FUNCTION: SHH 0x10b2cd90

SCRIPT_SEQUENCE_INIT(seq_Ladder_20ftDown) // FUNCTION: SHH 0x10b2cde0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Ladder_20ft_ClimbDown";

SCRIPT_SEQUENCE_EVENTS(seq_Ladder_20ftDown) // FUNCTION: SHH 0x10b2ce20
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2cfa0
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);

		c.Inventory_FadeDown(-1.0f);) // FUNCTION: SHH 0x10b2cfc0
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.Inventory_FadeUp(-1.0f);) // FUNCTION: SHH 0x10b2d010
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2d050


	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftDown, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b2d080

	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftDown, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.IMS_LadderSpeedScaler(0.5f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.ims_alx_ladder_20ft_climbdown_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 1, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 2, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); pathSet.GetPotentialPath(1).SetCheckCollision(false); pathSet.GetPotentialPath(2).SetCheckCollision(false); c.AnimCam_Play(pathSet); TFloatMessage message(6, 2.0f); c.SendMessageToCamera(6, &message); }) // FUNCTION: SHH 0x10b2d0b0














	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftDown, char_script_Human, TFrameRangeCondition condition(17, -1, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b2d3f0

SCRIPT_SEQUENCE_TICK(seq_Ladder_20ftDown, char_script_Human) // FUNCTION: SHH 0x10b2d420

SCRIPT_SEQUENCE_INSTANCE(seq_Ladder_20ftDown)







// Squeezes through a short narrow passage, with its own camera path. The character is immune to hits until the
// sequence ends, then returns to normal behaviour.
short sq_idx_SqueezeThrough_Short;
SCRIPT_SEQUENCE(seq_SqueezeThrough_Short, char_script_Human, "SqueezeThrough_Short", sq_idx_SqueezeThrough_Short) // FUNCTION: SHH 0x10b2d450
SCRIPT_SEQUENCE_INIT(seq_SqueezeThrough_Short) // FUNCTION: SHH 0x10b2d4a0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Squeeze_Through_Short";

SCRIPT_SEQUENCE_EVENTS(seq_SqueezeThrough_Short) // FUNCTION: SHH 0x10b2d4e0
	SCRIPT_SEQUENCE_EVENT(seq_SqueezeThrough_Short, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2d5c0
	SCRIPT_SEQUENCE_EVENT(seq_SqueezeThrough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.AnimCam_StandardPlay(c.CAM_IMS_SqueezeThrough_Short, 0.0f, 0.0f, false, ITP_LINEAR, true); TFloatMessage message(6, 2.0f); c.SendMessageToCamera(6, &message); }) // FUNCTION: SHH 0x10b2d5e0








	SCRIPT_SEQUENCE_EVENT(seq_SqueezeThrough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2d690


	SCRIPT_SEQUENCE_EVENT(seq_SqueezeThrough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2d6b0

	SCRIPT_SEQUENCE_EVENT(seq_SqueezeThrough_Short, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b2d6e0
SCRIPT_SEQUENCE_TICK(seq_SqueezeThrough_Short, char_script_Human) // FUNCTION: SHH 0x10b2d700
SCRIPT_SEQUENCE_INSTANCE(seq_SqueezeThrough_Short)

// Pushes an elevator button, with its own camera path, then returns to normal behaviour. The clip itself
// triggers nothing.
short sq_idx_Alex_Button_Press;
SCRIPT_SEQUENCE(seq_Alex_Button_Press, char_script_Human, "Alex_Button_Press", sq_idx_Alex_Button_Press) // FUNCTION: SHH 0x10b2d730

SCRIPT_SEQUENCE_INIT(seq_Alex_Button_Press) // FUNCTION: SHH 0x10b2d780
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);

	m_animName = "ims_alx_elevator_buttonpush";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Button_Press) // FUNCTION: SHH 0x10b2d7b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Button_Press, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2d870
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Button_Press, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.ims_alx_elevator_buttonpush_CAM, 0.5f, 0.5f, true, ITP_SLOWFASTSLOW, true);) // FUNCTION: SHH 0x10b2d890


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Button_Press, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2d8e0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Button_Press, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b2d910
SCRIPT_SEQUENCE_TICK(seq_Alex_Button_Press, char_script_Human) // FUNCTION: SHH 0x10b2d930

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Button_Press)

// Breaks a pane of glass with the knife: the glass goes to its "BreakGlass" state at frame 20. Then returns to
// normal behaviour.
short sq_idx_GlassBreak_Knife;
SCRIPT_SEQUENCE(seq_GlassBreak_Knife, char_script_Human, "GlassBreak_Knife", sq_idx_GlassBreak_Knife) // FUNCTION: SHH 0x10b2d960

SCRIPT_SEQUENCE_INIT(seq_GlassBreak_Knife) // FUNCTION: SHH 0x10b2d9b0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_knife_glassbreak";

SCRIPT_SEQUENCE_EVENTS(seq_GlassBreak_Knife) // FUNCTION: SHH 0x10b2d9e0
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Knife, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2db20
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2db40


	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Knife, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b2db70
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Knife, char_script_Human, TFrameRangeCondition condition(20, 20, 0), c.IMS_SwitchState("BreakGlass", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b2db90

	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Knife, char_script_Human, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x10b2dbc0
SCRIPT_SEQUENCE_TICK(seq_GlassBreak_Knife, char_script_Human) // FUNCTION: SHH 0x10b2dbe0

SCRIPT_SEQUENCE_INSTANCE(seq_GlassBreak_Knife)

// Breaks a pane of glass with the pipe: the glass goes to its "BreakGlass" state at frame 20. Then returns to
// normal behaviour.
short sq_idx_GlassBreak_Pipe;
SCRIPT_SEQUENCE(seq_GlassBreak_Pipe, char_script_Human, "GlassBreak_Pipe", sq_idx_GlassBreak_Pipe) // FUNCTION: SHH 0x10b2dc10

SCRIPT_SEQUENCE_INIT(seq_GlassBreak_Pipe) // FUNCTION: SHH 0x10b2dc60
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_pipe_glassbreak";

SCRIPT_SEQUENCE_EVENTS(seq_GlassBreak_Pipe) // FUNCTION: SHH 0x10b2dc90
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Pipe, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2ddd0
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Pipe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2ddf0


	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Pipe, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b2de20
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Pipe, char_script_Human, TFrameRangeCondition condition(20, 20, 0), c.IMS_SwitchState("BreakGlass", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b2de40

	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Pipe, char_script_Human, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x10b2de70
SCRIPT_SEQUENCE_TICK(seq_GlassBreak_Pipe, char_script_Human) // FUNCTION: SHH 0x10b2de90

SCRIPT_SEQUENCE_INSTANCE(seq_GlassBreak_Pipe)

// Breaks a pane of glass with the shotgun: the glass goes to its "BreakGlass" state at frame 20. Then returns
// to normal behaviour.
short sq_idx_GlassBreak_Shotgun;
SCRIPT_SEQUENCE(seq_GlassBreak_Shotgun, char_script_Human, "GlassBreak_Shotgun", sq_idx_GlassBreak_Shotgun) // FUNCTION: SHH 0x10b2dec0

SCRIPT_SEQUENCE_INIT(seq_GlassBreak_Shotgun) // FUNCTION: SHH 0x10b2df10
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_shotgun_glassbreak";

SCRIPT_SEQUENCE_EVENTS(seq_GlassBreak_Shotgun) // FUNCTION: SHH 0x10b2df40
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Shotgun, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2e080
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Shotgun, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2e0a0


	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Shotgun, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b2e0d0
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Shotgun, char_script_Human, TFrameRangeCondition condition(20, 20, 0), c.IMS_SwitchState("BreakGlass", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b2e0f0

	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Shotgun, char_script_Human, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x10b2e120
SCRIPT_SEQUENCE_TICK(seq_GlassBreak_Shotgun, char_script_Human) // FUNCTION: SHH 0x10b2e140

SCRIPT_SEQUENCE_INSTANCE(seq_GlassBreak_Shotgun)
