// SHV_Judge_SeqGrappleIMS.cpp
#include "SHV_JudgeCharacter.h"



// The Judge's part of the torture chair scene while Alex sits still: she takes the power drill in her hand and
// lets it spin. Collisions are off from here on.
short sq_idx_IMS_Alex_Chair_Idle_GR;
SCRIPT_SEQUENCE(seq_IMS_Alex_Chair_Idle_GR, char_script_Judge, "IMS_Alex_Chair_Idle_GR", sq_idx_IMS_Alex_Chair_Idle_GR) // FUNCTION: SHH 0x109317e0

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Chair_Idle_GR) // FUNCTION: SHH 0x10931830
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);


	m_animName = "IMS_TortureChairS1_Drill_Judge";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Chair_Idle_GR) // FUNCTION: SHH 0x10931860
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GR, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10931920
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions(); c.Inventory_EquipID(c.Weapon_GetID("powerdrill"), true, 0, false); c.Inventory_PlayAnimation("drill_rotate", c.IV.Current_PickupID, 0.0f, 0, true, 1.0f);) // FUNCTION: SHH 0x10931940







	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Exit), int a = 1;) // FUNCTION: SHH 0x109319b0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GR, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109319d0
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Chair_Idle_GR, char_script_Judge) // FUNCTION: SHH 0x109319f0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Chair_Idle_GR)


// The Judge's part while Alex pulls at the straps of the chair. The drill keeps spinning.
short sq_idx_IMS_Alex_Chair_Struggle_Straps_GR;
SCRIPT_SEQUENCE(seq_IMS_Alex_Chair_Struggle_Straps_GR, char_script_Judge, "IMS_Alex_Chair_Struggle_Straps_GR", sq_idx_IMS_Alex_Chair_Struggle_Straps_GR) // FUNCTION: SHH 0x10931a20

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Chair_Struggle_Straps_GR) // FUNCTION: SHH 0x10931a70
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);


	m_animName = "IMS_TortureChairS1_Struggle_Judge";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Chair_Struggle_Straps_GR) // FUNCTION: SHH 0x10931aa0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GR, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10931b00
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions(); c.Inventory_PlayAnimation("drill_rotate", c.IV.Current_PickupID, 0.0f, 0, true, 1.0f);) // FUNCTION: SHH 0x10931b20


SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Chair_Struggle_Straps_GR, char_script_Judge) // FUNCTION: SHH 0x10931b70

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Chair_Struggle_Straps_GR)


// The Judge's part of the strap struggle played backward, for when Alex gives in. The drill keeps spinning.
short sq_idx_IMS_Alex_Chair_Straps_Reverse_GR;
SCRIPT_SEQUENCE(seq_IMS_Alex_Chair_Straps_Reverse_GR, char_script_Judge, "IMS_Alex_Chair_Straps_Reverse_GR", sq_idx_IMS_Alex_Chair_Straps_Reverse_GR) // FUNCTION: SHH 0x10931ba0

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Chair_Straps_Reverse_GR) // FUNCTION: SHH 0x10931bf0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);


	m_animName = "IMS_TortureChairS1_Struggle_Judge";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Chair_Straps_Reverse_GR) // FUNCTION: SHH 0x10931c20
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Straps_Reverse_GR, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10931cc0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Straps_Reverse_GR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_PlayAnimation("drill_rotate", c.IV.Current_PickupID, 0.0f, 0, true, 1.0f);

		c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x10931ce0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Straps_Reverse_GR, char_script_Judge, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x10931d30
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Chair_Straps_Reverse_GR, char_script_Judge) // FUNCTION: SHH 0x10931d50

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Chair_Straps_Reverse_GR)


// The Judge pushes the drill toward Alex, who is losing the second stage of the struggle.
short sq_idx_IMS_Alex_Losing_GR;
SCRIPT_SEQUENCE(seq_IMS_Alex_Losing_GR, char_script_Judge, "IMS_Alex_Losing_GR", sq_idx_IMS_Alex_Losing_GR) // FUNCTION: SHH 0x10931d80

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Losing_GR) // FUNCTION: SHH 0x10931dd0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);


	m_animName = "IMS_TortureChairS2_Loose_Judge";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Losing_GR) // FUNCTION: SHH 0x10931e00
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_GR, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10931ea0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_GR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_PlayAnimation("drill_rotate", c.IV.Current_PickupID, 0.0f, 0, true, 1.0f);

		c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x10931ec0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_GR, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10931f10
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Losing_GR, char_script_Judge) // FUNCTION: SHH 0x10931f30

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Losing_GR)


// The losing clip played backward: Alex pushes the Judge and her drill away again.
short sq_idx_IMS_Alex_Losing_Reverse_GR;
SCRIPT_SEQUENCE(seq_IMS_Alex_Losing_Reverse_GR, char_script_Judge, "IMS_Alex_Losing_Reverse_GR", sq_idx_IMS_Alex_Losing_Reverse_GR) // FUNCTION: SHH 0x10931f60

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Losing_Reverse_GR) // FUNCTION: SHH 0x10931fb0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);


	m_animName = "IMS_TortureChairS2_Loose_Judge";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Losing_Reverse_GR) // FUNCTION: SHH 0x10931fe0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_Reverse_GR, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10932080
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_Reverse_GR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_PlayAnimation("drill_rotate", c.IV.Current_PickupID, 0.0f, 0, true, 1.0f);

		c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x109320a0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_Reverse_GR, char_script_Judge, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x109320f0
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Losing_Reverse_GR, char_script_Judge) // FUNCTION: SHH 0x10932110

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Losing_Reverse_GR)


// The Judge's part while Alex has the lead in the second stage of the struggle.
short sq_idx_IMS_Alex_Winning_GR;
SCRIPT_SEQUENCE(seq_IMS_Alex_Winning_GR, char_script_Judge, "IMS_Alex_Winning_GR", sq_idx_IMS_Alex_Winning_GR) // FUNCTION: SHH 0x10932140

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Winning_GR) // FUNCTION: SHH 0x10932190
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);


	m_animName = "IMS_TortureChairS2_Win_Judge";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Winning_GR) // FUNCTION: SHH 0x109321c0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GR, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10932260
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_PlayAnimation("drill_rotate", c.IV.Current_PickupID, 0.0f, 0, true, 1.0f);

		c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x10932280
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GR, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109322d0
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Winning_GR, char_script_Judge) // FUNCTION: SHH 0x109322f0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Winning_GR)


// The winning clip played backward: the Judge pushes back against Alex, who has the lead.
short sq_idx_IMS_Alex_Winning_Reverse_GR;
SCRIPT_SEQUENCE(seq_IMS_Alex_Winning_Reverse_GR, char_script_Judge, "IMS_Alex_Winning_Reverse_GR", sq_idx_IMS_Alex_Winning_Reverse_GR) // FUNCTION: SHH 0x10932320

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Winning_Reverse_GR) // FUNCTION: SHH 0x10932370
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);


	m_animName = "IMS_TortureChairS2_Win_Judge";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Winning_Reverse_GR) // FUNCTION: SHH 0x109323a0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_Reverse_GR, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10932440
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_Reverse_GR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_PlayAnimation("drill_rotate", c.IV.Current_PickupID, 0.0f, 0, true, 1.0f);

		c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x10932460
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_Reverse_GR, char_script_Judge, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x109324b0
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Winning_Reverse_GR, char_script_Judge) // FUNCTION: SHH 0x109324d0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Winning_Reverse_GR)
