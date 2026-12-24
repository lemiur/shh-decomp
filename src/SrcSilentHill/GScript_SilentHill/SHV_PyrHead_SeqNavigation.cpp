// SHV_PyrHead_SeqNavigation.cpp
#include "SHV_PyramidHeadCharacter.h"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "AutoGenCharSeq.h"







// Pyramid Head's normal idle loop. The idle state and the end of a turn or a smash lead here.
short sq_idx_PH_Idle;
SCRIPT_SEQUENCE(seq_PH_Idle, char_script_PyramidHead, "PH_Idle", sq_idx_PH_Idle) // FUNCTION: SHH 0x10a63460

SCRIPT_SEQUENCE_INIT(seq_PH_Idle) // FUNCTION: SHH 0x10a634b0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "pyh_idle";

SCRIPT_SEQUENCE_EVENTS(seq_PH_Idle) // FUNCTION: SHH 0x10a634e0
	SCRIPT_SEQUENCE_EVENT(seq_PH_Idle, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a63580


	SCRIPT_SEQUENCE_EVENT(seq_PH_Idle, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a635a0
	SCRIPT_SEQUENCE_EVENT(seq_PH_Idle, char_script_PyramidHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a635c0
SCRIPT_SEQUENCE_TICK(seq_PH_Idle, char_script_PyramidHead) // FUNCTION: SHH 0x10a635e0

SCRIPT_SEQUENCE_INSTANCE(seq_PH_Idle)


// Idle loop with the sword held in both hands. The navigation state starts with it.
short sq_idx_PH_2Hand_Idle;
SCRIPT_SEQUENCE(seq_PH_2Hand_Idle, char_script_PyramidHead, "PH_2Hand_Idle", sq_idx_PH_2Hand_Idle) // FUNCTION: SHH 0x10a63610

SCRIPT_SEQUENCE_INIT(seq_PH_2Hand_Idle) // FUNCTION: SHH 0x10a63660
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "pyh_2hndsword_idle";

SCRIPT_SEQUENCE_EVENTS(seq_PH_2Hand_Idle) // FUNCTION: SHH 0x10a63690
	SCRIPT_SEQUENCE_EVENT(seq_PH_2Hand_Idle, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a63730


	SCRIPT_SEQUENCE_EVENT(seq_PH_2Hand_Idle, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a63750
	SCRIPT_SEQUENCE_EVENT(seq_PH_2Hand_Idle, char_script_PyramidHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a63770
SCRIPT_SEQUENCE_TICK(seq_PH_2Hand_Idle, char_script_PyramidHead) // FUNCTION: SHH 0x10a63790

SCRIPT_SEQUENCE_INSTANCE(seq_PH_2Hand_Idle)


// Run loop. The code moves him forward a little faster than the clip does.
short sq_idx_PH_RunF;
SCRIPT_SEQUENCE(seq_PH_RunF, char_script_PyramidHead, "PH_RunF", sq_idx_PH_RunF) // FUNCTION: SHH 0x10a637c0

SCRIPT_SEQUENCE_INIT(seq_PH_RunF) // FUNCTION: SHH 0x10a63810
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "pyh_runf";

SCRIPT_SEQUENCE_EVENTS(seq_PH_RunF) // FUNCTION: SHH 0x10a63850
	SCRIPT_SEQUENCE_EVENT(seq_PH_RunF, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a638f0


	SCRIPT_SEQUENCE_EVENT(seq_PH_RunF, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a63910
	SCRIPT_SEQUENCE_EVENT(seq_PH_RunF, char_script_PyramidHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a63930
SCRIPT_SEQUENCE_TICK(seq_PH_RunF, char_script_PyramidHead) // FUNCTION: SHH 0x10a63950
	c.Phys_Nudge(0.0f, 0.0f, 1.5f);

SCRIPT_SEQUENCE_INSTANCE(seq_PH_RunF)

// Jog loop: the run clip with half the extra forward movement. Played instead of the walk and the run while
// bPyramidHeadJog is set.
short sq_idx_PH_JogF;
SCRIPT_SEQUENCE(seq_PH_JogF, char_script_PyramidHead, "PH_JogF", sq_idx_PH_JogF) // FUNCTION: SHH 0x10a639a0

SCRIPT_SEQUENCE_INIT(seq_PH_JogF) // FUNCTION: SHH 0x10a639f0
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "pyh_runf";

SCRIPT_SEQUENCE_EVENTS(seq_PH_JogF) // FUNCTION: SHH 0x10a63a30
	SCRIPT_SEQUENCE_EVENT(seq_PH_JogF, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a63ad0


	SCRIPT_SEQUENCE_EVENT(seq_PH_JogF, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a63af0
	SCRIPT_SEQUENCE_EVENT(seq_PH_JogF, char_script_PyramidHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a63b10
SCRIPT_SEQUENCE_TICK(seq_PH_JogF, char_script_PyramidHead) // FUNCTION: SHH 0x10a63b30
	c.Phys_Nudge(0.0f, 0.0f, 0.75f);

SCRIPT_SEQUENCE_INSTANCE(seq_PH_JogF)

// Run loop with the sword held in both hands.
short sq_idx_PH_2Hand_RunF;
SCRIPT_SEQUENCE(seq_PH_2Hand_RunF, char_script_PyramidHead, "PH_2Hand_RunF", sq_idx_PH_2Hand_RunF) // FUNCTION: SHH 0x10a63b80

SCRIPT_SEQUENCE_INIT(seq_PH_2Hand_RunF) // FUNCTION: SHH 0x10a63bd0
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "pyh_2hndsword_runf";

SCRIPT_SEQUENCE_EVENTS(seq_PH_2Hand_RunF) // FUNCTION: SHH 0x10a63c10
	SCRIPT_SEQUENCE_EVENT(seq_PH_2Hand_RunF, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a63cb0


	SCRIPT_SEQUENCE_EVENT(seq_PH_2Hand_RunF, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a63cd0
	SCRIPT_SEQUENCE_EVENT(seq_PH_2Hand_RunF, char_script_PyramidHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a63cf0
SCRIPT_SEQUENCE_TICK(seq_PH_2Hand_RunF, char_script_PyramidHead) // FUNCTION: SHH 0x10a63d10

SCRIPT_SEQUENCE_INSTANCE(seq_PH_2Hand_RunF)


// Walk loop, used while the stick is between the walking and the running threshold.
short sq_idx_PH_WalkF;
SCRIPT_SEQUENCE(seq_PH_WalkF, char_script_PyramidHead, "PH_WalkF", sq_idx_PH_WalkF) // FUNCTION: SHH 0x10a63d40

SCRIPT_SEQUENCE_INIT(seq_PH_WalkF) // FUNCTION: SHH 0x10a63d90
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "pyh_walkf";

SCRIPT_SEQUENCE_EVENTS(seq_PH_WalkF) // FUNCTION: SHH 0x10a63dd0
	SCRIPT_SEQUENCE_EVENT(seq_PH_WalkF, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a63e70


	SCRIPT_SEQUENCE_EVENT(seq_PH_WalkF, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a63e90
	SCRIPT_SEQUENCE_EVENT(seq_PH_WalkF, char_script_PyramidHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a63eb0
SCRIPT_SEQUENCE_TICK(seq_PH_WalkF, char_script_PyramidHead) // FUNCTION: SHH 0x10a63ed0

SCRIPT_SEQUENCE_INSTANCE(seq_PH_WalkF)

// Quarter turn to the right with the clip's own rotation, then the idle. If the target is still more than 15
// degrees off from tick 200 on, the code finishes the turn.
short sq_idx_PH_TurnR;
SCRIPT_SEQUENCE(seq_PH_TurnR, char_script_PyramidHead, "PH_TurnR", sq_idx_PH_TurnR) // FUNCTION: SHH 0x10a63f00

SCRIPT_SEQUENCE_INIT(seq_PH_TurnR) // FUNCTION: SHH 0x10a63f50
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "pyh_turnr90";

SCRIPT_SEQUENCE_EVENTS(seq_PH_TurnR) // FUNCTION: SHH 0x10a63f80
	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnR, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a64100
	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnR, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a64120


	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnR, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a64160


	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnR, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_PH_Idle, 0, 20, false);) // FUNCTION: SHH 0x10a641a0


	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnR, char_script_PyramidHead, TFrameRangeCondition condition(0, 240, -1), ) // FUNCTION: SHH 0x10a641d0
	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnR, char_script_PyramidHead, TFrameRangeCondition condition(241, 241, 0), ) // FUNCTION: SHH 0x10a641f0
	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnR, char_script_PyramidHead, TFrameRangeCondition condition(242, -1, -1), ) // FUNCTION: SHH 0x10a64210
SCRIPT_SEQUENCE_TICK(seq_PH_TurnR, char_script_PyramidHead) // FUNCTION: SHH 0x10a64230
	if (c.Sequence_GetTick(0) >= 200 && MAbs(c.Target_Angle(0)) > 15.0)
	{
		c.Anim_Translate(false, false, true);
		c.Rotate_TowardsFacing(c.IntendedFacingDir(), 800.0f, false, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_PH_TurnR)

// Quarter turn to the left. From tick 200 on, the code finishes it if the target is over 15 degrees off.
short sq_idx_PH_TurnL;
SCRIPT_SEQUENCE(seq_PH_TurnL, char_script_PyramidHead, "PH_TurnL", sq_idx_PH_TurnL) // FUNCTION: SHH 0x10a642f0

SCRIPT_SEQUENCE_INIT(seq_PH_TurnL) // FUNCTION: SHH 0x10a64340
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "pyh_turnl90";

SCRIPT_SEQUENCE_EVENTS(seq_PH_TurnL) // FUNCTION: SHH 0x10a64370
	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnL, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a644f0
	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnL, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a64510


	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnL, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a64550


	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnL, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_PH_Idle, 0, 20, false);) // FUNCTION: SHH 0x10a64590


	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnL, char_script_PyramidHead, TFrameRangeCondition condition(0, 240, -1), ) // FUNCTION: SHH 0x10a645c0
	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnL, char_script_PyramidHead, TFrameRangeCondition condition(241, 241, 0), ) // FUNCTION: SHH 0x10a645e0
	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnL, char_script_PyramidHead, TFrameRangeCondition condition(242, -1, -1), ) // FUNCTION: SHH 0x10a64600
SCRIPT_SEQUENCE_TICK(seq_PH_TurnL, char_script_PyramidHead) // FUNCTION: SHH 0x10a64620
	if (c.Sequence_GetTick(0) >= 200 && MAbs(c.Target_Angle(0)) > 15.0)
	{
		c.Anim_Translate(false, false, true);
		c.Rotate_TowardsFacing(c.IntendedFacingDir(), 800.0f, false, false);
	}





SCRIPT_SEQUENCE_INSTANCE(seq_PH_TurnL)


// Brings the sword from the front back to the idle position after the overhead smash.
short sq_idx_PH_Smash_Trans_Idle;
SCRIPT_SEQUENCE(seq_PH_Smash_Trans_Idle, char_script_PyramidHead, "PH_Smash_Trans_Idle", sq_idx_PH_Smash_Trans_Idle) // FUNCTION: SHH 0x10a646e0

SCRIPT_SEQUENCE_INIT(seq_PH_Smash_Trans_Idle) // FUNCTION: SHH 0x10a64730
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "pyh_trans_fronttoback";

SCRIPT_SEQUENCE_EVENTS(seq_PH_Smash_Trans_Idle) // FUNCTION: SHH 0x10a64760
	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash_Trans_Idle, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a64800
	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash_Trans_Idle, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_PH_Idle, 0, 0, false);) // FUNCTION: SHH 0x10a64820


	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash_Trans_Idle, char_script_PyramidHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a64850
SCRIPT_SEQUENCE_TICK(seq_PH_Smash_Trans_Idle, char_script_PyramidHead) // FUNCTION: SHH 0x10a64870

SCRIPT_SEQUENCE_INSTANCE(seq_PH_Smash_Trans_Idle)
