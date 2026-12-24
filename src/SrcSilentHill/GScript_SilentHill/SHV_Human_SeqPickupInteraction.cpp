// SHV_Human_SeqPickupInteraction.cpp
#include "SHV_HumanCharacter.h"

















// Picks up a one-handed item from the ground. The item is taken at once; the rest is only the knife idle, so
// there is no real pickup animation.
short sq_idx_One_Handed_Pickup_Ground;
SCRIPT_SEQUENCE(seq_One_Handed_Pickup_Ground, char_script_Human, "One_Handed_Pickup_Ground", sq_idx_One_Handed_Pickup_Ground) // FUNCTION: SHH 0x10b45db0

SCRIPT_SEQUENCE_INIT(seq_One_Handed_Pickup_Ground) // FUNCTION: SHH 0x10b45e00
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_One_Handed_Pickup_Ground) // FUNCTION: SHH 0x10b45e30
	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_Ground, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b45ef0
	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_Ground, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Interact_EquipPickupFromWorld();) // FUNCTION: SHH 0x10b45f10


	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_Ground, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b45f30










	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_Ground, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b45f60
SCRIPT_SEQUENCE_TICK(seq_One_Handed_Pickup_Ground, char_script_Human) // FUNCTION: SHH 0x10b45f80

SCRIPT_SEQUENCE_INSTANCE(seq_One_Handed_Pickup_Ground)


// Picks up a one-handed item from a high place. Takes it at once and shows only the knife idle.
short sq_idx_One_Handed_Pickup_High;
SCRIPT_SEQUENCE(seq_One_Handed_Pickup_High, char_script_Human, "One_Handed_Pickup_High", sq_idx_One_Handed_Pickup_High) // FUNCTION: SHH 0x10b45fb0

SCRIPT_SEQUENCE_INIT(seq_One_Handed_Pickup_High) // FUNCTION: SHH 0x10b46000
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_One_Handed_Pickup_High) // FUNCTION: SHH 0x10b46030
	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_High, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b460f0
	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_High, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Interact_EquipPickupFromWorld();) // FUNCTION: SHH 0x10b46110


	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_High, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b46130










	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_High, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b46160
SCRIPT_SEQUENCE_TICK(seq_One_Handed_Pickup_High, char_script_Human) // FUNCTION: SHH 0x10b46180

SCRIPT_SEQUENCE_INSTANCE(seq_One_Handed_Pickup_High)


// Picks up a one-handed item from a table. Takes it at once and shows only the knife idle.
short sq_idx_One_Handed_Pickup_Table;
SCRIPT_SEQUENCE(seq_One_Handed_Pickup_Table, char_script_Human, "One_Handed_Pickup_Table", sq_idx_One_Handed_Pickup_Table) // FUNCTION: SHH 0x10b461b0

SCRIPT_SEQUENCE_INIT(seq_One_Handed_Pickup_Table) // FUNCTION: SHH 0x10b46200
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_One_Handed_Pickup_Table) // FUNCTION: SHH 0x10b46230
	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_Table, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b462f0
	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_Table, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Interact_EquipPickupFromWorld();) // FUNCTION: SHH 0x10b46310


	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_Table, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b46330










	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_Table, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b46360
SCRIPT_SEQUENCE_TICK(seq_One_Handed_Pickup_Table, char_script_Human) // FUNCTION: SHH 0x10b46380

SCRIPT_SEQUENCE_INSTANCE(seq_One_Handed_Pickup_Table)


// Drops the temporary one-handed item. It leaves the hand when the sequence ends; the clip is the knife idle.
short sq_idx_One_Handed_Drop;
SCRIPT_SEQUENCE(seq_One_Handed_Drop, char_script_Human, "One_Handed_Drop", sq_idx_One_Handed_Drop) // FUNCTION: SHH 0x10b463b0

SCRIPT_SEQUENCE_INIT(seq_One_Handed_Drop) // FUNCTION: SHH 0x10b46400
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_One_Handed_Drop) // FUNCTION: SHH 0x10b46430
	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Drop, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b464f0
	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Drop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.IV.PackTweenOut = true; c.Item_UnequipSelected(false);) // FUNCTION: SHH 0x10b46510


	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Drop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b46540












	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Drop, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b46570
SCRIPT_SEQUENCE_TICK(seq_One_Handed_Drop, char_script_Human) // FUNCTION: SHH 0x10b46590

SCRIPT_SEQUENCE_INSTANCE(seq_One_Handed_Drop)








// Picks up a two-handed item from the ground. Takes it at once and shows only the knife idle.
short sq_idx_Two_Handed_Pickup_Ground;
SCRIPT_SEQUENCE(seq_Two_Handed_Pickup_Ground, char_script_Human, "Two_Handed_Pickup_Ground", sq_idx_Two_Handed_Pickup_Ground) // FUNCTION: SHH 0x10b465c0

SCRIPT_SEQUENCE_INIT(seq_Two_Handed_Pickup_Ground) // FUNCTION: SHH 0x10b46610
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Two_Handed_Pickup_Ground) // FUNCTION: SHH 0x10b46640
	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_Ground, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b46700
	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_Ground, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Interact_EquipPickupFromWorld();) // FUNCTION: SHH 0x10b46720


	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_Ground, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b46740










	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_Ground, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b46770
SCRIPT_SEQUENCE_TICK(seq_Two_Handed_Pickup_Ground, char_script_Human) // FUNCTION: SHH 0x10b46790

SCRIPT_SEQUENCE_INSTANCE(seq_Two_Handed_Pickup_Ground)


// Picks up a two-handed item from a high place. Takes it at once and shows only the knife idle.
short sq_idx_Two_Handed_Pickup_High;
SCRIPT_SEQUENCE(seq_Two_Handed_Pickup_High, char_script_Human, "Two_Handed_Pickup_High", sq_idx_Two_Handed_Pickup_High) // FUNCTION: SHH 0x10b467c0

SCRIPT_SEQUENCE_INIT(seq_Two_Handed_Pickup_High) // FUNCTION: SHH 0x10b46810
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Two_Handed_Pickup_High) // FUNCTION: SHH 0x10b46840
	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_High, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b46900
	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_High, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Interact_EquipPickupFromWorld();) // FUNCTION: SHH 0x10b46920


	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_High, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b46940










	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_High, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b46970
SCRIPT_SEQUENCE_TICK(seq_Two_Handed_Pickup_High, char_script_Human) // FUNCTION: SHH 0x10b46990

SCRIPT_SEQUENCE_INSTANCE(seq_Two_Handed_Pickup_High)


// Picks up a two-handed item from a table. Takes it at once and shows only the knife idle.
short sq_idx_Two_Handed_Pickup_Table;
SCRIPT_SEQUENCE(seq_Two_Handed_Pickup_Table, char_script_Human, "Two_Handed_Pickup_Table", sq_idx_Two_Handed_Pickup_Table) // FUNCTION: SHH 0x10b469c0

SCRIPT_SEQUENCE_INIT(seq_Two_Handed_Pickup_Table) // FUNCTION: SHH 0x10b46a10
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Two_Handed_Pickup_Table) // FUNCTION: SHH 0x10b46a40
	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_Table, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b46b00
	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_Table, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Interact_EquipPickupFromWorld();) // FUNCTION: SHH 0x10b46b20


	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_Table, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b46b40










	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_Table, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b46b70
SCRIPT_SEQUENCE_TICK(seq_Two_Handed_Pickup_Table, char_script_Human) // FUNCTION: SHH 0x10b46b90

SCRIPT_SEQUENCE_INSTANCE(seq_Two_Handed_Pickup_Table)


// Drops the temporary two-handed item. It leaves the hand when the sequence ends; the clip is the knife idle.
short sq_idx_Two_Handed_Drop;
SCRIPT_SEQUENCE(seq_Two_Handed_Drop, char_script_Human, "Two_Handed_Drop", sq_idx_Two_Handed_Drop) // FUNCTION: SHH 0x10b46bc0

SCRIPT_SEQUENCE_INIT(seq_Two_Handed_Drop) // FUNCTION: SHH 0x10b46c10
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Two_Handed_Drop) // FUNCTION: SHH 0x10b46c40
	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Drop, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b46d00
	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Drop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.IV.PackTweenOut = true; c.Item_UnequipSelected(false);) // FUNCTION: SHH 0x10b46d20


	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Drop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b46d50












	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Drop, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b46d80
SCRIPT_SEQUENCE_TICK(seq_Two_Handed_Drop, char_script_Human) // FUNCTION: SHH 0x10b46da0

SCRIPT_SEQUENCE_INSTANCE(seq_Two_Handed_Drop)
