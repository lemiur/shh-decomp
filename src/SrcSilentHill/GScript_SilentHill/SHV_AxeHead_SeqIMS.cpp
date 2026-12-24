// SHV_AxeHead_SeqIMS.cpp
#include "SHV_AxeHeadCharacter.h"












// Vaults over a three-foot obstacle. Like all the moves in this file, it uses an interactive mesh (IMS) of the
// level. If the AxeHead is interrupted, the mesh finishes its own animation; leaving the sequence ends the use
// of the mesh.
short sq_idx_AxeHead_IMS_Vault_ThreeFeet;
SCRIPT_SEQUENCE(seq_AxeHead_IMS_Vault_ThreeFeet, char_script_AxeHead, "AxeHead_IMS_Vault_ThreeFeet", sq_idx_AxeHead_IMS_Vault_ThreeFeet) // FUNCTION: SHH 0x1099ab10

SCRIPT_SEQUENCE_INIT(seq_AxeHead_IMS_Vault_ThreeFeet) // FUNCTION: SHH 0x1099ab60
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_IMS_3ft_VaultOver";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_IMS_Vault_ThreeFeet) // FUNCTION: SHH 0x1099ab90
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_Vault_ThreeFeet, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099ac70
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_Vault_ThreeFeet, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1099ac90


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_Vault_ThreeFeet, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x1099acb0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_Vault_ThreeFeet, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099acd0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_Vault_ThreeFeet, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099ad00
SCRIPT_SEQUENCE_TICK(seq_AxeHead_IMS_Vault_ThreeFeet, char_script_AxeHead) // FUNCTION: SHH 0x1099ad20

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_IMS_Vault_ThreeFeet)
// Leaps across a six-foot gap.
short sq_idx_AxeHead_IMS_JumpSixFeet;
SCRIPT_SEQUENCE(seq_AxeHead_IMS_JumpSixFeet, char_script_AxeHead, "AxeHead_IMS_JumpSixFeet", sq_idx_AxeHead_IMS_JumpSixFeet) // FUNCTION: SHH 0x1099ad50

SCRIPT_SEQUENCE_INIT(seq_AxeHead_IMS_JumpSixFeet) // FUNCTION: SHH 0x1099ada0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_IMS_Gap_6ft_Leap";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_IMS_JumpSixFeet) // FUNCTION: SHH 0x1099add0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_JumpSixFeet, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099aeb0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_JumpSixFeet, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1099aed0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_JumpSixFeet, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x1099aef0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_JumpSixFeet, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099af10


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_JumpSixFeet, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099af40
SCRIPT_SEQUENCE_TICK(seq_AxeHead_IMS_JumpSixFeet, char_script_AxeHead) // FUNCTION: SHH 0x1099af60

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_IMS_JumpSixFeet)
// Climbs up onto a four-foot ledge.
short sq_idx_AxeHead_IMS_4ftClimbUp;
SCRIPT_SEQUENCE(seq_AxeHead_IMS_4ftClimbUp, char_script_AxeHead, "AxeHead_IMS_4ftClimbUp", sq_idx_AxeHead_IMS_4ftClimbUp) // FUNCTION: SHH 0x1099af90

SCRIPT_SEQUENCE_INIT(seq_AxeHead_IMS_4ftClimbUp) // FUNCTION: SHH 0x1099afe0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_IMS_Ledge_4ft_ClimbUp";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_IMS_4ftClimbUp) // FUNCTION: SHH 0x1099b010
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftClimbUp, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099b0f0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftClimbUp, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1099b110


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftClimbUp, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x1099b130


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftClimbUp, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099b150


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftClimbUp, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099b180
SCRIPT_SEQUENCE_TICK(seq_AxeHead_IMS_4ftClimbUp, char_script_AxeHead) // FUNCTION: SHH 0x1099b1a0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_IMS_4ftClimbUp)
// Drops down from a four-foot ledge.
short sq_idx_AxeHead_IMS_4ftJumpDown;
SCRIPT_SEQUENCE(seq_AxeHead_IMS_4ftJumpDown, char_script_AxeHead, "AxeHead_IMS_4ftJumpDown", sq_idx_AxeHead_IMS_4ftJumpDown) // FUNCTION: SHH 0x1099b1d0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_IMS_4ftJumpDown) // FUNCTION: SHH 0x1099b220
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_IMS_Ledge_4ft_DropDown";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_IMS_4ftJumpDown) // FUNCTION: SHH 0x1099b250
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftJumpDown, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099b330
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1099b350


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x1099b370


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099b390


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftJumpDown, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099b3c0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_IMS_4ftJumpDown, char_script_AxeHead) // FUNCTION: SHH 0x1099b3e0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_IMS_4ftJumpDown)
// Climbs up onto an eight-foot ledge.
short sq_idx_AxeHead_IMS_8ftClimbUp;
SCRIPT_SEQUENCE(seq_AxeHead_IMS_8ftClimbUp, char_script_AxeHead, "AxeHead_IMS_8ftClimbUp", sq_idx_AxeHead_IMS_8ftClimbUp) // FUNCTION: SHH 0x1099b410

SCRIPT_SEQUENCE_INIT(seq_AxeHead_IMS_8ftClimbUp) // FUNCTION: SHH 0x1099b460
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);
	m_animName = "AHD_IMS_Ledge_8ft_ClimbUp";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_IMS_8ftClimbUp) // FUNCTION: SHH 0x1099b490
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftClimbUp, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099b570
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftClimbUp, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1099b590


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftClimbUp, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x1099b5b0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftClimbUp, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099b5d0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftClimbUp, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099b600
SCRIPT_SEQUENCE_TICK(seq_AxeHead_IMS_8ftClimbUp, char_script_AxeHead) // FUNCTION: SHH 0x1099b620

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_IMS_8ftClimbUp)
// Drops down from an eight-foot ledge.
short sq_idx_AxeHead_IMS_8ftJumpDown;
SCRIPT_SEQUENCE(seq_AxeHead_IMS_8ftJumpDown, char_script_AxeHead, "AxeHead_IMS_8ftJumpDown", sq_idx_AxeHead_IMS_8ftJumpDown) // FUNCTION: SHH 0x1099b650

SCRIPT_SEQUENCE_INIT(seq_AxeHead_IMS_8ftJumpDown) // FUNCTION: SHH 0x1099b6a0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_IMS_Ledge_8ft_DropDown";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_IMS_8ftJumpDown) // FUNCTION: SHH 0x1099b6d0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftJumpDown, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099b7b0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1099b7d0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x1099b7f0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099b810


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftJumpDown, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099b840
SCRIPT_SEQUENCE_TICK(seq_AxeHead_IMS_8ftJumpDown, char_script_AxeHead) // FUNCTION: SHH 0x1099b860

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_IMS_8ftJumpDown)
// Drops down from a twelve-foot ledge.
short sq_idx_AxeHead_IMS_12ftJumpDown;
SCRIPT_SEQUENCE(seq_AxeHead_IMS_12ftJumpDown, char_script_AxeHead, "AxeHead_IMS_12ftJumpDown", sq_idx_AxeHead_IMS_12ftJumpDown) // FUNCTION: SHH 0x1099b890

SCRIPT_SEQUENCE_INIT(seq_AxeHead_IMS_12ftJumpDown) // FUNCTION: SHH 0x1099b8e0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_IMS_Ledge_12ft_DropDown";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_IMS_12ftJumpDown) // FUNCTION: SHH 0x1099b910
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_12ftJumpDown, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099b9f0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_12ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1099ba10


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_12ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x1099ba30


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_12ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099ba50


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_12ftJumpDown, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099ba80
SCRIPT_SEQUENCE_TICK(seq_AxeHead_IMS_12ftJumpDown, char_script_AxeHead) // FUNCTION: SHH 0x1099baa0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_IMS_12ftJumpDown)
