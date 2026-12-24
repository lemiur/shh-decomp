// SHV_MeatSack_SeqNav.cpp
#include "SHV_MeatsackCharacter.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"







// The sack's idle clip, in a loop.
short sq_idx_MeatSack_Idle;
SCRIPT_SEQUENCE(seq_MeatSack_Idle, char_script_Meatsack, "MeatSack_Idle", sq_idx_MeatSack_Idle) // FUNCTION: SHH 0x10abf0c0
SCRIPT_SEQUENCE_INIT(seq_MeatSack_Idle) // FUNCTION: SHH 0x10abf110
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "Sak_Idle_01";

SCRIPT_SEQUENCE_EVENTS(seq_MeatSack_Idle) // FUNCTION: SHH 0x10abf140
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Idle, char_script_Meatsack, TDummyCondition condition, ) // FUNCTION: SHH 0x10abf1c0
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Idle, char_script_Meatsack, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abf1e0
SCRIPT_SEQUENCE_TICK(seq_MeatSack_Idle, char_script_Meatsack) // FUNCTION: SHH 0x10abf200

SCRIPT_SEQUENCE_INSTANCE(seq_MeatSack_Idle)


// First of the sack's two hit reactions. Returns to the normal state at the end.
short sq_idx_MeatSack_R1;
SCRIPT_SEQUENCE(seq_MeatSack_R1, char_script_Meatsack, "MeatSack_R1", sq_idx_MeatSack_R1) // FUNCTION: SHH 0x10abf230
SCRIPT_SEQUENCE_INIT(seq_MeatSack_R1) // FUNCTION: SHH 0x10abf280
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_reaction);
	m_animName = "Sak_R1";

SCRIPT_SEQUENCE_EVENTS(seq_MeatSack_R1) // FUNCTION: SHH 0x10abf2b0
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_R1, char_script_Meatsack, TDummyCondition condition, ) // FUNCTION: SHH 0x10abf350
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_R1, char_script_Meatsack, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10abf370


	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_R1, char_script_Meatsack, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abf3a0
SCRIPT_SEQUENCE_TICK(seq_MeatSack_R1, char_script_Meatsack) // FUNCTION: SHH 0x10abf3c0

SCRIPT_SEQUENCE_INSTANCE(seq_MeatSack_R1)


// Second of the sack's two hit reactions. Returns to the normal state at the end.
short sq_idx_MeatSack_R2;
SCRIPT_SEQUENCE(seq_MeatSack_R2, char_script_Meatsack, "MeatSack_R2", sq_idx_MeatSack_R2) // FUNCTION: SHH 0x10abf3f0
SCRIPT_SEQUENCE_INIT(seq_MeatSack_R2) // FUNCTION: SHH 0x10abf440
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_reaction);
	m_animName = "Sak_R2";

SCRIPT_SEQUENCE_EVENTS(seq_MeatSack_R2) // FUNCTION: SHH 0x10abf470
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_R2, char_script_Meatsack, TDummyCondition condition, ) // FUNCTION: SHH 0x10abf510
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_R2, char_script_Meatsack, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10abf530


	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_R2, char_script_Meatsack, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abf560
SCRIPT_SEQUENCE_TICK(seq_MeatSack_R2, char_script_Meatsack) // FUNCTION: SHH 0x10abf580

SCRIPT_SEQUENCE_INSTANCE(seq_MeatSack_R2)


// The sack moves up and down once, when the Sepulcher alerts it. The idle clip then starts at a random tick.
short sq_idx_MeatSack_Raise;
SCRIPT_SEQUENCE(seq_MeatSack_Raise, char_script_Meatsack, "MeatSack_Raise", sq_idx_MeatSack_Raise) // FUNCTION: SHH 0x10abf5b0
SCRIPT_SEQUENCE_INIT(seq_MeatSack_Raise) // FUNCTION: SHH 0x10abf600
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sak_updown_01";

SCRIPT_SEQUENCE_EVENTS(seq_MeatSack_Raise) // FUNCTION: SHH 0x10abf630
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Raise, char_script_Meatsack, TDummyCondition condition, ) // FUNCTION: SHH 0x10abf6d0
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Raise, char_script_Meatsack, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, c.giRandom(0, c.GetAnimationLastFrame(c.sIdle)), 10, false);) // FUNCTION: SHH 0x10abf6f0


	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Raise, char_script_Meatsack, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abf740
SCRIPT_SEQUENCE_TICK(seq_MeatSack_Raise, char_script_Meatsack) // FUNCTION: SHH 0x10abf760

SCRIPT_SEQUENCE_INSTANCE(seq_MeatSack_Raise)


// The sack dies: it gets the "Died" wound at the start.
short sq_idx_MeatSack_Death;
SCRIPT_SEQUENCE(seq_MeatSack_Death, char_script_Meatsack, "MeatSack_Death", sq_idx_MeatSack_Death) // FUNCTION: SHH 0x10abf790
SCRIPT_SEQUENCE_INIT(seq_MeatSack_Death) // FUNCTION: SHH 0x10abf7e0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sak_death";

SCRIPT_SEQUENCE_EVENTS(seq_MeatSack_Death) // FUNCTION: SHH 0x10abf810
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Death, char_script_Meatsack, TDummyCondition condition, ) // FUNCTION: SHH 0x10abf8d0
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Death, char_script_Meatsack, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Died"), TIDStringLiteral("meetbag_joint5"));) // FUNCTION: SHH 0x10abf8f0

	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Death, char_script_Meatsack, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10abf9e0


	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Death, char_script_Meatsack, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abfa10
SCRIPT_SEQUENCE_TICK(seq_MeatSack_Death, char_script_Meatsack) // FUNCTION: SHH 0x10abfa30

SCRIPT_SEQUENCE_INSTANCE(seq_MeatSack_Death)
