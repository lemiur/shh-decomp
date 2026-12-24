// SHV_Elle_SeqCinematic.cpp
#include "SHV_ElleCharacter.h"
#include "AutoGenCharSeq.h"










// Elle makes a gesture for help, then returns to normal behaviour.
short sq_idx_Elle_Help;
SCRIPT_SEQUENCE(seq_Elle_Help, char_script_Elle, "Elle_Help", sq_idx_Elle_Help) // FUNCTION: SHH 0x10912070

SCRIPT_SEQUENCE_INIT(seq_Elle_Help) // FUNCTION: SHH 0x109120c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_Guesture_Help";


SCRIPT_SEQUENCE_EVENTS(seq_Elle_Help) // FUNCTION: SHH 0x10912140
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Help, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x109121e0
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Help, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10912200



	SCRIPT_SEQUENCE_EVENT(seq_Elle_Help, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10912230
SCRIPT_SEQUENCE_TICK(seq_Elle_Help, char_script_Elle) // FUNCTION: SHH 0x10912250

SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Help)


// Elle points at something, then returns to normal behaviour.
short sq_idx_Elle_Point;
SCRIPT_SEQUENCE(seq_Elle_Point, char_script_Elle, "Elle_Point", sq_idx_Elle_Point) // FUNCTION: SHH 0x10912280

SCRIPT_SEQUENCE_INIT(seq_Elle_Point) // FUNCTION: SHH 0x109122d0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_Guesture_Point";


SCRIPT_SEQUENCE_EVENTS(seq_Elle_Point) // FUNCTION: SHH 0x10912350
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Point, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x109123f0
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Point, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10912410


	SCRIPT_SEQUENCE_EVENT(seq_Elle_Point, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10912440
SCRIPT_SEQUENCE_TICK(seq_Elle_Point, char_script_Elle) // FUNCTION: SHH 0x10912460

SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Point)


// Elle takes a look around, then returns to normal behaviour.
short sq_idx_Elle_Look_Around;
SCRIPT_SEQUENCE(seq_Elle_Look_Around, char_script_Elle, "Elle_Look_Around", sq_idx_Elle_Look_Around) // FUNCTION: SHH 0x10912490

SCRIPT_SEQUENCE_INIT(seq_Elle_Look_Around) // FUNCTION: SHH 0x109124e0
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ell_look";

SCRIPT_SEQUENCE_EVENTS(seq_Elle_Look_Around) // FUNCTION: SHH 0x10912510
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Look_Around, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x109125b0
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Look_Around, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109125d0


	SCRIPT_SEQUENCE_EVENT(seq_Elle_Look_Around, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10912600
SCRIPT_SEQUENCE_TICK(seq_Elle_Look_Around, char_script_Elle) // FUNCTION: SHH 0x10912620

SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Look_Around)

// First fidget of a scared Elle. Returns to normal behaviour at the end, or at once on a button press or a move
// of the stick.
short sq_idx_Elle_Scared_Fidget1;
SCRIPT_SEQUENCE(seq_Elle_Scared_Fidget1, char_script_Elle, "Elle_Scared_Fidget1", sq_idx_Elle_Scared_Fidget1) // FUNCTION: SHH 0x10912650

SCRIPT_SEQUENCE_INIT(seq_Elle_Scared_Fidget1) // FUNCTION: SHH 0x109126a0
	m_ScriptBinds.Add(TString("charElle"));
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ell_scared_fidget1";

SCRIPT_SEQUENCE_EVENTS(seq_Elle_Scared_Fidget1) // FUNCTION: SHH 0x10912720
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Fidget1, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x109127c0
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Fidget1, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109127e0


	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Fidget1, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10912810
SCRIPT_SEQUENCE_TICK(seq_Elle_Scared_Fidget1, char_script_Elle) // FUNCTION: SHH 0x10912830
	if (c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || !(c.replicatedControls.ctrlCameraSpeed <= 0.1f)) { c.BlendFromCommittedState(-1, -1); }


SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Scared_Fidget1)

// Second fidget of a scared Elle. Returns to normal behaviour at the end, or at once on a button press or a
// move of the stick.
short sq_idx_Elle_Scared_Fidget2;
SCRIPT_SEQUENCE(seq_Elle_Scared_Fidget2, char_script_Elle, "Elle_Scared_Fidget2", sq_idx_Elle_Scared_Fidget2) // FUNCTION: SHH 0x10912950

SCRIPT_SEQUENCE_INIT(seq_Elle_Scared_Fidget2) // FUNCTION: SHH 0x109129a0
	m_ScriptBinds.Add(TString("charElle"));
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ell_scared_fidget2";

SCRIPT_SEQUENCE_EVENTS(seq_Elle_Scared_Fidget2) // FUNCTION: SHH 0x10912a20
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Fidget2, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x10912ac0
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Fidget2, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10912ae0


	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Fidget2, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10912b10
SCRIPT_SEQUENCE_TICK(seq_Elle_Scared_Fidget2, char_script_Elle) // FUNCTION: SHH 0x10912b30
	if (c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || !(c.replicatedControls.ctrlCameraSpeed <= 0.1f))
	{
		c.BlendFromCommittedState(-1, -1);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Scared_Fidget2)

// Idle of a scared Elle. In 5 of 12 cases it goes straight to a look around or a fidget instead, and at the end
// of the clip it does so in 4 of 5 cases.
short sq_idx_Elle_Scared_Idle;
SCRIPT_SEQUENCE(seq_Elle_Scared_Idle, char_script_Elle, "Elle_Scared_Idle", sq_idx_Elle_Scared_Idle) // FUNCTION: SHH 0x10912c50

SCRIPT_SEQUENCE_INIT(seq_Elle_Scared_Idle) // FUNCTION: SHH 0x10912ca0
	m_ScriptBinds.Add(TString("charElle"));
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "ell_scared_fidget1";


SCRIPT_SEQUENCE_EVENTS(seq_Elle_Scared_Idle) // FUNCTION: SHH 0x10912d30
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Idle, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x10912df0
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Idle, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Enter), // FUNCTION: SHH 0x10912e10
		int i = c.giRandom(0, 11);
		if (i > 6 && i < 10)
			c.Blend(sq_idx_Elle_Scared_Look, 0, 30, false);
		else if (i > 9)
			c.Blend(sq_idx_Elle_Scared_Fidget2, 0, 30, false);)
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Idle, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), // FUNCTION: SHH 0x10912e80
		switch (c.giRandom(0, 4))
		{
		break; // The generated switch places a break before its first case.
		case 1: case 2:
			c.Blend(sq_idx_Elle_Scared_Look, 0, 10, false); break;
		case 3: case 4:
			c.Blend(sq_idx_Elle_Scared_Fidget2, 0, 10, false); break;
		})
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Idle, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10912f00
SCRIPT_SEQUENCE_TICK(seq_Elle_Scared_Idle, char_script_Elle) // FUNCTION: SHH 0x10912f20

SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Scared_Idle)

// A scared Elle looks around. Returns to normal behaviour at the end, or at once on a button press or a move of
// the stick.
short sq_idx_Elle_Scared_Look;
SCRIPT_SEQUENCE(seq_Elle_Scared_Look, char_script_Elle, "Elle_Scared_Look", sq_idx_Elle_Scared_Look) // FUNCTION: SHH 0x10912f50

SCRIPT_SEQUENCE_INIT(seq_Elle_Scared_Look) // FUNCTION: SHH 0x10912fa0
	m_ScriptBinds.Add(TString("charElle"));
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ell_scared_look2";

SCRIPT_SEQUENCE_EVENTS(seq_Elle_Scared_Look) // FUNCTION: SHH 0x10913020
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Look, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x109130c0
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Look, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109130e0


	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Look, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10913110
SCRIPT_SEQUENCE_TICK(seq_Elle_Scared_Look, char_script_Elle) // FUNCTION: SHH 0x10913130
	if (c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || !(c.replicatedControls.ctrlCameraSpeed <= 0.1f)) { c.BlendFromCommittedState(-1, -1); }


SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Scared_Look)
