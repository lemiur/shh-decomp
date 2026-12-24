// SHV_Smog_SeqNavigation.cpp
#include "SHV_SmogCharacter.h"
#include "AutoGenCharSeq.h"



// Picks one of the eleven idle animations at random. With bFast false it always returns the first one.
short char_script_Smog::Nav_GetRandom_Idle(bool bFast) // FUNCTION: SHH 0x109e0c40
{
	char_script_Smog& c = *this;

	if (!bFast)
		return sq_idx_Smog_Idle_Base1;

	switch (c.giRandom(0, 10))
	{
		default:
		case 0: return sq_idx_Smog_Idle_Base1;
		case 1: return sq_idx_Smog_Idle_Base2;
		case 2: return sq_idx_Smog_Idle_Base3;

		case 3: return sq_idx_Smog_Idle_LeanL1;
		case 4: return sq_idx_Smog_Idle_LeanL2;
		case 5: return sq_idx_Smog_Idle_LeanL3;
		case 6: return sq_idx_Smog_Idle_LeanL4;

		case 7: return sq_idx_Smog_Idle_LeanR1;
		case 8: return sq_idx_Smog_Idle_LeanR2;
		case 9: return sq_idx_Smog_Idle_LeanR3;
		case 10: return sq_idx_Smog_Idle_LeanR4;
	}
}



// Picks one of the six forward walk animations at random. With bFast false it always returns the first one.
short char_script_Smog::Nav_GetRandom_Walk(bool bFast) // FUNCTION: SHH 0x109e0d10
{
	char_script_Smog& c = *this;

	if (!bFast)
		return sq_idx_Smog_WalkF1;

	switch (c.giRandom(0, 5))
	{
		default:
		case 0: return sq_idx_Smog_WalkF1;
		case 1: return sq_idx_Smog_WalkF2;
		case 2: return sq_idx_Smog_WalkF3;
		case 3: return sq_idx_Smog_WalkF4;
		case 4: return sq_idx_Smog_WalkF5;
		case 5: return sq_idx_Smog_WalkF6;
	}
}
























// Basic standing idle. Each time it ends, another idle animation is picked at random. The other Idle_Base and
// Idle_Lean sequences below work the same way.
short sq_idx_Smog_Idle_Base1;
SCRIPT_SEQUENCE(seq_Smog_Idle_Base1, char_script_Smog, "Smog_Idle_Base1", sq_idx_Smog_Idle_Base1) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_Base1) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_base1"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_Base1) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base1, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base1, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base1, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_Base1, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_Base1) short sq_idx_Smog_Idle_Base2; // FUNCTION: SHH 0x109e0da0 // FUNCTION: SHH 0x109e0df0 // FUNCTION: SHH 0x109e0e20 // FUNCTION: SHH 0x109e0ec0 // FUNCTION: SHH 0x109e0ee0 // FUNCTION: SHH 0x109e0f30 // FUNCTION: SHH 0x109e0f50
SCRIPT_SEQUENCE(seq_Smog_Idle_Base2, char_script_Smog, "Smog_Idle_Base2", sq_idx_Smog_Idle_Base2) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_Base2) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_base2"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_Base2) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base2, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base2, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base2, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_Base2, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_Base2) short sq_idx_Smog_Idle_Base3; // FUNCTION: SHH 0x109e0f80 // FUNCTION: SHH 0x109e0fd0 // FUNCTION: SHH 0x109e1000 // FUNCTION: SHH 0x109e10a0 // FUNCTION: SHH 0x109e10c0 // FUNCTION: SHH 0x109e1110 // FUNCTION: SHH 0x109e1130
SCRIPT_SEQUENCE(seq_Smog_Idle_Base3, char_script_Smog, "Smog_Idle_Base3", sq_idx_Smog_Idle_Base3) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_Base3) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_base3"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_Base3) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base3, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base3, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base3, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_Base3, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_Base3) // FUNCTION: SHH 0x109e1160 // FUNCTION: SHH 0x109e11b0 // FUNCTION: SHH 0x109e11e0 // FUNCTION: SHH 0x109e1280 // FUNCTION: SHH 0x109e12a0 // FUNCTION: SHH 0x109e12f0 // FUNCTION: SHH 0x109e1310
short sq_idx_Smog_Idle_LeanL1;
SCRIPT_SEQUENCE(seq_Smog_Idle_LeanL1, char_script_Smog, "Smog_Idle_LeanL1", sq_idx_Smog_Idle_LeanL1) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_LeanL1) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_leanl1"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_LeanL1) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL1, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL1, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL1, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_LeanL1, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_LeanL1) short sq_idx_Smog_Idle_LeanL2; // FUNCTION: SHH 0x109e1340 // FUNCTION: SHH 0x109e1390 // FUNCTION: SHH 0x109e13c0 // FUNCTION: SHH 0x109e1460 // FUNCTION: SHH 0x109e1480 // FUNCTION: SHH 0x109e14d0 // FUNCTION: SHH 0x109e14f0
SCRIPT_SEQUENCE(seq_Smog_Idle_LeanL2, char_script_Smog, "Smog_Idle_LeanL2", sq_idx_Smog_Idle_LeanL2) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_LeanL2) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_leanl2"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_LeanL2) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL2, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL2, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL2, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_LeanL2, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_LeanL2) short sq_idx_Smog_Idle_LeanL3; // FUNCTION: SHH 0x109e1520 // FUNCTION: SHH 0x109e1570 // FUNCTION: SHH 0x109e15a0 // FUNCTION: SHH 0x109e1640 // FUNCTION: SHH 0x109e1660 // FUNCTION: SHH 0x109e16b0 // FUNCTION: SHH 0x109e16d0
SCRIPT_SEQUENCE(seq_Smog_Idle_LeanL3, char_script_Smog, "Smog_Idle_LeanL3", sq_idx_Smog_Idle_LeanL3) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_LeanL3) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_leanl3"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_LeanL3) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL3, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL3, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL3, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_LeanL3, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_LeanL3) short sq_idx_Smog_Idle_LeanL4; // FUNCTION: SHH 0x109e1700 // FUNCTION: SHH 0x109e1750 // FUNCTION: SHH 0x109e1780 // FUNCTION: SHH 0x109e1820 // FUNCTION: SHH 0x109e1840 // FUNCTION: SHH 0x109e1890 // FUNCTION: SHH 0x109e18b0
SCRIPT_SEQUENCE(seq_Smog_Idle_LeanL4, char_script_Smog, "Smog_Idle_LeanL4", sq_idx_Smog_Idle_LeanL4) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_LeanL4) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_leanl4"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_LeanL4) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL4, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL4, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL4, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_LeanL4, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_LeanL4) // FUNCTION: SHH 0x109e18e0 // FUNCTION: SHH 0x109e1930 // FUNCTION: SHH 0x109e1960 // FUNCTION: SHH 0x109e1a00 // FUNCTION: SHH 0x109e1a20 // FUNCTION: SHH 0x109e1a70 // FUNCTION: SHH 0x109e1a90
short sq_idx_Smog_Idle_LeanR1;
SCRIPT_SEQUENCE(seq_Smog_Idle_LeanR1, char_script_Smog, "Smog_Idle_LeanR1", sq_idx_Smog_Idle_LeanR1) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_LeanR1) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_leanr1"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_LeanR1) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR1, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR1, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR1, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_LeanR1, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_LeanR1) short sq_idx_Smog_Idle_LeanR2; // FUNCTION: SHH 0x109e1ac0 // FUNCTION: SHH 0x109e1b10 // FUNCTION: SHH 0x109e1b40 // FUNCTION: SHH 0x109e1be0 // FUNCTION: SHH 0x109e1c00 // FUNCTION: SHH 0x109e1c50 // FUNCTION: SHH 0x109e1c70
SCRIPT_SEQUENCE(seq_Smog_Idle_LeanR2, char_script_Smog, "Smog_Idle_LeanR2", sq_idx_Smog_Idle_LeanR2) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_LeanR2) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_leanr2"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_LeanR2) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR2, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR2, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR2, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_LeanR2, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_LeanR2) short sq_idx_Smog_Idle_LeanR3; // FUNCTION: SHH 0x109e1ca0 // FUNCTION: SHH 0x109e1cf0 // FUNCTION: SHH 0x109e1d20 // FUNCTION: SHH 0x109e1dc0 // FUNCTION: SHH 0x109e1de0 // FUNCTION: SHH 0x109e1e30 // FUNCTION: SHH 0x109e1e50
SCRIPT_SEQUENCE(seq_Smog_Idle_LeanR3, char_script_Smog, "Smog_Idle_LeanR3", sq_idx_Smog_Idle_LeanR3) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_LeanR3) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_leanr3"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_LeanR3) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR3, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR3, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR3, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_LeanR3, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_LeanR3) short sq_idx_Smog_Idle_LeanR4; // FUNCTION: SHH 0x109e1e80 // FUNCTION: SHH 0x109e1ed0 // FUNCTION: SHH 0x109e1f00 // FUNCTION: SHH 0x109e1fa0 // FUNCTION: SHH 0x109e1fc0 // FUNCTION: SHH 0x109e2010 // FUNCTION: SHH 0x109e2030
SCRIPT_SEQUENCE(seq_Smog_Idle_LeanR4, char_script_Smog, "Smog_Idle_LeanR4", sq_idx_Smog_Idle_LeanR4) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_LeanR4) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_leanr4"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_LeanR4) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR4, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR4, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR4, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_LeanR4, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_LeanR4) // FUNCTION: SHH 0x109e2060 // FUNCTION: SHH 0x109e20b0 // FUNCTION: SHH 0x109e20e0 // FUNCTION: SHH 0x109e2180 // FUNCTION: SHH 0x109e21a0 // FUNCTION: SHH 0x109e21f0 // FUNCTION: SHH 0x109e2210





















// Forward walk. When it ends, one of the six walk animations is picked at random, so the gait varies. The other
// WalkF sequences below work the same way.
short sq_idx_Smog_WalkF1;
SCRIPT_SEQUENCE(seq_Smog_WalkF1, char_script_Smog, "Smog_WalkF1", sq_idx_Smog_WalkF1) SCRIPT_SEQUENCE_INIT(seq_Smog_WalkF1) m_defaultCategory.Set(_sqcat_walk); m_defaultCategory.Set(_sqcat_smoothinterp); m_animName = "Smog_WalkF1"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_WalkF1) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF1, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF1, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Nav_GetRandom_Walk(true), 0, 10, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF1, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_WalkF1, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_WalkF1) short sq_idx_Smog_WalkF2; // FUNCTION: SHH 0x109e2240 // FUNCTION: SHH 0x109e2290 // FUNCTION: SHH 0x109e22c0 // FUNCTION: SHH 0x109e2360 // FUNCTION: SHH 0x109e2380 // FUNCTION: SHH 0x109e23b0 // FUNCTION: SHH 0x109e23d0
SCRIPT_SEQUENCE(seq_Smog_WalkF2, char_script_Smog, "Smog_WalkF2", sq_idx_Smog_WalkF2) SCRIPT_SEQUENCE_INIT(seq_Smog_WalkF2) m_defaultCategory.Set(_sqcat_walk); m_defaultCategory.Set(_sqcat_smoothinterp); m_animName = "Smog_WalkF2"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_WalkF2) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF2, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF2, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Nav_GetRandom_Walk(true), 0, 10, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF2, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_WalkF2, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_WalkF2) short sq_idx_Smog_WalkF3; // FUNCTION: SHH 0x109e2400 // FUNCTION: SHH 0x109e2450 // FUNCTION: SHH 0x109e2480 // FUNCTION: SHH 0x109e2520 // FUNCTION: SHH 0x109e2540 // FUNCTION: SHH 0x109e2570 // FUNCTION: SHH 0x109e2590
SCRIPT_SEQUENCE(seq_Smog_WalkF3, char_script_Smog, "Smog_WalkF3", sq_idx_Smog_WalkF3) SCRIPT_SEQUENCE_INIT(seq_Smog_WalkF3) m_defaultCategory.Set(_sqcat_walk); m_defaultCategory.Set(_sqcat_smoothinterp); m_animName = "Smog_WalkF3"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_WalkF3) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF3, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF3, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Nav_GetRandom_Walk(true), 0, 10, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF3, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_WalkF3, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_WalkF3) short sq_idx_Smog_WalkF4; // FUNCTION: SHH 0x109e25c0 // FUNCTION: SHH 0x109e2610 // FUNCTION: SHH 0x109e2640 // FUNCTION: SHH 0x109e26e0 // FUNCTION: SHH 0x109e2700 // FUNCTION: SHH 0x109e2730 // FUNCTION: SHH 0x109e2750
SCRIPT_SEQUENCE(seq_Smog_WalkF4, char_script_Smog, "Smog_WalkF4", sq_idx_Smog_WalkF4) SCRIPT_SEQUENCE_INIT(seq_Smog_WalkF4) m_defaultCategory.Set(_sqcat_walk); m_defaultCategory.Set(_sqcat_smoothinterp); m_animName = "Smog_WalkF4"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_WalkF4) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF4, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF4, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Nav_GetRandom_Walk(true), 0, 10, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF4, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_WalkF4, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_WalkF4) short sq_idx_Smog_WalkF5; // FUNCTION: SHH 0x109e2780 // FUNCTION: SHH 0x109e27d0 // FUNCTION: SHH 0x109e2800 // FUNCTION: SHH 0x109e28a0 // FUNCTION: SHH 0x109e28c0 // FUNCTION: SHH 0x109e28f0 // FUNCTION: SHH 0x109e2910
SCRIPT_SEQUENCE(seq_Smog_WalkF5, char_script_Smog, "Smog_WalkF5", sq_idx_Smog_WalkF5) SCRIPT_SEQUENCE_INIT(seq_Smog_WalkF5) m_defaultCategory.Set(_sqcat_walk); m_defaultCategory.Set(_sqcat_smoothinterp); m_animName = "Smog_WalkF5"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_WalkF5) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF5, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF5, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Nav_GetRandom_Walk(true), 0, 10, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF5, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_WalkF5, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_WalkF5) short sq_idx_Smog_WalkF6; // FUNCTION: SHH 0x109e2940 // FUNCTION: SHH 0x109e2990 // FUNCTION: SHH 0x109e29c0 // FUNCTION: SHH 0x109e2a60 // FUNCTION: SHH 0x109e2a80 // FUNCTION: SHH 0x109e2ab0 // FUNCTION: SHH 0x109e2ad0
SCRIPT_SEQUENCE(seq_Smog_WalkF6, char_script_Smog, "Smog_WalkF6", sq_idx_Smog_WalkF6) SCRIPT_SEQUENCE_INIT(seq_Smog_WalkF6) m_defaultCategory.Set(_sqcat_walk); m_defaultCategory.Set(_sqcat_smoothinterp); m_animName = "Smog_WalkF6"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_WalkF6) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF6, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF6, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Nav_GetRandom_Walk(true), 0, 10, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF6, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_WalkF6, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_WalkF6) // FUNCTION: SHH 0x109e2b00 // FUNCTION: SHH 0x109e2b50 // FUNCTION: SHH 0x109e2b80 // FUNCTION: SHH 0x109e2c20 // FUNCTION: SHH 0x109e2c40 // FUNCTION: SHH 0x109e2c70 // FUNCTION: SHH 0x109e2c90


// Looping slow turn to the left. The animation's own movement is off while it plays, so the Smog stays in
// place.
short sq_idx_Smog_TurnL;
SCRIPT_SEQUENCE(seq_Smog_TurnL, char_script_Smog, "Smog_TurnL", sq_idx_Smog_TurnL) // FUNCTION: SHH 0x109e2cc0

SCRIPT_SEQUENCE_INIT(seq_Smog_TurnL) // FUNCTION: SHH 0x109e2d10
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);



	m_animName = "Smog_TurnL90_Slow";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_TurnL) // FUNCTION: SHH 0x109e2d50
	SCRIPT_SEQUENCE_EVENT(seq_Smog_TurnL, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109e2e10
	SCRIPT_SEQUENCE_EVENT(seq_Smog_TurnL, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x109e2e30


	SCRIPT_SEQUENCE_EVENT(seq_Smog_TurnL, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x109e2e60


	SCRIPT_SEQUENCE_EVENT(seq_Smog_TurnL, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109e2e90
SCRIPT_SEQUENCE_TICK(seq_Smog_TurnL, char_script_Smog) // FUNCTION: SHH 0x109e2eb0

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_TurnL)


// Looping slow turn to the right, also with the animation's own movement off.
short sq_idx_Smog_TurnR;
SCRIPT_SEQUENCE(seq_Smog_TurnR, char_script_Smog, "Smog_TurnR", sq_idx_Smog_TurnR) // FUNCTION: SHH 0x109e2ee0

SCRIPT_SEQUENCE_INIT(seq_Smog_TurnR) // FUNCTION: SHH 0x109e2f30
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);



	m_animName = "Smog_TurnR90_Slow";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_TurnR) // FUNCTION: SHH 0x109e2f70
	SCRIPT_SEQUENCE_EVENT(seq_Smog_TurnR, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109e3030
	SCRIPT_SEQUENCE_EVENT(seq_Smog_TurnR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x109e3050


	SCRIPT_SEQUENCE_EVENT(seq_Smog_TurnR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x109e3080


	SCRIPT_SEQUENCE_EVENT(seq_Smog_TurnR, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109e30b0
SCRIPT_SEQUENCE_TICK(seq_Smog_TurnR, char_script_Smog) // FUNCTION: SHH 0x109e30d0

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_TurnR)


// Additive layer that moves the blisters while the Smog is alive. It repeats itself, and changes to the faster
// reaction layer as soon as the Smog plays a hit or grab reaction.
short sq_idx_Smog_Blister_Layer;
SCRIPT_SEQUENCE(seq_Smog_Blister_Layer, char_script_Smog, "Smog_Blister_Layer", sq_idx_Smog_Blister_Layer) // FUNCTION: SHH 0x109e3100

SCRIPT_SEQUENCE_INIT(seq_Smog_Blister_Layer) // FUNCTION: SHH 0x109e3150
	m_animName = "Smog_Idle_AdditiveBlend";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Blister_Layer) // FUNCTION: SHH 0x109e3170
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109e3210
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer, 23, 10, 10, 5, 1.0f, true);) // FUNCTION: SHH 0x109e3230


	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer, char_script_Smog, TFrameRangeCondition condition(5, 178, -1), ) // FUNCTION: SHH 0x109e3270
SCRIPT_SEQUENCE_TICK(seq_Smog_Blister_Layer, char_script_Smog) // FUNCTION: SHH 0x109e3290
	if (c.IsSqCat(TBitField<96>(_sqcat_reaction, _sqcat_grabreact), -1))
		c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer_Reaction, 23, 10, 10, 5, 1.0f, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Blister_Layer)

// Blister layer at five times the speed, started by a hit or grab reaction. At each end it is an even chance
// whether it repeats or returns to the normal blister layer.
short sq_idx_Smog_Blister_Layer_Reaction;
SCRIPT_SEQUENCE(seq_Smog_Blister_Layer_Reaction, char_script_Smog, "Smog_Blister_Layer_Reaction", sq_idx_Smog_Blister_Layer_Reaction) // FUNCTION: SHH 0x109e3320

SCRIPT_SEQUENCE_INIT(seq_Smog_Blister_Layer_Reaction) // FUNCTION: SHH 0x109e3370
	m_animName = "Smog_Idle_AdditiveBlend";
	m_speed = 5.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Blister_Layer_Reaction) // FUNCTION: SHH 0x109e33a0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Reaction, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109e3440
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Reaction, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.giRandom(0, 1)) { c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer, 23, 10, 10, 5, 1.0f, true); } else { c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer_Reaction, 23, 10, 10, 5, 1.0f, true); }) // FUNCTION: SHH 0x109e3460





	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Reaction, char_script_Smog, TFrameRangeCondition condition(5, 178, -1), ) // FUNCTION: SHH 0x109e34d0
SCRIPT_SEQUENCE_TICK(seq_Smog_Blister_Layer_Reaction, char_script_Smog) // FUNCTION: SHH 0x109e34f0

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Blister_Layer_Reaction)


// First blister layer after death, at 2.5 times the speed. Plays twice, then goes on to
// Smog_Blister_Layer_Death_2.
short sq_idx_Smog_Blister_Layer_Death;
SCRIPT_SEQUENCE(seq_Smog_Blister_Layer_Death, char_script_Smog, "Smog_Blister_Layer_Death", sq_idx_Smog_Blister_Layer_Death) // FUNCTION: SHH 0x109e3520

SCRIPT_SEQUENCE_INIT(seq_Smog_Blister_Layer_Death) // FUNCTION: SHH 0x109e3570
	m_animName = "Smog_Idle_AdditiveBlend";
	m_speed = 2.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Blister_Layer_Death) // FUNCTION: SHH 0x109e35a0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109e3660
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.iDeathLayerLoops == -1) { c.iDeathLayerLoops = c.iDeathLayerLoops + 1; }) // FUNCTION: SHH 0x109e3680



	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.iDeathLayerLoops = c.iDeathLayerLoops + 1; if (c.iDeathLayerLoops >= 2) { c.iDeathLayerLoops = 0; c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer_Death_2, 23, 10, 10, 5, 1.0f, true); } else { c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer_Death, 23, 10, 10, 5, 1.0f, true); }) // FUNCTION: SHH 0x109e36c0










	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death, char_script_Smog, TFrameRangeCondition condition(5, 178, -1), ) // FUNCTION: SHH 0x109e3750
SCRIPT_SEQUENCE_TICK(seq_Smog_Blister_Layer_Death, char_script_Smog) // FUNCTION: SHH 0x109e3770

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Blister_Layer_Death)


// Second blister layer after death, at half the speed of the first. Leads to Smog_Blister_Layer_Death_3.
short sq_idx_Smog_Blister_Layer_Death_2;
SCRIPT_SEQUENCE(seq_Smog_Blister_Layer_Death_2, char_script_Smog, "Smog_Blister_Layer_Death_2", sq_idx_Smog_Blister_Layer_Death_2) // FUNCTION: SHH 0x109e37a0

SCRIPT_SEQUENCE_INIT(seq_Smog_Blister_Layer_Death_2) // FUNCTION: SHH 0x109e37f0
	m_animName = "Smog_Idle_AdditiveBlend";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Blister_Layer_Death_2) // FUNCTION: SHH 0x109e3820
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_2, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109e38c0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_2, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.iDeathLayerLoops = c.iDeathLayerLoops + 1; if (c.iDeathLayerLoops >= 1) { c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer_Death_3, 23, 10, 10, 5, 1.0f, true); } else { c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer_Death_2, 23, 10, 10, 5, 1.0f, true); }) // FUNCTION: SHH 0x109e38e0







	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_2, char_script_Smog, TFrameRangeCondition condition(5, 178, -1), ) // FUNCTION: SHH 0x109e3960
SCRIPT_SEQUENCE_TICK(seq_Smog_Blister_Layer_Death_2, char_script_Smog) // FUNCTION: SHH 0x109e3980

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Blister_Layer_Death_2)

// Third blister layer after death, at half speed. At the end there is an even chance: either it fades out, or
// the body jerks with a hit reaction on the ground and a last, fast blister layer starts.
short sq_idx_Smog_Blister_Layer_Death_3;
SCRIPT_SEQUENCE(seq_Smog_Blister_Layer_Death_3, char_script_Smog, "Smog_Blister_Layer_Death_3", sq_idx_Smog_Blister_Layer_Death_3) // FUNCTION: SHH 0x109e39b0

SCRIPT_SEQUENCE_INIT(seq_Smog_Blister_Layer_Death_3) // FUNCTION: SHH 0x109e3a00
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "Smog_Idle_AdditiveBlend";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Blister_Layer_Death_3) // FUNCTION: SHH 0x109e3a40
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_3, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109e3ae0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_3, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.giRandom(0, 1)) { if (c.IsSqCat(_sqcat_knockdown, -1)) { c.Blend(sq_idx_Smog_R_OnBack, 0, 10, false); } else { c.Blend(sq_idx_Smog_R_OnFront, 0, 10, false); } c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer_Death_4, 23, 10, 10, 5, 1.0f, true); } else { c.StopLayeredSequence(23, 200); }) // FUNCTION: SHH 0x109e3b00














	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_3, char_script_Smog, TFrameRangeCondition condition(5, 178, -1), ) // FUNCTION: SHH 0x109e3ba0
SCRIPT_SEQUENCE_TICK(seq_Smog_Blister_Layer_Death_3, char_script_Smog) // FUNCTION: SHH 0x109e3bc0

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Blister_Layer_Death_3)


// Last blister layer after death: a short burst at five times the speed that starts to fade out at frame 100.
short sq_idx_Smog_Blister_Layer_Death_4;
SCRIPT_SEQUENCE(seq_Smog_Blister_Layer_Death_4, char_script_Smog, "Smog_Blister_Layer_Death_4", sq_idx_Smog_Blister_Layer_Death_4) // FUNCTION: SHH 0x109e3bf0

SCRIPT_SEQUENCE_INIT(seq_Smog_Blister_Layer_Death_4) // FUNCTION: SHH 0x109e3c40
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "Smog_Idle_AdditiveBlend";
	m_speed = 5.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Blister_Layer_Death_4) // FUNCTION: SHH 0x109e3c80
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_4, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109e3da0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_4, char_script_Smog, TFrameRangeCondition condition(5, 99, -1), ) // FUNCTION: SHH 0x109e3dc0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_4, char_script_Smog, TFrameRangeCondition condition(100, 100, 0), c.StopLayeredSequence(23, 200);) // FUNCTION: SHH 0x109e3de0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_4, char_script_Smog, TFrameRangeCondition condition(101, 178, -1), ) // FUNCTION: SHH 0x109e3e10
SCRIPT_SEQUENCE_TICK(seq_Smog_Blister_Layer_Death_4, char_script_Smog) // FUNCTION: SHH 0x109e3e30

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Blister_Layer_Death_4)
