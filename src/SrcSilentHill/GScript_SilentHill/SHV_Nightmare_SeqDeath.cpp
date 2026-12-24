// SHV_Nightmare_SeqDeath.cpp
#include "SHV_NightmareCharacter.h"

short sq_idx_Nightmare_Death;
short sq_idx_Nightmare_DeathShort;


// Falls dead with the clip for a shot in the head. At frame 88 the clip freezes and the death state takes over.
SCRIPT_SEQUENCE(seq_Nightmare_Death, char_script_Nightmare, "Nightmare_Death", sq_idx_Nightmare_Death) // FUNCTION: SHH 0x10bc78f0

SCRIPT_SEQUENCE_INIT(seq_Nightmare_Death) // FUNCTION: SHH 0x10bc7940
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_reaction);

	m_animName = "HitRe_Gunshot_Head";

SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_Death) // FUNCTION: SHH 0x10bc7980
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Death, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc7b50
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Death, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10bc7b70
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Death, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false;
		c.CharacterBound_ResetParams();) // FUNCTION: SHH 0x10bc7b90


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Death, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),

		c.Anim_SetSpeed(0.0f, 0);
		c.SwitchState(13, false);) // FUNCTION: SHH 0x10bc7bc0








	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Death, char_script_Nightmare, TFrameRangeCondition condition(0, 28, -1), ) // FUNCTION: SHH 0x10bc7c00

	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Death, char_script_Nightmare, TFrameRangeCondition condition(30, 87, -1), ) // FUNCTION: SHH 0x10bc7c20
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Death, char_script_Nightmare, TFrameRangeCondition condition(88, 88, 0),

		c.Anim_SetSpeed(0.0f, 0);
		c.SwitchState(13, false);) // FUNCTION: SHH 0x10bc7c40


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Death, char_script_Nightmare, TFrameRangeCondition condition(89, -1, -1), ) // FUNCTION: SHH 0x10bc7c80
SCRIPT_SEQUENCE_TICK(seq_Nightmare_Death, char_script_Nightmare) // FUNCTION: SHH 0x10bc7ca0

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_Death)



// The same death clip, played to its end before it freezes and the death state takes over.
SCRIPT_SEQUENCE(seq_Nightmare_DeathShort, char_script_Nightmare, "Nightmare_DeathShort", sq_idx_Nightmare_DeathShort) // FUNCTION: SHH 0x10bc7cd0

SCRIPT_SEQUENCE_INIT(seq_Nightmare_DeathShort) // FUNCTION: SHH 0x10bc7d20
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_reaction);

	m_animName = "HitRe_Gunshot_Head";

SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_DeathShort) // FUNCTION: SHH 0x10bc7d60
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_DeathShort, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc7e40
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_DeathShort, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10bc7e60
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_DeathShort, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false;
		c.CharacterBound_ResetParams();) // FUNCTION: SHH 0x10bc7e80


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_DeathShort, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),

		c.Anim_SetSpeed(0.0f, 0);
		c.SwitchState(13, false);) // FUNCTION: SHH 0x10bc7eb0


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_DeathShort, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc7ef0
SCRIPT_SEQUENCE_TICK(seq_Nightmare_DeathShort, char_script_Nightmare) // FUNCTION: SHH 0x10bc7f10

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_DeathShort)
