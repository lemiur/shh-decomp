// SHV_Feral_SeqIMS.cpp
#include "SHV_FeralCharacter.h"















// The Feral vaults over a three-foot obstacle. The moves in this file are for interactive meshes (IMS) of the
// level; each plays one clip and then returns to normal behaviour.
short sq_idx_Feral_IMS_Vault_ThreeFeet;
SCRIPT_SEQUENCE(seq_Feral_IMS_Vault_ThreeFeet, char_script_Feral, "Feral_IMS_Vault_ThreeFeet", sq_idx_Feral_IMS_Vault_ThreeFeet) // FUNCTION: SHH 0x10972160

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_Vault_ThreeFeet) // FUNCTION: SHH 0x109721b0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_Vault_3ft";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_Vault_ThreeFeet) // FUNCTION: SHH 0x109721e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Vault_ThreeFeet, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10972280
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Vault_ThreeFeet, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109722a0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Vault_ThreeFeet, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109722d0







SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_Vault_ThreeFeet, char_script_Feral) // FUNCTION: SHH 0x109722f0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_Vault_ThreeFeet)


// Vaults over a truck, with its own version of the three-foot vault clip.
short sq_idx_Feral_IMS_Truck_Jump;
SCRIPT_SEQUENCE(seq_Feral_IMS_Truck_Jump, char_script_Feral, "Feral_IMS_Truck_Jump", sq_idx_Feral_IMS_Truck_Jump) // FUNCTION: SHH 0x10972320

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_Truck_Jump) // FUNCTION: SHH 0x10972370
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "frl_ims_vault_truck_3ft";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_Truck_Jump) // FUNCTION: SHH 0x109723a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Truck_Jump, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10972440
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Truck_Jump, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10972460


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Truck_Jump, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10972490







SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_Truck_Jump, char_script_Feral) // FUNCTION: SHH 0x109724b0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_Truck_Jump)

// Ducks under an obstacle three feet above the ground.
short sq_idx_Feral_IMS_Duck_ThreeFeet;
SCRIPT_SEQUENCE(seq_Feral_IMS_Duck_ThreeFeet, char_script_Feral, "Feral_IMS_Duck_ThreeFeet", sq_idx_Feral_IMS_Duck_ThreeFeet) // FUNCTION: SHH 0x109724e0

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_Duck_ThreeFeet) // FUNCTION: SHH 0x10972530
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_Obstacle_3ft_Duck";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_Duck_ThreeFeet) // FUNCTION: SHH 0x10972560
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Duck_ThreeFeet, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10972600
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Duck_ThreeFeet, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10972620


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Duck_ThreeFeet, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10972650








SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_Duck_ThreeFeet, char_script_Feral) // FUNCTION: SHH 0x10972670

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_Duck_ThreeFeet)

// Jumps over a six-foot gap.
short sq_idx_Feral_IMS_JumpSixFeet;
SCRIPT_SEQUENCE(seq_Feral_IMS_JumpSixFeet, char_script_Feral, "Feral_IMS_JumpSixFeet", sq_idx_Feral_IMS_JumpSixFeet) // FUNCTION: SHH 0x109726a0

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_JumpSixFeet) // FUNCTION: SHH 0x109726f0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_HorizGap_6ft_JumpOver";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_JumpSixFeet) // FUNCTION: SHH 0x10972720
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_JumpSixFeet, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109727c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_JumpSixFeet, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109727e0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_JumpSixFeet, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10972810







SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_JumpSixFeet, char_script_Feral) // FUNCTION: SHH 0x10972830

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_JumpSixFeet)



// Jumps up onto a four-foot ledge.
short sq_idx_Feral_IMS_4ftJumpUp;
SCRIPT_SEQUENCE(seq_Feral_IMS_4ftJumpUp, char_script_Feral, "Feral_IMS_4ftJumpUp", sq_idx_Feral_IMS_4ftJumpUp) // FUNCTION: SHH 0x10972860

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_4ftJumpUp) // FUNCTION: SHH 0x109728b0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_Ledge_4ft_JumpUp";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_4ftJumpUp) // FUNCTION: SHH 0x109728e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_4ftJumpUp, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10972980


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_4ftJumpUp, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109729a0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_4ftJumpUp, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109729d0





SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_4ftJumpUp, char_script_Feral) // FUNCTION: SHH 0x109729f0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_4ftJumpUp)


// Jumps down from a four-foot ledge.
short sq_idx_Feral_IMS_4ftJumpDown;
SCRIPT_SEQUENCE(seq_Feral_IMS_4ftJumpDown, char_script_Feral, "Feral_IMS_4ftJumpDown", sq_idx_Feral_IMS_4ftJumpDown) // FUNCTION: SHH 0x10972a20

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_4ftJumpDown) // FUNCTION: SHH 0x10972a70
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_Ledge_4ft_JumpDown";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_4ftJumpDown) // FUNCTION: SHH 0x10972aa0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_4ftJumpDown, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10972b40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_4ftJumpDown, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10972b60


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_4ftJumpDown, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10972b90








SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_4ftJumpDown, char_script_Feral) // FUNCTION: SHH 0x10972bb0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_4ftJumpDown)

// Jumps up onto an eight-foot ledge.
short sq_idx_Feral_IMS_8ftJumpUp;
SCRIPT_SEQUENCE(seq_Feral_IMS_8ftJumpUp, char_script_Feral, "Feral_IMS_8ftJumpUp", sq_idx_Feral_IMS_8ftJumpUp) // FUNCTION: SHH 0x10972be0

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_8ftJumpUp) // FUNCTION: SHH 0x10972c30
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_Ledge_8ft_JumpUp";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_8ftJumpUp) // FUNCTION: SHH 0x10972c60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ftJumpUp, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10972d00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ftJumpUp, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10972d20


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ftJumpUp, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10972d50








SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_8ftJumpUp, char_script_Feral) // FUNCTION: SHH 0x10972d70

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_8ftJumpUp)


// Jumps down from an eight-foot ledge.
short sq_idx_Feral_IMS_8ftJumpDown;
SCRIPT_SEQUENCE(seq_Feral_IMS_8ftJumpDown, char_script_Feral, "Feral_IMS_8ftJumpDown", sq_idx_Feral_IMS_8ftJumpDown) // FUNCTION: SHH 0x10972da0

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_8ftJumpDown) // FUNCTION: SHH 0x10972df0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_Ledge_8ft_JumpDown";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_8ftJumpDown) // FUNCTION: SHH 0x10972e20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ftJumpDown, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10972ec0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ftJumpDown, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10972ee0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ftJumpDown, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10972f10








SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_8ftJumpDown, char_script_Feral) // FUNCTION: SHH 0x10972f30

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_8ftJumpDown)


// Jumps down from a twelve-foot ledge.
short sq_idx_Feral_IMS_12ftJumpDown;
SCRIPT_SEQUENCE(seq_Feral_IMS_12ftJumpDown, char_script_Feral, "Feral_IMS_12ftJumpDown", sq_idx_Feral_IMS_12ftJumpDown) // FUNCTION: SHH 0x10972f60

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_12ftJumpDown) // FUNCTION: SHH 0x10972fb0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_Ledge_12ft_JumpDown";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_12ftJumpDown) // FUNCTION: SHH 0x10972fe0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_12ftJumpDown, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10973080
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_12ftJumpDown, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109730a0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_12ftJumpDown, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109730d0








SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_12ftJumpDown, char_script_Feral) // FUNCTION: SHH 0x109730f0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_12ftJumpDown)


// Squeezes through a gap that is 16 inches wide.
short sq_idx_Feral_IMS_Squeeze_Thru;
SCRIPT_SEQUENCE(seq_Feral_IMS_Squeeze_Thru, char_script_Feral, "Feral_IMS_Squeeze_Thru", sq_idx_Feral_IMS_Squeeze_Thru) // FUNCTION: SHH 0x10973120

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_Squeeze_Thru) // FUNCTION: SHH 0x10973170
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_VertGap_16in_Squeeze";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_Squeeze_Thru) // FUNCTION: SHH 0x109731a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Squeeze_Thru, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10973260
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Squeeze_Thru, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10973280


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Squeeze_Thru, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109732a0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Squeeze_Thru, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109732d0




SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_Squeeze_Thru, char_script_Feral) // FUNCTION: SHH 0x109732f0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_Squeeze_Thru)



// Makes an eight-foot jump over a gap or an obstacle.
short sq_idx_Feral_IMS_8ft_JumpOver;
SCRIPT_SEQUENCE(seq_Feral_IMS_8ft_JumpOver, char_script_Feral, "Feral_IMS_8ft_JumpOver", sq_idx_Feral_IMS_8ft_JumpOver) // FUNCTION: SHH 0x10973320

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_8ft_JumpOver) // FUNCTION: SHH 0x10973370
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "frl_ims_8ft_jumpover";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_8ft_JumpOver) // FUNCTION: SHH 0x109733a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ft_JumpOver, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10973440
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ft_JumpOver, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10973460


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ft_JumpOver, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10973490








SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_8ft_JumpOver, char_script_Feral) // FUNCTION: SHH 0x109734b0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_8ft_JumpOver)
