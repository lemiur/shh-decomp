// SHV_Human_ReactionsStanding.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
// Declared ahead of its definition in retail: its .bss order shows it (the Xbox 360 build agrees). The form is inferred.
namespace seq_R1_Hit_Mid_Front_Right_namespace { struct seq_R1_Hit_Mid_Front_Right; }

















// Stagger from a level 2 hit to the front, with the push of the hit for the first 7 ticks. Plays the same clip
// as R2_Hit_High_Front_Up. Returns to normal behaviour when the clip ends, unless the character has no health
// left.
short sq_idx_R2_Hit_Front;
SCRIPT_SEQUENCE(seq_R2_Hit_Front, char_script_Human, "R2_Hit_Front", sq_idx_R2_Hit_Front) // FUNCTION: SHH 0x10ba6020

SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Front) // FUNCTION: SHH 0x10ba6070
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R2_HighFU";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Front) // FUNCTION: SHH 0x10ba60b0
	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba62d0



	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) // FUNCTION: SHH 0x10ba62f0







	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),


		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x10ba6330


	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Health_GetPoints() <= 0.0f) {  } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10ba6350







	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) // FUNCTION: SHH 0x10ba6390
	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TLengthModCondition condition(6), ) // FUNCTION: SHH 0x10ba63b0
	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) // FUNCTION: SHH 0x10ba63d0

	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) // FUNCTION: SHH 0x10ba63f0
	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TLengthModCondition condition(-1), ) // FUNCTION: SHH 0x10ba6410
	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) // FUNCTION: SHH 0x10ba6430
SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Front, char_script_Human) // FUNCTION: SHH 0x10ba6450

SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Front)

















































































// Flinch from a level 1 high hit from the front, with the push of the hit for the first 7 ticks. Also reports a
// noise to the AI, but at 1% of its normal range. Returns to normal behaviour when the clip ends.
short sq_idx_R1_Hit_High_Front;
SCRIPT_SEQUENCE(seq_R1_Hit_High_Front, char_script_Human, "R1_Hit_High_Front", sq_idx_R1_Hit_High_Front) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_High_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_High_Front) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_High_Front, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_High_Front) short sq_idx_R1_Hit_High_Front_Left; // FUNCTION: SHH 0x10ba6480 // FUNCTION: SHH 0x10ba64d0 // FUNCTION: SHH 0x10ba6510 // FUNCTION: SHH 0x10ba65f0 // FUNCTION: SHH 0x10ba6610 // FUNCTION: SHH 0x10ba6660 // FUNCTION: SHH 0x10ba6680 // FUNCTION: SHH 0x10ba66a0 // FUNCTION: SHH 0x10ba66d0
SCRIPT_SEQUENCE(seq_R1_Hit_High_Front_Left, char_script_Human, "R1_Hit_High_Front_Left", sq_idx_R1_Hit_High_Front_Left) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_High_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_High_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_High_Front_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_High_Front_Left) short sq_idx_R1_Hit_High_Front_Right; // FUNCTION: SHH 0x10ba6700 // FUNCTION: SHH 0x10ba6750 // FUNCTION: SHH 0x10ba6790 // FUNCTION: SHH 0x10ba6870 // FUNCTION: SHH 0x10ba6890 // FUNCTION: SHH 0x10ba68e0 // FUNCTION: SHH 0x10ba6900 // FUNCTION: SHH 0x10ba6920 // FUNCTION: SHH 0x10ba6950
SCRIPT_SEQUENCE(seq_R1_Hit_High_Front_Right, char_script_Human, "R1_Hit_High_Front_Right", sq_idx_R1_Hit_High_Front_Right) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_High_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_High_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_High_Front_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_High_Front_Right) short sq_idx_R1_Hit_High_Back; // FUNCTION: SHH 0x10ba6980 // FUNCTION: SHH 0x10ba69d0 // FUNCTION: SHH 0x10ba6a10 // FUNCTION: SHH 0x10ba6af0 // FUNCTION: SHH 0x10ba6b10 // FUNCTION: SHH 0x10ba6b60 // FUNCTION: SHH 0x10ba6b80 // FUNCTION: SHH 0x10ba6ba0 // FUNCTION: SHH 0x10ba6bd0
SCRIPT_SEQUENCE(seq_R1_Hit_High_Back, char_script_Human, "R1_Hit_High_Back", sq_idx_R1_Hit_High_Back) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_High_Back) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_High_Back, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_High_Back) short sq_idx_R1_Hit_High_Left; // FUNCTION: SHH 0x10ba6c00 // FUNCTION: SHH 0x10ba6c50 // FUNCTION: SHH 0x10ba6c90 // FUNCTION: SHH 0x10ba6d70 // FUNCTION: SHH 0x10ba6d90 // FUNCTION: SHH 0x10ba6de0 // FUNCTION: SHH 0x10ba6e00 // FUNCTION: SHH 0x10ba6e20 // FUNCTION: SHH 0x10ba6e50
SCRIPT_SEQUENCE(seq_R1_Hit_High_Left, char_script_Human, "R1_Hit_High_Left", sq_idx_R1_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_High_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_High_Left) short sq_idx_R1_Hit_High_Right; // FUNCTION: SHH 0x10ba6e80 // FUNCTION: SHH 0x10ba6ed0 // FUNCTION: SHH 0x10ba6f10 // FUNCTION: SHH 0x10ba6ff0 // FUNCTION: SHH 0x10ba7010 // FUNCTION: SHH 0x10ba7060 // FUNCTION: SHH 0x10ba7080 // FUNCTION: SHH 0x10ba70a0 // FUNCTION: SHH 0x10ba70d0
SCRIPT_SEQUENCE(seq_R1_Hit_High_Right, char_script_Human, "R1_Hit_High_Right", sq_idx_R1_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_High_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_High_Right) // FUNCTION: SHH 0x10ba7100 // FUNCTION: SHH 0x10ba7150 // FUNCTION: SHH 0x10ba7190 // FUNCTION: SHH 0x10ba7270 // FUNCTION: SHH 0x10ba7290 // FUNCTION: SHH 0x10ba72e0 // FUNCTION: SHH 0x10ba7300 // FUNCTION: SHH 0x10ba7320 // FUNCTION: SHH 0x10ba7350
short sq_idx_R1_Hit_Mid_Front;
SCRIPT_SEQUENCE(seq_R1_Hit_Mid_Front, char_script_Human, "R1_Hit_Mid_Front", sq_idx_R1_Hit_Mid_Front) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_Mid_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_MidF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_Mid_Front) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_Mid_Front, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_Mid_Front) short sq_idx_R1_Hit_Mid_Front_Left; // FUNCTION: SHH 0x10ba7380 // FUNCTION: SHH 0x10ba73d0 // FUNCTION: SHH 0x10ba7410 // FUNCTION: SHH 0x10ba74f0 // FUNCTION: SHH 0x10ba7510 // FUNCTION: SHH 0x10ba7560 // FUNCTION: SHH 0x10ba7580 // FUNCTION: SHH 0x10ba75a0 // FUNCTION: SHH 0x10ba75d0
SCRIPT_SEQUENCE(seq_R1_Hit_Mid_Front_Left, char_script_Human, "R1_Hit_Mid_Front_Left", sq_idx_R1_Hit_Mid_Front_Left) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_Mid_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_MidFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_Mid_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_Mid_Front_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_Mid_Front_Left) short sq_idx_R1_Hit_Mid_Front_Right; // FUNCTION: SHH 0x10ba7600 // FUNCTION: SHH 0x10ba7650 // FUNCTION: SHH 0x10ba7690 // FUNCTION: SHH 0x10ba7770 // FUNCTION: SHH 0x10ba7790 // FUNCTION: SHH 0x10ba77e0 // FUNCTION: SHH 0x10ba7800 // FUNCTION: SHH 0x10ba7820 // FUNCTION: SHH 0x10ba7850
SCRIPT_SEQUENCE(seq_R1_Hit_Mid_Front_Right, char_script_Human, "R1_Hit_Mid_Front_Right", sq_idx_R1_Hit_Mid_Front_Right) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_Mid_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_MidFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_Mid_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_Mid_Front_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_Mid_Front_Right) // FUNCTION: SHH 0x10ba7880 // FUNCTION: SHH 0x10ba78d0 // FUNCTION: SHH 0x10ba7910 // FUNCTION: SHH 0x10ba79f0 // FUNCTION: SHH 0x10ba7a10 // FUNCTION: SHH 0x10ba7a60 // FUNCTION: SHH 0x10ba7a80 // FUNCTION: SHH 0x10ba7aa0 // FUNCTION: SHH 0x10ba7ad0
short sq_idx_R2_Hit_High_Front_Up;
SCRIPT_SEQUENCE(seq_R2_Hit_High_Front_Up, char_script_Human, "R2_Hit_High_Front_Up", sq_idx_R2_Hit_High_Front_Up) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_High_Front_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighFU"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_High_Front_Up) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_High_Front_Up, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_High_Front_Up) short sq_idx_R2_Hit_High_Front_Down; // FUNCTION: SHH 0x10ba7b00 // FUNCTION: SHH 0x10ba7b50 // FUNCTION: SHH 0x10ba7b90 // FUNCTION: SHH 0x10ba7db0 // FUNCTION: SHH 0x10ba7dd0 // FUNCTION: SHH 0x10ba7e20 // FUNCTION: SHH 0x10ba7e40 // FUNCTION: SHH 0x10ba7e60 // FUNCTION: SHH 0x10ba7e80 // FUNCTION: SHH 0x10ba7ea0 // FUNCTION: SHH 0x10ba7ec0 // FUNCTION: SHH 0x10ba7ee0 // FUNCTION: SHH 0x10ba7f00 // FUNCTION: SHH 0x10ba7f30
SCRIPT_SEQUENCE(seq_R2_Hit_High_Front_Down, char_script_Human, "R2_Hit_High_Front_Down", sq_idx_R2_Hit_High_Front_Down) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_High_Front_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighFD"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_High_Front_Down) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_High_Front_Down, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_High_Front_Down) short sq_idx_R2_Hit_High_Front_Left; // FUNCTION: SHH 0x10ba7f60 // FUNCTION: SHH 0x10ba7fb0 // FUNCTION: SHH 0x10ba7ff0 // FUNCTION: SHH 0x10ba8210 // FUNCTION: SHH 0x10ba8230 // FUNCTION: SHH 0x10ba8280 // FUNCTION: SHH 0x10ba82a0 // FUNCTION: SHH 0x10ba82c0 // FUNCTION: SHH 0x10ba82e0 // FUNCTION: SHH 0x10ba8300 // FUNCTION: SHH 0x10ba8320 // FUNCTION: SHH 0x10ba8340 // FUNCTION: SHH 0x10ba8360 // FUNCTION: SHH 0x10ba8390
SCRIPT_SEQUENCE(seq_R2_Hit_High_Front_Left, char_script_Human, "R2_Hit_High_Front_Left", sq_idx_R2_Hit_High_Front_Left) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_High_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_High_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_High_Front_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_High_Front_Left) short sq_idx_R2_Hit_High_Front_Right; // FUNCTION: SHH 0x10ba83c0 // FUNCTION: SHH 0x10ba8410 // FUNCTION: SHH 0x10ba8450 // FUNCTION: SHH 0x10ba8670 // FUNCTION: SHH 0x10ba8690 // FUNCTION: SHH 0x10ba86e0 // FUNCTION: SHH 0x10ba8700 // FUNCTION: SHH 0x10ba8720 // FUNCTION: SHH 0x10ba8740 // FUNCTION: SHH 0x10ba8760 // FUNCTION: SHH 0x10ba8780 // FUNCTION: SHH 0x10ba87a0 // FUNCTION: SHH 0x10ba87c0 // FUNCTION: SHH 0x10ba87f0
SCRIPT_SEQUENCE(seq_R2_Hit_High_Front_Right, char_script_Human, "R2_Hit_High_Front_Right", sq_idx_R2_Hit_High_Front_Right) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_High_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_High_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_High_Front_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_High_Front_Right) short sq_idx_R2_Hit_High_Back; // FUNCTION: SHH 0x10ba8820 // FUNCTION: SHH 0x10ba8870 // FUNCTION: SHH 0x10ba88b0 // FUNCTION: SHH 0x10ba8ad0 // FUNCTION: SHH 0x10ba8af0 // FUNCTION: SHH 0x10ba8b40 // FUNCTION: SHH 0x10ba8b60 // FUNCTION: SHH 0x10ba8b80 // FUNCTION: SHH 0x10ba8ba0 // FUNCTION: SHH 0x10ba8bc0 // FUNCTION: SHH 0x10ba8be0 // FUNCTION: SHH 0x10ba8c00 // FUNCTION: SHH 0x10ba8c20 // FUNCTION: SHH 0x10ba8c50
SCRIPT_SEQUENCE(seq_R2_Hit_High_Back, char_script_Human, "R2_Hit_High_Back", sq_idx_R2_Hit_High_Back) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_High_Back) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_High_Back, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_High_Back) short sq_idx_R2_Hit_High_Left; // FUNCTION: SHH 0x10ba8c80 // FUNCTION: SHH 0x10ba8cd0 // FUNCTION: SHH 0x10ba8d10 // FUNCTION: SHH 0x10ba8f30 // FUNCTION: SHH 0x10ba8f50 // FUNCTION: SHH 0x10ba8fa0 // FUNCTION: SHH 0x10ba8fc0 // FUNCTION: SHH 0x10ba8fe0 // FUNCTION: SHH 0x10ba9000 // FUNCTION: SHH 0x10ba9020 // FUNCTION: SHH 0x10ba9040 // FUNCTION: SHH 0x10ba9060 // FUNCTION: SHH 0x10ba9080 // FUNCTION: SHH 0x10ba90b0
SCRIPT_SEQUENCE(seq_R2_Hit_High_Left, char_script_Human, "R2_Hit_High_Left", sq_idx_R2_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_High_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_High_Left) short sq_idx_R2_Hit_High_Right; // FUNCTION: SHH 0x10ba90e0 // FUNCTION: SHH 0x10ba9130 // FUNCTION: SHH 0x10ba9170 // FUNCTION: SHH 0x10ba9390 // FUNCTION: SHH 0x10ba93b0 // FUNCTION: SHH 0x10ba9400 // FUNCTION: SHH 0x10ba9420 // FUNCTION: SHH 0x10ba9440 // FUNCTION: SHH 0x10ba9460 // FUNCTION: SHH 0x10ba9480 // FUNCTION: SHH 0x10ba94a0 // FUNCTION: SHH 0x10ba94c0 // FUNCTION: SHH 0x10ba94e0 // FUNCTION: SHH 0x10ba9510
SCRIPT_SEQUENCE(seq_R2_Hit_High_Right, char_script_Human, "R2_Hit_High_Right", sq_idx_R2_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_High_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_High_Right) // FUNCTION: SHH 0x10ba9540 // FUNCTION: SHH 0x10ba9590 // FUNCTION: SHH 0x10ba95d0 // FUNCTION: SHH 0x10ba97f0 // FUNCTION: SHH 0x10ba9810 // FUNCTION: SHH 0x10ba9860 // FUNCTION: SHH 0x10ba9880 // FUNCTION: SHH 0x10ba98a0 // FUNCTION: SHH 0x10ba98c0 // FUNCTION: SHH 0x10ba98e0 // FUNCTION: SHH 0x10ba9900 // FUNCTION: SHH 0x10ba9920 // FUNCTION: SHH 0x10ba9940 // FUNCTION: SHH 0x10ba9970
short sq_idx_R2_Hit_Mid_Front_Up;
SCRIPT_SEQUENCE(seq_R2_Hit_Mid_Front_Up, char_script_Human, "R2_Hit_Mid_Front_Up", sq_idx_R2_Hit_Mid_Front_Up) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Mid_Front_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_MidFU"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Mid_Front_Up) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Mid_Front_Up, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Mid_Front_Up) short sq_idx_R2_Hit_Mid_Front_Left; // FUNCTION: SHH 0x10ba99a0 // FUNCTION: SHH 0x10ba99f0 // FUNCTION: SHH 0x10ba9a30 // FUNCTION: SHH 0x10ba9c50 // FUNCTION: SHH 0x10ba9c70 // FUNCTION: SHH 0x10ba9cc0 // FUNCTION: SHH 0x10ba9ce0 // FUNCTION: SHH 0x10ba9d00 // FUNCTION: SHH 0x10ba9d20 // FUNCTION: SHH 0x10ba9d40 // FUNCTION: SHH 0x10ba9d60 // FUNCTION: SHH 0x10ba9d80 // FUNCTION: SHH 0x10ba9da0 // FUNCTION: SHH 0x10ba9dd0
SCRIPT_SEQUENCE(seq_R2_Hit_Mid_Front_Left, char_script_Human, "R2_Hit_Mid_Front_Left", sq_idx_R2_Hit_Mid_Front_Left) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Mid_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_MidFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Mid_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Mid_Front_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Mid_Front_Left) short sq_idx_R2_Hit_Mid_Front_Right; // FUNCTION: SHH 0x10ba9e00 // FUNCTION: SHH 0x10ba9e50 // FUNCTION: SHH 0x10ba9e90 // FUNCTION: SHH 0x10baa0b0 // FUNCTION: SHH 0x10baa0d0 // FUNCTION: SHH 0x10baa120 // FUNCTION: SHH 0x10baa140 // FUNCTION: SHH 0x10baa160 // FUNCTION: SHH 0x10baa180 // FUNCTION: SHH 0x10baa1a0 // FUNCTION: SHH 0x10baa1c0 // FUNCTION: SHH 0x10baa1e0 // FUNCTION: SHH 0x10baa200 // FUNCTION: SHH 0x10baa230
SCRIPT_SEQUENCE(seq_R2_Hit_Mid_Front_Right, char_script_Human, "R2_Hit_Mid_Front_Right", sq_idx_R2_Hit_Mid_Front_Right) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Mid_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_MidFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Mid_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Mid_Front_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Mid_Front_Right) short sq_idx_R2_Hit_Mid_Front; // FUNCTION: SHH 0x10baa260 // FUNCTION: SHH 0x10baa2b0 // FUNCTION: SHH 0x10baa2f0 // FUNCTION: SHH 0x10baa510 // FUNCTION: SHH 0x10baa530 // FUNCTION: SHH 0x10baa580 // FUNCTION: SHH 0x10baa5a0 // FUNCTION: SHH 0x10baa5c0 // FUNCTION: SHH 0x10baa5e0 // FUNCTION: SHH 0x10baa600 // FUNCTION: SHH 0x10baa620 // FUNCTION: SHH 0x10baa640 // FUNCTION: SHH 0x10baa660 // FUNCTION: SHH 0x10baa690
SCRIPT_SEQUENCE(seq_R2_Hit_Mid_Front, char_script_Human, "R2_Hit_Mid_Front", sq_idx_R2_Hit_Mid_Front) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Mid_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_MidF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Mid_Front) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Mid_Front, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Mid_Front) short sq_idx_R2_Hit_Mid_Back; // FUNCTION: SHH 0x10baa6c0 // FUNCTION: SHH 0x10baa710 // FUNCTION: SHH 0x10baa750 // FUNCTION: SHH 0x10baa970 // FUNCTION: SHH 0x10baa990 // FUNCTION: SHH 0x10baa9e0 // FUNCTION: SHH 0x10baaa00 // FUNCTION: SHH 0x10baaa20 // FUNCTION: SHH 0x10baaa40 // FUNCTION: SHH 0x10baaa60 // FUNCTION: SHH 0x10baaa80 // FUNCTION: SHH 0x10baaaa0 // FUNCTION: SHH 0x10baaac0 // FUNCTION: SHH 0x10baaaf0
SCRIPT_SEQUENCE(seq_R2_Hit_Mid_Back, char_script_Human, "R2_Hit_Mid_Back", sq_idx_R2_Hit_Mid_Back) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Mid_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_MidB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Mid_Back) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Mid_Back, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Mid_Back) short sq_idx_R2_Hit_Mid_Left; // FUNCTION: SHH 0x10baab20 // FUNCTION: SHH 0x10baab70 // FUNCTION: SHH 0x10baabb0 // FUNCTION: SHH 0x10baadd0 // FUNCTION: SHH 0x10baadf0 // FUNCTION: SHH 0x10baae40 // FUNCTION: SHH 0x10baae60 // FUNCTION: SHH 0x10baae80 // FUNCTION: SHH 0x10baaea0 // FUNCTION: SHH 0x10baaec0 // FUNCTION: SHH 0x10baaee0 // FUNCTION: SHH 0x10baaf00 // FUNCTION: SHH 0x10baaf20 // FUNCTION: SHH 0x10baaf50
SCRIPT_SEQUENCE(seq_R2_Hit_Mid_Left, char_script_Human, "R2_Hit_Mid_Left", sq_idx_R2_Hit_Mid_Left) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Mid_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_MidL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Mid_Left) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Mid_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Mid_Left) short sq_idx_R2_Hit_Mid_Right; // FUNCTION: SHH 0x10baaf80 // FUNCTION: SHH 0x10baafd0 // FUNCTION: SHH 0x10bab010 // FUNCTION: SHH 0x10bab230 // FUNCTION: SHH 0x10bab250 // FUNCTION: SHH 0x10bab2a0 // FUNCTION: SHH 0x10bab2c0 // FUNCTION: SHH 0x10bab2e0 // FUNCTION: SHH 0x10bab300 // FUNCTION: SHH 0x10bab320 // FUNCTION: SHH 0x10bab340 // FUNCTION: SHH 0x10bab360 // FUNCTION: SHH 0x10bab380 // FUNCTION: SHH 0x10bab3b0
SCRIPT_SEQUENCE(seq_R2_Hit_Mid_Right, char_script_Human, "R2_Hit_Mid_Right", sq_idx_R2_Hit_Mid_Right) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Mid_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_MidR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Mid_Right) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Mid_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Mid_Right) // FUNCTION: SHH 0x10bab3e0 // FUNCTION: SHH 0x10bab430 // FUNCTION: SHH 0x10bab470 // FUNCTION: SHH 0x10bab690 // FUNCTION: SHH 0x10bab6b0 // FUNCTION: SHH 0x10bab700 // FUNCTION: SHH 0x10bab720 // FUNCTION: SHH 0x10bab740 // FUNCTION: SHH 0x10bab760 // FUNCTION: SHH 0x10bab780 // FUNCTION: SHH 0x10bab7a0 // FUNCTION: SHH 0x10bab7c0 // FUNCTION: SHH 0x10bab7e0 // FUNCTION: SHH 0x10bab810
short sq_idx_R2_Hit_Low_Front;
SCRIPT_SEQUENCE(seq_R2_Hit_Low_Front, char_script_Human, "R2_Hit_Low_Front", sq_idx_R2_Hit_Low_Front) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Low_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_LowF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Low_Front) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Low_Front, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Low_Front) // FUNCTION: SHH 0x10bab840 // FUNCTION: SHH 0x10bab890 // FUNCTION: SHH 0x10bab8d0 // FUNCTION: SHH 0x10babaf0 // FUNCTION: SHH 0x10babb10 // FUNCTION: SHH 0x10babb60 // FUNCTION: SHH 0x10babb80 // FUNCTION: SHH 0x10babba0 // FUNCTION: SHH 0x10babbc0 // FUNCTION: SHH 0x10babbe0 // FUNCTION: SHH 0x10babc00 // FUNCTION: SHH 0x10babc20 // FUNCTION: SHH 0x10babc40 // FUNCTION: SHH 0x10babc70
short sq_idx_R3_Hit_High_Front_Up;
SCRIPT_SEQUENCE(seq_R3_Hit_High_Front_Up, char_script_Human, "R3_Hit_High_Front_Up", sq_idx_R3_Hit_High_Front_Up) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_High_Front_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_High_Front_Up) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_High_Front_Up, char_script_Human) if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_High_Front_Up) short sq_idx_R3_Hit_High_Front_Down; // FUNCTION: SHH 0x10babca0 // FUNCTION: SHH 0x10babcf0 // FUNCTION: SHH 0x10babd30 // FUNCTION: SHH 0x10babf50 // FUNCTION: SHH 0x10babf70 // FUNCTION: SHH 0x10babfc0 // FUNCTION: SHH 0x10babfe0 // FUNCTION: SHH 0x10bac000 // FUNCTION: SHH 0x10bac020 // FUNCTION: SHH 0x10bac040 // FUNCTION: SHH 0x10bac060 // FUNCTION: SHH 0x10bac080 // FUNCTION: SHH 0x10bac0a0 // FUNCTION: SHH 0x10bac0d0
SCRIPT_SEQUENCE(seq_R3_Hit_High_Front_Down, char_script_Human, "R3_Hit_High_Front_Down", sq_idx_R3_Hit_High_Front_Down) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_High_Front_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_High_Front_Down) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_High_Front_Down, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_High_Front_Down) short sq_idx_R3_Hit_High_Front_Left; // FUNCTION: SHH 0x10bac1c0 // FUNCTION: SHH 0x10bac210 // FUNCTION: SHH 0x10bac250 // FUNCTION: SHH 0x10bac470 // FUNCTION: SHH 0x10bac490 // FUNCTION: SHH 0x10bac4e0 // FUNCTION: SHH 0x10bac500 // FUNCTION: SHH 0x10bac520 // FUNCTION: SHH 0x10bac540 // FUNCTION: SHH 0x10bac560 // FUNCTION: SHH 0x10bac580 // FUNCTION: SHH 0x10bac5a0 // FUNCTION: SHH 0x10bac5c0 // FUNCTION: SHH 0x10bac5f0
SCRIPT_SEQUENCE(seq_R3_Hit_High_Front_Left, char_script_Human, "R3_Hit_High_Front_Left", sq_idx_R3_Hit_High_Front_Left) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_High_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_High_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_High_Front_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_High_Front_Left) short sq_idx_R3_Hit_High_Front_Right; // FUNCTION: SHH 0x10bac620 // FUNCTION: SHH 0x10bac670 // FUNCTION: SHH 0x10bac6b0 // FUNCTION: SHH 0x10bac8d0 // FUNCTION: SHH 0x10bac8f0 // FUNCTION: SHH 0x10bac940 // FUNCTION: SHH 0x10bac960 // FUNCTION: SHH 0x10bac980 // FUNCTION: SHH 0x10bac9a0 // FUNCTION: SHH 0x10bac9c0 // FUNCTION: SHH 0x10bac9e0 // FUNCTION: SHH 0x10baca00 // FUNCTION: SHH 0x10baca20 // FUNCTION: SHH 0x10baca50
SCRIPT_SEQUENCE(seq_R3_Hit_High_Front_Right, char_script_Human, "R3_Hit_High_Front_Right", sq_idx_R3_Hit_High_Front_Right) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_High_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_High_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_High_Front_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_High_Front_Right) short sq_idx_R3_Hit_High_Back; // FUNCTION: SHH 0x10baca80 // FUNCTION: SHH 0x10bacad0 // FUNCTION: SHH 0x10bacb10 // FUNCTION: SHH 0x10bacd30 // FUNCTION: SHH 0x10bacd50 // FUNCTION: SHH 0x10bacda0 // FUNCTION: SHH 0x10bacdc0 // FUNCTION: SHH 0x10bacde0 // FUNCTION: SHH 0x10bace00 // FUNCTION: SHH 0x10bace20 // FUNCTION: SHH 0x10bace40 // FUNCTION: SHH 0x10bace60 // FUNCTION: SHH 0x10bace80 // FUNCTION: SHH 0x10baceb0
SCRIPT_SEQUENCE(seq_R3_Hit_High_Back, char_script_Human, "R3_Hit_High_Back", sq_idx_R3_Hit_High_Back) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_High_Back) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_High_Back, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_High_Back) short sq_idx_R3_Hit_High_Left; // FUNCTION: SHH 0x10bacee0 // FUNCTION: SHH 0x10bacf30 // FUNCTION: SHH 0x10bacf70 // FUNCTION: SHH 0x10bad190 // FUNCTION: SHH 0x10bad1b0 // FUNCTION: SHH 0x10bad200 // FUNCTION: SHH 0x10bad220 // FUNCTION: SHH 0x10bad240 // FUNCTION: SHH 0x10bad260 // FUNCTION: SHH 0x10bad280 // FUNCTION: SHH 0x10bad2a0 // FUNCTION: SHH 0x10bad2c0 // FUNCTION: SHH 0x10bad2e0 // FUNCTION: SHH 0x10bad310
SCRIPT_SEQUENCE(seq_R3_Hit_High_Left, char_script_Human, "R3_Hit_High_Left", sq_idx_R3_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_High_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_High_Left) short sq_idx_R3_Hit_High_Right; // FUNCTION: SHH 0x10bad340 // FUNCTION: SHH 0x10bad390 // FUNCTION: SHH 0x10bad3d0 // FUNCTION: SHH 0x10bad5f0 // FUNCTION: SHH 0x10bad610 // FUNCTION: SHH 0x10bad660 // FUNCTION: SHH 0x10bad680 // FUNCTION: SHH 0x10bad6a0 // FUNCTION: SHH 0x10bad6c0 // FUNCTION: SHH 0x10bad6e0 // FUNCTION: SHH 0x10bad700 // FUNCTION: SHH 0x10bad720 // FUNCTION: SHH 0x10bad740 // FUNCTION: SHH 0x10bad770
SCRIPT_SEQUENCE(seq_R3_Hit_High_Right, char_script_Human, "R3_Hit_High_Right", sq_idx_R3_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_High_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_High_Right) // FUNCTION: SHH 0x10bad7a0 // FUNCTION: SHH 0x10bad7f0 // FUNCTION: SHH 0x10bad830 // FUNCTION: SHH 0x10bada50 // FUNCTION: SHH 0x10bada70 // FUNCTION: SHH 0x10badac0 // FUNCTION: SHH 0x10badae0 // FUNCTION: SHH 0x10badb00 // FUNCTION: SHH 0x10badb20 // FUNCTION: SHH 0x10badb40 // FUNCTION: SHH 0x10badb60 // FUNCTION: SHH 0x10badb80 // FUNCTION: SHH 0x10badba0 // FUNCTION: SHH 0x10badbd0
short sq_idx_R3_Hit_Mid_Front_Up;
SCRIPT_SEQUENCE(seq_R3_Hit_Mid_Front_Up, char_script_Human, "R3_Hit_Mid_Front_Up", sq_idx_R3_Hit_Mid_Front_Up) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_Mid_Front_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_MidF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_Mid_Front_Up) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_Mid_Front_Up, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_Mid_Front_Up) short sq_idx_R3_Hit_Mid_Front_Left; // FUNCTION: SHH 0x10badc00 // FUNCTION: SHH 0x10badc50 // FUNCTION: SHH 0x10badc90 // FUNCTION: SHH 0x10badeb0 // FUNCTION: SHH 0x10baded0 // FUNCTION: SHH 0x10badf20 // FUNCTION: SHH 0x10badf40 // FUNCTION: SHH 0x10badf60 // FUNCTION: SHH 0x10badf80 // FUNCTION: SHH 0x10badfa0 // FUNCTION: SHH 0x10badfc0 // FUNCTION: SHH 0x10badfe0 // FUNCTION: SHH 0x10bae000 // FUNCTION: SHH 0x10bae030
SCRIPT_SEQUENCE(seq_R3_Hit_Mid_Front_Left, char_script_Human, "R3_Hit_Mid_Front_Left", sq_idx_R3_Hit_Mid_Front_Left) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_Mid_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_MidFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_Mid_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_Mid_Front_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_Mid_Front_Left) short sq_idx_R3_Hit_Mid_Front_Right; // FUNCTION: SHH 0x10bae060 // FUNCTION: SHH 0x10bae0b0 // FUNCTION: SHH 0x10bae0f0 // FUNCTION: SHH 0x10bae310 // FUNCTION: SHH 0x10bae330 // FUNCTION: SHH 0x10bae380 // FUNCTION: SHH 0x10bae3a0 // FUNCTION: SHH 0x10bae3c0 // FUNCTION: SHH 0x10bae3e0 // FUNCTION: SHH 0x10bae400 // FUNCTION: SHH 0x10bae420 // FUNCTION: SHH 0x10bae440 // FUNCTION: SHH 0x10bae460 // FUNCTION: SHH 0x10bae490
SCRIPT_SEQUENCE(seq_R3_Hit_Mid_Front_Right, char_script_Human, "R3_Hit_Mid_Front_Right", sq_idx_R3_Hit_Mid_Front_Right) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_Mid_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_MidFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_Mid_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_Mid_Front_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_Mid_Front_Right) short sq_idx_R3_Hit_Mid_Front; // FUNCTION: SHH 0x10bae4c0 // FUNCTION: SHH 0x10bae510 // FUNCTION: SHH 0x10bae550 // FUNCTION: SHH 0x10bae770 // FUNCTION: SHH 0x10bae790 // FUNCTION: SHH 0x10bae7e0 // FUNCTION: SHH 0x10bae800 // FUNCTION: SHH 0x10bae820 // FUNCTION: SHH 0x10bae840 // FUNCTION: SHH 0x10bae860 // FUNCTION: SHH 0x10bae880 // FUNCTION: SHH 0x10bae8a0 // FUNCTION: SHH 0x10bae8c0 // FUNCTION: SHH 0x10bae8f0
SCRIPT_SEQUENCE(seq_R3_Hit_Mid_Front, char_script_Human, "R3_Hit_Mid_Front", sq_idx_R3_Hit_Mid_Front) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_Mid_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_MidF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_Mid_Front) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_Mid_Front, char_script_Human) if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_Mid_Front) short sq_idx_R3_Hit_Mid_Back; // FUNCTION: SHH 0x10bae920 // FUNCTION: SHH 0x10bae970 // FUNCTION: SHH 0x10bae9b0 // FUNCTION: SHH 0x10baebd0 // FUNCTION: SHH 0x10baebf0 // FUNCTION: SHH 0x10baec40 // FUNCTION: SHH 0x10baec60 // FUNCTION: SHH 0x10baec80 // FUNCTION: SHH 0x10baeca0 // FUNCTION: SHH 0x10baecc0 // FUNCTION: SHH 0x10baece0 // FUNCTION: SHH 0x10baed00 // FUNCTION: SHH 0x10baed20 // FUNCTION: SHH 0x10baed50
SCRIPT_SEQUENCE(seq_R3_Hit_Mid_Back, char_script_Human, "R3_Hit_Mid_Back", sq_idx_R3_Hit_Mid_Back) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_Mid_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_MidB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_Mid_Back) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_Mid_Back, char_script_Human) if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_Mid_Back) short sq_idx_R3_Hit_Mid_Left; // FUNCTION: SHH 0x10baee40 // FUNCTION: SHH 0x10baee90 // FUNCTION: SHH 0x10baeed0 // FUNCTION: SHH 0x10baf0f0 // FUNCTION: SHH 0x10baf110 // FUNCTION: SHH 0x10baf160 // FUNCTION: SHH 0x10baf180 // FUNCTION: SHH 0x10baf1a0 // FUNCTION: SHH 0x10baf1c0 // FUNCTION: SHH 0x10baf1e0 // FUNCTION: SHH 0x10baf200 // FUNCTION: SHH 0x10baf220 // FUNCTION: SHH 0x10baf240 // FUNCTION: SHH 0x10baf270
SCRIPT_SEQUENCE(seq_R3_Hit_Mid_Left, char_script_Human, "R3_Hit_Mid_Left", sq_idx_R3_Hit_Mid_Left) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_Mid_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_MidL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_Mid_Left) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_Mid_Left, char_script_Human) if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_Mid_Left) short sq_idx_R3_Hit_Mid_Right; // FUNCTION: SHH 0x10baf360 // FUNCTION: SHH 0x10baf3b0 // FUNCTION: SHH 0x10baf3f0 // FUNCTION: SHH 0x10baf610 // FUNCTION: SHH 0x10baf630 // FUNCTION: SHH 0x10baf680 // FUNCTION: SHH 0x10baf6a0 // FUNCTION: SHH 0x10baf6c0 // FUNCTION: SHH 0x10baf6e0 // FUNCTION: SHH 0x10baf700 // FUNCTION: SHH 0x10baf720 // FUNCTION: SHH 0x10baf740 // FUNCTION: SHH 0x10baf760 // FUNCTION: SHH 0x10baf790
SCRIPT_SEQUENCE(seq_R3_Hit_Mid_Right, char_script_Human, "R3_Hit_Mid_Right", sq_idx_R3_Hit_Mid_Right) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_Mid_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_MidR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_Mid_Right) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_Mid_Right, char_script_Human) if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_Mid_Right) // FUNCTION: SHH 0x10baf880 // FUNCTION: SHH 0x10baf8d0 // FUNCTION: SHH 0x10baf910 // FUNCTION: SHH 0x10bafb30 // FUNCTION: SHH 0x10bafb50 // FUNCTION: SHH 0x10bafba0 // FUNCTION: SHH 0x10bafbc0 // FUNCTION: SHH 0x10bafbe0 // FUNCTION: SHH 0x10bafc00 // FUNCTION: SHH 0x10bafc20 // FUNCTION: SHH 0x10bafc40 // FUNCTION: SHH 0x10bafc60 // FUNCTION: SHH 0x10bafc80 // FUNCTION: SHH 0x10bafcb0






// Looped reaction to being sawed: faces the attacker and is jolted back a little every 7 ticks. Goes on to
// R2_Hit_High_Front_Up once the attacker stops attacking or is more than 60 units away. Ends when no health is
// left, which leads to the death state.
short sq_idx_Human_Saw_React;
SCRIPT_SEQUENCE(seq_Human_Saw_React, char_script_Human, "Human_Saw_React", sq_idx_Human_Saw_React) // FUNCTION: SHH 0x10bafda0

SCRIPT_SEQUENCE_INIT(seq_Human_Saw_React) // FUNCTION: SHH 0x10bafdf0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R1_MidF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Human_Saw_React) // FUNCTION: SHH 0x10bafe40
	SCRIPT_SEQUENCE_EVENT(seq_Human_Saw_React, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bafec0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Saw_React, char_script_Human, TFrameRangeCondition condition(0, -1, -1), if ((c.Sequence_GetTick(0) % 7) == 1) { c.Phys_Nudge(0.0f, 0.0f, -2.5f); }) // FUNCTION: SHH 0x10bafee0


SCRIPT_SEQUENCE_TICK(seq_Human_Saw_React, char_script_Human) // FUNCTION: SHH 0x10baff30
	if (!(c.Health_GetPoints() > 0.0f)) { c.BlendFromCommittedState(-1, -1); } else { if (!c.Target_IsSqCat(_sqcat_attack, -1) || c.Target_DistanceBeyond(60.0f, c.stalkTarget)) { c.Blend(sq_idx_R2_Hit_High_Front_Up, 0, 10, false); } } if (c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }








SCRIPT_SEQUENCE_INSTANCE(seq_Human_Saw_React)

// Long coughing fit once enough of the Smog's smoke has built up. The player gets the struggle prompt, and
// pressing the button speeds up the slow parts. Immune to smog projectiles meanwhile and for 200 ticks after.
short sq_idx_Human_Cough_React;
SCRIPT_SEQUENCE(seq_Human_Cough_React, char_script_Human, "Human_Cough_React", sq_idx_Human_Cough_React) // FUNCTION: SHH 0x10bb0000

SCRIPT_SEQUENCE_INIT(seq_Human_Cough_React) // FUNCTION: SHH 0x10bb0050
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_cower_cough";
	m_speed = 1.2f;


SCRIPT_SEQUENCE_EVENTS(seq_Human_Cough_React) // FUNCTION: SHH 0x10bb00a0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb0370
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.tTicksSpentInSeq = 0;
		c.rHumanGrapplePowerPool = 0.0f;
		c.rEnemyGrapplePower = 0.0f;
		c.tImmuneToSmogProj = 9999;
		c.tTicksUntilSmogPwrCountsDown = 0;
		if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
			c.Hud_TriggerStrugglePrompt((static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) ? 6 : 0x4f);) // FUNCTION: SHH 0x10bb0390
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Hud_UntriggerStrugglePrompt(); } c.tBlockTappedRecently = 15; c.tImmuneToSmogProj = 200;) // FUNCTION: SHH 0x10bb0480




	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb04f0



	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10bb0520
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TFrameRangeCondition condition(20, 20, 0), c.FX_SpawnTransient(c.fxSawEngineSmoke, TIDStringLiteral("IDS_FX_HUMAN_COUGH")); c.FX_AttachBone(c.fxSawEngineSmoke, TIDStringLiteral("tongue"), true, 0); c.FX_SendEvent(c.fxSawEngineSmoke, PEM_TRIGGER);) // FUNCTION: SHH 0x10bb0540

	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TFrameRangeCondition condition(21, 109, -1), ) // FUNCTION: SHH 0x10bb0620
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TFrameRangeCondition condition(110, 110, 0), c.FX_SpawnTransient(c.fxSawEngineSmoke, TIDStringLiteral("IDS_FX_HUMAN_COUGH")); c.FX_AttachBone(c.fxSawEngineSmoke, TIDStringLiteral("tongue"), true, 0); c.FX_SendEvent(c.fxSawEngineSmoke, PEM_TRIGGER);) // FUNCTION: SHH 0x10bb0640

	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TFrameRangeCondition condition(111, 114, -1), ) // FUNCTION: SHH 0x10bb0720
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TFrameRangeCondition condition(115, 115, 0),
		c.rHumanGrapplePowerPool = 0.0f;) // FUNCTION: SHH 0x10bb0740


	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TFrameRangeCondition condition(116, 150, -1), ) // FUNCTION: SHH 0x10bb0770
SCRIPT_SEQUENCE_TICK(seq_Human_Cough_React, char_script_Human) // FUNCTION: SHH 0x10bb0790
	c.tTicksSpentInSeq++;
	if (c.gbCommand_WasOn((static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) ? 6 : 0x4f, 0, 0, 2))
		c.rHumanGrapplePowerPool += 1.0f;
	int iAnimTick = c.Anim_GetTick(0);
	if (c.rHumanGrapplePowerPool <= 5.0 && ((iAnimTick >= 25 && iAnimTick < 48) || (iAnimTick >= 115 && iAnimTick < 136)))
		c.Anim_SetSpeed(c.rHumanGrapplePowerPool * 0.3f + 0.3f, 0);
	else
		c.Anim_SetSpeed(1.2f, 0);
	if (!(c.Health_GetPoints() > 0.0f))
		c.BlendFromCommittedState(-1, -1);
SCRIPT_SEQUENCE_INSTANCE(seq_Human_Cough_React)

// Short version of Human_Cough_React: one cough and one slow part that the player can speed up by pressing the
// prompted button. Immune to smog projectiles meanwhile and for 200 ticks after.
short sq_idx_Human_Cough_Short;
SCRIPT_SEQUENCE(seq_Human_Cough_Short, char_script_Human, "Human_Cough_Short", sq_idx_Human_Cough_Short) // FUNCTION: SHH 0x10bb08f0

SCRIPT_SEQUENCE_INIT(seq_Human_Cough_Short) // FUNCTION: SHH 0x10bb0940
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_cower_cough";
	m_speed = 1.2f;

SCRIPT_SEQUENCE_EVENTS(seq_Human_Cough_Short) // FUNCTION: SHH 0x10bb0990
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_Short, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb0b10
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.tTicksSpentInSeq = 0;
		c.rHumanGrapplePowerPool = 0.0f;
		c.rEnemyGrapplePower = 0.0f;
		c.tImmuneToSmogProj = 9999;
		c.tTicksUntilSmogPwrCountsDown = 0;
		if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
			c.Hud_TriggerStrugglePrompt((static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) ? 6 : 0x4f);) // FUNCTION: SHH 0x10bb0b30
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Hud_UntriggerStrugglePrompt(); } c.tBlockTappedRecently = 15; c.tImmuneToSmogProj = 200;) // FUNCTION: SHH 0x10bb0c20




	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb0c90



	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_Short, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10bb0cc0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_Short, char_script_Human, TFrameRangeCondition condition(20, 20, 0), c.FX_SpawnTransient(c.fxSawEngineSmoke, TIDStringLiteral("IDS_FX_HUMAN_COUGH")); c.FX_AttachBone(c.fxSawEngineSmoke, TIDStringLiteral("tongue"), true, 0); c.FX_SendEvent(c.fxSawEngineSmoke, PEM_TRIGGER);) // FUNCTION: SHH 0x10bb0ce0

	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_Short, char_script_Human, TFrameRangeCondition condition(21, 80, -1), ) // FUNCTION: SHH 0x10bb0dc0
SCRIPT_SEQUENCE_TICK(seq_Human_Cough_Short, char_script_Human) // FUNCTION: SHH 0x10bb0de0
	c.tTicksSpentInSeq++;
	if (c.gbCommand_WasOn((static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) ? 6 : 0x4f, 0, 0, 2))
		c.rHumanGrapplePowerPool += 1.0f;
	int iAnimTick = c.Anim_GetTick(0);
	if (c.rHumanGrapplePowerPool <= 5.0 && (iAnimTick >= 25 && iAnimTick < 48))
		c.Anim_SetSpeed(c.rHumanGrapplePowerPool * 0.3f + 0.3f, 0);
	else
		c.Anim_SetSpeed(1.2f, 0);
	if (!(c.Health_GetPoints() > 0.0f))
		c.BlendFromCommittedState(-1, -1);
SCRIPT_SEQUENCE_INSTANCE(seq_Human_Cough_Short)

// Dazed loop once the stun points are used up. At the start it switches at random to one of three other idle
// variants or stays. After 200 ticks it regains 10 stun points and recovers, unless the stun is permanent.
short sq_idx_Human_Stunned_Base;
SCRIPT_SEQUENCE(seq_Human_Stunned_Base, char_script_Human, "Human_Stunned_Base", sq_idx_Human_Stunned_Base) // FUNCTION: SHH 0x10bb0f30

SCRIPT_SEQUENCE_INIT(seq_Human_Stunned_Base) // FUNCTION: SHH 0x10bb0f80
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_animName = "ODR_Stunned_Idle_v1";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Human_Stunned_Base) // FUNCTION: SHH 0x10bb1070
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_Base, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb1110
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_Base, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), const int iRand = c.giRandom(1, 4); if (iRand == 2) { c.Blend(sq_idx_Human_Stunned_2, 0, 10, false); } else if (iRand == 3) { c.Blend(sq_idx_Human_Stunned_3, 0, 10, false); } else if (iRand == 4) { c.Blend(sq_idx_Human_Stunned_4, 0, 10, false); } else { c.iTimeSpentInSeq = 0; }) // FUNCTION: SHH 0x10bb1130










	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_Base, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb11c0
SCRIPT_SEQUENCE_TICK(seq_Human_Stunned_Base, char_script_Human) // FUNCTION: SHH 0x10bb11e0
	c.iTimeSpentInSeq = c.iTimeSpentInSeq + 1; if (c.iTimeSpentInSeq > 200 && !c.bPermanentStun) { c.Stun_Change(10.0f); const int iRand = c.giRandom(1, 3); if (iRand == 1) { c.Blend(sq_idx_Human_StunRecover_1, 0, 10, false); } else if (iRand == 2) { c.Blend(sq_idx_Human_StunRecover_2, 0, 10, false); } else if (iRand == 3) { c.Blend(sq_idx_Human_StunRecover_3, 0, 10, false); } }













SCRIPT_SEQUENCE_INSTANCE(seq_Human_Stunned_Base)

// Second variant of the dazed loop. After 200 ticks it gives back 10 stun points and goes on to a random
// recovery, unless the stun is permanent.
short sq_idx_Human_Stunned_2;
SCRIPT_SEQUENCE(seq_Human_Stunned_2, char_script_Human, "Human_Stunned_2", sq_idx_Human_Stunned_2) // FUNCTION: SHH 0x10bb12c0

SCRIPT_SEQUENCE_INIT(seq_Human_Stunned_2) // FUNCTION: SHH 0x10bb1310
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_animName = "ODR_Stunned_Idle_v2";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Human_Stunned_2) // FUNCTION: SHH 0x10bb1400
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb14a0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.iTimeSpentInSeq = 0;) // FUNCTION: SHH 0x10bb14c0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_2, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb14f0
SCRIPT_SEQUENCE_TICK(seq_Human_Stunned_2, char_script_Human) // FUNCTION: SHH 0x10bb1510
	c.iTimeSpentInSeq = c.iTimeSpentInSeq + 1; if (c.iTimeSpentInSeq > 200 && !c.bPermanentStun) { c.Stun_Change(10.0f); const int iRand = c.giRandom(1, 3); if (iRand == 1) { c.Blend(sq_idx_Human_StunRecover_1, 0, 10, false); } else if (iRand == 2) { c.Blend(sq_idx_Human_StunRecover_2, 0, 10, false); } else if (iRand == 3) { c.Blend(sq_idx_Human_StunRecover_3, 0, 10, false); } }













SCRIPT_SEQUENCE_INSTANCE(seq_Human_Stunned_2)

// Third variant of the dazed loop. After 200 ticks it gives back 10 stun points and goes on to a random
// recovery, unless the stun is permanent.
short sq_idx_Human_Stunned_3;
SCRIPT_SEQUENCE(seq_Human_Stunned_3, char_script_Human, "Human_Stunned_3", sq_idx_Human_Stunned_3) // FUNCTION: SHH 0x10bb15f0

SCRIPT_SEQUENCE_INIT(seq_Human_Stunned_3) // FUNCTION: SHH 0x10bb1640
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_animName = "ODR_Stunned_Idle_v3";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Human_Stunned_3) // FUNCTION: SHH 0x10bb1730
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb17d0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.iTimeSpentInSeq = 0;) // FUNCTION: SHH 0x10bb17f0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_3, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb1820
SCRIPT_SEQUENCE_TICK(seq_Human_Stunned_3, char_script_Human) // FUNCTION: SHH 0x10bb1840
	c.iTimeSpentInSeq = c.iTimeSpentInSeq + 1; if (c.iTimeSpentInSeq > 200 && !c.bPermanentStun) { c.Stun_Change(10.0f); const int iRand = c.giRandom(1, 3); if (iRand == 1) { c.Blend(sq_idx_Human_StunRecover_1, 0, 10, false); } else if (iRand == 2) { c.Blend(sq_idx_Human_StunRecover_2, 0, 10, false); } else if (iRand == 3) { c.Blend(sq_idx_Human_StunRecover_3, 0, 10, false); } }













SCRIPT_SEQUENCE_INSTANCE(seq_Human_Stunned_3)

// Fourth variant of the dazed loop. After 200 ticks it gives back 10 stun points and goes on to a random
// recovery, unless the stun is permanent.
short sq_idx_Human_Stunned_4;
SCRIPT_SEQUENCE(seq_Human_Stunned_4, char_script_Human, "Human_Stunned_4", sq_idx_Human_Stunned_4) // FUNCTION: SHH 0x10bb1920

SCRIPT_SEQUENCE_INIT(seq_Human_Stunned_4) // FUNCTION: SHH 0x10bb1970
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_animName = "ODR_Stunned_Idle_v4";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Human_Stunned_4) // FUNCTION: SHH 0x10bb1a60
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_4, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb1b00
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_4, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.iTimeSpentInSeq = 0;) // FUNCTION: SHH 0x10bb1b20
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_4, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb1b50
SCRIPT_SEQUENCE_TICK(seq_Human_Stunned_4, char_script_Human) // FUNCTION: SHH 0x10bb1b70
	c.iTimeSpentInSeq = c.iTimeSpentInSeq + 1; if (c.iTimeSpentInSeq > 200 && !c.bPermanentStun) { c.Stun_Change(10.0f); const int iRand = c.giRandom(1, 3); if (iRand == 1) { c.Blend(sq_idx_Human_StunRecover_1, 0, 10, false); } else if (iRand == 2) { c.Blend(sq_idx_Human_StunRecover_2, 0, 10, false); } else if (iRand == 3) { c.Blend(sq_idx_Human_StunRecover_3, 0, 10, false); } }













SCRIPT_SEQUENCE_INSTANCE(seq_Human_Stunned_4)



// Shakes off the stun with the first recovery clip, then returns to normal behaviour.
short sq_idx_Human_StunRecover_1;
SCRIPT_SEQUENCE(seq_Human_StunRecover_1, char_script_Human, "Human_StunRecover_1", sq_idx_Human_StunRecover_1) // FUNCTION: SHH 0x10bb1c50

SCRIPT_SEQUENCE_INIT(seq_Human_StunRecover_1) // FUNCTION: SHH 0x10bb1ca0
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_animName = "ODR_Stunned_Recovery_v1";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Human_StunRecover_1) // FUNCTION: SHH 0x10bb1d90
	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb1e30
	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb1e50


	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_1, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb1e80
SCRIPT_SEQUENCE_TICK(seq_Human_StunRecover_1, char_script_Human) // FUNCTION: SHH 0x10bb1ea0

SCRIPT_SEQUENCE_INSTANCE(seq_Human_StunRecover_1)


// Shakes off the stun with the second recovery clip, then returns to normal behaviour.
short sq_idx_Human_StunRecover_2;
SCRIPT_SEQUENCE(seq_Human_StunRecover_2, char_script_Human, "Human_StunRecover_2", sq_idx_Human_StunRecover_2) // FUNCTION: SHH 0x10bb1ed0

SCRIPT_SEQUENCE_INIT(seq_Human_StunRecover_2) // FUNCTION: SHH 0x10bb1f20
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_animName = "ODR_Stunned_Recovery_v2";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Human_StunRecover_2) // FUNCTION: SHH 0x10bb2010
	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb20b0
	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb20d0


	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_2, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb2100
SCRIPT_SEQUENCE_TICK(seq_Human_StunRecover_2, char_script_Human) // FUNCTION: SHH 0x10bb2120

SCRIPT_SEQUENCE_INSTANCE(seq_Human_StunRecover_2)

// Shakes off the stun with the third recovery clip, then returns to normal behaviour. From frame 51 on, the
// dodge command with the stick to the left or right starts a dodge roll to that side.
short sq_idx_Human_StunRecover_3;
SCRIPT_SEQUENCE(seq_Human_StunRecover_3, char_script_Human, "Human_StunRecover_3", sq_idx_Human_StunRecover_3) // FUNCTION: SHH 0x10bb2150

SCRIPT_SEQUENCE_INIT(seq_Human_StunRecover_3) // FUNCTION: SHH 0x10bb21a0
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_animName = "ODR_Stunned_Recovery_v3";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Human_StunRecover_3) // FUNCTION: SHH 0x10bb2290
	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb2370
	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb2390


	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_3, char_script_Human, TFrameRangeCondition condition(0, 50, -1), ) // FUNCTION: SHH 0x10bb23c0
	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_3, char_script_Human, TFrameRangeCondition condition(51, -1, -1), c.AI_Blend(c.gbCommand_WasOn(6, 0, 0, 2) && (true ? !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) : !(c.replicatedControls.ctrlCameraSpeed <= 0.1f)) && c.Control_DetermineStickInput(true, -90.0f, 90.0f), sq_idx_DodgeRoll_Left, 0, 10, false, 24); c.AI_Blend(c.gbCommand_WasOn(6, 0, 0, 2) && (true ? !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) : !(c.replicatedControls.ctrlCameraSpeed <= 0.1f)) && c.Control_DetermineStickInput(true, 90.0f, 90.0f), sq_idx_DodgeRoll_Right, 0, 10, false, 24);) // FUNCTION: SHH 0x10bb23e0


SCRIPT_SEQUENCE_TICK(seq_Human_StunRecover_3, char_script_Human) // FUNCTION: SHH 0x10bb25b0



SCRIPT_SEQUENCE_INSTANCE(seq_Human_StunRecover_3)







// The knife bounces off a wall during any swing but a right attack. The weapon stops doing damage at once;
// normal behaviour returns when the clip ends.
short sq_idx_Knife_WallRecoil_R;
SCRIPT_SEQUENCE(seq_Knife_WallRecoil_R, char_script_Human, "Knife_WallRecoil_R", sq_idx_Knife_WallRecoil_R) // FUNCTION: SHH 0x10bb25e0

SCRIPT_SEQUENCE_INIT(seq_Knife_WallRecoil_R) // FUNCTION: SHH 0x10bb2630
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_knife_bounceback";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Knife_WallRecoil_R) // FUNCTION: SHH 0x10bb2670
	SCRIPT_SEQUENCE_EVENT(seq_Knife_WallRecoil_R, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb2730
	SCRIPT_SEQUENCE_EVENT(seq_Knife_WallRecoil_R, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10bb2750
	SCRIPT_SEQUENCE_EVENT(seq_Knife_WallRecoil_R, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb2780
	SCRIPT_SEQUENCE_EVENT(seq_Knife_WallRecoil_R, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb27b0

SCRIPT_SEQUENCE_TICK(seq_Knife_WallRecoil_R, char_script_Human) // FUNCTION: SHH 0x10bb27d0

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_WallRecoil_R)

// The knife bounces off a wall during a right attack. Same clip as Knife_WallRecoil_R; the weapon stops doing
// damage at once.
short sq_idx_Knife_WallRecoil_L;
SCRIPT_SEQUENCE(seq_Knife_WallRecoil_L, char_script_Human, "Knife_WallRecoil_L", sq_idx_Knife_WallRecoil_L) // FUNCTION: SHH 0x10bb2800

SCRIPT_SEQUENCE_INIT(seq_Knife_WallRecoil_L) // FUNCTION: SHH 0x10bb2850
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_knife_bounceback";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Knife_WallRecoil_L) // FUNCTION: SHH 0x10bb2890
	SCRIPT_SEQUENCE_EVENT(seq_Knife_WallRecoil_L, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb2950
	SCRIPT_SEQUENCE_EVENT(seq_Knife_WallRecoil_L, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10bb2970
	SCRIPT_SEQUENCE_EVENT(seq_Knife_WallRecoil_L, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb29a0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_WallRecoil_L, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb29d0

SCRIPT_SEQUENCE_TICK(seq_Knife_WallRecoil_L, char_script_Human) // FUNCTION: SHH 0x10bb29f0

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_WallRecoil_L)


// The pipe bounces off a wall during any swing but a right attack. The weapon stops doing damage at once;
// normal behaviour returns when the clip ends.
short sq_idx_Pipe_WallRecoil_R;
SCRIPT_SEQUENCE(seq_Pipe_WallRecoil_R, char_script_Human, "Pipe_WallRecoil_R", sq_idx_Pipe_WallRecoil_R) // FUNCTION: SHH 0x10bb2a20

SCRIPT_SEQUENCE_INIT(seq_Pipe_WallRecoil_R) // FUNCTION: SHH 0x10bb2a70
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "alx_pipe_bounceback";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_WallRecoil_R) // FUNCTION: SHH 0x10bb2b50
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_R, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb2c10
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_R, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10bb2c30
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_R, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb2c60
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_R, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb2c90

SCRIPT_SEQUENCE_TICK(seq_Pipe_WallRecoil_R, char_script_Human) // FUNCTION: SHH 0x10bb2cb0

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_WallRecoil_R)

// The pipe bounces off a wall during a right attack. The weapon stops doing damage at once; at the end it
// blends back to normal behaviour over 20 ticks.
short sq_idx_Pipe_WallRecoil_L;
SCRIPT_SEQUENCE(seq_Pipe_WallRecoil_L, char_script_Human, "Pipe_WallRecoil_L", sq_idx_Pipe_WallRecoil_L) // FUNCTION: SHH 0x10bb2ce0

SCRIPT_SEQUENCE_INIT(seq_Pipe_WallRecoil_L) // FUNCTION: SHH 0x10bb2d30
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_ComboL_Recoil";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_WallRecoil_L) // FUNCTION: SHH 0x10bb2e10
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_L, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb2f10
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_L, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10bb2f30


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_L, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 20);) // FUNCTION: SHH 0x10bb2f60
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_L, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_L, char_script_Human, TFrameRangeCondition condition(20, 22, 10), ) // FUNCTION: SHH 0x10bb2f90 // FUNCTION: SHH 0x10bb2fb0
SCRIPT_SEQUENCE_TICK(seq_Pipe_WallRecoil_L, char_script_Human) // FUNCTION: SHH 0x10bb2fd0

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_WallRecoil_L)


// The axe bounces off a wall during any swing but a right attack, or during the first light swing. Uses the
// pipe's clip. The weapon stops doing damage at once.
short sq_idx_Axe_WallRecoil_R;
SCRIPT_SEQUENCE(seq_Axe_WallRecoil_R, char_script_Human, "Axe_WallRecoil_R", sq_idx_Axe_WallRecoil_R) // FUNCTION: SHH 0x10bb3000

SCRIPT_SEQUENCE_INIT(seq_Axe_WallRecoil_R) // FUNCTION: SHH 0x10bb3050
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "alx_pipe_bounceback";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_WallRecoil_R) // FUNCTION: SHH 0x10bb3130
	SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_R, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb31f0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_R, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10bb3210
	SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_R, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb3240
	SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_R, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb3270

SCRIPT_SEQUENCE_TICK(seq_Axe_WallRecoil_R, char_script_Human) // FUNCTION: SHH 0x10bb3290

SCRIPT_SEQUENCE_INSTANCE(seq_Axe_WallRecoil_R)

// The axe bounces off a wall during a right attack other than the first light swing. Uses the pipe's clip. The
// weapon stops doing damage at once.
short sq_idx_Axe_WallRecoil_L;
SCRIPT_SEQUENCE(seq_Axe_WallRecoil_L, char_script_Human, "Axe_WallRecoil_L", sq_idx_Axe_WallRecoil_L) // FUNCTION: SHH 0x10bb32c0

SCRIPT_SEQUENCE_INIT(seq_Axe_WallRecoil_L) // FUNCTION: SHH 0x10bb3310
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_ComboL_Recoil";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_WallRecoil_L) // FUNCTION: SHH 0x10bb33f0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_L, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb34f0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_L, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10bb3510


	SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_L, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb3540
	SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_L, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_L, char_script_Human, TFrameRangeCondition condition(20, 22, 10), ) // FUNCTION: SHH 0x10bb3570 // FUNCTION: SHH 0x10bb3590
SCRIPT_SEQUENCE_TICK(seq_Axe_WallRecoil_L, char_script_Human) // FUNCTION: SHH 0x10bb35b0

SCRIPT_SEQUENCE_INSTANCE(seq_Axe_WallRecoil_L)


// The saw bounces off a wall during any swing but a right attack. The weapon stops doing damage at once; normal
// behaviour returns when the clip ends.
short sq_idx_Saw_WallRecoil_R;
SCRIPT_SEQUENCE(seq_Saw_WallRecoil_R, char_script_Human, "Saw_WallRecoil_R", sq_idx_Saw_WallRecoil_R) // FUNCTION: SHH 0x10bb35e0

SCRIPT_SEQUENCE_INIT(seq_Saw_WallRecoil_R) // FUNCTION: SHH 0x10bb3630
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_saw_bounceback";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_WallRecoil_R) // FUNCTION: SHH 0x10bb3670
	SCRIPT_SEQUENCE_EVENT(seq_Saw_WallRecoil_R, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb3730
	SCRIPT_SEQUENCE_EVENT(seq_Saw_WallRecoil_R, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10bb3750
	SCRIPT_SEQUENCE_EVENT(seq_Saw_WallRecoil_R, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb3780
	SCRIPT_SEQUENCE_EVENT(seq_Saw_WallRecoil_R, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb37b0

SCRIPT_SEQUENCE_TICK(seq_Saw_WallRecoil_R, char_script_Human) // FUNCTION: SHH 0x10bb37d0

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_WallRecoil_R)

// The saw bounces off a wall during a right attack. Same clip as Saw_WallRecoil_R; the weapon stops doing
// damage at once.
short sq_idx_Saw_WallRecoil_L;
SCRIPT_SEQUENCE(seq_Saw_WallRecoil_L, char_script_Human, "Saw_WallRecoil_L", sq_idx_Saw_WallRecoil_L) // FUNCTION: SHH 0x10bb3800

SCRIPT_SEQUENCE_INIT(seq_Saw_WallRecoil_L) // FUNCTION: SHH 0x10bb3850
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_saw_bounceback";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_WallRecoil_L) // FUNCTION: SHH 0x10bb3890
	SCRIPT_SEQUENCE_EVENT(seq_Saw_WallRecoil_L, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb3950
	SCRIPT_SEQUENCE_EVENT(seq_Saw_WallRecoil_L, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10bb3970
	SCRIPT_SEQUENCE_EVENT(seq_Saw_WallRecoil_L, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb39a0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_WallRecoil_L, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb39d0

SCRIPT_SEQUENCE_TICK(seq_Saw_WallRecoil_L, char_script_Human) // FUNCTION: SHH 0x10bb39f0

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_WallRecoil_L)
























































// Blocks a level 1 hit with the knife. The block wears off after 15 ticks unless the block command is pressed
// again. An early exit is offered from tick 30 on, but the clip has only 20. After 2.5 seconds of reactions,
// Order soldiers with a rifle or pipe and Curtis answer the target's dodge attack with a counter.
short sq_idx_R1_Block_Knife;
SCRIPT_SEQUENCE(seq_R1_Block_Knife, char_script_Human, "R1_Block_Knife", sq_idx_R1_Block_Knife) SCRIPT_SEQUENCE_INIT(seq_R1_Block_Knife) m_defaultCategory.Set(_sqcat_block); m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Knife_Block_R1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Block_Knife) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tBlockTappedRecently = 15;) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tBlockTappedRecently = 0;) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 15);) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TFrameRangeCondition condition(3, 3, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TFrameRangeCondition condition(4, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TFrameRangeCondition condition(11, 20, -1), ) SCRIPT_SEQUENCE_TICK(seq_R1_Block_Knife, char_script_Human) if (1) { c.Melee_DefenseOfferEarlyExit(30); } if ((c.tBlockTappedRecently <= 0)) { c.CurSequence_SetCategory(_sqcat_block, false, -1); if (c.gbCommand_WasOn(6, 15, 0, 2)) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.tBlockTappedRecently = 15; } } if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R1_Block_Knife) short sq_idx_R2_Block_Knife; // FUNCTION: SHH 0x10bb3a20 // FUNCTION: SHH 0x10bb3a70 // FUNCTION: SHH 0x10bb3ac0 // FUNCTION: SHH 0x10bb3d30 // FUNCTION: SHH 0x10bb3d50 // FUNCTION: SHH 0x10bb3d80 // FUNCTION: SHH 0x10bb3db0 // FUNCTION: SHH 0x10bb3de0 // FUNCTION: SHH 0x10bb3e00 // FUNCTION: SHH 0x10bb3e20 // FUNCTION: SHH 0x10bb3e40 // FUNCTION: SHH 0x10bb3e60 // FUNCTION: SHH 0x10bb3e80 // FUNCTION: SHH 0x10bb3ea0 // FUNCTION: SHH 0x10bb3ec0
SCRIPT_SEQUENCE(seq_R2_Block_Knife, char_script_Human, "R2_Block_Knife", sq_idx_R2_Block_Knife) SCRIPT_SEQUENCE_INIT(seq_R2_Block_Knife) m_defaultCategory.Set(_sqcat_block); m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Knife_Block_R2"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Block_Knife) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tBlockTappedRecently = 15;) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tBlockTappedRecently = 0;) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 15);) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TFrameRangeCondition condition(3, 3, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TFrameRangeCondition condition(4, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TFrameRangeCondition condition(11, 30, -1), ) SCRIPT_SEQUENCE_TICK(seq_R2_Block_Knife, char_script_Human) if (1) { c.Melee_DefenseOfferEarlyExit(30); } if ((c.tBlockTappedRecently <= 0)) { c.CurSequence_SetCategory(_sqcat_block, false, -1); if (c.gbCommand_WasOn(6, 15, 0, 2)) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.tBlockTappedRecently = 15; } } if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R2_Block_Knife) short sq_idx_R3_Block_Knife; // FUNCTION: SHH 0x10bb4020 // FUNCTION: SHH 0x10bb4070 // FUNCTION: SHH 0x10bb40c0 // FUNCTION: SHH 0x10bb4330 // FUNCTION: SHH 0x10bb4350 // FUNCTION: SHH 0x10bb4380 // FUNCTION: SHH 0x10bb43b0 // FUNCTION: SHH 0x10bb43e0 // FUNCTION: SHH 0x10bb4400 // FUNCTION: SHH 0x10bb4420 // FUNCTION: SHH 0x10bb4440 // FUNCTION: SHH 0x10bb4460 // FUNCTION: SHH 0x10bb4480 // FUNCTION: SHH 0x10bb44a0 // FUNCTION: SHH 0x10bb44c0
SCRIPT_SEQUENCE(seq_R3_Block_Knife, char_script_Human, "R3_Block_Knife", sq_idx_R3_Block_Knife) SCRIPT_SEQUENCE_INIT(seq_R3_Block_Knife) m_defaultCategory.Set(_sqcat_block); m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Knife_Block_R3"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Block_Knife) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tBlockTappedRecently = 15;) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tBlockTappedRecently = 0;) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 15);) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TFrameRangeCondition condition(0, 0, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TFrameRangeCondition condition(1, 1, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TLengthModCondition condition(10), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TFrameRangeCondition condition(2, 11, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TFrameRangeCondition condition(12, 12, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TFrameRangeCondition condition(13, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_R3_Block_Knife, char_script_Human) if (1) { c.Melee_DefenseOfferEarlyExit(30); } if ((c.tBlockTappedRecently <= 0)) { c.CurSequence_SetCategory(_sqcat_block, false, -1); if (c.gbCommand_WasOn(6, 15, 0, 2)) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.tBlockTappedRecently = 15; } } if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R3_Block_Knife) // FUNCTION: SHH 0x10bb4620 // FUNCTION: SHH 0x10bb4670 // FUNCTION: SHH 0x10bb46c0 // FUNCTION: SHH 0x10bb4930 // FUNCTION: SHH 0x10bb4950 // FUNCTION: SHH 0x10bb4980 // FUNCTION: SHH 0x10bb49b0 // FUNCTION: SHH 0x10bb49e0 // FUNCTION: SHH 0x10bb4a00 // FUNCTION: SHH 0x10bb4a20 // FUNCTION: SHH 0x10bb4a40 // FUNCTION: SHH 0x10bb4a60 // FUNCTION: SHH 0x10bb4a80 // FUNCTION: SHH 0x10bb4aa0 // FUNCTION: SHH 0x10bb4ac0
short sq_idx_R2_Block_Pipe;
SCRIPT_SEQUENCE(seq_R2_Block_Pipe, char_script_Human, "R2_Block_Pipe", sq_idx_R2_Block_Pipe) SCRIPT_SEQUENCE_INIT(seq_R2_Block_Pipe) m_defaultCategory.Set(_sqcat_block); m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Pipe_BlockF"; m_speed = 1.0f; m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); SCRIPT_SEQUENCE_EVENTS(seq_R2_Block_Pipe) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tBlockTappedRecently = 15;) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tBlockTappedRecently = 0;) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 15);) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TFrameRangeCondition condition(3, 3, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TFrameRangeCondition condition(4, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TFrameRangeCondition condition(11, 30, -1), ) SCRIPT_SEQUENCE_TICK(seq_R2_Block_Pipe, char_script_Human) if (1) { c.Melee_DefenseOfferEarlyExit(30); } if ((c.tBlockTappedRecently <= 0)) { c.CurSequence_SetCategory(_sqcat_block, false, -1); if (c.gbCommand_WasOn(6, 15, 0, 2)) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.tBlockTappedRecently = 15; } } if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R2_Block_Pipe) short sq_idx_R3_Block_Pipe; // FUNCTION: SHH 0x10bb4c20 // FUNCTION: SHH 0x10bb4c70 // FUNCTION: SHH 0x10bb4d60 // FUNCTION: SHH 0x10bb4fd0 // FUNCTION: SHH 0x10bb4ff0 // FUNCTION: SHH 0x10bb5020 // FUNCTION: SHH 0x10bb5050 // FUNCTION: SHH 0x10bb5080 // FUNCTION: SHH 0x10bb50a0 // FUNCTION: SHH 0x10bb50c0 // FUNCTION: SHH 0x10bb50e0 // FUNCTION: SHH 0x10bb5100 // FUNCTION: SHH 0x10bb5120 // FUNCTION: SHH 0x10bb5140 // FUNCTION: SHH 0x10bb5160
SCRIPT_SEQUENCE(seq_R3_Block_Pipe, char_script_Human, "R3_Block_Pipe", sq_idx_R3_Block_Pipe) SCRIPT_SEQUENCE_INIT(seq_R3_Block_Pipe) m_defaultCategory.Set(_sqcat_block); m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Pipe_Block_R3"; m_speed = 1.0f; m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); SCRIPT_SEQUENCE_EVENTS(seq_R3_Block_Pipe) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tBlockTappedRecently = 15;) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tBlockTappedRecently = 0;) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 15);) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TFrameRangeCondition condition(3, 3, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TFrameRangeCondition condition(4, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_R3_Block_Pipe, char_script_Human) if (1) { c.Melee_DefenseOfferEarlyExit(30); } if ((c.tBlockTappedRecently <= 0)) { c.CurSequence_SetCategory(_sqcat_block, false, -1); if (c.gbCommand_WasOn(6, 15, 0, 2)) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.tBlockTappedRecently = 15; } } if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R3_Block_Pipe) // FUNCTION: SHH 0x10bb52c0 // FUNCTION: SHH 0x10bb5310 // FUNCTION: SHH 0x10bb5400 // FUNCTION: SHH 0x10bb5670 // FUNCTION: SHH 0x10bb5690 // FUNCTION: SHH 0x10bb56c0 // FUNCTION: SHH 0x10bb56f0 // FUNCTION: SHH 0x10bb5720 // FUNCTION: SHH 0x10bb5740 // FUNCTION: SHH 0x10bb5760 // FUNCTION: SHH 0x10bb5780 // FUNCTION: SHH 0x10bb57a0 // FUNCTION: SHH 0x10bb57c0 // FUNCTION: SHH 0x10bb57e0 // FUNCTION: SHH 0x10bb5800
short sq_idx_R2_Block_Axe;
SCRIPT_SEQUENCE(seq_R2_Block_Axe, char_script_Human, "R2_Block_Axe", sq_idx_R2_Block_Axe) SCRIPT_SEQUENCE_INIT(seq_R2_Block_Axe) m_defaultCategory.Set(_sqcat_block); m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Pipe_BlockF"; m_speed = 1.0f; m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); SCRIPT_SEQUENCE_EVENTS(seq_R2_Block_Axe) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tBlockTappedRecently = 15;) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tBlockTappedRecently = 0;) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 15);) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TFrameRangeCondition condition(3, 3, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TFrameRangeCondition condition(4, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TFrameRangeCondition condition(11, 30, -1), ) SCRIPT_SEQUENCE_TICK(seq_R2_Block_Axe, char_script_Human) if (1) { c.Melee_DefenseOfferEarlyExit(30); } if ((c.tBlockTappedRecently <= 0)) { c.CurSequence_SetCategory(_sqcat_block, false, -1); if (c.gbCommand_WasOn(6, 15, 0, 2)) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.tBlockTappedRecently = 15; } } if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R2_Block_Axe) // FUNCTION: SHH 0x10bb5960 // FUNCTION: SHH 0x10bb59b0 // FUNCTION: SHH 0x10bb5aa0 // FUNCTION: SHH 0x10bb5d10 // FUNCTION: SHH 0x10bb5d30 // FUNCTION: SHH 0x10bb5d60 // FUNCTION: SHH 0x10bb5d90 // FUNCTION: SHH 0x10bb5dc0 // FUNCTION: SHH 0x10bb5de0 // FUNCTION: SHH 0x10bb5e00 // FUNCTION: SHH 0x10bb5e20 // FUNCTION: SHH 0x10bb5e40 // FUNCTION: SHH 0x10bb5e60 // FUNCTION: SHH 0x10bb5e80 // FUNCTION: SHH 0x10bb5ea0
