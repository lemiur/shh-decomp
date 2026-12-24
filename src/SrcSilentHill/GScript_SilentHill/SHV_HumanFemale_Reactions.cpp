// SHV_HumanFemale_Reactions.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"



















































































// Elle's reactions to light (R2) and medium (R3) hits, one per line for front, back, left and right. She makes
// a noise that AI characters can hear, is pushed back, and returns to normal behavior at the end.
short sq_idx_Female_R2_Hit_High_Front;
SCRIPT_SEQUENCE(seq_Female_R2_Hit_High_Front, char_script_Human, "Female_R2_Hit_High_Front", sq_idx_Female_R2_Hit_High_Front) SCRIPT_SEQUENCE_INIT(seq_Female_R2_Hit_High_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charElle & notLevelM04")); m_animName = "ELL_R2_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Female_R2_Hit_High_Front) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_Female_R2_Hit_High_Front, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Female_R2_Hit_High_Front) short sq_idx_Female_R2_Hit_High_Back; // FUNCTION: SHH 0x10bb9ff0 // FUNCTION: SHH 0x10bba040 // FUNCTION: SHH 0x10bba0e0 // FUNCTION: SHH 0x10bba300 // FUNCTION: SHH 0x10bba320 // FUNCTION: SHH 0x10bba370 // FUNCTION: SHH 0x10bba390 // FUNCTION: SHH 0x10bba3b0 // FUNCTION: SHH 0x10bba3d0 // FUNCTION: SHH 0x10bba3f0 // FUNCTION: SHH 0x10bba410 // FUNCTION: SHH 0x10bba430 // FUNCTION: SHH 0x10bba450 // FUNCTION: SHH 0x10bba480
SCRIPT_SEQUENCE(seq_Female_R2_Hit_High_Back, char_script_Human, "Female_R2_Hit_High_Back", sq_idx_Female_R2_Hit_High_Back) SCRIPT_SEQUENCE_INIT(seq_Female_R2_Hit_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charElle & notLevelM04")); m_animName = "ELL_R2_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Female_R2_Hit_High_Back) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_Female_R2_Hit_High_Back, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Female_R2_Hit_High_Back) short sq_idx_Female_R2_Hit_High_Left; // FUNCTION: SHH 0x10bba4b0 // FUNCTION: SHH 0x10bba500 // FUNCTION: SHH 0x10bba5a0 // FUNCTION: SHH 0x10bba7c0 // FUNCTION: SHH 0x10bba7e0 // FUNCTION: SHH 0x10bba830 // FUNCTION: SHH 0x10bba850 // FUNCTION: SHH 0x10bba870 // FUNCTION: SHH 0x10bba890 // FUNCTION: SHH 0x10bba8b0 // FUNCTION: SHH 0x10bba8d0 // FUNCTION: SHH 0x10bba8f0 // FUNCTION: SHH 0x10bba910 // FUNCTION: SHH 0x10bba940
SCRIPT_SEQUENCE(seq_Female_R2_Hit_High_Left, char_script_Human, "Female_R2_Hit_High_Left", sq_idx_Female_R2_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_Female_R2_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charElle & notLevelM04")); m_animName = "ELL_R2_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Female_R2_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_Female_R2_Hit_High_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Female_R2_Hit_High_Left) short sq_idx_Female_R2_Hit_High_Right; // FUNCTION: SHH 0x10bba970 // FUNCTION: SHH 0x10bba9c0 // FUNCTION: SHH 0x10bbaa60 // FUNCTION: SHH 0x10bbac80 // FUNCTION: SHH 0x10bbaca0 // FUNCTION: SHH 0x10bbacf0 // FUNCTION: SHH 0x10bbad10 // FUNCTION: SHH 0x10bbad30 // FUNCTION: SHH 0x10bbad50 // FUNCTION: SHH 0x10bbad70 // FUNCTION: SHH 0x10bbad90 // FUNCTION: SHH 0x10bbadb0 // FUNCTION: SHH 0x10bbadd0 // FUNCTION: SHH 0x10bbae00
SCRIPT_SEQUENCE(seq_Female_R2_Hit_High_Right, char_script_Human, "Female_R2_Hit_High_Right", sq_idx_Female_R2_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_Female_R2_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charElle & notLevelM04")); m_animName = "ELL_R2_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Female_R2_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_Female_R2_Hit_High_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Female_R2_Hit_High_Right) // FUNCTION: SHH 0x10bbae30 // FUNCTION: SHH 0x10bbae80 // FUNCTION: SHH 0x10bbaf20 // FUNCTION: SHH 0x10bbb140 // FUNCTION: SHH 0x10bbb160 // FUNCTION: SHH 0x10bbb1b0 // FUNCTION: SHH 0x10bbb1d0 // FUNCTION: SHH 0x10bbb1f0 // FUNCTION: SHH 0x10bbb210 // FUNCTION: SHH 0x10bbb230 // FUNCTION: SHH 0x10bbb250 // FUNCTION: SHH 0x10bbb270 // FUNCTION: SHH 0x10bbb290 // FUNCTION: SHH 0x10bbb2c0
short sq_idx_Female_R3_Hit_High_Front;
SCRIPT_SEQUENCE(seq_Female_R3_Hit_High_Front, char_script_Human, "Female_R3_Hit_High_Front", sq_idx_Female_R3_Hit_High_Front) SCRIPT_SEQUENCE_INIT(seq_Female_R3_Hit_High_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charElle & notLevelM04")); m_animName = "ELL_R3_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Female_R3_Hit_High_Front) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Front, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_Female_R3_Hit_High_Front, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Female_R3_Hit_High_Front) short sq_idx_Female_R3_Hit_High_Back; // FUNCTION: SHH 0x10bbb2f0 // FUNCTION: SHH 0x10bbb340 // FUNCTION: SHH 0x10bbb3e0 // FUNCTION: SHH 0x10bbb4c0 // FUNCTION: SHH 0x10bbb4e0 // FUNCTION: SHH 0x10bbb530 // FUNCTION: SHH 0x10bbb550 // FUNCTION: SHH 0x10bbb570 // FUNCTION: SHH 0x10bbb5a0
SCRIPT_SEQUENCE(seq_Female_R3_Hit_High_Back, char_script_Human, "Female_R3_Hit_High_Back", sq_idx_Female_R3_Hit_High_Back) SCRIPT_SEQUENCE_INIT(seq_Female_R3_Hit_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charElle & notLevelM04")); m_animName = "ELL_R3_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Female_R3_Hit_High_Back) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_Female_R3_Hit_High_Back, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Female_R3_Hit_High_Back) short sq_idx_Female_R3_Hit_High_Left; // FUNCTION: SHH 0x10bbb5d0 // FUNCTION: SHH 0x10bbb620 // FUNCTION: SHH 0x10bbb6c0 // FUNCTION: SHH 0x10bbb7a0 // FUNCTION: SHH 0x10bbb7c0 // FUNCTION: SHH 0x10bbb810 // FUNCTION: SHH 0x10bbb830 // FUNCTION: SHH 0x10bbb850 // FUNCTION: SHH 0x10bbb880
SCRIPT_SEQUENCE(seq_Female_R3_Hit_High_Left, char_script_Human, "Female_R3_Hit_High_Left", sq_idx_Female_R3_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_Female_R3_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charElle & notLevelM04")); m_animName = "ELL_R3_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Female_R3_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_Female_R3_Hit_High_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Female_R3_Hit_High_Left) short sq_idx_Female_R3_Hit_High_Right; // FUNCTION: SHH 0x10bbb8b0 // FUNCTION: SHH 0x10bbb900 // FUNCTION: SHH 0x10bbb9a0 // FUNCTION: SHH 0x10bbba80 // FUNCTION: SHH 0x10bbbaa0 // FUNCTION: SHH 0x10bbbaf0 // FUNCTION: SHH 0x10bbbb10 // FUNCTION: SHH 0x10bbbb30 // FUNCTION: SHH 0x10bbbb60
SCRIPT_SEQUENCE(seq_Female_R3_Hit_High_Right, char_script_Human, "Female_R3_Hit_High_Right", sq_idx_Female_R3_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_Female_R3_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charElle & notLevelM04")); m_animName = "ELL_R3_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Female_R3_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_Female_R3_Hit_High_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Female_R3_Hit_High_Right) // FUNCTION: SHH 0x10bbbb90 // FUNCTION: SHH 0x10bbbbe0 // FUNCTION: SHH 0x10bbbc80 // FUNCTION: SHH 0x10bbbd60 // FUNCTION: SHH 0x10bbbd80 // FUNCTION: SHH 0x10bbbdd0 // FUNCTION: SHH 0x10bbbdf0 // FUNCTION: SHH 0x10bbbe10 // FUNCTION: SHH 0x10bbbe40







// Elle's reaction to a heavy hit from the front: she falls on her back and goes on to Female_OnBack_Idle. From
// frame 35 on she counts as knocked down.
short sq_idx_Female_R4_Hit_High_Front;
SCRIPT_SEQUENCE(seq_Female_R4_Hit_High_Front, char_script_Human, "Female_R4_Hit_High_Front", sq_idx_Female_R4_Hit_High_Front) // FUNCTION: SHH 0x10bbbe70

SCRIPT_SEQUENCE_INIT(seq_Female_R4_Hit_High_Front) // FUNCTION: SHH 0x10bbbec0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighF";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Female_R4_Hit_High_Front) // FUNCTION: SHH 0x10bbbf60
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbc0c0
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction();) // FUNCTION: SHH 0x10bbc0e0


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10bbc100


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x10bbc130
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.SetSqCat(14, true);) // FUNCTION: SHH 0x10bbc150


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(36, -1, -1), ) // FUNCTION: SHH 0x10bbc180
SCRIPT_SEQUENCE_TICK(seq_Female_R4_Hit_High_Front, char_script_Human) // FUNCTION: SHH 0x10bbc1a0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_R4_Hit_High_Front)

// Heavy hit from the front left: Elle falls and goes on to Female_OnBack_Idle. Switches the normal death
// animation off, since she is already down, and does not switch it on again at the end.
short sq_idx_Female_R4_Hit_High_Front_Left;
SCRIPT_SEQUENCE(seq_Female_R4_Hit_High_Front_Left, char_script_Human, "Female_R4_Hit_High_Front_Left", sq_idx_Female_R4_Hit_High_Front_Left) // FUNCTION: SHH 0x10bbc1d0

SCRIPT_SEQUENCE_INIT(seq_Female_R4_Hit_High_Front_Left) // FUNCTION: SHH 0x10bbc220
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighBL";



SCRIPT_SEQUENCE_EVENTS(seq_Female_R4_Hit_High_Front_Left) // FUNCTION: SHH 0x10bbc2c0
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbc380
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true; c.SnapFriction();) // FUNCTION: SHH 0x10bbc3a0


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10bbc3d0


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bbc400
SCRIPT_SEQUENCE_TICK(seq_Female_R4_Hit_High_Front_Left, char_script_Human) // FUNCTION: SHH 0x10bbc420

SCRIPT_SEQUENCE_INSTANCE(seq_Female_R4_Hit_High_Front_Left)

// Heavy hit from the front right: like the front-left one, except that she counts as knocked face down,
// although she also ends in Female_OnBack_Idle.
short sq_idx_Female_R4_Hit_High_Front_Right;
SCRIPT_SEQUENCE(seq_Female_R4_Hit_High_Front_Right, char_script_Human, "Female_R4_Hit_High_Front_Right", sq_idx_Female_R4_Hit_High_Front_Right) // FUNCTION: SHH 0x10bbc450

SCRIPT_SEQUENCE_INIT(seq_Female_R4_Hit_High_Front_Right) // FUNCTION: SHH 0x10bbc4a0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighBR";



SCRIPT_SEQUENCE_EVENTS(seq_Female_R4_Hit_High_Front_Right) // FUNCTION: SHH 0x10bbc540
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbc600
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true; c.SnapFriction();) // FUNCTION: SHH 0x10bbc620


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10bbc650


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bbc680
SCRIPT_SEQUENCE_TICK(seq_Female_R4_Hit_High_Front_Right, char_script_Human) // FUNCTION: SHH 0x10bbc6a0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_R4_Hit_High_Front_Right)


// Elle's reaction to a heavy hit from behind: she falls on her face and goes on to Female_OnFront_Idle. From
// frame 35 on she counts as knocked face down.
short sq_idx_Female_R4_Hit_High_Back;
SCRIPT_SEQUENCE(seq_Female_R4_Hit_High_Back, char_script_Human, "Female_R4_Hit_High_Back", sq_idx_Female_R4_Hit_High_Back) // FUNCTION: SHH 0x10bbc6d0

SCRIPT_SEQUENCE_INIT(seq_Female_R4_Hit_High_Back) // FUNCTION: SHH 0x10bbc720
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighB";


SCRIPT_SEQUENCE_EVENTS(seq_Female_R4_Hit_High_Back) // FUNCTION: SHH 0x10bbc7b0
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbc910
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction();) // FUNCTION: SHH 0x10bbc930


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnFront_Idle, 0, 10, false);) // FUNCTION: SHH 0x10bbc950


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x10bbc980
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.SetSqCat(17, true);) // FUNCTION: SHH 0x10bbc9a0


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(36, -1, -1), ) // FUNCTION: SHH 0x10bbc9d0
SCRIPT_SEQUENCE_TICK(seq_Female_R4_Hit_High_Back, char_script_Human) // FUNCTION: SHH 0x10bbc9f0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_R4_Hit_High_Back)

// Heavy hit from behind on the left: Elle goes on to Female_OnFront_Idle, with the normal death animation
// switched off. During the fall she counts as knocked down, not as face down.
short sq_idx_Female_R4_Hit_High_Back_Left;
SCRIPT_SEQUENCE(seq_Female_R4_Hit_High_Back_Left, char_script_Human, "Female_R4_Hit_High_Back_Left", sq_idx_Female_R4_Hit_High_Back_Left) // FUNCTION: SHH 0x10bbca20

SCRIPT_SEQUENCE_INIT(seq_Female_R4_Hit_High_Back_Left) // FUNCTION: SHH 0x10bbca70
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighFL";



SCRIPT_SEQUENCE_EVENTS(seq_Female_R4_Hit_High_Back_Left) // FUNCTION: SHH 0x10bbcb10
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbcbd0
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true; c.SnapFriction();) // FUNCTION: SHH 0x10bbcbf0


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnFront_Idle, 0, 10, false);) // FUNCTION: SHH 0x10bbcc20


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back_Left, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bbcc50
SCRIPT_SEQUENCE_TICK(seq_Female_R4_Hit_High_Back_Left, char_script_Human) // FUNCTION: SHH 0x10bbcc70

SCRIPT_SEQUENCE_INSTANCE(seq_Female_R4_Hit_High_Back_Left)

// Heavy hit from behind on the right: Elle falls on her face and goes on to Female_OnFront_Idle, with the
// normal death animation switched off.
short sq_idx_Female_R4_Hit_High_Back_Right;
SCRIPT_SEQUENCE(seq_Female_R4_Hit_High_Back_Right, char_script_Human, "Female_R4_Hit_High_Back_Right", sq_idx_Female_R4_Hit_High_Back_Right) // FUNCTION: SHH 0x10bbcca0

SCRIPT_SEQUENCE_INIT(seq_Female_R4_Hit_High_Back_Right) // FUNCTION: SHH 0x10bbccf0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighFR";



SCRIPT_SEQUENCE_EVENTS(seq_Female_R4_Hit_High_Back_Right) // FUNCTION: SHH 0x10bbcd90
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbce50
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true; c.SnapFriction();) // FUNCTION: SHH 0x10bbce70


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnFront_Idle, 0, 10, false);) // FUNCTION: SHH 0x10bbcea0


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back_Right, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bbced0
SCRIPT_SEQUENCE_TICK(seq_Female_R4_Hit_High_Back_Right, char_script_Human) // FUNCTION: SHH 0x10bbcef0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_R4_Hit_High_Back_Right)











// Elle lies on her back for a moment (65 ticks), then gets up. When she is player-controlled, a button press or
// the stick gets her up sooner. With no health left she goes to Female_OnBack_Dead.
short sq_idx_Female_OnBack_Idle;
SCRIPT_SEQUENCE(seq_Female_OnBack_Idle, char_script_Human, "Female_OnBack_Idle", sq_idx_Female_OnBack_Idle) // FUNCTION: SHH 0x10bbcf20

SCRIPT_SEQUENCE_INIT(seq_Female_OnBack_Idle) // FUNCTION: SHH 0x10bbcf70
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Idle_OnBack";


SCRIPT_SEQUENCE_EVENTS(seq_Female_OnBack_Idle) // FUNCTION: SHH 0x10bbd000
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbd160
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_Female_OnBack_Dead, 0, 10, false); }) // FUNCTION: SHH 0x10bbd180





	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnBack_GetUp, 0, 10, false);) // FUNCTION: SHH 0x10bbd1d0


	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Idle, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10bbd200
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Idle, char_script_Human, TFrameRangeCondition condition(0, 1, 65), ) // FUNCTION: SHH 0x10bbd220
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Idle, char_script_Human, TFrameRangeCondition condition(1, 1, 0), ) // FUNCTION: SHH 0x10bbd240
SCRIPT_SEQUENCE_TICK(seq_Female_OnBack_Idle, char_script_Human) // FUNCTION: SHH 0x10bbd260
	if (c.Player_Controlled()) { c.AI_Blend(c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min), sq_idx_Female_OnBack_GetUp, 0, 10, false, 24); }


SCRIPT_SEQUENCE_INSTANCE(seq_Female_OnBack_Idle)

// Elle lies on her face for a moment (65 ticks), then gets up; the player can shorten it with a button or the
// stick. With no health left she goes to Female_OnFront_Dead.
short sq_idx_Female_OnFront_Idle;
SCRIPT_SEQUENCE(seq_Female_OnFront_Idle, char_script_Human, "Female_OnFront_Idle", sq_idx_Female_OnFront_Idle) // FUNCTION: SHH 0x10bbd390

SCRIPT_SEQUENCE_INIT(seq_Female_OnFront_Idle) // FUNCTION: SHH 0x10bbd3e0
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Idle_OnFront";


SCRIPT_SEQUENCE_EVENTS(seq_Female_OnFront_Idle) // FUNCTION: SHH 0x10bbd470
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbd5d0
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_Female_OnFront_Dead, 0, 10, false); }) // FUNCTION: SHH 0x10bbd5f0





	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnFront_GetUp, 0, 10, false);) // FUNCTION: SHH 0x10bbd640


	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Idle, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10bbd670
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Idle, char_script_Human, TFrameRangeCondition condition(0, 1, 65), ) // FUNCTION: SHH 0x10bbd690
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Idle, char_script_Human, TFrameRangeCondition condition(1, 1, 0), ) // FUNCTION: SHH 0x10bbd6b0
SCRIPT_SEQUENCE_TICK(seq_Female_OnFront_Idle, char_script_Human) // FUNCTION: SHH 0x10bbd6d0
	if (c.Player_Controlled()) { c.AI_Blend(c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min), sq_idx_Female_OnFront_GetUp, 0, 10, false, 24); }


SCRIPT_SEQUENCE_INSTANCE(seq_Female_OnFront_Idle)






// Elle lies dead on her back. After about 120 ticks the animation is frozen. The normal death animation stays
// off while this plays.
short sq_idx_Female_OnBack_Dead;
SCRIPT_SEQUENCE(seq_Female_OnBack_Dead, char_script_Human, "Female_OnBack_Dead", sq_idx_Female_OnBack_Dead) // FUNCTION: SHH 0x10bbd800

SCRIPT_SEQUENCE_INIT(seq_Female_OnBack_Dead) // FUNCTION: SHH 0x10bbd850
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Idle_OnBack";


SCRIPT_SEQUENCE_EVENTS(seq_Female_OnBack_Dead) // FUNCTION: SHH 0x10bbd8e0
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Dead, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbda40
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Dead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10bbda60
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Dead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10bbda80
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Dead, char_script_Human, TFrameRangeCondition condition(0, 1, -1), ) // FUNCTION: SHH 0x10bbdaa0
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Dead, char_script_Human, TFrameRangeCondition condition(1, 1, 120), ) // FUNCTION: SHH 0x10bbdac0
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Dead, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10bbdae0

SCRIPT_SEQUENCE_TICK(seq_Female_OnBack_Dead, char_script_Human) // FUNCTION: SHH 0x10bbdb10

SCRIPT_SEQUENCE_INSTANCE(seq_Female_OnBack_Dead)

// Elle lies dead on her face. After about 120 ticks the animation is frozen. The normal death animation stays
// off while this plays.
short sq_idx_Female_OnFront_Dead;
SCRIPT_SEQUENCE(seq_Female_OnFront_Dead, char_script_Human, "Female_OnFront_Dead", sq_idx_Female_OnFront_Dead) // FUNCTION: SHH 0x10bbdb40

SCRIPT_SEQUENCE_INIT(seq_Female_OnFront_Dead) // FUNCTION: SHH 0x10bbdb90
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Idle_OnFront";


SCRIPT_SEQUENCE_EVENTS(seq_Female_OnFront_Dead) // FUNCTION: SHH 0x10bbdc20
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Dead, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbdd80
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Dead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10bbdda0
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Dead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10bbddc0
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Dead, char_script_Human, TFrameRangeCondition condition(0, 1, -1), ) // FUNCTION: SHH 0x10bbdde0
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Dead, char_script_Human, TFrameRangeCondition condition(1, 1, 120), ) // FUNCTION: SHH 0x10bbde00
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Dead, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10bbde20

SCRIPT_SEQUENCE_TICK(seq_Female_OnFront_Dead, char_script_Human) // FUNCTION: SHH 0x10bbde50

SCRIPT_SEQUENCE_INSTANCE(seq_Female_OnFront_Dead)






// Elle is hit while she lies on her back: plays the end of the heavy front reaction, from frame 40, then gets
// up quickly.
short sq_idx_Female_R_OnBack;
SCRIPT_SEQUENCE(seq_Female_R_OnBack, char_script_Human, "Female_R_OnBack", sq_idx_Female_R_OnBack) // FUNCTION: SHH 0x10bbde80

SCRIPT_SEQUENCE_INIT(seq_Female_R_OnBack) // FUNCTION: SHH 0x10bbded0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighF";


SCRIPT_SEQUENCE_EVENTS(seq_Female_R_OnBack) // FUNCTION: SHH 0x10bbdf70
	SCRIPT_SEQUENCE_EVENT(seq_Female_R_OnBack, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbe010
	SCRIPT_SEQUENCE_EVENT(seq_Female_R_OnBack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnBack_GetUp_Fast, 0, 10, false);) // FUNCTION: SHH 0x10bbe030


	SCRIPT_SEQUENCE_EVENT(seq_Female_R_OnBack, char_script_Human, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x10bbe060
SCRIPT_SEQUENCE_TICK(seq_Female_R_OnBack, char_script_Human) // FUNCTION: SHH 0x10bbe080

SCRIPT_SEQUENCE_INSTANCE(seq_Female_R_OnBack)

// Elle is hit while she lies on her face: plays the end of the heavy back reaction, from frame 52, then gets up
// quickly.
short sq_idx_Female_R_OnFront;
SCRIPT_SEQUENCE(seq_Female_R_OnFront, char_script_Human, "Female_R_OnFront", sq_idx_Female_R_OnFront) // FUNCTION: SHH 0x10bbe0b0

SCRIPT_SEQUENCE_INIT(seq_Female_R_OnFront) // FUNCTION: SHH 0x10bbe100
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighB";


SCRIPT_SEQUENCE_EVENTS(seq_Female_R_OnFront) // FUNCTION: SHH 0x10bbe1a0
	SCRIPT_SEQUENCE_EVENT(seq_Female_R_OnFront, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbe240
	SCRIPT_SEQUENCE_EVENT(seq_Female_R_OnFront, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnFront_GetUp_Fast, 0, 10, false);) // FUNCTION: SHH 0x10bbe260


	SCRIPT_SEQUENCE_EVENT(seq_Female_R_OnFront, char_script_Human, TFrameRangeCondition condition(52, -1, -1), ) // FUNCTION: SHH 0x10bbe290
SCRIPT_SEQUENCE_TICK(seq_Female_R_OnFront, char_script_Human) // FUNCTION: SHH 0x10bbe2b0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_R_OnFront)






// Elle gets up from her back, then returns to normal behavior. From frame 50 on she no longer counts as knocked
// down.
short sq_idx_Female_OnBack_GetUp;
SCRIPT_SEQUENCE(seq_Female_OnBack_GetUp, char_script_Human, "Female_OnBack_GetUp", sq_idx_Female_OnBack_GetUp) // FUNCTION: SHH 0x10bbe2e0

SCRIPT_SEQUENCE_INIT(seq_Female_OnBack_GetUp) // FUNCTION: SHH 0x10bbe330
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_OnBack_Recovery";


SCRIPT_SEQUENCE_EVENTS(seq_Female_OnBack_GetUp) // FUNCTION: SHH 0x10bbe3c0
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_GetUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbe500
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_GetUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bbe520


	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_GetUp, char_script_Human, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10bbe550
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_GetUp, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.SetSqCat(14, false);) // FUNCTION: SHH 0x10bbe570


	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_GetUp, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10bbe5a0
SCRIPT_SEQUENCE_TICK(seq_Female_OnBack_GetUp, char_script_Human) // FUNCTION: SHH 0x10bbe5c0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_OnBack_GetUp)

// Elle gets up from her face, then returns to normal behavior. From frame 50 on she no longer counts as knocked
// face down.
short sq_idx_Female_OnFront_GetUp;
SCRIPT_SEQUENCE(seq_Female_OnFront_GetUp, char_script_Human, "Female_OnFront_GetUp", sq_idx_Female_OnFront_GetUp) // FUNCTION: SHH 0x10bbe5f0

SCRIPT_SEQUENCE_INIT(seq_Female_OnFront_GetUp) // FUNCTION: SHH 0x10bbe640
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_OnFront_Recovery";


SCRIPT_SEQUENCE_EVENTS(seq_Female_OnFront_GetUp) // FUNCTION: SHH 0x10bbe6d0
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_GetUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbe810
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_GetUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bbe830


	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_GetUp, char_script_Human, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10bbe860
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_GetUp, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.SetSqCat(17, false);) // FUNCTION: SHH 0x10bbe880


	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_GetUp, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10bbe8b0
SCRIPT_SEQUENCE_TICK(seq_Female_OnFront_GetUp, char_script_Human) // FUNCTION: SHH 0x10bbe8d0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_OnFront_GetUp)


// Gets Elle up from her back at 1.5 times normal speed after a hit on the ground. She does not count as knocked
// down meanwhile.
short sq_idx_Female_OnBack_GetUp_Fast;
SCRIPT_SEQUENCE(seq_Female_OnBack_GetUp_Fast, char_script_Human, "Female_OnBack_GetUp_Fast", sq_idx_Female_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10bbe900

SCRIPT_SEQUENCE_INIT(seq_Female_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10bbe950
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_OnBack_Recovery";
	m_speed = 1.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Female_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10bbe9e0
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_GetUp_Fast, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbea80
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_GetUp_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bbeaa0


	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_GetUp_Fast, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bbead0
SCRIPT_SEQUENCE_TICK(seq_Female_OnBack_GetUp_Fast, char_script_Human) // FUNCTION: SHH 0x10bbeaf0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_OnBack_GetUp_Fast)

// Gets Elle up from her face at 1.5 times normal speed after a hit on the ground. She does not count as knocked
// face down meanwhile.
short sq_idx_Female_OnFront_GetUp_Fast;
SCRIPT_SEQUENCE(seq_Female_OnFront_GetUp_Fast, char_script_Human, "Female_OnFront_GetUp_Fast", sq_idx_Female_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10bbeb20

SCRIPT_SEQUENCE_INIT(seq_Female_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10bbeb70
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_OnFront_Recovery";
	m_speed = 1.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Female_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10bbec00
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_GetUp_Fast, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbeca0
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_GetUp_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bbecc0


	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_GetUp_Fast, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bbecf0
SCRIPT_SEQUENCE_TICK(seq_Female_OnFront_GetUp_Fast, char_script_Human) // FUNCTION: SHH 0x10bbed10

SCRIPT_SEQUENCE_INSTANCE(seq_Female_OnFront_GetUp_Fast)








// Cough of Elle on an upper-body layer, over whatever else she does. It borrows Alex's clip for a light hit
// from behind and keeps the cough timer at 30 ticks as long as it plays.
short sq_idx_Female_Cough_Layer;
SCRIPT_SEQUENCE(seq_Female_Cough_Layer, char_script_Human, "Female_Cough_Layer", sq_idx_Female_Cough_Layer) // FUNCTION: SHH 0x10bbed40

SCRIPT_SEQUENCE_INIT(seq_Female_Cough_Layer) // FUNCTION: SHH 0x10bbed90
	m_defaultCategory.Set(_sqcat_reaction);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ALX_R2_HighB";
	m_boneGroup = 1;


SCRIPT_SEQUENCE_EVENTS(seq_Female_Cough_Layer) // FUNCTION: SHH 0x10bbee20
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cough_Layer, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbeea0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cough_Layer, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.tCoughTimer = 30;) // FUNCTION: SHH 0x10bbeec0

SCRIPT_SEQUENCE_TICK(seq_Female_Cough_Layer, char_script_Human) // FUNCTION: SHH 0x10bbeef0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Cough_Layer)
