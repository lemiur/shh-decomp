// SHV_AxeHead_SeqNavigation.cpp
#include "SHV_AxeHeadCharacter.h"
#include "AutoGenCharSeq.h"
#include "StdDynArray.hpp"







// Idle loop. Like nearly all the sequences in this file, it plays an "EBL" voice line when it starts.
short sq_idx_AxeHead_Idle;
SCRIPT_SEQUENCE(seq_AxeHead_Idle, char_script_AxeHead, "AxeHead_Idle", sq_idx_AxeHead_Idle) // FUNCTION: SHH 0x1099bec0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Idle) // FUNCTION: SHH 0x1099bf10
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "AHD_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Idle) // FUNCTION: SHH 0x1099bf40
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099bfe0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099c000


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099c030
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Idle, char_script_AxeHead) // FUNCTION: SHH 0x1099c050

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Idle)


// Second idle clip. Plays once, fully committed, and then lets the state pick the next sequence.
short sq_idx_AxeHead_Idle_B;
SCRIPT_SEQUENCE(seq_AxeHead_Idle_B, char_script_AxeHead, "AxeHead_Idle_B", sq_idx_AxeHead_Idle_B) // FUNCTION: SHH 0x1099c080

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Idle_B) // FUNCTION: SHH 0x1099c0d0
	m_defaultCategory.Set(_sqcat_fullycommitted);



	m_animName = "AHD_Idle_V2";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Idle_B) // FUNCTION: SHH 0x1099c100
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle_B, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099c1c0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle_B, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099c1e0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle_B, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099c210


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle_B, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099c240
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Idle_B, char_script_AxeHead) // FUNCTION: SHH 0x1099c260

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Idle_B)


// Third idle clip. Plays once like the second one.
short sq_idx_AxeHead_Idle_C;
SCRIPT_SEQUENCE(seq_AxeHead_Idle_C, char_script_AxeHead, "AxeHead_Idle_C", sq_idx_AxeHead_Idle_C) // FUNCTION: SHH 0x1099c290

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Idle_C) // FUNCTION: SHH 0x1099c2e0
	m_defaultCategory.Set(_sqcat_fullycommitted);



	m_animName = "AHD_Idle_V3";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Idle_C) // FUNCTION: SHH 0x1099c310
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle_C, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099c3d0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle_C, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099c3f0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle_C, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099c420


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle_C, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099c450
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Idle_C, char_script_AxeHead) // FUNCTION: SHH 0x1099c470

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Idle_C)


// First of the four forward walks. Whenever the clip ends, one of the four is picked at random to go on with,
// as long as the stick speed is in the walking range.
short sq_idx_AxeHead_WalkF_1;
SCRIPT_SEQUENCE(seq_AxeHead_WalkF_1, char_script_AxeHead, "AxeHead_WalkF_1", sq_idx_AxeHead_WalkF_1) // FUNCTION: SHH 0x1099c4a0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_WalkF_1) // FUNCTION: SHH 0x1099c4f0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_WalkF";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_WalkF_1) // FUNCTION: SHH 0x1099c530
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_1, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099c5f0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_1, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099c610


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_1, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), short sWalk = sq_idx_AxeHead_WalkF_1; if (c.Nav_SelectWalkSequence(sWalk) && !c.IsCurSequence(sWalk)) { c.Blend(sWalk, 0, 15, false); }) // FUNCTION: SHH 0x1099c640




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_1, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099c6b0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_WalkF_1, char_script_AxeHead) // FUNCTION: SHH 0x1099c6d0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_WalkF_1)


// Second forward walk. Goes on with a random one of the four when the clip ends.
short sq_idx_AxeHead_WalkF_2;
SCRIPT_SEQUENCE(seq_AxeHead_WalkF_2, char_script_AxeHead, "AxeHead_WalkF_2", sq_idx_AxeHead_WalkF_2) // FUNCTION: SHH 0x1099c700

SCRIPT_SEQUENCE_INIT(seq_AxeHead_WalkF_2) // FUNCTION: SHH 0x1099c750
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_WalkF_v2";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_WalkF_2) // FUNCTION: SHH 0x1099c790
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_2, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099c850
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_2, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099c870


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_2, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), short sWalk = sq_idx_AxeHead_WalkF_1; if (c.Nav_SelectWalkSequence(sWalk) && !c.IsCurSequence(sWalk)) { c.Blend(sWalk, 0, 15, false); }) // FUNCTION: SHH 0x1099c8a0




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_2, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099c910
SCRIPT_SEQUENCE_TICK(seq_AxeHead_WalkF_2, char_script_AxeHead) // FUNCTION: SHH 0x1099c930

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_WalkF_2)


// Third forward walk. Goes on with a random one of the four when the clip ends.
short sq_idx_AxeHead_WalkF_3;
SCRIPT_SEQUENCE(seq_AxeHead_WalkF_3, char_script_AxeHead, "AxeHead_WalkF_3", sq_idx_AxeHead_WalkF_3) // FUNCTION: SHH 0x1099c960

SCRIPT_SEQUENCE_INIT(seq_AxeHead_WalkF_3) // FUNCTION: SHH 0x1099c9b0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_WalkF_v3";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_WalkF_3) // FUNCTION: SHH 0x1099c9f0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_3, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099cab0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_3, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099cad0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_3, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), short sWalk = sq_idx_AxeHead_WalkF_1; if (c.Nav_SelectWalkSequence(sWalk) && !c.IsCurSequence(sWalk)) { c.Blend(sWalk, 0, 15, false); }) // FUNCTION: SHH 0x1099cb00




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_3, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099cb70
SCRIPT_SEQUENCE_TICK(seq_AxeHead_WalkF_3, char_script_AxeHead) // FUNCTION: SHH 0x1099cb90

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_WalkF_3)


// Fourth forward walk. Goes on with a random one of the four when the clip ends.
short sq_idx_AxeHead_WalkF_4;
SCRIPT_SEQUENCE(seq_AxeHead_WalkF_4, char_script_AxeHead, "AxeHead_WalkF_4", sq_idx_AxeHead_WalkF_4) // FUNCTION: SHH 0x1099cbc0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_WalkF_4) // FUNCTION: SHH 0x1099cc10
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_WalkF_v4";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_WalkF_4) // FUNCTION: SHH 0x1099cc50
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_4, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099cd10
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_4, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099cd30


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_4, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), short sWalk = sq_idx_AxeHead_WalkF_1; if (c.Nav_SelectWalkSequence(sWalk) && !c.IsCurSequence(sWalk)) { c.Blend(sWalk, 0, 15, false); }) // FUNCTION: SHH 0x1099cd60




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_4, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099cdd0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_WalkF_4, char_script_AxeHead) // FUNCTION: SHH 0x1099cdf0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_WalkF_4)


// Forward run loop, which the navigation state uses when the stick is pushed beyond the walking range.
short sq_idx_AxeHead_RunF;
SCRIPT_SEQUENCE(seq_AxeHead_RunF, char_script_AxeHead, "AxeHead_RunF", sq_idx_AxeHead_RunF) // FUNCTION: SHH 0x1099ce20

SCRIPT_SEQUENCE_INIT(seq_AxeHead_RunF) // FUNCTION: SHH 0x1099ce70
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_RunF";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_RunF) // FUNCTION: SHH 0x1099ceb0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_RunF, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099cf50
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_RunF, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099cf70


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_RunF, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099cfa0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_RunF, char_script_AxeHead) // FUNCTION: SHH 0x1099cfc0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_RunF)


// Walk in any direction. Blends between forward and backward walk clips, with the quarter-turn clips for right
// and left and the idle clip in the center.
short sq_idx_AxeHead_Omni_Walk;
SCRIPT_SEQUENCE(seq_AxeHead_Omni_Walk, char_script_AxeHead, "AxeHead_Omni_Walk", sq_idx_AxeHead_Omni_Walk) // FUNCTION: SHH 0x1099cff0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Omni_Walk) // FUNCTION: SHH 0x1099d040
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_WalkF, AHD_TurnR90, AHD_WalkB, AHD_TurnL90, AHD_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Omni_Walk) // FUNCTION: SHH 0x1099d090

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Walk, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099d130
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Walk, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099d150


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Walk, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099d180
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Omni_Walk, char_script_AxeHead) // FUNCTION: SHH 0x1099d1a0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Omni_Walk)

// Run in any direction. All four directions share the forward run clip, with the idle clip in the center. Plays
// an "EBH" voice line when it starts.
short sq_idx_AxeHead_Omni_Run;
SCRIPT_SEQUENCE(seq_AxeHead_Omni_Run, char_script_AxeHead, "AxeHead_Omni_Run", sq_idx_AxeHead_Omni_Run) // FUNCTION: SHH 0x1099d1d0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Omni_Run) // FUNCTION: SHH 0x1099d220
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_RunF, AHD_RunF, AHD_RunF, AHD_RunF, AHD_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Omni_Run) // FUNCTION: SHH 0x1099d270
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Run, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099d330
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Run, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBH", 0, true, true, 0);) // FUNCTION: SHH 0x1099d350


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Run, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x1099d380
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Run, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099d3a0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Omni_Run, char_script_AxeHead) // FUNCTION: SHH 0x1099d3c0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Omni_Run)



// Quarter turn to the left on the spot, played once.
short sq_idx_AxeHead_TurnL;
SCRIPT_SEQUENCE(seq_AxeHead_TurnL, char_script_AxeHead, "AxeHead_TurnL", sq_idx_AxeHead_TurnL) // FUNCTION: SHH 0x1099d3f0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_TurnL) // FUNCTION: SHH 0x1099d440
	m_defaultCategory.Set(_sqcat_idle);

	m_animName = "AHD_TurnL90";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_TurnL) // FUNCTION: SHH 0x1099d470

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnL, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099d510
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnL, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099d530


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnL, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099d560
SCRIPT_SEQUENCE_TICK(seq_AxeHead_TurnL, char_script_AxeHead) // FUNCTION: SHH 0x1099d580

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_TurnL)


// Quarter turn to the right on the spot, played once.
short sq_idx_AxeHead_TurnR;
SCRIPT_SEQUENCE(seq_AxeHead_TurnR, char_script_AxeHead, "AxeHead_TurnR", sq_idx_AxeHead_TurnR) // FUNCTION: SHH 0x1099d5b0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_TurnR) // FUNCTION: SHH 0x1099d600
	m_defaultCategory.Set(_sqcat_idle);

	m_animName = "AHD_TurnR90";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_TurnR) // FUNCTION: SHH 0x1099d630

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnR, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099d6d0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099d6f0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnR, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099d720
SCRIPT_SEQUENCE_TICK(seq_AxeHead_TurnR, char_script_AxeHead) // FUNCTION: SHH 0x1099d740

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_TurnR)

// Looping turn to the left while stalking. Uses the quarter-turn clip with the clip's own movement switched
// off.
short sq_idx_AxeHead_TurnL_Stalk;
SCRIPT_SEQUENCE(seq_AxeHead_TurnL_Stalk, char_script_AxeHead, "AxeHead_TurnL_Stalk", sq_idx_AxeHead_TurnL_Stalk) // FUNCTION: SHH 0x1099d770

SCRIPT_SEQUENCE_INIT(seq_AxeHead_TurnL_Stalk) // FUNCTION: SHH 0x1099d7c0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_TurnL90";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_TurnL_Stalk) // FUNCTION: SHH 0x1099d800
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnL_Stalk, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099d8c0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnL_Stalk, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1099d8e0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnL_Stalk, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1099d920


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnL_Stalk, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099d950
SCRIPT_SEQUENCE_TICK(seq_AxeHead_TurnL_Stalk, char_script_AxeHead) // FUNCTION: SHH 0x1099d970

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_TurnL_Stalk)

// Looping turn to the right while stalking. Uses the quarter-turn clip with the clip's own movement switched
// off.
short sq_idx_AxeHead_TurnR_Stalk;
SCRIPT_SEQUENCE(seq_AxeHead_TurnR_Stalk, char_script_AxeHead, "AxeHead_TurnR_Stalk", sq_idx_AxeHead_TurnR_Stalk) // FUNCTION: SHH 0x1099d9a0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_TurnR_Stalk) // FUNCTION: SHH 0x1099d9f0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_TurnR90";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_TurnR_Stalk) // FUNCTION: SHH 0x1099da30
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnR_Stalk, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099daf0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnR_Stalk, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1099db10
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnR_Stalk, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1099db50


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnR_Stalk, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099db80
SCRIPT_SEQUENCE_TICK(seq_AxeHead_TurnR_Stalk, char_script_AxeHead) // FUNCTION: SHH 0x1099dba0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_TurnR_Stalk)

// Stalking in any direction. Blends between a forward walk, a backward walk, side steps to the right and left,
// and the idle clip in the center.
short sq_idx_AxeHead_Omni_Stalk;
SCRIPT_SEQUENCE(seq_AxeHead_Omni_Stalk, char_script_AxeHead, "AxeHead_Omni_Stalk", sq_idx_AxeHead_Omni_Stalk) // FUNCTION: SHH 0x1099dbd0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Omni_Stalk) // FUNCTION: SHH 0x1099dc20
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);


	m_animName = "AHD_WalkF_v3, AHD_StalkR, AHD_WalkB, AHD_StalkL, AHD_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Omni_Stalk) // FUNCTION: SHH 0x1099dc60

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Stalk, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099dd00
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Stalk, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099dd20


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Stalk, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099dd50
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Omni_Stalk, char_script_AxeHead) // FUNCTION: SHH 0x1099dd70

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Omni_Stalk)
