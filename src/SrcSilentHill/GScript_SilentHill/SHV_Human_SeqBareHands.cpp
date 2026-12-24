// SHV_Human_SeqBareHands.cpp
#include "SHV_HumanCharacter.h"

short sq_idx_BareHands_Equip;
short sq_idx_BareHands_Pack;






// Takes the selected melee item in hand when it is none of the known weapons. Plays the start of the knife draw
// at half speed; the item appears at frame 1, or at the end if that was skipped.
SCRIPT_SEQUENCE(seq_BareHands_Equip, char_script_Human, "BareHands_Equip", sq_idx_BareHands_Equip) // FUNCTION: SHH 0x10b06da0

SCRIPT_SEQUENCE_INIT(seq_BareHands_Equip) // FUNCTION: SHH 0x10b06df0
	m_defaultCategory.Set(_sqcat_idle);

	m_animName = "ALX_Knife_Draw";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_BareHands_Equip) // FUNCTION: SHH 0x10b06e30
	SCRIPT_SEQUENCE_EVENT(seq_BareHands_Equip, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_BareHands_Equip, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Item_EquipSelected(false);) SCRIPT_SEQUENCE_EVENT(seq_BareHands_Equip, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) SCRIPT_SEQUENCE_EVENT(seq_BareHands_Equip, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Item_EquipSelected(false);) SCRIPT_SEQUENCE_EVENT(seq_BareHands_Equip, char_script_Human, TFrameRangeCondition condition(2, 5, -1), ) // FUNCTION: SHH 0x10b06f70 // FUNCTION: SHH 0x10b06f90 // FUNCTION: SHH 0x10b06fb0 // FUNCTION: SHH 0x10b06fd0 // FUNCTION: SHH 0x10b06ff0

SCRIPT_SEQUENCE_TICK(seq_BareHands_Equip, char_script_Human) // FUNCTION: SHH 0x10b07010

SCRIPT_SEQUENCE_INSTANCE(seq_BareHands_Equip)


// Counterpart of BareHands_Equip: plays the start of the knife stow at half speed. When it ends, the item in
// hand is packed away, or dropped if it was only held temporarily.
SCRIPT_SEQUENCE(seq_BareHands_Pack, char_script_Human, "BareHands_Pack", sq_idx_BareHands_Pack) // FUNCTION: SHH 0x10b07040

SCRIPT_SEQUENCE_INIT(seq_BareHands_Pack) // FUNCTION: SHH 0x10b07090
	m_defaultCategory.Set(_sqcat_idle);

	m_animName = "ALX_Knife_Stow";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_BareHands_Pack) // FUNCTION: SHH 0x10b070d0
	SCRIPT_SEQUENCE_EVENT(seq_BareHands_Pack, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_BareHands_Pack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IV.PackTweenOut = true; c.bSawMotorIsOn = false; c.Item_UnequipSelected(false);) SCRIPT_SEQUENCE_EVENT(seq_BareHands_Pack, char_script_Human, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x10b07170 // FUNCTION: SHH 0x10b07190 // FUNCTION: SHH 0x10b071d0

SCRIPT_SEQUENCE_TICK(seq_BareHands_Pack, char_script_Human) // FUNCTION: SHH 0x10b071f0

SCRIPT_SEQUENCE_INSTANCE(seq_BareHands_Pack)
