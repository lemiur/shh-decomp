// SHV_Nurse_SeqReaction.cpp
#include "SHV_NurseCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"










































































































// Lightest reaction (R1) to a high hit from the front, which pushes the nurse away from the attacker.
// Afterwards an ally may lunge. The sequences directly below, from R1_Hit_Left to R3_Hit_Left, do the same with
// other clips and directions. In R2 and R3 she may also strike back late in the clip, once she has been under
// attack for 2 or 3 seconds. The M13 nurse plays all of them at 1.3 times the speed.
short sq_idx_Nurse_R1_Hit_Front;
SCRIPT_SEQUENCE(seq_Nurse_R1_Hit_Front, char_script_Nurse, "Nurse_R1_Hit_Front", sq_idx_Nurse_R1_Hit_Front) SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_Hit_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R1_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_Hit_Front) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Front, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Front, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_Hit_Front, char_script_Nurse) SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_Hit_Front) short sq_idx_Nurse_R1_Hit_Left; // FUNCTION: SHH 0x10a33570 // FUNCTION: SHH 0x10a335c0 // FUNCTION: SHH 0x10a33600 // FUNCTION: SHH 0x10a336e0 // FUNCTION: SHH 0x10a33700 // FUNCTION: SHH 0x10a33780 // FUNCTION: SHH 0x10a337a0 // FUNCTION: SHH 0x10a337d0 // FUNCTION: SHH 0x10a337f0
SCRIPT_SEQUENCE(seq_Nurse_R1_Hit_Left, char_script_Nurse, "Nurse_R1_Hit_Left", sq_idx_Nurse_R1_Hit_Left) SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_Hit_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R1_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_Hit_Left) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Left, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Left, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_Hit_Left, char_script_Nurse) SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_Hit_Left) short sq_idx_Nurse_R1_Hit_Right; // FUNCTION: SHH 0x10a33820 // FUNCTION: SHH 0x10a33870 // FUNCTION: SHH 0x10a338b0 // FUNCTION: SHH 0x10a33990 // FUNCTION: SHH 0x10a339b0 // FUNCTION: SHH 0x10a33a30 // FUNCTION: SHH 0x10a33a50 // FUNCTION: SHH 0x10a33a80 // FUNCTION: SHH 0x10a33aa0
SCRIPT_SEQUENCE(seq_Nurse_R1_Hit_Right, char_script_Nurse, "Nurse_R1_Hit_Right", sq_idx_Nurse_R1_Hit_Right) SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_Hit_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R1_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_Hit_Right) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Right, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Right, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_Hit_Right, char_script_Nurse) SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_Hit_Right) // FUNCTION: SHH 0x10a33ad0 // FUNCTION: SHH 0x10a33b20 // FUNCTION: SHH 0x10a33b60 // FUNCTION: SHH 0x10a33c40 // FUNCTION: SHH 0x10a33c60 // FUNCTION: SHH 0x10a33ce0 // FUNCTION: SHH 0x10a33d00 // FUNCTION: SHH 0x10a33d30 // FUNCTION: SHH 0x10a33d50
short sq_idx_Nurse_R2_Hit_Front;
SCRIPT_SEQUENCE(seq_Nurse_R2_Hit_Front, char_script_Nurse, "Nurse_R2_Hit_Front", sq_idx_Nurse_R2_Hit_Front) SCRIPT_SEQUENCE_INIT(seq_Nurse_R2_Hit_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R2_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R2_Hit_Front) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Front, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Front, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R2_Hit_Front, char_script_Nurse) if (c.Sequence_GetTick(0) > 20 && c.InReactionForAmountOfTime(2.0f) && c.Target_IsSqCat(_sqcat_heavyAttack, -1)) { c.AI_Blend(true, sq_idx_Nurse_SliceRight, 0, 10, false, 24); if (!c.IsMap("M01_Nightmare")) { c.AI_Blend(true, sq_idx_Nurse_WalkF_Attack, 0, 10, false, 24); } } SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R2_Hit_Front) short sq_idx_Nurse_R2_Hit_Right; // FUNCTION: SHH 0x10a33d80 // FUNCTION: SHH 0x10a33dd0 // FUNCTION: SHH 0x10a33e10 // FUNCTION: SHH 0x10a33ef0 // FUNCTION: SHH 0x10a33f10 // FUNCTION: SHH 0x10a33f90 // FUNCTION: SHH 0x10a33fb0 // FUNCTION: SHH 0x10a33fe0 // FUNCTION: SHH 0x10a34000
SCRIPT_SEQUENCE(seq_Nurse_R2_Hit_Right, char_script_Nurse, "Nurse_R2_Hit_Right", sq_idx_Nurse_R2_Hit_Right) SCRIPT_SEQUENCE_INIT(seq_Nurse_R2_Hit_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R2_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R2_Hit_Right) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Right, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Right, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R2_Hit_Right, char_script_Nurse) if (c.Sequence_GetTick(0) > 20 && c.InReactionForAmountOfTime(2.0f) && c.Target_IsSqCat(_sqcat_heavyAttack, -1)) { c.AI_Blend(true, sq_idx_Nurse_SliceRight, 0, 10, false, 24); if (!c.IsMap("M01_Nightmare")) { c.AI_Blend(true, sq_idx_Nurse_WalkF_Attack, 0, 10, false, 24); } } SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R2_Hit_Right) short sq_idx_Nurse_R2_Hit_Left; // FUNCTION: SHH 0x10a340b0 // FUNCTION: SHH 0x10a34100 // FUNCTION: SHH 0x10a34140 // FUNCTION: SHH 0x10a34220 // FUNCTION: SHH 0x10a34240 // FUNCTION: SHH 0x10a342c0 // FUNCTION: SHH 0x10a342e0 // FUNCTION: SHH 0x10a34310 // FUNCTION: SHH 0x10a34330
SCRIPT_SEQUENCE(seq_Nurse_R2_Hit_Left, char_script_Nurse, "Nurse_R2_Hit_Left", sq_idx_Nurse_R2_Hit_Left) SCRIPT_SEQUENCE_INIT(seq_Nurse_R2_Hit_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R2_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R2_Hit_Left) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Left, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Left, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R2_Hit_Left, char_script_Nurse) if (c.Sequence_GetTick(0) > 20 && c.InReactionForAmountOfTime(2.0f) && c.Target_IsSqCat(_sqcat_heavyAttack, -1)) { c.AI_Blend(true, sq_idx_Nurse_SliceRight, 0, 10, false, 24); if (!c.IsMap("M01_Nightmare")) { c.AI_Blend(true, sq_idx_Nurse_WalkF_Attack, 0, 10, false, 24); } } SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R2_Hit_Left) short sq_idx_Nurse_R2_Hit_Back; // FUNCTION: SHH 0x10a343e0 // FUNCTION: SHH 0x10a34430 // FUNCTION: SHH 0x10a34470 // FUNCTION: SHH 0x10a34550 // FUNCTION: SHH 0x10a34570 // FUNCTION: SHH 0x10a345f0 // FUNCTION: SHH 0x10a34610 // FUNCTION: SHH 0x10a34640 // FUNCTION: SHH 0x10a34660
SCRIPT_SEQUENCE(seq_Nurse_R2_Hit_Back, char_script_Nurse, "Nurse_R2_Hit_Back", sq_idx_Nurse_R2_Hit_Back) SCRIPT_SEQUENCE_INIT(seq_Nurse_R2_Hit_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R2_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R2_Hit_Back) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Back, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Back, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Back, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Back, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Back, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R2_Hit_Back, char_script_Nurse) if (c.Sequence_GetTick(0) > 20 && c.InReactionForAmountOfTime(2.0f) && c.Target_IsSqCat(_sqcat_heavyAttack, -1)) { c.AI_Blend(true, sq_idx_Nurse_SliceRight, 0, 10, false, 24); if (!c.IsMap("M01_Nightmare")) { c.AI_Blend(true, sq_idx_Nurse_WalkF_Attack, 0, 10, false, 24); } } SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R2_Hit_Back) // FUNCTION: SHH 0x10a34710 // FUNCTION: SHH 0x10a34760 // FUNCTION: SHH 0x10a347a0 // FUNCTION: SHH 0x10a34880 // FUNCTION: SHH 0x10a348a0 // FUNCTION: SHH 0x10a34920 // FUNCTION: SHH 0x10a34940 // FUNCTION: SHH 0x10a34970 // FUNCTION: SHH 0x10a34990
short sq_idx_Nurse_R3_Hit_Front;
SCRIPT_SEQUENCE(seq_Nurse_R3_Hit_Front, char_script_Nurse, "Nurse_R3_Hit_Front", sq_idx_Nurse_R3_Hit_Front) SCRIPT_SEQUENCE_INIT(seq_Nurse_R3_Hit_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R3_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R3_Hit_Front) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R3_Hit_Front, char_script_Nurse) if (c.Sequence_GetTick(0) > 35 && c.InReactionForAmountOfTime(3.0f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.AI_Blend(true, sq_idx_Nurse_SliceRight, 0, 10, false, 24); if (!c.IsMap("M01_Nightmare")) { c.AI_Blend(true, sq_idx_Nurse_WalkF_Attack, 0, 10, false, 24); } } SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R3_Hit_Front) short sq_idx_Nurse_R3_Hit_Right; // FUNCTION: SHH 0x10a34a40 // FUNCTION: SHH 0x10a34a90 // FUNCTION: SHH 0x10a34ad0 // FUNCTION: SHH 0x10a34bb0 // FUNCTION: SHH 0x10a34bd0 // FUNCTION: SHH 0x10a34c50 // FUNCTION: SHH 0x10a34c70 // FUNCTION: SHH 0x10a34ca0 // FUNCTION: SHH 0x10a34cc0
SCRIPT_SEQUENCE(seq_Nurse_R3_Hit_Right, char_script_Nurse, "Nurse_R3_Hit_Right", sq_idx_Nurse_R3_Hit_Right) SCRIPT_SEQUENCE_INIT(seq_Nurse_R3_Hit_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R3_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R3_Hit_Right) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R3_Hit_Right, char_script_Nurse) if (c.Sequence_GetTick(0) > 35 && c.InReactionForAmountOfTime(3.0f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.AI_Blend(true, sq_idx_Nurse_SliceRight, 0, 10, false, 24); if (!c.IsMap("M01_Nightmare")) { c.AI_Blend(true, sq_idx_Nurse_WalkF_Attack, 0, 10, false, 24); } } SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R3_Hit_Right) short sq_idx_Nurse_R3_Hit_Left; // FUNCTION: SHH 0x10a34d70 // FUNCTION: SHH 0x10a34dc0 // FUNCTION: SHH 0x10a34e00 // FUNCTION: SHH 0x10a34ee0 // FUNCTION: SHH 0x10a34f00 // FUNCTION: SHH 0x10a34f80 // FUNCTION: SHH 0x10a34fa0 // FUNCTION: SHH 0x10a34fd0 // FUNCTION: SHH 0x10a34ff0
SCRIPT_SEQUENCE(seq_Nurse_R3_Hit_Left, char_script_Nurse, "Nurse_R3_Hit_Left", sq_idx_Nurse_R3_Hit_Left) SCRIPT_SEQUENCE_INIT(seq_Nurse_R3_Hit_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R3_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R3_Hit_Left) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R3_Hit_Left, char_script_Nurse) if (c.Sequence_GetTick(0) > 35 && c.InReactionForAmountOfTime(3.0f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.AI_Blend(true, sq_idx_Nurse_SliceRight, 0, 10, false, 24); if (!c.IsMap("M01_Nightmare")) { c.AI_Blend(true, sq_idx_Nurse_WalkF_Attack, 0, 10, false, 24); } } SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R3_Hit_Left) // FUNCTION: SHH 0x10a350a0 // FUNCTION: SHH 0x10a350f0 // FUNCTION: SHH 0x10a35130 // FUNCTION: SHH 0x10a35210 // FUNCTION: SHH 0x10a35230 // FUNCTION: SHH 0x10a352b0 // FUNCTION: SHH 0x10a352d0 // FUNCTION: SHH 0x10a35300 // FUNCTION: SHH 0x10a35320


// Heavy reaction (R3) to a hit from the front that also stuns the nurse. Goes on to Nurse_Stunned.
short sq_idx_Nurse_R3_Hit_Front_Stunned;
SCRIPT_SEQUENCE(seq_Nurse_R3_Hit_Front_Stunned, char_script_Nurse, "Nurse_R3_Hit_Front_Stunned", sq_idx_Nurse_R3_Hit_Front_Stunned) // FUNCTION: SHH 0x10a353d0

SCRIPT_SEQUENCE_INIT(seq_Nurse_R3_Hit_Front_Stunned) // FUNCTION: SHH 0x10a35420
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_R3_HighF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R3_Hit_Front_Stunned) // FUNCTION: SHH 0x10a35460
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front_Stunned, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a35520

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false);) // FUNCTION: SHH 0x10a35540


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned, 5, 5, false);) // FUNCTION: SHH 0x10a35580


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front_Stunned, char_script_Nurse, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x10a355b0
SCRIPT_SEQUENCE_TICK(seq_Nurse_R3_Hit_Front_Stunned, char_script_Nurse) // FUNCTION: SHH 0x10a355d0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R3_Hit_Front_Stunned)


// The same as R3_Hit_Front_Stunned for a hit from the left.
short sq_idx_Nurse_R3_Hit_Left_Stunned;
SCRIPT_SEQUENCE(seq_Nurse_R3_Hit_Left_Stunned, char_script_Nurse, "Nurse_R3_Hit_Left_Stunned", sq_idx_Nurse_R3_Hit_Left_Stunned) // FUNCTION: SHH 0x10a35600

SCRIPT_SEQUENCE_INIT(seq_Nurse_R3_Hit_Left_Stunned) // FUNCTION: SHH 0x10a35650
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_R3_HighFL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R3_Hit_Left_Stunned) // FUNCTION: SHH 0x10a35690
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left_Stunned, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a35750

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false);) // FUNCTION: SHH 0x10a35770


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned, 5, 5, false);) // FUNCTION: SHH 0x10a357b0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left_Stunned, char_script_Nurse, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x10a357e0
SCRIPT_SEQUENCE_TICK(seq_Nurse_R3_Hit_Left_Stunned, char_script_Nurse) // FUNCTION: SHH 0x10a35800

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R3_Hit_Left_Stunned)


// The same as R3_Hit_Front_Stunned for a hit from the right.
short sq_idx_Nurse_R3_Hit_Right_Stunned;
SCRIPT_SEQUENCE(seq_Nurse_R3_Hit_Right_Stunned, char_script_Nurse, "Nurse_R3_Hit_Right_Stunned", sq_idx_Nurse_R3_Hit_Right_Stunned) // FUNCTION: SHH 0x10a35830

SCRIPT_SEQUENCE_INIT(seq_Nurse_R3_Hit_Right_Stunned) // FUNCTION: SHH 0x10a35880
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_R3_HighFR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R3_Hit_Right_Stunned) // FUNCTION: SHH 0x10a358c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right_Stunned, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a35980

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false);) // FUNCTION: SHH 0x10a359a0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned, 5, 5, false);) // FUNCTION: SHH 0x10a359e0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right_Stunned, char_script_Nurse, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x10a35a10
SCRIPT_SEQUENCE_TICK(seq_Nurse_R3_Hit_Right_Stunned, char_script_Nurse) // FUNCTION: SHH 0x10a35a30

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R3_Hit_Right_Stunned)

// Light hit in the right leg. bRightLegHit is set meanwhile, for moves that need a hit leg.
short sq_idx_Nurse_R1_Hit_LegR;
SCRIPT_SEQUENCE(seq_Nurse_R1_Hit_LegR, char_script_Nurse, "Nurse_R1_Hit_LegR", sq_idx_Nurse_R1_Hit_LegR) // FUNCTION: SHH 0x10a35a60

SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_Hit_LegR) // FUNCTION: SHH 0x10a35ab0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_R1_LegR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_Hit_LegR) // FUNCTION: SHH 0x10a35af0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a35bd0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.bRightLegHit = true;) // FUNCTION: SHH 0x10a35bf0



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bRightLegHit = false;) // FUNCTION: SHH 0x10a35c30
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a35c50


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegR, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a35c80
SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_Hit_LegR, char_script_Nurse) // FUNCTION: SHH 0x10a35ca0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_Hit_LegR)


// Light hit in the left leg. bLeftLegHit is set while the clip runs, as a condition for other moves.
short sq_idx_Nurse_R1_Hit_LegL;
SCRIPT_SEQUENCE(seq_Nurse_R1_Hit_LegL, char_script_Nurse, "Nurse_R1_Hit_LegL", sq_idx_Nurse_R1_Hit_LegL) // FUNCTION: SHH 0x10a35cd0

SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_Hit_LegL) // FUNCTION: SHH 0x10a35d20
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_R1_LegL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_Hit_LegL) // FUNCTION: SHH 0x10a35d60
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegL, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a35e40
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.bLeftLegHit = true;) // FUNCTION: SHH 0x10a35e60



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bLeftLegHit = false;) // FUNCTION: SHH 0x10a35ea0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a35ec0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegL, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a35ef0
SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_Hit_LegL, char_script_Nurse) // FUNCTION: SHH 0x10a35f10

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_Hit_LegL)

// Light hit from the front while the nurse is stunned. Goes back to the stunned idle clip.
short sq_idx_Nurse_R1_StunnedF;
SCRIPT_SEQUENCE(seq_Nurse_R1_StunnedF, char_script_Nurse, "Nurse_R1_StunnedF", sq_idx_Nurse_R1_StunnedF) // FUNCTION: SHH 0x10a35f40

SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_StunnedF) // FUNCTION: SHH 0x10a35f90
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_R1_StunnedF";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_StunnedF) // FUNCTION: SHH 0x10a35fe0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedF, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a36080
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a360a0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedF, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a360d0
SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_StunnedF, char_script_Nurse) // FUNCTION: SHH 0x10a360f0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_StunnedF)


// Light hit from behind while the nurse is stunned. Goes back to the stunned idle clip.
short sq_idx_Nurse_R1_StunnedB;
SCRIPT_SEQUENCE(seq_Nurse_R1_StunnedB, char_script_Nurse, "Nurse_R1_StunnedB", sq_idx_Nurse_R1_StunnedB) // FUNCTION: SHH 0x10a36120

SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_StunnedB) // FUNCTION: SHH 0x10a36170
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_R1_StunnedB";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_StunnedB) // FUNCTION: SHH 0x10a361c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedB, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a36260
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a36280


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedB, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a362b0
SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_StunnedB, char_script_Nurse) // FUNCTION: SHH 0x10a362d0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_StunnedB)


// Light hit from the left while the nurse is stunned. The only one of the four that makes a noise for the AI.
short sq_idx_Nurse_R1_StunnedL;
SCRIPT_SEQUENCE(seq_Nurse_R1_StunnedL, char_script_Nurse, "Nurse_R1_StunnedL", sq_idx_Nurse_R1_StunnedL) // FUNCTION: SHH 0x10a36300

SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_StunnedL) // FUNCTION: SHH 0x10a36350
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_R1_StunnedL";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_StunnedL) // FUNCTION: SHH 0x10a363a0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedL, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a36460
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false);) // FUNCTION: SHH 0x10a36480


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a364c0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedL, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a364f0
SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_StunnedL, char_script_Nurse) // FUNCTION: SHH 0x10a36510

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_StunnedL)


// Light hit from the right while the nurse is stunned. Goes back to the stunned idle clip.
short sq_idx_Nurse_R1_StunnedR;
SCRIPT_SEQUENCE(seq_Nurse_R1_StunnedR, char_script_Nurse, "Nurse_R1_StunnedR", sq_idx_Nurse_R1_StunnedR) // FUNCTION: SHH 0x10a36540

SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_StunnedR) // FUNCTION: SHH 0x10a36590
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_R1_StunnedR";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_StunnedR) // FUNCTION: SHH 0x10a365e0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a36680
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a366a0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedR, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a366d0
SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_StunnedR, char_script_Nurse) // FUNCTION: SHH 0x10a366f0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_StunnedR)

// Heavy hit (R4) from the front that throws a stunned nurse on her back. The fall leads to OnBack_Death if she
// has no health left at frame 5, otherwise to OnBack, from which she gets up.
short sq_idx_Nurse_R4_StunnedF;
SCRIPT_SEQUENCE(seq_Nurse_R4_StunnedF, char_script_Nurse, "Nurse_R4_StunnedF", sq_idx_Nurse_R4_StunnedF) // FUNCTION: SHH 0x10a36720

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_StunnedF) // FUNCTION: SHH 0x10a36770
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_R4_StunnedF";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_StunnedF) // FUNCTION: SHH 0x10a367c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a369e0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true;
		c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a36a00


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a36a40


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnBack_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnBack, 0, 10, false); }) // FUNCTION: SHH 0x10a36a80





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a36ae0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a36b00



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TFrameRangeCondition condition(6, 19, -1), ) // FUNCTION: SHH 0x10a36b30
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TFrameRangeCondition condition(20, 20, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a36b50


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x10a36b80
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_StunnedF, char_script_Nurse) // FUNCTION: SHH 0x10a36ba0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_StunnedF)

// Throws a stunned nurse on her back after a heavy hit from the left. Dead or alive, she goes on as in
// R4_StunnedF.
short sq_idx_Nurse_R4_StunnedL;
SCRIPT_SEQUENCE(seq_Nurse_R4_StunnedL, char_script_Nurse, "Nurse_R4_StunnedL", sq_idx_Nurse_R4_StunnedL) // FUNCTION: SHH 0x10a36bd0

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_StunnedL) // FUNCTION: SHH 0x10a36c20
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_R4_StunnedL";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_StunnedL) // FUNCTION: SHH 0x10a36c70
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a36e90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a36eb0





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a36f10


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnBack_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnBack, 0, 10, false); }) // FUNCTION: SHH 0x10a36f50





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a36fb0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a36fd0



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TFrameRangeCondition condition(6, 16, -1), ) // FUNCTION: SHH 0x10a37000
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TFrameRangeCondition condition(17, 17, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a37020


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TFrameRangeCondition condition(18, -1, -1), ) // FUNCTION: SHH 0x10a37050
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_StunnedL, char_script_Nurse) // FUNCTION: SHH 0x10a37070

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_StunnedL)

// Throws a stunned nurse on her back after a heavy hit from the right. Dead or alive, she goes on as in
// R4_StunnedF.
short sq_idx_Nurse_R4_StunnedR;
SCRIPT_SEQUENCE(seq_Nurse_R4_StunnedR, char_script_Nurse, "Nurse_R4_StunnedR", sq_idx_Nurse_R4_StunnedR) // FUNCTION: SHH 0x10a370a0

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_StunnedR) // FUNCTION: SHH 0x10a370f0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_R4_StunnedR";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_StunnedR) // FUNCTION: SHH 0x10a37140
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a37360
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a37380





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a373e0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnBack_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnBack, 0, 10, false); }) // FUNCTION: SHH 0x10a37420





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a37480
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a374a0



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TFrameRangeCondition condition(6, 17, -1), ) // FUNCTION: SHH 0x10a374d0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TFrameRangeCondition condition(18, 18, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a374f0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TFrameRangeCondition condition(19, -1, -1), ) // FUNCTION: SHH 0x10a37520
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_StunnedR, char_script_Nurse) // FUNCTION: SHH 0x10a37540

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_StunnedR)


// Heavy hit from behind that throws a stunned nurse on her face, where she either dies or later gets up.
short sq_idx_Nurse_R4_StunnedB;
SCRIPT_SEQUENCE(seq_Nurse_R4_StunnedB, char_script_Nurse, "Nurse_R4_StunnedB", sq_idx_Nurse_R4_StunnedB) // FUNCTION: SHH 0x10a37570

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_StunnedB) // FUNCTION: SHH 0x10a375c0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_R4_StunnedB";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_StunnedB) // FUNCTION: SHH 0x10a37610
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a37830
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a37850





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a378b0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnFront_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnFront, 0, 10, false); }) // FUNCTION: SHH 0x10a378f0





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a37950
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a37970



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TFrameRangeCondition condition(6, 11, -1), ) // FUNCTION: SHH 0x10a379a0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TFrameRangeCondition condition(12, 12, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a379c0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TFrameRangeCondition condition(13, -1, -1), ) // FUNCTION: SHH 0x10a379f0
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_StunnedB, char_script_Nurse) // FUNCTION: SHH 0x10a37a10

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_StunnedB)

// The nurse staggers, turning towards her target at first, and sinks into the stunned idle clip. From frame 41
// she counts as stunned.
short sq_idx_Nurse_Stunned;
SCRIPT_SEQUENCE(seq_Nurse_Stunned, char_script_Nurse, "Nurse_Stunned", sq_idx_Nurse_Stunned) // FUNCTION: SHH 0x10a37a40

SCRIPT_SEQUENCE_INIT(seq_Nurse_Stunned) // FUNCTION: SHH 0x10a37a90
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_stunned_f_trans";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Stunned) // FUNCTION: SHH 0x10a37ad0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a37ca0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x10a37cc0



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a37d10


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a37d40


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned, char_script_Nurse, TFrameRangeCondition condition(0, 10, -1), c.Rotate_FaceTarget(c.stalkTarget, 100.0f, 0, 0.0f);) // FUNCTION: SHH 0x10a37d70


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned, char_script_Nurse, TFrameRangeCondition condition(11, 40, -1), ) // FUNCTION: SHH 0x10a37db0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned, char_script_Nurse, TFrameRangeCondition condition(41, 41, 0),
		c.CurSequence_SetCategory(38, true, -1);

		c.GrowingBound_Enable(false, 0, 0.1f);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned, char_script_Nurse, TFrameRangeCondition condition(42, -1, -1), ) // FUNCTION: SHH 0x10a37dd0 // FUNCTION: SHH 0x10a37e10
SCRIPT_SEQUENCE_TICK(seq_Nurse_Stunned, char_script_Nurse) // FUNCTION: SHH 0x10a37e30

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Stunned)


// Waits in the stunned pose for one clip and then recovers. Gives back 50 stun points when it starts.
short sq_idx_Nurse_Stunned_Idle;
SCRIPT_SEQUENCE(seq_Nurse_Stunned_Idle, char_script_Nurse, "Nurse_Stunned_Idle", sq_idx_Nurse_Stunned_Idle) // FUNCTION: SHH 0x10a37e60

SCRIPT_SEQUENCE_INIT(seq_Nurse_Stunned_Idle) // FUNCTION: SHH 0x10a37eb0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "nrs_stunned_idle";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Stunned_Idle) // FUNCTION: SHH 0x10a37f00
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned_Idle, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a37fc0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned_Idle, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Stun_Change(50.0f);) // FUNCTION: SHH 0x10a37fe0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned_Idle, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned_Getup, 0, 10, false);) // FUNCTION: SHH 0x10a38010


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned_Idle, char_script_Nurse, TFrameRangeCondition condition(0, 60, -1), ) // FUNCTION: SHH 0x10a38040
SCRIPT_SEQUENCE_TICK(seq_Nurse_Stunned_Idle, char_script_Nurse) // FUNCTION: SHH 0x10a38060

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Stunned_Idle)

// Recovers from the stunned pose at double speed and returns to the normal behaviour.
short sq_idx_Nurse_Stunned_Getup;
SCRIPT_SEQUENCE(seq_Nurse_Stunned_Getup, char_script_Nurse, "Nurse_Stunned_Getup", sq_idx_Nurse_Stunned_Getup) // FUNCTION: SHH 0x10a38090

SCRIPT_SEQUENCE_INIT(seq_Nurse_Stunned_Getup) // FUNCTION: SHH 0x10a380e0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_stunned_idle_trans";
	m_speed = 2.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Stunned_Getup) // FUNCTION: SHH 0x10a38120
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned_Getup, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a381c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned_Getup, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a381e0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned_Getup, char_script_Nurse, TFrameRangeCondition condition(-1, 25, -1), ) // FUNCTION: SHH 0x10a38210
SCRIPT_SEQUENCE_TICK(seq_Nurse_Stunned_Getup, char_script_Nurse) // FUNCTION: SHH 0x10a38230

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Stunned_Getup)

// Heavy high hit (R4) from the front that throws the nurse on her back. The fall leads to OnBack_Death if she
// has no health left at frame 5, otherwise to OnBack, from which she gets up.
short sq_idx_Nurse_R4_HighF;
SCRIPT_SEQUENCE(seq_Nurse_R4_HighF, char_script_Nurse, "Nurse_R4_HighF", sq_idx_Nurse_R4_HighF) // FUNCTION: SHH 0x10a38260

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_HighF) // FUNCTION: SHH 0x10a382b0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NRS_R4_HighF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_HighF) // FUNCTION: SHH 0x10a382f0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a38510
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true;
		c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a38530


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a38570


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnBack_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnBack, 0, 10, false); }) // FUNCTION: SHH 0x10a385b0





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a38610
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a38630



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TFrameRangeCondition condition(6, 30, -1), ) // FUNCTION: SHH 0x10a38660
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TFrameRangeCondition condition(31, 31, 0),
		c.CurSequence_SetCategory(14, true, -1);
		c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a38680
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TFrameRangeCondition condition(32, -1, -1), ) // FUNCTION: SHH 0x10a386c0
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_HighF, char_script_Nurse) // FUNCTION: SHH 0x10a386e0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_HighF)

// Heavy high hit from the left. The clip also turns the nurse, and she lands on her face, where she dies or
// later gets up.
short sq_idx_Nurse_R4_HighL;
SCRIPT_SEQUENCE(seq_Nurse_R4_HighL, char_script_Nurse, "Nurse_R4_HighL", sq_idx_Nurse_R4_HighL) // FUNCTION: SHH 0x10a38710

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_HighL) // FUNCTION: SHH 0x10a38760
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NRS_R4_HighFL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_HighL) // FUNCTION: SHH 0x10a387a0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a389c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true;
		c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a389e0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a38a20


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnFront_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnFront, 0, 10, false); }) // FUNCTION: SHH 0x10a38a60





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a38ac0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a38ae0



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TFrameRangeCondition condition(6, 30, -1), ) // FUNCTION: SHH 0x10a38b10
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TFrameRangeCondition condition(31, 31, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a38b30


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TFrameRangeCondition condition(32, -1, -1), ) // FUNCTION: SHH 0x10a38b60
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_HighL, char_script_Nurse) // FUNCTION: SHH 0x10a38b80
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_HighL)

// Heavy high hit from the right. The clip also turns the nurse, and she lands on her face, where she dies or
// later gets up.
short sq_idx_Nurse_R4_HighR;
SCRIPT_SEQUENCE(seq_Nurse_R4_HighR, char_script_Nurse, "Nurse_R4_HighR", sq_idx_Nurse_R4_HighR) // FUNCTION: SHH 0x10a38bc0

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_HighR) // FUNCTION: SHH 0x10a38c10
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NRS_R4_HighFR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_HighR) // FUNCTION: SHH 0x10a38c50
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a38e70
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a38e90





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a38ef0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnFront_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnFront, 0, 10, false); }) // FUNCTION: SHH 0x10a38f30





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a38f90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a38fb0



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TFrameRangeCondition condition(6, 30, -1), ) // FUNCTION: SHH 0x10a38fe0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TFrameRangeCondition condition(31, 31, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a39000


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TFrameRangeCondition condition(32, -1, -1), ) // FUNCTION: SHH 0x10a39030
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_HighR, char_script_Nurse) // FUNCTION: SHH 0x10a39050
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_HighR)

// Heavy low hit from the front. The nurse falls on her face, where she dies if she has no health left, or later
// gets up.
short sq_idx_Nurse_R4_LowF;
SCRIPT_SEQUENCE(seq_Nurse_R4_LowF, char_script_Nurse, "Nurse_R4_LowF", sq_idx_Nurse_R4_LowF) // FUNCTION: SHH 0x10a39090

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_LowF) // FUNCTION: SHH 0x10a390e0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NRS_R4_LowF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_LowF) // FUNCTION: SHH 0x10a39120
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a39340
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a39360





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a393c0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnFront_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnFront, 0, 10, false); }) // FUNCTION: SHH 0x10a39400





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a39460
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a39480



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TFrameRangeCondition condition(6, 27, -1), ) // FUNCTION: SHH 0x10a394b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TFrameRangeCondition condition(28, 28, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a394d0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TFrameRangeCondition condition(29, -1, -1), ) // FUNCTION: SHH 0x10a39500
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_LowF, char_script_Nurse) // FUNCTION: SHH 0x10a39520

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_LowF)


// The fall of R4_LowF with OnFront_Death as its only follow-up; her health is not checked. A nurse with no
// health left does not get there: the death state replaces this clip with the default death clip.
short sq_idx_Nurse_R4_LowF_Death;
SCRIPT_SEQUENCE(seq_Nurse_R4_LowF_Death, char_script_Nurse, "Nurse_R4_LowF_Death", sq_idx_Nurse_R4_LowF_Death) // FUNCTION: SHH 0x10a39550

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_LowF_Death) // FUNCTION: SHH 0x10a395a0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NRS_R4_LowF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_LowF_Death) // FUNCTION: SHH 0x10a395e0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF_Death, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a39760
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a39780




	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a397d0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_OnFront_Death, 0, 10, false);) // FUNCTION: SHH 0x10a39800



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF_Death, char_script_Nurse, TFrameRangeCondition condition(0, 27, -1), ) // FUNCTION: SHH 0x10a39830
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF_Death, char_script_Nurse, TFrameRangeCondition condition(28, 28, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a39850


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF_Death, char_script_Nurse, TFrameRangeCondition condition(29, -1, -1), ) // FUNCTION: SHH 0x10a39880
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_LowF_Death, char_script_Nurse) // FUNCTION: SHH 0x10a398a0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_LowF_Death)


// Heavy high hit from behind that throws the nurse on her face. She dies there if she has no health left, or
// later gets up.
short sq_idx_Nurse_R4_HighB;
SCRIPT_SEQUENCE(seq_Nurse_R4_HighB, char_script_Nurse, "Nurse_R4_HighB", sq_idx_Nurse_R4_HighB) // FUNCTION: SHH 0x10a398d0

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_HighB) // FUNCTION: SHH 0x10a39920
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NRS_R4_HighB";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_HighB) // FUNCTION: SHH 0x10a39960
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a39b80
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a39ba0





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a39c00


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnFront_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnFront, 0, 10, false); }) // FUNCTION: SHH 0x10a39c40






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a39ca0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a39cc0



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TFrameRangeCondition condition(6, 23, -1), ) // FUNCTION: SHH 0x10a39cf0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TFrameRangeCondition condition(24, 24, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a39d10


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x10a39d40
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_HighB, char_script_Nurse) // FUNCTION: SHH 0x10a39d60

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_HighB)

// Heavy downward blow that knocks the nurse on her face, where she dies or later gets up.
short sq_idx_Nurse_R4_Splat;
SCRIPT_SEQUENCE(seq_Nurse_R4_Splat, char_script_Nurse, "Nurse_R4_Splat", sq_idx_Nurse_R4_Splat) // FUNCTION: SHH 0x10a39d90

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_Splat) // FUNCTION: SHH 0x10a39de0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NRS_R4_HighFD";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_Splat) // FUNCTION: SHH 0x10a39e20
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3a040
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a3a060





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a3a0c0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnFront_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnFront, 0, 10, false); }) // FUNCTION: SHH 0x10a3a100





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a3a160
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a3a180



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TFrameRangeCondition condition(6, 23, -1), ) // FUNCTION: SHH 0x10a3a1b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TFrameRangeCondition condition(24, 24, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a3a1d0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x10a3a200
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_Splat, char_script_Nurse) // FUNCTION: SHH 0x10a3a220

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_Splat)

// Heavy low hit from behind. The nurse falls on her back, where she dies or later gets up.
short sq_idx_Nurse_R4_LowB;
SCRIPT_SEQUENCE(seq_Nurse_R4_LowB, char_script_Nurse, "Nurse_R4_LowB", sq_idx_Nurse_R4_LowB) // FUNCTION: SHH 0x10a3a250

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_LowB) // FUNCTION: SHH 0x10a3a2a0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NRS_R4_LowB";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_LowB) // FUNCTION: SHH 0x10a3a2e0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3a500
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a3a520





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a3a580


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnBack_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnBack, 0, 10, false); }) // FUNCTION: SHH 0x10a3a5c0





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a3a620
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a3a640



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TFrameRangeCondition condition(6, 18, -1), ) // FUNCTION: SHH 0x10a3a670
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TFrameRangeCondition condition(19, 19, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a3a690


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TFrameRangeCondition condition(20, -1, -1), ) // FUNCTION: SHH 0x10a3a6c0
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_LowB, char_script_Nurse) // FUNCTION: SHH 0x10a3a6e0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_LowB)

// Lies on her back for one clip, then gets up.
short sq_idx_Nurse_OnBack;
SCRIPT_SEQUENCE(seq_Nurse_OnBack, char_script_Nurse, "Nurse_OnBack", sq_idx_Nurse_OnBack) // FUNCTION: SHH 0x10a3a710

SCRIPT_SEQUENCE_INIT(seq_Nurse_OnBack) // FUNCTION: SHH 0x10a3a760
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_OnBack";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_OnBack) // FUNCTION: SHH 0x10a3a7b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3a930
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 1.0f);) // FUNCTION: SHH 0x10a3a950


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a3a980


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_OnBack_Getup, 0, 10, false);) // FUNCTION: SHH 0x10a3a9b0



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack, char_script_Nurse, TFrameRangeCondition condition(0, 27, -1), ) // FUNCTION: SHH 0x10a3a9e0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack, char_script_Nurse, TFrameRangeCondition condition(28, 28, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a3aa00


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack, char_script_Nurse, TFrameRangeCondition condition(29, -1, -1), ) // FUNCTION: SHH 0x10a3aa30
SCRIPT_SEQUENCE_TICK(seq_Nurse_OnBack, char_script_Nurse) // FUNCTION: SHH 0x10a3aa50

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_OnBack)

// Hit while lying on her back. Without health left she goes to OnBack_Death at once. Otherwise she gets up,
// starting at frame 71 of the get-up clip.
short sq_idx_Nurse_OnBack_React;
SCRIPT_SEQUENCE(seq_Nurse_OnBack_React, char_script_Nurse, "Nurse_OnBack_React", sq_idx_Nurse_OnBack_React) // FUNCTION: SHH 0x10a3aa80

SCRIPT_SEQUENCE_INIT(seq_Nurse_OnBack_React) // FUNCTION: SHH 0x10a3aad0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_R_OnBack";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_OnBack_React) // FUNCTION: SHH 0x10a3ab20
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_React, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3abe0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_React, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_Nurse_OnBack_Death, 0, 10, false); }) // FUNCTION: SHH 0x10a3ac00




	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_React, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_OnBack_Getup, 71, 10, false);) // FUNCTION: SHH 0x10a3ac60


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_React, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a3ac90
SCRIPT_SEQUENCE_TICK(seq_Nurse_OnBack_React, char_script_Nurse) // FUNCTION: SHH 0x10a3acb0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_OnBack_React)


// Dies while lying on her back. The death state freezes the clip 5 ticks before its end, so she stays down.
short sq_idx_Nurse_OnBack_Death;
SCRIPT_SEQUENCE(seq_Nurse_OnBack_Death, char_script_Nurse, "Nurse_OnBack_Death", sq_idx_Nurse_OnBack_Death) // FUNCTION: SHH 0x10a3ace0

SCRIPT_SEQUENCE_INIT(seq_Nurse_OnBack_Death) // FUNCTION: SHH 0x10a3ad30
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_D_OnBack";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_OnBack_Death) // FUNCTION: SHH 0x10a3ad80
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Death, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3ae60


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bPlayOnGroundDeath = false;

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10a3ae80
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10a3aeb0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_OnBack, 0, 10, false);) // FUNCTION: SHH 0x10a3aed0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Death, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a3af00
SCRIPT_SEQUENCE_TICK(seq_Nurse_OnBack_Death, char_script_Nurse) // FUNCTION: SHH 0x10a3af20

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_OnBack_Death)


// Gets up from her back. From frame 88 she no longer counts as knocked down.
short sq_idx_Nurse_OnBack_Getup;
SCRIPT_SEQUENCE(seq_Nurse_OnBack_Getup, char_script_Nurse, "Nurse_OnBack_Getup", sq_idx_Nurse_OnBack_Getup) // FUNCTION: SHH 0x10a3af50

SCRIPT_SEQUENCE_INIT(seq_Nurse_OnBack_Getup) // FUNCTION: SHH 0x10a3afa0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_OnBack_Recovery";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_OnBack_Getup) // FUNCTION: SHH 0x10a3aff0

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Getup, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3b130
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Getup, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a3b150


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Getup, char_script_Nurse, TFrameRangeCondition condition(0, 87, -1), ) // FUNCTION: SHH 0x10a3b180
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Getup, char_script_Nurse, TFrameRangeCondition condition(88, 88, 0), c.CurSequence_SetCategory(14, false, -1);) // FUNCTION: SHH 0x10a3b1a0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Getup, char_script_Nurse, TFrameRangeCondition condition(89, -1, -1), ) // FUNCTION: SHH 0x10a3b1d0
SCRIPT_SEQUENCE_TICK(seq_Nurse_OnBack_Getup, char_script_Nurse) // FUNCTION: SHH 0x10a3b1f0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_OnBack_Getup)


// Lies on her face for one clip, then gets up.
short sq_idx_Nurse_OnFront;
SCRIPT_SEQUENCE(seq_Nurse_OnFront, char_script_Nurse, "Nurse_OnFront", sq_idx_Nurse_OnFront) // FUNCTION: SHH 0x10a3b220

SCRIPT_SEQUENCE_INIT(seq_Nurse_OnFront) // FUNCTION: SHH 0x10a3b270
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_OnFront";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_OnFront) // FUNCTION: SHH 0x10a3b2c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3b440
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 1.0f);) // FUNCTION: SHH 0x10a3b460


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a3b490



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_OnFront_Getup, 0, 10, false);) // FUNCTION: SHH 0x10a3b4c0



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront, char_script_Nurse, TFrameRangeCondition condition(0, 27, -1), ) // FUNCTION: SHH 0x10a3b4f0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront, char_script_Nurse, TFrameRangeCondition condition(28, 28, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a3b510


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront, char_script_Nurse, TFrameRangeCondition condition(29, -1, -1), ) // FUNCTION: SHH 0x10a3b540
SCRIPT_SEQUENCE_TICK(seq_Nurse_OnFront, char_script_Nurse) // FUNCTION: SHH 0x10a3b560

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_OnFront)


// Hit while lying on her face. Without health left she goes to OnFront_Death at once. Otherwise she gets up,
// starting at frame 71 of the get-up clip.
short sq_idx_Nurse_OnFront_React;
SCRIPT_SEQUENCE(seq_Nurse_OnFront_React, char_script_Nurse, "Nurse_OnFront_React", sq_idx_Nurse_OnFront_React) // FUNCTION: SHH 0x10a3b590

SCRIPT_SEQUENCE_INIT(seq_Nurse_OnFront_React) // FUNCTION: SHH 0x10a3b5e0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_R_OnFront";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_OnFront_React) // FUNCTION: SHH 0x10a3b630
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_React, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3b6f0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_React, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_Nurse_OnFront_Death, 0, 10, false); }) // FUNCTION: SHH 0x10a3b710




	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_React, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_OnFront_Getup, 71, 10, false);) // FUNCTION: SHH 0x10a3b770


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_React, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a3b7a0
SCRIPT_SEQUENCE_TICK(seq_Nurse_OnFront_React, char_script_Nurse) // FUNCTION: SHH 0x10a3b7c0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_OnFront_React)


// Dies while lying on her face. Has no follow-up clip.
short sq_idx_Nurse_OnFront_Death;
SCRIPT_SEQUENCE(seq_Nurse_OnFront_Death, char_script_Nurse, "Nurse_OnFront_Death", sq_idx_Nurse_OnFront_Death) // FUNCTION: SHH 0x10a3b7f0

SCRIPT_SEQUENCE_INIT(seq_Nurse_OnFront_Death) // FUNCTION: SHH 0x10a3b840
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_D_OnFront";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_OnFront_Death) // FUNCTION: SHH 0x10a3b890
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_Death, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3b910

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bPlayOnGroundDeath = false;

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10a3b930
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10a3b960

SCRIPT_SEQUENCE_TICK(seq_Nurse_OnFront_Death, char_script_Nurse) // FUNCTION: SHH 0x10a3b980

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_OnFront_Death)


// Gets up from lying on her face. From frame 85 she no longer counts as knocked down.
short sq_idx_Nurse_OnFront_Getup;
SCRIPT_SEQUENCE(seq_Nurse_OnFront_Getup, char_script_Nurse, "Nurse_OnFront_Getup", sq_idx_Nurse_OnFront_Getup) // FUNCTION: SHH 0x10a3b9b0

SCRIPT_SEQUENCE_INIT(seq_Nurse_OnFront_Getup) // FUNCTION: SHH 0x10a3ba00
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_OnFront_Recovery";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_OnFront_Getup) // FUNCTION: SHH 0x10a3ba50
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_Getup, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3bb90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_Getup, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a3bbb0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_Getup, char_script_Nurse, TFrameRangeCondition condition(0, 84, -1), ) // FUNCTION: SHH 0x10a3bbe0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_Getup, char_script_Nurse, TFrameRangeCondition condition(85, 85, 0), c.CurSequence_SetCategory(17, false, -1);) // FUNCTION: SHH 0x10a3bc00


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_Getup, char_script_Nurse, TFrameRangeCondition condition(86, -1, -1), ) // FUNCTION: SHH 0x10a3bc30
SCRIPT_SEQUENCE_TICK(seq_Nurse_OnFront_Getup, char_script_Nurse) // FUNCTION: SHH 0x10a3bc50

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_OnFront_Getup)


// Default death clip: she falls to the ground from standing.
short sq_idx_Nurse_Death;
SCRIPT_SEQUENCE(seq_Nurse_Death, char_script_Nurse, "Nurse_Death", sq_idx_Nurse_Death) // FUNCTION: SHH 0x10a3bc80

SCRIPT_SEQUENCE_INIT(seq_Nurse_Death) // FUNCTION: SHH 0x10a3bcd0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_d_falltoground";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Death) // FUNCTION: SHH 0x10a3bd10
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Death, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3bdd0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a3bdf0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a3be10


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Death, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a3be40
SCRIPT_SEQUENCE_TICK(seq_Nurse_Death, char_script_Nurse) // FUNCTION: SHH 0x10a3be60

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Death)
