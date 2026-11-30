// SHV_Asphyxia_SeqAttk.cpp
#include "SHV_AsphyxiaCharacter.h"
#include "AutoGenCharSeq.h"









short sq_idx_Asph_SlashL;
SCRIPT_SEQUENCE(seq_Asph_SlashL, char_script_Asphyxia, "Asph_SlashL", sq_idx_Asph_SlashL) // FUNCTION: SHH 0x10a7cc10

SCRIPT_SEQUENCE_INIT(seq_Asph_SlashL) // FUNCTION: SHH 0x10a7cc60
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Asph_SlashL";

SCRIPT_SEQUENCE_EVENTS(seq_Asph_SlashL) // FUNCTION: SHH 0x10a7cca0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a7cf70
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10a7cf90 // seqgen: functor unexpected prologue





	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x10a7d050 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a7d0e0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TFrameRangeCondition condition(0, 31, -1), ) // FUNCTION: SHH 0x10a7d110
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TFrameRangeCondition condition(32, 32, 0), ) // STUB: SHH 0x10a7d130 // seqgen: functor statement

	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TFrameRangeCondition condition(33, 38, -1), ) // FUNCTION: SHH 0x10a7d1b0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TFrameRangeCondition condition(39, 39, 0), ) // STUB: SHH 0x10a7d1d0 // seqgen: functor statement

	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TFrameRangeCondition condition(40, 49, -1), ) // FUNCTION: SHH 0x10a7d250
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TFrameRangeCondition condition(50, 50, 0), ) // STUB: SHH 0x10a7d270 // seqgen: functor call arguments

	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10a7d2b0
SCRIPT_SEQUENCE_TICK(seq_Asph_SlashL, char_script_Asphyxia) // STUB: SHH 0x10a7d2d0 // seqgen: tick statement




SCRIPT_SEQUENCE_INSTANCE(seq_Asph_SlashL)



short sq_idx_Asph_SlashR;
SCRIPT_SEQUENCE(seq_Asph_SlashR, char_script_Asphyxia, "Asph_SlashR", sq_idx_Asph_SlashR) // FUNCTION: SHH 0x10a7d350

SCRIPT_SEQUENCE_INIT(seq_Asph_SlashR) // FUNCTION: SHH 0x10a7d3a0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Asph_SlashR";

SCRIPT_SEQUENCE_EVENTS(seq_Asph_SlashR) // FUNCTION: SHH 0x10a7d3e0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a7d6b0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10a7d6d0 // seqgen: functor unexpected prologue




	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x10a7d780 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a7d810


	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TFrameRangeCondition condition(0, 31, -1), ) // FUNCTION: SHH 0x10a7d840
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TFrameRangeCondition condition(32, 32, 0), ) // STUB: SHH 0x10a7d860 // seqgen: functor statement

	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TFrameRangeCondition condition(33, 38, -1), ) // FUNCTION: SHH 0x10a7d8e0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TFrameRangeCondition condition(39, 39, 0), ) // STUB: SHH 0x10a7d900 // seqgen: functor statement

	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TFrameRangeCondition condition(40, 49, -1), ) // FUNCTION: SHH 0x10a7d980
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TFrameRangeCondition condition(50, 50, 0), ) // STUB: SHH 0x10a7d9a0 // seqgen: functor call arguments

	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10a7d9e0
SCRIPT_SEQUENCE_TICK(seq_Asph_SlashR, char_script_Asphyxia) // STUB: SHH 0x10a7da00 // seqgen: tick statement




SCRIPT_SEQUENCE_INSTANCE(seq_Asph_SlashR)



short sq_idx_Asph_SlashUp;
SCRIPT_SEQUENCE(seq_Asph_SlashUp, char_script_Asphyxia, "Asph_SlashUp", sq_idx_Asph_SlashUp) // FUNCTION: SHH 0x10a7da80

SCRIPT_SEQUENCE_INIT(seq_Asph_SlashUp) // FUNCTION: SHH 0x10a7dad0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Asph_UpSlash";

SCRIPT_SEQUENCE_EVENTS(seq_Asph_SlashUp) // FUNCTION: SHH 0x10a7db10
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a7dd30
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10a7dd50 // seqgen: functor unexpected prologue




	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x10a7de00 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // STUB: SHH 0x10a7de90 // seqgen: functor statement



















	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x10a7df40
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TFrameRangeCondition condition(40, 40, 0), ) // STUB: SHH 0x10a7df60 // seqgen: functor statement

	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TFrameRangeCondition condition(41, 47, -1), ) // FUNCTION: SHH 0x10a7dfe0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TFrameRangeCondition condition(48, 48, 0), ) // STUB: SHH 0x10a7e000 // seqgen: functor statement

	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TFrameRangeCondition condition(49, 75, -1), ) // FUNCTION: SHH 0x10a7e080
SCRIPT_SEQUENCE_TICK(seq_Asph_SlashUp, char_script_Asphyxia) // STUB: SHH 0x10a7e0a0 // seqgen: tick statement






SCRIPT_SEQUENCE_INSTANCE(seq_Asph_SlashUp)


short sq_idx_Asph_TailWhip;
SCRIPT_SEQUENCE(seq_Asph_TailWhip, char_script_Asphyxia, "Asph_TailWhip", sq_idx_Asph_TailWhip) // FUNCTION: SHH 0x10a7e130

SCRIPT_SEQUENCE_INIT(seq_Asph_TailWhip) // FUNCTION: SHH 0x10a7e180
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Asph_TailLashL";

SCRIPT_SEQUENCE_EVENTS(seq_Asph_TailWhip) // FUNCTION: SHH 0x10a7e1b0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a7e520
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10a7e540 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x10a7e590 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a7e5f0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(0, 56, -1), ) // FUNCTION: SHH 0x10a7e620
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(57, 57, 0), ) // STUB: SHH 0x10a7e640 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(58, 60, -1), ) // FUNCTION: SHH 0x10a7e700
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(61, 61, 0), ) // STUB: SHH 0x10a7e720 // seqgen: functor unexpected prologue

	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(62, 76, -1), ) // FUNCTION: SHH 0x10a7e800
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(77, 77, 0), ) // STUB: SHH 0x10a7e820 // seqgen: functor statement

	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(78, 80, -1), ) // FUNCTION: SHH 0x10a7e880
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(81, 81, 0), ) // STUB: SHH 0x10a7e8a0 // seqgen: functor statement


	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(82, -1, -1), ) // FUNCTION: SHH 0x10a7e8e0
SCRIPT_SEQUENCE_TICK(seq_Asph_TailWhip, char_script_Asphyxia) // STUB: SHH 0x10a7e900 // seqgen: tick statement






SCRIPT_SEQUENCE_INSTANCE(seq_Asph_TailWhip)



short sq_idx_Asph_Scream;
SCRIPT_SEQUENCE(seq_Asph_Scream, char_script_Asphyxia, "Asph_Scream", sq_idx_Asph_Scream) // FUNCTION: SHH 0x10a7e9a0

SCRIPT_SEQUENCE_INIT(seq_Asph_Scream) // FUNCTION: SHH 0x10a7e9f0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Asph_Scream";

SCRIPT_SEQUENCE_EVENTS(seq_Asph_Scream) // FUNCTION: SHH 0x10a7ea20
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a7ec40
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // STUB: SHH 0x10a7ec60 // seqgen: functor unexpected prologue






	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // STUB: SHH 0x10a7edc0 // seqgen: functor statement










	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x10a7ee20 // seqgen: functor statement




	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TFrameRangeCondition condition(0, 47, -1), ) // FUNCTION: SHH 0x10a7ee60
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TFrameRangeCondition condition(48, 48, 0), ) // FUNCTION: SHH 0x10a7ee80
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TFrameRangeCondition condition(49, 116, -1), ) // STUB: SHH 0x10a7eea0 // seqgen: functor unexpected prologue













	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TFrameRangeCondition condition(117, 117, 0), ) // STUB: SHH 0x10a7f080 // seqgen: functor statement

	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TFrameRangeCondition condition(118, -1, -1), ) // FUNCTION: SHH 0x10a7f0b0
SCRIPT_SEQUENCE_TICK(seq_Asph_Scream, char_script_Asphyxia) // STUB: SHH 0x10a7f0d0 // seqgen: tick statement



















SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Scream)



short sq_idx_Asph_OverheadSmash;
SCRIPT_SEQUENCE(seq_Asph_OverheadSmash, char_script_Asphyxia, "Asph_OverheadSmash", sq_idx_Asph_OverheadSmash) // FUNCTION: SHH 0x10a7f150

SCRIPT_SEQUENCE_INIT(seq_Asph_OverheadSmash) // FUNCTION: SHH 0x10a7f1a0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Asph_OverheadSmash";

SCRIPT_SEQUENCE_EVENTS(seq_Asph_OverheadSmash) // FUNCTION: SHH 0x10a7f1d0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a7f4a0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(5, 0.5f, 0.0f, 0, false, 536870912);

		c.bScreamHit = false;) // FUNCTION: SHH 0x10a7f4c0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a7f510


	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // STUB: SHH 0x10a7f540 // seqgen: functor statement






	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TFrameRangeCondition condition(0, 65, -1), ) // FUNCTION: SHH 0x10a7f5e0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TFrameRangeCondition condition(66, 66, 0), ) // STUB: SHH 0x10a7f600 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TFrameRangeCondition condition(67, 75, -1), ) // FUNCTION: SHH 0x10a7f680
	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TFrameRangeCondition condition(76, 76, 0), ) // STUB: SHH 0x10a7f6a0 // seqgen: functor statement



	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TFrameRangeCondition condition(77, 130, -1), ) // FUNCTION: SHH 0x10a7f720
	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TFrameRangeCondition condition(131, 131, 0),
		c.ClearImmunity(0);
		c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10a7f740
	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TFrameRangeCondition condition(132, -1, -1), ) // FUNCTION: SHH 0x10a7f780
SCRIPT_SEQUENCE_TICK(seq_Asph_OverheadSmash, char_script_Asphyxia) // FUNCTION: SHH 0x10a7f7a0
	c.Melee_OfferPerfectDefense("DodgeRoll_BLR", 49, 50, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_OverheadSmash)
