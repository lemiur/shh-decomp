// SHV_HumanFemale_SeqIMS.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"












// Elle's looped idle while she stands at an interactive mesh. Nothing in the sequence itself leads on.
short sq_idx_IMS_Female_Idle;
SCRIPT_SEQUENCE(seq_IMS_Female_Idle, char_script_Human, "IMS_Female_Idle", sq_idx_IMS_Female_Idle) // FUNCTION: SHH 0x10b7fa60

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Idle) // FUNCTION: SHH 0x10b7fab0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ELL_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Idle) // FUNCTION: SHH 0x10b7fb00
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b7fb80
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b7fba0
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Idle, char_script_Human) // FUNCTION: SHH 0x10b7fbc0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Idle)













// Elle steps up to the valve and takes hold of it, then the mesh goes on to its "Turn" state. An interruption
// will rewind the mesh animation. As in all valve sequences here, attacks cannot harm her while it plays.
short sq_idx_IMS_Female_ValveTurn_In;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_In, char_script_Human, "IMS_Female_ValveTurn_In", sq_idx_IMS_Female_ValveTurn_In) // FUNCTION: SHH 0x10b7fbf0

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_In) // FUNCTION: SHH 0x10b7fc40
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_Engage";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_In) // FUNCTION: SHH 0x10b7fc70
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b7fd50
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);
		c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b7fd70
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b7fdb0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b7fdd0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b7fe00
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_In, char_script_Human) // FUNCTION: SHH 0x10b7fe20

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_In)

// Elle holds the valve and waits. The light-attack button (command 5) starts the turn. The dodge button
// (command 6), or 15 seconds of waiting, makes her let go.
short sq_idx_IMS_Female_ValveTurn_Idle;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_Idle, char_script_Human, "IMS_Female_ValveTurn_Idle", sq_idx_IMS_Female_ValveTurn_Idle) // FUNCTION: SHH 0x10b7fe50

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_Idle) // FUNCTION: SHH 0x10b7fea0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_Idle) // FUNCTION: SHH 0x10b7fee0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b7ffa0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.tTimeInIMSTimer = 0;) // FUNCTION: SHH 0x10b7ffc0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b80010


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b80030
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_Idle, char_script_Human) // FUNCTION: SHH 0x10b80050
	c.tTimeInIMSTimer++; if (c.tTimeInIMSTimer.time > 15.0f) { c.IMS_SwitchState("Out", "attachmentPoint1", false); } if (c.gbCommand_WasOn(5, 5, 0, 2)) { c.IMS_SwitchState("Turn", "attachmentPoint1", false); } else { if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_SwitchState("Out", "attachmentPoint1", false); } }










SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_Idle)

// First part of the valve turn (frames 0 to 130), with the opening sound of the sewer door or the lair gate,
// depending on the map. Leads to "HandSwitch1".
short sq_idx_IMS_Female_ValveTurn_Rotate;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_Rotate, char_script_Human, "IMS_Female_ValveTurn_Rotate", sq_idx_IMS_Female_ValveTurn_Rotate) // FUNCTION: SHH 0x10b80110

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_Rotate) // FUNCTION: SHH 0x10b80160
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_Rotate) // FUNCTION: SHH 0x10b80190
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b80270
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.IsMap("m06_SGTown3b")) { c.SoundStop(c.sfxSewer_Door_Close); c.SoundPlay(c.sfxSewer_Door_Open, 1.0f); } else { if (c.IsMap("m14_lair")) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } }) // FUNCTION: SHH 0x10b80290











	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b80350

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("HandSwitch1", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b80370


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate, char_script_Human, TFrameRangeCondition condition(0, 130, -1), ) // FUNCTION: SHH 0x10b803a0
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_Rotate, char_script_Human) // FUNCTION: SHH 0x10b803c0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_Rotate)

// Elle changes her grip after the first part of the turn (frames 130 to 248 of the same clip). Leads to
// "Turn2".
short sq_idx_IMS_Female_ValveTurn_HandSwitch1;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_HandSwitch1, char_script_Human, "IMS_Female_ValveTurn_HandSwitch1", sq_idx_IMS_Female_ValveTurn_HandSwitch1) // FUNCTION: SHH 0x10b803f0

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_HandSwitch1) // FUNCTION: SHH 0x10b80440
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_HandSwitch1) // FUNCTION: SHH 0x10b80470
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b80550
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b80570

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b805b0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn2", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b805d0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch1, char_script_Human, TFrameRangeCondition condition(130, 248, -1), ) // FUNCTION: SHH 0x10b80600
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_HandSwitch1, char_script_Human) // FUNCTION: SHH 0x10b80620

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_HandSwitch1)

// Second part of the valve turn (frames 248 to 380). Leads to the mesh state "HandSwitch2".
short sq_idx_IMS_Female_ValveTurn_Rotate2;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_Rotate2, char_script_Human, "IMS_Female_ValveTurn_Rotate2", sq_idx_IMS_Female_ValveTurn_Rotate2) // FUNCTION: SHH 0x10b80650

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_Rotate2) // FUNCTION: SHH 0x10b806a0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_Rotate2) // FUNCTION: SHH 0x10b806d0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b807b0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b807d0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b80810


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("HandSwitch2", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b80830


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate2, char_script_Human, TFrameRangeCondition condition(248, 380, -1), ) // FUNCTION: SHH 0x10b80860
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_Rotate2, char_script_Human) // FUNCTION: SHH 0x10b80880

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_Rotate2)

// Elle changes her grip a second time (frame 420 to the end of the clip). Leads to the mesh state "Turn3".
short sq_idx_IMS_Female_ValveTurn_HandSwitch2;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_HandSwitch2, char_script_Human, "IMS_Female_ValveTurn_HandSwitch2", sq_idx_IMS_Female_ValveTurn_HandSwitch2) // FUNCTION: SHH 0x10b808b0

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_HandSwitch2) // FUNCTION: SHH 0x10b80900
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_HandSwitch2) // FUNCTION: SHH 0x10b80930
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b80a10
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b80a30

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b80a70


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn3", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b80a90


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch2, char_script_Human, TFrameRangeCondition condition(420, -1, -1), ) // FUNCTION: SHH 0x10b80ac0
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_HandSwitch2, char_script_Human) // FUNCTION: SHH 0x10b80ae0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_HandSwitch2)

// Third part of the valve turn: the first 130 frames again. Leads to the mesh state "HoldOpen".
short sq_idx_IMS_Female_ValveTurn_Rotate3;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human, "IMS_Female_ValveTurn_Rotate3", sq_idx_IMS_Female_ValveTurn_Rotate3) // FUNCTION: SHH 0x10b80b10

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_Rotate3) // FUNCTION: SHH 0x10b80b60
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_Rotate3) // FUNCTION: SHH 0x10b80b90
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b80d10
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b80d30

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b80d70


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("HoldOpen", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b80d90


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human, TFrameRangeCondition condition(0, 65, -1), ) // FUNCTION: SHH 0x10b80dc0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human, TFrameRangeCondition condition(66, 66, 0), ) // FUNCTION: SHH 0x10b80de0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human, TFrameRangeCondition condition(67, 130, -1), ) // FUNCTION: SHH 0x10b80e00
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human) // FUNCTION: SHH 0x10b80e20

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_Rotate3)

// Elle holds the valve open, almost still, for up to 15 seconds. The closing sound plays when she lets go.
short sq_idx_IMS_Female_ValveTurn_Hold_Open;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_Hold_Open, char_script_Human, "IMS_Female_ValveTurn_Hold_Open", sq_idx_IMS_Female_ValveTurn_Hold_Open) // FUNCTION: SHH 0x10b80e50

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_Hold_Open) // FUNCTION: SHH 0x10b80ea0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_Turn";
	m_speed = 0.01f;

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_Hold_Open) // FUNCTION: SHH 0x10b80ee0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Hold_Open, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b80fc0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.tTimeInIMSTimer = 0.0f;) // FUNCTION: SHH 0x10b80fe0



	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.IMS_SwitchState("OutNew", "attachmentPoint1", false);

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b81030
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.tTimeInIMSTimer = 0.0f; if (c.IsMap("m06_SGTown3b")) { c.SoundStop(c.sfxSewer_Door_Open); c.SoundPlay(c.sfxSewer_Door_Close, 1.0f); } else { if (c.IsMap("m14_lair")) { c.SoundStop(c.sfxLair_Gate_Open); c.SoundPlay(c.sfxLair_Gate_Close, 1.0f); } }) // FUNCTION: SHH 0x10b81070














	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Hold_Open, char_script_Human, TFrameRangeCondition condition(130, 120, -1), ) // FUNCTION: SHH 0x10b81130
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_Hold_Open, char_script_Human) // FUNCTION: SHH 0x10b81150
	c.tTimeInIMSTimer++;
	if (c.tTimeInIMSTimer.time > 15.0f)
	{
		c.IMS_SwitchState("OutNew", "attachmentPoint1", false);
		c.BlendFromCommittedState(-1, -1);
	}
	if ((c.IMS_StateName() == TIDStringLiteral("OutNew")))
	{
		c.BlendFromCommittedState(-1, -1);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_Hold_Open)

// Elle lets go of the valve: ends the use of the mesh at once and returns to normal behavior.
short sq_idx_IMS_Female_ValveTurn_Out;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_Out, char_script_Human, "IMS_Female_ValveTurn_Out", sq_idx_IMS_Female_ValveTurn_Out) // FUNCTION: SHH 0x10b812c0

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_Out) // FUNCTION: SHH 0x10b81310
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_ValveTurn";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_Out) // FUNCTION: SHH 0x10b81340
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b81420
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);

		c.IMS_ClearIMS();) // FUNCTION: SHH 0x10b81440
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b81480


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b814b0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Out, char_script_Human, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x10b814d0
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_Out, char_script_Human) // FUNCTION: SHH 0x10b814f0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_Out)































// Elle takes hold of the crank valve, then the mesh goes on to "Turn". Her held item disappears at once at the
// start, without a fade. Despite the name, this set for Elle needs no button mashing. Attacks cannot harm her
// during it.
short sq_idx_ValveTurnMash_In_Female;
SCRIPT_SEQUENCE(seq_ValveTurnMash_In_Female, char_script_Human, "ValveTurnMash_In_Female", sq_idx_ValveTurnMash_In_Female) // FUNCTION: SHH 0x10b81520

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_In_Female) // FUNCTION: SHH 0x10b81570
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_crankvalve_in";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_In_Female) // FUNCTION: SHH 0x10b815a0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_In_Female, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b81660
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_In_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);
		c.Inventory_FadeDown(-1.0f);

		c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b81680
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_In_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);

		c.IMS_SwitchState("Turn", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b816e0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_In_Female, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b81720
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_In_Female, char_script_Human) // FUNCTION: SHH 0x10b81740


SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_In_Female)

// First turn of the crank, together with the valve's own animation. Plays the opening sound of the sewer door
// or the lair gate, depending on the type of the mesh. Leads to "Turn2".
short sq_idx_ValveTurnMash_Rotate_Female;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Rotate_Female, char_script_Human, "ValveTurnMash_Rotate_Female", sq_idx_ValveTurnMash_Rotate_Female) // FUNCTION: SHH 0x10b81770

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Rotate_Female) // FUNCTION: SHH 0x10b817c0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Rotate_Female) // FUNCTION: SHH 0x10b817f0

	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate_Female, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b818d0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.IMS_MeshAnimation("ims_crankvalve_turn", false, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankB); c.SoundPlay(c.sfxSewer_Door_CrankF, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } }) // FUNCTION: SHH 0x10b818f0









	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn2", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b81b80


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b81bb0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate_Female, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b81bd0
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Rotate_Female, char_script_Human) // FUNCTION: SHH 0x10b81bf0


SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Rotate_Female)


// Second turn of the crank: the same clip and sounds as the first one. Leads to the mesh state "Turn3".
short sq_idx_ValveTurnMash_Rotate2_Female;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Rotate2_Female, char_script_Human, "ValveTurnMash_Rotate2_Female", sq_idx_ValveTurnMash_Rotate2_Female) // FUNCTION: SHH 0x10b81c20

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Rotate2_Female) // FUNCTION: SHH 0x10b81c70
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Rotate2_Female) // FUNCTION: SHH 0x10b81ca0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2_Female, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b81d80
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankB); c.SoundPlay(c.sfxSewer_Door_CrankF, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } } c.IMS_MeshAnimation("ims_crankvalve_turn", false, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false);) // FUNCTION: SHH 0x10b81da0




	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b82030


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn3", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b82050


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2_Female, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b82080
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Rotate2_Female, char_script_Human) // FUNCTION: SHH 0x10b820a0


SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Rotate2_Female)


// Third turn of the crank: the same clip and sounds as the first one. Leads to the mesh state "HoldOpen".
short sq_idx_ValveTurnMash_Rotate3_Female;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Rotate3_Female, char_script_Human, "ValveTurnMash_Rotate3_Female", sq_idx_ValveTurnMash_Rotate3_Female) // FUNCTION: SHH 0x10b820d0

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Rotate3_Female) // FUNCTION: SHH 0x10b82120
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Rotate3_Female) // FUNCTION: SHH 0x10b82150
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3_Female, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b82230
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankB); c.SoundPlay(c.sfxSewer_Door_CrankF, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } } c.IMS_MeshAnimation("ims_crankvalve_turn", false, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false);) // FUNCTION: SHH 0x10b82250




	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b824e0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("HoldOpen", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b82500


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3_Female, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b82530
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Rotate3_Female, char_script_Human) // FUNCTION: SHH 0x10b82550


SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Rotate3_Female)

// Elle holds the crank for 15 seconds, in a loop. Then the closing sound plays, the use of the mesh is
// interrupted and she lets go through ValveTurnMash_Out_Early_Female.
short sq_idx_ValveTurnMash_Hold_Open_Female;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Hold_Open_Female, char_script_Human, "ValveTurnMash_Hold_Open_Female", sq_idx_ValveTurnMash_Hold_Open_Female) // FUNCTION: SHH 0x10b82580

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Hold_Open_Female) // FUNCTION: SHH 0x10b825d0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ims_ell_crankvalve_hold";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Hold_Open_Female) // FUNCTION: SHH 0x10b82620
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Hold_Open_Female, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b826e0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Hold_Open_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0.0f; c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10b82700



	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Hold_Open_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.tTimeInIMSTimer = 0.0f;) // FUNCTION: SHH 0x10b82750



	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Hold_Open_Female, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b82790
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Hold_Open_Female, char_script_Human) // FUNCTION: SHH 0x10b827b0
	c.tTimeInIMSTimer++; if (c.tTimeInIMSTimer.time > 15.0f) { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankF); c.SoundPlay(c.sfxSewer_Door_CrankB, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Open); c.SoundPlay(c.sfxLair_Gate_Close, 1.0f); } } c.IMS_Interrupt(); c.Blend(sq_idx_ValveTurnMash_Out_Early_Female, 0, 10, false); }







SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Hold_Open_Female)

// Elle lets go of the crank and returns to normal behavior. Her held item is visible again at once when the
// sequence ends, without a fade.
short sq_idx_ValveTurnMash_Out_Early_Female;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Out_Early_Female, char_script_Human, "ValveTurnMash_Out_Early_Female", sq_idx_ValveTurnMash_Out_Early_Female) // FUNCTION: SHH 0x10b82a50

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Out_Early_Female) // FUNCTION: SHH 0x10b82aa0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_crankvalve_out";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Out_Early_Female) // FUNCTION: SHH 0x10b82ad0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early_Female, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b82bb0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b82bd0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b82c10


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.Inventory_FadeUp(-1.0f);) // FUNCTION: SHH 0x10b82c40
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early_Female, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b82c80
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Out_Early_Female, char_script_Human) // FUNCTION: SHH 0x10b82ca0

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Out_Early_Female)








// Elle opens a door, left-hand version, then returns to normal behavior. Attacks cannot harm her meanwhile.
short sq_idx_IMS_Female_Door_OpenLeft;
SCRIPT_SEQUENCE(seq_IMS_Female_Door_OpenLeft, char_script_Human, "IMS_Female_Door_OpenLeft", sq_idx_IMS_Female_Door_OpenLeft) // FUNCTION: SHH 0x10b82cd0

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Door_OpenLeft) // FUNCTION: SHH 0x10b82d20
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "IMS_ELL_DoorOpenL";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Door_OpenLeft) // FUNCTION: SHH 0x10b82d50
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenLeft, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b82e30
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b82e50

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b82e90


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b82eb0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenLeft, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b82ee0
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Door_OpenLeft, char_script_Human) // FUNCTION: SHH 0x10b82f00

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Door_OpenLeft)


// Elle opens a door, right-hand version, then returns to normal behavior. Attacks cannot harm her meanwhile.
short sq_idx_IMS_Female_Door_OpenRight;
SCRIPT_SEQUENCE(seq_IMS_Female_Door_OpenRight, char_script_Human, "IMS_Female_Door_OpenRight", sq_idx_IMS_Female_Door_OpenRight) // FUNCTION: SHH 0x10b82f30

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Door_OpenRight) // FUNCTION: SHH 0x10b82f80
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "IMS_ELL_DoorOpenR";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Door_OpenRight) // FUNCTION: SHH 0x10b82fb0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenRight, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b83090
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b830b0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b830f0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b83110


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenRight, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b83140
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Door_OpenRight, char_script_Human) // FUNCTION: SHH 0x10b83160

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Door_OpenRight)







// Elle vaults over a low obstacle (3-foot clip) at 1.35 times normal speed, then returns to normal behavior.
// Attacks cannot harm her meanwhile.
short sq_idx_IMS_Female_Vault;
SCRIPT_SEQUENCE(seq_IMS_Female_Vault, char_script_Human, "IMS_Female_Vault", sq_idx_IMS_Female_Vault) // FUNCTION: SHH 0x10b83190

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Vault) // FUNCTION: SHH 0x10b831e0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);


	m_animName = "IMS_ELL_Vault_3ft";
	m_speed = 1.35f;

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Vault) // FUNCTION: SHH 0x10b83230
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Vault, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b83310
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Vault, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b83330

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Vault, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b83370

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Vault, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b83390


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Vault, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b833c0
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Vault, char_script_Human) // FUNCTION: SHH 0x10b833e0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Vault)








// Elle jumps across a gap of six feet, then returns to normal behavior. Attacks cannot harm her meanwhile.
short sq_idx_IMS_Female_GapJump_SixFeet;
SCRIPT_SEQUENCE(seq_IMS_Female_GapJump_SixFeet, char_script_Human, "IMS_Female_GapJump_SixFeet", sq_idx_IMS_Female_GapJump_SixFeet) // FUNCTION: SHH 0x10b83410

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_GapJump_SixFeet) // FUNCTION: SHH 0x10b83460
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);


	m_animName = "IMS_ELL_Jump_6ft";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_GapJump_SixFeet) // FUNCTION: SHH 0x10b834a0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_SixFeet, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b83580
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_SixFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b835a0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_SixFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b835e0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_SixFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b83600


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_SixFeet, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b83630
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_GapJump_SixFeet, char_script_Human) // FUNCTION: SHH 0x10b83650

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_GapJump_SixFeet)

// Elle jumps across a gap of twelve feet, then returns to normal behavior. It plays the clip of Alex for a
// successful jump, not one of her own.
short sq_idx_IMS_Female_GapJump_TwelveFeet;
SCRIPT_SEQUENCE(seq_IMS_Female_GapJump_TwelveFeet, char_script_Human, "IMS_Female_GapJump_TwelveFeet", sq_idx_IMS_Female_GapJump_TwelveFeet) // FUNCTION: SHH 0x10b83680

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_GapJump_TwelveFeet) // FUNCTION: SHH 0x10b836d0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Gap_12ft_Jump_success";


SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_GapJump_TwelveFeet) // FUNCTION: SHH 0x10b83710
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_TwelveFeet, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b837f0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_TwelveFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b83810

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_TwelveFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b83850

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_TwelveFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b83870


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_TwelveFeet, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b838a0
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_GapJump_TwelveFeet, char_script_Human) // FUNCTION: SHH 0x10b838c0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_GapJump_TwelveFeet)







// Elle crouches through a low opening, then returns to normal behavior. The name says four feet, but the clip
// is the 3-foot one. Attacks cannot harm her meanwhile.
short sq_idx_IMS_Female_Crouch_FourFeet;
SCRIPT_SEQUENCE(seq_IMS_Female_Crouch_FourFeet, char_script_Human, "IMS_Female_Crouch_FourFeet", sq_idx_IMS_Female_Crouch_FourFeet) // FUNCTION: SHH 0x10b838f0

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Crouch_FourFeet) // FUNCTION: SHH 0x10b83940
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);


	m_animName = "IMS_ELL_Crouch_3ft";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Crouch_FourFeet) // FUNCTION: SHH 0x10b83980
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Crouch_FourFeet, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b83a60
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Crouch_FourFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b83a80

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Crouch_FourFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b83ac0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Crouch_FourFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b83ae0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Crouch_FourFeet, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b83b10
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Crouch_FourFeet, char_script_Human) // FUNCTION: SHH 0x10b83b30

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Crouch_FourFeet)








// Elle climbs up a 4-foot ledge, then returns to normal behavior. Attacks cannot harm her meanwhile.
short sq_idx_IMS_Female_Ledge_4ftUp;
SCRIPT_SEQUENCE(seq_IMS_Female_Ledge_4ftUp, char_script_Human, "IMS_Female_Ledge_4ftUp", sq_idx_IMS_Female_Ledge_4ftUp) // FUNCTION: SHH 0x10b83b60

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ledge_4ftUp) // FUNCTION: SHH 0x10b83bb0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);


	m_animName = "IMS_ELL_LedgeUp_4ft";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ledge_4ftUp) // FUNCTION: SHH 0x10b83bf0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b83cd0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b83cf0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b83d30

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b83d50


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftUp, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b83d80
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ledge_4ftUp, char_script_Human) // FUNCTION: SHH 0x10b83da0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ledge_4ftUp)


// Elle climbs down a 4-foot ledge, then returns to normal behavior. Attacks cannot harm her meanwhile.
short sq_idx_IMS_Female_Ledge_4ftDown;
SCRIPT_SEQUENCE(seq_IMS_Female_Ledge_4ftDown, char_script_Human, "IMS_Female_Ledge_4ftDown", sq_idx_IMS_Female_Ledge_4ftDown) // FUNCTION: SHH 0x10b83dd0

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ledge_4ftDown) // FUNCTION: SHH 0x10b83e20
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);


	m_animName = "IMS_ELL_LedgeDown_4ft";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ledge_4ftDown) // FUNCTION: SHH 0x10b83e60
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b83f40
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b83f60

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b83fa0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b83fc0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftDown, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b83ff0
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ledge_4ftDown, char_script_Human) // FUNCTION: SHH 0x10b84010

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ledge_4ftDown)



// Elle climbs up an 8-foot ledge, then returns to normal behavior. Attacks cannot harm her meanwhile.
short sq_idx_IMS_Female_Ledge_8ftUp;
SCRIPT_SEQUENCE(seq_IMS_Female_Ledge_8ftUp, char_script_Human, "IMS_Female_Ledge_8ftUp", sq_idx_IMS_Female_Ledge_8ftUp) // FUNCTION: SHH 0x10b84040

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ledge_8ftUp) // FUNCTION: SHH 0x10b84090
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);


	m_animName = "IMS_ELL_LedgeUp_8ft";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ledge_8ftUp) // FUNCTION: SHH 0x10b840d0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b841b0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b841d0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b84210

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b84230


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftUp, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b84260
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ledge_8ftUp, char_script_Human) // FUNCTION: SHH 0x10b84280

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ledge_8ftUp)


// Elle climbs down an 8-foot ledge, then returns to normal behavior. Attacks cannot harm her meanwhile.
short sq_idx_IMS_Female_Ledge_8ftDown;
SCRIPT_SEQUENCE(seq_IMS_Female_Ledge_8ftDown, char_script_Human, "IMS_Female_Ledge_8ftDown", sq_idx_IMS_Female_Ledge_8ftDown) // FUNCTION: SHH 0x10b842b0

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ledge_8ftDown) // FUNCTION: SHH 0x10b84300
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);


	m_animName = "IMS_ELL_LedgeDown_8ft";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ledge_8ftDown) // FUNCTION: SHH 0x10b84340
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b84420
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b84440

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b84480

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b844a0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftDown, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b844d0
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ledge_8ftDown, char_script_Human) // FUNCTION: SHH 0x10b844f0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ledge_8ftDown)



// Elle climbs down a 12-foot ledge, then returns to normal behavior. Attacks cannot harm her meanwhile.
short sq_idx_IMS_Female_Ledge_12ftDown;
SCRIPT_SEQUENCE(seq_IMS_Female_Ledge_12ftDown, char_script_Human, "IMS_Female_Ledge_12ftDown", sq_idx_IMS_Female_Ledge_12ftDown) // FUNCTION: SHH 0x10b84520

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ledge_12ftDown) // FUNCTION: SHH 0x10b84570
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "ims_ell_ledgedown_12ft";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ledge_12ftDown) // FUNCTION: SHH 0x10b845b0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_12ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b84690
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b846b0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b846f0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b84710


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_12ftDown, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b84740
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ledge_12ftDown, char_script_Human) // FUNCTION: SHH 0x10b84760

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ledge_12ftDown)






// Elle climbs up a 12-foot ladder, then returns to normal behavior. The climb speeds up to 1.5 times normal
// speed by the middle and slows down again toward the end.
short sq_idx_IMS_Female_Ladder_12ftUp;
SCRIPT_SEQUENCE(seq_IMS_Female_Ladder_12ftUp, char_script_Human, "IMS_Female_Ladder_12ftUp", sq_idx_IMS_Female_Ladder_12ftUp) // FUNCTION: SHH 0x10b84790

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ladder_12ftUp) // FUNCTION: SHH 0x10b847e0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ELL_Ladder_12ft_ClimbUp";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ladder_12ftUp) // FUNCTION: SHH 0x10b84820
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b84900
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b84920

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b84960

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b84980


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftUp, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b849b0

SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ladder_12ftUp, char_script_Human) // FUNCTION: SHH 0x10b849e0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ladder_12ftUp)

// Elle climbs down a 12-foot ladder, then returns to normal behavior. As on the way up, she is fastest in the
// middle.
short sq_idx_IMS_Female_Ladder_12ftDown;
SCRIPT_SEQUENCE(seq_IMS_Female_Ladder_12ftDown, char_script_Human, "IMS_Female_Ladder_12ftDown", sq_idx_IMS_Female_Ladder_12ftDown) // FUNCTION: SHH 0x10b84a10

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ladder_12ftDown) // FUNCTION: SHH 0x10b84a60
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ELL_Ladder_12ft_ClimbDown";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ladder_12ftDown) // FUNCTION: SHH 0x10b84aa0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b84b80
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b84ba0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b84be0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b84c00


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftDown, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b84c30

SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ladder_12ftDown, char_script_Human) // FUNCTION: SHH 0x10b84c60

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ladder_12ftDown)


// Elle climbs up a 20-foot ladder, then returns to normal behavior. The speed rises to 1.5 times normal by the
// middle and falls again.
short sq_idx_IMS_Female_Ladder_20ftUp;
SCRIPT_SEQUENCE(seq_IMS_Female_Ladder_20ftUp, char_script_Human, "IMS_Female_Ladder_20ftUp", sq_idx_IMS_Female_Ladder_20ftUp) // FUNCTION: SHH 0x10b84c90

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ladder_20ftUp) // FUNCTION: SHH 0x10b84ce0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ELL_Ladder_20ft_ClimbUp";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ladder_20ftUp) // FUNCTION: SHH 0x10b84d20
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b84e00
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b84e20

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b84e60

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b84e80


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftUp, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b84eb0

SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ladder_20ftUp, char_script_Human) // FUNCTION: SHH 0x10b84ee0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ladder_20ftUp)

// Elle climbs down a 20-foot ladder, then returns to normal behavior, with the same change of speed as on the
// way up.
short sq_idx_IMS_Female_Ladder_20ftDown;
SCRIPT_SEQUENCE(seq_IMS_Female_Ladder_20ftDown, char_script_Human, "IMS_Female_Ladder_20ftDown", sq_idx_IMS_Female_Ladder_20ftDown) // FUNCTION: SHH 0x10b84f10

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ladder_20ftDown) // FUNCTION: SHH 0x10b84f60
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ELL_Ladder_20ft_ClimbDown";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ladder_20ftDown) // FUNCTION: SHH 0x10b84fa0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b85080
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b850a0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b850e0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b85100


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftDown, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b85130

SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ladder_20ftDown, char_script_Human) // FUNCTION: SHH 0x10b85160

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ladder_20ftDown)







// Elle squeezes through a narrow gap (short version), then returns to normal behavior. Attacks cannot harm her
// meanwhile.
short sq_idx_IMS_Female_SqueezeThrough_Short;
SCRIPT_SEQUENCE(seq_IMS_Female_SqueezeThrough_Short, char_script_Human, "IMS_Female_SqueezeThrough_Short", sq_idx_IMS_Female_SqueezeThrough_Short) // FUNCTION: SHH 0x10b85190

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_SqueezeThrough_Short) // FUNCTION: SHH 0x10b851e0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ELL_Squeeze_Through_Short";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_SqueezeThrough_Short) // FUNCTION: SHH 0x10b85220
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_SqueezeThrough_Short, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b85300
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_SqueezeThrough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b85320

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_SqueezeThrough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b85360

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_SqueezeThrough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b85380


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_SqueezeThrough_Short, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b853b0
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_SqueezeThrough_Short, char_script_Human) // FUNCTION: SHH 0x10b853d0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_SqueezeThrough_Short)


























// Elle sits in the police car in panic. At the end of the clip the car goes to its "Scared" state, whose own
// clip leads back here, so the two alternate.
short sq_idx_IMS_Elle_Car_Panicked;
SCRIPT_SEQUENCE(seq_IMS_Elle_Car_Panicked, char_script_Human, "IMS_Elle_Car_Panicked", sq_idx_IMS_Elle_Car_Panicked) // FUNCTION: SHH 0x10b85400

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Car_Panicked) // FUNCTION: SHH 0x10b85450
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_policecar_idle_paniced";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Car_Panicked) // FUNCTION: SHH 0x10b85480
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Panicked, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b85560
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Panicked, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b85580

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Panicked, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b855c0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Panicked, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Scared", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b855e0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Panicked, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b85610
SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Car_Panicked, char_script_Human) // FUNCTION: SHH 0x10b85630

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Car_Panicked)


// Elle sits in the police car, scared. At the end of the clip the car goes to its "Panicked" state.
short sq_idx_IMS_Elle_Car_Scared;
SCRIPT_SEQUENCE(seq_IMS_Elle_Car_Scared, char_script_Human, "IMS_Elle_Car_Scared", sq_idx_IMS_Elle_Car_Scared) // FUNCTION: SHH 0x10b85660

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Car_Scared) // FUNCTION: SHH 0x10b856b0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_policecar_idle_scared";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Car_Scared) // FUNCTION: SHH 0x10b856e0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Scared, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b857c0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Scared, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b857e0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Scared, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b85820

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Scared, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Panicked", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b85840


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Scared, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b85870
SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Car_Scared, char_script_Human) // FUNCTION: SHH 0x10b85890

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Car_Scared)


// Elle waves from the police car, then goes on to the "Scared" state.
short sq_idx_IMS_Elle_Car_Wave;
SCRIPT_SEQUENCE(seq_IMS_Elle_Car_Wave, char_script_Human, "IMS_Elle_Car_Wave", sq_idx_IMS_Elle_Car_Wave) // FUNCTION: SHH 0x10b858c0

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Car_Wave) // FUNCTION: SHH 0x10b85910
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_policecar_wave";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Car_Wave) // FUNCTION: SHH 0x10b85940
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Wave, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b85a20
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Wave, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b85a40

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Wave, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b85a80

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Wave, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Scared", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b85aa0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Wave, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b85ad0
SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Car_Wave, char_script_Human) // FUNCTION: SHH 0x10b85af0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Car_Wave)

// Elle sits still in the torture chair. First of four clips that follow each other in a circle: idle, thrash,
// squirm and head shake. The chair's state "Thrash" comes next.
short sq_idx_IMS_Elle_Chair_Idle;
SCRIPT_SEQUENCE(seq_IMS_Elle_Chair_Idle, char_script_Human, "IMS_Elle_Chair_Idle", sq_idx_IMS_Elle_Chair_Idle) // FUNCTION: SHH 0x10b85b20

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Chair_Idle) // FUNCTION: SHH 0x10b85b70
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ga_ell_torturechair_idle";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Chair_Idle) // FUNCTION: SHH 0x10b85ba0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b85c80
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b85ca0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b85ce0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Thrash", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b85d00



	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b85d30
SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Chair_Idle, char_script_Human) // FUNCTION: SHH 0x10b85d50

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Chair_Idle)


// Elle thrashes in the torture chair, then goes on to the state "Squirm".
short sq_idx_IMS_Elle_Chair_Thrash;
SCRIPT_SEQUENCE(seq_IMS_Elle_Chair_Thrash, char_script_Human, "IMS_Elle_Chair_Thrash", sq_idx_IMS_Elle_Chair_Thrash) // FUNCTION: SHH 0x10b85d80

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Chair_Thrash) // FUNCTION: SHH 0x10b85dd0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ga_ell_torturechair_thrash";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Chair_Thrash) // FUNCTION: SHH 0x10b85e00
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Thrash, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b85ee0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Thrash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b85f00

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Thrash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b85f40

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Thrash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Squirm", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b85f60


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Thrash, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b85f90
SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Chair_Thrash, char_script_Human) // FUNCTION: SHH 0x10b85fb0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Chair_Thrash)


// Elle squirms in the torture chair, then goes on to the state "Headshake".
short sq_idx_IMS_Elle_Chair_Squirm;
SCRIPT_SEQUENCE(seq_IMS_Elle_Chair_Squirm, char_script_Human, "IMS_Elle_Chair_Squirm", sq_idx_IMS_Elle_Chair_Squirm) // FUNCTION: SHH 0x10b85fe0

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Chair_Squirm) // FUNCTION: SHH 0x10b86030
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ga_ell_torturechair_squirm";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Chair_Squirm) // FUNCTION: SHH 0x10b86060
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Squirm, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b86140
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Squirm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b86160

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Squirm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b861a0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Squirm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Headshake", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b861c0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Squirm, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b861f0
SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Chair_Squirm, char_script_Human) // FUNCTION: SHH 0x10b86210

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Chair_Squirm)


// Elle shakes her head in the torture chair, then goes back to the state "Idle".
short sq_idx_IMS_Elle_Chair_HeadShake;
SCRIPT_SEQUENCE(seq_IMS_Elle_Chair_HeadShake, char_script_Human, "IMS_Elle_Chair_HeadShake", sq_idx_IMS_Elle_Chair_HeadShake) // FUNCTION: SHH 0x10b86240

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Chair_HeadShake) // FUNCTION: SHH 0x10b86290
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ga_ell_torturechair_headshake";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Chair_HeadShake) // FUNCTION: SHH 0x10b862c0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_HeadShake, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b863a0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_HeadShake, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b863c0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_HeadShake, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b86400

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_HeadShake, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Idle", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b86420


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_HeadShake, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b86450
SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Chair_HeadShake, char_script_Human) // FUNCTION: SHH 0x10b86470

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Chair_HeadShake)
