// SHV_AxeHead_SeqReaction.cpp
#include "SHV_AxeHeadCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"

















































































































// Flinch from a light (level 1) high hit from behind, then back to normal behaviour. Unless the target is
// making a light attack at the start, further level 1 hits still do damage, but only make the animation jump
// instead of starting a new reaction.
short sq_idx_AxeHead_R1_Hit_High_Back;
SCRIPT_SEQUENCE(seq_AxeHead_R1_Hit_High_Back, char_script_AxeHead, "AxeHead_R1_Hit_High_Back", sq_idx_AxeHead_R1_Hit_High_Back) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R1_Hit_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R1_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R1_Hit_High_Back) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Back, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Target_IsSqCat(50, -1)) c.Immunity(1, 1.0f, 1.0f, "R1_Hit_In_R1_Reaction", false, 536870912); c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Back, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R1_Hit_High_Back, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R1_Hit_High_Back) short sq_idx_AxeHead_R1_Hit_High_Left; // FUNCTION: SHH 0x1099e550 // FUNCTION: SHH 0x1099e5a0 // FUNCTION: SHH 0x1099e5e0 // FUNCTION: SHH 0x1099e6c0 // FUNCTION: SHH 0x1099e6e0 // FUNCTION: SHH 0x1099e750 // FUNCTION: SHH 0x1099e780 // FUNCTION: SHH 0x1099e7b0 // FUNCTION: SHH 0x1099e7d0
SCRIPT_SEQUENCE(seq_AxeHead_R1_Hit_High_Left, char_script_AxeHead, "AxeHead_R1_Hit_High_Left", sq_idx_AxeHead_R1_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R1_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R1_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R1_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Left, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Target_IsSqCat(50, -1)) c.Immunity(1, 1.0f, 1.0f, "R1_Hit_In_R1_Reaction", false, 536870912); c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Left, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R1_Hit_High_Left, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R1_Hit_High_Left) short sq_idx_AxeHead_R1_Hit_High_Right; // FUNCTION: SHH 0x1099e800 // FUNCTION: SHH 0x1099e850 // FUNCTION: SHH 0x1099e890 // FUNCTION: SHH 0x1099e970 // FUNCTION: SHH 0x1099e990 // FUNCTION: SHH 0x1099ea00 // FUNCTION: SHH 0x1099ea30 // FUNCTION: SHH 0x1099ea60 // FUNCTION: SHH 0x1099ea80
SCRIPT_SEQUENCE(seq_AxeHead_R1_Hit_High_Right, char_script_AxeHead, "AxeHead_R1_Hit_High_Right", sq_idx_AxeHead_R1_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R1_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R1_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R1_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Right, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Target_IsSqCat(50, -1)) c.Immunity(1, 1.0f, 1.0f, "R1_Hit_In_R1_Reaction", false, 536870912); c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Right, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R1_Hit_High_Right, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R1_Hit_High_Right) short sq_idx_AxeHead_R1_Hit_High_Up; // FUNCTION: SHH 0x1099eab0 // FUNCTION: SHH 0x1099eb00 // FUNCTION: SHH 0x1099eb40 // FUNCTION: SHH 0x1099ec20 // FUNCTION: SHH 0x1099ec40 // FUNCTION: SHH 0x1099ecb0 // FUNCTION: SHH 0x1099ece0 // FUNCTION: SHH 0x1099ed10 // FUNCTION: SHH 0x1099ed30
SCRIPT_SEQUENCE(seq_AxeHead_R1_Hit_High_Up, char_script_AxeHead, "AxeHead_R1_Hit_High_Up", sq_idx_AxeHead_R1_Hit_High_Up) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R1_Hit_High_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R1_HighFU"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R1_Hit_High_Up) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Up, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Target_IsSqCat(50, -1)) c.Immunity(1, 1.0f, 1.0f, "R1_Hit_In_R1_Reaction", false, 536870912); c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Up, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R1_Hit_High_Up, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R1_Hit_High_Up) short sq_idx_AxeHead_R1_Hit_High_Down; // FUNCTION: SHH 0x1099ed60 // FUNCTION: SHH 0x1099edb0 // FUNCTION: SHH 0x1099edf0 // FUNCTION: SHH 0x1099eed0 // FUNCTION: SHH 0x1099eef0 // FUNCTION: SHH 0x1099ef60 // FUNCTION: SHH 0x1099ef90 // FUNCTION: SHH 0x1099efc0 // FUNCTION: SHH 0x1099efe0
SCRIPT_SEQUENCE(seq_AxeHead_R1_Hit_High_Down, char_script_AxeHead, "AxeHead_R1_Hit_High_Down", sq_idx_AxeHead_R1_Hit_High_Down) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R1_Hit_High_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R1_HighFD"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R1_Hit_High_Down) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Down, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Target_IsSqCat(50, -1)) c.Immunity(1, 1.0f, 1.0f, "R1_Hit_In_R1_Reaction", false, 536870912); c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Down, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R1_Hit_High_Down, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R1_Hit_High_Down) // FUNCTION: SHH 0x1099f010 // FUNCTION: SHH 0x1099f060 // FUNCTION: SHH 0x1099f0a0 // FUNCTION: SHH 0x1099f180 // FUNCTION: SHH 0x1099f1a0 // FUNCTION: SHH 0x1099f210 // FUNCTION: SHH 0x1099f240 // FUNCTION: SHH 0x1099f270 // FUNCTION: SHH 0x1099f290
short sq_idx_AxeHead_R1_Hit_From_Right;
SCRIPT_SEQUENCE(seq_AxeHead_R1_Hit_From_Right, char_script_AxeHead, "AxeHead_R1_Hit_From_Right", sq_idx_AxeHead_R1_Hit_From_Right) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R1_Hit_From_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R1_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R1_Hit_From_Right) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Right, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Target_IsSqCat(50, -1)) c.Immunity(1, 1.0f, 1.0f, "R1_Hit_In_R1_Reaction", false, 536870912); c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Right, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R1_Hit_From_Right, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R1_Hit_From_Right) short sq_idx_AxeHead_R1_Hit_From_Left; // FUNCTION: SHH 0x1099f2c0 // FUNCTION: SHH 0x1099f310 // FUNCTION: SHH 0x1099f350 // FUNCTION: SHH 0x1099f430 // FUNCTION: SHH 0x1099f450 // FUNCTION: SHH 0x1099f4c0 // FUNCTION: SHH 0x1099f4f0 // FUNCTION: SHH 0x1099f520 // FUNCTION: SHH 0x1099f540
SCRIPT_SEQUENCE(seq_AxeHead_R1_Hit_From_Left, char_script_AxeHead, "AxeHead_R1_Hit_From_Left", sq_idx_AxeHead_R1_Hit_From_Left) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R1_Hit_From_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R1_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R1_Hit_From_Left) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Left, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Target_IsSqCat(50, -1)) c.Immunity(1, 1.0f, 1.0f, "R1_Hit_In_R1_Reaction", false, 536870912); c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Left, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R1_Hit_From_Left, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R1_Hit_From_Left) // FUNCTION: SHH 0x1099f570 // FUNCTION: SHH 0x1099f5c0 // FUNCTION: SHH 0x1099f600 // FUNCTION: SHH 0x1099f6e0 // FUNCTION: SHH 0x1099f700 // FUNCTION: SHH 0x1099f770 // FUNCTION: SHH 0x1099f7a0 // FUNCTION: SHH 0x1099f7d0 // FUNCTION: SHH 0x1099f7f0
short sq_idx_AxeHead_R2_Hit_High_Back;
SCRIPT_SEQUENCE(seq_AxeHead_R2_Hit_High_Back, char_script_AxeHead, "AxeHead_R2_Hit_High_Back", sq_idx_AxeHead_R2_Hit_High_Back) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_Hit_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R2_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_Hit_High_Back) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Back, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Back, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_Hit_High_Back, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_Hit_High_Back) short sq_idx_AxeHead_R2_Hit_High_Left; // FUNCTION: SHH 0x1099f820 // FUNCTION: SHH 0x1099f870 // FUNCTION: SHH 0x1099f8b0 // FUNCTION: SHH 0x1099f990 // FUNCTION: SHH 0x1099f9b0 // FUNCTION: SHH 0x1099f9f0 // FUNCTION: SHH 0x1099fa10 // FUNCTION: SHH 0x1099fa40 // FUNCTION: SHH 0x1099fa60
SCRIPT_SEQUENCE(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead, "AxeHead_R2_Hit_High_Left", sq_idx_AxeHead_R2_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R2_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead, TFrameRangeCondition condition(0, 13, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead, TFrameRangeCondition condition(14, 14, 0), c.Anim_SetSpeed(0.75f, 0);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead, TFrameRangeCondition condition(15, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_Hit_High_Left) short sq_idx_AxeHead_R2_Hit_High_Right; // FUNCTION: SHH 0x1099fa90 // FUNCTION: SHH 0x1099fae0 // FUNCTION: SHH 0x1099fb20 // FUNCTION: SHH 0x1099fca0 // FUNCTION: SHH 0x1099fcc0 // FUNCTION: SHH 0x1099fd00 // FUNCTION: SHH 0x1099fd20 // FUNCTION: SHH 0x1099fd50 // FUNCTION: SHH 0x1099fd70 // FUNCTION: SHH 0x1099fda0 // FUNCTION: SHH 0x1099fdc0
SCRIPT_SEQUENCE(seq_AxeHead_R2_Hit_High_Right, char_script_AxeHead, "AxeHead_R2_Hit_High_Right", sq_idx_AxeHead_R2_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R2_High_FR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Right, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Right, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_Hit_High_Right, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_Hit_High_Right) short sq_idx_AxeHead_R2_Hit_High_Up; // FUNCTION: SHH 0x1099fdf0 // FUNCTION: SHH 0x1099fe40 // FUNCTION: SHH 0x1099fe80 // FUNCTION: SHH 0x1099ff60 // FUNCTION: SHH 0x1099ff80 // FUNCTION: SHH 0x1099ffc0 // FUNCTION: SHH 0x1099ffe0 // FUNCTION: SHH 0x109a0010 // FUNCTION: SHH 0x109a0030
SCRIPT_SEQUENCE(seq_AxeHead_R2_Hit_High_Up, char_script_AxeHead, "AxeHead_R2_Hit_High_Up", sq_idx_AxeHead_R2_Hit_High_Up) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_Hit_High_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R2_HighFU"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_Hit_High_Up) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Up, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Up, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_Hit_High_Up, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_Hit_High_Up) short sq_idx_AxeHead_R2_Hit_High_Down; // FUNCTION: SHH 0x109a0060 // FUNCTION: SHH 0x109a00b0 // FUNCTION: SHH 0x109a00f0 // FUNCTION: SHH 0x109a01d0 // FUNCTION: SHH 0x109a01f0 // FUNCTION: SHH 0x109a0230 // FUNCTION: SHH 0x109a0250 // FUNCTION: SHH 0x109a0280 // FUNCTION: SHH 0x109a02a0
SCRIPT_SEQUENCE(seq_AxeHead_R2_Hit_High_Down, char_script_AxeHead, "AxeHead_R2_Hit_High_Down", sq_idx_AxeHead_R2_Hit_High_Down) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_Hit_High_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R2_HighFD"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_Hit_High_Down) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Down, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Down, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_Hit_High_Down, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_Hit_High_Down) // FUNCTION: SHH 0x109a02d0 // FUNCTION: SHH 0x109a0320 // FUNCTION: SHH 0x109a0360 // FUNCTION: SHH 0x109a0440 // FUNCTION: SHH 0x109a0460 // FUNCTION: SHH 0x109a04a0 // FUNCTION: SHH 0x109a04c0 // FUNCTION: SHH 0x109a04f0 // FUNCTION: SHH 0x109a0510
short sq_idx_AxeHead_R2_Hit_From_Right;
SCRIPT_SEQUENCE(seq_AxeHead_R2_Hit_From_Right, char_script_AxeHead, "AxeHead_R2_Hit_From_Right", sq_idx_AxeHead_R2_Hit_From_Right) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_Hit_From_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R2_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_Hit_From_Right) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Right, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Right, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_Hit_From_Right, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_Hit_From_Right) short sq_idx_AxeHead_R2_Hit_From_Left; // FUNCTION: SHH 0x109a0540 // FUNCTION: SHH 0x109a0590 // FUNCTION: SHH 0x109a05d0 // FUNCTION: SHH 0x109a06b0 // FUNCTION: SHH 0x109a06d0 // FUNCTION: SHH 0x109a0710 // FUNCTION: SHH 0x109a0730 // FUNCTION: SHH 0x109a0760 // FUNCTION: SHH 0x109a0780
SCRIPT_SEQUENCE(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead, "AxeHead_R2_Hit_From_Left", sq_idx_AxeHead_R2_Hit_From_Left) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_Hit_From_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R2_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_Hit_From_Left) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead, TFrameRangeCondition condition(0, 24, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead, TFrameRangeCondition condition(24, 48, -1), c.Anim_SetSpeed(2.0f, 0);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead, TFrameRangeCondition condition(49, -1, -1), c.Anim_SetSpeed(3.0f, 0);) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_Hit_From_Left) // FUNCTION: SHH 0x109a07b0 // FUNCTION: SHH 0x109a0800 // FUNCTION: SHH 0x109a0840 // FUNCTION: SHH 0x109a09c0 // FUNCTION: SHH 0x109a09e0 // FUNCTION: SHH 0x109a0a20 // FUNCTION: SHH 0x109a0a40 // FUNCTION: SHH 0x109a0a70 // FUNCTION: SHH 0x109a0a90 // FUNCTION: SHH 0x109a0ac0 // FUNCTION: SHH 0x109a0af0

// Reaction to a level 3 upward hit. After 35 ticks, an AxeHead that has been reacting for a second or more
// answers the target's dodge attack with AxeHead_SliceLeft.
short sq_idx_AxeHead_R3_Hit_High_Up;
SCRIPT_SEQUENCE(seq_AxeHead_R3_Hit_High_Up, char_script_AxeHead, "AxeHead_R3_Hit_High_Up", sq_idx_AxeHead_R3_Hit_High_Up) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R3_Hit_High_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R3_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R3_Hit_High_Up) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up, char_script_AxeHead, TFrameRangeCondition condition(0, 61, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R3_Hit_High_Up, char_script_AxeHead) if (c.Sequence_GetTick(0) > 35 && c.InReactionForAmountOfTime(1.0f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_AxeHead_SliceLeft, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R3_Hit_High_Up) short sq_idx_AxeHead_R3_Hit_High_Right; // FUNCTION: SHH 0x109a0b20 // FUNCTION: SHH 0x109a0b70 // FUNCTION: SHH 0x109a0bb0 // FUNCTION: SHH 0x109a0c90 // FUNCTION: SHH 0x109a0cb0 // FUNCTION: SHH 0x109a0cf0 // FUNCTION: SHH 0x109a0d10 // FUNCTION: SHH 0x109a0d40 // FUNCTION: SHH 0x109a0d60
SCRIPT_SEQUENCE(seq_AxeHead_R3_Hit_High_Right, char_script_AxeHead, "AxeHead_R3_Hit_High_Right", sq_idx_AxeHead_R3_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R3_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R3_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R3_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Right, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Right, char_script_AxeHead, TFrameRangeCondition condition(0, 53, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R3_Hit_High_Right, char_script_AxeHead) if (c.Sequence_GetTick(0) > 35 && c.InReactionForAmountOfTime(1.0f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_AxeHead_SliceLeft, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R3_Hit_High_Right) short sq_idx_AxeHead_R3_Hit_High_Left; // FUNCTION: SHH 0x109a0de0 // FUNCTION: SHH 0x109a0e30 // FUNCTION: SHH 0x109a0e70 // FUNCTION: SHH 0x109a0f50 // FUNCTION: SHH 0x109a0f70 // FUNCTION: SHH 0x109a0fb0 // FUNCTION: SHH 0x109a0fd0 // FUNCTION: SHH 0x109a1000 // FUNCTION: SHH 0x109a1020
SCRIPT_SEQUENCE(seq_AxeHead_R3_Hit_High_Left, char_script_AxeHead, "AxeHead_R3_Hit_High_Left", sq_idx_AxeHead_R3_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R3_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R3_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R3_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Left, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Left, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R3_Hit_High_Left, char_script_AxeHead) if (c.Sequence_GetTick(0) > 35 && c.InReactionForAmountOfTime(1.0f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_AxeHead_SliceLeft, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R3_Hit_High_Left) short sq_idx_AxeHead_R3_Hit_High_Down; // FUNCTION: SHH 0x109a10a0 // FUNCTION: SHH 0x109a10f0 // FUNCTION: SHH 0x109a1130 // FUNCTION: SHH 0x109a1210 // FUNCTION: SHH 0x109a1230 // FUNCTION: SHH 0x109a1270 // FUNCTION: SHH 0x109a1290 // FUNCTION: SHH 0x109a12c0 // FUNCTION: SHH 0x109a12e0
SCRIPT_SEQUENCE(seq_AxeHead_R3_Hit_High_Down, char_script_AxeHead, "AxeHead_R3_Hit_High_Down", sq_idx_AxeHead_R3_Hit_High_Down) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R3_Hit_High_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R3_High_Down"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R3_Hit_High_Down) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Down, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Down, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R3_Hit_High_Down, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R3_Hit_High_Down) // FUNCTION: SHH 0x109a1360 // FUNCTION: SHH 0x109a13b0 // FUNCTION: SHH 0x109a13f0 // FUNCTION: SHH 0x109a14d0 // FUNCTION: SHH 0x109a14f0 // FUNCTION: SHH 0x109a1530 // FUNCTION: SHH 0x109a1550 // FUNCTION: SHH 0x109a1580 // FUNCTION: SHH 0x109a15a0
short sq_idx_AxeHead_R3_Hit_High_Up_ToStun;
SCRIPT_SEQUENCE(seq_AxeHead_R3_Hit_High_Up_ToStun, char_script_AxeHead, "AxeHead_R3_Hit_High_Up_ToStun", sq_idx_AxeHead_R3_Hit_High_Up_ToStun) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R3_Hit_High_Up_ToStun) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R3_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R3_Hit_High_Up_ToStun) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up_ToStun, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up_ToStun, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up_ToStun, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up_ToStun, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_Stunned, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up_ToStun, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R3_Hit_High_Up_ToStun, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R3_Hit_High_Up_ToStun) // FUNCTION: SHH 0x109a15d0 // FUNCTION: SHH 0x109a1620 // FUNCTION: SHH 0x109a1660 // FUNCTION: SHH 0x109a1740 // FUNCTION: SHH 0x109a1760 // FUNCTION: SHH 0x109a17a0 // FUNCTION: SHH 0x109a17c0 // FUNCTION: SHH 0x109a17f0 // FUNCTION: SHH 0x109a1810

// Knocked down by a level 4 high hit from the right. Raises dust when the body lands at frame 44, then lies on
// its back (AxeHead_OnBack).
short sq_idx_AxeHead_R4_Hit_High_Right;
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead, "AxeHead_R4_Hit_High_Right", sq_idx_AxeHead_R4_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R4_High_FR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnBack, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead, TFrameRangeCondition condition(0, 43, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead, TFrameRangeCondition condition(44, 44, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead, TFrameRangeCondition condition(45, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_High_Right) short sq_idx_AxeHead_R4_Hit_High_Left; // FUNCTION: SHH 0x109a1840 // FUNCTION: SHH 0x109a1890 // FUNCTION: SHH 0x109a18d0 // FUNCTION: SHH 0x109a1a50 // FUNCTION: SHH 0x109a1a70 // FUNCTION: SHH 0x109a1a90 // FUNCTION: SHH 0x109a1ab0 // FUNCTION: SHH 0x109a1ae0 // FUNCTION: SHH 0x109a1b00 // FUNCTION: SHH 0x109a1be0 // FUNCTION: SHH 0x109a1c00
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead, "AxeHead_R4_Hit_High_Left", sq_idx_AxeHead_R4_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R4_High_FL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnBack, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead, TFrameRangeCondition condition(0, 39, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead, TFrameRangeCondition condition(40, 40, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead, TFrameRangeCondition condition(41, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_High_Left) // FUNCTION: SHH 0x109a1c30 // FUNCTION: SHH 0x109a1c80 // FUNCTION: SHH 0x109a1cc0 // FUNCTION: SHH 0x109a1e40 // FUNCTION: SHH 0x109a1e60 // FUNCTION: SHH 0x109a1e80 // FUNCTION: SHH 0x109a1ea0 // FUNCTION: SHH 0x109a1ed0 // FUNCTION: SHH 0x109a1ef0 // FUNCTION: SHH 0x109a1fd0 // FUNCTION: SHH 0x109a1ff0
short sq_idx_AxeHead_R4_Hit_High_Down;
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead, "AxeHead_R4_Hit_High_Down", sq_idx_AxeHead_R4_Hit_High_Down) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_High_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R4_HighFD"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_High_Down) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnFront, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead, TFrameRangeCondition condition(0, 25, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead, TFrameRangeCondition condition(26, 26, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead, TFrameRangeCondition condition(27, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_High_Down) // FUNCTION: SHH 0x109a2020 // FUNCTION: SHH 0x109a2070 // FUNCTION: SHH 0x109a20b0 // FUNCTION: SHH 0x109a2230 // FUNCTION: SHH 0x109a2250 // FUNCTION: SHH 0x109a2270 // FUNCTION: SHH 0x109a2290 // FUNCTION: SHH 0x109a22c0 // FUNCTION: SHH 0x109a22e0 // FUNCTION: SHH 0x109a23c0 // FUNCTION: SHH 0x109a23e0
short sq_idx_AxeHead_R4_Hit_Low_Front;
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead, "AxeHead_R4_Hit_Low_Front", sq_idx_AxeHead_R4_Hit_Low_Front) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_Low_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R4_LowF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_Low_Front) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnFront, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead, TFrameRangeCondition condition(0, 21, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead, TFrameRangeCondition condition(22, 22, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead, TFrameRangeCondition condition(23, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_Low_Front) short sq_idx_AxeHead_R4_Hit_Low_Back; // FUNCTION: SHH 0x109a2410 // FUNCTION: SHH 0x109a2460 // FUNCTION: SHH 0x109a24a0 // FUNCTION: SHH 0x109a2620 // FUNCTION: SHH 0x109a2640 // FUNCTION: SHH 0x109a2660 // FUNCTION: SHH 0x109a2680 // FUNCTION: SHH 0x109a26b0 // FUNCTION: SHH 0x109a26d0 // FUNCTION: SHH 0x109a27b0 // FUNCTION: SHH 0x109a27d0
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead, "AxeHead_R4_Hit_Low_Back", sq_idx_AxeHead_R4_Hit_Low_Back) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_Low_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R4_LowB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_Low_Back) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnBack, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead, TFrameRangeCondition condition(0, 27, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead, TFrameRangeCondition condition(28, 28, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead, TFrameRangeCondition condition(29, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_Low_Back) short sq_idx_AxeHead_R4_Hit_LowL; // FUNCTION: SHH 0x109a2800 // FUNCTION: SHH 0x109a2850 // FUNCTION: SHH 0x109a2890 // FUNCTION: SHH 0x109a2a10 // FUNCTION: SHH 0x109a2a30 // FUNCTION: SHH 0x109a2a50 // FUNCTION: SHH 0x109a2a70 // FUNCTION: SHH 0x109a2aa0 // FUNCTION: SHH 0x109a2ac0 // FUNCTION: SHH 0x109a2ba0 // FUNCTION: SHH 0x109a2bc0
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead, "AxeHead_R4_Hit_LowL", sq_idx_AxeHead_R4_Hit_LowL) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_LowL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R4_LowL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_LowL) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnFront, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead, TFrameRangeCondition condition(0, 24, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead, TFrameRangeCondition condition(25, 25, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead, TFrameRangeCondition condition(26, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_LowL) short sq_idx_AxeHead_R4_Hit_LowR; // FUNCTION: SHH 0x109a2bf0 // FUNCTION: SHH 0x109a2c40 // FUNCTION: SHH 0x109a2c80 // FUNCTION: SHH 0x109a2e00 // FUNCTION: SHH 0x109a2e20 // FUNCTION: SHH 0x109a2e40 // FUNCTION: SHH 0x109a2e60 // FUNCTION: SHH 0x109a2e90 // FUNCTION: SHH 0x109a2eb0 // FUNCTION: SHH 0x109a2f90 // FUNCTION: SHH 0x109a2fb0
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead, "AxeHead_R4_Hit_LowR", sq_idx_AxeHead_R4_Hit_LowR) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_LowR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R4_LowR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_LowR) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnFront, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead, TFrameRangeCondition condition(0, 21, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead, TFrameRangeCondition condition(22, 22, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead, TFrameRangeCondition condition(23, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_LowR) // FUNCTION: SHH 0x109a2fe0 // FUNCTION: SHH 0x109a3030 // FUNCTION: SHH 0x109a3070 // FUNCTION: SHH 0x109a31f0 // FUNCTION: SHH 0x109a3210 // FUNCTION: SHH 0x109a3230 // FUNCTION: SHH 0x109a3250 // FUNCTION: SHH 0x109a3280 // FUNCTION: SHH 0x109a32a0 // FUNCTION: SHH 0x109a3380 // FUNCTION: SHH 0x109a33a0

// Knocked onto its back by a level 4 high hit from the front, with dust when the body lands. Goes on to
// AxeHead_OnBack, or to AxeHead_OnBack_Death if it has no health left. The normal death animation is held off
// meanwhile.
short sq_idx_AxeHead_R4_Hit_High_Front;
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, "AxeHead_R4_Hit_High_Front", sq_idx_AxeHead_R4_Hit_High_Front) // FUNCTION: SHH 0x109a33d0
SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_High_Front) // FUNCTION: SHH 0x109a3420
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_R4_HighF";
	m_speed = 1.0f;
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_High_Front) // FUNCTION: SHH 0x109a3460
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a3680
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109a36a0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a36c0

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_AxeHead_OnBack_Death, 0, 10, false); } else { c.Blend(sq_idx_AxeHead_OnBack, 0, 10, false); }) // FUNCTION: SHH 0x109a36f0





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TFrameRangeCondition condition(0, 43, -1), ) // FUNCTION: SHH 0x109a3750
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TFrameRangeCondition condition(44, 44, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x109a3770

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TFrameRangeCondition condition(45, 62, -1), ) // FUNCTION: SHH 0x109a3850
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TFrameRangeCondition condition(63, 63, 0), if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_AxeHead_OnBack_Death, 0, 10, false); }) // FUNCTION: SHH 0x109a3870


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TFrameRangeCondition condition(64, -1, -1), ) // FUNCTION: SHH 0x109a38b0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead) // FUNCTION: SHH 0x109a38d0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_High_Front)

// Knocked onto its face by a level 4 high hit from behind, with dust when the body lands. Goes on to
// AxeHead_OnFront, or to AxeHead_OnFront_Death if it has no health left.
short sq_idx_AxeHead_R4_Hit_High_Back;
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, "AxeHead_R4_Hit_High_Back", sq_idx_AxeHead_R4_Hit_High_Back) // FUNCTION: SHH 0x109a3900
SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_High_Back) // FUNCTION: SHH 0x109a3950
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_falling);

	m_animName = "AHD_R4_HighB";
	m_speed = 1.0f;
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_High_Back) // FUNCTION: SHH 0x109a39a0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a3bc0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109a3be0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a3c00

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_AxeHead_OnFront_Death, 0, 10, false); } else { c.Blend(sq_idx_AxeHead_OnFront, 0, 10, false); }) // FUNCTION: SHH 0x109a3c30





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x109a3c90
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TFrameRangeCondition condition(40, 40, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x109a3cb0

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TFrameRangeCondition condition(41, 54, -1), ) // FUNCTION: SHH 0x109a3d90
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TFrameRangeCondition condition(55, 55, 0), if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_AxeHead_OnFront_Death, 0, 10, false); }) // FUNCTION: SHH 0x109a3db0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TFrameRangeCondition condition(56, -1, -1), ) // FUNCTION: SHH 0x109a3df0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead) // FUNCTION: SHH 0x109a3e10

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_High_Back)


// Thrown onto its back by a level 4 upward hit, with dust when the body lands. Goes on to AxeHead_OnBack, or to
// AxeHead_OnBack_Death if it has no health left.
short sq_idx_AxeHead_R4_Hit_High_Up;
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, "AxeHead_R4_Hit_High_Up", sq_idx_AxeHead_R4_Hit_High_Up) // FUNCTION: SHH 0x109a3e40
SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_High_Up) // FUNCTION: SHH 0x109a3e90
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_falling);

	m_animName = "AHD_R4_HighFU";
	m_speed = 1.0f;
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_High_Up) // FUNCTION: SHH 0x109a3ee0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a4100
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109a4120
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a4140

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_AxeHead_OnBack_Death, 0, 10, false); } else { c.Blend(sq_idx_AxeHead_OnBack, 0, 10, false); }) // FUNCTION: SHH 0x109a4170





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TFrameRangeCondition condition(0, 40, -1), ) // FUNCTION: SHH 0x109a41d0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TFrameRangeCondition condition(41, 41, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x109a41f0

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TFrameRangeCondition condition(42, 54, -1), ) // FUNCTION: SHH 0x109a42d0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TFrameRangeCondition condition(55, 55, 0), if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_AxeHead_OnBack_Death, 0, 10, false); }) // FUNCTION: SHH 0x109a42f0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TFrameRangeCondition condition(56, -1, -1), ) // FUNCTION: SHH 0x109a4330
SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead) // FUNCTION: SHH 0x109a4350

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_High_Up)



// Goes down on its knees after a hit to the legs, and counts as vulnerable meanwhile. Returns to normal
// behaviour when the clip ends.
short sq_idx_AxeHead_R2_OnKnees;
SCRIPT_SEQUENCE(seq_AxeHead_R2_OnKnees, char_script_AxeHead, "AxeHead_R2_OnKnees", sq_idx_AxeHead_R2_OnKnees) // FUNCTION: SHH 0x109a4380
SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_OnKnees) // FUNCTION: SHH 0x109a43d0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_vulnerable);
	m_animName = "AHD_R3_Legs";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_OnKnees) // FUNCTION: SHH 0x109a4420
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_OnKnees, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a4500
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_OnKnees, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a4520

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_OnKnees, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a4560

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_OnKnees, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109a4580
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_OnKnees, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a45b0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_OnKnees, char_script_AxeHead) // FUNCTION: SHH 0x109a45d0
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_OnKnees)

// Stagger from a level 2 hit to the left leg, then back to normal behaviour. The clip it plays is the one named
// for the right leg.
short sq_idx_AxeHead_R2_LegL;
SCRIPT_SEQUENCE(seq_AxeHead_R2_LegL, char_script_AxeHead, "AxeHead_R2_LegL", sq_idx_AxeHead_R2_LegL) // FUNCTION: SHH 0x109a4600
SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_LegL) // FUNCTION: SHH 0x109a4650
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "AHD_R2_LegR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_LegL) // FUNCTION: SHH 0x109a46a0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegL, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a4780
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegL, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a47a0

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegL, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a47e0

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegL, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109a4800
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegL, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a4830
SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_LegL, char_script_AxeHead) // FUNCTION: SHH 0x109a4850
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_LegL)

// Stagger from a level 2 hit to the right leg, then back to normal behaviour. The clip it plays is the one
// named for the left leg.
short sq_idx_AxeHead_R2_LegR;
SCRIPT_SEQUENCE(seq_AxeHead_R2_LegR, char_script_AxeHead, "AxeHead_R2_LegR", sq_idx_AxeHead_R2_LegR) // FUNCTION: SHH 0x109a4880
SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_LegR) // FUNCTION: SHH 0x109a48d0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "AHD_R2_LegL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_LegR) // FUNCTION: SHH 0x109a4920
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegR, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a4a00
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a4a20

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a4a60

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109a4a80
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegR, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a4ab0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_LegR, char_script_AxeHead) // FUNCTION: SHH 0x109a4ad0
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_LegR)


// Dazed loop once the stun points are used up. After 150 ticks it gets 27.5 stun points back, and either
// strikes with AxeHead_SliceUp, if the AI can, or recovers through AxeHead_StunnedToIdle.
short sq_idx_AxeHead_Stunned;
SCRIPT_SEQUENCE(seq_AxeHead_Stunned, char_script_AxeHead, "AxeHead_Stunned", sq_idx_AxeHead_Stunned) // FUNCTION: SHH 0x109a4b00

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Stunned) // FUNCTION: SHH 0x109a4b50
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_Stunned_Idle";
	m_speed = 0.75f;


SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Stunned) // FUNCTION: SHH 0x109a4bb0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Stunned, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a4c50
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Stunned, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.iTimeSpentInSeq = 0;) // FUNCTION: SHH 0x109a4c70
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Stunned, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a4ca0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Stunned, char_script_AxeHead) // FUNCTION: SHH 0x109a4cc0
	c.iTimeSpentInSeq = c.iTimeSpentInSeq + 1;
	if (c.iTimeSpentInSeq == 150)
	{
		c.Stun_Change(27.5f);
	}
	if (c.iTimeSpentInSeq >= 150)
	{
		c.AI_Blend(true, sq_idx_AxeHead_SliceUp, 0, 10, false, 24);
	}
	if (c.iTimeSpentInSeq > 150)
	{
		c.Blend(sq_idx_AxeHead_StunnedToIdle, 0, 10, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Stunned)
// Shakes off the stun, then returns to normal behaviour.
short sq_idx_AxeHead_StunnedToIdle;
SCRIPT_SEQUENCE(seq_AxeHead_StunnedToIdle, char_script_AxeHead, "AxeHead_StunnedToIdle", sq_idx_AxeHead_StunnedToIdle) // FUNCTION: SHH 0x109a4d70

SCRIPT_SEQUENCE_INIT(seq_AxeHead_StunnedToIdle) // FUNCTION: SHH 0x109a4dc0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_StunnedToIdle";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_StunnedToIdle) // FUNCTION: SHH 0x109a4df0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_StunnedToIdle, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a4e90
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_StunnedToIdle, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a4eb0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_StunnedToIdle, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109a4ed0

SCRIPT_SEQUENCE_TICK(seq_AxeHead_StunnedToIdle, char_script_AxeHead) // FUNCTION: SHH 0x109a4f00

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_StunnedToIdle)


// Test of a fall: plays the level 4 frontal knockdown clip and, at frame 14, turns off the collision with other
// characters and the combat bounds. Nothing in the sequence itself leads on.
short sq_idx_AxeHead_Ragdoll_Test;
SCRIPT_SEQUENCE(seq_AxeHead_Ragdoll_Test, char_script_AxeHead, "AxeHead_Ragdoll_Test", sq_idx_AxeHead_Ragdoll_Test) // FUNCTION: SHH 0x109a4f30

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Ragdoll_Test) // FUNCTION: SHH 0x109a4f80
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_R4_HighF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Ragdoll_Test) // FUNCTION: SHH 0x109a4fc0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Ragdoll_Test, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a50e0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Ragdoll_Test, char_script_AxeHead, TFrameRangeCondition condition(0, 13, -1), ) // FUNCTION: SHH 0x109a5100
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Ragdoll_Test, char_script_AxeHead, TFrameRangeCondition condition(14, 14, 0), c.Phys_EnableDeathCollision(true);) // FUNCTION: SHH 0x109a5120


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Ragdoll_Test, char_script_AxeHead, TFrameRangeCondition condition(15, -1, -1), ) // FUNCTION: SHH 0x109a5140
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Ragdoll_Test, char_script_AxeHead) // FUNCTION: SHH 0x109a5160

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Ragdoll_Test)


// Lies on its back, looped. Gets up through AxeHead_OnBack_Recovery after 30 ticks on the ground, or goes to
// AxeHead_OnBack_Death if it has no health left.
short sq_idx_AxeHead_OnBack;
SCRIPT_SEQUENCE(seq_AxeHead_OnBack, char_script_AxeHead, "AxeHead_OnBack", sq_idx_AxeHead_OnBack) // FUNCTION: SHH 0x109a5190

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnBack) // FUNCTION: SHH 0x109a51e0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "AHD_OnBack";
	m_speed = 1.75f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnBack) // FUNCTION: SHH 0x109a5230
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a5310




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x109a5330




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x109a5350
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_AxeHead_OnBack_Death, 0, 10, false); }) // FUNCTION: SHH 0x109a5370




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a53b0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnBack, char_script_AxeHead) // FUNCTION: SHH 0x109a53d0
	c.iOnGroundTimer = c.iOnGroundTimer + 1;
	if (c.iOnGroundTimer >= 30)
	{
		c.Blend(sq_idx_AxeHead_OnBack_Recovery, 0, 10, false);
		c.iOnGroundTimer = 0;
	}
	if (c.Health_GetPoints() <= 0.0f)
	{
		c.Blend(sq_idx_AxeHead_OnBack_Death, 0, 10, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnBack)

// Plays the clip of lying on the back at normal speed. Despite the name it is not marked as looped, and nothing
// in the sequence itself leads on.
short sq_idx_AxeHead_OnBack_Looped;
SCRIPT_SEQUENCE(seq_AxeHead_OnBack_Looped, char_script_AxeHead, "AxeHead_OnBack_Looped", sq_idx_AxeHead_OnBack_Looped) // FUNCTION: SHH 0x109a5470

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnBack_Looped) // FUNCTION: SHH 0x109a54c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "AHD_OnBack";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnBack_Looped) // FUNCTION: SHH 0x109a54f0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Looped, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a5570
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Looped, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a5590
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnBack_Looped, char_script_AxeHead) // FUNCTION: SHH 0x109a55b0
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnBack_Looped)

// Gets up slowly from its back, then returns to normal behaviour. From frame 65 on it no longer counts as
// knocked down.
short sq_idx_AxeHead_OnBack_Recovery;
SCRIPT_SEQUENCE(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, "AxeHead_OnBack_Recovery", sq_idx_AxeHead_OnBack_Recovery) // FUNCTION: SHH 0x109a55e0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnBack_Recovery) // FUNCTION: SHH 0x109a5630
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "AHD_OnBack_Recovery_Slow";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnBack_Recovery) // FUNCTION: SHH 0x109a5670
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a5930
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a5950





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a5990





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109a59b0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x109a59e0

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TLengthModCondition condition(6), ) // FUNCTION: SHH 0x109a5a00
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TFrameRangeCondition condition(9, 23, -1), ) // FUNCTION: SHH 0x109a5a20
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TFrameRangeCondition condition(24, 24, 0), ) // FUNCTION: SHH 0x109a5a40

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TLengthModCondition condition(-1), ) // FUNCTION: SHH 0x109a5a60
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TFrameRangeCondition condition(25, 64, -1), ) // FUNCTION: SHH 0x109a5a80
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TFrameRangeCondition condition(65, 65, 0), c.CurSequence_SetCategory(14, false, -1);) // FUNCTION: SHH 0x109a5aa0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TFrameRangeCondition condition(66, -1, -1), ) // FUNCTION: SHH 0x109a5ad0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnBack_Recovery, char_script_AxeHead) // FUNCTION: SHH 0x109a5af0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnBack_Recovery)

// Gets up quickly from its back; from frame 25 on it no longer counts as knocked down. At the end it asks for
// AxeHead_Stunned if the stun points are below 0, but picks a new state in any case.
short sq_idx_AxeHead_OnBack_RecoverFast;
SCRIPT_SEQUENCE(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead, "AxeHead_OnBack_RecoverFast", sq_idx_AxeHead_OnBack_RecoverFast) // FUNCTION: SHH 0x109a5b20

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnBack_RecoverFast) // FUNCTION: SHH 0x109a5b70
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "AHD_OnBack_Recovery_Fast";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnBack_RecoverFast) // FUNCTION: SHH 0x109a5bb0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a5d30
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a5d50





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a5d90





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Stun_GetCurrent() < 0.0f) { c.Blend(sq_idx_AxeHead_Stunned, 0, 10, false); } c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109a5db0




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead, TFrameRangeCondition condition(0, 24, -1), ) // FUNCTION: SHH 0x109a5e00
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead, TFrameRangeCondition condition(25, 25, 0), c.CurSequence_SetCategory(14, false, -1);) // FUNCTION: SHH 0x109a5e20


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead, TFrameRangeCondition condition(26, -1, -1), ) // FUNCTION: SHH 0x109a5e50
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead) // FUNCTION: SHH 0x109a5e70

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnBack_RecoverFast)

// Lies on its face, looped. Goes to AxeHead_OnFront_Death if it has no health left. Otherwise it gets up
// through AxeHead_OnFront_Recovery at the end of a loop, once it has been down for 30 ticks.
short sq_idx_AxeHead_OnFront;
SCRIPT_SEQUENCE(seq_AxeHead_OnFront, char_script_AxeHead, "AxeHead_OnFront", sq_idx_AxeHead_OnFront) // FUNCTION: SHH 0x109a5ea0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnFront) // FUNCTION: SHH 0x109a5ef0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "AHD_OnFront";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnFront) // FUNCTION: SHH 0x109a5f50
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a6030

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x109a6050

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x109a6070
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_AxeHead_OnFront_Death, 0, 10, false); } if (c.iOnGroundTimer >= 30) { c.Blend(sq_idx_AxeHead_OnFront_Recovery, 0, 10, false); c.iOnGroundTimer = 0; }) // FUNCTION: SHH 0x109a6090









	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a6100
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnFront, char_script_AxeHead) // FUNCTION: SHH 0x109a6120
	c.iOnGroundTimer = c.iOnGroundTimer + 1; if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_AxeHead_OnFront_Death, 0, 10, false); }



SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnFront)

// Plays the clip of lying face down at normal speed. Despite the name it is not marked as looped, and nothing
// in the sequence itself leads on.
short sq_idx_AxeHead_OnFront_Looped;
SCRIPT_SEQUENCE(seq_AxeHead_OnFront_Looped, char_script_AxeHead, "AxeHead_OnFront_Looped", sq_idx_AxeHead_OnFront_Looped) // FUNCTION: SHH 0x109a6190

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnFront_Looped) // FUNCTION: SHH 0x109a61e0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "AHD_OnFront";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnFront_Looped) // FUNCTION: SHH 0x109a6210
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Looped, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a6290
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Looped, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a62b0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnFront_Looped, char_script_AxeHead) // FUNCTION: SHH 0x109a62d0
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnFront_Looped)

// Reaction to a hit while it lies on its face, played at 1.75 times normal speed. It then gets up through
// AxeHead_OnFront_RecoverFast.
short sq_idx_AxeHead_R_OnFront;
SCRIPT_SEQUENCE(seq_AxeHead_R_OnFront, char_script_AxeHead, "AxeHead_R_OnFront", sq_idx_AxeHead_R_OnFront) // FUNCTION: SHH 0x109a6300

SCRIPT_SEQUENCE_INIT(seq_AxeHead_R_OnFront) // FUNCTION: SHH 0x109a6350
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_R_OnFront";
	m_speed = 1.75f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R_OnFront) // FUNCTION: SHH 0x109a63a0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnFront, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a6480
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnFront, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, true, 7, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a64a0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnFront, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a64e0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnFront, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnFront_RecoverFast, 0, 10, false);) // FUNCTION: SHH 0x109a6500


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnFront, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a6530
SCRIPT_SEQUENCE_TICK(seq_AxeHead_R_OnFront, char_script_AxeHead) // FUNCTION: SHH 0x109a6550

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R_OnFront)

// Gets up slowly from its face; from frame 65 on it no longer counts as knocked down. If it has no health left
// it goes to AxeHead_OnBack_Death, although it lies on its front.
short sq_idx_AxeHead_OnFront_Recovery;
SCRIPT_SEQUENCE(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, "AxeHead_OnFront_Recovery", sq_idx_AxeHead_OnFront_Recovery) // FUNCTION: SHH 0x109a6580

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnFront_Recovery) // FUNCTION: SHH 0x109a65d0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "AHD_OnFront_Recovery_Slow";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnFront_Recovery) // FUNCTION: SHH 0x109a6610
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a68d0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a68f0





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a6930





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109a6950


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x109a6980

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TLengthModCondition condition(6), ) // FUNCTION: SHH 0x109a69a0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TFrameRangeCondition condition(9, 23, -1), ) // FUNCTION: SHH 0x109a69c0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TFrameRangeCondition condition(24, 24, 0), ) // FUNCTION: SHH 0x109a69e0

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TLengthModCondition condition(-1), ) // FUNCTION: SHH 0x109a6a00
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TFrameRangeCondition condition(25, 64, -1), ) // FUNCTION: SHH 0x109a6a20
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TFrameRangeCondition condition(65, 65, 0), c.CurSequence_SetCategory(17, false, -1);) // FUNCTION: SHH 0x109a6a40


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TFrameRangeCondition condition(66, -1, -1), ) // FUNCTION: SHH 0x109a6a70
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnFront_Recovery, char_script_AxeHead) // FUNCTION: SHH 0x109a6a90
	if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_AxeHead_OnBack_Death, 0, 10, false); }


SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnFront_Recovery)

// Gets up quickly from its face, then returns to normal behaviour, or to AxeHead_Stunned if the stun points are
// below 0. Goes to AxeHead_OnBack_Death if it has no health left.
short sq_idx_AxeHead_OnFront_RecoverFast;
SCRIPT_SEQUENCE(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead, "AxeHead_OnFront_RecoverFast", sq_idx_AxeHead_OnFront_RecoverFast) // FUNCTION: SHH 0x109a6ae0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnFront_RecoverFast) // FUNCTION: SHH 0x109a6b30
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "AHD_OnFront_Recovery_Fast";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnFront_RecoverFast) // FUNCTION: SHH 0x109a6b70
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a6cf0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a6d10





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a6d50





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Stun_GetCurrent() < 0.0f) { c.Blend(sq_idx_AxeHead_Stunned, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x109a6d70





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead, TFrameRangeCondition condition(0, 24, -1), ) // FUNCTION: SHH 0x109a6dc0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead, TFrameRangeCondition condition(25, 25, 0), c.CurSequence_SetCategory(17, false, -1);) // FUNCTION: SHH 0x109a6de0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead, TFrameRangeCondition condition(26, -1, -1), ) // FUNCTION: SHH 0x109a6e10
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead) // FUNCTION: SHH 0x109a6e30
	if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_AxeHead_OnBack_Death, 0, 10, false); }


SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnFront_RecoverFast)



// Reaction to a hit while it lies on its back, with the growing collision bounds switched on. It then gets up
// through AxeHead_OnBack_RecoverFast.
short sq_idx_AxeHead_R_OnBack;
SCRIPT_SEQUENCE(seq_AxeHead_R_OnBack, char_script_AxeHead, "AxeHead_R_OnBack", sq_idx_AxeHead_R_OnBack) // FUNCTION: SHH 0x109a6e80

SCRIPT_SEQUENCE_INIT(seq_AxeHead_R_OnBack) // FUNCTION: SHH 0x109a6ed0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "AHD_R_OnBack";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R_OnBack) // FUNCTION: SHH 0x109a6f10
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnBack, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a6ff0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnBack, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 2.0f);

		c.Phys_EnableMomentumDistance(true, true, 7, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a7010
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnBack, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.GrowingBound_Enable(false, 0, 0.1f);

		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a7070
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnBack, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnBack_RecoverFast, 0, 10, false);) // FUNCTION: SHH 0x109a70b0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnBack, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a70e0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_R_OnBack, char_script_AxeHead) // FUNCTION: SHH 0x109a7100

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R_OnBack)


// Death of a standing AxeHead whose target is behind it: it falls on its face with the push of the last hit.
// The growing collision bounds are on meanwhile.
short sq_idx_AxeHead_Death_FallForward;
SCRIPT_SEQUENCE(seq_AxeHead_Death_FallForward, char_script_AxeHead, "AxeHead_Death_FallForward", sq_idx_AxeHead_Death_FallForward) // FUNCTION: SHH 0x109a7130

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Death_FallForward) // FUNCTION: SHH 0x109a7180
	m_defaultCategory.Set(_sqcat_inair);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_R4_HighB";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Death_FallForward) // FUNCTION: SHH 0x109a71d0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Death_FallForward, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a7290
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Death_FallForward, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 2.0f);
		c.Phys_EnableMomentumDistance(true, true, 7, 3.0f, 1.0f);

		c.SnapFriction();) // FUNCTION: SHH 0x109a72b0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Death_FallForward, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.GrowingBound_Enable(false, 0, 0.1f);

		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a7310
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Death_FallForward, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a7350
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Death_FallForward, char_script_AxeHead) // FUNCTION: SHH 0x109a7370

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Death_FallForward)

// Death of a standing AxeHead whose target is in front of it: it falls on its back with the push of the last
// hit. The growing collision bounds are on meanwhile.
short sq_idx_AxeHead_Death_FallBackward;
SCRIPT_SEQUENCE(seq_AxeHead_Death_FallBackward, char_script_AxeHead, "AxeHead_Death_FallBackward", sq_idx_AxeHead_Death_FallBackward) // FUNCTION: SHH 0x109a73a0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Death_FallBackward) // FUNCTION: SHH 0x109a73f0
	m_defaultCategory.Set(_sqcat_inair);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_R4_High_Up";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Death_FallBackward) // FUNCTION: SHH 0x109a7440
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Death_FallBackward, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a7500
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Death_FallBackward, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 2.0f);
		c.Phys_EnableMomentumDistance(true, true, 7, 3.0f, 1.0f);

		c.SnapFriction();) // FUNCTION: SHH 0x109a7520
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Death_FallBackward, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.GrowingBound_Enable(false, 0, 0.1f);

		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a7580
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Death_FallBackward, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a75c0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Death_FallBackward, char_script_AxeHead) // FUNCTION: SHH 0x109a75e0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Death_FallBackward)

// Death of an AxeHead that already lies on its face. The body stops sliding, and the growing collision bounds
// are on meanwhile.
short sq_idx_AxeHead_OnFront_Death;
SCRIPT_SEQUENCE(seq_AxeHead_OnFront_Death, char_script_AxeHead, "AxeHead_OnFront_Death", sq_idx_AxeHead_OnFront_Death) // FUNCTION: SHH 0x109a7610

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnFront_Death) // FUNCTION: SHH 0x109a7660
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_D_OnFront";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnFront_Death) // FUNCTION: SHH 0x109a76a0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Death, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a7760
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Death, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 2.0f);

		c.SnapFriction();) // FUNCTION: SHH 0x109a7780
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Death, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x109a77c0



	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Death, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a77f0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnFront_Death, char_script_AxeHead) // FUNCTION: SHH 0x109a7810

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnFront_Death)

// Death of an AxeHead that already lies on its back. The body stops sliding, and the growing collision bounds
// are on meanwhile.
short sq_idx_AxeHead_OnBack_Death;
SCRIPT_SEQUENCE(seq_AxeHead_OnBack_Death, char_script_AxeHead, "AxeHead_OnBack_Death", sq_idx_AxeHead_OnBack_Death) // FUNCTION: SHH 0x109a7840

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnBack_Death) // FUNCTION: SHH 0x109a7890
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_D_OnBack";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnBack_Death) // FUNCTION: SHH 0x109a78d0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Death, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a7990
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Death, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 2.0f);
		c.SnapFriction();) // FUNCTION: SHH 0x109a79b0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Death, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x109a79f0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Death, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a7a20
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnBack_Death, char_script_AxeHead) // FUNCTION: SHH 0x109a7a40

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnBack_Death)
