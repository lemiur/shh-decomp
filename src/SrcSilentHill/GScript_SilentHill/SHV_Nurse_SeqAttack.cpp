// SHV_Nurse_SeqAttack.cpp
#include "SHV_NurseCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"


short sq_idx_Nurse_SliceLeft;
SCRIPT_SEQUENCE(seq_Nurse_SliceLeft, char_script_Nurse, "Nurse_SliceLeft", sq_idx_Nurse_SliceLeft) // FUNCTION: SHH 0x10a21890

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceLeft) // FUNCTION: SHH 0x10a218e0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "nrs_slashl";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceLeft) // FUNCTION: SHH 0x10a21930
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a21be0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a21c00



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_SliceLeft_Trans, 0, 0, false);) // FUNCTION: SHH 0x10a21c30


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10a21c60
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TFrameRangeCondition condition(46, 46, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a21c80


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TFrameRangeCondition condition(47, 50, -1), ) // FUNCTION: SHH 0x10a21cb0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TFrameRangeCondition condition(51, 51, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a21cd0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TFrameRangeCondition condition(52, 59, -1), ) // FUNCTION: SHH 0x10a21d00
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TFrameRangeCondition condition(60, 60, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRight, 0, 10, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRight_Step, 0, 10, false, 24); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f); }) // FUNCTION: SHH 0x10a21d20








	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TFrameRangeCondition condition(61, -1, -1), ) // FUNCTION: SHH 0x10a21e30
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceLeft, char_script_Nurse) // FUNCTION: SHH 0x10a21e50
	c.Melee_OfferPerfectDefense("Dodge_L", 24, 36, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceLeft)



short sq_idx_Nurse_SliceLeft_Trans;
SCRIPT_SEQUENCE(seq_Nurse_SliceLeft_Trans, char_script_Nurse, "Nurse_SliceLeft_Trans", sq_idx_Nurse_SliceLeft_Trans) // FUNCTION: SHH 0x10a21e90

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceLeft_Trans) // FUNCTION: SHH 0x10a21ee0
	m_defaultCategory.Set(_sqcat_fullycommitted);



	m_animName = "nrs_slashl_idle_trans";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceLeft_Trans) // FUNCTION: SHH 0x10a21f20
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Trans, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a21fc0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Trans, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a21fe0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Trans, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a22010
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceLeft_Trans, char_script_Nurse) // FUNCTION: SHH 0x10a22030

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceLeft_Trans)


short sq_idx_Nurse_SliceLeft_Step;
SCRIPT_SEQUENCE(seq_Nurse_SliceLeft_Step, char_script_Nurse, "Nurse_SliceLeft_Step", sq_idx_Nurse_SliceLeft_Step) // FUNCTION: SHH 0x10a22060

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceLeft_Step) // FUNCTION: SHH 0x10a220b0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_SlashL_Step";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceLeft_Step) // FUNCTION: SHH 0x10a22100
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a224a0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a224c0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_SliceLeft_Trans, 0, 0, false);) // FUNCTION: SHH 0x10a224f0



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10a22520
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(13, 14, -1), c.Anim_SetSpeed(0.1f, 0);) // FUNCTION: SHH 0x10a22540

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(15, 15, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a22570

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(16, 20, -1), ) // FUNCTION: SHH 0x10a225a0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(21, 21, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a225c0

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(22, 25, -1), ) // FUNCTION: SHH 0x10a225f0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(26, 26, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a22610


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(27, 34, -1), ) // FUNCTION: SHH 0x10a22640
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(35, 35, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRight, 0, 10, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRight_Step, 0, 10, false, 24); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f); }) // FUNCTION: SHH 0x10a22660











	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(36, -1, -1), ) // FUNCTION: SHH 0x10a22770
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceLeft_Step, char_script_Nurse) // FUNCTION: SHH 0x10a22790
	c.Melee_OfferPerfectDefense("Dodge_L", 5, 16, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceLeft_Step)



short sq_idx_Nurse_SliceLeft_Rotate;
SCRIPT_SEQUENCE(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, "Nurse_SliceLeft_Rotate", sq_idx_Nurse_SliceLeft_Rotate) // FUNCTION: SHH 0x10a227d0

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceLeft_Rotate) // FUNCTION: SHH 0x10a22820
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "nrs_slashl";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceLeft_Rotate) // FUNCTION: SHH 0x10a22870
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a22b70
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a22b90


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_SliceLeft_Trans, 0, 0, false);) // FUNCTION: SHH 0x10a22bc0



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TFrameRangeCondition condition(0, 20, -1), c.Rotate_FaceTarget(c.stalkTarget, 1000.0f, 0, 0.0f);) // FUNCTION: SHH 0x10a22bf0

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TFrameRangeCondition condition(21, 45, -1), ) // FUNCTION: SHH 0x10a22c30
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TFrameRangeCondition condition(46, 46, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a22c50

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TFrameRangeCondition condition(47, 50, -1), ) // FUNCTION: SHH 0x10a22c80
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TFrameRangeCondition condition(51, 51, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a22ca0

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TFrameRangeCondition condition(52, 59, -1), ) // FUNCTION: SHH 0x10a22cd0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TFrameRangeCondition condition(60, 60, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRight, 0, 10, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_Lunge, 0, 10, false, 24); }) // FUNCTION: SHH 0x10a22cf0







	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TFrameRangeCondition condition(61, -1, -1), ) // FUNCTION: SHH 0x10a22e00
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceLeft_Rotate, char_script_Nurse) // FUNCTION: SHH 0x10a22e20

	c.Melee_OfferPerfectDefense("Dodge_L", 24, 36, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceLeft_Rotate)



short sq_idx_Nurse_SliceRight;
SCRIPT_SEQUENCE(seq_Nurse_SliceRight, char_script_Nurse, "Nurse_SliceRight", sq_idx_Nurse_SliceRight) // FUNCTION: SHH 0x10a22e60

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceRight) // FUNCTION: SHH 0x10a22eb0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "nrs_slashr";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceRight) // FUNCTION: SHH 0x10a22f00
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a231b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a231d0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a23200


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TFrameRangeCondition condition(0, 20, -1), ) // FUNCTION: SHH 0x10a23230
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TFrameRangeCondition condition(21, 21, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a23250


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TFrameRangeCondition condition(22, 25, -1), ) // FUNCTION: SHH 0x10a23280
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TFrameRangeCondition condition(26, 26, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a232a0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TFrameRangeCondition condition(27, 49, -1), ) // FUNCTION: SHH 0x10a232d0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TFrameRangeCondition condition(50, 50, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_Lunge, 0, 10, false, 24); }) // FUNCTION: SHH 0x10a232f0





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10a233e0
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceRight, char_script_Nurse) // FUNCTION: SHH 0x10a23400
	c.Melee_OfferPerfectDefense("Dodge_R", 7, 17, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceRight)



short sq_idx_Nurse_SliceRight_Step;
SCRIPT_SEQUENCE(seq_Nurse_SliceRight_Step, char_script_Nurse, "Nurse_SliceRight_Step", sq_idx_Nurse_SliceRight_Step) // FUNCTION: SHH 0x10a23440

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceRight_Step) // FUNCTION: SHH 0x10a23490
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_SlashR_Step";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceRight_Step) // FUNCTION: SHH 0x10a234e0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a23790
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a237b0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a237e0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x10a23810
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TFrameRangeCondition condition(30, 30, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a23830


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TFrameRangeCondition condition(31, 32, -1), ) // FUNCTION: SHH 0x10a23860
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TFrameRangeCondition condition(33, 33, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a23880


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TFrameRangeCondition condition(34, 59, -1), ) // FUNCTION: SHH 0x10a238b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TFrameRangeCondition condition(60, 60, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_Lunge, 0, 10, false, 24); }) // FUNCTION: SHH 0x10a238d0




	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TFrameRangeCondition condition(61, -1, -1), ) // FUNCTION: SHH 0x10a23950
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceRight_Step, char_script_Nurse) // FUNCTION: SHH 0x10a23970
	c.Melee_OfferPerfectDefense("Dodge_L", 24, 34, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceRight_Step)


short sq_idx_Nurse_Lunge;
SCRIPT_SEQUENCE(seq_Nurse_Lunge, char_script_Nurse, "Nurse_Lunge", sq_idx_Nurse_Lunge) // FUNCTION: SHH 0x10a239b0

SCRIPT_SEQUENCE_INIT(seq_Nurse_Lunge) // FUNCTION: SHH 0x10a23a00
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "nrs_lunge";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Lunge) // FUNCTION: SHH 0x10a23a50
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Lunge, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a23c60
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Lunge, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a23c80


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Lunge, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a23cb0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Lunge, char_script_Nurse, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x10a23ce0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Lunge, char_script_Nurse, TFrameRangeCondition condition(49, 49, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a23d00


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Lunge, char_script_Nurse, TFrameRangeCondition condition(50, 52, -1), ) // FUNCTION: SHH 0x10a23d30
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Lunge, char_script_Nurse, TFrameRangeCondition condition(53, 53, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a23d50


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Lunge, char_script_Nurse, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x10a23d80
SCRIPT_SEQUENCE_TICK(seq_Nurse_Lunge, char_script_Nurse) // FUNCTION: SHH 0x10a23da0
	c.Melee_OfferPerfectDefense("Dodge_L", 29, 39, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Lunge)



short sq_idx_Nurse_WalkF_Attack;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_Attack, char_script_Nurse, "Nurse_WalkF_Attack", sq_idx_Nurse_WalkF_Attack) // FUNCTION: SHH 0x10a23de0

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_Attack) // FUNCTION: SHH 0x10a23e30
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);


	m_animName = "nrs_berserkerwalk";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_Attack) // FUNCTION: SHH 0x10a23e70
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a24090
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iBerserkerWalkHit = 0; c.ScriptOnHit(TIDString("NurseHits"), 0);) // FUNCTION: SHH 0x10a240b0



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Target_DistanceWithin(40.0f, -1) || !c.TargetInFOV(180.0f, 0, false, c.stalkTarget)) { c.BlendFromCommittedState(-1, -1); } else { c.Blend(sq_idx_Nurse_WalkF_Attack2, 50, 0, false); }) // FUNCTION: SHH 0x10a24130





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10a241b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10a241e0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TFrameRangeCondition condition(16, 16, 0),
		c.SetLabel("WalkF_Attack1");
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a24200
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x10a24230
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TFrameRangeCondition condition(20, 20, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a24250









	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TFrameRangeCondition condition(21, 50, -1), ) // FUNCTION: SHH 0x10a24280
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_Attack, char_script_Nurse) // FUNCTION: SHH 0x10a242a0
	c.Melee_OfferPerfectDefense("Dodge_L", 5, 15, 5);
	if (!c.Target_IsSqCat(48, -1))
	{
		TVector vDir;
		if (!c.AI_GetMovementDirection(vDir)) { c.AI_GetFacingToObjectByID(c.stalkTarget, vDir); }
		c.Rotate_TowardsFacing(vDir, 800.0f, false, false);
	}




SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_Attack)


short sq_idx_Nurse_WalkF_Attack2;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_Attack2, char_script_Nurse, "Nurse_WalkF_Attack2", sq_idx_Nurse_WalkF_Attack2) // FUNCTION: SHH 0x10a24340

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_Attack2) // FUNCTION: SHH 0x10a24390
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);


	m_animName = "nrs_berserkerwalk";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_Attack2) // FUNCTION: SHH 0x10a243d0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a24740
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("NurseHits"), 0);) // FUNCTION: SHH 0x10a24760


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Target_DistanceWithin(40.0f, -1) || !c.TargetInFOV(180.0f, 0, false, c.stalkTarget)) { c.BlendFromCommittedState(-1, -1); } else { c.Blend(sq_idx_Nurse_WalkF_Attack3, 0, 0, false); }) // FUNCTION: SHH 0x10a247d0






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10a24850
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10a24880
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(16, 16, 0),
		c.SetLabel("WalkF_Attack1");
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a248a0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x10a248d0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(20, 20, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a248f0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(21, 69, -1), ) // FUNCTION: SHH 0x10a24920
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(70, 70, 0),
		c.SetLabel("WalkF_Attack2");
		c.Coll_ReEnableOffensive();
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a24940
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(71, 73, -1), ) // FUNCTION: SHH 0x10a24980
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(74, 74, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a249a0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(75, -1, -1), ) // FUNCTION: SHH 0x10a249d0
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_Attack2, char_script_Nurse) // FUNCTION: SHH 0x10a249f0
	c.Melee_OfferPerfectDefense("Dodge_R", 50, 65, 5);
	if (!c.Target_IsSqCat(48, -1))
	{
		TVector vDir;
		if (!c.AI_GetMovementDirection(vDir)) { c.AI_GetFacingToObjectByID(c.stalkTarget, vDir); }
		c.Rotate_TowardsFacing(vDir, 800.0f, false, false);
	}





SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_Attack2)


short sq_idx_Nurse_WalkF_Attack3;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_Attack3, char_script_Nurse, "Nurse_WalkF_Attack3", sq_idx_Nurse_WalkF_Attack3) // FUNCTION: SHH 0x10a24a90

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_Attack3) // FUNCTION: SHH 0x10a24ae0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);


	m_animName = "nrs_berserkerwalk";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_Attack3) // FUNCTION: SHH 0x10a24b20
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a24d40
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("NurseHits"), 0);) // FUNCTION: SHH 0x10a24d60


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Target_DistanceWithin(40.0f, -1) || !c.TargetInFOV(180.0f, 0, false, c.stalkTarget)) { c.BlendFromCommittedState(-1, -1); } else { if (c.iBerserkerWalkHit >= 3) { c.BlendFromCommittedState(-1, -1); } else { c.Blend(sq_idx_Nurse_WalkF_Attack4, 50, 0, false); } }) // FUNCTION: SHH 0x10a24dd0







	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10a24e70
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10a24ea0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TFrameRangeCondition condition(16, 16, 0),
		c.SetLabel("WalkF_Attack1");
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a24ec0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x10a24ef0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TFrameRangeCondition condition(20, 20, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a24f10









	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TFrameRangeCondition condition(21, 50, -1), ) // FUNCTION: SHH 0x10a24f40
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_Attack3, char_script_Nurse) // FUNCTION: SHH 0x10a24f60
	c.Melee_OfferPerfectDefense("Dodge_L", 5, 15, 5);
	if (!c.Target_IsSqCat(48, -1))
	{
		TVector vDir;
		if (!c.AI_GetMovementDirection(vDir)) { c.AI_GetFacingToObjectByID(c.stalkTarget, vDir); }
		c.Rotate_TowardsFacing(vDir, 800.0f, false, false);
	}





SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_Attack3)


short sq_idx_Nurse_WalkF_Attack4;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_Attack4, char_script_Nurse, "Nurse_WalkF_Attack4", sq_idx_Nurse_WalkF_Attack4) // FUNCTION: SHH 0x10a25000

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_Attack4) // FUNCTION: SHH 0x10a25050
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);


	m_animName = "nrs_berserkerwalk";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_Attack4) // FUNCTION: SHH 0x10a25090
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a25400
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("NurseHits"), 0);) // FUNCTION: SHH 0x10a25420


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Target_DistanceWithin(40.0f, -1) || !c.TargetInFOV(180.0f, 0, false, c.stalkTarget)) { c.BlendFromCommittedState(-1, -1); } else { if (c.iBerserkerWalkHit >= 3) { c.BlendFromCommittedState(-1, -1); } else { c.Blend(sq_idx_Nurse_WalkF_Attack5, 0, 0, false); } }) // FUNCTION: SHH 0x10a25490








	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10a25530
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10a25560
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(16, 16, 0),
		c.SetLabel("WalkF_Attack1");
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a25580
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x10a255b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(20, 20, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a255d0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(21, 69, -1), ) // FUNCTION: SHH 0x10a25600
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(70, 70, 0),
		c.SetLabel("WalkF_Attack2");
		c.Coll_ReEnableOffensive();
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a25620
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(71, 73, -1), ) // FUNCTION: SHH 0x10a25660
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(74, 74, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a25680
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(75, -1, -1), ) // FUNCTION: SHH 0x10a256b0
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_Attack4, char_script_Nurse) // FUNCTION: SHH 0x10a256d0
	c.Melee_OfferPerfectDefense("Dodge_R", 50, 65, 5);
	if (!c.Target_IsSqCat(48, -1))
	{
		TVector vDir;
		if (!c.AI_GetMovementDirection(vDir)) { c.AI_GetFacingToObjectByID(c.stalkTarget, vDir); }
		c.Rotate_TowardsFacing(vDir, 800.0f, false, false);
	}





SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_Attack4)


short sq_idx_Nurse_WalkF_Attack5;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_Attack5, char_script_Nurse, "Nurse_WalkF_Attack5", sq_idx_Nurse_WalkF_Attack5) // FUNCTION: SHH 0x10a25770

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_Attack5) // FUNCTION: SHH 0x10a257c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);


	m_animName = "nrs_berserkerwalk";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_Attack5) // FUNCTION: SHH 0x10a25800
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a25a20
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("NurseHits"), 0);) // FUNCTION: SHH 0x10a25a40


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Target_DistanceWithin(40.0f, -1) || !c.TargetInFOV(180.0f, 0, false, c.stalkTarget)) { c.BlendFromCommittedState(-1, -1); } else { if (c.iBerserkerWalkHit >= 3) { c.BlendFromCommittedState(-1, -1); } else { c.Blend(sq_idx_Nurse_WalkF_Attack6, 50, 0, false); } }) // FUNCTION: SHH 0x10a25ab0







	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10a25b50
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10a25b80
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TFrameRangeCondition condition(16, 16, 0),
		c.SetLabel("WalkF_Attack1");
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a25ba0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x10a25bd0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TFrameRangeCondition condition(20, 20, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a25bf0









	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TFrameRangeCondition condition(21, 50, -1), ) // FUNCTION: SHH 0x10a25c20
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_Attack5, char_script_Nurse) // FUNCTION: SHH 0x10a25c40
	c.Melee_OfferPerfectDefense("Dodge_L", 5, 15, 5);
	if (!c.Target_IsSqCat(48, -1))
	{
		TVector vDir;
		if (!c.AI_GetMovementDirection(vDir)) { c.AI_GetFacingToObjectByID(c.stalkTarget, vDir); }
		c.Rotate_TowardsFacing(vDir, 800.0f, false, false);
	}




SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_Attack5)


short sq_idx_Nurse_WalkF_Attack6;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_Attack6, char_script_Nurse, "Nurse_WalkF_Attack6", sq_idx_Nurse_WalkF_Attack6) // FUNCTION: SHH 0x10a25ce0

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_Attack6) // FUNCTION: SHH 0x10a25d30
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);


	m_animName = "nrs_berserkerwalk";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_Attack6) // FUNCTION: SHH 0x10a25d70
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a260c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a260e0






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10a26110
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10a26140
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(16, 16, 0),
		c.SetLabel("WalkF_Attack1");
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a26160
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x10a26190
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(20, 20, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a261b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(21, 69, -1), ) // FUNCTION: SHH 0x10a261e0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(70, 70, 0),
		c.SetLabel("WalkF_Attack2");
		c.Coll_ReEnableOffensive();
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a26200
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(71, 73, -1), ) // FUNCTION: SHH 0x10a26240
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(74, 74, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a26260
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(75, -1, -1), ) // FUNCTION: SHH 0x10a26290
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_Attack6, char_script_Nurse) // FUNCTION: SHH 0x10a262b0
	c.Melee_OfferPerfectDefense("Dodge_R", 50, 65, 5);
	if (!c.Target_IsSqCat(48, -1))
	{
		TVector vDir;
		if (!c.AI_GetMovementDirection(vDir)) { c.AI_GetFacingToObjectByID(c.stalkTarget, vDir); }
		c.Rotate_TowardsFacing(vDir, 800.0f, false, false);
	}





SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_Attack6)


short sq_idx_Nurse_Grapple_Attempt;
SCRIPT_SEQUENCE(seq_Nurse_Grapple_Attempt, char_script_Nurse, "Nurse_Grapple_Attempt", sq_idx_Nurse_Grapple_Attempt) // FUNCTION: SHH 0x10a26350

SCRIPT_SEQUENCE_INIT(seq_Nurse_Grapple_Attempt) // FUNCTION: SHH 0x10a263a0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_StabGrapple_Attempt";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Grapple_Attempt) // FUNCTION: SHH 0x10a263e0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_Attempt, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a265f0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_Attempt, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a26610


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_Attempt, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a26640


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_Attempt, char_script_Nurse, TFrameRangeCondition condition(0, 36, -1), ) // FUNCTION: SHH 0x10a26670
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_Attempt, char_script_Nurse, TFrameRangeCondition condition(37, 37, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a26690

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_Attempt, char_script_Nurse, TFrameRangeCondition condition(38, 40, -1), ) // FUNCTION: SHH 0x10a266c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_Attempt, char_script_Nurse, TFrameRangeCondition condition(41, 41, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a266e0

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_Attempt, char_script_Nurse, TFrameRangeCondition condition(42, -1, -1), ) // FUNCTION: SHH 0x10a26710
SCRIPT_SEQUENCE_TICK(seq_Nurse_Grapple_Attempt, char_script_Nurse) // FUNCTION: SHH 0x10a26730
	if (c.Anim_GetTick(0) >= 37) { c.Phys_Nudge(0.0f, 0.0f, 1.0f); } c.Melee_OfferPerfectDefense("Dodge_L", 20, 30, 5);



SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Grapple_Attempt)




short sq_idx_Nurse_SliceLeftM13;
SCRIPT_SEQUENCE(seq_Nurse_SliceLeftM13, char_script_Nurse, "Nurse_SliceLeftM13", sq_idx_Nurse_SliceLeftM13) // FUNCTION: SHH 0x10a267a0

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceLeftM13) // FUNCTION: SHH 0x10a267f0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "nrs_slashl";
	m_speed = 1.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceLeftM13) // FUNCTION: SHH 0x10a26840
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a26af0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a26b10



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_SliceLeft_Trans, 0, 0, false);) // FUNCTION: SHH 0x10a26b40


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10a26b70
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TFrameRangeCondition condition(46, 46, 0),
		c.Inventory_EnableOffensive(true, false);

		c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a26b90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TFrameRangeCondition condition(47, 50, -1), ) // FUNCTION: SHH 0x10a26bd0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TFrameRangeCondition condition(51, 51, 0),
		c.Inventory_EnableOffensive(false, false);

		c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10a26bf0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TFrameRangeCondition condition(52, 59, -1), ) // FUNCTION: SHH 0x10a26c30
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TFrameRangeCondition condition(60, 60, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRightM13, 0, 10, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRightM13_Step, 0, 10, false, 24); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_LungeM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_SliceLeft_StepM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_SliceLeftM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_WalkF_Attack", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_LungeM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_SliceLeft_StepM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_SliceLeftM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_WalkF_Attack", 0, 10, 1.0f, -1.0f); }) // FUNCTION: SHH 0x10a26c50

















	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TFrameRangeCondition condition(61, -1, -1), ) // FUNCTION: SHH 0x10a26ea0
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceLeftM13, char_script_Nurse) // FUNCTION: SHH 0x10a26ec0
	c.Melee_OfferPerfectDefense("Dodge_L", 24, 36, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceLeftM13)



short sq_idx_Nurse_SliceLeftM13_Step;
SCRIPT_SEQUENCE(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, "Nurse_SliceLeftM13_Step", sq_idx_Nurse_SliceLeftM13_Step) // FUNCTION: SHH 0x10a26f00

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceLeftM13_Step) // FUNCTION: SHH 0x10a26f50
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_SlashL_Step";
	m_speed = 1.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceLeftM13_Step) // FUNCTION: SHH 0x10a26fa0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a27340
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a27360


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_SliceLeft_Trans, 0, 0, false);) // FUNCTION: SHH 0x10a27390



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10a273c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(13, 14, -1), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10a273e0

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(15, 15, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a27410

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(16, 20, -1), ) // FUNCTION: SHH 0x10a27440
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(21, 21, 0),
		c.Inventory_EnableOffensive(true, false);
		c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a27460
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(22, 25, -1), ) // FUNCTION: SHH 0x10a274a0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(26, 26, 0),
		c.Inventory_EnableOffensive(false, false);
		c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10a274c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(27, 34, -1), ) // FUNCTION: SHH 0x10a27500
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(35, 35, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_Log(TString("35")); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRightM13, 0, 0, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRightM13_Step, 0, 0, false, 24); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_LungeM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_SliceLeft_StepM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_SliceLeftM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_LungeM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_SliceLeft_StepM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_SliceLeftM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_WalkF_Attack", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_WalkF_Attack", 0, 10, 1.0f, -1.0f); }) // FUNCTION: SHH 0x10a27520




















	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(36, -1, -1), ) // FUNCTION: SHH 0x10a277d0
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceLeftM13_Step, char_script_Nurse) // FUNCTION: SHH 0x10a277f0
	c.Melee_OfferPerfectDefense("Dodge_L", 5, 16, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceLeftM13_Step)


short sq_idx_Nurse_SliceRightM13;
SCRIPT_SEQUENCE(seq_Nurse_SliceRightM13, char_script_Nurse, "Nurse_SliceRightM13", sq_idx_Nurse_SliceRightM13) // FUNCTION: SHH 0x10a27830

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceRightM13) // FUNCTION: SHH 0x10a27880
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "nrs_slashr";
	m_speed = 1.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceRightM13) // FUNCTION: SHH 0x10a278d0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a27b80
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a27ba0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a27bd0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TFrameRangeCondition condition(0, 20, -1), ) // FUNCTION: SHH 0x10a27c00
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TFrameRangeCondition condition(21, 21, 0),
		c.Inventory_EnableOffensive(true, false);

		c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a27c20
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TFrameRangeCondition condition(22, 25, -1), ) // FUNCTION: SHH 0x10a27c60
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TFrameRangeCondition condition(26, 26, 0),
		c.Inventory_EnableOffensive(false, false);

		c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10a27c80
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TFrameRangeCondition condition(27, 49, -1), ) // FUNCTION: SHH 0x10a27cc0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TFrameRangeCondition condition(50, 50, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceLeftM13, 0, 0, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceLeftM13_Step, 0, 0, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_LungeM13, 0, 10, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_Grapple_Attempt, 0, 10, false, 24); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_WalkF_Attack", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_WalkF_Attack", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_LungeM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_LungeM13", 0, 10, 1.0f, -1.0f); }) // FUNCTION: SHH 0x10a27ce0










	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10a27eb0
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceRightM13, char_script_Nurse) // FUNCTION: SHH 0x10a27ed0
	c.Melee_OfferPerfectDefense("Dodge_R", 7, 17, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceRightM13)



short sq_idx_Nurse_SliceRightM13_Step;
SCRIPT_SEQUENCE(seq_Nurse_SliceRightM13_Step, char_script_Nurse, "Nurse_SliceRightM13_Step", sq_idx_Nurse_SliceRightM13_Step) // FUNCTION: SHH 0x10a27f10

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceRightM13_Step) // FUNCTION: SHH 0x10a27f60
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_SlashR_Step";
	m_speed = 1.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceRightM13_Step) // FUNCTION: SHH 0x10a27fb0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a28260
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a28280


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a282b0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x10a282e0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TFrameRangeCondition condition(30, 30, 0),
		c.Inventory_EnableOffensive(true, false);

		c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a28300
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TFrameRangeCondition condition(31, 32, -1), ) // FUNCTION: SHH 0x10a28340
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TFrameRangeCondition condition(33, 33, 0),
		c.Inventory_EnableOffensive(false, false);

		c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10a28360
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TFrameRangeCondition condition(34, 46, -1), ) // FUNCTION: SHH 0x10a283a0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TFrameRangeCondition condition(47, 47, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceLeftM13, 0, 0, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceLeftM13_Step, 0, 0, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_LungeM13, 0, 10, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_Grapple_Attempt, 0, 10, false, 24); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_WalkF_Attack", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_WalkF_Attack", 0, 10, 1.0f, -1.0f); }) // FUNCTION: SHH 0x10a283c0









	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TFrameRangeCondition condition(-1, -1, 0), ) // FUNCTION: SHH 0x10a28520
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceRightM13_Step, char_script_Nurse) // FUNCTION: SHH 0x10a28540
	c.Melee_OfferPerfectDefense("Dodge_L", 24, 34, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceRightM13_Step)


short sq_idx_Nurse_LungeM13;
SCRIPT_SEQUENCE(seq_Nurse_LungeM13, char_script_Nurse, "Nurse_LungeM13", sq_idx_Nurse_LungeM13) // FUNCTION: SHH 0x10a28580

SCRIPT_SEQUENCE_INIT(seq_Nurse_LungeM13) // FUNCTION: SHH 0x10a285d0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "nrs_lunge";
	m_speed = 1.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_LungeM13) // FUNCTION: SHH 0x10a28620
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_LungeM13, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a28830
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_LungeM13, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a28850


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_LungeM13, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a28880


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_LungeM13, char_script_Nurse, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x10a288b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_LungeM13, char_script_Nurse, TFrameRangeCondition condition(49, 49, 0),
		c.Inventory_EnableOffensive(true, false);

		c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a288d0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_LungeM13, char_script_Nurse, TFrameRangeCondition condition(50, 52, -1), ) // FUNCTION: SHH 0x10a28910
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_LungeM13, char_script_Nurse, TFrameRangeCondition condition(53, 53, 0),
		c.Inventory_EnableOffensive(false, false);

		c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10a28930
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_LungeM13, char_script_Nurse, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x10a28970
SCRIPT_SEQUENCE_TICK(seq_Nurse_LungeM13, char_script_Nurse) // FUNCTION: SHH 0x10a28990
	c.Melee_OfferPerfectDefense("Dodge_L", 29, 39, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_LungeM13)
