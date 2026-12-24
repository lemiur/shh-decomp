// SHV_Smog_SeqReactions.cpp
#include "SHV_SmogCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
// Declared ahead of its definition in retail: its .bss order shows it (the Xbox 360 build agrees). The form is inferred.
namespace seq_Smog_Death_OnFront_namespace { struct seq_Smog_Death_OnFront; }






































// Light hit reaction in the left leg. In the last 15 frames the Smog may strike back with one of the two rib
// swings, chosen at random. The other R1, R2 and R3 reactions below work the same way, each with its own
// animation.
short sq_idx_Smog_R1_Leg_Left;
SCRIPT_SEQUENCE(seq_Smog_R1_Leg_Left, char_script_Smog, "Smog_R1_Leg_Left", sq_idx_Smog_R1_Leg_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_Leg_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_LegL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_Leg_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Leg_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Leg_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Leg_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Leg_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_Leg_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_Leg_Left) short sq_idx_Smog_R1_Leg_Right; // FUNCTION: SHH 0x109e4ae0 // FUNCTION: SHH 0x109e4b30 // FUNCTION: SHH 0x109e4b70 // FUNCTION: SHH 0x109e4c50 // FUNCTION: SHH 0x109e4c70 // FUNCTION: SHH 0x109e4ca0 // FUNCTION: SHH 0x109e4cc0 // FUNCTION: SHH 0x109e4d20
SCRIPT_SEQUENCE(seq_Smog_R1_Leg_Right, char_script_Smog, "Smog_R1_Leg_Right", sq_idx_Smog_R1_Leg_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_Leg_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_LegR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_Leg_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Leg_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Leg_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Leg_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Leg_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_Leg_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_Leg_Right) // FUNCTION: SHH 0x109e4d50 // FUNCTION: SHH 0x109e4da0 // FUNCTION: SHH 0x109e4de0 // FUNCTION: SHH 0x109e4ec0 // FUNCTION: SHH 0x109e4ee0 // FUNCTION: SHH 0x109e4f10 // FUNCTION: SHH 0x109e4f30 // FUNCTION: SHH 0x109e4f90
short sq_idx_Smog_R1_High_Back;
SCRIPT_SEQUENCE(seq_Smog_R1_High_Back, char_script_Smog, "Smog_R1_High_Back", sq_idx_Smog_R1_High_Back) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_High_Back) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Back, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Back, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Back, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Back, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_High_Back, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_High_Back) short sq_idx_Smog_R1_High_Front; // FUNCTION: SHH 0x109e4fc0 // FUNCTION: SHH 0x109e5010 // FUNCTION: SHH 0x109e5050 // FUNCTION: SHH 0x109e5130 // FUNCTION: SHH 0x109e5150 // FUNCTION: SHH 0x109e5180 // FUNCTION: SHH 0x109e51a0 // FUNCTION: SHH 0x109e5200
SCRIPT_SEQUENCE(seq_Smog_R1_High_Front, char_script_Smog, "Smog_R1_High_Front", sq_idx_Smog_R1_High_Front) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_High_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_High_Front) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_High_Front, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_High_Front) short sq_idx_Smog_R1_High_Front_Up; // FUNCTION: SHH 0x109e5230 // FUNCTION: SHH 0x109e5280 // FUNCTION: SHH 0x109e52c0 // FUNCTION: SHH 0x109e53a0 // FUNCTION: SHH 0x109e53c0 // FUNCTION: SHH 0x109e53f0 // FUNCTION: SHH 0x109e5410 // FUNCTION: SHH 0x109e5470
SCRIPT_SEQUENCE(seq_Smog_R1_High_Front_Up, char_script_Smog, "Smog_R1_High_Front_Up", sq_idx_Smog_R1_High_Front_Up) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_High_Front_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_HighFU"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_High_Front_Up) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Up, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Up, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Up, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Up, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_High_Front_Up, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_High_Front_Up) short sq_idx_Smog_R1_High_Front_Down; // FUNCTION: SHH 0x109e54a0 // FUNCTION: SHH 0x109e54f0 // FUNCTION: SHH 0x109e5530 // FUNCTION: SHH 0x109e5610 // FUNCTION: SHH 0x109e5630 // FUNCTION: SHH 0x109e5660 // FUNCTION: SHH 0x109e5680 // FUNCTION: SHH 0x109e56e0
SCRIPT_SEQUENCE(seq_Smog_R1_High_Front_Down, char_script_Smog, "Smog_R1_High_Front_Down", sq_idx_Smog_R1_High_Front_Down) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_High_Front_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_HighFD"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_High_Front_Down) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Down, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Down, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Down, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Down, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_High_Front_Down, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_High_Front_Down) short sq_idx_Smog_R1_High_Front_Left; // FUNCTION: SHH 0x109e5710 // FUNCTION: SHH 0x109e5760 // FUNCTION: SHH 0x109e57a0 // FUNCTION: SHH 0x109e5880 // FUNCTION: SHH 0x109e58a0 // FUNCTION: SHH 0x109e58d0 // FUNCTION: SHH 0x109e58f0 // FUNCTION: SHH 0x109e5950
SCRIPT_SEQUENCE(seq_Smog_R1_High_Front_Left, char_script_Smog, "Smog_R1_High_Front_Left", sq_idx_Smog_R1_High_Front_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_High_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_High_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_High_Front_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_High_Front_Left) short sq_idx_Smog_R1_High_Front_Right; // FUNCTION: SHH 0x109e5980 // FUNCTION: SHH 0x109e59d0 // FUNCTION: SHH 0x109e5a10 // FUNCTION: SHH 0x109e5af0 // FUNCTION: SHH 0x109e5b10 // FUNCTION: SHH 0x109e5b40 // FUNCTION: SHH 0x109e5b60 // FUNCTION: SHH 0x109e5bc0
SCRIPT_SEQUENCE(seq_Smog_R1_High_Front_Right, char_script_Smog, "Smog_R1_High_Front_Right", sq_idx_Smog_R1_High_Front_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_High_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_High_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_High_Front_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_High_Front_Right) // FUNCTION: SHH 0x109e5bf0 // FUNCTION: SHH 0x109e5c40 // FUNCTION: SHH 0x109e5c80 // FUNCTION: SHH 0x109e5d60 // FUNCTION: SHH 0x109e5d80 // FUNCTION: SHH 0x109e5db0 // FUNCTION: SHH 0x109e5dd0 // FUNCTION: SHH 0x109e5e30
short sq_idx_Smog_R1_Mid_Back;
SCRIPT_SEQUENCE(seq_Smog_R1_Mid_Back, char_script_Smog, "Smog_R1_Mid_Back", sq_idx_Smog_R1_Mid_Back) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_Mid_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_MidB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_Mid_Back) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Back, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Back, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Back, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Back, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_Mid_Back, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_Mid_Back) short sq_idx_Smog_R1_Mid_Front; // FUNCTION: SHH 0x109e5e60 // FUNCTION: SHH 0x109e5eb0 // FUNCTION: SHH 0x109e5ef0 // FUNCTION: SHH 0x109e5fd0 // FUNCTION: SHH 0x109e5ff0 // FUNCTION: SHH 0x109e6020 // FUNCTION: SHH 0x109e6040 // FUNCTION: SHH 0x109e60a0
SCRIPT_SEQUENCE(seq_Smog_R1_Mid_Front, char_script_Smog, "Smog_R1_Mid_Front", sq_idx_Smog_R1_Mid_Front) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_Mid_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_MidF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_Mid_Front) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_Mid_Front, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_Mid_Front) short sq_idx_Smog_R1_Mid_Front_Left; // FUNCTION: SHH 0x109e60d0 // FUNCTION: SHH 0x109e6120 // FUNCTION: SHH 0x109e6160 // FUNCTION: SHH 0x109e6240 // FUNCTION: SHH 0x109e6260 // FUNCTION: SHH 0x109e6290 // FUNCTION: SHH 0x109e62b0 // FUNCTION: SHH 0x109e6310
SCRIPT_SEQUENCE(seq_Smog_R1_Mid_Front_Left, char_script_Smog, "Smog_R1_Mid_Front_Left", sq_idx_Smog_R1_Mid_Front_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_Mid_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_MidFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_Mid_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_Mid_Front_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_Mid_Front_Left) short sq_idx_Smog_R1_Mid_Front_Right; // FUNCTION: SHH 0x109e6340 // FUNCTION: SHH 0x109e6390 // FUNCTION: SHH 0x109e63d0 // FUNCTION: SHH 0x109e64b0 // FUNCTION: SHH 0x109e64d0 // FUNCTION: SHH 0x109e6500 // FUNCTION: SHH 0x109e6520 // FUNCTION: SHH 0x109e6580
SCRIPT_SEQUENCE(seq_Smog_R1_Mid_Front_Right, char_script_Smog, "Smog_R1_Mid_Front_Right", sq_idx_Smog_R1_Mid_Front_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_Mid_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_MidFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_Mid_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_Mid_Front_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_Mid_Front_Right) short sq_idx_Smog_R1_Mid_Left; // FUNCTION: SHH 0x109e65b0 // FUNCTION: SHH 0x109e6600 // FUNCTION: SHH 0x109e6640 // FUNCTION: SHH 0x109e6720 // FUNCTION: SHH 0x109e6740 // FUNCTION: SHH 0x109e6770 // FUNCTION: SHH 0x109e6790 // FUNCTION: SHH 0x109e67f0
SCRIPT_SEQUENCE(seq_Smog_R1_Mid_Left, char_script_Smog, "Smog_R1_Mid_Left", sq_idx_Smog_R1_Mid_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_Mid_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_MidL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_Mid_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_Mid_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_Mid_Left) short sq_idx_Smog_R1_Mid_Right; // FUNCTION: SHH 0x109e6820 // FUNCTION: SHH 0x109e6870 // FUNCTION: SHH 0x109e68b0 // FUNCTION: SHH 0x109e6990 // FUNCTION: SHH 0x109e69b0 // FUNCTION: SHH 0x109e69e0 // FUNCTION: SHH 0x109e6a00 // FUNCTION: SHH 0x109e6a60
SCRIPT_SEQUENCE(seq_Smog_R1_Mid_Right, char_script_Smog, "Smog_R1_Mid_Right", sq_idx_Smog_R1_Mid_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_Mid_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_MidR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_Mid_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_Mid_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_Mid_Right) // FUNCTION: SHH 0x109e6a90 // FUNCTION: SHH 0x109e6ae0 // FUNCTION: SHH 0x109e6b20 // FUNCTION: SHH 0x109e6c00 // FUNCTION: SHH 0x109e6c20 // FUNCTION: SHH 0x109e6c50 // FUNCTION: SHH 0x109e6c70 // FUNCTION: SHH 0x109e6cd0
short sq_idx_Smog_R2_High_Back;
SCRIPT_SEQUENCE(seq_Smog_R2_High_Back, char_script_Smog, "Smog_R2_High_Back", sq_idx_Smog_R2_High_Back) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_HighFDorB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_High_Back) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Back, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Back, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Back, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Back, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_High_Back, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_High_Back) short sq_idx_Smog_R2_High_Front; // FUNCTION: SHH 0x109e6d00 // FUNCTION: SHH 0x109e6d50 // FUNCTION: SHH 0x109e6d90 // FUNCTION: SHH 0x109e6e70 // FUNCTION: SHH 0x109e6e90 // FUNCTION: SHH 0x109e6ec0 // FUNCTION: SHH 0x109e6ee0 // FUNCTION: SHH 0x109e6f40
SCRIPT_SEQUENCE(seq_Smog_R2_High_Front, char_script_Smog, "Smog_R2_High_Front", sq_idx_Smog_R2_High_Front) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_High_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_High_Front) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_High_Front, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_High_Front) short sq_idx_Smog_R2_High_Front_Up; // FUNCTION: SHH 0x109e6f70 // FUNCTION: SHH 0x109e6fc0 // FUNCTION: SHH 0x109e7000 // FUNCTION: SHH 0x109e70e0 // FUNCTION: SHH 0x109e7100 // FUNCTION: SHH 0x109e7130 // FUNCTION: SHH 0x109e7150 // FUNCTION: SHH 0x109e71b0
SCRIPT_SEQUENCE(seq_Smog_R2_High_Front_Up, char_script_Smog, "Smog_R2_High_Front_Up", sq_idx_Smog_R2_High_Front_Up) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_High_Front_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_HighFU"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_High_Front_Up) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Up, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Up, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Up, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Up, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_High_Front_Up, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_High_Front_Up) short sq_idx_Smog_R2_High_Front_Down; // FUNCTION: SHH 0x109e71e0 // FUNCTION: SHH 0x109e7230 // FUNCTION: SHH 0x109e7270 // FUNCTION: SHH 0x109e7350 // FUNCTION: SHH 0x109e7370 // FUNCTION: SHH 0x109e73a0 // FUNCTION: SHH 0x109e73c0 // FUNCTION: SHH 0x109e7420
SCRIPT_SEQUENCE(seq_Smog_R2_High_Front_Down, char_script_Smog, "Smog_R2_High_Front_Down", sq_idx_Smog_R2_High_Front_Down) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_High_Front_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_HighFDorB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_High_Front_Down) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Down, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Down, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Down, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Down, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_High_Front_Down, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_High_Front_Down) short sq_idx_Smog_R2_High_Front_Left; // FUNCTION: SHH 0x109e7450 // FUNCTION: SHH 0x109e74a0 // FUNCTION: SHH 0x109e74e0 // FUNCTION: SHH 0x109e75c0 // FUNCTION: SHH 0x109e75e0 // FUNCTION: SHH 0x109e7610 // FUNCTION: SHH 0x109e7630 // FUNCTION: SHH 0x109e7690
SCRIPT_SEQUENCE(seq_Smog_R2_High_Front_Left, char_script_Smog, "Smog_R2_High_Front_Left", sq_idx_Smog_R2_High_Front_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_High_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_High_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_High_Front_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_High_Front_Left) short sq_idx_Smog_R2_High_Front_Right; // FUNCTION: SHH 0x109e76c0 // FUNCTION: SHH 0x109e7710 // FUNCTION: SHH 0x109e7750 // FUNCTION: SHH 0x109e7830 // FUNCTION: SHH 0x109e7850 // FUNCTION: SHH 0x109e7880 // FUNCTION: SHH 0x109e78a0 // FUNCTION: SHH 0x109e7900
SCRIPT_SEQUENCE(seq_Smog_R2_High_Front_Right, char_script_Smog, "Smog_R2_High_Front_Right", sq_idx_Smog_R2_High_Front_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_High_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_High_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_High_Front_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_High_Front_Right) short sq_idx_Smog_R2_High_Left; // FUNCTION: SHH 0x109e7930 // FUNCTION: SHH 0x109e7980 // FUNCTION: SHH 0x109e79c0 // FUNCTION: SHH 0x109e7aa0 // FUNCTION: SHH 0x109e7ac0 // FUNCTION: SHH 0x109e7af0 // FUNCTION: SHH 0x109e7b10 // FUNCTION: SHH 0x109e7b70
SCRIPT_SEQUENCE(seq_Smog_R2_High_Left, char_script_Smog, "Smog_R2_High_Left", sq_idx_Smog_R2_High_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_High_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_High_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_High_Left) short sq_idx_Smog_R2_High_Right; // FUNCTION: SHH 0x109e7ba0 // FUNCTION: SHH 0x109e7bf0 // FUNCTION: SHH 0x109e7c30 // FUNCTION: SHH 0x109e7d10 // FUNCTION: SHH 0x109e7d30 // FUNCTION: SHH 0x109e7d60 // FUNCTION: SHH 0x109e7d80 // FUNCTION: SHH 0x109e7de0
SCRIPT_SEQUENCE(seq_Smog_R2_High_Right, char_script_Smog, "Smog_R2_High_Right", sq_idx_Smog_R2_High_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_High_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_High_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_High_Right) // FUNCTION: SHH 0x109e7e10 // FUNCTION: SHH 0x109e7e60 // FUNCTION: SHH 0x109e7ea0 // FUNCTION: SHH 0x109e7f80 // FUNCTION: SHH 0x109e7fa0 // FUNCTION: SHH 0x109e7fd0 // FUNCTION: SHH 0x109e7ff0 // FUNCTION: SHH 0x109e8050
short sq_idx_Smog_R2_Mid_Back;
SCRIPT_SEQUENCE(seq_Smog_R2_Mid_Back, char_script_Smog, "Smog_R2_Mid_Back", sq_idx_Smog_R2_Mid_Back) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_Mid_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_MidB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_Mid_Back) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Back, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Back, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Back, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Back, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_Mid_Back, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_Mid_Back) short sq_idx_Smog_R2_Mid_Front; // FUNCTION: SHH 0x109e8080 // FUNCTION: SHH 0x109e80d0 // FUNCTION: SHH 0x109e8110 // FUNCTION: SHH 0x109e81f0 // FUNCTION: SHH 0x109e8210 // FUNCTION: SHH 0x109e8240 // FUNCTION: SHH 0x109e8260 // FUNCTION: SHH 0x109e82c0
SCRIPT_SEQUENCE(seq_Smog_R2_Mid_Front, char_script_Smog, "Smog_R2_Mid_Front", sq_idx_Smog_R2_Mid_Front) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_Mid_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_MidF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_Mid_Front) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Front, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Front, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Front, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Front, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_Mid_Front, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_Mid_Front) short sq_idx_Smog_R2_Mid_Front_Up; // FUNCTION: SHH 0x109e82f0 // FUNCTION: SHH 0x109e8340 // FUNCTION: SHH 0x109e8380 // FUNCTION: SHH 0x109e8460 // FUNCTION: SHH 0x109e8480 // FUNCTION: SHH 0x109e84b0 // FUNCTION: SHH 0x109e84d0 // FUNCTION: SHH 0x109e8530
SCRIPT_SEQUENCE(seq_Smog_R2_Mid_Front_Up, char_script_Smog, "Smog_R2_Mid_Front_Up", sq_idx_Smog_R2_Mid_Front_Up) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_Mid_Front_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_MidFU"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_Mid_Front_Up) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Front_Up, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Front_Up, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Front_Up, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Front_Up, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_Mid_Front_Up, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_Mid_Front_Up) short sq_idx_Smog_R2_Mid_Left; // FUNCTION: SHH 0x109e8560 // FUNCTION: SHH 0x109e85b0 // FUNCTION: SHH 0x109e85f0 // FUNCTION: SHH 0x109e86d0 // FUNCTION: SHH 0x109e86f0 // FUNCTION: SHH 0x109e8720 // FUNCTION: SHH 0x109e8740 // FUNCTION: SHH 0x109e87a0
SCRIPT_SEQUENCE(seq_Smog_R2_Mid_Left, char_script_Smog, "Smog_R2_Mid_Left", sq_idx_Smog_R2_Mid_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_Mid_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_MidL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_Mid_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_Mid_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_Mid_Left) short sq_idx_Smog_R2_Mid_Right; // FUNCTION: SHH 0x109e87d0 // FUNCTION: SHH 0x109e8820 // FUNCTION: SHH 0x109e8860 // FUNCTION: SHH 0x109e8940 // FUNCTION: SHH 0x109e8960 // FUNCTION: SHH 0x109e8990 // FUNCTION: SHH 0x109e89b0 // FUNCTION: SHH 0x109e8a10
SCRIPT_SEQUENCE(seq_Smog_R2_Mid_Right, char_script_Smog, "Smog_R2_Mid_Right", sq_idx_Smog_R2_Mid_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_Mid_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_MidR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_Mid_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_Mid_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_Mid_Right) // FUNCTION: SHH 0x109e8a40 // FUNCTION: SHH 0x109e8a90 // FUNCTION: SHH 0x109e8ad0 // FUNCTION: SHH 0x109e8bb0 // FUNCTION: SHH 0x109e8bd0 // FUNCTION: SHH 0x109e8c00 // FUNCTION: SHH 0x109e8c20 // FUNCTION: SHH 0x109e8c80
short sq_idx_Smog_R2_Leg_Left;
SCRIPT_SEQUENCE(seq_Smog_R2_Leg_Left, char_script_Smog, "Smog_R2_Leg_Left", sq_idx_Smog_R2_Leg_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_Leg_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_LegL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_Leg_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Leg_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Leg_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Leg_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Leg_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_Leg_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_Leg_Left) short sq_idx_Smog_R2_Leg_Right; // FUNCTION: SHH 0x109e8cb0 // FUNCTION: SHH 0x109e8d00 // FUNCTION: SHH 0x109e8d40 // FUNCTION: SHH 0x109e8e20 // FUNCTION: SHH 0x109e8e40 // FUNCTION: SHH 0x109e8e70 // FUNCTION: SHH 0x109e8e90 // FUNCTION: SHH 0x109e8ef0
SCRIPT_SEQUENCE(seq_Smog_R2_Leg_Right, char_script_Smog, "Smog_R2_Leg_Right", sq_idx_Smog_R2_Leg_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_Leg_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_LegR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_Leg_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Leg_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Leg_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Leg_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Leg_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_Leg_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_Leg_Right) // FUNCTION: SHH 0x109e8f20 // FUNCTION: SHH 0x109e8f70 // FUNCTION: SHH 0x109e8fb0 // FUNCTION: SHH 0x109e9090 // FUNCTION: SHH 0x109e90b0 // FUNCTION: SHH 0x109e90e0 // FUNCTION: SHH 0x109e9100 // FUNCTION: SHH 0x109e9160
short sq_idx_Smog_R3_High_Back;
SCRIPT_SEQUENCE(seq_Smog_R3_High_Back, char_script_Smog, "Smog_R3_High_Back", sq_idx_Smog_R3_High_Back) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_High_Back) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Back, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Back, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Back, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Back, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_High_Back, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_High_Back) short sq_idx_Smog_R3_High_Front; // FUNCTION: SHH 0x109e9190 // FUNCTION: SHH 0x109e91e0 // FUNCTION: SHH 0x109e9220 // FUNCTION: SHH 0x109e9300 // FUNCTION: SHH 0x109e9320 // FUNCTION: SHH 0x109e9350 // FUNCTION: SHH 0x109e9370 // FUNCTION: SHH 0x109e93d0
SCRIPT_SEQUENCE(seq_Smog_R3_High_Front, char_script_Smog, "Smog_R3_High_Front", sq_idx_Smog_R3_High_Front) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_High_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_High_Front) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_High_Front, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_High_Front) short sq_idx_Smog_R3_High_Front_Up; // FUNCTION: SHH 0x109e9400 // FUNCTION: SHH 0x109e9450 // FUNCTION: SHH 0x109e9490 // FUNCTION: SHH 0x109e9570 // FUNCTION: SHH 0x109e9590 // FUNCTION: SHH 0x109e95c0 // FUNCTION: SHH 0x109e95e0 // FUNCTION: SHH 0x109e9640
SCRIPT_SEQUENCE(seq_Smog_R3_High_Front_Up, char_script_Smog, "Smog_R3_High_Front_Up", sq_idx_Smog_R3_High_Front_Up) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_High_Front_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_HighFU"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_High_Front_Up) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Up, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Up, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Up, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Up, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_High_Front_Up, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_High_Front_Up) // FUNCTION: SHH 0x109e9670 // FUNCTION: SHH 0x109e96c0 // FUNCTION: SHH 0x109e9700 // FUNCTION: SHH 0x109e97e0 // FUNCTION: SHH 0x109e9800 // FUNCTION: SHH 0x109e9830 // FUNCTION: SHH 0x109e9850 // FUNCTION: SHH 0x109e98b0
short sq_idx_Smog_R3_High_Front_Down;
SCRIPT_SEQUENCE(seq_Smog_R3_High_Front_Down, char_script_Smog, "Smog_R3_High_Front_Down", sq_idx_Smog_R3_High_Front_Down) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_High_Front_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_HighFDnoTrans"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_High_Front_Down) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Down, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Down, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Down, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Down, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_High_Front_Down, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_High_Front_Down) short sq_idx_Smog_R3_High_Front_Left; // FUNCTION: SHH 0x109e98e0 // FUNCTION: SHH 0x109e9930 // FUNCTION: SHH 0x109e9970 // FUNCTION: SHH 0x109e9a50 // FUNCTION: SHH 0x109e9a70 // FUNCTION: SHH 0x109e9aa0 // FUNCTION: SHH 0x109e9ac0 // FUNCTION: SHH 0x109e9b20
SCRIPT_SEQUENCE(seq_Smog_R3_High_Front_Left, char_script_Smog, "Smog_R3_High_Front_Left", sq_idx_Smog_R3_High_Front_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_High_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_High_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_High_Front_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_High_Front_Left) short sq_idx_Smog_R3_High_Front_Right; // FUNCTION: SHH 0x109e9b50 // FUNCTION: SHH 0x109e9ba0 // FUNCTION: SHH 0x109e9be0 // FUNCTION: SHH 0x109e9cc0 // FUNCTION: SHH 0x109e9ce0 // FUNCTION: SHH 0x109e9d10 // FUNCTION: SHH 0x109e9d30 // FUNCTION: SHH 0x109e9d90
SCRIPT_SEQUENCE(seq_Smog_R3_High_Front_Right, char_script_Smog, "Smog_R3_High_Front_Right", sq_idx_Smog_R3_High_Front_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_High_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_High_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_High_Front_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_High_Front_Right) short sq_idx_Smog_R3_High_Left; // FUNCTION: SHH 0x109e9dc0 // FUNCTION: SHH 0x109e9e10 // FUNCTION: SHH 0x109e9e50 // FUNCTION: SHH 0x109e9f30 // FUNCTION: SHH 0x109e9f50 // FUNCTION: SHH 0x109e9f80 // FUNCTION: SHH 0x109e9fa0 // FUNCTION: SHH 0x109ea000
SCRIPT_SEQUENCE(seq_Smog_R3_High_Left, char_script_Smog, "Smog_R3_High_Left", sq_idx_Smog_R3_High_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_High_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_High_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_High_Left) short sq_idx_Smog_R3_High_Right; // FUNCTION: SHH 0x109ea030 // FUNCTION: SHH 0x109ea080 // FUNCTION: SHH 0x109ea0c0 // FUNCTION: SHH 0x109ea1a0 // FUNCTION: SHH 0x109ea1c0 // FUNCTION: SHH 0x109ea1f0 // FUNCTION: SHH 0x109ea210 // FUNCTION: SHH 0x109ea270
SCRIPT_SEQUENCE(seq_Smog_R3_High_Right, char_script_Smog, "Smog_R3_High_Right", sq_idx_Smog_R3_High_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_High_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_High_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_High_Right) // FUNCTION: SHH 0x109ea2a0 // FUNCTION: SHH 0x109ea2f0 // FUNCTION: SHH 0x109ea330 // FUNCTION: SHH 0x109ea410 // FUNCTION: SHH 0x109ea430 // FUNCTION: SHH 0x109ea460 // FUNCTION: SHH 0x109ea480 // FUNCTION: SHH 0x109ea4e0
short sq_idx_Smog_R3_Legs;
SCRIPT_SEQUENCE(seq_Smog_R3_Legs, char_script_Smog, "Smog_R3_Legs", sq_idx_Smog_R3_Legs) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_Legs) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_Legs"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_Legs) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Legs, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Legs, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Legs, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Legs, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_Legs, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_Legs) // FUNCTION: SHH 0x109ea510 // FUNCTION: SHH 0x109ea560 // FUNCTION: SHH 0x109ea5a0 // FUNCTION: SHH 0x109ea680 // FUNCTION: SHH 0x109ea6a0 // FUNCTION: SHH 0x109ea6d0 // FUNCTION: SHH 0x109ea6f0 // FUNCTION: SHH 0x109ea750
short sq_idx_Smog_R3_Mid_Back;
SCRIPT_SEQUENCE(seq_Smog_R3_Mid_Back, char_script_Smog, "Smog_R3_Mid_Back", sq_idx_Smog_R3_Mid_Back) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_Mid_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_MidB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_Mid_Back) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Back, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Back, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Back, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Back, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_Mid_Back, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_Mid_Back) short sq_idx_Smog_R3_Mid_Front; // FUNCTION: SHH 0x109ea780 // FUNCTION: SHH 0x109ea7d0 // FUNCTION: SHH 0x109ea810 // FUNCTION: SHH 0x109ea8f0 // FUNCTION: SHH 0x109ea910 // FUNCTION: SHH 0x109ea940 // FUNCTION: SHH 0x109ea960 // FUNCTION: SHH 0x109ea9c0
SCRIPT_SEQUENCE(seq_Smog_R3_Mid_Front, char_script_Smog, "Smog_R3_Mid_Front", sq_idx_Smog_R3_Mid_Front) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_Mid_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_MidF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_Mid_Front) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_Mid_Front, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_Mid_Front) short sq_idx_Smog_R3_Mid_Front_Left; // FUNCTION: SHH 0x109ea9f0 // FUNCTION: SHH 0x109eaa40 // FUNCTION: SHH 0x109eaa80 // FUNCTION: SHH 0x109eab60 // FUNCTION: SHH 0x109eab80 // FUNCTION: SHH 0x109eabb0 // FUNCTION: SHH 0x109eabd0 // FUNCTION: SHH 0x109eac30
SCRIPT_SEQUENCE(seq_Smog_R3_Mid_Front_Left, char_script_Smog, "Smog_R3_Mid_Front_Left", sq_idx_Smog_R3_Mid_Front_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_Mid_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_MidFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_Mid_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_Mid_Front_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_Mid_Front_Left) short sq_idx_Smog_R3_Mid_Front_Right; // FUNCTION: SHH 0x109eac60 // FUNCTION: SHH 0x109eacb0 // FUNCTION: SHH 0x109eacf0 // FUNCTION: SHH 0x109eadd0 // FUNCTION: SHH 0x109eadf0 // FUNCTION: SHH 0x109eae20 // FUNCTION: SHH 0x109eae40 // FUNCTION: SHH 0x109eaea0
SCRIPT_SEQUENCE(seq_Smog_R3_Mid_Front_Right, char_script_Smog, "Smog_R3_Mid_Front_Right", sq_idx_Smog_R3_Mid_Front_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_Mid_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_MidFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_Mid_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_Mid_Front_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_Mid_Front_Right) short sq_idx_Smog_R3_Mid_Left; // FUNCTION: SHH 0x109eaed0 // FUNCTION: SHH 0x109eaf20 // FUNCTION: SHH 0x109eaf60 // FUNCTION: SHH 0x109eb040 // FUNCTION: SHH 0x109eb060 // FUNCTION: SHH 0x109eb090 // FUNCTION: SHH 0x109eb0b0 // FUNCTION: SHH 0x109eb110
SCRIPT_SEQUENCE(seq_Smog_R3_Mid_Left, char_script_Smog, "Smog_R3_Mid_Left", sq_idx_Smog_R3_Mid_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_Mid_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_MidL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_Mid_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_Mid_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_Mid_Left) short sq_idx_Smog_R3_Mid_Right; // FUNCTION: SHH 0x109eb140 // FUNCTION: SHH 0x109eb190 // FUNCTION: SHH 0x109eb1d0 // FUNCTION: SHH 0x109eb2b0 // FUNCTION: SHH 0x109eb2d0 // FUNCTION: SHH 0x109eb300 // FUNCTION: SHH 0x109eb320 // FUNCTION: SHH 0x109eb380
SCRIPT_SEQUENCE(seq_Smog_R3_Mid_Right, char_script_Smog, "Smog_R3_Mid_Right", sq_idx_Smog_R3_Mid_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_Mid_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_MidR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_Mid_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_Mid_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_Mid_Right) // FUNCTION: SHH 0x109eb3b0 // FUNCTION: SHH 0x109eb400 // FUNCTION: SHH 0x109eb440 // FUNCTION: SHH 0x109eb520 // FUNCTION: SHH 0x109eb540 // FUNCTION: SHH 0x109eb570 // FUNCTION: SHH 0x109eb590 // FUNCTION: SHH 0x109eb5f0


// Knocked over by a hit from behind: falls forward, counts as lying face down from frame 45, and goes on to
// Smog_OnFront.
short sq_idx_Smog_R4_Back;
SCRIPT_SEQUENCE(seq_Smog_R4_Back, char_script_Smog, "Smog_R4_Back", sq_idx_Smog_R4_Back) // FUNCTION: SHH 0x109eb620

SCRIPT_SEQUENCE_INIT(seq_Smog_R4_Back) // FUNCTION: SHH 0x109eb670
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_R4_B";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_R4_Back) // FUNCTION: SHH 0x109eb6b0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Back, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109eb7f0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Back, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Smog_OnFront, 0, 10, false);) // FUNCTION: SHH 0x109eb810


	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Back, char_script_Smog, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x109eb840
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Back, char_script_Smog, TFrameRangeCondition condition(45, 45, 0), c.SetSqCat(17, true);) // FUNCTION: SHH 0x109eb860


	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Back, char_script_Smog, TFrameRangeCondition condition(46, -1, -1), ) // FUNCTION: SHH 0x109eb890
SCRIPT_SEQUENCE_TICK(seq_Smog_R4_Back, char_script_Smog) // FUNCTION: SHH 0x109eb8b0

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R4_Back)

// Knocked over by a hit from the front: falls on its back, counts as knocked down from frame 30, and goes on to
// Smog_OnBack.
short sq_idx_Smog_R4_Front;
SCRIPT_SEQUENCE(seq_Smog_R4_Front, char_script_Smog, "Smog_R4_Front", sq_idx_Smog_R4_Front) // FUNCTION: SHH 0x109eb8e0

SCRIPT_SEQUENCE_INIT(seq_Smog_R4_Front) // FUNCTION: SHH 0x109eb930
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_R4_F";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_R4_Front) // FUNCTION: SHH 0x109eb970
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Front, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ebab0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Front, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Smog_OnBack, 0, 10, false);) // FUNCTION: SHH 0x109ebad0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Front, char_script_Smog, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x109ebb00
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Front, char_script_Smog, TFrameRangeCondition condition(30, 30, 0), c.SetSqCat(14, true);) // FUNCTION: SHH 0x109ebb20


	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Front, char_script_Smog, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x109ebb50
SCRIPT_SEQUENCE_TICK(seq_Smog_R4_Front, char_script_Smog) // FUNCTION: SHH 0x109ebb70

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R4_Front)








// Looping reaction to a saw attack: keeps facing the attacker and is pushed back a little every seventh tick.
// Ends with a stagger as soon as the attacker stops attacking or is more than 65 units away.
short sq_idx_Smog_Saw_React;
SCRIPT_SEQUENCE(seq_Smog_Saw_React, char_script_Smog, "Smog_Saw_React", sq_idx_Smog_Saw_React) // FUNCTION: SHH 0x109ebba0

SCRIPT_SEQUENCE_INIT(seq_Smog_Saw_React) // FUNCTION: SHH 0x109ebbf0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_RSaw";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Saw_React) // FUNCTION: SHH 0x109ebc40
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Saw_React, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ebcc0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Saw_React, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), if ((c.Sequence_GetTick(0) % 7) == 1) { c.Phys_Nudge(0.0f, 0.0f, -2.5f); }) // FUNCTION: SHH 0x109ebce0


SCRIPT_SEQUENCE_TICK(seq_Smog_Saw_React, char_script_Smog) // FUNCTION: SHH 0x109ebd30
	if (!(c.Health_GetPoints() > 0.0f)) { c.BlendFromCommittedState(-1, -1); } else { if (!c.Target_IsSqCat(_sqcat_attack, -1) || c.Target_DistanceBeyond(65.0f, c.stalkTarget)) { c.Blend(sq_idx_Smog_R2_High_Front_Up, 0, 10, false); } } if (c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }








SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Saw_React)



// Stunned idle loop. After 200 ticks the Smog gets 10 stun points back and returns to its normal state.
short sq_idx_Smog_Stunned;
SCRIPT_SEQUENCE(seq_Smog_Stunned, char_script_Smog, "Smog_Stunned", sq_idx_Smog_Stunned) // FUNCTION: SHH 0x109ebe00

SCRIPT_SEQUENCE_INIT(seq_Smog_Stunned) // FUNCTION: SHH 0x109ebe50
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Smog_Stunned_IdleBase";
	m_speed = 0.75f;


SCRIPT_SEQUENCE_EVENTS(seq_Smog_Stunned) // FUNCTION: SHH 0x109ebeb0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Stunned, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ebf50
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Stunned, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.iTimeSpentInSeq = 0;) // FUNCTION: SHH 0x109ebf70
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Stunned, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ebfa0
SCRIPT_SEQUENCE_TICK(seq_Smog_Stunned, char_script_Smog) // FUNCTION: SHH 0x109ebfc0
	c.iTimeSpentInSeq = c.iTimeSpentInSeq + 1;
	if (c.iTimeSpentInSeq > 200)
	{
		c.Stun_Change(10.0f);
		c.BlendFromCommittedState(-1, -1);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Stunned)








// Lies face down after a fall. Then it gets up with Smog_OnFront_Recover, or changes to the death sequence as
// soon as it has no health left.
short sq_idx_Smog_OnFront;
SCRIPT_SEQUENCE(seq_Smog_OnFront, char_script_Smog, "Smog_OnFront", sq_idx_Smog_OnFront) // FUNCTION: SHH 0x109ec030

SCRIPT_SEQUENCE_INIT(seq_Smog_OnFront) // FUNCTION: SHH 0x109ec080
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnFront_Idle1";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_OnFront) // FUNCTION: SHH 0x109ec0b0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ec150
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnFront; c.Blend(sq_idx_Smog_Death_OnFront, 0, 10, false); } else { c.Blend(sq_idx_Smog_OnFront_Recover, 0, 10, false); }) // FUNCTION: SHH 0x109ec170





	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront, char_script_Smog, TFrameRangeCondition condition(0, 100, -1), ) // FUNCTION: SHH 0x109ec1e0
SCRIPT_SEQUENCE_TICK(seq_Smog_OnFront, char_script_Smog) // FUNCTION: SHH 0x109ec200
	if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnFront; c.Blend(sq_idx_Smog_Death_OnFront, 0, 10, false); }


SCRIPT_SEQUENCE_INSTANCE(seq_Smog_OnFront)

// Lies on its back after a fall. Then it gets up with Smog_OnBack_Recover, or changes to the death sequence as
// soon as it has no health left.
short sq_idx_Smog_OnBack;
SCRIPT_SEQUENCE(seq_Smog_OnBack, char_script_Smog, "Smog_OnBack", sq_idx_Smog_OnBack) // FUNCTION: SHH 0x109ec260

SCRIPT_SEQUENCE_INIT(seq_Smog_OnBack) // FUNCTION: SHH 0x109ec2b0
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnBack_Idle1";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_OnBack) // FUNCTION: SHH 0x109ec2e0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ec380
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnBack; c.Blend(sq_idx_Smog_Death_OnBack, 0, 10, false); } else { c.Blend(sq_idx_Smog_OnBack_Recover, 0, 10, false); }) // FUNCTION: SHH 0x109ec3a0





	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ec410
SCRIPT_SEQUENCE_TICK(seq_Smog_OnBack, char_script_Smog) // FUNCTION: SHH 0x109ec430
	if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnBack; c.Blend(sq_idx_Smog_Death_OnBack, 0, 10, false); }


SCRIPT_SEQUENCE_INSTANCE(seq_Smog_OnBack)

// Second version of lying on the back, with another animation. Oddity: if the Smog dies in the middle of it, it
// changes to the face-down death sequence.
short sq_idx_Smog_OnBack_Variant;
SCRIPT_SEQUENCE(seq_Smog_OnBack_Variant, char_script_Smog, "Smog_OnBack_Variant", sq_idx_Smog_OnBack_Variant) // FUNCTION: SHH 0x109ec490

SCRIPT_SEQUENCE_INIT(seq_Smog_OnBack_Variant) // FUNCTION: SHH 0x109ec4e0
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnBack_Idle2";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_OnBack_Variant) // FUNCTION: SHH 0x109ec510
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_Variant, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ec5b0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_Variant, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnBack; c.Blend(sq_idx_Smog_Death_OnBack, 0, 10, false); } else { c.Blend(sq_idx_Smog_OnBack_Recover, 0, 10, false); }) // FUNCTION: SHH 0x109ec5d0





	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_Variant, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ec640
SCRIPT_SEQUENCE_TICK(seq_Smog_OnBack_Variant, char_script_Smog) // FUNCTION: SHH 0x109ec660
	if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnFront; c.Blend(sq_idx_Smog_Death_OnFront, 0, 10, false); }


SCRIPT_SEQUENCE_INSTANCE(seq_Smog_OnBack_Variant)



// Gets up from lying face down. From frame 135 it no longer counts as knocked down.
short sq_idx_Smog_OnFront_Recover;
SCRIPT_SEQUENCE(seq_Smog_OnFront_Recover, char_script_Smog, "Smog_OnFront_Recover", sq_idx_Smog_OnFront_Recover) // FUNCTION: SHH 0x109ec6c0

SCRIPT_SEQUENCE_INIT(seq_Smog_OnFront_Recover) // FUNCTION: SHH 0x109ec710
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnFront_GetUp";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_OnFront_Recover) // FUNCTION: SHH 0x109ec740
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_Recover, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ec880
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_Recover, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109ec8a0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_Recover, char_script_Smog, TFrameRangeCondition condition(0, 134, -1), ) // FUNCTION: SHH 0x109ec8d0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_Recover, char_script_Smog, TFrameRangeCondition condition(135, 135, 0), c.SetSqCat(17, false);) // FUNCTION: SHH 0x109ec8f0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_Recover, char_script_Smog, TFrameRangeCondition condition(136, -1, -1), ) // FUNCTION: SHH 0x109ec920
SCRIPT_SEQUENCE_TICK(seq_Smog_OnFront_Recover, char_script_Smog) // FUNCTION: SHH 0x109ec940

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_OnFront_Recover)


// Gets up from lying on its back. From frame 163 it no longer counts as knocked down.
short sq_idx_Smog_OnBack_Recover;
SCRIPT_SEQUENCE(seq_Smog_OnBack_Recover, char_script_Smog, "Smog_OnBack_Recover", sq_idx_Smog_OnBack_Recover) // FUNCTION: SHH 0x109ec970

SCRIPT_SEQUENCE_INIT(seq_Smog_OnBack_Recover) // FUNCTION: SHH 0x109ec9c0
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnBack_GetUp";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_OnBack_Recover) // FUNCTION: SHH 0x109ec9f0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_Recover, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ecb30
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_Recover, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109ecb50


	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_Recover, char_script_Smog, TFrameRangeCondition condition(0, 162, -1), ) // FUNCTION: SHH 0x109ecb80
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_Recover, char_script_Smog, TFrameRangeCondition condition(163, 163, 0), c.SetSqCat(14, false);) // FUNCTION: SHH 0x109ecba0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_Recover, char_script_Smog, TFrameRangeCondition condition(164, -1, -1), ) // FUNCTION: SHH 0x109ecbd0
SCRIPT_SEQUENCE_TICK(seq_Smog_OnBack_Recover, char_script_Smog) // FUNCTION: SHH 0x109ecbf0

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_OnBack_Recover)


// Faster way of getting up from the face-down position, used after a hit on the ground. At frame 85 it slows to
// normal speed, and stops counting as knocked down if at least one stun point is left.
short sq_idx_Smog_OnFront_RecoverFast;
SCRIPT_SEQUENCE(seq_Smog_OnFront_RecoverFast, char_script_Smog, "Smog_OnFront_RecoverFast", sq_idx_Smog_OnFront_RecoverFast) // FUNCTION: SHH 0x109ecc20

SCRIPT_SEQUENCE_INIT(seq_Smog_OnFront_RecoverFast) // FUNCTION: SHH 0x109ecc70
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnFront_GetUp";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_OnFront_RecoverFast) // FUNCTION: SHH 0x109eccb0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_RecoverFast, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ecdf0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_RecoverFast, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109ece10


	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_RecoverFast, char_script_Smog, TFrameRangeCondition condition(75, 84, -1), ) // FUNCTION: SHH 0x109ece40
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_RecoverFast, char_script_Smog, TFrameRangeCondition condition(85, 85, 0), if (c.Stun_GetCurrent() >= 1.0f) { c.SetSqCat(17, false); } c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109ece60







	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_RecoverFast, char_script_Smog, TFrameRangeCondition condition(86, -1, -1), ) // FUNCTION: SHH 0x109eceb0
SCRIPT_SEQUENCE_TICK(seq_Smog_OnFront_RecoverFast, char_script_Smog) // FUNCTION: SHH 0x109eced0

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_OnFront_RecoverFast)

// Faster way of getting up from the back, used after a hit on the ground. It changes at frame 85 in the same
// way as Smog_OnFront_RecoverFast.
short sq_idx_Smog_OnBack_RecoverFast;
SCRIPT_SEQUENCE(seq_Smog_OnBack_RecoverFast, char_script_Smog, "Smog_OnBack_RecoverFast", sq_idx_Smog_OnBack_RecoverFast) // FUNCTION: SHH 0x109ecf00

SCRIPT_SEQUENCE_INIT(seq_Smog_OnBack_RecoverFast) // FUNCTION: SHH 0x109ecf50
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnBack_GetUp";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_OnBack_RecoverFast) // FUNCTION: SHH 0x109ecf90
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_RecoverFast, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ed0d0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_RecoverFast, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109ed0f0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_RecoverFast, char_script_Smog, TFrameRangeCondition condition(75, 84, -1), ) // FUNCTION: SHH 0x109ed120
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_RecoverFast, char_script_Smog, TFrameRangeCondition condition(85, 85, 0), if (c.Stun_GetCurrent() >= 1.0f) { c.SetSqCat(14, false); } c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109ed140







	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_RecoverFast, char_script_Smog, TFrameRangeCondition condition(86, -1, -1), ) // FUNCTION: SHH 0x109ed190
SCRIPT_SEQUENCE_TICK(seq_Smog_OnBack_RecoverFast, char_script_Smog) // FUNCTION: SHH 0x109ed1b0

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_OnBack_RecoverFast)



// Hit reaction while lying face down. Leads to the fast get-up, or to the death sequence if no health is left.
short sq_idx_Smog_R_OnFront;
SCRIPT_SEQUENCE(seq_Smog_R_OnFront, char_script_Smog, "Smog_R_OnFront", sq_idx_Smog_R_OnFront) // FUNCTION: SHH 0x109ed1e0

SCRIPT_SEQUENCE_INIT(seq_Smog_R_OnFront) // FUNCTION: SHH 0x109ed230
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnFront_HitReaction_V1";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_R_OnFront) // FUNCTION: SHH 0x109ed280
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnFront, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ed320
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnFront, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnFront; c.Blend(sq_idx_Smog_Death_OnFront, 0, 10, false); } else { c.Blend(sq_idx_Smog_OnFront_RecoverFast, 0, 10, false); }) // FUNCTION: SHH 0x109ed340





	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnFront, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ed3b0
SCRIPT_SEQUENCE_TICK(seq_Smog_R_OnFront, char_script_Smog) // FUNCTION: SHH 0x109ed3d0

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R_OnFront)

// Hit reaction while lying on the back. Leads to the fast get-up, or to the death sequence if no health is
// left. On a dead Smog it sets the smoke to stop 100 ticks later.
short sq_idx_Smog_R_OnBack;
SCRIPT_SEQUENCE(seq_Smog_R_OnBack, char_script_Smog, "Smog_R_OnBack", sq_idx_Smog_R_OnBack) // FUNCTION: SHH 0x109ed400

SCRIPT_SEQUENCE_INIT(seq_Smog_R_OnBack) // FUNCTION: SHH 0x109ed450
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnBack_HitReaction_V1";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_R_OnBack) // FUNCTION: SHH 0x109ed4a0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnBack, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ed560
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnBack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!(c.Health_GetPoints() > 0.0f)) { c.tSmokeDeathShutoffTimer = 100; }) // FUNCTION: SHH 0x109ed580


	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnBack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnBack; c.Blend(sq_idx_Smog_Death_OnBack, 0, 10, false); } else { c.Blend(sq_idx_Smog_OnBack_RecoverFast, 0, 10, false); }) // FUNCTION: SHH 0x109ed5c0





	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnBack, char_script_Smog, TFrameRangeCondition condition(0, 65, -1), ) // FUNCTION: SHH 0x109ed630
SCRIPT_SEQUENCE_TICK(seq_Smog_R_OnBack, char_script_Smog) // FUNCTION: SHH 0x109ed650

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R_OnBack)

// Second version of the hit reaction on the back, with another animation. It leaves the smoke of a dead Smog
// alone.
short sq_idx_Smog_R_OnBack_Variant;
SCRIPT_SEQUENCE(seq_Smog_R_OnBack_Variant, char_script_Smog, "Smog_R_OnBack_Variant", sq_idx_Smog_R_OnBack_Variant) // FUNCTION: SHH 0x109ed680

SCRIPT_SEQUENCE_INIT(seq_Smog_R_OnBack_Variant) // FUNCTION: SHH 0x109ed6d0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnBack_HitReaction_V2";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_R_OnBack_Variant) // FUNCTION: SHH 0x109ed720
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnBack_Variant, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ed7c0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnBack_Variant, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnBack; c.Blend(sq_idx_Smog_Death_OnBack, 0, 10, false); } else { c.Blend(sq_idx_Smog_OnBack_RecoverFast, 0, 10, false); }) // FUNCTION: SHH 0x109ed7e0





	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnBack_Variant, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ed850
SCRIPT_SEQUENCE_TICK(seq_Smog_R_OnBack_Variant, char_script_Smog) // FUNCTION: SHH 0x109ed870

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R_OnBack_Variant)









// Dies lying face down and then holds the last frame. While it plays, no other death animation is chosen.
short sq_idx_Smog_Death_OnFront;
SCRIPT_SEQUENCE(seq_Smog_Death_OnFront, char_script_Smog, "Smog_Death_OnFront", sq_idx_Smog_Death_OnFront) // FUNCTION: SHH 0x109ed8a0

SCRIPT_SEQUENCE_INIT(seq_Smog_Death_OnFront) // FUNCTION: SHH 0x109ed8f0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnFront_Death";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Death_OnFront) // FUNCTION: SHH 0x109ed930
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnFront, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109eda10
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnFront, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109eda30
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnFront, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109eda50
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnFront, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x109eda70


	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnFront, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109edaa0
SCRIPT_SEQUENCE_TICK(seq_Smog_Death_OnFront, char_script_Smog) // FUNCTION: SHH 0x109edac0

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Death_OnFront)


// Dies lying on its back and then holds the last frame. While it plays, no other death animation is chosen.
short sq_idx_Smog_Death_OnBack;
SCRIPT_SEQUENCE(seq_Smog_Death_OnBack, char_script_Smog, "Smog_Death_OnBack", sq_idx_Smog_Death_OnBack) // FUNCTION: SHH 0x109edaf0

SCRIPT_SEQUENCE_INIT(seq_Smog_Death_OnBack) // FUNCTION: SHH 0x109edb40
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnBack_Death";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Death_OnBack) // FUNCTION: SHH 0x109edb80
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnBack, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109edc60
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnBack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109edc80
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnBack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109edca0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnBack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x109edcc0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnBack, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109edcf0
SCRIPT_SEQUENCE_TICK(seq_Smog_Death_OnBack, char_script_Smog) // FUNCTION: SHH 0x109edd10

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Death_OnBack)



// Dies and falls on its back. This is the Smog's default death animation.
short sq_idx_Smog_Death_FallBack;
SCRIPT_SEQUENCE(seq_Smog_Death_FallBack, char_script_Smog, "Smog_Death_FallBack", sq_idx_Smog_Death_FallBack) // FUNCTION: SHH 0x109edd40

SCRIPT_SEQUENCE_INIT(seq_Smog_Death_FallBack) // FUNCTION: SHH 0x109edd90
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "Smog_Death_FallBack";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Death_FallBack) // FUNCTION: SHH 0x109eddd0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_FallBack, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ede90
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_FallBack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109edeb0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_FallBack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109eded0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_FallBack, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109edef0
SCRIPT_SEQUENCE_TICK(seq_Smog_Death_FallBack, char_script_Smog) // FUNCTION: SHH 0x109edf10

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Death_FallBack)


// Dies and falls forward onto its face.
short sq_idx_Smog_Death_FallForward;
SCRIPT_SEQUENCE(seq_Smog_Death_FallForward, char_script_Smog, "Smog_Death_FallForward", sq_idx_Smog_Death_FallForward) // FUNCTION: SHH 0x109edf40

SCRIPT_SEQUENCE_INIT(seq_Smog_Death_FallForward) // FUNCTION: SHH 0x109edf90
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "Smog_Death_FallForward";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Death_FallForward) // FUNCTION: SHH 0x109edfd0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_FallForward, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ee090
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_FallForward, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109ee0b0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_FallForward, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109ee0d0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_FallForward, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ee0f0
SCRIPT_SEQUENCE_TICK(seq_Smog_Death_FallForward, char_script_Smog) // FUNCTION: SHH 0x109ee110

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Death_FallForward)







// The Smog's side of the knife finisher: three knife wounds in the left lung, then death on its back. It is
// immune to other attacks while this plays.
short sq_idx_Alex_Finisher_Smog_Knife_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, "Alex_Finisher_Smog_Knife_GR", sq_idx_Alex_Finisher_Smog_Knife_GR) // FUNCTION: SHH 0x109ee140

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Smog_Knife_GR) // FUNCTION: SHH 0x109ee190
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "GR_ALX_Knife_SMG_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Smog_Knife_GR) // FUNCTION: SHH 0x109ee1f0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ee4c0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);

		c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x109ee4e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x109ee530


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);
		c.Blend(sq_idx_Smog_Death_OnBack, 0, 10, false);

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x109ee560
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TFrameRangeCondition condition(0, 56, -1), ) // FUNCTION: SHH 0x109ee5a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TFrameRangeCondition condition(57, 57, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("KnifeKillStart"), TIDStringLiteral("bind_LLung"));) // FUNCTION: SHH 0x109ee5c0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TFrameRangeCondition condition(58, 79, -1), ) // FUNCTION: SHH 0x109ee6b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TFrameRangeCondition condition(80, 80, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("KnifeKillHold"), TIDStringLiteral("bind_LLung"));) // FUNCTION: SHH 0x109ee6d0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TFrameRangeCondition condition(81, 99, -1), ) // FUNCTION: SHH 0x109ee7c0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TFrameRangeCondition condition(100, 100, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("KnifeKillFinish"), TIDStringLiteral("bind_LLung"));) // FUNCTION: SHH 0x109ee7e0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TFrameRangeCondition condition(101, -1, -1), ) // FUNCTION: SHH 0x109ee8d0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog) // FUNCTION: SHH 0x109ee8f0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Smog_Knife_GR)

// The Smog's side of the pipe finisher: three pipe wounds in the left lung, then death on its back. It is
// immune to other attacks while this plays.
short sq_idx_Alex_Finisher_Smog_Pipe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, "Alex_Finisher_Smog_Pipe_GR", sq_idx_Alex_Finisher_Smog_Pipe_GR) // FUNCTION: SHH 0x109ee920

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Smog_Pipe_GR) // FUNCTION: SHH 0x109ee970
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "GR_ALX_Pipe_SMG_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Smog_Pipe_GR) // FUNCTION: SHH 0x109ee9d0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109eeca0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);

		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x109eecc0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x109eed10


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);
		c.Blend(sq_idx_Smog_Death_OnBack, 0, 10, false);

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x109eed40
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TFrameRangeCondition condition(0, 46, -1), ) // FUNCTION: SHH 0x109eed80
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TFrameRangeCondition condition(47, 47, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("PipeKillStart"), TIDStringLiteral("bind_LLung"));) // FUNCTION: SHH 0x109eeda0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TFrameRangeCondition condition(48, 99, -1), ) // FUNCTION: SHH 0x109eee90
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TFrameRangeCondition condition(100, 100, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("PipeKillHold"), TIDStringLiteral("bind_LLung"));) // FUNCTION: SHH 0x109eeeb0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TFrameRangeCondition condition(101, 199, -1), ) // FUNCTION: SHH 0x109eefa0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TFrameRangeCondition condition(200, 200, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("PipeKillFinish"), TIDStringLiteral("bind_LLung"));) // FUNCTION: SHH 0x109eefc0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TFrameRangeCondition condition(201, -1, -1), ) // FUNCTION: SHH 0x109ef0b0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog) // FUNCTION: SHH 0x109ef0d0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Smog_Pipe_GR)

// The Smog's side of the axe finisher: two axe wounds in the left lung, then death on its back. It is immune to
// other attacks while this plays.
short sq_idx_Alex_Finisher_Smog_Axe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, "Alex_Finisher_Smog_Axe_GR", sq_idx_Alex_Finisher_Smog_Axe_GR) // FUNCTION: SHH 0x109ef100

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Smog_Axe_GR) // FUNCTION: SHH 0x109ef150
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "GR_ALX_Axe_SMG_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Smog_Axe_GR) // FUNCTION: SHH 0x109ef1b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ef3d0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);

		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x109ef3f0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x109ef440


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);
		c.Blend(sq_idx_Smog_Death_OnBack, 0, 10, false);

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x109ef470
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TFrameRangeCondition condition(0, 41, -1), ) // FUNCTION: SHH 0x109ef4b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TFrameRangeCondition condition(42, 42, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("AxeKillStart"), TIDStringLiteral("bind_LLung"));) // FUNCTION: SHH 0x109ef4d0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TFrameRangeCondition condition(43, 134, -1), ) // FUNCTION: SHH 0x109ef5c0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TFrameRangeCondition condition(135, 135, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("AxeKillFinish"), TIDStringLiteral("bind_LLung"));) // FUNCTION: SHH 0x109ef5e0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TFrameRangeCondition condition(136, -1, -1), ) // FUNCTION: SHH 0x109ef6d0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog) // FUNCTION: SHH 0x109ef6f0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Smog_Axe_GR)

// The Smog's side of the heavy saw attack: saw wounds in the spine from start to end. It is killed when the
// sequence ends, also when that happens early.
short sq_idx_Saw_HeavyEnder_Smog_GR;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Smog_GR, char_script_Smog, "Saw_HeavyEnder_Smog_GR", sq_idx_Saw_HeavyEnder_Smog_GR) // FUNCTION: SHH 0x109ef720

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Smog_GR) // FUNCTION: SHH 0x109ef770
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "gr_alx_saw_smg_heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Smog_GR) // FUNCTION: SHH 0x109ef7c0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GR, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ef8a0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.AI_GetTargetCharClass() == 1) { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Player_Start"), TIDStringLiteral("bind_spine2")); } else { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Start"), TIDStringLiteral("bind_spine2")); } c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x109ef8c0









	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_End"), TIDStringLiteral("bind_spine2")); c.Damage_Kill();) // FUNCTION: SHH 0x109efaa0



	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109efba0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GR, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109efbd0
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Smog_GR, char_script_Smog) // FUNCTION: SHH 0x109efbf0

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Smog_GR)
