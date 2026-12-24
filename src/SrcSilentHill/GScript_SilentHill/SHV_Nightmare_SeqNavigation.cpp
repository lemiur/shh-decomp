// SHV_Nightmare_SeqNavigation.cpp
#include "SHV_NightmareCharacter.h"









// Default idle loop of the nightmare characters, taken from Alex's knife set.
short sq_idx_Nightmare_Idle;
SCRIPT_SEQUENCE(seq_Nightmare_Idle, char_script_Nightmare, "Nightmare_Idle", sq_idx_Nightmare_Idle) // FUNCTION: SHH 0x10bc80d0

SCRIPT_SEQUENCE_INIT(seq_Nightmare_Idle) // FUNCTION: SHH 0x10bc8120
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_Idle) // FUNCTION: SHH 0x10bc8150

	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Idle, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc81d0
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Idle, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc81f0
SCRIPT_SEQUENCE_TICK(seq_Nightmare_Idle, char_script_Nightmare) // FUNCTION: SHH 0x10bc8210

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_Idle)

// Movement loop below running speed. Blends by direction between four of Alex's knife walk clips and the idle
// clip; the sideways clips are the front diagonals. The run clips are a second set, but they never show: the
// walk/run blend ratio changes only for human characters and stays at 0 here.
short sq_idx_Nightmare_Omni_Walk;
SCRIPT_SEQUENCE(seq_Nightmare_Omni_Walk, char_script_Nightmare, "Nightmare_Omni_Walk", sq_idx_Nightmare_Omni_Walk) // FUNCTION: SHH 0x10bc8240

SCRIPT_SEQUENCE_INIT(seq_Nightmare_Omni_Walk) // FUNCTION: SHH 0x10bc8290
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_Knife_WalkF, ALX_Knife_WalkFR, ALX_Knife_WalkB, ALX_Knife_WalkFL, ALX_Knife_Idle, \t\t\t\t\t\t\t\t\tALX_Knife_RunF, ALX_Knife_RunFR, ALX_Knife_RunB, ALX_Knife_RunFL, ALX_Knife_Idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_Omni_Walk) // FUNCTION: SHH 0x10bc82e0

	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Omni_Walk, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc8360
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Omni_Walk, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc8380
SCRIPT_SEQUENCE_TICK(seq_Nightmare_Omni_Walk, char_script_Nightmare) // FUNCTION: SHH 0x10bc83a0

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_Omni_Walk)

// Movement loop at running speed. Like Omni_Walk, but its sideways clips are the back diagonals. The run clips
// do not show here either, so the character moves with the walk clips.
short sq_idx_Nightmare_Omni_Run;
SCRIPT_SEQUENCE(seq_Nightmare_Omni_Run, char_script_Nightmare, "Nightmare_Omni_Run", sq_idx_Nightmare_Omni_Run) // FUNCTION: SHH 0x10bc83d0

SCRIPT_SEQUENCE_INIT(seq_Nightmare_Omni_Run) // FUNCTION: SHH 0x10bc8420
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_Knife_WalkF, ALX_Knife_WalkBR, ALX_Knife_WalkB, ALX_Knife_WalkBL, ALX_Knife_Idle, \t\t\t\t\t\t\t\t\tALX_Knife_RunF, ALX_Knife_RunBR, ALX_Knife_RunB, ALX_Knife_RunBL, ALX_Knife_Idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_Omni_Run) // FUNCTION: SHH 0x10bc8470

	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Omni_Run, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc84f0
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Omni_Run, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc8510
SCRIPT_SEQUENCE_TICK(seq_Nightmare_Omni_Run, char_script_Nightmare) // FUNCTION: SHH 0x10bc8530

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_Omni_Run)



// Turns left on the spot. Loops without the movement stored in the clip.
short sq_idx_Nightmare_TurnL;
SCRIPT_SEQUENCE(seq_Nightmare_TurnL, char_script_Nightmare, "Nightmare_TurnL", sq_idx_Nightmare_TurnL) // FUNCTION: SHH 0x10bc8560

SCRIPT_SEQUENCE_INIT(seq_Nightmare_TurnL) // FUNCTION: SHH 0x10bc85b0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_TurnL) // FUNCTION: SHH 0x10bc85f0
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnL, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc86b0
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnL, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10bc86d0


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnL, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10bc8700


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnL, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc8730
SCRIPT_SEQUENCE_TICK(seq_Nightmare_TurnL, char_script_Nightmare) // FUNCTION: SHH 0x10bc8750

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_TurnL)


// Turns right on the spot. Loops without the movement stored in the clip.
short sq_idx_Nightmare_TurnR;
SCRIPT_SEQUENCE(seq_Nightmare_TurnR, char_script_Nightmare, "Nightmare_TurnR", sq_idx_Nightmare_TurnR) // FUNCTION: SHH 0x10bc8780

SCRIPT_SEQUENCE_INIT(seq_Nightmare_TurnR) // FUNCTION: SHH 0x10bc87d0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_TurnR) // FUNCTION: SHH 0x10bc8810
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnR, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc88d0
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnR, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10bc88f0


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnR, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10bc8920


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnR, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc8950
SCRIPT_SEQUENCE_TICK(seq_Nightmare_TurnR, char_script_Nightmare) // FUNCTION: SHH 0x10bc8970

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_TurnR)



// Stalking loop: blends Alex's four directional knife stalk clips and the stalk idle.
short sq_idx_Nightmare_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Nightmare_Omni_Stalk, char_script_Nightmare, "Nightmare_Omni_Stalk", sq_idx_Nightmare_Omni_Stalk) // FUNCTION: SHH 0x10bc89a0

SCRIPT_SEQUENCE_INIT(seq_Nightmare_Omni_Stalk) // FUNCTION: SHH 0x10bc89f0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);

	m_animName = "ALX_Knife_StalkF, ALX_Knife_StalkR, ALX_Knife_StalkB, ALX_Knife_StalkL, ALX_Knife_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_Omni_Stalk) // FUNCTION: SHH 0x10bc8a30

	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Omni_Stalk, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc8ab0
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Omni_Stalk, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc8ad0
SCRIPT_SEQUENCE_TICK(seq_Nightmare_Omni_Stalk, char_script_Nightmare) // FUNCTION: SHH 0x10bc8af0

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_Omni_Stalk)


// Turns left on the spot while stalking. Loops without the movement stored in the clip.
short sq_idx_Nightmare_TurnL_Stalk;
SCRIPT_SEQUENCE(seq_Nightmare_TurnL_Stalk, char_script_Nightmare, "Nightmare_TurnL_Stalk", sq_idx_Nightmare_TurnL_Stalk) // FUNCTION: SHH 0x10bc8b20

SCRIPT_SEQUENCE_INIT(seq_Nightmare_TurnL_Stalk) // FUNCTION: SHH 0x10bc8b70
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_Stalk_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_TurnL_Stalk) // FUNCTION: SHH 0x10bc8bb0
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnL_Stalk, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc8c70
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnL_Stalk, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10bc8c90


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnL_Stalk, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10bc8cc0


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnL_Stalk, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc8cf0
SCRIPT_SEQUENCE_TICK(seq_Nightmare_TurnL_Stalk, char_script_Nightmare) // FUNCTION: SHH 0x10bc8d10

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_TurnL_Stalk)


// Turns right on the spot while stalking. Loops without the movement stored in the clip.
short sq_idx_Nightmare_TurnR_Stalk;
SCRIPT_SEQUENCE(seq_Nightmare_TurnR_Stalk, char_script_Nightmare, "Nightmare_TurnR_Stalk", sq_idx_Nightmare_TurnR_Stalk) // FUNCTION: SHH 0x10bc8d40

SCRIPT_SEQUENCE_INIT(seq_Nightmare_TurnR_Stalk) // FUNCTION: SHH 0x10bc8d90
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_Stalk_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_TurnR_Stalk) // FUNCTION: SHH 0x10bc8dd0
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnR_Stalk, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc8e90
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnR_Stalk, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10bc8eb0


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnR_Stalk, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10bc8ee0


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnR_Stalk, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc8f10
SCRIPT_SEQUENCE_TICK(seq_Nightmare_TurnR_Stalk, char_script_Nightmare) // FUNCTION: SHH 0x10bc8f30

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_TurnR_Stalk)
