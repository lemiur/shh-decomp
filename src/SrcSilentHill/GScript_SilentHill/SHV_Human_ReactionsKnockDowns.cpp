// SHV_Human_ReactionsKnockDowns.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"








short sq_idx_R4_Hit_High_Front;
SCRIPT_SEQUENCE(seq_R4_Hit_High_Front, char_script_Human, "R4_Hit_High_Front", sq_idx_R4_Hit_High_Front) // FUNCTION: SHH 0x10b9fe90

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_High_Front) // FUNCTION: SHH 0x10b9fee0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_HighFU";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_High_Front) // FUNCTION: SHH 0x10b9ff30
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba0340
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10ba0360 // seqgen: functor statement












	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Reticule_Enable();
		c.bDoNotSetDeathAnimation = false;

		c.Phys_DisableMomentum(); c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba0420
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba0460


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10ba0490
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(1, 1, 0), ) // STUB: SHH 0x10ba04b0 // seqgen: functor statement





	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(2, 8, -1), ) // FUNCTION: SHH 0x10ba0500
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(9, 9, 0), ) // STUB: SHH 0x10ba0520 // seqgen: functor statement












	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(10, 28, -1), ) // FUNCTION: SHH 0x10ba05d0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(29, 29, 0), ) // STUB: SHH 0x10ba05f0 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(30, 35, -1), ) // FUNCTION: SHH 0x10ba0640
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(36, 36, 0), ) // STUB: SHH 0x10ba0660 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(37, 40, -1), ) // FUNCTION: SHH 0x10ba0730
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(41, 51, -1), ) // STUB: SHH 0x10ba0750 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(52, -1, -1), ) // STUB: SHH 0x10ba0860 // seqgen: functor statement







SCRIPT_SEQUENCE_TICK(seq_R4_Hit_High_Front, char_script_Human) // FUNCTION: SHH 0x10ba08c0

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_High_Front)




short sq_idx_R4_Hit_High_Back;
SCRIPT_SEQUENCE(seq_R4_Hit_High_Back, char_script_Human, "R4_Hit_High_Back", sq_idx_R4_Hit_High_Back) // FUNCTION: SHH 0x10ba08f0

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_High_Back) // FUNCTION: SHH 0x10ba0940
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_HighB";

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_High_Back) // FUNCTION: SHH 0x10ba0980
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba0e30
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10ba0e50 // seqgen: functor statement










	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Reticule_Enable();
		c.bDoNotSetDeathAnimation = false;

		c.Phys_DisableMomentum(); c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba0ef0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnFront_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba0f30


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10ba0f60
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(1, 1, 0), ) // STUB: SHH 0x10ba0f80 // seqgen: functor statement




	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(2, 8, -1), ) // FUNCTION: SHH 0x10ba0fd0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(9, 9, 0), ) // STUB: SHH 0x10ba0ff0 // seqgen: functor statement







	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(10, 34, -1), ) // FUNCTION: SHH 0x10ba1060
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.SetSqCat(17, true);) // FUNCTION: SHH 0x10ba1080

	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(36, 37, -1), ) // FUNCTION: SHH 0x10ba10b0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(38, 38, 0), ) // STUB: SHH 0x10ba10d0 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(39, 41, -1), ) // FUNCTION: SHH 0x10ba11a0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(42, 42, 0), ) // STUB: SHH 0x10ba11c0 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(43, 51, -1), ) // FUNCTION: SHH 0x10ba1200
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(52, 62, -1), ) // STUB: SHH 0x10ba1220 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(62, -1, -1), ) // STUB: SHH 0x10ba1330 // seqgen: functor statement







SCRIPT_SEQUENCE_TICK(seq_R4_Hit_High_Back, char_script_Human) // FUNCTION: SHH 0x10ba1390

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_High_Back)



short sq_idx_R4_Hit_Mid_Front;
SCRIPT_SEQUENCE(seq_R4_Hit_Mid_Front, char_script_Human, "R4_Hit_Mid_Front", sq_idx_R4_Hit_Mid_Front) // FUNCTION: SHH 0x10ba13c0

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_Mid_Front) // FUNCTION: SHH 0x10ba1410
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_Mid_Front";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_Mid_Front) // FUNCTION: SHH 0x10ba1460
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba1730
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10ba1750 // seqgen: functor statement












	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();

		c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba1800
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba1840


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(0, 20, -1), ) // FUNCTION: SHH 0x10ba1870
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(21, 21, 0), c.SetSqCat(14, true);) // FUNCTION: SHH 0x10ba1890


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(22, 27, -1), ) // FUNCTION: SHH 0x10ba18c0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(28, 28, 0), ) // STUB: SHH 0x10ba18e0 // seqgen: functor statement




	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(29, 80, -1), ) // FUNCTION: SHH 0x10ba19d0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(81, 91, -1), ) // STUB: SHH 0x10ba19f0 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(92, -1, -1), ) // STUB: SHH 0x10ba1b00 // seqgen: functor statement







SCRIPT_SEQUENCE_TICK(seq_R4_Hit_Mid_Front, char_script_Human) // FUNCTION: SHH 0x10ba1b60

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_Mid_Front)




short sq_idx_R4_Hit_Low_Front;
SCRIPT_SEQUENCE(seq_R4_Hit_Low_Front, char_script_Human, "R4_Hit_Low_Front", sq_idx_R4_Hit_Low_Front) // FUNCTION: SHH 0x10ba1b90

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_Low_Front) // FUNCTION: SHH 0x10ba1be0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_Low_Front";

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_Low_Front) // FUNCTION: SHH 0x10ba1c20
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba1ef0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10ba1f10 // seqgen: functor statement










	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();

		c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba1fa0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnFront_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba1fe0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(0, 36, -1), ) // FUNCTION: SHH 0x10ba2010
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(37, 37, 0), ) // STUB: SHH 0x10ba2030 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(38, 40, -1), ) // FUNCTION: SHH 0x10ba2100
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(41, 41, 0), ) // STUB: SHH 0x10ba2120 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(42, 50, -1), ) // FUNCTION: SHH 0x10ba2160
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(51, 61, -1), ) // STUB: SHH 0x10ba2180 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(62, -1, -1), ) // STUB: SHH 0x10ba2290 // seqgen: functor statement








SCRIPT_SEQUENCE_TICK(seq_R4_Hit_Low_Front, char_script_Human) // FUNCTION: SHH 0x10ba22f0

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_Low_Front)



short sq_idx_R4_Hit_Low_Back;
SCRIPT_SEQUENCE(seq_R4_Hit_Low_Back, char_script_Human, "R4_Hit_Low_Back", sq_idx_R4_Hit_Low_Back) // FUNCTION: SHH 0x10ba2320

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_Low_Back) // FUNCTION: SHH 0x10ba2370
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_Low_Back";

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_Low_Back) // FUNCTION: SHH 0x10ba23b0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba2680
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10ba26a0 // seqgen: functor statement









	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();

		c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba2730
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba2770


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(0, 33, -1), ) // FUNCTION: SHH 0x10ba27a0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(34, 34, 0), ) // STUB: SHH 0x10ba27c0 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(35, 37, -1), ) // FUNCTION: SHH 0x10ba2890
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(38, 38, 0), ) // STUB: SHH 0x10ba28b0 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(39, 47, -1), ) // FUNCTION: SHH 0x10ba28f0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(48, 58, -1), ) // STUB: SHH 0x10ba2910 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(59, -1, -1), ) // STUB: SHH 0x10ba2a20 // seqgen: functor statement








SCRIPT_SEQUENCE_TICK(seq_R4_Hit_Low_Back, char_script_Human) // FUNCTION: SHH 0x10ba2a80

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_Low_Back)



short sq_idx_R4_Hit_Low_Left;
SCRIPT_SEQUENCE(seq_R4_Hit_Low_Left, char_script_Human, "R4_Hit_Low_Left", sq_idx_R4_Hit_Low_Left) // FUNCTION: SHH 0x10ba2ab0

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_Low_Left) // FUNCTION: SHH 0x10ba2b00
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_Low_Left";

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_Low_Left) // FUNCTION: SHH 0x10ba2b40
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba2e10
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10ba2e30 // seqgen: functor statement









	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Phys_DisableMomentum();
		c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba2ec0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba2ef0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(0, 24, -1), ) // FUNCTION: SHH 0x10ba2f20
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(25, 25, 0), ) // STUB: SHH 0x10ba2f40 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(26, 28, -1), ) // FUNCTION: SHH 0x10ba3010
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(29, 29, 0), ) // STUB: SHH 0x10ba3030 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(30, 38, -1), ) // FUNCTION: SHH 0x10ba3070
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(39, 49, -1), ) // STUB: SHH 0x10ba3090 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(50, -1, -1), c.Melee_HandleGetUpSpeed();) // FUNCTION: SHH 0x10ba31a0

SCRIPT_SEQUENCE_TICK(seq_R4_Hit_Low_Left, char_script_Human) // FUNCTION: SHH 0x10ba31c0

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_Low_Left)



short sq_idx_R4_Hit_Low_Right;
SCRIPT_SEQUENCE(seq_R4_Hit_Low_Right, char_script_Human, "R4_Hit_Low_Right", sq_idx_R4_Hit_Low_Right) // FUNCTION: SHH 0x10ba31f0

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_Low_Right) // FUNCTION: SHH 0x10ba3240
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_Low_Right";

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_Low_Right) // FUNCTION: SHH 0x10ba3280
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba3550
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10ba3570 // seqgen: functor statement









	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x10ba3600


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnFront_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba3620


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(0, 28, -1), ) // FUNCTION: SHH 0x10ba3650
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(29, 29, 0), ) // STUB: SHH 0x10ba3670 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(30, 32, -1), ) // FUNCTION: SHH 0x10ba3740
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(33, 33, 0), ) // STUB: SHH 0x10ba3760 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(34, 42, -1), ) // FUNCTION: SHH 0x10ba37a0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(43, 53, -1), ) // STUB: SHH 0x10ba37c0 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(54, -1, -1), c.Melee_HandleGetUpSpeed();) // FUNCTION: SHH 0x10ba38d0

SCRIPT_SEQUENCE_TICK(seq_R4_Hit_Low_Right, char_script_Human) // FUNCTION: SHH 0x10ba38f0

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_Low_Right)







short sq_idx_Death;
SCRIPT_SEQUENCE(seq_Death, char_script_Human, "Death", sq_idx_Death) // FUNCTION: SHH 0x10ba3920

SCRIPT_SEQUENCE_INIT(seq_Death) // FUNCTION: SHH 0x10ba3970
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_D_Saw_KneesToFront_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Death) // FUNCTION: SHH 0x10ba39b0
	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba3b10
	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10ba3b30 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10ba3b90
	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ba3bb0
	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TFrameRangeCondition condition(-1, -1, 120), ) // FUNCTION: SHH 0x10ba3bd0
	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TFrameRangeCondition condition(-1, -1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10ba3bf0





SCRIPT_SEQUENCE_TICK(seq_Death, char_script_Human) // FUNCTION: SHH 0x10ba3c20

SCRIPT_SEQUENCE_INSTANCE(seq_Death)



short sq_idx_Death_FlopFront;
SCRIPT_SEQUENCE(seq_Death_FlopFront, char_script_Human, "Death_FlopFront", sq_idx_Death_FlopFront) // FUNCTION: SHH 0x10ba3c50

SCRIPT_SEQUENCE_INIT(seq_Death_FlopFront) // FUNCTION: SHH 0x10ba3ca0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_D_Saw_FlopBack";

SCRIPT_SEQUENCE_EVENTS(seq_Death_FlopFront) // FUNCTION: SHH 0x10ba3ce0
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba3e40
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10ba3e60 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10ba3ec0
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TFrameRangeCondition condition(15, -1, -1), ) // FUNCTION: SHH 0x10ba3ee0
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TFrameRangeCondition condition(-1, -1, 120), ) // FUNCTION: SHH 0x10ba3f00
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TFrameRangeCondition condition(-1, -1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10ba3f20

SCRIPT_SEQUENCE_TICK(seq_Death_FlopFront, char_script_Human) // FUNCTION: SHH 0x10ba3f50

SCRIPT_SEQUENCE_INSTANCE(seq_Death_FlopFront)



short sq_idx_Death_FlopBack;
SCRIPT_SEQUENCE(seq_Death_FlopBack, char_script_Human, "Death_FlopBack", sq_idx_Death_FlopBack) // FUNCTION: SHH 0x10ba3f80

SCRIPT_SEQUENCE_INIT(seq_Death_FlopBack) // FUNCTION: SHH 0x10ba3fd0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_D_Gen_KneesToFront";

SCRIPT_SEQUENCE_EVENTS(seq_Death_FlopBack) // FUNCTION: SHH 0x10ba4010
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba4170
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10ba4190 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10ba41f0
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TFrameRangeCondition condition(10, -1, -1), ) // FUNCTION: SHH 0x10ba4210
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TFrameRangeCondition condition(-1, -1, 120), ) // FUNCTION: SHH 0x10ba4230
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TFrameRangeCondition condition(-1, -1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10ba4250


SCRIPT_SEQUENCE_TICK(seq_Death_FlopBack, char_script_Human) // FUNCTION: SHH 0x10ba4280

SCRIPT_SEQUENCE_INSTANCE(seq_Death_FlopBack)



short sq_idx_R4_ElectricFence_Front;
SCRIPT_SEQUENCE(seq_R4_ElectricFence_Front, char_script_Human, "R4_ElectricFence_Front", sq_idx_R4_ElectricFence_Front) // FUNCTION: SHH 0x10ba42b0

SCRIPT_SEQUENCE_INIT(seq_R4_ElectricFence_Front) // FUNCTION: SHH 0x10ba4300
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_HighFU";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_R4_ElectricFence_Front) // FUNCTION: SHH 0x10ba4350
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba4710
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10ba4730 // seqgen: functor statement












	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();

		c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba4820
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_R_OnBack, 0, 10, false);) // FUNCTION: SHH 0x10ba4860


	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10ba4890
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(1, 1, 0), ) // STUB: SHH 0x10ba48b0 // seqgen: functor unexpected prologue


	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(2, 8, -1), ) // FUNCTION: SHH 0x10ba49d0
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(9, 9, 0), ) // STUB: SHH 0x10ba49f0 // seqgen: functor statement












	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(10, 28, -1), ) // FUNCTION: SHH 0x10ba4aa0
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(29, 29, 0), ) // STUB: SHH 0x10ba4ac0 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(30, 35, -1), ) // FUNCTION: SHH 0x10ba4b10
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(36, 36, 0), ) // STUB: SHH 0x10ba4b30 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(37, 52, -1), ) // FUNCTION: SHH 0x10ba4c00
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(53, -1, -1), ) // STUB: SHH 0x10ba4c20 // seqgen: functor statement





SCRIPT_SEQUENCE_TICK(seq_R4_ElectricFence_Front, char_script_Human) // FUNCTION: SHH 0x10ba4c70

SCRIPT_SEQUENCE_INSTANCE(seq_R4_ElectricFence_Front)
