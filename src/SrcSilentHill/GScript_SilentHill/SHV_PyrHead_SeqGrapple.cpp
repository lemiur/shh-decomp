// SHV_PyrHead_SeqGrapple.cpp
#include "SHV_PyramidHeadCharacter.h"

short sq_idx_PH_Grapple;




// Unfinished grapple: it has the attack category, but only plays the idle clip once and never switches on an
// attack capsule, so it cannot hit anything.
SCRIPT_SEQUENCE(seq_PH_Grapple, char_script_PyramidHead, "PH_Grapple", sq_idx_PH_Grapple) // FUNCTION: SHH 0x10a63150 ??0seq_PH_Grapple@seq_PH_Grapple_namespace@@QAE@XZ

SCRIPT_SEQUENCE_INIT(seq_PH_Grapple) // FUNCTION: SHH 0x10a631a0 ?Init@seq_PH_Grapple@seq_PH_Grapple_namespace@@UAEXXZ
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "pyh_idle";
	m_speed = 1.0f;
SCRIPT_SEQUENCE_EVENTS(seq_PH_Grapple) // FUNCTION: SHH 0x10a631f0 ?InitEvents@seq_PH_Grapple@seq_PH_Grapple_namespace@@UAEXXZ
	SCRIPT_SEQUENCE_EVENT(seq_PH_Grapple, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a632d0 ?func@functor@?4??InitEvents@seq_PH_Grapple@seq_PH_Grapple_namespace@@UAEXXZ@SAXPAUTSequence@scripting@@PAUTScriptCharacter@6@@Z

	SCRIPT_SEQUENCE_EVENT(seq_PH_Grapple, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a632f0 ?func@functor@?6??InitEvents@seq_PH_Grapple@seq_PH_Grapple_namespace@@UAEXXZ@SAXPAUTSequence@scripting@@PAUTScriptCharacter@6@@Z

	SCRIPT_SEQUENCE_EVENT(seq_PH_Grapple, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false);) // FUNCTION: SHH 0x10a63310 ?func@functor@?8??InitEvents@seq_PH_Grapple@seq_PH_Grapple_namespace@@UAEXXZ@SAXPAUTSequence@scripting@@PAUTScriptCharacter@6@@Z


	SCRIPT_SEQUENCE_EVENT(seq_PH_Grapple, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a63340 ?func@functor@?L@??InitEvents@seq_PH_Grapple@seq_PH_Grapple_namespace@@UAEXXZ@SAXPAUTSequence@scripting@@PAUTScriptCharacter@6@@Z


	SCRIPT_SEQUENCE_EVENT(seq_PH_Grapple, char_script_PyramidHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a63370 ?func@functor@?N@??InitEvents@seq_PH_Grapple@seq_PH_Grapple_namespace@@UAEXXZ@SAXPAUTSequence@scripting@@PAUTScriptCharacter@6@@Z
SCRIPT_SEQUENCE_TICK(seq_PH_Grapple, char_script_PyramidHead) // FUNCTION: SHH 0x10a63390 ?InternalTick@seq_PH_Grapple@seq_PH_Grapple_namespace@@UAEXPAUTScriptCharacter@scripting@@M@Z

SCRIPT_SEQUENCE_INSTANCE(seq_PH_Grapple)
