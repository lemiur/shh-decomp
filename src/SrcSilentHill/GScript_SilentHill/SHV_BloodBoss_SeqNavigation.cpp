// SHV_BloodBoss_SeqNavigation.cpp
#include "SHV_BloodBossCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "GO.h"









// Idle loop of the boss in its first form, on two legs. In the sequence names, Bi is the two-legged form and
// Quad the four-legged form it changes to later.
short sq_idx_BloodBoss_Bi_Idle;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_Idle, char_script_BloodBoss, "BloodBoss_Bi_Idle", sq_idx_BloodBoss_Bi_Idle) // FUNCTION: SHH 0x10950f70

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_Idle) // FUNCTION: SHH 0x10950fc0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "BB_Biped_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_Idle) // FUNCTION: SHH 0x10950ff0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Idle, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10951070
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Idle, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10951090
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_Idle, char_script_BloodBoss) // FUNCTION: SHH 0x109510b0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_Idle)
// Quarter turn to the left on two legs, 20 percent faster than normal. The state then picks the next sequence.
short sq_idx_BloodBoss_Bi_TurnL90;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_TurnL90, char_script_BloodBoss, "BloodBoss_Bi_TurnL90", sq_idx_BloodBoss_Bi_TurnL90) // FUNCTION: SHH 0x109510e0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_TurnL90) // FUNCTION: SHH 0x10951130
	m_defaultCategory.Set(_sqcat_notmoving);


	m_animName = "BB_Biped_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_TurnL90) // FUNCTION: SHH 0x10951160
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL90, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10951220
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL90, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed + (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10951240




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL90, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109512a0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL90, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109512d0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_TurnL90, char_script_BloodBoss) // FUNCTION: SHH 0x109512f0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_TurnL90)
// Quarter turn to the right on two legs, 20 percent faster than normal. The state picks what comes next.
short sq_idx_BloodBoss_Bi_TurnR90;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_TurnR90, char_script_BloodBoss, "BloodBoss_Bi_TurnR90", sq_idx_BloodBoss_Bi_TurnR90) // FUNCTION: SHH 0x10951320

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_TurnR90) // FUNCTION: SHH 0x10951370
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "BB_Biped_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_TurnR90) // FUNCTION: SHH 0x109513a0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR90, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10951460
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR90, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed + (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10951480




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR90, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109514e0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR90, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10951510
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_TurnR90, char_script_BloodBoss) // FUNCTION: SHH 0x10951530

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_TurnR90)
// Half turn to the left, for a player more than 155 degrees to the left. Half the time it makes a sound.
short sq_idx_BloodBoss_Bi_TurnL180;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_TurnL180, char_script_BloodBoss, "BloodBoss_Bi_TurnL180", sq_idx_BloodBoss_Bi_TurnL180) // FUNCTION: SHH 0x10951560

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_TurnL180) // FUNCTION: SHH 0x109515b0
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "BB_Biped_Turn180_L";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_TurnL180) // FUNCTION: SHH 0x109515e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL180, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10951740
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL180, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed + (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10951760




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL180, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109517c0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL180, char_script_BloodBoss, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x109517f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL180, char_script_BloodBoss, TFrameRangeCondition condition(49, 49, 0), int iRand = c.giRandom(0, 1); if (iRand != 0) { if (iRand != 0) { c.SoundPlay(c.sfxBipedTurn1, 1.0f); } else { c.SoundPlay(c.sfxBipedTurn2, 1.0f); } }) // FUNCTION: SHH 0x10951810












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL180, char_script_BloodBoss, TFrameRangeCondition condition(50, -1, -1), ) // FUNCTION: SHH 0x10951880
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_TurnL180, char_script_BloodBoss) // FUNCTION: SHH 0x109518a0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_TurnL180)
// Half turn to the right, for a player more than 155 degrees to the right. Half the time it makes a sound.
short sq_idx_BloodBoss_Bi_TurnR180;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_TurnR180, char_script_BloodBoss, "BloodBoss_Bi_TurnR180", sq_idx_BloodBoss_Bi_TurnR180) // FUNCTION: SHH 0x109518d0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_TurnR180) // FUNCTION: SHH 0x10951920
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "BB_Biped_Turn180_R";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_TurnR180) // FUNCTION: SHH 0x10951950
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR180, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10951ab0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR180, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed + (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10951ad0




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR180, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10951b30


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR180, char_script_BloodBoss, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x10951b60
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR180, char_script_BloodBoss, TFrameRangeCondition condition(49, 49, 0), int iRand = c.giRandom(0, 1); if (iRand != 0) { if (iRand != 0) { c.SoundPlay(c.sfxBipedTurn1, 1.0f); } else { c.SoundPlay(c.sfxBipedTurn2, 1.0f); } }) // FUNCTION: SHH 0x10951b80












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR180, char_script_BloodBoss, TFrameRangeCondition condition(50, -1, -1), ) // FUNCTION: SHH 0x10951bf0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_TurnR180, char_script_BloodBoss) // FUNCTION: SHH 0x10951c10

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_TurnR180)
// First steps out of the two-legged idle, starting on the left. Blends into the start of the walk loop.
short sq_idx_BloodBoss_Bi_IdleToWalk_L;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_IdleToWalk_L, char_script_BloodBoss, "BloodBoss_Bi_IdleToWalk_L", sq_idx_BloodBoss_Bi_IdleToWalk_L) // FUNCTION: SHH 0x10951c40

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_IdleToWalk_L) // FUNCTION: SHH 0x10951c90
	m_defaultCategory.Set(_sqcat_idletrans);
	m_defaultCategory.Set(_sqcat_walk);
	m_animName = "BB_Biped_Idle_TransToWalk_L";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_IdleToWalk_L) // FUNCTION: SHH 0x10951cc0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_L, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10951e20
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_L, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed + (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10951e40




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_L, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Walk, 0, 3, true);) // FUNCTION: SHH 0x10951ea0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_L, char_script_BloodBoss, TFrameRangeCondition condition(0, 77, -1), ) // FUNCTION: SHH 0x10951ed0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_L, char_script_BloodBoss, TFrameRangeCondition condition(78, 78, 0), int iRand = c.giRandom(0, 1); if (iRand != 0) { if (iRand != 0) { c.SoundPlay(c.sfxBipedIdleToWalk1, 1.0f); } else { c.SoundPlay(c.sfxBipedIdleToWalk2, 1.0f); } }) // FUNCTION: SHH 0x10951ef0












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_L, char_script_BloodBoss, TFrameRangeCondition condition(79, -1, -1), ) // FUNCTION: SHH 0x10951f60
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_IdleToWalk_L, char_script_BloodBoss) // FUNCTION: SHH 0x10951f80

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_IdleToWalk_L)
// First steps out of the two-legged idle, starting on the right. Joins the walk loop at frame 102.
short sq_idx_BloodBoss_Bi_IdleToWalk_R;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_IdleToWalk_R, char_script_BloodBoss, "BloodBoss_Bi_IdleToWalk_R", sq_idx_BloodBoss_Bi_IdleToWalk_R) // FUNCTION: SHH 0x10951fb0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_IdleToWalk_R) // FUNCTION: SHH 0x10952000
	m_defaultCategory.Set(_sqcat_idletrans);
	m_defaultCategory.Set(_sqcat_walk);
	m_animName = "BB_Biped_Idle_TransToWalk_R";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_IdleToWalk_R) // FUNCTION: SHH 0x10952030
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_R, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10952190
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_R, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed + (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x109521b0




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_R, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Walk, 102, 3, true);) // FUNCTION: SHH 0x10952210


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_R, char_script_BloodBoss, TFrameRangeCondition condition(0, 77, -1), ) // FUNCTION: SHH 0x10952240
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_R, char_script_BloodBoss, TFrameRangeCondition condition(78, 78, 0), int iRand = c.giRandom(0, 1); if (iRand != 0) { if (iRand != 0) { c.SoundPlay(c.sfxBipedIdleToWalk1, 1.0f); } else { c.SoundPlay(c.sfxBipedIdleToWalk2, 1.0f); } }) // FUNCTION: SHH 0x10952260












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_R, char_script_BloodBoss, TFrameRangeCondition condition(79, -1, -1), ) // FUNCTION: SHH 0x109522d0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_IdleToWalk_R, char_script_BloodBoss) // FUNCTION: SHH 0x109522f0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_IdleToWalk_R)
// Forward walk loop on two legs, 20 percent faster than the clip's normal speed.
short sq_idx_BloodBoss_Bi_WalkF;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_WalkF, char_script_BloodBoss, "BloodBoss_Bi_WalkF", sq_idx_BloodBoss_Bi_WalkF) // FUNCTION: SHH 0x10952320

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_WalkF) // FUNCTION: SHH 0x10952370
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "BB_Biped_Walk";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_WalkF) // FUNCTION: SHH 0x109523a0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_WalkF, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10952440
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_WalkF, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed + (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10952460




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_WalkF, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109524c0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_WalkF, char_script_BloodBoss) // FUNCTION: SHH 0x109524e0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_WalkF)



// Idle loop on the ground in the four-legged form.
short sq_idx_BloodBoss_Quad_Idle;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Idle, char_script_BloodBoss, "BloodBoss_Quad_Idle", sq_idx_BloodBoss_Quad_Idle) // FUNCTION: SHH 0x10952510

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Idle) // FUNCTION: SHH 0x10952560
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "BB_Quad_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Idle) // FUNCTION: SHH 0x109525a0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Idle, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10952620
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Idle, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10952640
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Idle, char_script_BloodBoss) // FUNCTION: SHH 0x10952660

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Idle)
// Four-legged half turn, steered towards the target after tick 25. Ends in one of three random taunts.
short sq_idx_BloodBoss_Quad_Turn180;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Turn180, char_script_BloodBoss, "BloodBoss_Quad_Turn180", sq_idx_BloodBoss_Quad_Turn180) // FUNCTION: SHH 0x10952690

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Turn180) // FUNCTION: SHH 0x109526e0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_notmoving);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_Turn180";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Turn180) // FUNCTION: SHH 0x10952720
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Turn180, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109527c0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Turn180, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), int i = c.giRandom(0, 2); switch (i) { case 0: c.Blend(sq_idx_BloodBoss_Quad_TauntOne, 0, 5, false); break; case 1: c.Blend(sq_idx_BloodBoss_Quad_TauntTwo, 0, 5, false); break; case 2: c.Blend(sq_idx_BloodBoss_Quad_TauntThree, 0, 5, false); break; }) // FUNCTION: SHH 0x109527e0

















	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Turn180, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10952870
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Turn180, char_script_BloodBoss) // FUNCTION: SHH 0x10952890
	if (c.GetSequenceTick(0) > 25)
	{
		TVector vFacing;
		c.AI_GetFacingToTarget(vFacing);
		c.Rotate_TowardsFacing(vFacing, 400.0f, false, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Turn180)
// Four-legged side step to the left. Alternates with StrafeL_Alt until something else interrupts it.
short sq_idx_BloodBoss_Quad_StrafeL;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StrafeL, char_script_BloodBoss, "BloodBoss_Quad_StrafeL", sq_idx_BloodBoss_Quad_StrafeL) // FUNCTION: SHH 0x10952910

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StrafeL) // FUNCTION: SHH 0x10952960
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "BB_Quad_StrafeL";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StrafeL) // FUNCTION: SHH 0x10952990
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeL, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10952a30
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeL, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_StrafeL_Alt, 0, 10, false);) // FUNCTION: SHH 0x10952a50


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeL, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10952a80
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StrafeL, char_script_BloodBoss) // FUNCTION: SHH 0x10952aa0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StrafeL)
// Four-legged side step to the right. Alternates with StrafeR_Alt until something else interrupts it.
short sq_idx_BloodBoss_Quad_StrafeR;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StrafeR, char_script_BloodBoss, "BloodBoss_Quad_StrafeR", sq_idx_BloodBoss_Quad_StrafeR) // FUNCTION: SHH 0x10952ad0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StrafeR) // FUNCTION: SHH 0x10952b20
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "BB_Quad_StrafeR";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StrafeR) // FUNCTION: SHH 0x10952b50
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10952bf0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_StrafeR_Alt, 0, 10, false);) // FUNCTION: SHH 0x10952c10


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeR, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10952c40
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StrafeR, char_script_BloodBoss) // FUNCTION: SHH 0x10952c60

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StrafeR)
// Second clip of the four-legged side step to the left. Leads back to StrafeL.
short sq_idx_BloodBoss_Quad_StrafeL_Alt;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StrafeL_Alt, char_script_BloodBoss, "BloodBoss_Quad_StrafeL_Alt", sq_idx_BloodBoss_Quad_StrafeL_Alt) // FUNCTION: SHH 0x10952c90

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StrafeL_Alt) // FUNCTION: SHH 0x10952ce0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "BB_Quad_StrafeL_Alt";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StrafeL_Alt) // FUNCTION: SHH 0x10952d10
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeL_Alt, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10952db0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeL_Alt, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_StrafeL, 0, 10, false);) // FUNCTION: SHH 0x10952dd0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeL_Alt, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10952e00
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StrafeL_Alt, char_script_BloodBoss) // FUNCTION: SHH 0x10952e20

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StrafeL_Alt)
// Second clip of the four-legged side step to the right. Leads back to StrafeR.
short sq_idx_BloodBoss_Quad_StrafeR_Alt;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StrafeR_Alt, char_script_BloodBoss, "BloodBoss_Quad_StrafeR_Alt", sq_idx_BloodBoss_Quad_StrafeR_Alt) // FUNCTION: SHH 0x10952e50

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StrafeR_Alt) // FUNCTION: SHH 0x10952ea0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "BB_Quad_StrafeR_Alt";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StrafeR_Alt) // FUNCTION: SHH 0x10952ed0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeR_Alt, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10952f70
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeR_Alt, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_StrafeR, 0, 10, false);) // FUNCTION: SHH 0x10952f90


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeR_Alt, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10952fc0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StrafeR_Alt, char_script_BloodBoss) // FUNCTION: SHH 0x10952fe0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StrafeR_Alt)
// Loop of four-legged hops to the left. It is in the attack category although it does not strike.
short sq_idx_BloodBoss_Quad_StrafeHopL;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StrafeHopL, char_script_BloodBoss, "BloodBoss_Quad_StrafeHopL", sq_idx_BloodBoss_Quad_StrafeHopL) // FUNCTION: SHH 0x10953010

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StrafeHopL) // FUNCTION: SHH 0x10953060
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "BB_Quad_StrafeL_Hop";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StrafeHopL) // FUNCTION: SHH 0x109530b0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeHopL, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10953130
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeHopL, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10953150
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StrafeHopL, char_script_BloodBoss) // FUNCTION: SHH 0x10953170

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StrafeHopL)
// Loop of four-legged hops to the right. It is in the attack category although it does not strike.
short sq_idx_BloodBoss_Quad_StrafeHopR;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StrafeHopR, char_script_BloodBoss, "BloodBoss_Quad_StrafeHopR", sq_idx_BloodBoss_Quad_StrafeHopR) // FUNCTION: SHH 0x109531a0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StrafeHopR) // FUNCTION: SHH 0x109531f0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "BB_Quad_StrafeR_Hop";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StrafeHopR) // FUNCTION: SHH 0x10953240
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeHopR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109532c0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeHopR, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109532e0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StrafeHopR, char_script_BloodBoss) // FUNCTION: SHH 0x10953300

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StrafeHopR)
// Single forward hop on four legs. Does not start another sequence at its end.
short sq_idx_BloodBoss_Quad_HopF;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_HopF, char_script_BloodBoss, "BloodBoss_Quad_HopF", sq_idx_BloodBoss_Quad_HopF) // FUNCTION: SHH 0x10953330

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_HopF) // FUNCTION: SHH 0x10953380
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);
	m_animName = "BB_Quad_HopF";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_HopF) // FUNCTION: SHH 0x109533b0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopF, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10953430
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopF, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10953450
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_HopF, char_script_BloodBoss) // FUNCTION: SHH 0x10953470

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_HopF)
// Hops back on four legs, then may head for a wall climb or a side position before picking a new state.
short sq_idx_BloodBoss_Quad_HopB;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_HopB, char_script_BloodBoss, "BloodBoss_Quad_HopB", sq_idx_BloodBoss_Quad_HopB) // FUNCTION: SHH 0x109534a0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_HopB) // FUNCTION: SHH 0x109534f0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_HopB";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_HopB) // FUNCTION: SHH 0x10953540
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopB, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109535e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopB, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10953600
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopB, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10953630
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_HopB, char_script_BloodBoss) // FUNCTION: SHH 0x10953650

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_HopB)
// Forward walk loop on four legs.
short sq_idx_BloodBoss_Quad_WalkF;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_WalkF, char_script_BloodBoss, "BloodBoss_Quad_WalkF", sq_idx_BloodBoss_Quad_WalkF) // FUNCTION: SHH 0x10953680

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_WalkF) // FUNCTION: SHH 0x109536d0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "BB_Quad_Walk";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_WalkF) // FUNCTION: SHH 0x10953710
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_WalkF, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10953790
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_WalkF, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109537b0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_WalkF, char_script_BloodBoss) // FUNCTION: SHH 0x109537d0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_WalkF)
// First steps from the four-legged idle into the run loop, played at 80 percent of normal speed.
short sq_idx_BloodBoss_Quad_IdleToRun;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_IdleToRun, char_script_BloodBoss, "BloodBoss_Quad_IdleToRun", sq_idx_BloodBoss_Quad_IdleToRun) // FUNCTION: SHH 0x10953800

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_IdleToRun) // FUNCTION: SHH 0x10953850
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_idletrans);
	m_animName = "BB_Quad_Idle_TransToRun";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_IdleToRun) // FUNCTION: SHH 0x10953890
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IdleToRun, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10953950
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IdleToRun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed - (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10953970




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IdleToRun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Walk, 0, 3, false);) // FUNCTION: SHH 0x109539d0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IdleToRun, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10953a00
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_IdleToRun, char_script_BloodBoss) // FUNCTION: SHH 0x10953a20

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_IdleToRun)
// Forward run loop on four legs, played at 80 percent of its normal speed.
short sq_idx_BloodBoss_Quad_RunF;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_RunF, char_script_BloodBoss, "BloodBoss_Quad_RunF", sq_idx_BloodBoss_Quad_RunF) // FUNCTION: SHH 0x10953a50

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_RunF) // FUNCTION: SHH 0x10953aa0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "BB_Quad_Run";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_RunF) // FUNCTION: SHH 0x10953ae0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_RunF, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10953b80
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_RunF, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed - (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10953ba0




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_RunF, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10953c00
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_RunF, char_script_BloodBoss) // FUNCTION: SHH 0x10953c20

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_RunF)



// Idle loop of the four-legged boss while it hangs from the ceiling.
short sq_idx_BloodBoss_Quad_Ceiling_Idle;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Ceiling_Idle, char_script_BloodBoss, "BloodBoss_Quad_Ceiling_Idle", sq_idx_BloodBoss_Quad_Ceiling_Idle) // FUNCTION: SHH 0x10953c50

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Ceiling_Idle) // FUNCTION: SHH 0x10953ca0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_animName = "BB_Quad_Ceiling_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Ceiling_Idle) // FUNCTION: SHH 0x10953ce0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_Idle, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10953d60
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_Idle, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10953d80
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Ceiling_Idle, char_script_BloodBoss) // FUNCTION: SHH 0x10953da0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Ceiling_Idle)
// First steps from the ceiling idle into the ceiling run. Drips blood from the mouth every 5 ticks.
short sq_idx_BloodBoss_Quad_Ceiling_IdleToRun;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Ceiling_IdleToRun, char_script_BloodBoss, "BloodBoss_Quad_Ceiling_IdleToRun", sq_idx_BloodBoss_Quad_Ceiling_IdleToRun) // FUNCTION: SHH 0x10953dd0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Ceiling_IdleToRun) // FUNCTION: SHH 0x10953e20
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_idletrans);
	m_animName = "BB_Quad_Ceiling_Idle_TransToRun";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Ceiling_IdleToRun) // FUNCTION: SHH 0x10953e60
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_IdleToRun, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10953f20
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_IdleToRun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed - (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10953f40




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_IdleToRun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Walk, 0, 0, false);) // FUNCTION: SHH 0x10953fa0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_IdleToRun, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10953fd0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Ceiling_IdleToRun, char_script_BloodBoss) // FUNCTION: SHH 0x10953ff0
	int t = c.Sequence_GetTick(0);
	if (t % 5 == 0)
	{
		GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("CeilBloodDrop"), TIDStringLiteral("bind_teeth"));
	}

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Ceiling_IdleToRun)
// Slow run loop along the ceiling. Drips blood from the mouth every 5 ticks.
short sq_idx_BloodBoss_Quad_Ceiling_RunF;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Ceiling_RunF, char_script_BloodBoss, "BloodBoss_Quad_Ceiling_RunF", sq_idx_BloodBoss_Quad_Ceiling_RunF) // FUNCTION: SHH 0x10954110

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Ceiling_RunF) // FUNCTION: SHH 0x10954160
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_animName = "BB_Quad_Ceiling_Run";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Ceiling_RunF) // FUNCTION: SHH 0x109541b0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_RunF, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10954250
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_RunF, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed - (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10954270










	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_RunF, char_script_BloodBoss, TFrameRangeCondition condition(4, -1, -1), ) // FUNCTION: SHH 0x109542d0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Ceiling_RunF, char_script_BloodBoss) // FUNCTION: SHH 0x109542f0
	int t = c.Sequence_GetTick(0);
	if (t % 5 == 0)
	{
		GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("CeilBloodDrop"), TIDStringLiteral("bind_teeth"));
	}

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Ceiling_RunF)


// Two-legged taunt: shakes the screen at frame 49 and spits blood at frame 57, then picks a new state. Although
// it only taunts, it is in the attack category.
short sq_idx_BloodBoss_Bi_Taunt;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss, "BloodBoss_Bi_Taunt", sq_idx_BloodBoss_Bi_Taunt) // FUNCTION: SHH 0x10954410

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_Taunt) // FUNCTION: SHH 0x10954460
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_Fidget";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_Taunt) // FUNCTION: SHH 0x109544a0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10954680
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109546a0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x109546d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss, TFrameRangeCondition condition(49, 49, 0), c.FX_ScreenShake(0, 2.0f, 4.0f, 30.0f, 0.2f);) // FUNCTION: SHH 0x109546f0

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss, TFrameRangeCondition condition(50, 56, -1), ) // FUNCTION: SHH 0x10954740
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss, TFrameRangeCondition condition(57, 57, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("BloodSpit"), TIDStringLiteral("bind_teeth"));) // FUNCTION: SHH 0x10954760

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss, TFrameRangeCondition condition(58, -1, -1), ) // FUNCTION: SHH 0x10954850
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss) // FUNCTION: SHH 0x10954870

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_Taunt)
// The same clip as Bi_Taunt, for when bForceTaunt is set, as after a backhand that hit. Clears the flag.
short sq_idx_BloodBoss_Bi_TauntAfterKnockDown;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, "BloodBoss_Bi_TauntAfterKnockDown", sq_idx_BloodBoss_Bi_TauntAfterKnockDown) // FUNCTION: SHH 0x109548a0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_TauntAfterKnockDown) // FUNCTION: SHH 0x109548f0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_Fidget";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_TauntAfterKnockDown) // FUNCTION: SHH 0x10954930
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10954b40
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bForceTaunt = false;) // FUNCTION: SHH 0x10954b60
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10954b80


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x10954bb0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, TFrameRangeCondition condition(49, 49, 0), c.FX_ScreenShake(0, 2.0f, 4.0f, 30.0f, 0.2f);) // FUNCTION: SHH 0x10954bd0

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, TFrameRangeCondition condition(50, 56, -1), ) // FUNCTION: SHH 0x10954c20
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, TFrameRangeCondition condition(57, 57, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("BloodSpit"), TIDStringLiteral("bind_teeth"));) // FUNCTION: SHH 0x10954c40

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, TFrameRangeCondition condition(58, -1, -1), ) // FUNCTION: SHH 0x10954d30
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss) // FUNCTION: SHH 0x10954d50

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_TauntAfterKnockDown)
// First four-legged taunt clip. The state then picks the next sequence.
short sq_idx_BloodBoss_Quad_TauntOne;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_TauntOne, char_script_BloodBoss, "BloodBoss_Quad_TauntOne", sq_idx_BloodBoss_Quad_TauntOne) // FUNCTION: SHH 0x10954d80

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_TauntOne) // FUNCTION: SHH 0x10954dd0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_Fidget";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_TauntOne) // FUNCTION: SHH 0x10954e10
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntOne, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10954eb0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntOne, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10954ed0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntOne, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10954f00
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_TauntOne, char_script_BloodBoss) // FUNCTION: SHH 0x10954f20

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_TauntOne)
// Second four-legged taunt clip. The state then picks the next sequence.
short sq_idx_BloodBoss_Quad_TauntTwo;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_TauntTwo, char_script_BloodBoss, "BloodBoss_Quad_TauntTwo", sq_idx_BloodBoss_Quad_TauntTwo) // FUNCTION: SHH 0x10954f50

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_TauntTwo) // FUNCTION: SHH 0x10954fa0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_FidgetC";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_TauntTwo) // FUNCTION: SHH 0x10954fe0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntTwo, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10955080
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntTwo, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109550a0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntTwo, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109550d0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_TauntTwo, char_script_BloodBoss) // FUNCTION: SHH 0x109550f0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_TauntTwo)
// Third four-legged taunt clip, also the one played for a forced taunt. The state then picks what is next.
short sq_idx_BloodBoss_Quad_TauntThree;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_TauntThree, char_script_BloodBoss, "BloodBoss_Quad_TauntThree", sq_idx_BloodBoss_Quad_TauntThree) // FUNCTION: SHH 0x10955120

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_TauntThree) // FUNCTION: SHH 0x10955170
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_FidgetD";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_TauntThree) // FUNCTION: SHH 0x109551b0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntThree, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10955250
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntThree, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10955270


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntThree, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109552a0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_TauntThree, char_script_BloodBoss) // FUNCTION: SHH 0x109552c0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_TauntThree)
// Taunt on arrival at the ceiling, with screen shake and spat blood. Blocks the combat camera on exit.
short sq_idx_BloodBoss_Quad_CeilingTaunt;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, "BloodBoss_Quad_CeilingTaunt", sq_idx_BloodBoss_Quad_CeilingTaunt) // FUNCTION: SHH 0x109552f0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_CeilingTaunt) // FUNCTION: SHH 0x10955340
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_Ceiling_FidgetD";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_CeilingTaunt) // FUNCTION: SHH 0x10955380
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10955590

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bDisallowCombatCam = true; c.EnableInvertedGravity(false);) // FUNCTION: SHH 0x109555b0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_Ceiling_Idle, 0, 10, false);) // FUNCTION: SHH 0x109555e0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x10955610
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, TFrameRangeCondition condition(38, 38, 0), c.FX_ScreenShake(0, 2.0f, 4.0f, 30.0f, 0.2f);) // FUNCTION: SHH 0x10955630

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, TFrameRangeCondition condition(39, 44, -1), ) // FUNCTION: SHH 0x10955680
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, TFrameRangeCondition condition(45, 45, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("BloodSpit"), TIDStringLiteral("bind_teeth"));) // FUNCTION: SHH 0x109556a0

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, TFrameRangeCondition condition(46, -1, -1), ) // FUNCTION: SHH 0x10955790
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss) // FUNCTION: SHH 0x109557b0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_CeilingTaunt)



// Looped layer over other sequences in which the heart beats. Starts at the end of a pry with the pipe.
short sq_idx_BloodBoss_HeartBeat_Layer;
SCRIPT_SEQUENCE(seq_BloodBoss_HeartBeat_Layer, char_script_BloodBoss, "BloodBoss_HeartBeat_Layer", sq_idx_BloodBoss_HeartBeat_Layer) // FUNCTION: SHH 0x109557e0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_HeartBeat_Layer) // FUNCTION: SHH 0x10955830
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "BB_HeartBeat";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_HeartBeat_Layer) // FUNCTION: SHH 0x10955860
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_HeartBeat_Layer, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109558e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_HeartBeat_Layer, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10955900
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_HeartBeat_Layer, char_script_BloodBoss) // FUNCTION: SHH 0x10955920

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_HeartBeat_Layer)
// Looped layer over other sequences that shows the heart at rest. It is on from the start of the level.
short sq_idx_BloodBoss_HeartBeatStop_Layer;
SCRIPT_SEQUENCE(seq_BloodBoss_HeartBeatStop_Layer, char_script_BloodBoss, "BloodBoss_HeartBeatStop_Layer", sq_idx_BloodBoss_HeartBeatStop_Layer) // FUNCTION: SHH 0x10955950

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_HeartBeatStop_Layer) // FUNCTION: SHH 0x109559a0
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "BB_HeartBeat_Stop";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_HeartBeatStop_Layer) // FUNCTION: SHH 0x109559d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_HeartBeatStop_Layer, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10955a50
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_HeartBeatStop_Layer, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10955a70
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_HeartBeatStop_Layer, char_script_BloodBoss) // FUNCTION: SHH 0x10955a90

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_HeartBeatStop_Layer)
