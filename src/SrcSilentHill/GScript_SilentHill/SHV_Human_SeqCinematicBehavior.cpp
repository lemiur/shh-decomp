// SHV_Human_SeqCinematicBehavior.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"
















// Plays the first fear reaction once, then returns to normal behaviour.
short sq_idx_Human_R1_Fear;
SCRIPT_SEQUENCE(seq_Human_R1_Fear, char_script_Human, "Human_R1_Fear", sq_idx_Human_R1_Fear) // FUNCTION: SHH 0x10b07340

SCRIPT_SEQUENCE_INIT(seq_Human_R1_Fear) // FUNCTION: SHH 0x10b07390
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R1_Fear";

SCRIPT_SEQUENCE_EVENTS(seq_Human_R1_Fear) // FUNCTION: SHH 0x10b073c0
	SCRIPT_SEQUENCE_EVENT(seq_Human_R1_Fear, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b07460
	SCRIPT_SEQUENCE_EVENT(seq_Human_R1_Fear, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b07480


	SCRIPT_SEQUENCE_EVENT(seq_Human_R1_Fear, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b074b0
SCRIPT_SEQUENCE_TICK(seq_Human_R1_Fear, char_script_Human) // FUNCTION: SHH 0x10b074d0

SCRIPT_SEQUENCE_INSTANCE(seq_Human_R1_Fear)


// Plays the second fear reaction once, then returns to normal behaviour.
short sq_idx_Human_R2_Fear;
SCRIPT_SEQUENCE(seq_Human_R2_Fear, char_script_Human, "Human_R2_Fear", sq_idx_Human_R2_Fear) // FUNCTION: SHH 0x10b07500

SCRIPT_SEQUENCE_INIT(seq_Human_R2_Fear) // FUNCTION: SHH 0x10b07550
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R2_Fear";

SCRIPT_SEQUENCE_EVENTS(seq_Human_R2_Fear) // FUNCTION: SHH 0x10b07580
	SCRIPT_SEQUENCE_EVENT(seq_Human_R2_Fear, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b07620
	SCRIPT_SEQUENCE_EVENT(seq_Human_R2_Fear, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b07640


	SCRIPT_SEQUENCE_EVENT(seq_Human_R2_Fear, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b07670
SCRIPT_SEQUENCE_TICK(seq_Human_R2_Fear, char_script_Human) // FUNCTION: SHH 0x10b07690

SCRIPT_SEQUENCE_INSTANCE(seq_Human_R2_Fear)


// Start of the longest fear reaction, which goes on to Human_R3_Fear_Loop. Order soldiers play it when their
// "OrderFear" script runs.
short sq_idx_Human_R3_Fear_In;
SCRIPT_SEQUENCE(seq_Human_R3_Fear_In, char_script_Human, "Human_R3_Fear_In", sq_idx_Human_R3_Fear_In) // FUNCTION: SHH 0x10b076c0

SCRIPT_SEQUENCE_INIT(seq_Human_R3_Fear_In) // FUNCTION: SHH 0x10b07710
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R3_Fear_In";

SCRIPT_SEQUENCE_EVENTS(seq_Human_R3_Fear_In) // FUNCTION: SHH 0x10b07740
	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b077e0
	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Human_R3_Fear_Loop, 0, 10, false);) // FUNCTION: SHH 0x10b07800


	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b07830
SCRIPT_SEQUENCE_TICK(seq_Human_R3_Fear_In, char_script_Human) // FUNCTION: SHH 0x10b07850

SCRIPT_SEQUENCE_INSTANCE(seq_Human_R3_Fear_In)

// Middle part of the third fear reaction. The tick limit is tested the wrong way round for a hold of 150 ticks,
// so it goes on to Human_R3_Fear_Out at the first tick.
short sq_idx_Human_R3_Fear_Loop;
SCRIPT_SEQUENCE(seq_Human_R3_Fear_Loop, char_script_Human, "Human_R3_Fear_Loop", sq_idx_Human_R3_Fear_Loop) // FUNCTION: SHH 0x10b07880

SCRIPT_SEQUENCE_INIT(seq_Human_R3_Fear_Loop) // FUNCTION: SHH 0x10b078d0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R3_Fear_Loop";

SCRIPT_SEQUENCE_EVENTS(seq_Human_R3_Fear_Loop) // FUNCTION: SHH 0x10b07900
	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_Loop, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b079c0
	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_Loop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10b079e0


	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_Loop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10b07a10


	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_Loop, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b07a40
SCRIPT_SEQUENCE_TICK(seq_Human_R3_Fear_Loop, char_script_Human) // FUNCTION: SHH 0x10b07a60
	c.tTicksSpentInSeq++; if ((c.tTicksSpentInSeq <= 150)) { c.Blend(sq_idx_Human_R3_Fear_Out, 0, 10, false); }



SCRIPT_SEQUENCE_INSTANCE(seq_Human_R3_Fear_Loop)


// End of the third fear reaction, then back to normal behaviour.
short sq_idx_Human_R3_Fear_Out;
SCRIPT_SEQUENCE(seq_Human_R3_Fear_Out, char_script_Human, "Human_R3_Fear_Out", sq_idx_Human_R3_Fear_Out) // FUNCTION: SHH 0x10b07ad0

SCRIPT_SEQUENCE_INIT(seq_Human_R3_Fear_Out) // FUNCTION: SHH 0x10b07b20
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R3_Fear_Out";

SCRIPT_SEQUENCE_EVENTS(seq_Human_R3_Fear_Out) // FUNCTION: SHH 0x10b07b50
	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b07bf0
	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b07c10


	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_Out, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b07c40
SCRIPT_SEQUENCE_TICK(seq_Human_R3_Fear_Out, char_script_Human) // FUNCTION: SHH 0x10b07c60

SCRIPT_SEQUENCE_INSTANCE(seq_Human_R3_Fear_Out)








// Crouches down in fear, then goes on to Human_Cower_Loop.
short sq_idx_Human_Cower_In;
SCRIPT_SEQUENCE(seq_Human_Cower_In, char_script_Human, "Human_Cower_In", sq_idx_Human_Cower_In) // FUNCTION: SHH 0x10b07c90

SCRIPT_SEQUENCE_INIT(seq_Human_Cower_In) // FUNCTION: SHH 0x10b07ce0
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Cower_In";

SCRIPT_SEQUENCE_EVENTS(seq_Human_Cower_In) // FUNCTION: SHH 0x10b07d10
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b07db0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Human_Cower_Loop, 0, 10, false);) // FUNCTION: SHH 0x10b07dd0


	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b07e00
SCRIPT_SEQUENCE_TICK(seq_Human_Cower_In, char_script_Human) // FUNCTION: SHH 0x10b07e20

SCRIPT_SEQUENCE_INSTANCE(seq_Human_Cower_In)

// Cowering loop. The tick limit is tested the wrong way round for a hold of 150 ticks, so it goes on to
// Human_Cower_Out at the first tick.
short sq_idx_Human_Cower_Loop;
SCRIPT_SEQUENCE(seq_Human_Cower_Loop, char_script_Human, "Human_Cower_Loop", sq_idx_Human_Cower_Loop) // FUNCTION: SHH 0x10b07e50

SCRIPT_SEQUENCE_INIT(seq_Human_Cower_Loop) // FUNCTION: SHH 0x10b07ea0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Cower_Loop";

SCRIPT_SEQUENCE_EVENTS(seq_Human_Cower_Loop) // FUNCTION: SHH 0x10b07ed0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_Loop, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b07f90
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_Loop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10b07fb0


	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_Loop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10b07fe0


	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_Loop, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b08010
SCRIPT_SEQUENCE_TICK(seq_Human_Cower_Loop, char_script_Human) // FUNCTION: SHH 0x10b08030
	c.tTicksSpentInSeq++; if ((c.tTicksSpentInSeq <= 150)) { c.Blend(sq_idx_Human_Cower_Out, 0, 10, false); }



SCRIPT_SEQUENCE_INSTANCE(seq_Human_Cower_Loop)


// Gets up from cowering, then returns to normal behaviour.
short sq_idx_Human_Cower_Out;
SCRIPT_SEQUENCE(seq_Human_Cower_Out, char_script_Human, "Human_Cower_Out", sq_idx_Human_Cower_Out) // FUNCTION: SHH 0x10b080a0

SCRIPT_SEQUENCE_INIT(seq_Human_Cower_Out) // FUNCTION: SHH 0x10b080f0
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Cower_Out";

SCRIPT_SEQUENCE_EVENTS(seq_Human_Cower_Out) // FUNCTION: SHH 0x10b08120
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b081c0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b081e0


	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_Out, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b08210
SCRIPT_SEQUENCE_TICK(seq_Human_Cower_Out, char_script_Human) // FUNCTION: SHH 0x10b08230

SCRIPT_SEQUENCE_INSTANCE(seq_Human_Cower_Out)








// Gesture: points ahead, then returns to normal behaviour.
short sq_idx_Human_Gesture_PointAhead;
SCRIPT_SEQUENCE(seq_Human_Gesture_PointAhead, char_script_Human, "Human_Gesture_PointAhead", sq_idx_Human_Gesture_PointAhead) // FUNCTION: SHH 0x10b08260

SCRIPT_SEQUENCE_INIT(seq_Human_Gesture_PointAhead) // FUNCTION: SHH 0x10b082b0
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Gesture_PointAhead";

SCRIPT_SEQUENCE_EVENTS(seq_Human_Gesture_PointAhead) // FUNCTION: SHH 0x10b082e0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_PointAhead, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b08380
	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_PointAhead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b083a0


	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_PointAhead, char_script_Human, TFrameRangeCondition condition(10, 105, -1), ) // FUNCTION: SHH 0x10b083d0
SCRIPT_SEQUENCE_TICK(seq_Human_Gesture_PointAhead, char_script_Human) // FUNCTION: SHH 0x10b083f0

SCRIPT_SEQUENCE_INSTANCE(seq_Human_Gesture_PointAhead)


// Gesture: points down, then returns to normal behaviour.
short sq_idx_Human_Gesture_PointDown;
SCRIPT_SEQUENCE(seq_Human_Gesture_PointDown, char_script_Human, "Human_Gesture_PointDown", sq_idx_Human_Gesture_PointDown) // FUNCTION: SHH 0x10b08420

SCRIPT_SEQUENCE_INIT(seq_Human_Gesture_PointDown) // FUNCTION: SHH 0x10b08470
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Gesture_PointDown";

SCRIPT_SEQUENCE_EVENTS(seq_Human_Gesture_PointDown) // FUNCTION: SHH 0x10b084a0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_PointDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b08540
	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_PointDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b08560


	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_PointDown, char_script_Human, TFrameRangeCondition condition(10, 95, -1), ) // FUNCTION: SHH 0x10b08590
SCRIPT_SEQUENCE_TICK(seq_Human_Gesture_PointDown, char_script_Human) // FUNCTION: SHH 0x10b085b0

SCRIPT_SEQUENCE_INSTANCE(seq_Human_Gesture_PointDown)


// Gesture: signals others to halt, then returns to normal behaviour.
short sq_idx_Human_Gesture_Halt;
SCRIPT_SEQUENCE(seq_Human_Gesture_Halt, char_script_Human, "Human_Gesture_Halt", sq_idx_Human_Gesture_Halt) // FUNCTION: SHH 0x10b085e0

SCRIPT_SEQUENCE_INIT(seq_Human_Gesture_Halt) // FUNCTION: SHH 0x10b08630
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Gesture_Halt";

SCRIPT_SEQUENCE_EVENTS(seq_Human_Gesture_Halt) // FUNCTION: SHH 0x10b08660
	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_Halt, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b08700
	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_Halt, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b08720


	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_Halt, char_script_Human, TFrameRangeCondition condition(10, 75, -1), ) // FUNCTION: SHH 0x10b08750
SCRIPT_SEQUENCE_TICK(seq_Human_Gesture_Halt, char_script_Human) // FUNCTION: SHH 0x10b08770

SCRIPT_SEQUENCE_INSTANCE(seq_Human_Gesture_Halt)


// Gesture: signals others to follow, then returns to normal behaviour.
short sq_idx_Human_Gesture_Follow;
SCRIPT_SEQUENCE(seq_Human_Gesture_Follow, char_script_Human, "Human_Gesture_Follow", sq_idx_Human_Gesture_Follow) // FUNCTION: SHH 0x10b087a0

SCRIPT_SEQUENCE_INIT(seq_Human_Gesture_Follow) // FUNCTION: SHH 0x10b087f0
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Gesture_Follow";

SCRIPT_SEQUENCE_EVENTS(seq_Human_Gesture_Follow) // FUNCTION: SHH 0x10b08820
	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_Follow, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b088c0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_Follow, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b088e0


	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_Follow, char_script_Human, TFrameRangeCondition condition(10, 60, -1), ) // FUNCTION: SHH 0x10b08910
SCRIPT_SEQUENCE_TICK(seq_Human_Gesture_Follow, char_script_Human) // FUNCTION: SHH 0x10b08930

SCRIPT_SEQUENCE_INSTANCE(seq_Human_Gesture_Follow)

// Pushes a button on a keypad, then returns to normal behaviour. The clip only plays; the push itself triggers
// nothing here.
short sq_idx_Alex_Push_Button;
SCRIPT_SEQUENCE(seq_Alex_Push_Button, char_script_Human, "Alex_Push_Button", sq_idx_Alex_Push_Button) // FUNCTION: SHH 0x10b08960

SCRIPT_SEQUENCE_INIT(seq_Alex_Push_Button) // FUNCTION: SHH 0x10b089b0
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "INV_KeyPad_Push";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Push_Button) // FUNCTION: SHH 0x10b089e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Push_Button, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b08ae0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Push_Button, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10b08b00
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Push_Button, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b08b20


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Push_Button, char_script_Human, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10b08b50
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Push_Button, char_script_Human, TFrameRangeCondition condition(16, 0, -1), ) // FUNCTION: SHH 0x10b08b70
SCRIPT_SEQUENCE_TICK(seq_Alex_Push_Button, char_script_Human) // FUNCTION: SHH 0x10b08b90

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Push_Button)
short sq_idx_Alex_HeadPain_In;
SCRIPT_SEQUENCE(seq_Alex_HeadPain_In, char_script_Human, "Alex_HeadPain_In", sq_idx_Alex_HeadPain_In) // FUNCTION: SHH 0x10b08bc0

SCRIPT_SEQUENCE_INIT(seq_Alex_HeadPain_In) // FUNCTION: SHH 0x10b08c10
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_HeadPain_In";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_HeadPain_In) // FUNCTION: SHH 0x10b08c40
	SCRIPT_SEQUENCE_EVENT(seq_Alex_HeadPain_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b08ce0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_HeadPain_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b08d00


	SCRIPT_SEQUENCE_EVENT(seq_Alex_HeadPain_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b08d30
SCRIPT_SEQUENCE_TICK(seq_Alex_HeadPain_In, char_script_Human) // FUNCTION: SHH 0x10b08d50

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_HeadPain_In)
// Recovers from the headache clip of Alex_HeadPain_In, then returns to normal behaviour.
short sq_idx_Alex_HeadPain_Out;
SCRIPT_SEQUENCE(seq_Alex_HeadPain_Out, char_script_Human, "Alex_HeadPain_Out", sq_idx_Alex_HeadPain_Out) // FUNCTION: SHH 0x10b08d80

SCRIPT_SEQUENCE_INIT(seq_Alex_HeadPain_Out) // FUNCTION: SHH 0x10b08dd0
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_HeadPain_Out";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_HeadPain_Out) // FUNCTION: SHH 0x10b08e00
	SCRIPT_SEQUENCE_EVENT(seq_Alex_HeadPain_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b08ea0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_HeadPain_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b08ec0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_HeadPain_Out, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b08ef0
SCRIPT_SEQUENCE_TICK(seq_Alex_HeadPain_Out, char_script_Human) // FUNCTION: SHH 0x10b08f10

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_HeadPain_Out)
