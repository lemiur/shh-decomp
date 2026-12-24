// SHV_Needler_SeqReaction.cpp
#include "SHV_NeedlerCharacter.h"
#include "AutoGenCharSeq.h"
#include "AIBrain.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"





















































































































// Lightest reaction (R1) to a high hit from behind. The hit pushes the Needler and lowers its AI's confidence
// by 50. The R1 and R2 reactions below differ from it in the clip they play.
short sq_idx_NDL_R1_HighB;
SCRIPT_SEQUENCE(seq_NDL_R1_HighB, char_script_Needler, "NDL_R1_HighB", sq_idx_NDL_R1_HighB) SCRIPT_SEQUENCE_INIT(seq_NDL_R1_HighB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R1_NDL_HighB"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R1_HighB) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TFrameRangeCondition condition(0, 8, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TFrameRangeCondition condition(9, 9, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TLengthModCondition condition(5), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TFrameRangeCondition condition(10, 25, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TFrameRangeCondition condition(26, 26, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TFrameRangeCondition condition(27, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R1_HighB, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R1_HighB) short sq_idx_NDL_R1_HighF_D; // FUNCTION: SHH 0x10a09640 // FUNCTION: SHH 0x10a09690 // FUNCTION: SHH 0x10a096d0 // FUNCTION: SHH 0x10a09940 // FUNCTION: SHH 0x10a09960 // seqgen: functor statement // FUNCTION: SHH 0x10a099f0 // FUNCTION: SHH 0x10a09a10 // FUNCTION: SHH 0x10a09a40 // FUNCTION: SHH 0x10a09a60 // FUNCTION: SHH 0x10a09a80 // FUNCTION: SHH 0x10a09aa0 // FUNCTION: SHH 0x10a09ac0 // FUNCTION: SHH 0x10a09ae0 // FUNCTION: SHH 0x10a09b00 // FUNCTION: SHH 0x10a09b20 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_R1_HighF_D, char_script_Needler, "NDL_R1_HighF_D", sq_idx_NDL_R1_HighF_D) SCRIPT_SEQUENCE_INIT(seq_NDL_R1_HighF_D) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R1_NDL_HighF_D"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R1_HighF_D) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TFrameRangeCondition condition(3, 3, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TLengthModCondition condition(4), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TFrameRangeCondition condition(4, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R1_HighF_D, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R1_HighF_D) short sq_idx_NDL_R1_HighF_L; // FUNCTION: SHH 0x10a09ba0 // FUNCTION: SHH 0x10a09bf0 // FUNCTION: SHH 0x10a09c30 // FUNCTION: SHH 0x10a09ea0 // FUNCTION: SHH 0x10a09ec0 // seqgen: functor statement // FUNCTION: SHH 0x10a09f50 // FUNCTION: SHH 0x10a09f70 // FUNCTION: SHH 0x10a09fa0 // FUNCTION: SHH 0x10a09fc0 // FUNCTION: SHH 0x10a09fe0 // FUNCTION: SHH 0x10a0a000 // FUNCTION: SHH 0x10a0a020 // FUNCTION: SHH 0x10a0a040 // FUNCTION: SHH 0x10a0a060 // FUNCTION: SHH 0x10a0a080 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_R1_HighF_L, char_script_Needler, "NDL_R1_HighF_L", sq_idx_NDL_R1_HighF_L) SCRIPT_SEQUENCE_INIT(seq_NDL_R1_HighF_L) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R1_NDL_HighF_L"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R1_HighF_L) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TLengthModCondition condition(5), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R1_HighF_L, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R1_HighF_L) short sq_idx_NDL_R1_HighF_R; // FUNCTION: SHH 0x10a0a100 // FUNCTION: SHH 0x10a0a150 // FUNCTION: SHH 0x10a0a190 // FUNCTION: SHH 0x10a0a400 // FUNCTION: SHH 0x10a0a420 // seqgen: functor statement // FUNCTION: SHH 0x10a0a4b0 // FUNCTION: SHH 0x10a0a4d0 // FUNCTION: SHH 0x10a0a500 // FUNCTION: SHH 0x10a0a520 // FUNCTION: SHH 0x10a0a540 // FUNCTION: SHH 0x10a0a560 // FUNCTION: SHH 0x10a0a580 // FUNCTION: SHH 0x10a0a5a0 // FUNCTION: SHH 0x10a0a5c0 // FUNCTION: SHH 0x10a0a5e0 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_R1_HighF_R, char_script_Needler, "NDL_R1_HighF_R", sq_idx_NDL_R1_HighF_R) SCRIPT_SEQUENCE_INIT(seq_NDL_R1_HighF_R) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R1_NDL_HighF_R"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R1_HighF_R) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TLengthModCondition condition(5), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R1_HighF_R, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R1_HighF_R) short sq_idx_NDL_R1_HighF_U; // FUNCTION: SHH 0x10a0a660 // FUNCTION: SHH 0x10a0a6b0 // FUNCTION: SHH 0x10a0a6f0 // FUNCTION: SHH 0x10a0a960 // FUNCTION: SHH 0x10a0a980 // seqgen: functor statement // FUNCTION: SHH 0x10a0aa10 // FUNCTION: SHH 0x10a0aa30 // FUNCTION: SHH 0x10a0aa60 // FUNCTION: SHH 0x10a0aa80 // FUNCTION: SHH 0x10a0aaa0 // FUNCTION: SHH 0x10a0aac0 // FUNCTION: SHH 0x10a0aae0 // FUNCTION: SHH 0x10a0ab00 // FUNCTION: SHH 0x10a0ab20 // FUNCTION: SHH 0x10a0ab40 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_R1_HighF_U, char_script_Needler, "NDL_R1_HighF_U", sq_idx_NDL_R1_HighF_U) SCRIPT_SEQUENCE_INIT(seq_NDL_R1_HighF_U) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R1_NDL_HighF_U"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R1_HighF_U) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TLengthModCondition condition(5), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R1_HighF_U, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R1_HighF_U) // FUNCTION: SHH 0x10a0abc0 // FUNCTION: SHH 0x10a0ac10 // FUNCTION: SHH 0x10a0ac50 // FUNCTION: SHH 0x10a0aec0 // FUNCTION: SHH 0x10a0aee0 // seqgen: functor statement // FUNCTION: SHH 0x10a0af70 // FUNCTION: SHH 0x10a0af90 // FUNCTION: SHH 0x10a0afc0 // FUNCTION: SHH 0x10a0afe0 // FUNCTION: SHH 0x10a0b000 // FUNCTION: SHH 0x10a0b020 // FUNCTION: SHH 0x10a0b040 // FUNCTION: SHH 0x10a0b060 // FUNCTION: SHH 0x10a0b080 // FUNCTION: SHH 0x10a0b0a0 // seqgen: tick statement
short sq_idx_NDL_R2_HighF_D;
SCRIPT_SEQUENCE(seq_NDL_R2_HighF_D, char_script_Needler, "NDL_R2_HighF_D", sq_idx_NDL_R2_HighF_D) SCRIPT_SEQUENCE_INIT(seq_NDL_R2_HighF_D) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R2_NDL_HighF_D"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R2_HighF_D) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TLengthModCondition condition(5), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R2_HighF_D, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R2_HighF_D) short sq_idx_NDL_R2_HighF_L; // FUNCTION: SHH 0x10a0b120 // FUNCTION: SHH 0x10a0b170 // FUNCTION: SHH 0x10a0b1b0 // FUNCTION: SHH 0x10a0b420 // FUNCTION: SHH 0x10a0b440 // seqgen: functor statement // FUNCTION: SHH 0x10a0b4d0 // FUNCTION: SHH 0x10a0b4f0 // FUNCTION: SHH 0x10a0b520 // FUNCTION: SHH 0x10a0b540 // FUNCTION: SHH 0x10a0b560 // FUNCTION: SHH 0x10a0b580 // FUNCTION: SHH 0x10a0b5a0 // FUNCTION: SHH 0x10a0b5c0 // FUNCTION: SHH 0x10a0b5e0 // FUNCTION: SHH 0x10a0b600 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_R2_HighF_L, char_script_Needler, "NDL_R2_HighF_L", sq_idx_NDL_R2_HighF_L) SCRIPT_SEQUENCE_INIT(seq_NDL_R2_HighF_L) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R2_NDL_HighF_L"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R2_HighF_L) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TLengthModCondition condition(5), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R2_HighF_L, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R2_HighF_L) short sq_idx_NDL_R2_HighF_R; // FUNCTION: SHH 0x10a0b680 // FUNCTION: SHH 0x10a0b6d0 // FUNCTION: SHH 0x10a0b710 // FUNCTION: SHH 0x10a0b980 // FUNCTION: SHH 0x10a0b9a0 // seqgen: functor statement // FUNCTION: SHH 0x10a0ba30 // FUNCTION: SHH 0x10a0ba50 // FUNCTION: SHH 0x10a0ba80 // FUNCTION: SHH 0x10a0baa0 // FUNCTION: SHH 0x10a0bac0 // FUNCTION: SHH 0x10a0bae0 // FUNCTION: SHH 0x10a0bb00 // FUNCTION: SHH 0x10a0bb20 // FUNCTION: SHH 0x10a0bb40 // FUNCTION: SHH 0x10a0bb60 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_R2_HighF_R, char_script_Needler, "NDL_R2_HighF_R", sq_idx_NDL_R2_HighF_R) SCRIPT_SEQUENCE_INIT(seq_NDL_R2_HighF_R) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R2_NDL_HighF_R"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R2_HighF_R) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TLengthModCondition condition(5), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R2_HighF_R, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R2_HighF_R) short sq_idx_NDL_R2_HighF_U; // FUNCTION: SHH 0x10a0bbe0 // FUNCTION: SHH 0x10a0bc30 // FUNCTION: SHH 0x10a0bc70 // FUNCTION: SHH 0x10a0bee0 // FUNCTION: SHH 0x10a0bf00 // seqgen: functor statement // FUNCTION: SHH 0x10a0bf90 // FUNCTION: SHH 0x10a0bfb0 // FUNCTION: SHH 0x10a0bfe0 // FUNCTION: SHH 0x10a0c000 // FUNCTION: SHH 0x10a0c020 // FUNCTION: SHH 0x10a0c040 // FUNCTION: SHH 0x10a0c060 // FUNCTION: SHH 0x10a0c080 // FUNCTION: SHH 0x10a0c0a0 // FUNCTION: SHH 0x10a0c0c0 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_R2_HighF_U, char_script_Needler, "NDL_R2_HighF_U", sq_idx_NDL_R2_HighF_U) SCRIPT_SEQUENCE_INIT(seq_NDL_R2_HighF_U) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R2_NDL_HighF_U"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R2_HighF_U) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TLengthModCondition condition(5), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R2_HighF_U, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R2_HighF_U) // FUNCTION: SHH 0x10a0c140 // FUNCTION: SHH 0x10a0c190 // FUNCTION: SHH 0x10a0c1d0 // FUNCTION: SHH 0x10a0c440 // FUNCTION: SHH 0x10a0c460 // seqgen: functor statement // FUNCTION: SHH 0x10a0c4f0 // FUNCTION: SHH 0x10a0c510 // FUNCTION: SHH 0x10a0c540 // FUNCTION: SHH 0x10a0c560 // FUNCTION: SHH 0x10a0c580 // FUNCTION: SHH 0x10a0c5a0 // FUNCTION: SHH 0x10a0c5c0 // FUNCTION: SHH 0x10a0c5e0 // FUNCTION: SHH 0x10a0c600 // FUNCTION: SHH 0x10a0c620 // seqgen: tick statement
// Blocks a hit from the left and gains 35 confidence. After 2.5 seconds of reactions it strikes back.
short sq_idx_NDL_BlockL;
SCRIPT_SEQUENCE(seq_NDL_BlockL, char_script_Needler, "NDL_BlockL", sq_idx_NDL_BlockL) SCRIPT_SEQUENCE_INIT(seq_NDL_BlockL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NDL_BlockL"; m_speed = 1.25f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_BlockL) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (1) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TLengthModCondition condition(15), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_BlockL, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } if (c.Sequence_GetTick(0) > 18 && c.InReactionForAmountOfTime(2.5f)) { c.Blend(sq_idx_Needler_LegR_Swipe, 10, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_BlockL) short sq_idx_NDL_BlockR; // FUNCTION: SHH 0x10a0c6a0 // FUNCTION: SHH 0x10a0c6f0 // FUNCTION: SHH 0x10a0c730 // FUNCTION: SHH 0x10a0c9a0 // FUNCTION: SHH 0x10a0c9c0 // seqgen: functor statement // FUNCTION: SHH 0x10a0ca60 // FUNCTION: SHH 0x10a0ca80 // FUNCTION: SHH 0x10a0cab0 // FUNCTION: SHH 0x10a0cad0 // FUNCTION: SHH 0x10a0caf0 // FUNCTION: SHH 0x10a0cb10 // FUNCTION: SHH 0x10a0cb30 // FUNCTION: SHH 0x10a0cb50 // FUNCTION: SHH 0x10a0cb70 // FUNCTION: SHH 0x10a0cb90 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_BlockR, char_script_Needler, "NDL_BlockR", sq_idx_NDL_BlockR) SCRIPT_SEQUENCE_INIT(seq_NDL_BlockR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NDL_BlockR"; m_speed = 1.25f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_BlockR) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (1) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TLengthModCondition condition(15), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_BlockR, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } if (c.Sequence_GetTick(0) > 18 && c.InReactionForAmountOfTime(2.5f)) { c.Blend(sq_idx_Needler_LegR_Swipe, 10, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_BlockR) short sq_idx_NDL_BlockF; // FUNCTION: SHH 0x10a0cc50 // FUNCTION: SHH 0x10a0cca0 // FUNCTION: SHH 0x10a0cce0 // FUNCTION: SHH 0x10a0cf50 // FUNCTION: SHH 0x10a0cf70 // seqgen: functor statement // FUNCTION: SHH 0x10a0d010 // FUNCTION: SHH 0x10a0d030 // FUNCTION: SHH 0x10a0d060 // FUNCTION: SHH 0x10a0d080 // FUNCTION: SHH 0x10a0d0a0 // FUNCTION: SHH 0x10a0d0c0 // FUNCTION: SHH 0x10a0d0e0 // FUNCTION: SHH 0x10a0d100 // FUNCTION: SHH 0x10a0d120 // FUNCTION: SHH 0x10a0d140 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_BlockF, char_script_Needler, "NDL_BlockF", sq_idx_NDL_BlockF) SCRIPT_SEQUENCE_INIT(seq_NDL_BlockF) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NDL_BlockF"; m_speed = 1.25f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_BlockF) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockF, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockF, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (1) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockF, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockF, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockF, char_script_Needler, TFrameRangeCondition condition(0, 37, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_BlockF, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } if (c.Sequence_GetTick(0) > 18 && c.InReactionForAmountOfTime(2.5f)) { c.Blend(sq_idx_Needler_LegR_Swipe, 10, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_BlockF) // FUNCTION: SHH 0x10a0d200 // FUNCTION: SHH 0x10a0d250 // FUNCTION: SHH 0x10a0d290 // FUNCTION: SHH 0x10a0d370 // FUNCTION: SHH 0x10a0d390 // seqgen: functor statement // FUNCTION: SHH 0x10a0d430 // FUNCTION: SHH 0x10a0d450 // FUNCTION: SHH 0x10a0d480 // FUNCTION: SHH 0x10a0d4a0 // seqgen: tick statement
// Reaction (R2) to a high hit from behind. Like R1_HighB, but with a clip that plays at normal speed.
short sq_idx_NDL_R2_HighB;
SCRIPT_SEQUENCE(seq_NDL_R2_HighB, char_script_Needler, "NDL_R2_HighB", sq_idx_NDL_R2_HighB) SCRIPT_SEQUENCE_INIT(seq_NDL_R2_HighB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R2_NDL_HighB_D"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R2_HighB) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TFrameRangeCondition condition(0, 5, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TFrameRangeCondition condition(6, 6, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TLengthModCondition condition(10), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TFrameRangeCondition condition(7, 16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TFrameRangeCondition condition(17, 17, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TFrameRangeCondition condition(18, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R2_HighB, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R2_HighB) short sq_idx_NDL_R3_HighF_D; // FUNCTION: SHH 0x10a0d560 // FUNCTION: SHH 0x10a0d5b0 // FUNCTION: SHH 0x10a0d5f0 // FUNCTION: SHH 0x10a0d860 // FUNCTION: SHH 0x10a0d880 // seqgen: functor statement // FUNCTION: SHH 0x10a0d910 // FUNCTION: SHH 0x10a0d930 // FUNCTION: SHH 0x10a0d960 // FUNCTION: SHH 0x10a0d980 // FUNCTION: SHH 0x10a0d9a0 // FUNCTION: SHH 0x10a0d9c0 // FUNCTION: SHH 0x10a0d9e0 // FUNCTION: SHH 0x10a0da00 // FUNCTION: SHH 0x10a0da20 // FUNCTION: SHH 0x10a0da40 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_R3_HighF_D, char_script_Needler, "NDL_R3_HighF_D", sq_idx_NDL_R3_HighF_D) SCRIPT_SEQUENCE_INIT(seq_NDL_R3_HighF_D) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R3_NDL_HighF_D"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R3_HighF_D) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TFrameRangeCondition condition(3, 3, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TLengthModCondition condition(4), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TFrameRangeCondition condition(4, 13, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TFrameRangeCondition condition(14, 14, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TFrameRangeCondition condition(15, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R3_HighF_D, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R3_HighF_D) short sq_idx_NDL_R3_HighF_L; // FUNCTION: SHH 0x10a0dac0 // FUNCTION: SHH 0x10a0db10 // FUNCTION: SHH 0x10a0db50 // FUNCTION: SHH 0x10a0ddc0 // FUNCTION: SHH 0x10a0dde0 // seqgen: functor statement // FUNCTION: SHH 0x10a0de70 // FUNCTION: SHH 0x10a0de90 // FUNCTION: SHH 0x10a0dec0 // FUNCTION: SHH 0x10a0dee0 // FUNCTION: SHH 0x10a0df00 // FUNCTION: SHH 0x10a0df20 // FUNCTION: SHH 0x10a0df40 // FUNCTION: SHH 0x10a0df60 // FUNCTION: SHH 0x10a0df80 // FUNCTION: SHH 0x10a0dfa0 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_R3_HighF_L, char_script_Needler, "NDL_R3_HighF_L", sq_idx_NDL_R3_HighF_L) SCRIPT_SEQUENCE_INIT(seq_NDL_R3_HighF_L) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R3_NDL_HighF_L"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R3_HighF_L) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TFrameRangeCondition condition(0, 12, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TFrameRangeCondition condition(13, 13, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TLengthModCondition condition(30), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TFrameRangeCondition condition(14, 50, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TFrameRangeCondition condition(51, 51, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TFrameRangeCondition condition(52, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R3_HighF_L, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R3_HighF_L) short sq_idx_NDL_R3_HighF_R; // FUNCTION: SHH 0x10a0e020 // FUNCTION: SHH 0x10a0e070 // FUNCTION: SHH 0x10a0e0b0 // FUNCTION: SHH 0x10a0e320 // FUNCTION: SHH 0x10a0e340 // seqgen: functor statement // FUNCTION: SHH 0x10a0e3d0 // FUNCTION: SHH 0x10a0e3f0 // FUNCTION: SHH 0x10a0e420 // FUNCTION: SHH 0x10a0e440 // FUNCTION: SHH 0x10a0e460 // FUNCTION: SHH 0x10a0e480 // FUNCTION: SHH 0x10a0e4a0 // FUNCTION: SHH 0x10a0e4c0 // FUNCTION: SHH 0x10a0e4e0 // FUNCTION: SHH 0x10a0e500 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_R3_HighF_R, char_script_Needler, "NDL_R3_HighF_R", sq_idx_NDL_R3_HighF_R) SCRIPT_SEQUENCE_INIT(seq_NDL_R3_HighF_R) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R3_NDL_HighF_R"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R3_HighF_R) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TFrameRangeCondition condition(0, 12, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TFrameRangeCondition condition(13, 13, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TLengthModCondition condition(30), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TFrameRangeCondition condition(14, 50, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TFrameRangeCondition condition(51, 51, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TFrameRangeCondition condition(52, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R3_HighF_R, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R3_HighF_R) short sq_idx_NDL_R3_HighF_U; // FUNCTION: SHH 0x10a0e580 // FUNCTION: SHH 0x10a0e5d0 // FUNCTION: SHH 0x10a0e610 // FUNCTION: SHH 0x10a0e880 // FUNCTION: SHH 0x10a0e8a0 // seqgen: functor statement // FUNCTION: SHH 0x10a0e930 // FUNCTION: SHH 0x10a0e950 // FUNCTION: SHH 0x10a0e980 // FUNCTION: SHH 0x10a0e9a0 // FUNCTION: SHH 0x10a0e9c0 // FUNCTION: SHH 0x10a0e9e0 // FUNCTION: SHH 0x10a0ea00 // FUNCTION: SHH 0x10a0ea20 // FUNCTION: SHH 0x10a0ea40 // FUNCTION: SHH 0x10a0ea60 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_R3_HighF_U, char_script_Needler, "NDL_R3_HighF_U", sq_idx_NDL_R3_HighF_U) SCRIPT_SEQUENCE_INIT(seq_NDL_R3_HighF_U) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R3_NDL_HighF_U"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R3_HighF_U) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R3_HighF_U, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R3_HighF_U) short sq_idx_NDL_R3_HighF_D_Stun; // FUNCTION: SHH 0x10a0eae0 // FUNCTION: SHH 0x10a0eb30 // FUNCTION: SHH 0x10a0eb70 // FUNCTION: SHH 0x10a0ec50 // FUNCTION: SHH 0x10a0ec70 // seqgen: functor statement // FUNCTION: SHH 0x10a0ed00 // FUNCTION: SHH 0x10a0ed20 // FUNCTION: SHH 0x10a0ed50 // FUNCTION: SHH 0x10a0ed70 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_R3_HighF_D_Stun, char_script_Needler, "NDL_R3_HighF_D_Stun", sq_idx_NDL_R3_HighF_D_Stun) SCRIPT_SEQUENCE_INIT(seq_NDL_R3_HighF_D_Stun) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R3_NDL_HighF_D"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R3_HighF_D_Stun) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TFrameRangeCondition condition(3, 3, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TLengthModCondition condition(4), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TFrameRangeCondition condition(4, 13, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TFrameRangeCondition condition(14, 14, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TFrameRangeCondition condition(15, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R3_HighF_D_Stun, char_script_Needler) c.tTicksSpentInSeq++; if (1 && c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 44) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R3_HighF_D_Stun) short sq_idx_NDL_R3_HighF_L_Stun; // FUNCTION: SHH 0x10a0edf0 // FUNCTION: SHH 0x10a0ee40 // FUNCTION: SHH 0x10a0ee80 // FUNCTION: SHH 0x10a0f0f0 // FUNCTION: SHH 0x10a0f110 // seqgen: functor statement // FUNCTION: SHH 0x10a0f1a0 // FUNCTION: SHH 0x10a0f1c0 // FUNCTION: SHH 0x10a0f1f0 // FUNCTION: SHH 0x10a0f210 // FUNCTION: SHH 0x10a0f230 // FUNCTION: SHH 0x10a0f250 // FUNCTION: SHH 0x10a0f270 // FUNCTION: SHH 0x10a0f290 // FUNCTION: SHH 0x10a0f2b0 // FUNCTION: SHH 0x10a0f2d0
SCRIPT_SEQUENCE(seq_NDL_R3_HighF_L_Stun, char_script_Needler, "NDL_R3_HighF_L_Stun", sq_idx_NDL_R3_HighF_L_Stun) SCRIPT_SEQUENCE_INIT(seq_NDL_R3_HighF_L_Stun) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R3_NDL_HighF_L"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R3_HighF_L_Stun) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TFrameRangeCondition condition(0, 12, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TFrameRangeCondition condition(13, 13, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TLengthModCondition condition(30), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TFrameRangeCondition condition(14, 50, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TFrameRangeCondition condition(51, 51, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TFrameRangeCondition condition(52, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R3_HighF_L_Stun, char_script_Needler) c.tTicksSpentInSeq++; if (1 && c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 35) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R3_HighF_L_Stun) short sq_idx_NDL_R3_HighF_R_Stun; // FUNCTION: SHH 0x10a0f350 // FUNCTION: SHH 0x10a0f3a0 // FUNCTION: SHH 0x10a0f3e0 // FUNCTION: SHH 0x10a0f650 // FUNCTION: SHH 0x10a0f670 // seqgen: functor statement // FUNCTION: SHH 0x10a0f700 // FUNCTION: SHH 0x10a0f720 // FUNCTION: SHH 0x10a0f750 // FUNCTION: SHH 0x10a0f770 // FUNCTION: SHH 0x10a0f790 // FUNCTION: SHH 0x10a0f7b0 // FUNCTION: SHH 0x10a0f7d0 // FUNCTION: SHH 0x10a0f7f0 // FUNCTION: SHH 0x10a0f810 // FUNCTION: SHH 0x10a0f830
SCRIPT_SEQUENCE(seq_NDL_R3_HighF_R_Stun, char_script_Needler, "NDL_R3_HighF_R_Stun", sq_idx_NDL_R3_HighF_R_Stun) SCRIPT_SEQUENCE_INIT(seq_NDL_R3_HighF_R_Stun) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R3_NDL_HighF_R"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R3_HighF_R_Stun) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TFrameRangeCondition condition(0, 12, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TFrameRangeCondition condition(13, 13, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TLengthModCondition condition(30), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TFrameRangeCondition condition(14, 50, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TFrameRangeCondition condition(51, 51, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TFrameRangeCondition condition(52, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R3_HighF_R_Stun, char_script_Needler) c.tTicksSpentInSeq++; if (1 && c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 35) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R3_HighF_R_Stun) short sq_idx_NDL_R3_HighF_U_Stun; // FUNCTION: SHH 0x10a0f8b0 // FUNCTION: SHH 0x10a0f900 // FUNCTION: SHH 0x10a0f940 // FUNCTION: SHH 0x10a0fbb0 // FUNCTION: SHH 0x10a0fbd0 // seqgen: functor statement // FUNCTION: SHH 0x10a0fc60 // FUNCTION: SHH 0x10a0fc80 // FUNCTION: SHH 0x10a0fcb0 // FUNCTION: SHH 0x10a0fcd0 // FUNCTION: SHH 0x10a0fcf0 // FUNCTION: SHH 0x10a0fd10 // FUNCTION: SHH 0x10a0fd30 // FUNCTION: SHH 0x10a0fd50 // FUNCTION: SHH 0x10a0fd70 // FUNCTION: SHH 0x10a0fd90
SCRIPT_SEQUENCE(seq_NDL_R3_HighF_U_Stun, char_script_Needler, "NDL_R3_HighF_U_Stun", sq_idx_NDL_R3_HighF_U_Stun) SCRIPT_SEQUENCE_INIT(seq_NDL_R3_HighF_U_Stun) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R3_NDL_HighF_U"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R3_HighF_U_Stun) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U_Stun, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U_Stun, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R3_HighF_U_Stun, char_script_Needler) c.tTicksSpentInSeq++; if (1 && c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 32) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R3_HighF_U_Stun) // FUNCTION: SHH 0x10a0fe10 // FUNCTION: SHH 0x10a0fe60 // FUNCTION: SHH 0x10a0fea0 // FUNCTION: SHH 0x10a0ff80 // FUNCTION: SHH 0x10a0ffa0 // seqgen: functor statement // FUNCTION: SHH 0x10a10030 // FUNCTION: SHH 0x10a10050 // FUNCTION: SHH 0x10a10080 // FUNCTION: SHH 0x10a100a0
short sq_idx_NDL_R4_HighB;
SCRIPT_SEQUENCE(seq_NDL_R4_HighB, char_script_Needler, "NDL_R4_HighB", sq_idx_NDL_R4_HighB) SCRIPT_SEQUENCE_INIT(seq_NDL_R4_HighB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R4_NDL_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R4_HighB) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_OnFront_Loop, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TLengthModCondition condition(15), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R4_HighB, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R4_HighB) short sq_idx_NDL_R4_HighF_D; // FUNCTION: SHH 0x10a10120 // FUNCTION: SHH 0x10a10170 // FUNCTION: SHH 0x10a101b0 // FUNCTION: SHH 0x10a10420 // FUNCTION: SHH 0x10a10440 // seqgen: functor statement // FUNCTION: SHH 0x10a104d0 // FUNCTION: SHH 0x10a104f0 // FUNCTION: SHH 0x10a10520 // FUNCTION: SHH 0x10a10540 // FUNCTION: SHH 0x10a10560 // FUNCTION: SHH 0x10a10580 // FUNCTION: SHH 0x10a105a0 // FUNCTION: SHH 0x10a105c0 // FUNCTION: SHH 0x10a105e0 // FUNCTION: SHH 0x10a10600 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_R4_HighF_D, char_script_Needler, "NDL_R4_HighF_D", sq_idx_NDL_R4_HighF_D) SCRIPT_SEQUENCE_INIT(seq_NDL_R4_HighF_D) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R4_NDL_HighF_D"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R4_HighF_D) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_OnBack_Loop, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TLengthModCondition condition(15), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R4_HighF_D, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R4_HighF_D) short sq_idx_NDL_R4_HighL; // FUNCTION: SHH 0x10a10680 // FUNCTION: SHH 0x10a106d0 // FUNCTION: SHH 0x10a10710 // FUNCTION: SHH 0x10a10980 // FUNCTION: SHH 0x10a109a0 // seqgen: functor statement // FUNCTION: SHH 0x10a10a30 // FUNCTION: SHH 0x10a10a50 // FUNCTION: SHH 0x10a10a80 // FUNCTION: SHH 0x10a10aa0 // FUNCTION: SHH 0x10a10ac0 // FUNCTION: SHH 0x10a10ae0 // FUNCTION: SHH 0x10a10b00 // FUNCTION: SHH 0x10a10b20 // FUNCTION: SHH 0x10a10b40 // FUNCTION: SHH 0x10a10b60 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_R4_HighL, char_script_Needler, "NDL_R4_HighL", sq_idx_NDL_R4_HighL) SCRIPT_SEQUENCE_INIT(seq_NDL_R4_HighL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R4_NDL_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R4_HighL) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_OnBack_Loop, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TLengthModCondition condition(15), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R4_HighL, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R4_HighL) short sq_idx_NDL_R4_HighR; // FUNCTION: SHH 0x10a10be0 // FUNCTION: SHH 0x10a10c30 // FUNCTION: SHH 0x10a10c70 // FUNCTION: SHH 0x10a10ee0 // FUNCTION: SHH 0x10a10f00 // seqgen: functor statement // FUNCTION: SHH 0x10a10f90 // FUNCTION: SHH 0x10a10fb0 // FUNCTION: SHH 0x10a10fe0 // FUNCTION: SHH 0x10a11000 // FUNCTION: SHH 0x10a11020 // FUNCTION: SHH 0x10a11040 // FUNCTION: SHH 0x10a11060 // FUNCTION: SHH 0x10a11080 // FUNCTION: SHH 0x10a110a0 // FUNCTION: SHH 0x10a110c0 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_R4_HighR, char_script_Needler, "NDL_R4_HighR", sq_idx_NDL_R4_HighR) SCRIPT_SEQUENCE_INIT(seq_NDL_R4_HighR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R4_NDL_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R4_HighR) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_OnBack_Loop, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TLengthModCondition condition(15), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R4_HighR, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R4_HighR) short sq_idx_NDL_R4_HighF_U; // FUNCTION: SHH 0x10a11140 // FUNCTION: SHH 0x10a11190 // FUNCTION: SHH 0x10a111d0 // FUNCTION: SHH 0x10a11440 // FUNCTION: SHH 0x10a11460 // seqgen: functor statement // FUNCTION: SHH 0x10a114f0 // FUNCTION: SHH 0x10a11510 // FUNCTION: SHH 0x10a11540 // FUNCTION: SHH 0x10a11560 // FUNCTION: SHH 0x10a11580 // FUNCTION: SHH 0x10a115a0 // FUNCTION: SHH 0x10a115c0 // FUNCTION: SHH 0x10a115e0 // FUNCTION: SHH 0x10a11600 // FUNCTION: SHH 0x10a11620 // seqgen: tick statement
SCRIPT_SEQUENCE(seq_NDL_R4_HighF_U, char_script_Needler, "NDL_R4_HighF_U", sq_idx_NDL_R4_HighF_U) SCRIPT_SEQUENCE_INIT(seq_NDL_R4_HighF_U) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R4_NDL_HighF_U"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R4_HighF_U) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_OnFront_Loop, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TLengthModCondition condition(15), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R4_HighF_U, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R4_HighF_U) // FUNCTION: SHH 0x10a116a0 // FUNCTION: SHH 0x10a116f0 // FUNCTION: SHH 0x10a11730 // FUNCTION: SHH 0x10a119a0 // FUNCTION: SHH 0x10a119c0 // seqgen: functor statement // FUNCTION: SHH 0x10a11a50 // FUNCTION: SHH 0x10a11a70 // FUNCTION: SHH 0x10a11aa0 // FUNCTION: SHH 0x10a11ac0 // FUNCTION: SHH 0x10a11ae0 // FUNCTION: SHH 0x10a11b00 // FUNCTION: SHH 0x10a11b20 // FUNCTION: SHH 0x10a11b40 // FUNCTION: SHH 0x10a11b60 // FUNCTION: SHH 0x10a11b80 // seqgen: tick statement



// Reaction to a hit while on the ceiling. Reuses the ceiling landing clip, without moving the Needler.
short sq_idx_NDL_Ceil_React;
SCRIPT_SEQUENCE(seq_NDL_Ceil_React, char_script_Needler, "NDL_Ceil_React", sq_idx_NDL_Ceil_React) // FUNCTION: SHH 0x10a11c00

SCRIPT_SEQUENCE_INIT(seq_NDL_Ceil_React) // FUNCTION: SHH 0x10a11c50
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_ceilingimpact_high";

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Ceil_React) // FUNCTION: SHH 0x10a11c90
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_React, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a11d70
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10a11d90


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a11dc0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a11df0



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_React, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a11e20
SCRIPT_SEQUENCE_TICK(seq_NDL_Ceil_React, char_script_Needler) // FUNCTION: SHH 0x10a11e40

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Ceil_React)








// Alex's knife finisher seen from the Needler's side. It gets a wound at three points of the clip and is immune
// to other damage until frame 176, where it takes 999 points of damage.
short sq_idx_GR_NDL_Knife_Finish;
SCRIPT_SEQUENCE(seq_GR_NDL_Knife_Finish, char_script_Needler, "GR_NDL_Knife_Finish", sq_idx_GR_NDL_Knife_Finish) // FUNCTION: SHH 0x10a11e70

SCRIPT_SEQUENCE_INIT(seq_GR_NDL_Knife_Finish) // FUNCTION: SHH 0x10a11ec0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALXNDL_Knife_Finish";
SCRIPT_SEQUENCE_EVENTS(seq_GR_NDL_Knife_Finish) // FUNCTION: SHH 0x10a11f00
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a12250
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle); c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f); c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a12270




	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a122f0


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(0, 38, -1), ) // FUNCTION: SHH 0x10a12320
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(39, 39, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0xf000, TIDStringLiteral("KnifeKillStart"), TIDStringLiteral("bind_spine2"));) // FUNCTION: SHH 0x10a12340

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(40, 49, -1), ) // FUNCTION: SHH 0x10a12430
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(50, 50, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0xf000, TIDStringLiteral("KnifeKillHold"), TIDStringLiteral("bind_spine2"));) // FUNCTION: SHH 0x10a12450

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(51, 129, -1), ) // FUNCTION: SHH 0x10a12540
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(130, 130, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0xf000, TIDStringLiteral("KnifeKillFinish"), TIDStringLiteral("bind_spine2"));) // FUNCTION: SHH 0x10a12560

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(131, 175, -1), ) // FUNCTION: SHH 0x10a12650
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(176, 176, 0),
		c.ClearImmunity(0);
		c.Damage(999.0f, 0);) SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(177, -1, -1), ) // FUNCTION: SHH 0x10a12670 // FUNCTION: SHH 0x10a126b0
SCRIPT_SEQUENCE_TICK(seq_GR_NDL_Knife_Finish, char_script_Needler) // FUNCTION: SHH 0x10a126d0
SCRIPT_SEQUENCE_INSTANCE(seq_GR_NDL_Knife_Finish)


// Alex's pipe finisher seen from the Needler's side. Two wounds, then 999 points of damage at frame 151.
short sq_idx_GR_NDL_Pipe_Finish;
SCRIPT_SEQUENCE(seq_GR_NDL_Pipe_Finish, char_script_Needler, "GR_NDL_Pipe_Finish", sq_idx_GR_NDL_Pipe_Finish) // FUNCTION: SHH 0x10a12700

SCRIPT_SEQUENCE_INIT(seq_GR_NDL_Pipe_Finish) // FUNCTION: SHH 0x10a12750
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALXNDL_Pipe_Finish";
SCRIPT_SEQUENCE_EVENTS(seq_GR_NDL_Pipe_Finish) // FUNCTION: SHH 0x10a12790
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a12a40
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle); c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f); c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a12a60




	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a12ae0


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TFrameRangeCondition condition(0, 78, -1), ) // FUNCTION: SHH 0x10a12b10
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TFrameRangeCondition condition(79, 79, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0xf000, TIDStringLiteral("PipeKillStart"), TIDStringLiteral("bind_spine2"));) // FUNCTION: SHH 0x10a12b30

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TFrameRangeCondition condition(80, 140, -1), ) // FUNCTION: SHH 0x10a12c20
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TFrameRangeCondition condition(141, 141, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0xf000, TIDStringLiteral("PipeKillFinish"), TIDStringLiteral("bind_spine2"));) // FUNCTION: SHH 0x10a12c40

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TFrameRangeCondition condition(142, 150, -1), ) // FUNCTION: SHH 0x10a12d30
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TFrameRangeCondition condition(151, 151, 0),
		c.ClearImmunity(0);
		c.Damage(999.0f, 0);) SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TFrameRangeCondition condition(152, -1, -1), ) // FUNCTION: SHH 0x10a12d50 // FUNCTION: SHH 0x10a12d90
SCRIPT_SEQUENCE_TICK(seq_GR_NDL_Pipe_Finish, char_script_Needler) // FUNCTION: SHH 0x10a12db0
SCRIPT_SEQUENCE_INSTANCE(seq_GR_NDL_Pipe_Finish)



// Alex's axe finisher seen from the Needler's side. Two wounds, then 999 points of damage at frame 158.
short sq_idx_GR_NDL_Axe_Finish;
SCRIPT_SEQUENCE(seq_GR_NDL_Axe_Finish, char_script_Needler, "GR_NDL_Axe_Finish", sq_idx_GR_NDL_Axe_Finish) // FUNCTION: SHH 0x10a12de0

SCRIPT_SEQUENCE_INIT(seq_GR_NDL_Axe_Finish) // FUNCTION: SHH 0x10a12e30
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALXNDL_Axe_Finish";
SCRIPT_SEQUENCE_EVENTS(seq_GR_NDL_Axe_Finish) // FUNCTION: SHH 0x10a12e70
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a13120
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle); c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f); c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a13140




	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a131c0


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TFrameRangeCondition condition(0, 79, -1), ) // FUNCTION: SHH 0x10a131f0
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TFrameRangeCondition condition(80, 80, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0xf000, TIDStringLiteral("AxeKillStart"), TIDStringLiteral("bind_spine2"));) // FUNCTION: SHH 0x10a13210

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TFrameRangeCondition condition(81, 124, -1), ) // FUNCTION: SHH 0x10a13300
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TFrameRangeCondition condition(125, 125, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0xf000, TIDStringLiteral("AxeKillFinish"), TIDStringLiteral("bind_spine2"));) // FUNCTION: SHH 0x10a13320

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TFrameRangeCondition condition(126, 157, -1), ) // FUNCTION: SHH 0x10a13410
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TFrameRangeCondition condition(158, 158, 0),
		c.ClearImmunity(0);
		c.Damage(999.0f, 0);) SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TFrameRangeCondition condition(159, -1, -1), ) // FUNCTION: SHH 0x10a13430 // FUNCTION: SHH 0x10a13470
SCRIPT_SEQUENCE_TICK(seq_GR_NDL_Axe_Finish, char_script_Needler) // FUNCTION: SHH 0x10a13490
SCRIPT_SEQUENCE_INSTANCE(seq_GR_NDL_Axe_Finish)



// Stunned loop, broken up by Stunned_Fidget after a random 60 to 180 ticks. After 200 ticks of stun in both
// clips together, the Needler gets 50 stun points back and returns to its normal behaviour.
short sq_idx_NDL_Stunned_Loop;
SCRIPT_SEQUENCE(seq_NDL_Stunned_Loop, char_script_Needler, "NDL_Stunned_Loop", sq_idx_NDL_Stunned_Loop) // FUNCTION: SHH 0x10a134c0

SCRIPT_SEQUENCE_INIT(seq_NDL_Stunned_Loop) // FUNCTION: SHH 0x10a13510
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NDL_Stunned_Idle";
	m_speed = 0.4f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Stunned_Loop) // FUNCTION: SHH 0x10a13570
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Stunned_Loop, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a13630
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Stunned_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.bNDLSwitchBetwStunSeqs) { c.iTimeSpentInSeq = 0; } c.iNDLRandAltStunSeqMult = c.giRandom(2, 6); c.tNDLAltStunSeqTimer = c.iNDLRandAltStunSeqMult * 30; c.bNDLSwitchBetwStunSeqs = true;) // FUNCTION: SHH 0x10a13650









	SCRIPT_SEQUENCE_EVENT(seq_NDL_Stunned_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bNDLSwitchBetwStunSeqs = false;) // FUNCTION: SHH 0x10a136c0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Stunned_Loop, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a136e0
SCRIPT_SEQUENCE_TICK(seq_NDL_Stunned_Loop, char_script_Needler) // FUNCTION: SHH 0x10a13700
	c.iTimeSpentInSeq = c.iTimeSpentInSeq + 1; if (c.iTimeSpentInSeq > 200) { c.Stun_Change(50.0f); c.BlendFromCommittedState(-1, 30); } if ((c.tNDLAltStunSeqTimer <= 0)) { c.Blend(sq_idx_NDL_Stunned_Fidget, 0, 10, false); } else { c.tNDLAltStunSeqTimer--; }










SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Stunned_Loop)


// One pass of another stunned clip, then back to Stunned_Loop. Its ticks count towards the length of the stun.
short sq_idx_NDL_Stunned_Fidget;
SCRIPT_SEQUENCE(seq_NDL_Stunned_Fidget, char_script_Needler, "NDL_Stunned_Fidget", sq_idx_NDL_Stunned_Fidget) // FUNCTION: SHH 0x10a137b0

SCRIPT_SEQUENCE_INIT(seq_NDL_Stunned_Fidget) // FUNCTION: SHH 0x10a13800
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ndl_stun_state";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Stunned_Fidget) // FUNCTION: SHH 0x10a13850
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Stunned_Fidget, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a13910
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Stunned_Fidget, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bNDLSwitchBetwStunSeqs = true;) // FUNCTION: SHH 0x10a13930
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Stunned_Fidget, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false);) // FUNCTION: SHH 0x10a13950







	SCRIPT_SEQUENCE_EVENT(seq_NDL_Stunned_Fidget, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a13980
SCRIPT_SEQUENCE_TICK(seq_NDL_Stunned_Fidget, char_script_Needler) // FUNCTION: SHH 0x10a139a0
	c.iTimeSpentInSeq = c.iTimeSpentInSeq + 1;







SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Stunned_Fidget)

// Lies on its back. Gets up after 240 ticks if it is still alive; otherwise it stays down and loses the
// collision shapes of its blades. Also the death clip when it dies on its back.
short sq_idx_NDL_OnBack_Loop;
SCRIPT_SEQUENCE(seq_NDL_OnBack_Loop, char_script_Needler, "NDL_OnBack_Loop", sq_idx_NDL_OnBack_Loop) // FUNCTION: SHH 0x10a139e0

SCRIPT_SEQUENCE_INIT(seq_NDL_OnBack_Loop) // FUNCTION: SHH 0x10a13a30
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "R_NDL_OnBack_Loop";
	m_speed = 0.3f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_OnBack_Loop) // FUNCTION: SHH 0x10a13a90
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_Loop, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a13b50
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a13b70



	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a13bb0



	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_Loop, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a13be0
SCRIPT_SEQUENCE_TICK(seq_NDL_OnBack_Loop, char_script_Needler) // FUNCTION: SHH 0x10a13c00
	c.tTicksSpentInSeq++; float rNDLHealth = c.Health_GetPoints(); if (rNDLHealth > 0.0f) { if ((c.tTicksSpentInSeq > 240)) { c.Blend(sq_idx_NDL_OnBack_GetUp, 0, 10, false); } } else { c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle); c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); }











SCRIPT_SEQUENCE_INSTANCE(seq_NDL_OnBack_Loop)


// Reaction to a hit while lying on its back. Plays the lying clip once and then gets up quickly.
short sq_idx_NDL_OnBack_React;
SCRIPT_SEQUENCE(seq_NDL_OnBack_React, char_script_Needler, "NDL_OnBack_React", sq_idx_NDL_OnBack_React) // FUNCTION: SHH 0x10a13cb0

SCRIPT_SEQUENCE_INIT(seq_NDL_OnBack_React) // FUNCTION: SHH 0x10a13d00
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "R_NDL_OnBack_Loop";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_OnBack_React) // FUNCTION: SHH 0x10a13d60
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_React, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a13e40
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a13e60



	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_OnBack_GetUp_Fast, 0, 10, false);) // FUNCTION: SHH 0x10a13ea0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a13ed0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_React, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a13f00
SCRIPT_SEQUENCE_TICK(seq_NDL_OnBack_React, char_script_Needler) // FUNCTION: SHH 0x10a13f20
	c.tTicksSpentInSeq++;


SCRIPT_SEQUENCE_INSTANCE(seq_NDL_OnBack_React)
short sq_idx_NDL_OnBack_GetUp_Fast;
SCRIPT_SEQUENCE(seq_NDL_OnBack_GetUp_Fast, char_script_Needler, "NDL_OnBack_GetUp_Fast", sq_idx_NDL_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10a13f60
// Gets up from its back at double speed, and at normal speed from frame 24, when it stops being knocked down.
SCRIPT_SEQUENCE_INIT(seq_NDL_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10a13fb0
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "R_NDL_OnBack_GetUp";
	m_speed = 2.0f;
SCRIPT_SEQUENCE_EVENTS(seq_NDL_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10a13ff0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp_Fast, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a14150
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp_Fast, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a14170
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp_Fast, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a141a0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp_Fast, char_script_Needler, TFrameRangeCondition condition(0, 23, -1), ) // FUNCTION: SHH 0x10a141d0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp_Fast, char_script_Needler, TFrameRangeCondition condition(24, 24, 0), c.Anim_SetSpeed(1.0f, 0); c.SetSqCat(14, false);) // FUNCTION: SHH 0x10a141f0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp_Fast, char_script_Needler, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x10a14230
SCRIPT_SEQUENCE_TICK(seq_NDL_OnBack_GetUp_Fast, char_script_Needler) // FUNCTION: SHH 0x10a14250

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_OnBack_GetUp_Fast)


// Gets up from its back. From frame 24 it no longer counts as knocked down.
short sq_idx_NDL_OnBack_GetUp;
SCRIPT_SEQUENCE(seq_NDL_OnBack_GetUp, char_script_Needler, "NDL_OnBack_GetUp", sq_idx_NDL_OnBack_GetUp) // FUNCTION: SHH 0x10a14280

SCRIPT_SEQUENCE_INIT(seq_NDL_OnBack_GetUp) // FUNCTION: SHH 0x10a142d0
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "R_NDL_OnBack_GetUp";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_OnBack_GetUp) // FUNCTION: SHH 0x10a14310
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a14470
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a14490


	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a144c0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp, char_script_Needler, TFrameRangeCondition condition(0, 23, -1), ) // FUNCTION: SHH 0x10a144f0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp, char_script_Needler, TFrameRangeCondition condition(24, 24, 0), c.SetSqCat(14, false);) // FUNCTION: SHH 0x10a14510

	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp, char_script_Needler, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x10a14540
SCRIPT_SEQUENCE_TICK(seq_NDL_OnBack_GetUp, char_script_Needler) // FUNCTION: SHH 0x10a14560


SCRIPT_SEQUENCE_INSTANCE(seq_NDL_OnBack_GetUp)

// Lies face down. Gets up after 240 ticks if it is still alive; otherwise it stays down, with the clip at full
// speed, and loses the collision shapes of its blades.
short sq_idx_NDL_OnFront_Loop;
SCRIPT_SEQUENCE(seq_NDL_OnFront_Loop, char_script_Needler, "NDL_OnFront_Loop", sq_idx_NDL_OnFront_Loop) // FUNCTION: SHH 0x10a14590


SCRIPT_SEQUENCE_INIT(seq_NDL_OnFront_Loop) // FUNCTION: SHH 0x10a145e0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "R_NDL_OnFront_Loop";
	m_speed = 0.3f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_OnFront_Loop) // FUNCTION: SHH 0x10a14640
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_Loop, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a14700
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a14720



	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a14760



	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_Loop, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a14790
SCRIPT_SEQUENCE_TICK(seq_NDL_OnFront_Loop, char_script_Needler) // FUNCTION: SHH 0x10a147b0
	c.tTicksSpentInSeq++; float rNDLHealth = c.Health_GetPoints(); if (rNDLHealth > 0.0f) { if ((c.tTicksSpentInSeq > 240)) { c.Blend(sq_idx_NDL_OnFront_GetUp, 0, 10, false); } } else { c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle); c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); c.Anim_SetSpeed(1.0f, 0); }










SCRIPT_SEQUENCE_INSTANCE(seq_NDL_OnFront_Loop)


// Reaction to a hit while lying face down. Plays the lying clip once and then gets up at normal speed.
short sq_idx_NDL_OnFront_React;
SCRIPT_SEQUENCE(seq_NDL_OnFront_React, char_script_Needler, "NDL_OnFront_React", sq_idx_NDL_OnFront_React) // FUNCTION: SHH 0x10a14870

SCRIPT_SEQUENCE_INIT(seq_NDL_OnFront_React) // FUNCTION: SHH 0x10a148c0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "R_NDL_OnFront_Loop";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_OnFront_React) // FUNCTION: SHH 0x10a14920
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_React, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a14a00
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a14a20



	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_OnFront_GetUp, 0, 10, false);) // FUNCTION: SHH 0x10a14a60


	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a14a90


	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_React, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a14ac0
SCRIPT_SEQUENCE_TICK(seq_NDL_OnFront_React, char_script_Needler) // FUNCTION: SHH 0x10a14ae0
	c.tTicksSpentInSeq++;

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_OnFront_React)
short sq_idx_NDL_OnFront_GetUp_Fast;
SCRIPT_SEQUENCE(seq_NDL_OnFront_GetUp_Fast, char_script_Needler, "NDL_OnFront_GetUp_Fast", sq_idx_NDL_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10a14b20
// Gets up from lying face down at double speed. From frame 27 the speed is normal and it is no longer down.
SCRIPT_SEQUENCE_INIT(seq_NDL_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10a14b70
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_animName = "R_NDL_OnFront_GetUp";
	m_speed = 2.0f;
SCRIPT_SEQUENCE_EVENTS(seq_NDL_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10a14bb0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp_Fast, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a14d10
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp_Fast, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a14d30
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp_Fast, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a14d60
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp_Fast, char_script_Needler, TFrameRangeCondition condition(0, 26, -1), ) // FUNCTION: SHH 0x10a14d90
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp_Fast, char_script_Needler, TFrameRangeCondition condition(27, 27, 0), c.Anim_SetSpeed(1.0f, 0); c.SetSqCat(17, false);) // FUNCTION: SHH 0x10a14db0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp_Fast, char_script_Needler, TFrameRangeCondition condition(28, -1, -1), ) // FUNCTION: SHH 0x10a14df0
SCRIPT_SEQUENCE_TICK(seq_NDL_OnFront_GetUp_Fast, char_script_Needler) // FUNCTION: SHH 0x10a14e10

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_OnFront_GetUp_Fast)


// Gets up from lying face down. From frame 27 it no longer counts as knocked down.
short sq_idx_NDL_OnFront_GetUp;
SCRIPT_SEQUENCE(seq_NDL_OnFront_GetUp, char_script_Needler, "NDL_OnFront_GetUp", sq_idx_NDL_OnFront_GetUp) // FUNCTION: SHH 0x10a14e40

SCRIPT_SEQUENCE_INIT(seq_NDL_OnFront_GetUp) // FUNCTION: SHH 0x10a14e90
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "R_NDL_OnFront_GetUp";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_OnFront_GetUp) // FUNCTION: SHH 0x10a14ed0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a15030
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a15050


	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a15080



	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp, char_script_Needler, TFrameRangeCondition condition(0, 26, -1), ) // FUNCTION: SHH 0x10a150b0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp, char_script_Needler, TFrameRangeCondition condition(27, 27, 0), c.SetSqCat(17, false);) // FUNCTION: SHH 0x10a150d0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp, char_script_Needler, TFrameRangeCondition condition(28, -1, -1), ) // FUNCTION: SHH 0x10a15100
SCRIPT_SEQUENCE_TICK(seq_NDL_OnFront_GetUp, char_script_Needler) // FUNCTION: SHH 0x10a15120

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_OnFront_GetUp)


// Dies while standing. The body hits the floor with an effect at frame 10.
short sq_idx_NDL_Death;
SCRIPT_SEQUENCE(seq_NDL_Death, char_script_Needler, "NDL_Death", sq_idx_NDL_Death) // FUNCTION: SHH 0x10a15150

SCRIPT_SEQUENCE_INIT(seq_NDL_Death) // FUNCTION: SHH 0x10a151a0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Death";

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Death) // FUNCTION: SHH 0x10a151d0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Death, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a152f0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Death, char_script_Needler, TFrameRangeCondition condition(0, 9, -1), ) // FUNCTION: SHH 0x10a15310
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Death, char_script_Needler, TFrameRangeCondition condition(10, 10, 0), c.FX_SpawnTransient(c.fxNDLBodyImpact, TIDStringLiteral("IDS_FX_NEEDLER_BODYFALL")); c.FX_AttachBone(c.fxNDLBodyImpact, TIDStringLiteral("bind_spine2"), false, 0); c.FX_SendEvent(c.fxNDLBodyImpact, PEM_TRIGGER);) // FUNCTION: SHH 0x10a15330

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Death, char_script_Needler, TFrameRangeCondition condition(11, -1, -1), ) // FUNCTION: SHH 0x10a15410
SCRIPT_SEQUENCE_TICK(seq_NDL_Death, char_script_Needler) // FUNCTION: SHH 0x10a15430

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Death)

// Is knocked off the elevator by a hit. It takes no damage until the clip ends and the fall starts. Its AI is
// switched off and stays off.
short sq_idx_NDL_Elev_Release;
SCRIPT_SEQUENCE(seq_NDL_Elev_Release, char_script_Needler, "NDL_Elev_Release", sq_idx_NDL_Elev_Release) // FUNCTION: SHH 0x10a15460

SCRIPT_SEQUENCE_INIT(seq_NDL_Elev_Release) // FUNCTION: SHH 0x10a154b0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Elevator_D_Release";

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Elev_Release) // FUNCTION: SHH 0x10a154f0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Release, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a155b0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Release, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);

		c.AI_Enable(false);) // FUNCTION: SHH 0x10a155d0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Release, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),

		c.ClearImmunity(0);

		c.bIsUsingElevatorNav = false; c.SwitchState(12, true);) // FUNCTION: SHH 0x10a15610
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Release, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a15650
SCRIPT_SEQUENCE_TICK(seq_NDL_Elev_Release, char_script_Needler) // FUNCTION: SHH 0x10a15670


SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Elev_Release)

// Lets go of the ceiling because it has no health left: gravity turns back to normal, and once the body is
// upright the fall starts.
short sq_idx_NDL_Ceil_Release;
SCRIPT_SEQUENCE(seq_NDL_Ceil_Release, char_script_Needler, "NDL_Ceil_Release", sq_idx_NDL_Ceil_Release) // FUNCTION: SHH 0x10a156a0

SCRIPT_SEQUENCE_INIT(seq_NDL_Ceil_Release) // FUNCTION: SHH 0x10a156f0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NDL_Ceil_Idle";


SCRIPT_SEQUENCE_EVENTS(seq_NDL_Ceil_Release) // FUNCTION: SHH 0x10a15750
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Release, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a157f0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Release, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.SetStickToGround(false);
		c.EnableNormalGravity(true);


		c.bInvertedGravityDebug = false;) // FUNCTION: SHH 0x10a15810
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Release, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a15850
SCRIPT_SEQUENCE_TICK(seq_NDL_Ceil_Release, char_script_Needler) // FUNCTION: SHH 0x10a15870
	if (c.bCylinderIsInverted) { c.bAllowCeilingBoundToggle = true; } else { c.bAllowCeilingBoundToggle = false; c.CurSequence_SetCategory(_sqcat_ceiling, false, -1); c.SwitchState(12, true); }








SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Ceil_Release)

// Is knocked off the ceiling by damage: gravity turns back to normal, and once the body is upright the fatal
// fall starts.
short sq_idx_NDL_Ceil_Death_Release;
SCRIPT_SEQUENCE(seq_NDL_Ceil_Death_Release, char_script_Needler, "NDL_Ceil_Death_Release", sq_idx_NDL_Ceil_Death_Release) // FUNCTION: SHH 0x10a158e0

SCRIPT_SEQUENCE_INIT(seq_NDL_Ceil_Death_Release) // FUNCTION: SHH 0x10a15930
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ndl_ceil_d_release";


SCRIPT_SEQUENCE_EVENTS(seq_NDL_Ceil_Death_Release) // FUNCTION: SHH 0x10a15990
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Release, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a15a30
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Release, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.SetStickToGround(false);
		c.EnableNormalGravity(true);


		c.bInvertedGravityDebug = false;) // FUNCTION: SHH 0x10a15a50
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Release, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a15a90
SCRIPT_SEQUENCE_TICK(seq_NDL_Ceil_Death_Release, char_script_Needler) // FUNCTION: SHH 0x10a15ab0
	if (c.bCylinderIsInverted) { c.bAllowCeilingBoundToggle = true; } else { c.bAllowCeilingBoundToggle = false; c.CurSequence_SetCategory(_sqcat_ceiling, false, -1); c.SwitchState(12, true); }








SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Ceil_Death_Release)


// Falls face down after being knocked off the ceiling. It cannot be hit while it falls.
short sq_idx_NDL_Ceil_Death_Fall;
SCRIPT_SEQUENCE(seq_NDL_Ceil_Death_Fall, char_script_Needler, "NDL_Ceil_Death_Fall", sq_idx_NDL_Ceil_Death_Fall) // FUNCTION: SHH 0x10a15b20

SCRIPT_SEQUENCE_INIT(seq_NDL_Ceil_Death_Fall) // FUNCTION: SHH 0x10a15b70
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_falling);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ndl_ceil_d_fall";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Ceil_Death_Fall) // FUNCTION: SHH 0x10a15bd0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Fall, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a15cb0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Fall, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Coll_EnableAllDefensive(false);) // FUNCTION: SHH 0x10a15cd0



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Fall, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableAllDefensive(true);) // FUNCTION: SHH 0x10a15cf0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Fall, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a15d10



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Fall, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a15d40
SCRIPT_SEQUENCE_TICK(seq_NDL_Ceil_Death_Fall, char_script_Needler) // FUNCTION: SHH 0x10a15d60

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Ceil_Death_Fall)


// Hits the floor face down after being knocked off the ceiling, and takes 1000 points of damage.
short sq_idx_NDL_Ceil_Death_Land;
SCRIPT_SEQUENCE(seq_NDL_Ceil_Death_Land, char_script_Needler, "NDL_Ceil_Death_Land", sq_idx_NDL_Ceil_Death_Land) // FUNCTION: SHH 0x10a15d90

SCRIPT_SEQUENCE_INIT(seq_NDL_Ceil_Death_Land) // FUNCTION: SHH 0x10a15de0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ndl_ceil_d_land";

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Ceil_Death_Land) // FUNCTION: SHH 0x10a15e20
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Land, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a15ec0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Land, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Damage(1000.0f, 0);) // FUNCTION: SHH 0x10a15ee0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Land, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a15f10
SCRIPT_SEQUENCE_TICK(seq_NDL_Ceil_Death_Land, char_script_Needler) // FUNCTION: SHH 0x10a15f30

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Ceil_Death_Land)








// Drops from a height on its feet, with its feet and blades set to hurt what they touch. Jumps forward if the
// target is within 200 units. Shows an impact effect on the floor when it ends.
short sq_idx_Needler_Fall;
SCRIPT_SEQUENCE(seq_Needler_Fall, char_script_Needler, "Needler_Fall", sq_idx_Needler_Fall) // FUNCTION: SHH 0x10a15f60

SCRIPT_SEQUENCE_INIT(seq_Needler_Fall) // FUNCTION: SHH 0x10a15fb0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_falling);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Drop_Loop";

SCRIPT_SEQUENCE_EVENTS(seq_Needler_Fall) // FUNCTION: SHH 0x10a16000
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Fall, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a160e0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Fall, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle); c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftFoot, 1.4f, 1.4f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftBlade, 1.4f, 1.4f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.4f, 1.4f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightBlade, 1.4f, 1.4f); if (c.Target_DistanceWithin(200.0f, -1)) { c.Phys_AddVeloc(0.0f, 0.0f, 150.0f); }) // FUNCTION: SHH 0x10a16100







	SCRIPT_SEQUENCE_EVENT(seq_Needler_Fall, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SpawnTransient(c.fxNDLSurfaceImpact, TIDStringLiteral("IDS_FX_NEEDLER_IMPACT_FLOOR")); c.FX_AttachBone(c.fxNDLSurfaceImpact, TIDStringLiteral("bind_rightBlade_end"), false, 0); c.FX_SendEvent(c.fxNDLSurfaceImpact, PEM_TRIGGER); c.AddBoundToWorld(c.m_leftBladeBoundHandle); c.AddBoundToWorld(c.m_rightBladeBoundHandle); c.Coll_CapsuleScaleResetAll(); c.bAllowCeilingBoundToggle = false; c.AddBoundToWorld(c.m_onGroundBoundHandle); c.RemoveBoundFromWorld(c.m_onFallingBoundHandle);) // FUNCTION: SHH 0x10a16260










	SCRIPT_SEQUENCE_EVENT(seq_Needler_Fall, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a163a0


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Fall, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a163d0
SCRIPT_SEQUENCE_TICK(seq_Needler_Fall, char_script_Needler) // FUNCTION: SHH 0x10a163f0
	if (c.bCylinderIsInverted)
	{
		c.bAllowCeilingBoundToggle = true;
	}
	else
	{
		c.bAllowCeilingBoundToggle = false;
		if (c.rNDLDistanceToGround >= 30.0f)
		{
			c.RemoveBoundFromWorld(c.m_onGroundBoundHandle);
			c.AddBoundToWorld(c.m_onFallingBoundHandle);
		}
	}

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Fall)


// Falls on its back, for example from the elevator. It cannot be hit while it falls.
short sq_idx_NDL_Fall_OnBack;
SCRIPT_SEQUENCE(seq_NDL_Fall_OnBack, char_script_Needler, "NDL_Fall_OnBack", sq_idx_NDL_Fall_OnBack) // FUNCTION: SHH 0x10a16480

SCRIPT_SEQUENCE_INIT(seq_NDL_Fall_OnBack) // FUNCTION: SHH 0x10a164d0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_falling);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Elevator_D_Fall";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Fall_OnBack) // FUNCTION: SHH 0x10a16530
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Fall_OnBack, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a16610
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Fall_OnBack, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Coll_EnableAllDefensive(false);) // FUNCTION: SHH 0x10a16630



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Fall_OnBack, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableAllDefensive(true);) // FUNCTION: SHH 0x10a16650


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Fall_OnBack, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a16670



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Fall_OnBack, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a166a0
SCRIPT_SEQUENCE_TICK(seq_NDL_Fall_OnBack, char_script_Needler) // FUNCTION: SHH 0x10a166c0

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Fall_OnBack)


// Lands on its feet after a fall and returns to its normal behaviour.
short sq_idx_NDL_FallLand;
SCRIPT_SEQUENCE(seq_NDL_FallLand, char_script_Needler, "NDL_FallLand", sq_idx_NDL_FallLand) // FUNCTION: SHH 0x10a166f0

SCRIPT_SEQUENCE_INIT(seq_NDL_FallLand) // FUNCTION: SHH 0x10a16740
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_land_onground";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_FallLand) // FUNCTION: SHH 0x10a16780
	SCRIPT_SEQUENCE_EVENT(seq_NDL_FallLand, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a16820
	SCRIPT_SEQUENCE_EVENT(seq_NDL_FallLand, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a16840



	SCRIPT_SEQUENCE_EVENT(seq_NDL_FallLand, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a16870
SCRIPT_SEQUENCE_TICK(seq_NDL_FallLand, char_script_Needler) // FUNCTION: SHH 0x10a16890

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_FallLand)


// Hits the floor on its back after a fall and takes 1000 points of damage.
short sq_idx_NDL_FallLand_OnBack;
SCRIPT_SEQUENCE(seq_NDL_FallLand_OnBack, char_script_Needler, "NDL_FallLand_OnBack", sq_idx_NDL_FallLand_OnBack) // FUNCTION: SHH 0x10a168c0

SCRIPT_SEQUENCE_INIT(seq_NDL_FallLand_OnBack) // FUNCTION: SHH 0x10a16910
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Elevator_D_Land";

SCRIPT_SEQUENCE_EVENTS(seq_NDL_FallLand_OnBack) // FUNCTION: SHH 0x10a16950
	SCRIPT_SEQUENCE_EVENT(seq_NDL_FallLand_OnBack, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a169f0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_FallLand_OnBack, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Damage(1000.0f, 0);) // FUNCTION: SHH 0x10a16a10


	SCRIPT_SEQUENCE_EVENT(seq_NDL_FallLand_OnBack, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a16a40
SCRIPT_SEQUENCE_TICK(seq_NDL_FallLand_OnBack, char_script_Needler) // FUNCTION: SHH 0x10a16a60

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_FallLand_OnBack)

// Saw finisher seen from the Needler's side. It has a bleeding wound and is immune to other damage while the
// clip runs. Leaving the clip deals it 999 points of damage.
short sq_idx_Saw_HeavyEnder_NeedlerL_GR;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_NeedlerL_GR, char_script_Needler, "Saw_HeavyEnder_NeedlerL_GR", sq_idx_Saw_HeavyEnder_NeedlerL_GR) // FUNCTION: SHH 0x10a16a90

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_NeedlerL_GR) // FUNCTION: SHH 0x10a16ae0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "gr_alx_saw_ndl_r_heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_NeedlerL_GR) // FUNCTION: SHH 0x10a16b30
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GR, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a16c10
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.AI_GetTargetCharClass() == 1) { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Player_Start"), TIDStringLiteral("bind_spine2")); } else { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Start"), TIDStringLiteral("bind_spine2")); } c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a16c30









	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_End"), TIDStringLiteral("bind_spine2")); c.ClearImmunity(0); c.Damage(999.0f, 0);) // FUNCTION: SHH 0x10a16e10




	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a16f20


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GR, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a16f50
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_NeedlerL_GR, char_script_Needler) // FUNCTION: SHH 0x10a16f70

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_NeedlerL_GR)


// The same saw finisher as NeedlerL, played with the clip for the other side.
short sq_idx_Saw_HeavyEnder_NeedlerR_GR;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_NeedlerR_GR, char_script_Needler, "Saw_HeavyEnder_NeedlerR_GR", sq_idx_Saw_HeavyEnder_NeedlerR_GR) // FUNCTION: SHH 0x10a16fa0

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_NeedlerR_GR) // FUNCTION: SHH 0x10a16ff0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "gr_alx_saw_ndl_l_heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_NeedlerR_GR) // FUNCTION: SHH 0x10a17040
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GR, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a17120
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.AI_GetTargetCharClass() == 1) { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Player_Start"), TIDStringLiteral("bind_spine2")); } else { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Start"), TIDStringLiteral("bind_spine2")); } c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a17140









	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_End"), TIDStringLiteral("bind_spine2")); c.ClearImmunity(0); c.Damage(999.0f, 0);) // FUNCTION: SHH 0x10a17320




	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a17430


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GR, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a17460
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_NeedlerR_GR, char_script_Needler) // FUNCTION: SHH 0x10a17480

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_NeedlerR_GR)


