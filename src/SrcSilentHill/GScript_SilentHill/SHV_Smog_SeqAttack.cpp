// SHV_Smog_SeqAttack.cpp
#include "SHV_SmogCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"




short sq_idx_Smog_RibAttack;
SCRIPT_SEQUENCE(seq_Smog_RibAttack, char_script_Smog, "Smog_RibAttack", sq_idx_Smog_RibAttack) // FUNCTION: SHH 0x109dc8c0

SCRIPT_SEQUENCE_INIT(seq_Smog_RibAttack) // FUNCTION: SHH 0x109dc910
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_Atk_RibFlail";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_RibAttack) // FUNCTION: SHH 0x109dc940
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109dcb60
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AddBoundToWorld(c.m_headBoundHandle);) // FUNCTION: SHH 0x109dcb80


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x109dcbb0 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109dcc30


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x109dcc60
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TFrameRangeCondition condition(38, 38, 0), ) // STUB: SHH 0x109dcc80 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TFrameRangeCondition condition(39, 52, -1), ) // FUNCTION: SHH 0x109dcd10
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TFrameRangeCondition condition(53, 53, 0), ) // STUB: SHH 0x109dcd30 // seqgen: functor statement

	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x109dcda0
SCRIPT_SEQUENCE_TICK(seq_Smog_RibAttack, char_script_Smog) // STUB: SHH 0x109dcdc0 // seqgen: tick statement





SCRIPT_SEQUENCE_INSTANCE(seq_Smog_RibAttack)



short sq_idx_Smog_RibAttack_Desperation;
SCRIPT_SEQUENCE(seq_Smog_RibAttack_Desperation, char_script_Smog, "Smog_RibAttack_Desperation", sq_idx_Smog_RibAttack_Desperation) // FUNCTION: SHH 0x109dce40

SCRIPT_SEQUENCE_INIT(seq_Smog_RibAttack_Desperation) // FUNCTION: SHH 0x109dce90
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_Atk_RibFlail";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_RibAttack_Desperation) // FUNCTION: SHH 0x109dcec0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109dd170
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x109dd190 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109dd200


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(0, 42, -1), ) // FUNCTION: SHH 0x109dd230
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(43, 43, 0), ) // STUB: SHH 0x109dd250 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(44, 47, -1), ) // FUNCTION: SHH 0x109dd2e0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(48, 48, 0), ) // STUB: SHH 0x109dd300 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(49, 51, -1), ) // FUNCTION: SHH 0x109dd380
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(52, 52, 0), c.Anim_SetSpeed(0.85f, 0);) // FUNCTION: SHH 0x109dd3a0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(53, -1, -1), ) // FUNCTION: SHH 0x109dd3d0
SCRIPT_SEQUENCE_TICK(seq_Smog_RibAttack_Desperation, char_script_Smog) // STUB: SHH 0x109dd3f0 // seqgen: tick statement





SCRIPT_SEQUENCE_INSTANCE(seq_Smog_RibAttack_Desperation)
















short sq_idx_Smog_BellowAttack_In;
SCRIPT_SEQUENCE(seq_Smog_BellowAttack_In, char_script_Smog, "Smog_BellowAttack_In", sq_idx_Smog_BellowAttack_In) // FUNCTION: SHH 0x109dd470

SCRIPT_SEQUENCE_INIT(seq_Smog_BellowAttack_In) // FUNCTION: SHH 0x109dd4c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_Atk_Below_Into";
	m_speed = 2.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_BellowAttack_In) // FUNCTION: SHH 0x109dd500
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109dd780
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x109dd7a0 // seqgen: functor unexpected prologue



	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x109dd8a0 // seqgen: functor statement





	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Smog_BellowAttack, 0, 10, false);) // FUNCTION: SHH 0x109dd900


	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(0, 134, -1), ) // FUNCTION: SHH 0x109dd930
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(135, 135, 0), c.CurSequence_SetCategory(66, true, -1);) // FUNCTION: SHH 0x109dd950

	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(136, 239, -1), ) // FUNCTION: SHH 0x109dd980
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(240, 242, -1), ) // STUB: SHH 0x109dd9a0 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(243, 243, 0), c.CancelHoming(0);) // FUNCTION: SHH 0x109dd9f0

	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(244, 245, -1), c.CurSequence_SetCategory(66, false, -1);) // FUNCTION: SHH 0x109dda10

SCRIPT_SEQUENCE_TICK(seq_Smog_BellowAttack_In, char_script_Smog) // FUNCTION: SHH 0x109dda40

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_BellowAttack_In)



short sq_idx_Smog_BellowAttack;
SCRIPT_SEQUENCE(seq_Smog_BellowAttack, char_script_Smog, "Smog_BellowAttack", sq_idx_Smog_BellowAttack) // FUNCTION: SHH 0x109dda70

SCRIPT_SEQUENCE_INIT(seq_Smog_BellowAttack) // FUNCTION: SHH 0x109ddac0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_Atk_Below_Loop";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_BellowAttack) // FUNCTION: SHH 0x109ddaf0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ddbd0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x109ddbf0 // seqgen: functor unexpected prologue








	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x109ddd70 // seqgen: functor statement









	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Smog_BellowAttack_Out, 0, 0, false);) // FUNCTION: SHH 0x109dddf0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109dde20
SCRIPT_SEQUENCE_TICK(seq_Smog_BellowAttack, char_script_Smog) // STUB: SHH 0x109dde40 // seqgen: tick unexpected prologue
























SCRIPT_SEQUENCE_INSTANCE(seq_Smog_BellowAttack)



short sq_idx_Smog_BellowAttack_Out;
SCRIPT_SEQUENCE(seq_Smog_BellowAttack_Out, char_script_Smog, "Smog_BellowAttack_Out", sq_idx_Smog_BellowAttack_Out) // FUNCTION: SHH 0x109de120

SCRIPT_SEQUENCE_INIT(seq_Smog_BellowAttack_Out) // FUNCTION: SHH 0x109de170
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_Atk_Below_Out";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_BellowAttack_Out) // FUNCTION: SHH 0x109de1a0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109de320
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x109de340 // seqgen: functor unexpected prologue


	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x109de470 // seqgen: functor statement




	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 30);) // FUNCTION: SHH 0x109de4d0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x109de500
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TFrameRangeCondition condition(5, 5, 0), ) // STUB: SHH 0x109de520 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TFrameRangeCondition condition(6, -1, -1), ) // FUNCTION: SHH 0x109de580
SCRIPT_SEQUENCE_TICK(seq_Smog_BellowAttack_Out, char_script_Smog) // FUNCTION: SHH 0x109de5a0

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_BellowAttack_Out)



short sq_idx_Smog_BellowAttack_AimBlends;
SCRIPT_SEQUENCE(seq_Smog_BellowAttack_AimBlends, char_script_Smog, "Smog_BellowAttack_AimBlends", sq_idx_Smog_BellowAttack_AimBlends) // FUNCTION: SHH 0x109de5d0

SCRIPT_SEQUENCE_INIT(seq_Smog_BellowAttack_AimBlends) // FUNCTION: SHH 0x109de620
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "Smog_Atk_Below_Blends";
	m_style = 2;
	m_speed = 0.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_BellowAttack_AimBlends) // FUNCTION: SHH 0x109de660
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_AimBlends, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109de700
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_AimBlends, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.rAimDirection = 0.0f;) // FUNCTION: SHH 0x109de720
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_AimBlends, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109de750
SCRIPT_SEQUENCE_TICK(seq_Smog_BellowAttack_AimBlends, char_script_Smog) // STUB: SHH 0x109de770 // seqgen: tick unexpected prologue














SCRIPT_SEQUENCE_INSTANCE(seq_Smog_BellowAttack_AimBlends)



















short sq_idx_Smog_Taunt_Vomit;
SCRIPT_SEQUENCE(seq_Smog_Taunt_Vomit, char_script_Smog, "Smog_Taunt_Vomit", sq_idx_Smog_Taunt_Vomit) SCRIPT_SEQUENCE_INIT(seq_Smog_Taunt_Vomit) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_RSaw"; m_speed = 1.4f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Taunt_Vomit) SCRIPT_SEQUENCE_EVENT(seq_Smog_Taunt_Vomit, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Taunt_Vomit, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Taunt_Vomit, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Taunt_Vomit, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Smog_VomitBlast, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Taunt_Vomit, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Taunt_Vomit, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Taunt_Vomit) // FUNCTION: SHH 0x109dea00 // FUNCTION: SHH 0x109dea50 // FUNCTION: SHH 0x109dea90 // FUNCTION: SHH 0x109deb70 // STUB: SHH 0x109deb90 // seqgen: functor statement // FUNCTION: SHH 0x109debd0 // FUNCTION: SHH 0x109dec00 // FUNCTION: SHH 0x109dec30 // FUNCTION: SHH 0x109dec50



























short sq_idx_Smog_VomitBlast;
SCRIPT_SEQUENCE(seq_Smog_VomitBlast, char_script_Smog, "Smog_VomitBlast", sq_idx_Smog_VomitBlast) // FUNCTION: SHH 0x109dec80

SCRIPT_SEQUENCE_INIT(seq_Smog_VomitBlast) // FUNCTION: SHH 0x109decd0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Smog_Atk_RibFlail";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_VomitBlast) // FUNCTION: SHH 0x109ded20
	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109def60
	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109def80


	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(0, 10, -1), ) // STUB: SHH 0x109defb0 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(11, 42, -1), ) // FUNCTION: SHH 0x109df000
	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(43, 43, 0), ) // STUB: SHH 0x109df020 // seqgen: functor unexpected prologue


	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(44, 52, -1), ) // FUNCTION: SHH 0x109df2a0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(53, 53, 0), ) // STUB: SHH 0x109df2c0 // seqgen: functor statement

	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x109df2f0
SCRIPT_SEQUENCE_TICK(seq_Smog_VomitBlast, char_script_Smog) // FUNCTION: SHH 0x109df310

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_VomitBlast)




short sq_idx_Smog_SmokeBurst;
SCRIPT_SEQUENCE(seq_Smog_SmokeBurst, char_script_Smog, "Smog_SmokeBurst", sq_idx_Smog_SmokeBurst) // FUNCTION: SHH 0x109df340

SCRIPT_SEQUENCE_INIT(seq_Smog_SmokeBurst) // FUNCTION: SHH 0x109df390
	m_defaultCategory.Set(_sqcat_block);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Smog_Atk_AreaBlast";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_SmokeBurst) // FUNCTION: SHH 0x109df3d0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109df740
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x109df760 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x109df790 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109df840



	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(0, 69, -1), ) // FUNCTION: SHH 0x109df870
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(70, 70, 0), ) // STUB: SHH 0x109df890 // seqgen: functor unexpected prologue



	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(71, 83, -1), ) // FUNCTION: SHH 0x109dfa60
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(84, 84, 0), ) // STUB: SHH 0x109dfa80 // seqgen: functor statement

	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(85, 100, -1), ) // FUNCTION: SHH 0x109dfab0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(101, 101, 0), c.CurSequence_SetCategory(66, false, -1);) // FUNCTION: SHH 0x109dfad0

	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(102, 109, -1), ) // FUNCTION: SHH 0x109dfb00
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(110, 110, 0), ) // STUB: SHH 0x109dfb20 // seqgen: functor statement

	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(111, -1, -1), ) // FUNCTION: SHH 0x109dfbd0
SCRIPT_SEQUENCE_TICK(seq_Smog_SmokeBurst, char_script_Smog) // FUNCTION: SHH 0x109dfbf0
	c.Melee_OfferPerfectDefense("DodgeRoll_B", 62, 62, 47);

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_SmokeBurst)
