// SHV_BloodBoss_SeqAttack.cpp
#include "SHV_BloodBossCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "GO.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"
#include "StdMathTrig.h"




// On two legs: swings the left arm at the target. The arm can hit from frame 73 to 81. The AI may follow it up
// with a backhand of the same arm; otherwise the boss picks a new state. "Dodge_R" is the matching dodge.
short sq_idx_BloodBoss_Bi_SwingLArm;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, "BloodBoss_Bi_SwingLArm", sq_idx_BloodBoss_Bi_SwingLArm) // FUNCTION: SHH 0x10943770

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_SwingLArm) // FUNCTION: SHH 0x109437c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_SwingLeft";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_SwingLArm) // FUNCTION: SHH 0x10943800
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10943ab0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Rotate_FaceTarget(c.stalkTarget, 400.0f, 0, 5.0f);) // FUNCTION: SHH 0x10943ad0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10943b10


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(0, 72, -1), ) // FUNCTION: SHH 0x10943b40
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(73, 73, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true);) // FUNCTION: SHH 0x10943b60


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(74, 80, -1), ) // FUNCTION: SHH 0x10943ba0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(81, 81, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false);) // FUNCTION: SHH 0x10943bc0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(82, 84, -1), ) // FUNCTION: SHH 0x10943c00
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(85, 85, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 90.0f), sq_idx_BloodBoss_Bi_BackhandLArm_Trans, 65, 20, false, 24);) // FUNCTION: SHH 0x10943c20


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(86, -1, -1), ) // FUNCTION: SHH 0x10943d10
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss) // FUNCTION: SHH 0x10943d30
	c.Melee_OfferPerfectDefense("Dodge_R", 46, 64, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_SwingLArm)
// On two legs: swings the right arm. A backhand or, with over two parts broken, an overhead swing may follow.
short sq_idx_BloodBoss_Bi_SwingRArm;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, "BloodBoss_Bi_SwingRArm", sq_idx_BloodBoss_Bi_SwingRArm) // FUNCTION: SHH 0x10943d70

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_SwingRArm) // FUNCTION: SHH 0x10943dc0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_SwingRight";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_SwingRArm) // FUNCTION: SHH 0x10943e00
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10944150
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Rotate_FaceTarget(c.stalkTarget, 400.0f, 0, 5.0f);) // FUNCTION: SHH 0x10944170


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109441b0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(0, 72, -1), ) // FUNCTION: SHH 0x109441e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(73, 73, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true);) // FUNCTION: SHH 0x10944200


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(74, 80, -1), ) // FUNCTION: SHH 0x10944240
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(81, 81, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false);) // FUNCTION: SHH 0x10944260


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(82, 84, -1), ) // FUNCTION: SHH 0x109442a0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(85, 85, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f), sq_idx_BloodBoss_Bi_BackhandRArm_Trans, 65, 20, false, 24);) // FUNCTION: SHH 0x109442c0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(86, 134, -1), ) // FUNCTION: SHH 0x109443b0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(135, 135, 0), int nBroken = 0; for (int i = 0; i < 9; i++) { if (c.BiBodyPartsBroken[i]) nBroken++; } if (nBroken > 2) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f), sq_idx_BloodBoss_Bi_OverheadSwing, 0, 60, false, 24); }) // FUNCTION: SHH 0x109443d0












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(136, -1, -1), ) // FUNCTION: SHH 0x10944510
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss) // FUNCTION: SHH 0x10944530
	c.Melee_OfferPerfectDefense("Dodge_L", 46, 64, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_SwingRArm)
// On two legs: a backhand with the left arm. If it hits, the boss taunts next in half of the cases.
short sq_idx_BloodBoss_Bi_BackhandLArm;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, "BloodBoss_Bi_BackhandLArm", sq_idx_BloodBoss_Bi_BackhandLArm) // FUNCTION: SHH 0x10944570

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_BackhandLArm) // FUNCTION: SHH 0x109445c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_BackhandLeft";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_BackhandLArm) // FUNCTION: SHH 0x10944600
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10944890
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109448b0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TFrameRangeCondition condition(0, 97, -1), ) // FUNCTION: SHH 0x109448e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TFrameRangeCondition condition(98, 98, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true);) // FUNCTION: SHH 0x10944900


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TFrameRangeCondition condition(99, 106, -1), ) // FUNCTION: SHH 0x10944940
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TFrameRangeCondition condition(107, 107, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false);) // FUNCTION: SHH 0x10944960


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TFrameRangeCondition condition(108, 139, -1), ) // FUNCTION: SHH 0x109449a0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TFrameRangeCondition condition(140, 140, 0), if (c.Target_IsSqCat(_sqcat_reaction, -1) && c.giRandom(0, 1)) { c.bForceTaunt = true; }) // FUNCTION: SHH 0x109449c0




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TFrameRangeCondition condition(141, -1, -1), ) // FUNCTION: SHH 0x10944a10
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss) // FUNCTION: SHH 0x10944a30
	c.Melee_OfferPerfectDefense("Dodge_L", 76, 93, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_BackhandLArm)
// On two legs: a backhand with the right arm. If it hits, the boss taunts next in half of the cases.
short sq_idx_BloodBoss_Bi_BackhandRArm;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, "BloodBoss_Bi_BackhandRArm", sq_idx_BloodBoss_Bi_BackhandRArm) // FUNCTION: SHH 0x10944a70

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_BackhandRArm) // FUNCTION: SHH 0x10944ac0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_BackhandRight";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_BackhandRArm) // FUNCTION: SHH 0x10944b00
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10944d90
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10944db0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TFrameRangeCondition condition(0, 97, -1), ) // FUNCTION: SHH 0x10944de0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TFrameRangeCondition condition(98, 98, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true);) // FUNCTION: SHH 0x10944e00


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TFrameRangeCondition condition(99, 106, -1), ) // FUNCTION: SHH 0x10944e40
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TFrameRangeCondition condition(107, 107, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false);) // FUNCTION: SHH 0x10944e60


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TFrameRangeCondition condition(108, 139, -1), ) // FUNCTION: SHH 0x10944ea0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TFrameRangeCondition condition(140, 140, 0), if (c.Target_IsSqCat(_sqcat_reaction, -1) && c.giRandom(0, 1)) { c.bForceTaunt = true; }) // FUNCTION: SHH 0x10944ec0




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TFrameRangeCondition condition(141, -1, -1), ) // FUNCTION: SHH 0x10944f10
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss) // FUNCTION: SHH 0x10944f30
	c.Melee_OfferPerfectDefense("Dodge_R", 76, 93, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_BackhandRArm)
// The left backhand as a follow-up to another swing: entered at frame 65, with a slowed start.
short sq_idx_BloodBoss_Bi_BackhandLArm_Trans;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, "BloodBoss_Bi_BackhandLArm_Trans", sq_idx_BloodBoss_Bi_BackhandLArm_Trans) // FUNCTION: SHH 0x10944f70

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_BackhandLArm_Trans) // FUNCTION: SHH 0x10944fc0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_BackhandLeft";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_BackhandLArm_Trans) // FUNCTION: SHH 0x10945000
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109453d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109453f0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x10945420
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(65, 65, 0), c.Anim_SetSpeed(0.3f, 0);) // FUNCTION: SHH 0x10945440

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(66, 74, -1), ) // FUNCTION: SHH 0x10945470
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(75, 75, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10945490

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(76, 97, -1), ) // FUNCTION: SHH 0x109454c0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(98, 98, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true);) // FUNCTION: SHH 0x109454e0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(99, 106, -1), ) // FUNCTION: SHH 0x10945520
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(107, 107, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false);) // FUNCTION: SHH 0x10945540


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(108, 139, -1), ) // FUNCTION: SHH 0x10945580
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(140, 140, 0), if (c.Target_IsSqCat(_sqcat_reaction, -1) && c.giRandom(0, 1)) { c.bForceTaunt = true; }) // FUNCTION: SHH 0x109455a0




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(141, -1, -1), ) // FUNCTION: SHH 0x109455f0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss) // FUNCTION: SHH 0x10945610
	c.Melee_OfferPerfectDefense("Dodge_L", 76, 93, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_BackhandLArm_Trans)
// The right backhand as a follow-up to another swing: entered at frame 65, with a slowed start.
short sq_idx_BloodBoss_Bi_BackhandRArm_Trans;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, "BloodBoss_Bi_BackhandRArm_Trans", sq_idx_BloodBoss_Bi_BackhandRArm_Trans) // FUNCTION: SHH 0x10945650

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_BackhandRArm_Trans) // FUNCTION: SHH 0x109456a0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_BackhandRight";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_BackhandRArm_Trans) // FUNCTION: SHH 0x109456e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10945ab0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10945ad0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x10945b00
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(65, 65, 0), c.Anim_SetSpeed(0.3f, 0);) // FUNCTION: SHH 0x10945b20

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(66, 74, -1), ) // FUNCTION: SHH 0x10945b50
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(75, 75, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10945b70

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(76, 97, -1), ) // FUNCTION: SHH 0x10945ba0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(98, 98, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true);) // FUNCTION: SHH 0x10945bc0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(99, 106, -1), ) // FUNCTION: SHH 0x10945c00
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(107, 107, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false);) // FUNCTION: SHH 0x10945c20


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(108, 139, -1), ) // FUNCTION: SHH 0x10945c60
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(140, 140, 0), if (c.Target_IsSqCat(_sqcat_reaction, -1) && c.giRandom(0, 1)) { c.bForceTaunt = true; }) // FUNCTION: SHH 0x10945c80




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(141, -1, -1), ) // FUNCTION: SHH 0x10945cd0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss) // FUNCTION: SHH 0x10945cf0
	c.Melee_OfferPerfectDefense("Dodge_R", 76, 93, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_BackhandRArm_Trans)
// On two legs: a lunge with a swing of the left arm. The AI may follow it up with a left backhand.
short sq_idx_BloodBoss_Bi_LungeSwingLArm;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, "BloodBoss_Bi_LungeSwingLArm", sq_idx_BloodBoss_Bi_LungeSwingLArm) // FUNCTION: SHH 0x10945d30

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_LungeSwingLArm) // FUNCTION: SHH 0x10945d80
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_LungeLeft";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_LungeSwingLArm) // FUNCTION: SHH 0x10945dc0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10946050
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10946070


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x109460a0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true);) // FUNCTION: SHH 0x109460c0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(46, 55, -1), ) // FUNCTION: SHH 0x10946100
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(56, 56, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false);) // FUNCTION: SHH 0x10946120


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(57, 81, -1), ) // FUNCTION: SHH 0x10946160
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(82, 82, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f), sq_idx_BloodBoss_Bi_BackhandLArm_Trans, 65, 20, false, 24);) // FUNCTION: SHH 0x10946180


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(82, -1, -1), ) // FUNCTION: SHH 0x10946270
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss) // FUNCTION: SHH 0x10946290
	int iTick = c.Anim_GetTick(0);
	if (iTick < 30)
	{
		float angle = 0.0f;
		c.AI_GetAngleToTarget(angle);
		if (MAbs(angle) < 90.0)
		{
			c.Rotate_FaceTarget(c.stalkTarget, 200.0f, 0, 0.0f);
		}
	}
	else
	{
		c.CancelHoming(0);
	}
	c.Melee_OfferPerfectDefense("Dodge_R_Amn", 18, 40, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_LungeSwingLArm)
// On two legs: a lunge with a swing of the right arm. May lead to a backhand or an overhead swing.
short sq_idx_BloodBoss_Bi_LungeSwingRArm;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, "BloodBoss_Bi_LungeSwingRArm", sq_idx_BloodBoss_Bi_LungeSwingRArm) // FUNCTION: SHH 0x10946370

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_LungeSwingRArm) // FUNCTION: SHH 0x109463c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_LungeRight";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_LungeSwingRArm) // FUNCTION: SHH 0x10946400
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10946730
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10946750


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x10946780
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true);) // FUNCTION: SHH 0x109467a0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(46, 55, -1), ) // FUNCTION: SHH 0x109467e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(56, 56, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false);) // FUNCTION: SHH 0x10946800


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(57, 81, -1), ) // FUNCTION: SHH 0x10946840
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(82, 82, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f), sq_idx_BloodBoss_Bi_BackhandRArm_Trans, 65, 20, false, 24);) // FUNCTION: SHH 0x10946860


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(82, 134, -1), ) // FUNCTION: SHH 0x10946950
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(135, 135, 0), int nBroken = 0; for (int i = 0; i < 9; i++) { if (c.BiBodyPartsBroken[i]) nBroken++; } if (nBroken > 2) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f), sq_idx_BloodBoss_Bi_OverheadSwing, 0, 60, false, 24); }) // FUNCTION: SHH 0x10946970












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(136, -1, -1), ) // FUNCTION: SHH 0x10946ab0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss) // FUNCTION: SHH 0x10946ad0
	int iTick = c.Anim_GetTick(0);
	if (iTick < 30)
	{
		float angle = 0.0f;
		c.AI_GetAngleToTarget(angle);
		if (MAbs(angle) < 90.0)
		{
			c.Rotate_FaceTarget(c.stalkTarget, 200.0f, 0, 0.0f);
		}
	}
	else
	{
		c.CancelHoming(0);
	}
	c.Melee_OfferPerfectDefense("Dodge_L_Amn", 18, 40, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_LungeSwingRArm)
// On two legs: pounds the ground with the right hand. Breaks blocks, and its reach grows after the impact.
short sq_idx_BloodBoss_Bi_OverheadSwing;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, "BloodBoss_Bi_OverheadSwing", sq_idx_BloodBoss_Bi_OverheadSwing) // FUNCTION: SHH 0x10946bb0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_OverheadSwing) // FUNCTION: SHH 0x10946c00
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_OverheadSwing";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_OverheadSwing) // FUNCTION: SHH 0x10946c40
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10946f40
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float angle = 0.0f; c.AI_GetAngleToTarget(angle); if (MAbs(angle) < 90.0) { c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 10.0f); }) // FUNCTION: SHH 0x10946f60







	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10947000


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TFrameRangeCondition condition(0, 82, -1), ) // FUNCTION: SHH 0x10947030
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TFrameRangeCondition condition(83, 83, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true);) // FUNCTION: SHH 0x10947050

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TFrameRangeCondition condition(84, 86, -1), ) // FUNCTION: SHH 0x10947080
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TFrameRangeCondition condition(87, 87, 0), c.FX_ScreenShake(0, 1.0f, 15.0f, 60.0f, 0.4f);) // FUNCTION: SHH 0x109470a0

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TFrameRangeCondition condition(88, 88, 0), c.rOverheadAtkStart = TGO::GetTotalElapsedGameTime(); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 6.0f, 6.0f); c.FX_CreateDecal("floorScorch", TAttachmentInfo(c.GetMyID(), TIDString("bind_rightHand"), 0.0f, 0.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f); c.FX_SpawnTransient(c.fxGroundPound, TIDStringLiteral("IDS_FX_BB_GROUNDPOUND")); c.FX_AttachBone(c.fxGroundPound, TIDStringLiteral("bind_rightHand"), false, 0); c.FX_SetOffset(c.fxGroundPound, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -90.0f, 1); c.FX_SendEvent(c.fxGroundPound, PEM_TRIGGER);) // FUNCTION: SHH 0x109470f0 // Attachment initialization emits different constructor and reset calls.









	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TFrameRangeCondition condition(89, 120, -1), ) // FUNCTION: SHH 0x109473e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TFrameRangeCondition condition(121, 121, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightHand);) // FUNCTION: SHH 0x10947400


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TFrameRangeCondition condition(122, -1, -1), ) // FUNCTION: SHH 0x10947440
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss) // FUNCTION: SHH 0x10947460
	int iTick = c.Anim_GetTick(0);
	if (iTick > 89 && iTick < 120)
	{
		float r = TGO::GetTotalElapsedGameTime() - c.rOverheadAtkStart;
		c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightHand);
		float rDesRad = c.Coll_GetCapsuleRadius(c.m_capsule_Dbind_rightHand); // NOTE: The original overwrites this value before using it.
		rDesRad = (float)(r / 0.5 * 18.0 + 6.0);
		c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, rDesRad, rDesRad);
	}
	c.Melee_OfferPerfectDefense("DodgeRoll_BLR", 55, 60, 15);


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_OverheadSwing)



// On all fours: a double swipe with the forearms, offered to the AI while the boss waits at one of its places
// in the arena. Afterwards TriggerAppropriateGoto() does not send it elsewhere for another 20 seconds.
short sq_idx_BloodBoss_Quad_PushBackAttack;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss, "BloodBoss_Quad_PushBackAttack", sq_idx_BloodBoss_Quad_PushBackAttack) // FUNCTION: SHH 0x10947540

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_PushBackAttack) // FUNCTION: SHH 0x10947590
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_FlipDoubleSwipe";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_PushBackAttack) // FUNCTION: SHH 0x109475d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109477b0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.rStartStalkTime = TGO::GetTotalElapsedGameTime(); c.TriggerAppropriateGoto(); c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109477d0



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10947810
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss, TFrameRangeCondition condition(36, 36, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true);) // FUNCTION: SHH 0x10947830


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss, TFrameRangeCondition condition(37, 44, -1), ) // FUNCTION: SHH 0x10947870
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false);) // FUNCTION: SHH 0x10947890


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss, TFrameRangeCondition condition(46, -1, -1), ) // FUNCTION: SHH 0x109478d0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss) // FUNCTION: SHH 0x109478f0
	c.Melee_OfferPerfectDefense("Dodge_B_Bld", 20, 34, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_PushBackAttack)
// On all fours: a double swipe, slow at first and then fast. The boss hops back after it if there is room.
short sq_idx_BloodBoss_Quad_SpinFierceAttack;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, "BloodBoss_Quad_SpinFierceAttack", sq_idx_BloodBoss_Quad_SpinFierceAttack) // FUNCTION: SHH 0x10947930

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_SpinFierceAttack) // FUNCTION: SHH 0x10947980
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_FlipDoubleSwipe";
	m_speed = 0.65f;

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_SpinFierceAttack) // FUNCTION: SHH 0x109479d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10947d00
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.AI_CanMoveInDirectionCharRel(TVector(0.0f, 0.0f, -1.0f), 200.0f)) { c.Trans(sq_idx_BloodBoss_Quad_HopB, 0, 0, 0.0f, false); } else { c.TriggerAppropriateGoto(); c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10947d20











	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x10947dc0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(15, 15, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10947de0

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(16, 29, -1), ) // FUNCTION: SHH 0x10947e10
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(30, 30, 0), c.Anim_SetSpeed(1.3f, 0);) // FUNCTION: SHH 0x10947e30

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(31, 35, -1), ) // FUNCTION: SHH 0x10947e60
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(36, 36, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true);) // FUNCTION: SHH 0x10947e80




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(37, 44, -1), ) // FUNCTION: SHH 0x10947ef0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false);) // FUNCTION: SHH 0x10947f10




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(46, -1, -1), ) // FUNCTION: SHH 0x10947f80
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss) // FUNCTION: SHH 0x10947fa0
	c.Melee_OfferPerfectDefense("Dodge_B_Bld", 15, 34, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_SpinFierceAttack)
// On all fours: runs at the target. May leap at it; breaks off once it is within 75 units.
short sq_idx_BloodBoss_Quad_DriveByRunUp;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_DriveByRunUp, char_script_BloodBoss, "BloodBoss_Quad_DriveByRunUp", sq_idx_BloodBoss_Quad_DriveByRunUp) // FUNCTION: SHH 0x10947fe0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_DriveByRunUp) // FUNCTION: SHH 0x10948030
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_Run";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_DriveByRunUp) // FUNCTION: SHH 0x10948080



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_DriveByRunUp, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10948100
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_DriveByRunUp, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10948120
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_DriveByRunUp, char_script_BloodBoss) // FUNCTION: SHH 0x10948140
	if (c.Target_DistanceWithin(75.0f, -1))
	{
		c.TriggerAppropriateGoto();
		c.BlendFromCommittedState(-1, -1);
	}
	else
	{
		TVector vFacing;
		c.AI_GetFacingToTarget(vFacing);
		c.Rotate_TowardsFacing(vFacing, 800.0f, false, false);
		c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_BloodBoss_Quad_HopFAttack_In, 0, 10, false, 24);
	}





SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_DriveByRunUp)
// On all fours: the jump of a leap at the player; no hit can interrupt it. Goes on to HopFAttack_Mid.
short sq_idx_BloodBoss_Quad_HopFAttack_In;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_HopFAttack_In, char_script_BloodBoss, "BloodBoss_Quad_HopFAttack_In", sq_idx_BloodBoss_Quad_HopFAttack_In) // FUNCTION: SHH 0x10948200

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_HopFAttack_In) // FUNCTION: SHH 0x10948250
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "BB_Quad_HopF_In";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_HopFAttack_In) // FUNCTION: SHH 0x10948290
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_In, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10948370
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_In, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 1.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10948390


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_In, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x109483d0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_In, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Trans(sq_idx_BloodBoss_Quad_HopFAttack_Mid, 0, 0, 0.0f, false);) // FUNCTION: SHH 0x109483f0












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_In, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10948430
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_HopFAttack_In, char_script_BloodBoss) // FUNCTION: SHH 0x10948450



















SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_HopFAttack_In)
short sq_idx_BloodBoss_Quad_HopFAttack_Mid;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_HopFAttack_Mid, char_script_BloodBoss, "BloodBoss_Quad_HopFAttack_Mid", sq_idx_BloodBoss_Quad_HopFAttack_Mid) // FUNCTION: SHH 0x10948480

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_HopFAttack_Mid) // FUNCTION: SHH 0x109484d0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);
	m_animName = "BB_Quad_HopF_Mid";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_HopFAttack_Mid) // FUNCTION: SHH 0x10948510
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Mid, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10948610
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Mid, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iQuadHopAttack = c.giRandom(0, 1); float dir; c.iQuadHopAttack ? dir = -90.0f : dir = 90.0f; c.SetStickToGround(false); c.Phys_ScaleMyGravity(0.0f); c.Swarm_StartFlyingToCharacter(c.GetPlayerID(), TVector(dir, 0.0f, 75.0f), 700.0f); c.Swarm_SetStartOffset(0.0f, 0.0f, 0.0f, 0.0f); c.Swarm_SetStartTangentOffset(0.0f, 125.0f, 0.0f, 0.0f); c.Swarm_SetEndTangentOffset(0.0f, 50.0f, 0.0f, 0.0f); c.Immunity(99, 1.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10948630













	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Mid, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x109487a0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Mid, char_script_BloodBoss, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x109487c0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Mid, char_script_BloodBoss, TFrameRangeCondition condition(13, -1, 100), ) // FUNCTION: SHH 0x109487e0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_HopFAttack_Mid, char_script_BloodBoss) // FUNCTION: SHH 0x10948800
	if (c.Swarm_HowMuchFlightIsComplete() > 0.97f || c.Swarm_MidairCollision())
	{
		c.Trans(sq_idx_BloodBoss_Quad_HopFAttack_Out, 0, 0, 0.0f, false);
	}





SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_HopFAttack_Mid)
short sq_idx_BloodBoss_Quad_HopFAttack_Out;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_HopFAttack_Out, char_script_BloodBoss, "BloodBoss_Quad_HopFAttack_Out", sq_idx_BloodBoss_Quad_HopFAttack_Out) // FUNCTION: SHH 0x10948870

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_HopFAttack_Out) // FUNCTION: SHH 0x109488c0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_HopF_Out";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_HopFAttack_Out) // FUNCTION: SHH 0x109488f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Out, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109489d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Out, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Swarm_StopFlying(); c.SetStickToGround(true); c.Phys_ScaleMyGravity(1.0f); c.Immunity(99, 1.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x109489f0





	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Out, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.rStartStalkTime = TGO::GetTotalElapsedGameTime();) // FUNCTION: SHH 0x10948a50




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Out, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_BloodBoss_Quad_SpinFierceAttack, 0, 10, false, 24); c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10948a80





	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Out, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10948ad0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_HopFAttack_Out, char_script_BloodBoss) // FUNCTION: SHH 0x10948af0
	TVector vFacing;
	c.AI_GetFacingToTarget(vFacing);
	c.Rotate_TowardsFacing(vFacing, 800.0f, false, false);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_HopFAttack_Out)
// On all fours: a swipe with the left arm. Afterwards the boss may move to another place in the arena.
short sq_idx_BloodBoss_Quad_SwipeLArm;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss, "BloodBoss_Quad_SwipeLArm", sq_idx_BloodBoss_Quad_SwipeLArm) // FUNCTION: SHH 0x10948b50

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_SwipeLArm) // FUNCTION: SHH 0x10948ba0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_SwipeL";
	m_speed = 0.7f;

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_SwipeLArm) // FUNCTION: SHH 0x10948bf0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10948dd0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10948df0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss, TFrameRangeCondition condition(0, 33, -1), ) // FUNCTION: SHH 0x10948e20
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss, TFrameRangeCondition condition(34, 34, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true);) // FUNCTION: SHH 0x10948e40


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss, TFrameRangeCondition condition(35, 41, -1), ) // FUNCTION: SHH 0x10948e80
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false);) // FUNCTION: SHH 0x10948ea0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss, TFrameRangeCondition condition(43, -1, -1), ) // FUNCTION: SHH 0x10948ee0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss) // FUNCTION: SHH 0x10948f00
	c.Melee_OfferPerfectDefense("Dodge_R_Bld", 18, 31, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_SwipeLArm)
// On all fours: a swipe with the right arm. Afterwards the boss may move to another place in the arena.
short sq_idx_BloodBoss_Quad_SwipeRArm;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss, "BloodBoss_Quad_SwipeRArm", sq_idx_BloodBoss_Quad_SwipeRArm) // FUNCTION: SHH 0x10948f40

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_SwipeRArm) // FUNCTION: SHH 0x10948f90
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_SwipeR";
	m_speed = 0.7f;

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_SwipeRArm) // FUNCTION: SHH 0x10948fe0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109491c0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109491e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss, TFrameRangeCondition condition(0, 33, -1), ) // FUNCTION: SHH 0x10949210
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss, TFrameRangeCondition condition(34, 34, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true);) // FUNCTION: SHH 0x10949230


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss, TFrameRangeCondition condition(35, 41, -1), ) // FUNCTION: SHH 0x10949270
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false);) // FUNCTION: SHH 0x10949290


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss, TFrameRangeCondition condition(43, -1, -1), ) // FUNCTION: SHH 0x109492d0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss) // FUNCTION: SHH 0x109492f0
	c.Melee_OfferPerfectDefense("Dodge_L_Bld", 18, 31, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_SwipeRArm)
// On all fours: a drive-by attack to the right. It cannot hurt anyone: no limb is switched on to hit.
short sq_idx_BloodBoss_Quad_DriveByR;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_DriveByR, char_script_BloodBoss, "BloodBoss_Quad_DriveByR", sq_idx_BloodBoss_Quad_DriveByR) // FUNCTION: SHH 0x10949330

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_DriveByR) // FUNCTION: SHH 0x10949380
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_DriveByRight";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_DriveByR) // FUNCTION: SHH 0x109493c0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_DriveByR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10949460
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_DriveByR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10949480
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_DriveByR, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109494b0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_DriveByR, char_script_BloodBoss) // FUNCTION: SHH 0x109494d0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_DriveByR)
// On all fours: a charge that turns with the target until tick 85 and hits with both forearms.
short sq_idx_BloodBoss_Quad_ChargeIn;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss, "BloodBoss_Quad_ChargeIn", sq_idx_BloodBoss_Quad_ChargeIn) // FUNCTION: SHH 0x10949500

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_ChargeIn) // FUNCTION: SHH 0x10949550
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "BB_Quad_Charge";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_ChargeIn) // FUNCTION: SHH 0x10949590
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10949770
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();
		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10949790


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss, TFrameRangeCondition condition(0, 103, -1), ) // FUNCTION: SHH 0x109497c0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss, TFrameRangeCondition condition(104, 104, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Anim_SetSpeed(0.8f, 0);) // FUNCTION: SHH 0x109497e0



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss, TFrameRangeCondition condition(105, 121, -1), ) // FUNCTION: SHH 0x10949840
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss, TFrameRangeCondition condition(122, 122, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10949860



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss, TFrameRangeCondition condition(123, -1, -1), ) // FUNCTION: SHH 0x109498b0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss) // FUNCTION: SHH 0x109498d0
	if (c.GetSequenceTick(0) < 85)
	{
		TVector vFacing;
		c.AI_GetFacingToTarget(vFacing);
		c.Rotate_TowardsFacing(vFacing, 2000.0f, false, false);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_ChargeIn)
// On all fours: the middle part of a charge, played once. Goes on to ChargeOut.
short sq_idx_BloodBoss_Quad_ChargeLoop;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_ChargeLoop, char_script_BloodBoss, "BloodBoss_Quad_ChargeLoop", sq_idx_BloodBoss_Quad_ChargeLoop) // FUNCTION: SHH 0x10949950

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_ChargeLoop) // FUNCTION: SHH 0x109499a0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "BB_Quad_Charge_Loop";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_ChargeLoop) // FUNCTION: SHH 0x109499d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeLoop, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10949a70
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeLoop, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_ChargeOut, 0, 10, false);) // FUNCTION: SHH 0x10949a90


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeLoop, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10949ac0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_ChargeLoop, char_script_BloodBoss) // FUNCTION: SHH 0x10949ae0


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_ChargeLoop)
// On all fours: the end of a charge. Afterwards the boss may move to another place in the arena.
short sq_idx_BloodBoss_Quad_ChargeOut;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_ChargeOut, char_script_BloodBoss, "BloodBoss_Quad_ChargeOut", sq_idx_BloodBoss_Quad_ChargeOut) // FUNCTION: SHH 0x10949b10

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_ChargeOut) // FUNCTION: SHH 0x10949b60
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "BB_Quad_Charge_Out";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_ChargeOut) // FUNCTION: SHH 0x10949b90
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeOut, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10949c30
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeOut, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10949c50
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeOut, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10949c80
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_ChargeOut, char_script_BloodBoss) // FUNCTION: SHH 0x10949ca0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_ChargeOut)





// On all fours: a wall charge that belongs to an interactive mesh. Both forearms can hit from frame 94 to 104.
// Afterwards the boss may move to another place in the arena.
short sq_idx_BloodBoss_Quad_IMS_WallCharge;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, "BloodBoss_Quad_IMS_WallCharge", sq_idx_BloodBoss_Quad_IMS_WallCharge) // FUNCTION: SHH 0x10949cd0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_IMS_WallCharge) // FUNCTION: SHH 0x10949d20
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_WallCharge";
	m_speed = 0.9f;

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_IMS_WallCharge) // FUNCTION: SHH 0x10949d60
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094a0d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1094a0f0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x1094a110


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1094a130
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x1094a160
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(40, 40, 0), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x1094a180

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(41, 79, -1), ) // FUNCTION: SHH 0x1094a1b0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(80, 80, 0), c.Anim_SetSpeed(0.9f, 0);) // FUNCTION: SHH 0x1094a1d0

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(81, 93, -1), ) // FUNCTION: SHH 0x1094a200
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(94, 94, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true);) // FUNCTION: SHH 0x1094a220


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(95, 103, -1), ) // FUNCTION: SHH 0x1094a260
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(104, 104, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false);) // FUNCTION: SHH 0x1094a280


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(105, -1, -1), ) // FUNCTION: SHH 0x1094a2c0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss) // FUNCTION: SHH 0x1094a2e0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_IMS_WallCharge)
short sq_idx_BloodBoss_Quad_IMS_WallCharge_In;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_IMS_WallCharge_In, char_script_BloodBoss, "BloodBoss_Quad_IMS_WallCharge_In", sq_idx_BloodBoss_Quad_IMS_WallCharge_In) // FUNCTION: SHH 0x1094a310

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_IMS_WallCharge_In) // FUNCTION: SHH 0x1094a360
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_WallCharge";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_IMS_WallCharge_In) // FUNCTION: SHH 0x1094a390
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_In, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094a470
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_In, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1094a490


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_In, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AHO_StopAlignment();) // FUNCTION: SHH 0x1094a4b0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_In, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Trans(sq_idx_BloodBoss_Quad_IMS_WallCharge_Loop, 0, 0, 0.0f, false);) // FUNCTION: SHH 0x1094a4d0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_In, char_script_BloodBoss, TFrameRangeCondition condition(0, 90, -1), ) // FUNCTION: SHH 0x1094a510
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_IMS_WallCharge_In, char_script_BloodBoss) // FUNCTION: SHH 0x1094a530

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_IMS_WallCharge_In)
short sq_idx_BloodBoss_Quad_IMS_WallCharge_Loop;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_IMS_WallCharge_Loop, char_script_BloodBoss, "BloodBoss_Quad_IMS_WallCharge_Loop", sq_idx_BloodBoss_Quad_IMS_WallCharge_Loop) // FUNCTION: SHH 0x1094a560

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_IMS_WallCharge_Loop) // FUNCTION: SHH 0x1094a5b0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_WallCharge_Loop";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_IMS_WallCharge_Loop) // FUNCTION: SHH 0x1094a5f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_Loop, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094a6b0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_Loop, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SetStickToGround(false); c.Phys_ScaleMyGravity(0.0f); c.Swarm_StartFlyingToCharacter(c.GetPlayerID(), TVector(0.0f, 10.0f, 0.0f), 550.0f); c.Swarm_SetStartOffset(0.0f, 40.0f, 0.0f, 0.0f); c.Swarm_SetStartTangentOffset(0.0f, 100.0f, 0.0f, 0.0f); c.Swarm_SetEndTangentOffset(0.0f, 40.0f, 0.0f, 0.0f); c.SwitchState(1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArm, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArm, 2.0f, 1.0f); c.CombatBound_SetEnabled(false);) // FUNCTION: SHH 0x1094a6d0


















	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_Loop, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Swarm_StopFlying(); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArm, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftArm); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightArm); c.CombatBound_SetEnabled(true);) // FUNCTION: SHH 0x1094a860












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_Loop, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, 250), ) // FUNCTION: SHH 0x1094a8e0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_IMS_WallCharge_Loop, char_script_BloodBoss) // FUNCTION: SHH 0x1094a900
	if (c.Swarm_HowMuchFlightIsComplete() > 0.95f)
	{
		c.Trans(sq_idx_BloodBoss_Quad_IMS_WallCharge_Out, 0, 0, 0.0f, false);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_IMS_WallCharge_Loop)
short sq_idx_BloodBoss_Quad_IMS_WallCharge_Out;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_IMS_WallCharge_Out, char_script_BloodBoss, "BloodBoss_Quad_IMS_WallCharge_Out", sq_idx_BloodBoss_Quad_IMS_WallCharge_Out) // FUNCTION: SHH 0x1094a960

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_IMS_WallCharge_Out) // FUNCTION: SHH 0x1094a9b0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_WallCharge_Out";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_IMS_WallCharge_Out) // FUNCTION: SHH 0x1094a9e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_Out, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094aaa0



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_Out, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x1094aac0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_Out, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1094aae0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_Out, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1094ab10
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_IMS_WallCharge_Out, char_script_BloodBoss) // FUNCTION: SHH 0x1094ab30

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_IMS_WallCharge_Out)
// Climbs up a wall to the ceiling, then taunts from there. No hit can interrupt the climb.
short sq_idx_BloodBoss_Quad_IMS_WallClimbUp;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_IMS_WallClimbUp, char_script_BloodBoss, "BloodBoss_Quad_IMS_WallClimbUp", sq_idx_BloodBoss_Quad_IMS_WallClimbUp) // FUNCTION: SHH 0x1094ab60

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_IMS_WallClimbUp) // FUNCTION: SHH 0x1094abb0
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_IMS_WallClimbUp";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_IMS_WallClimbUp) // FUNCTION: SHH 0x1094abe0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallClimbUp, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094acc0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallClimbUp, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.IMS_SetInterruptionMode(1);

		c.Immunity(99, 1.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1094ace0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallClimbUp, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.IMS_Interrupt();

		c.ClearImmunity(0);) // FUNCTION: SHH 0x1094ad20
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallClimbUp, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.SetQuadOnCeiling(true);
		c.Phys_RestoreCollisions();

		c.Blend(sq_idx_BloodBoss_Quad_CeilingTaunt, 0, 10, false);) // FUNCTION: SHH 0x1094ad50
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallClimbUp, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1094ad90
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_IMS_WallClimbUp, char_script_BloodBoss) // FUNCTION: SHH 0x1094adb0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_IMS_WallClimbUp)
