// SHV_Feral_SeqReaction.cpp
#include "SHV_FeralCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
















































































// Flinch from a hit to the head from the front. In the sequence names of this file, R1 to R3 are flinches that
// push the Feral away from the attacker and return to its state; most R3 ones can answer a dodge attack with a
// claw swipe instead. R4 are reactions that throw it to the ground. Head or Body is the part that was hit, and
// F, B, L or R the side of the hit.
short sq_idx_FRL_R1_HeadF;
SCRIPT_SEQUENCE(seq_FRL_R1_HeadF, char_script_Feral, "FRL_R1_HeadF", sq_idx_FRL_R1_HeadF) SCRIPT_SEQUENCE_INIT(seq_FRL_R1_HeadF) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R1_Head_Up"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R1_HeadF) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadF, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R1_HeadF, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R1_HeadF) short sq_idx_FRL_R1_HeadB; // FUNCTION: SHH 0x10980c70 // FUNCTION: SHH 0x10980cc0 // FUNCTION: SHH 0x10980d00 // FUNCTION: SHH 0x10980de0 // FUNCTION: SHH 0x10980e00 // FUNCTION: SHH 0x10980e40 // FUNCTION: SHH 0x10980e60 // FUNCTION: SHH 0x10980e90 // FUNCTION: SHH 0x10980eb0
SCRIPT_SEQUENCE(seq_FRL_R1_HeadB, char_script_Feral, "FRL_R1_HeadB", sq_idx_FRL_R1_HeadB) SCRIPT_SEQUENCE_INIT(seq_FRL_R1_HeadB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R1_Head_Down"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R1_HeadB) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadB, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadB, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R1_HeadB, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R1_HeadB) short sq_idx_FRL_R1_HeadL; // FUNCTION: SHH 0x10980ee0 // FUNCTION: SHH 0x10980f30 // FUNCTION: SHH 0x10980f70 // FUNCTION: SHH 0x10981050 // FUNCTION: SHH 0x10981070 // FUNCTION: SHH 0x109810b0 // FUNCTION: SHH 0x109810d0 // FUNCTION: SHH 0x10981100 // FUNCTION: SHH 0x10981120
SCRIPT_SEQUENCE(seq_FRL_R1_HeadL, char_script_Feral, "FRL_R1_HeadL", sq_idx_FRL_R1_HeadL) SCRIPT_SEQUENCE_INIT(seq_FRL_R1_HeadL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R1_Head_Right"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R1_HeadL) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadL, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R1_HeadL, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R1_HeadL) short sq_idx_FRL_R1_HeadR; // FUNCTION: SHH 0x10981150 // FUNCTION: SHH 0x109811a0 // FUNCTION: SHH 0x109811e0 // FUNCTION: SHH 0x109812c0 // FUNCTION: SHH 0x109812e0 // FUNCTION: SHH 0x10981320 // FUNCTION: SHH 0x10981340 // FUNCTION: SHH 0x10981370 // FUNCTION: SHH 0x10981390
SCRIPT_SEQUENCE(seq_FRL_R1_HeadR, char_script_Feral, "FRL_R1_HeadR", sq_idx_FRL_R1_HeadR) SCRIPT_SEQUENCE_INIT(seq_FRL_R1_HeadR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R1_Head_Left"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R1_HeadR) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadR, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R1_HeadR, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R1_HeadR) short sq_idx_FRL_R1_BodyF; // FUNCTION: SHH 0x109813c0 // FUNCTION: SHH 0x10981410 // FUNCTION: SHH 0x10981450 // FUNCTION: SHH 0x10981530 // FUNCTION: SHH 0x10981550 // FUNCTION: SHH 0x10981590 // FUNCTION: SHH 0x109815b0 // FUNCTION: SHH 0x109815e0 // FUNCTION: SHH 0x10981600
SCRIPT_SEQUENCE(seq_FRL_R1_BodyF, char_script_Feral, "FRL_R1_BodyF", sq_idx_FRL_R1_BodyF) SCRIPT_SEQUENCE_INIT(seq_FRL_R1_BodyF) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R1_Butt_Up"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R1_BodyF) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyF, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R1_BodyF, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R1_BodyF) short sq_idx_FRL_R1_BodyB; // FUNCTION: SHH 0x10981630 // FUNCTION: SHH 0x10981680 // FUNCTION: SHH 0x109816c0 // FUNCTION: SHH 0x109817a0 // FUNCTION: SHH 0x109817c0 // FUNCTION: SHH 0x10981800 // FUNCTION: SHH 0x10981820 // FUNCTION: SHH 0x10981850 // FUNCTION: SHH 0x10981870
SCRIPT_SEQUENCE(seq_FRL_R1_BodyB, char_script_Feral, "FRL_R1_BodyB", sq_idx_FRL_R1_BodyB) SCRIPT_SEQUENCE_INIT(seq_FRL_R1_BodyB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R1_Mid_Down"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R1_BodyB) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyB, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyB, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R1_BodyB, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R1_BodyB) short sq_idx_FRL_R1_BodyL; // FUNCTION: SHH 0x109818a0 // FUNCTION: SHH 0x109818f0 // FUNCTION: SHH 0x10981930 // FUNCTION: SHH 0x10981a10 // FUNCTION: SHH 0x10981a30 // FUNCTION: SHH 0x10981a70 // FUNCTION: SHH 0x10981a90 // FUNCTION: SHH 0x10981ac0 // FUNCTION: SHH 0x10981ae0
SCRIPT_SEQUENCE(seq_FRL_R1_BodyL, char_script_Feral, "FRL_R1_BodyL", sq_idx_FRL_R1_BodyL) SCRIPT_SEQUENCE_INIT(seq_FRL_R1_BodyL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R1_Mid_Right"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R1_BodyL) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyL, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R1_BodyL, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R1_BodyL) short sq_idx_FRL_R1_BodyR; // FUNCTION: SHH 0x10981b10 // FUNCTION: SHH 0x10981b60 // FUNCTION: SHH 0x10981ba0 // FUNCTION: SHH 0x10981c80 // FUNCTION: SHH 0x10981ca0 // FUNCTION: SHH 0x10981ce0 // FUNCTION: SHH 0x10981d00 // FUNCTION: SHH 0x10981d30 // FUNCTION: SHH 0x10981d50
SCRIPT_SEQUENCE(seq_FRL_R1_BodyR, char_script_Feral, "FRL_R1_BodyR", sq_idx_FRL_R1_BodyR) SCRIPT_SEQUENCE_INIT(seq_FRL_R1_BodyR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R1_Mid_Left"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R1_BodyR) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyR, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R1_BodyR, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R1_BodyR) // FUNCTION: SHH 0x10981d80 // FUNCTION: SHH 0x10981dd0 // FUNCTION: SHH 0x10981e10 // FUNCTION: SHH 0x10981ef0 // FUNCTION: SHH 0x10981f10 // FUNCTION: SHH 0x10981f50 // FUNCTION: SHH 0x10981f70 // FUNCTION: SHH 0x10981fa0 // FUNCTION: SHH 0x10981fc0
short sq_idx_FRL_R2_BodyB;
SCRIPT_SEQUENCE(seq_FRL_R2_BodyB, char_script_Feral, "FRL_R2_BodyB", sq_idx_FRL_R2_BodyB) SCRIPT_SEQUENCE_INIT(seq_FRL_R2_BodyB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R2_Mid_Down"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_BodyB) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyB, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyB, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R2_BodyB, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_BodyB) short sq_idx_FRL_R2_BodyL; // FUNCTION: SHH 0x10981ff0 // FUNCTION: SHH 0x10982040 // FUNCTION: SHH 0x10982080 // FUNCTION: SHH 0x10982160 // FUNCTION: SHH 0x10982180 // FUNCTION: SHH 0x109821c0 // FUNCTION: SHH 0x109821e0 // FUNCTION: SHH 0x10982210 // FUNCTION: SHH 0x10982230
SCRIPT_SEQUENCE(seq_FRL_R2_BodyL, char_script_Feral, "FRL_R2_BodyL", sq_idx_FRL_R2_BodyL) SCRIPT_SEQUENCE_INIT(seq_FRL_R2_BodyL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R2_Mid_Left"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_BodyL) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyL, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R2_BodyL, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_BodyL) short sq_idx_FRL_R2_BodyR; // FUNCTION: SHH 0x10982260 // FUNCTION: SHH 0x109822b0 // FUNCTION: SHH 0x109822f0 // FUNCTION: SHH 0x109823d0 // FUNCTION: SHH 0x109823f0 // FUNCTION: SHH 0x10982430 // FUNCTION: SHH 0x10982450 // FUNCTION: SHH 0x10982480 // FUNCTION: SHH 0x109824a0
SCRIPT_SEQUENCE(seq_FRL_R2_BodyR, char_script_Feral, "FRL_R2_BodyR", sq_idx_FRL_R2_BodyR) SCRIPT_SEQUENCE_INIT(seq_FRL_R2_BodyR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R2_Mid_Right"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_BodyR) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyR, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R2_BodyR, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_BodyR) short sq_idx_FRL_R2_BodyF; // FUNCTION: SHH 0x109824d0 // FUNCTION: SHH 0x10982520 // FUNCTION: SHH 0x10982560 // FUNCTION: SHH 0x10982640 // FUNCTION: SHH 0x10982660 // FUNCTION: SHH 0x109826a0 // FUNCTION: SHH 0x109826c0 // FUNCTION: SHH 0x109826f0 // FUNCTION: SHH 0x10982710
SCRIPT_SEQUENCE(seq_FRL_R2_BodyF, char_script_Feral, "FRL_R2_BodyF", sq_idx_FRL_R2_BodyF) SCRIPT_SEQUENCE_INIT(seq_FRL_R2_BodyF) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R2_Butt_Up"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_BodyF) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyF, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R2_BodyF, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_BodyF) short sq_idx_FRL_R2_HeadF; // FUNCTION: SHH 0x10982740 // FUNCTION: SHH 0x10982790 // FUNCTION: SHH 0x109827d0 // FUNCTION: SHH 0x109828b0 // FUNCTION: SHH 0x109828d0 // FUNCTION: SHH 0x10982910 // FUNCTION: SHH 0x10982930 // FUNCTION: SHH 0x10982960 // FUNCTION: SHH 0x10982980
SCRIPT_SEQUENCE(seq_FRL_R2_HeadF, char_script_Feral, "FRL_R2_HeadF", sq_idx_FRL_R2_HeadF) SCRIPT_SEQUENCE_INIT(seq_FRL_R2_HeadF) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R2_Head_Up"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_HeadF) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadF, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R2_HeadF, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_HeadF) short sq_idx_FRL_R2_HeadB; // FUNCTION: SHH 0x109829b0 // FUNCTION: SHH 0x10982a00 // FUNCTION: SHH 0x10982a40 // FUNCTION: SHH 0x10982b20 // FUNCTION: SHH 0x10982b40 // FUNCTION: SHH 0x10982b80 // FUNCTION: SHH 0x10982ba0 // FUNCTION: SHH 0x10982bd0 // FUNCTION: SHH 0x10982bf0
SCRIPT_SEQUENCE(seq_FRL_R2_HeadB, char_script_Feral, "FRL_R2_HeadB", sq_idx_FRL_R2_HeadB) SCRIPT_SEQUENCE_INIT(seq_FRL_R2_HeadB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R2_Head_Down"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_HeadB) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadB, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadB, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R2_HeadB, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_HeadB) short sq_idx_FRL_R2_HeadL; // FUNCTION: SHH 0x10982c20 // FUNCTION: SHH 0x10982c70 // FUNCTION: SHH 0x10982cb0 // FUNCTION: SHH 0x10982d90 // FUNCTION: SHH 0x10982db0 // FUNCTION: SHH 0x10982df0 // FUNCTION: SHH 0x10982e10 // FUNCTION: SHH 0x10982e40 // FUNCTION: SHH 0x10982e60
SCRIPT_SEQUENCE(seq_FRL_R2_HeadL, char_script_Feral, "FRL_R2_HeadL", sq_idx_FRL_R2_HeadL) SCRIPT_SEQUENCE_INIT(seq_FRL_R2_HeadL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R2_Head_Right"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_HeadL) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadL, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R2_HeadL, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_HeadL) short sq_idx_FRL_R2_HeadR; // FUNCTION: SHH 0x10982e90 // FUNCTION: SHH 0x10982ee0 // FUNCTION: SHH 0x10982f20 // FUNCTION: SHH 0x10983000 // FUNCTION: SHH 0x10983020 // FUNCTION: SHH 0x10983060 // FUNCTION: SHH 0x10983080 // FUNCTION: SHH 0x109830b0 // FUNCTION: SHH 0x109830d0
SCRIPT_SEQUENCE(seq_FRL_R2_HeadR, char_script_Feral, "FRL_R2_HeadR", sq_idx_FRL_R2_HeadR) SCRIPT_SEQUENCE_INIT(seq_FRL_R2_HeadR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R2_Head_Left"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_HeadR) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadR, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R2_HeadR, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_HeadR) // FUNCTION: SHH 0x10983100 // FUNCTION: SHH 0x10983150 // FUNCTION: SHH 0x10983190 // FUNCTION: SHH 0x10983270 // FUNCTION: SHH 0x10983290 // FUNCTION: SHH 0x109832d0 // FUNCTION: SHH 0x109832f0 // FUNCTION: SHH 0x10983320 // FUNCTION: SHH 0x10983340
short sq_idx_FRL_R3_HeadF;
SCRIPT_SEQUENCE(seq_FRL_R3_HeadF, char_script_Feral, "FRL_R3_HeadF", sq_idx_FRL_R3_HeadF) SCRIPT_SEQUENCE_INIT(seq_FRL_R3_HeadF) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R3_Head_Up"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_HeadF) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadF, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R3_HeadF, char_script_Feral) if (c.Sequence_GetTick(0) > 25 && c.InReactionForAmountOfTime(1.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_Feral_ClawSwipe, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_HeadF) short sq_idx_FRL_R3_HeadB; // FUNCTION: SHH 0x10983370 // FUNCTION: SHH 0x109833c0 // FUNCTION: SHH 0x10983400 // FUNCTION: SHH 0x109834e0 // FUNCTION: SHH 0x10983500 // FUNCTION: SHH 0x10983540 // FUNCTION: SHH 0x10983560 // FUNCTION: SHH 0x10983590 // FUNCTION: SHH 0x109835b0
SCRIPT_SEQUENCE(seq_FRL_R3_HeadB, char_script_Feral, "FRL_R3_HeadB", sq_idx_FRL_R3_HeadB) SCRIPT_SEQUENCE_INIT(seq_FRL_R3_HeadB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R3_Head_Down"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_HeadB) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadB, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadB, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R3_HeadB, char_script_Feral) if (c.Sequence_GetTick(0) > 25 && c.InReactionForAmountOfTime(1.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_Feral_ClawSwipe, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_HeadB) short sq_idx_FRL_R3_HeadL; // FUNCTION: SHH 0x10983630 // FUNCTION: SHH 0x10983680 // FUNCTION: SHH 0x109836c0 // FUNCTION: SHH 0x109837a0 // FUNCTION: SHH 0x109837c0 // FUNCTION: SHH 0x10983800 // FUNCTION: SHH 0x10983820 // FUNCTION: SHH 0x10983850 // FUNCTION: SHH 0x10983870
SCRIPT_SEQUENCE(seq_FRL_R3_HeadL, char_script_Feral, "FRL_R3_HeadL", sq_idx_FRL_R3_HeadL) SCRIPT_SEQUENCE_INIT(seq_FRL_R3_HeadL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R3_Head_Right"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_HeadL) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadL, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R3_HeadL, char_script_Feral) if (c.Sequence_GetTick(0) > 25 && c.InReactionForAmountOfTime(1.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_Feral_ClawSwipe, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_HeadL) short sq_idx_FRL_R3_HeadR; // FUNCTION: SHH 0x109838f0 // FUNCTION: SHH 0x10983940 // FUNCTION: SHH 0x10983980 // FUNCTION: SHH 0x10983a60 // FUNCTION: SHH 0x10983a80 // FUNCTION: SHH 0x10983ac0 // FUNCTION: SHH 0x10983ae0 // FUNCTION: SHH 0x10983b10 // FUNCTION: SHH 0x10983b30
SCRIPT_SEQUENCE(seq_FRL_R3_HeadR, char_script_Feral, "FRL_R3_HeadR", sq_idx_FRL_R3_HeadR) SCRIPT_SEQUENCE_INIT(seq_FRL_R3_HeadR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R3_Head_Left"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_HeadR) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadR, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R3_HeadR, char_script_Feral) if (c.Sequence_GetTick(0) > 25 && c.InReactionForAmountOfTime(1.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_Feral_ClawSwipe, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_HeadR) short sq_idx_FRL_R3_HitR_Stunned; // FUNCTION: SHH 0x10983bb0 // FUNCTION: SHH 0x10983c00 // FUNCTION: SHH 0x10983c40 // FUNCTION: SHH 0x10983d20 // FUNCTION: SHH 0x10983d40 // FUNCTION: SHH 0x10983d80 // FUNCTION: SHH 0x10983da0 // FUNCTION: SHH 0x10983dd0 // FUNCTION: SHH 0x10983df0
SCRIPT_SEQUENCE(seq_FRL_R3_HitR_Stunned, char_script_Feral, "FRL_R3_HitR_Stunned", sq_idx_FRL_R3_HitR_Stunned) SCRIPT_SEQUENCE_INIT(seq_FRL_R3_HitR_Stunned) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R3_Head_Left"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_HitR_Stunned) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HitR_Stunned, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HitR_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HitR_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HitR_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HitR_Stunned, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R3_HitR_Stunned, char_script_Feral) if (c.Sequence_GetTick(0) > 25 && c.InReactionForAmountOfTime(1.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_Feral_ClawSwipe, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_HitR_Stunned) short sq_idx_FRL_R3_BodyB; // FUNCTION: SHH 0x10983e70 // FUNCTION: SHH 0x10983ec0 // FUNCTION: SHH 0x10983f00 // FUNCTION: SHH 0x10983fe0 // FUNCTION: SHH 0x10984000 // FUNCTION: SHH 0x10984040 // FUNCTION: SHH 0x10984060 // FUNCTION: SHH 0x10984090 // FUNCTION: SHH 0x109840b0
SCRIPT_SEQUENCE(seq_FRL_R3_BodyB, char_script_Feral, "FRL_R3_BodyB", sq_idx_FRL_R3_BodyB) SCRIPT_SEQUENCE_INIT(seq_FRL_R3_BodyB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R3_Mid_Down"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_BodyB) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyB, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyB, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R3_BodyB, char_script_Feral) if (c.Sequence_GetTick(0) > 25 && c.InReactionForAmountOfTime(1.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_Feral_ClawSwipe, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_BodyB) short sq_idx_FRL_R3_BodyL; // FUNCTION: SHH 0x10984130 // FUNCTION: SHH 0x10984180 // FUNCTION: SHH 0x109841c0 // FUNCTION: SHH 0x109842a0 // FUNCTION: SHH 0x109842c0 // FUNCTION: SHH 0x10984300 // FUNCTION: SHH 0x10984320 // FUNCTION: SHH 0x10984350 // FUNCTION: SHH 0x10984370
SCRIPT_SEQUENCE(seq_FRL_R3_BodyL, char_script_Feral, "FRL_R3_BodyL", sq_idx_FRL_R3_BodyL) SCRIPT_SEQUENCE_INIT(seq_FRL_R3_BodyL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R3_Mid_Left"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_BodyL) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyL, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R3_BodyL, char_script_Feral) if (c.Sequence_GetTick(0) > 25 && c.InReactionForAmountOfTime(1.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_Feral_ClawSwipe, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_BodyL) short sq_idx_FRL_R3_BodyR; // FUNCTION: SHH 0x109843f0 // FUNCTION: SHH 0x10984440 // FUNCTION: SHH 0x10984480 // FUNCTION: SHH 0x10984560 // FUNCTION: SHH 0x10984580 // FUNCTION: SHH 0x109845c0 // FUNCTION: SHH 0x109845e0 // FUNCTION: SHH 0x10984610 // FUNCTION: SHH 0x10984630
SCRIPT_SEQUENCE(seq_FRL_R3_BodyR, char_script_Feral, "FRL_R3_BodyR", sq_idx_FRL_R3_BodyR) SCRIPT_SEQUENCE_INIT(seq_FRL_R3_BodyR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R3_Mid_Right"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_BodyR) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyR, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R3_BodyR, char_script_Feral) if (c.Sequence_GetTick(0) > 25 && c.InReactionForAmountOfTime(1.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_Feral_ClawSwipe, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_BodyR) // FUNCTION: SHH 0x109846b0 // FUNCTION: SHH 0x10984700 // FUNCTION: SHH 0x10984740 // FUNCTION: SHH 0x10984820 // FUNCTION: SHH 0x10984840 // FUNCTION: SHH 0x10984880 // FUNCTION: SHH 0x109848a0 // FUNCTION: SHH 0x109848d0 // FUNCTION: SHH 0x109848f0


// Strong flinch from a hit to the body from the front, with the clip that lifts the hindquarters.
short sq_idx_FRL_R3_BodyF;
SCRIPT_SEQUENCE(seq_FRL_R3_BodyF, char_script_Feral, "FRL_R3_BodyF", sq_idx_FRL_R3_BodyF) // FUNCTION: SHH 0x10984970

SCRIPT_SEQUENCE_INIT(seq_FRL_R3_BodyF) // FUNCTION: SHH 0x109849c0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R3_Butt_Up";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_BodyF) // FUNCTION: SHH 0x10984a00
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10984ae0



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) // FUNCTION: SHH 0x10984b00


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),


		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x10984b40


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10984b60


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyF, char_script_Feral, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10984b90
SCRIPT_SEQUENCE_TICK(seq_FRL_R3_BodyF, char_script_Feral) // FUNCTION: SHH 0x10984bb0

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_BodyF)

// Knockdown from a hit to the head from the front; lands on the right side with a puff of dust. A Feral without
// health at frame 5 goes on to the death on the ground instead of the usual death clip.
short sq_idx_FRL_R4_HeadF;
SCRIPT_SEQUENCE(seq_FRL_R4_HeadF, char_script_Feral, "FRL_R4_HeadF", sq_idx_FRL_R4_HeadF) // FUNCTION: SHH 0x10984be0

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_HeadF) // FUNCTION: SHH 0x10984c30
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "R4_Head_Up_v2";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_HeadF) // FUNCTION: SHH 0x10984c70
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10984e90



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10984eb0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10984ed0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10984ef0





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10984f50
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10984f70


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TFrameRangeCondition condition(6, 28, -1), ) // FUNCTION: SHH 0x10984fa0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TFrameRangeCondition condition(29, 29, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10984fc0

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TFrameRangeCondition condition(30, -1, -1), ) // FUNCTION: SHH 0x109850a0
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_HeadF, char_script_Feral) // FUNCTION: SHH 0x109850c0
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_HeadF)

// Knockdown from a hit to the head from behind; lands on the right side with a puff of dust and dies there if
// its health is gone.
short sq_idx_FRL_R4_HeadB;
SCRIPT_SEQUENCE(seq_FRL_R4_HeadB, char_script_Feral, "FRL_R4_HeadB", sq_idx_FRL_R4_HeadB) // FUNCTION: SHH 0x10985100

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_HeadB) // FUNCTION: SHH 0x10985150
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Body_FDown";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_HeadB) // FUNCTION: SHH 0x10985190
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109853b0



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109853d0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109853f0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10985410





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10985470
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10985490


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TFrameRangeCondition condition(6, 28, -1), ) // FUNCTION: SHH 0x109854c0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TFrameRangeCondition condition(29, 29, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x109854e0

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TFrameRangeCondition condition(30, -1, -1), ) // FUNCTION: SHH 0x109855c0
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_HeadB, char_script_Feral) // FUNCTION: SHH 0x109855e0

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_HeadB)

// Knockdown from a hit to the head from the left; lands on the right side with a puff of dust and dies there if
// its health is gone.
short sq_idx_FRL_R4_HeadL;
SCRIPT_SEQUENCE(seq_FRL_R4_HeadL, char_script_Feral, "FRL_R4_HeadL", sq_idx_FRL_R4_HeadL) // FUNCTION: SHH 0x10985610

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_HeadL) // FUNCTION: SHH 0x10985660
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Head_Right";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_HeadL) // FUNCTION: SHH 0x109856a0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109858c0



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109858e0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10985900
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10985920





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10985980
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x109859a0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TFrameRangeCondition condition(6, 28, -1), ) // FUNCTION: SHH 0x109859d0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TFrameRangeCondition condition(29, 29, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x109859f0

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TFrameRangeCondition condition(30, -1, -1), ) // FUNCTION: SHH 0x10985ad0
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_HeadL, char_script_Feral) // FUNCTION: SHH 0x10985af0

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_HeadL)

// Knockdown from a hit to the head from the right; lands on the left side with a puff of dust and dies there if
// its health is gone.
short sq_idx_FRL_R4_HeadR;
SCRIPT_SEQUENCE(seq_FRL_R4_HeadR, char_script_Feral, "FRL_R4_HeadR", sq_idx_FRL_R4_HeadR) // FUNCTION: SHH 0x10985b20

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_HeadR) // FUNCTION: SHH 0x10985b70
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Head_Left";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_HeadR) // FUNCTION: SHH 0x10985bb0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10985dd0



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10985df0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10985e10
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Leftside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_LeftSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10985e30





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10985e90
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10985eb0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TFrameRangeCondition condition(6, 28, -1), ) // FUNCTION: SHH 0x10985ee0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TFrameRangeCondition condition(29, 29, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10985f00

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TFrameRangeCondition condition(30, -1, -1), ) // FUNCTION: SHH 0x10985fe0
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_HeadR, char_script_Feral) // FUNCTION: SHH 0x10986000

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_HeadR)

// Knockdown from a hit to the body from the front; lands on the right side with a puff of dust and dies there
// if its health is gone.
short sq_idx_FRL_R4_BodyF;
SCRIPT_SEQUENCE(seq_FRL_R4_BodyF, char_script_Feral, "FRL_R4_BodyF", sq_idx_FRL_R4_BodyF) // FUNCTION: SHH 0x10986030

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_BodyF) // FUNCTION: SHH 0x10986080
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Butt_Up";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_BodyF) // FUNCTION: SHH 0x109860c0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109862e0



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10986300
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10986320
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10986340





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x109863a0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x109863c0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TFrameRangeCondition condition(6, 53, -1), ) // FUNCTION: SHH 0x109863f0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TFrameRangeCondition condition(54, 54, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10986410

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TFrameRangeCondition condition(55, -1, -1), ) // FUNCTION: SHH 0x109864f0
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_BodyF, char_script_Feral) // FUNCTION: SHH 0x10986510

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_BodyF)

// Knockdown from a hit to the body from behind; lands on the right side with a late puff of dust and dies there
// if its health is gone.
short sq_idx_FRL_R4_BodyB;
SCRIPT_SEQUENCE(seq_FRL_R4_BodyB, char_script_Feral, "FRL_R4_BodyB", sq_idx_FRL_R4_BodyB) // FUNCTION: SHH 0x10986540

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_BodyB) // FUNCTION: SHH 0x10986590
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Mid_Down";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_BodyB) // FUNCTION: SHH 0x109865d0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109867f0



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10986810
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10986830
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10986850





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x109868b0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x109868d0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TFrameRangeCondition condition(6, 81, -1), ) // FUNCTION: SHH 0x10986900
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TFrameRangeCondition condition(82, 82, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10986920

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TFrameRangeCondition condition(83, -1, -1), ) // FUNCTION: SHH 0x10986a00
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_BodyB, char_script_Feral) // FUNCTION: SHH 0x10986a20

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_BodyB)

// Knockdown from a hit to the body from the left; lands on the right side with a puff of dust and dies there if
// its health is gone.
short sq_idx_FRL_R4_BodyL;
SCRIPT_SEQUENCE(seq_FRL_R4_BodyL, char_script_Feral, "FRL_R4_BodyL", sq_idx_FRL_R4_BodyL) // FUNCTION: SHH 0x10986a50

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_BodyL) // FUNCTION: SHH 0x10986aa0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Mid_Left";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_BodyL) // FUNCTION: SHH 0x10986ae0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10986d00



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10986d20
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10986d40
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10986d60





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10986dc0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10986de0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TFrameRangeCondition condition(6, 41, -1), ) // FUNCTION: SHH 0x10986e10
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TFrameRangeCondition condition(42, 42, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10986e30

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TFrameRangeCondition condition(43, -1, -1), ) // FUNCTION: SHH 0x10986f10
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_BodyL, char_script_Feral) // FUNCTION: SHH 0x10986f30

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_BodyL)

// Knockdown from a hit to the body from the right; lands on the left side with a puff of dust and dies there if
// its health is gone.
short sq_idx_FRL_R4_BodyR;
SCRIPT_SEQUENCE(seq_FRL_R4_BodyR, char_script_Feral, "FRL_R4_BodyR", sq_idx_FRL_R4_BodyR) // FUNCTION: SHH 0x10986f60

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_BodyR) // FUNCTION: SHH 0x10986fb0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Mid_Right";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_BodyR) // FUNCTION: SHH 0x10986ff0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10987210



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10987230
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10987250
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Leftside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_LeftSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10987270





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x109872d0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x109872f0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TFrameRangeCondition condition(6, 41, -1), ) // FUNCTION: SHH 0x10987320
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TFrameRangeCondition condition(42, 42, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10987340

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TFrameRangeCondition condition(43, -1, -1), ) // FUNCTION: SHH 0x10987420
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_BodyR, char_script_Feral) // FUNCTION: SHH 0x10987440

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_BodyR)


// Reaction to a hit while lying on the left side. Goes straight on to getting up.
short sq_idx_FRL_R4_OnGround_Left;
SCRIPT_SEQUENCE(seq_FRL_R4_OnGround_Left, char_script_Feral, "FRL_R4_OnGround_Left", sq_idx_FRL_R4_OnGround_Left) // FUNCTION: SHH 0x10987470

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_OnGround_Left) // FUNCTION: SHH 0x109874c0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "FRL_R4_OnLeftSide";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_OnGround_Left) // FUNCTION: SHH 0x10987510
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Left, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109875f0

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10987610

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10987630
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_FRL_LeftSide_Recovery, 0, 10, false);) // FUNCTION: SHH 0x10987650


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Left, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10987680
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_OnGround_Left, char_script_Feral) // FUNCTION: SHH 0x109876a0

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_OnGround_Left)


// Reaction to a hit while lying on the right side. Goes straight on to getting up.
short sq_idx_FRL_R4_OnGround_Right;
SCRIPT_SEQUENCE(seq_FRL_R4_OnGround_Right, char_script_Feral, "FRL_R4_OnGround_Right", sq_idx_FRL_R4_OnGround_Right) // FUNCTION: SHH 0x109876d0

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_OnGround_Right) // FUNCTION: SHH 0x10987720
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "FRL_R4_OnRightSide";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_OnGround_Right) // FUNCTION: SHH 0x10987770
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Right, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10987850

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10987870

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10987890
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_FRL_RightSide_Recovery, 0, 10, false);) // FUNCTION: SHH 0x109878b0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Right, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109878e0
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_OnGround_Right, char_script_Feral) // FUNCTION: SHH 0x10987900


SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_OnGround_Right)

// Twitches on the left side after a knockdown, then plays the stunned sequence for that side.
short sq_idx_FRL_LeftSide_Ground;
SCRIPT_SEQUENCE(seq_FRL_LeftSide_Ground, char_script_Feral, "FRL_LeftSide_Ground", sq_idx_FRL_LeftSide_Ground) // FUNCTION: SHH 0x10987930

SCRIPT_SEQUENCE_INIT(seq_FRL_LeftSide_Ground) // FUNCTION: SHH 0x10987980
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_stunned);
	m_animName = "FRL_OnLeftSide_Twitch";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_FRL_LeftSide_Ground) // FUNCTION: SHH 0x109879e0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Ground, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10987a80
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Ground, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_FRL_LeftSide_Ground_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10987aa0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Ground, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10987ad0
SCRIPT_SEQUENCE_TICK(seq_FRL_LeftSide_Ground, char_script_Feral) // FUNCTION: SHH 0x10987af0

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_LeftSide_Ground)

// Twitches on the left side while stunned, then gives back 60 stun points and gets up. Plays the death for that
// side at once if the health is gone.
short sq_idx_FRL_LeftSide_Ground_Stunned;
SCRIPT_SEQUENCE(seq_FRL_LeftSide_Ground_Stunned, char_script_Feral, "FRL_LeftSide_Ground_Stunned", sq_idx_FRL_LeftSide_Ground_Stunned) // FUNCTION: SHH 0x10987b20

SCRIPT_SEQUENCE_INIT(seq_FRL_LeftSide_Ground_Stunned) // FUNCTION: SHH 0x10987b70
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_stunned);
	m_animName = "FRL_OnLeftSide_Twitch";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_FRL_LeftSide_Ground_Stunned) // FUNCTION: SHH 0x10987bd0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Ground_Stunned, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10987cb0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Ground_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_Feral_Leftside_Death, 0, 10, false); }) // FUNCTION: SHH 0x10987cd0




	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Ground_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10987d10
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Ground_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Blend(sq_idx_FRL_LeftSide_Recovery, 0, 10, false);

		c.Stun_Change(60.0f);) // FUNCTION: SHH 0x10987d30
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Ground_Stunned, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10987d70
SCRIPT_SEQUENCE_TICK(seq_FRL_LeftSide_Ground_Stunned, char_script_Feral) // FUNCTION: SHH 0x10987d90

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_LeftSide_Ground_Stunned)

// Gets up from the left side at 1.5 times normal speed. From frame 30 on it no longer counts as knocked down.
short sq_idx_FRL_LeftSide_Recovery;
SCRIPT_SEQUENCE(seq_FRL_LeftSide_Recovery, char_script_Feral, "FRL_LeftSide_Recovery", sq_idx_FRL_LeftSide_Recovery) // FUNCTION: SHH 0x10987dc0

SCRIPT_SEQUENCE_INIT(seq_FRL_LeftSide_Recovery) // FUNCTION: SHH 0x10987e10
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_OnLeftSide_Recovery";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_LeftSide_Recovery) // FUNCTION: SHH 0x10987e60
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Recovery, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10987fe0

	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Recovery, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10988000

	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Recovery, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10988020
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Recovery, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10988040


	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Recovery, char_script_Feral, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x10988070
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Recovery, char_script_Feral, TFrameRangeCondition condition(30, 30, 0), c.CurSequence_SetCategory(14, false, -1);) // FUNCTION: SHH 0x10988090


	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Recovery, char_script_Feral, TFrameRangeCondition condition(31, 62, -1), ) // FUNCTION: SHH 0x109880c0
SCRIPT_SEQUENCE_TICK(seq_FRL_LeftSide_Recovery, char_script_Feral) // FUNCTION: SHH 0x109880e0

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_LeftSide_Recovery)

// Twitches on the right side after a knockdown, then plays the stunned sequence for that side. Plays the death
// for that side at once if the health is gone.
short sq_idx_FRL_RightSide_Ground;
SCRIPT_SEQUENCE(seq_FRL_RightSide_Ground, char_script_Feral, "FRL_RightSide_Ground", sq_idx_FRL_RightSide_Ground) // FUNCTION: SHH 0x10988110

SCRIPT_SEQUENCE_INIT(seq_FRL_RightSide_Ground) // FUNCTION: SHH 0x10988160
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_stunned);
	m_animName = "FRL_OnRightSide_Twitch";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_FRL_RightSide_Ground) // FUNCTION: SHH 0x109881c0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109882a0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); }) // FUNCTION: SHH 0x109882c0




	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10988300
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_FRL_RightSide_Ground_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10988320


	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10988350
SCRIPT_SEQUENCE_TICK(seq_FRL_RightSide_Ground, char_script_Feral) // FUNCTION: SHH 0x10988370

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_RightSide_Ground)

// Twitches on the right side while stunned, then gives back 60 stun points and gets up. Plays the death for
// that side at once if the health is gone.
short sq_idx_FRL_RightSide_Ground_Stunned;
SCRIPT_SEQUENCE(seq_FRL_RightSide_Ground_Stunned, char_script_Feral, "FRL_RightSide_Ground_Stunned", sq_idx_FRL_RightSide_Ground_Stunned) // FUNCTION: SHH 0x109883a0

SCRIPT_SEQUENCE_INIT(seq_FRL_RightSide_Ground_Stunned) // FUNCTION: SHH 0x109883f0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_stunned);
	m_animName = "FRL_OnRightSide_Twitch";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_FRL_RightSide_Ground_Stunned) // FUNCTION: SHH 0x10988450
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground_Stunned, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10988530
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); }) // FUNCTION: SHH 0x10988550




	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10988590
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Blend(sq_idx_FRL_RightSide_Recovery, 0, 10, false);

		c.Stun_Change(60.0f);) // FUNCTION: SHH 0x109885b0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground_Stunned, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109885f0
SCRIPT_SEQUENCE_TICK(seq_FRL_RightSide_Ground_Stunned, char_script_Feral) // FUNCTION: SHH 0x10988610

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_RightSide_Ground_Stunned)

// Gets up from the right side at 1.5 times normal speed. From frame 30 on it no longer counts as knocked down.
short sq_idx_FRL_RightSide_Recovery;
SCRIPT_SEQUENCE(seq_FRL_RightSide_Recovery, char_script_Feral, "FRL_RightSide_Recovery", sq_idx_FRL_RightSide_Recovery) // FUNCTION: SHH 0x10988640

SCRIPT_SEQUENCE_INIT(seq_FRL_RightSide_Recovery) // FUNCTION: SHH 0x10988690
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "FRL_OnRightSide_Recovery";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_RightSide_Recovery) // FUNCTION: SHH 0x109886e0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Recovery, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10988820
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Recovery, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10988840


	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Recovery, char_script_Feral, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x10988870
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Recovery, char_script_Feral, TFrameRangeCondition condition(30, 30, 0), c.CurSequence_SetCategory(17, false, -1);) // FUNCTION: SHH 0x10988890


	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Recovery, char_script_Feral, TFrameRangeCondition condition(31, 62, -1), ) // FUNCTION: SHH 0x109888c0
SCRIPT_SEQUENCE_TICK(seq_FRL_RightSide_Recovery, char_script_Feral) // FUNCTION: SHH 0x109888e0

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_RightSide_Recovery)

// Knockdown in mid-air by a hit from the front. Counts as knocked down from frame 33 on, lands on the right
// side and dies there if its health is gone.
short sq_idx_FRL_R4_InAir_Front;
SCRIPT_SEQUENCE(seq_FRL_R4_InAir_Front, char_script_Feral, "FRL_R4_InAir_Front", sq_idx_FRL_R4_InAir_Front) // FUNCTION: SHH 0x10988910

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_InAir_Front) // FUNCTION: SHH 0x10988960
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_InAir_HeadF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_InAir_Front) // FUNCTION: SHH 0x109889a0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10988bc0




	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10988be0



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10988c00
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10988c20






	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10988c80
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10988ca0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TFrameRangeCondition condition(6, 32, -1), ) // FUNCTION: SHH 0x10988cd0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TFrameRangeCondition condition(33, 33, 0),
		c.CurSequence_SetCategory(17, true, -1);) // FUNCTION: SHH 0x10988cf0

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TFrameRangeCondition condition(34, -1, -1), ) // FUNCTION: SHH 0x10988d20
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_InAir_Front, char_script_Feral) // FUNCTION: SHH 0x10988d40
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_InAir_Front)


// Knockdown in mid-air with the clip for the last hit of a knife combo. Counts as knocked down from frame 22
// on, lands on the right side and dies there if its health is gone.
short sq_idx_FRL_R4_InAir_Knife_Ender;
SCRIPT_SEQUENCE(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, "FRL_R4_InAir_Knife_Ender", sq_idx_FRL_R4_InAir_Knife_Ender) // FUNCTION: SHH 0x10988d80

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_InAir_Knife_Ender) // FUNCTION: SHH 0x10988dd0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_InAir_Knife_Ender";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_InAir_Knife_Ender) // FUNCTION: SHH 0x10988e10
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10989030
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),




		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10989050
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10989070
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10989090





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x109890f0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10989110


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TFrameRangeCondition condition(6, 21, -1), ) // FUNCTION: SHH 0x10989140
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TFrameRangeCondition condition(22, 22, 0), c.CurSequence_SetCategory(17, true, -1);) // FUNCTION: SHH 0x10989160

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TFrameRangeCondition condition(23, -1, -1), ) // FUNCTION: SHH 0x10989190
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral) // FUNCTION: SHH 0x109891b0
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_InAir_Knife_Ender)

// Knockdown in mid-air, face down; ends on the right side. The health is checked at frame 11, not 5.
short sq_idx_FRL_R4_InAir_Front_Splat;
SCRIPT_SEQUENCE(seq_FRL_R4_InAir_Front_Splat, char_script_Feral, "FRL_R4_InAir_Front_Splat", sq_idx_FRL_R4_InAir_Front_Splat) // FUNCTION: SHH 0x109891f0

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_InAir_Front_Splat) // FUNCTION: SHH 0x10989240
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_InAir_FDown";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_InAir_Front_Splat) // FUNCTION: SHH 0x10989280
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front_Splat, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10989400
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front_Splat, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),




		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10989420
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front_Splat, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10989440
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front_Splat, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10989460





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front_Splat, char_script_Feral, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x109894c0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front_Splat, char_script_Feral, TFrameRangeCondition condition(11, 11, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x109894e0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front_Splat, char_script_Feral, TFrameRangeCondition condition(12, -1, -1), ) // FUNCTION: SHH 0x10989510
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_InAir_Front_Splat, char_script_Feral) // FUNCTION: SHH 0x10989530
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_InAir_Front_Splat)


// Flinch in mid-air from a hit from the front. The Feral hangs without gravity and is pushed back meanwhile.
short sq_idx_FRL_R2_InAir_Front;
SCRIPT_SEQUENCE(seq_FRL_R2_InAir_Front, char_script_Feral, "FRL_R2_InAir_Front", sq_idx_FRL_R2_InAir_Front) // FUNCTION: SHH 0x10989570

SCRIPT_SEQUENCE_INIT(seq_FRL_R2_InAir_Front) // FUNCTION: SHH 0x109895c0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R2_InAir_HeadF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_InAir_Front) // FUNCTION: SHH 0x10989600
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Front, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109896e0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Front, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_ScaleMyGravity(0.0f); c.Phys_EnableMomentumDistance(true, true, 7, 3.0f, 1.0f);) // FUNCTION: SHH 0x10989700






	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Front, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f); c.Phys_DisableMomentum();) // FUNCTION: SHH 0x10989750






	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Front, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10989780


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Front, char_script_Feral, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x109897b0
SCRIPT_SEQUENCE_TICK(seq_FRL_R2_InAir_Front, char_script_Feral) // FUNCTION: SHH 0x109897d0
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_InAir_Front)

// Flinch in mid-air from a hit from the front left. Pushes the Feral back but leaves gravity on.
short sq_idx_FRL_R2_InAir_Left;
SCRIPT_SEQUENCE(seq_FRL_R2_InAir_Left, char_script_Feral, "FRL_R2_InAir_Left", sq_idx_FRL_R2_InAir_Left) // FUNCTION: SHH 0x10989810

SCRIPT_SEQUENCE_INIT(seq_FRL_R2_InAir_Left) // FUNCTION: SHH 0x10989860
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R2_InAir_HeadFL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_InAir_Left) // FUNCTION: SHH 0x109898a0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Left, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10989980



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, true, 7, 3.0f, 1.0f);) // FUNCTION: SHH 0x109899a0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),


		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109899e0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10989a00


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Left, char_script_Feral, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10989a30
SCRIPT_SEQUENCE_TICK(seq_FRL_R2_InAir_Left, char_script_Feral) // FUNCTION: SHH 0x10989a50
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_InAir_Left)


// Flinch in mid-air from a hit from the front right. Pushes the Feral back but leaves gravity on.
short sq_idx_FRL_R2_InAir_Right;
SCRIPT_SEQUENCE(seq_FRL_R2_InAir_Right, char_script_Feral, "FRL_R2_InAir_Right", sq_idx_FRL_R2_InAir_Right) // FUNCTION: SHH 0x10989a90

SCRIPT_SEQUENCE_INIT(seq_FRL_R2_InAir_Right) // FUNCTION: SHH 0x10989ae0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R2_InAir_HeadFR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_InAir_Right) // FUNCTION: SHH 0x10989b20
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Right, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10989c00



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, true, 7, 3.0f, 1.0f);) // FUNCTION: SHH 0x10989c20


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),


		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x10989c60


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10989c80


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Right, char_script_Feral, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10989cb0
SCRIPT_SEQUENCE_TICK(seq_FRL_R2_InAir_Right, char_script_Feral) // FUNCTION: SHH 0x10989cd0
	c.Anim_Translate(true, false, true);
	c.Anim_Translate(true, false, false);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_InAir_Right)

// Knockdown in mid-air by a hit from the front left; lands on the right side with a puff of dust and dies there
// if its health is gone.
short sq_idx_FRL_R4_InAir_Left;
SCRIPT_SEQUENCE(seq_FRL_R4_InAir_Left, char_script_Feral, "FRL_R4_InAir_Left", sq_idx_FRL_R4_InAir_Left) // FUNCTION: SHH 0x10989d20

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_InAir_Left) // FUNCTION: SHH 0x10989d70
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_InAir_HeadFL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_InAir_Left) // FUNCTION: SHH 0x10989db0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10989fd0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),




		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10989ff0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x1098a010
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x1098a030





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x1098a090
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x1098a0b0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TFrameRangeCondition condition(6, 17, -1), ) // FUNCTION: SHH 0x1098a0e0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TFrameRangeCondition condition(18, 18, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x1098a100

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TFrameRangeCondition condition(19, -1, -1), ) // FUNCTION: SHH 0x1098a1e0
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_InAir_Left, char_script_Feral) // FUNCTION: SHH 0x1098a200
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_InAir_Left)

// Knockdown in mid-air by a hit from the front right; lands on the left side with a puff of dust and dies there
// if its health is gone.
short sq_idx_FRL_R4_InAir_Right;
SCRIPT_SEQUENCE(seq_FRL_R4_InAir_Right, char_script_Feral, "FRL_R4_InAir_Right", sq_idx_FRL_R4_InAir_Right) // FUNCTION: SHH 0x1098a240

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_InAir_Right) // FUNCTION: SHH 0x1098a290
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_InAir_HeadFR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_InAir_Right) // FUNCTION: SHH 0x1098a2d0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098a4f0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),




		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x1098a510
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x1098a530
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Leftside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_LeftSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x1098a550





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x1098a5b0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x1098a5d0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TFrameRangeCondition condition(6, 13, -1), ) // FUNCTION: SHH 0x1098a600
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TFrameRangeCondition condition(14, 14, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x1098a620

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TFrameRangeCondition condition(15, -1, -1), ) // FUNCTION: SHH 0x1098a700
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_InAir_Right, char_script_Feral) // FUNCTION: SHH 0x1098a720
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_InAir_Right)


// Death with the knockdown clip for a hit to the head from the front, with the push of the last hit. Nothing
// follows it. The default death of the Feral is seq_Feral_DefaultDeath, not this one.
short sq_idx_Feral_Death;
SCRIPT_SEQUENCE(seq_Feral_Death, char_script_Feral, "Feral_Death", sq_idx_Feral_Death) // FUNCTION: SHH 0x1098a760

SCRIPT_SEQUENCE_INIT(seq_Feral_Death) // FUNCTION: SHH 0x1098a7b0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Head_Up";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Death) // FUNCTION: SHH 0x1098a800
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Death, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098a980
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Death, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, true, 7, 3.0f, 1.0f);) // FUNCTION: SHH 0x1098a9a0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Death, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x1098a9e0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Death, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // FUNCTION: SHH 0x1098aa00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Death, char_script_Feral, TFrameRangeCondition condition(0, 17, -1), ) // FUNCTION: SHH 0x1098aa20


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Death, char_script_Feral, TFrameRangeCondition condition(18, 18, 0), ) // FUNCTION: SHH 0x1098aa40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Death, char_script_Feral, TFrameRangeCondition condition(19, -1, -1), ) // FUNCTION: SHH 0x1098aa60
SCRIPT_SEQUENCE_TICK(seq_Feral_Death, char_script_Feral) // FUNCTION: SHH 0x1098aa80

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Death)

// Default death of the Feral. Plays the knockdown clip for a hit to the head from the front; nothing follows
// it.
short sq_idx_Feral_DefaultDeath;
SCRIPT_SEQUENCE(seq_Feral_DefaultDeath, char_script_Feral, "Feral_DefaultDeath", sq_idx_Feral_DefaultDeath) // FUNCTION: SHH 0x1098aab0

SCRIPT_SEQUENCE_INIT(seq_Feral_DefaultDeath) // FUNCTION: SHH 0x1098ab00
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Head_Up";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_DefaultDeath) // FUNCTION: SHH 0x1098ab40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_DefaultDeath, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098ab80
SCRIPT_SEQUENCE_TICK(seq_Feral_DefaultDeath, char_script_Feral) // FUNCTION: SHH 0x1098aba0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_DefaultDeath)


// Death of a Feral that already lies on its left side. Keeps the default death clip from replacing it.
short sq_idx_Feral_Leftside_Death;
SCRIPT_SEQUENCE(seq_Feral_Leftside_Death, char_script_Feral, "Feral_Leftside_Death", sq_idx_Feral_Leftside_Death) // FUNCTION: SHH 0x1098abd0

SCRIPT_SEQUENCE_INIT(seq_Feral_Leftside_Death) // FUNCTION: SHH 0x1098ac20
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_OnLeftSide_Death";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Leftside_Death) // FUNCTION: SHH 0x1098ac60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Leftside_Death, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098ace0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Leftside_Death, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bPlayOnGroundDeath = false;

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x1098ad00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Leftside_Death, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x1098ad30
SCRIPT_SEQUENCE_TICK(seq_Feral_Leftside_Death, char_script_Feral) // FUNCTION: SHH 0x1098ad50

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Leftside_Death)

// Death of a Feral that already lies on its right side. Keeps the default death clip from replacing it.
short sq_idx_Feral_Rightside_Death;
SCRIPT_SEQUENCE(seq_Feral_Rightside_Death, char_script_Feral, "Feral_Rightside_Death", sq_idx_Feral_Rightside_Death) // FUNCTION: SHH 0x1098ad80

SCRIPT_SEQUENCE_INIT(seq_Feral_Rightside_Death) // FUNCTION: SHH 0x1098add0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_OnRightSide_Death";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Rightside_Death) // FUNCTION: SHH 0x1098ae10
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Rightside_Death, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098ae90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Rightside_Death, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bPlayOnGroundDeath = false;

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x1098aeb0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Rightside_Death, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x1098aee0

SCRIPT_SEQUENCE_TICK(seq_Feral_Rightside_Death, char_script_Feral) // FUNCTION: SHH 0x1098af00

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Rightside_Death)

// Falls on its face out of a run and ends on the left side. Attacks up to power level 5 do nothing meanwhile.
short sq_idx_Feral_R4_FacePlant;
SCRIPT_SEQUENCE(seq_Feral_R4_FacePlant, char_script_Feral, "Feral_R4_FacePlant", sq_idx_Feral_R4_FacePlant) // FUNCTION: SHH 0x1098af30

SCRIPT_SEQUENCE_INIT(seq_Feral_R4_FacePlant) // FUNCTION: SHH 0x1098af80
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Running_FacePlantL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_R4_FacePlant) // FUNCTION: SHH 0x1098afc0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098b290
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(5, 0.0f, 0.0f, 0, false, 536870912);

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x1098b2b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.ClearImmunity(0);) // FUNCTION: SHH 0x1098b2f0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Leftside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_LeftSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x1098b320





	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x1098b380
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x1098b3a0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TFrameRangeCondition condition(6, 28, -1), ) // FUNCTION: SHH 0x1098b3d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TFrameRangeCondition condition(29, 29, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x1098b3f0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TFrameRangeCondition condition(30, 39, -1), ) // FUNCTION: SHH 0x1098b4d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TFrameRangeCondition condition(40, 40, 0), c.CurSequence_SetCategory(14, true, -1);) // FUNCTION: SHH 0x1098b4f0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x1098b520
SCRIPT_SEQUENCE_TICK(seq_Feral_R4_FacePlant, char_script_Feral) // FUNCTION: SHH 0x1098b540
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_R4_FacePlant)

// Tumbles to the right out of a run and ends on the right side. Attacks up to power level 5 do nothing
// meanwhile.
short sq_idx_Feral_R4_TumbleR;
SCRIPT_SEQUENCE(seq_Feral_R4_TumbleR, char_script_Feral, "Feral_R4_TumbleR", sq_idx_Feral_R4_TumbleR) // FUNCTION: SHH 0x1098b580

SCRIPT_SEQUENCE_INIT(seq_Feral_R4_TumbleR) // FUNCTION: SHH 0x1098b5d0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Running_TumbleR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_R4_TumbleR) // FUNCTION: SHH 0x1098b610
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098b8e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(5, 0.0f, 0.0f, 0, false, 536870912);

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x1098b900
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.ClearImmunity(0);) // FUNCTION: SHH 0x1098b940



	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x1098b970





	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x1098b9d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x1098b9f0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TFrameRangeCondition condition(6, 28, -1), ) // FUNCTION: SHH 0x1098ba20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TFrameRangeCondition condition(29, 29, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x1098ba40

	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TFrameRangeCondition condition(30, 39, -1), ) // FUNCTION: SHH 0x1098bb20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TFrameRangeCondition condition(40, 40, 0), c.CurSequence_SetCategory(17, true, -1);) // FUNCTION: SHH 0x1098bb40

	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x1098bb70
SCRIPT_SEQUENCE_TICK(seq_Feral_R4_TumbleR, char_script_Feral) // FUNCTION: SHH 0x1098bb90
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_R4_TumbleR)

// Tumbles to the left out of a run and ends on the left side. Attacks up to power level 5 do nothing meanwhile.
short sq_idx_Feral_R4_TumbleL;
SCRIPT_SEQUENCE(seq_Feral_R4_TumbleL, char_script_Feral, "Feral_R4_TumbleL", sq_idx_Feral_R4_TumbleL) // FUNCTION: SHH 0x1098bbd0

SCRIPT_SEQUENCE_INIT(seq_Feral_R4_TumbleL) // FUNCTION: SHH 0x1098bc20
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Running_TumbleL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_R4_TumbleL) // FUNCTION: SHH 0x1098bc60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098bf30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(5, 0.0f, 0.0f, 0, false, 536870912);

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x1098bf50
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.ClearImmunity(0);) // FUNCTION: SHH 0x1098bf90


	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Leftside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_LeftSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x1098bfc0





	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x1098c020
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x1098c040


	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TFrameRangeCondition condition(6, 28, -1), ) // FUNCTION: SHH 0x1098c070
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TFrameRangeCondition condition(29, 29, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x1098c090

	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TFrameRangeCondition condition(30, 39, -1), ) // FUNCTION: SHH 0x1098c170
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TFrameRangeCondition condition(40, 40, 0), c.CurSequence_SetCategory(14, true, -1);) // FUNCTION: SHH 0x1098c190

	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x1098c1c0
SCRIPT_SEQUENCE_TICK(seq_Feral_R4_TumbleL, char_script_Feral) // FUNCTION: SHH 0x1098c1e0
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_R4_TumbleL)

// Loop while a saw cuts into the Feral, with a nudge back every 7 ticks. Ends in a strong flinch when the
// target stops attacking or is over 60 units away, and at once when the health is gone.
short sq_idx_Feral_Saw_React;
SCRIPT_SEQUENCE(seq_Feral_Saw_React, char_script_Feral, "Feral_Saw_React", sq_idx_Feral_Saw_React) // FUNCTION: SHH 0x1098c220

SCRIPT_SEQUENCE_INIT(seq_Feral_Saw_React) // FUNCTION: SHH 0x1098c270
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R1_Saw";
	m_speed = 1.2f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Saw_React) // FUNCTION: SHH 0x1098c2c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Saw_React, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098c340
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Saw_React, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), if ((c.Sequence_GetTick(0) % 7) == 1) { c.Phys_Nudge(0.0f, 0.0f, -2.5f); }) // FUNCTION: SHH 0x1098c360


SCRIPT_SEQUENCE_TICK(seq_Feral_Saw_React, char_script_Feral) // FUNCTION: SHH 0x1098c3b0
	if (!(c.Health_GetPoints() > 0.0f)) { c.BlendFromCommittedState(-1, -1); } else { if (!c.Target_IsSqCat(_sqcat_attack, -1) || c.Target_DistanceBeyond(60.0f, c.stalkTarget)) { c.Blend(sq_idx_FRL_R3_HeadF, 0, 10, false); } } if (c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }









SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Saw_React)




// Knockdown by an electric fence, which leaves a wound on the back. Counts as knocked down from frame 33 on,
// ends on the right side and dies there if its health is gone. Uses the clip of the mid-air knockdown from the
// front.
short sq_idx_Feral_R4_ElectricFence;
SCRIPT_SEQUENCE(seq_Feral_R4_ElectricFence, char_script_Feral, "Feral_R4_ElectricFence", sq_idx_Feral_R4_ElectricFence) // FUNCTION: SHH 0x1098c480

SCRIPT_SEQUENCE_INIT(seq_Feral_R4_ElectricFence) // FUNCTION: SHH 0x1098c4d0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_InAir_HeadF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_R4_ElectricFence) // FUNCTION: SHH 0x1098c510
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098c7e0




	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x1098c800



	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x1098c820
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x1098c840






	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x1098c8a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TFrameRangeCondition condition(1, 1, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("ElectricFence"), TIDStringLiteral("spine4"));) // FUNCTION: SHH 0x1098c8c0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TFrameRangeCondition condition(2, 4, -1), ) // FUNCTION: SHH 0x1098c9b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x1098c9d0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TFrameRangeCondition condition(6, 32, -1), ) // FUNCTION: SHH 0x1098ca00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TFrameRangeCondition condition(33, 33, 0),
		c.CurSequence_SetCategory(17, true, -1);) // FUNCTION: SHH 0x1098ca20

	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TFrameRangeCondition condition(34, -1, -1), ) // FUNCTION: SHH 0x1098ca50
SCRIPT_SEQUENCE_TICK(seq_Feral_R4_ElectricFence, char_script_Feral) // FUNCTION: SHH 0x1098ca70
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_R4_ElectricFence)
