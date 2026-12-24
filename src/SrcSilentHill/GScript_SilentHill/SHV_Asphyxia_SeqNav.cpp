// SHV_Asphyxia_SeqNav.cpp
#include "SHV_AsphyxiaCharacter.h"
#include "AutoGenCharSeq.h"
#include "StdMathTrig.h"







// Idle loop. Halves the damage of attacks up to power level 5.
short sq_idx_Asph_Idle;
SCRIPT_SEQUENCE(seq_Asph_Idle, char_script_Asphyxia, "Asph_Idle", sq_idx_Asph_Idle) // FUNCTION: SHH 0x10a81ec0

SCRIPT_SEQUENCE_INIT(seq_Asph_Idle) // FUNCTION: SHH 0x10a81f10
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "Asph_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Asph_Idle) // FUNCTION: SHH 0x10a81f40
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a82000
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(5, 0.5f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a82020


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a82060


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a82080
SCRIPT_SEQUENCE_TICK(seq_Asph_Idle, char_script_Asphyxia) // FUNCTION: SHH 0x10a820a0

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Idle)
short sq_idx_Asph_Hand_Layer;
SCRIPT_SEQUENCE(seq_Asph_Hand_Layer, char_script_Asphyxia, "Asph_Hand_Layer", sq_idx_Asph_Hand_Layer) // FUNCTION: SHH 0x10a820d0
SCRIPT_SEQUENCE_INIT(seq_Asph_Hand_Layer) // FUNCTION: SHH 0x10a82120
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_boneGroup = 19;
	m_animName = "Asph_Fingers";
SCRIPT_SEQUENCE_EVENTS(seq_Asph_Hand_Layer) // FUNCTION: SHH 0x10a82160
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Hand_Layer, char_script_Asphyxia, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Asph_Hand_Layer, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a821e0 // FUNCTION: SHH 0x10a82200
SCRIPT_SEQUENCE_TICK(seq_Asph_Hand_Layer, char_script_Asphyxia) // FUNCTION: SHH 0x10a82220
SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Hand_Layer)


// Walk forward at three quarters of normal speed. Lets only a fifth of the damage through from attacks up to
// power level 5.
short sq_idx_Asph_WalkF;
SCRIPT_SEQUENCE(seq_Asph_WalkF, char_script_Asphyxia, "Asph_WalkF", sq_idx_Asph_WalkF) // FUNCTION: SHH 0x10a82250

SCRIPT_SEQUENCE_INIT(seq_Asph_WalkF) // FUNCTION: SHH 0x10a822a0
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "Asph_Walk_F";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_WalkF) // FUNCTION: SHH 0x10a822e0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a823a0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(5, 0.2f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a823c0

	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a82400


	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a82420
SCRIPT_SEQUENCE_TICK(seq_Asph_WalkF, char_script_Asphyxia) // FUNCTION: SHH 0x10a82440

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_WalkF)
short sq_idx_Asph_WalkF_Head;
SCRIPT_SEQUENCE(seq_Asph_WalkF_Head, char_script_Asphyxia, "Asph_WalkF_Head", sq_idx_Asph_WalkF_Head) // FUNCTION: SHH 0x10a82470
SCRIPT_SEQUENCE_INIT(seq_Asph_WalkF_Head) // FUNCTION: SHH 0x10a824c0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "Asph_Walk_F_Head";
	m_boneGroup = 1;
SCRIPT_SEQUENCE_EVENTS(seq_Asph_WalkF_Head) // FUNCTION: SHH 0x10a82500
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF_Head, char_script_Asphyxia, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF_Head, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a82580 // FUNCTION: SHH 0x10a825a0
SCRIPT_SEQUENCE_TICK(seq_Asph_WalkF_Head, char_script_Asphyxia) // FUNCTION: SHH 0x10a825c0
SCRIPT_SEQUENCE_INSTANCE(seq_Asph_WalkF_Head)


// Walk backward at three quarters of normal speed. Unlike the walk forward, it does not reduce damage.
short sq_idx_Asph_WalkB;
SCRIPT_SEQUENCE(seq_Asph_WalkB, char_script_Asphyxia, "Asph_WalkB", sq_idx_Asph_WalkB) // FUNCTION: SHH 0x10a825f0

SCRIPT_SEQUENCE_INIT(seq_Asph_WalkB) // FUNCTION: SHH 0x10a82640
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "Asph_Walk_B";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_WalkB) // FUNCTION: SHH 0x10a82680
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkB, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a82700
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkB, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a82720
SCRIPT_SEQUENCE_TICK(seq_Asph_WalkB, char_script_Asphyxia) // FUNCTION: SHH 0x10a82740

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_WalkB)
short sq_idx_Asph_WalkB_Head;
SCRIPT_SEQUENCE(seq_Asph_WalkB_Head, char_script_Asphyxia, "Asph_WalkB_Head", sq_idx_Asph_WalkB_Head) // FUNCTION: SHH 0x10a82770
SCRIPT_SEQUENCE_INIT(seq_Asph_WalkB_Head) // FUNCTION: SHH 0x10a827c0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_boneGroup = 1;
	m_animName = "Asph_Walk_B_Head";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_WalkB_Head) // FUNCTION: SHH 0x10a82810
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkB_Head, char_script_Asphyxia, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkB_Head, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a82890 // FUNCTION: SHH 0x10a828b0
SCRIPT_SEQUENCE_TICK(seq_Asph_WalkB_Head, char_script_Asphyxia) // FUNCTION: SHH 0x10a828d0
SCRIPT_SEQUENCE_INSTANCE(seq_Asph_WalkB_Head)


// Fast, fully committed walk toward the player, from which the AI can start an attack: the slash combo in the
// melee stage. In the scream stage it is the overhead smash if the scream has hit, or else the grab.
short sq_idx_Asph_WalkF_Forced;
SCRIPT_SEQUENCE(seq_Asph_WalkF_Forced, char_script_Asphyxia, "Asph_WalkF_Forced", sq_idx_Asph_WalkF_Forced) // FUNCTION: SHH 0x10a82900

SCRIPT_SEQUENCE_INIT(seq_Asph_WalkF_Forced) // FUNCTION: SHH 0x10a82950
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_Walk_F";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_WalkF_Forced) // FUNCTION: SHH 0x10a82990
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF_Forced, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a82a70
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF_Forced, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(5, 0.2f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a82a90

	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF_Forced, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a82ad0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF_Forced, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (c.TargetInFOV(180.0f, 4, false, c.stalkTarget)) c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a82af0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF_Forced, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a82b40
SCRIPT_SEQUENCE_TICK(seq_Asph_WalkF_Forced, char_script_Asphyxia) // FUNCTION: SHH 0x10a82b60
	c.Rotate_FacePlayer(350.0f, 0, 0.0f); if (c.bStageMelee) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_SlashL, 0, 10, false, 24); } else { if (c.bStageScream) { if (c.bScreamHit) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_OverheadSmash, 0, 10, false, 24); } else { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_Grab_Attempt, 0, 10, false, 24); } } }

















SCRIPT_SEQUENCE_INSTANCE(seq_Asph_WalkF_Forced)


// Fully committed walk backward, facing the player. Goes on to the approach taunt (Taunt3) when the clip ends
// or the target is more than 175 units away.
short sq_idx_Asph_WalkB_Forced;
SCRIPT_SEQUENCE(seq_Asph_WalkB_Forced, char_script_Asphyxia, "Asph_WalkB_Forced", sq_idx_Asph_WalkB_Forced) // FUNCTION: SHH 0x10a82c50

SCRIPT_SEQUENCE_INIT(seq_Asph_WalkB_Forced) // FUNCTION: SHH 0x10a82ca0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_Walk_B";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_WalkB_Forced) // FUNCTION: SHH 0x10a82ce0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkB_Forced, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a82d80
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkB_Forced, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Asph_Taunt3, 0, 10, false);) // FUNCTION: SHH 0x10a82da0



	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkB_Forced, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a82dd0
SCRIPT_SEQUENCE_TICK(seq_Asph_WalkB_Forced, char_script_Asphyxia) // FUNCTION: SHH 0x10a82df0
	c.Rotate_FacePlayer(350.0f, 0, 0.0f);
	if (c.Target_DistanceBeyond(175.0f, c.stalkTarget)) c.Blend(sq_idx_Asph_Taunt3, 0, 10, false);

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_WalkB_Forced)


// Turns left on the spot. The clip itself turns by 90 degrees; a small extra rotation in every frame corrects
// this to the angle the target was at when the turn started.
short sq_idx_Asph_TurnL;
SCRIPT_SEQUENCE(seq_Asph_TurnL, char_script_Asphyxia, "Asph_TurnL", sq_idx_Asph_TurnL) // FUNCTION: SHH 0x10a82e70

SCRIPT_SEQUENCE_INIT(seq_Asph_TurnL) // FUNCTION: SHH 0x10a82ec0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "Asph_Turn_L";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_TurnL) // FUNCTION: SHH 0x10a82f00
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TurnL, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a82fc0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TurnL, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), TVector vFacing; c.AI_GetFacingToTarget(vFacing); c.fTurnOffset = MAbs(c.AI_GetAngleToFacing(vFacing));) // FUNCTION: SHH 0x10a82fe0




	SCRIPT_SEQUENCE_EVENT(seq_Asph_TurnL, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a83070


	SCRIPT_SEQUENCE_EVENT(seq_Asph_TurnL, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), c.Rotate(((c.fTurnOffset - 90.0f) / 40.0f));) // FUNCTION: SHH 0x10a830a0

SCRIPT_SEQUENCE_TICK(seq_Asph_TurnL, char_script_Asphyxia) // FUNCTION: SHH 0x10a830f0

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_TurnL)



// Turns right on the spot, with the same correction toward the target as the left turn.
short sq_idx_Asph_TurnR;
SCRIPT_SEQUENCE(seq_Asph_TurnR, char_script_Asphyxia, "Asph_TurnR", sq_idx_Asph_TurnR) // FUNCTION: SHH 0x10a83120

SCRIPT_SEQUENCE_INIT(seq_Asph_TurnR) // FUNCTION: SHH 0x10a83170
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "Asph_Turn_R";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_TurnR) // FUNCTION: SHH 0x10a831b0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TurnR, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a83270
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TurnR, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), TVector vFacing; c.AI_GetFacingToTarget(vFacing); c.fTurnOffset = MAbs(c.AI_GetAngleToFacing(vFacing));) // FUNCTION: SHH 0x10a83290




	SCRIPT_SEQUENCE_EVENT(seq_Asph_TurnR, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a83320


	SCRIPT_SEQUENCE_EVENT(seq_Asph_TurnR, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), c.Rotate((-((c.fTurnOffset - 90.0f)) / 40.0f));) // FUNCTION: SHH 0x10a83350

SCRIPT_SEQUENCE_TICK(seq_Asph_TurnR, char_script_Asphyxia) // FUNCTION: SHH 0x10a833a0

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_TurnR)


// Coughing taunt, facing the target. The AI can go on to the scream if the target is within 200 units at frame
// 70; otherwise the fast walk toward the player follows.
short sq_idx_Asph_Taunt;
SCRIPT_SEQUENCE(seq_Asph_Taunt, char_script_Asphyxia, "Asph_Taunt", sq_idx_Asph_Taunt) // FUNCTION: SHH 0x10a833d0

SCRIPT_SEQUENCE_INIT(seq_Asph_Taunt) // FUNCTION: SHH 0x10a83420
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);

	m_animName = "Asph_Taunt";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_Taunt) // FUNCTION: SHH 0x10a83460
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a83730
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(5, 1.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a83750


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.FX_SendEvent(c.fxAsphAttackEvent, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10a83790



	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Asph_WalkF_Forced, 0, 10, false);) // FUNCTION: SHH 0x10a837d0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10a83800
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TFrameRangeCondition condition(20, 20, 0), c.FX_SpawnTransient(c.fxAsphAttackEvent, TIDStringLiteral("IDS_FX_ASPHYXIA_COUGH")); c.FX_AttachBone(c.fxAsphAttackEvent, TIDStringLiteral("jaw"), true, 0); c.FX_SendEvent(c.fxAsphAttackEvent, PEM_TRIGGER);) // FUNCTION: SHH 0x10a83820

	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TFrameRangeCondition condition(21, 54, -1), ) // FUNCTION: SHH 0x10a83900
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TFrameRangeCondition condition(55, 55, 0), c.FX_SendEvent(c.fxAsphAttackEvent, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10a83920

	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TFrameRangeCondition condition(56, 69, -1), ) // FUNCTION: SHH 0x10a83950
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TFrameRangeCondition condition(70, 70, 0), if (c.Target_DistanceWithin(200.0f, c.stalkTarget)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_Scream, 0, 10, false, 24); }) // FUNCTION: SHH 0x10a83970

	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TFrameRangeCondition condition(71, -1, -1), ) // FUNCTION: SHH 0x10a839e0
SCRIPT_SEQUENCE_TICK(seq_Asph_Taunt, char_script_Asphyxia) // FUNCTION: SHH 0x10a83a00
	c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Taunt)


// Second taunt, which follows a pause, a hit, a stun or a struggle that the player has won. At frame 65 the AI
// can go on to the tail whip.
short sq_idx_Asph_Taunt2;
SCRIPT_SEQUENCE(seq_Asph_Taunt2, char_script_Asphyxia, "Asph_Taunt2", sq_idx_Asph_Taunt2) // FUNCTION: SHH 0x10a83a50

SCRIPT_SEQUENCE_INIT(seq_Asph_Taunt2) // FUNCTION: SHH 0x10a83aa0
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_Taunt_V2";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_Taunt2) // FUNCTION: SHH 0x10a83ae0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt2, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a83c60
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt2, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(5, 1.0f, 0.0f, 0, false, 536870912);

		c.iAttackDelay = 0;) // FUNCTION: SHH 0x10a83c80
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt2, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a83cd0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt2, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a83cf0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt2, char_script_Asphyxia, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x10a83d20
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt2, char_script_Asphyxia, TFrameRangeCondition condition(65, 65, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_TailWhip, 0, 10, false, 24);) // FUNCTION: SHH 0x10a83d40

	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt2, char_script_Asphyxia, TFrameRangeCondition condition(66, -1, -1), ) // FUNCTION: SHH 0x10a83d80
SCRIPT_SEQUENCE_TICK(seq_Asph_Taunt2, char_script_Asphyxia) // FUNCTION: SHH 0x10a83da0
	if (c.TargetInFOV(120.0f, 0, false, c.stalkTarget)) c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Taunt2)

// Approach taunt, facing the target. If the target is within 100 units at frame 70, it can go on to the slash
// combo, or in the scream stage to the grab. Otherwise the fast walk toward the player follows.
short sq_idx_Asph_Taunt3;
SCRIPT_SEQUENCE(seq_Asph_Taunt3, char_script_Asphyxia, "Asph_Taunt3", sq_idx_Asph_Taunt3) // FUNCTION: SHH 0x10a83e20

SCRIPT_SEQUENCE_INIT(seq_Asph_Taunt3) // FUNCTION: SHH 0x10a83e70
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);

	m_animName = "Asph_Taunt_V3";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_Taunt3) // FUNCTION: SHH 0x10a83eb0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt3, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a84030
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt3, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(5, 1.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a84050


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt3, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a84090


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt3, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Asph_WalkF_Forced, 0, 10, false);) // FUNCTION: SHH 0x10a840b0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt3, char_script_Asphyxia, TFrameRangeCondition condition(0, 69, -1), ) // FUNCTION: SHH 0x10a840e0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt3, char_script_Asphyxia, TFrameRangeCondition condition(70, 70, 0), if (c.Target_DistanceWithin(100.0f, c.stalkTarget)) { if (c.bStageScream) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_Grab_Attempt, 0, 10, false, 24); } else { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_SlashL, 0, 10, false, 24); } }) // FUNCTION: SHH 0x10a84100











	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt3, char_script_Asphyxia, TFrameRangeCondition condition(71, -1, -1), ) // FUNCTION: SHH 0x10a841a0
SCRIPT_SEQUENCE_TICK(seq_Asph_Taunt3, char_script_Asphyxia) // FUNCTION: SHH 0x10a841c0
	c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Taunt3)


// Pause in the idle pose that lasts longer the more slashes of the last combo were dodged, and ends in a taunt.
// A target behind the Asphyxia or more than 175 units away ends it early.
short sq_idx_Asph_Idle_Forced;
SCRIPT_SEQUENCE(seq_Asph_Idle_Forced, char_script_Asphyxia, "Asph_Idle_Forced", sq_idx_Asph_Idle_Forced) // FUNCTION: SHH 0x10a84210

SCRIPT_SEQUENCE_INIT(seq_Asph_Idle_Forced) // FUNCTION: SHH 0x10a84260
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_Idle";
	m_speed = 2.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_Idle_Forced) // FUNCTION: SHH 0x10a842b0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a84680
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Asph_Taunt2, 0, 10, false);) // FUNCTION: SHH 0x10a846a0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10a846d0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(50, 50, 0), if (c.iSuccessfulDodges <= 1) { c.Blend(sq_idx_Asph_Taunt2, 0, 10, false); c.iSuccessfulDodges = 0; }) // FUNCTION: SHH 0x10a846f0





	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(51, 99, -1), ) // FUNCTION: SHH 0x10a84740
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(100, 100, 0), ) // FUNCTION: SHH 0x10a84760
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(101, 149, -1), ) // FUNCTION: SHH 0x10a84780
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(150, 150, 0), if (c.iSuccessfulDodges <= 2) { c.Blend(sq_idx_Asph_Taunt2, 0, 10, false); c.iSuccessfulDodges = 0; }) // FUNCTION: SHH 0x10a847a0





	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(151, 199, -1), ) // FUNCTION: SHH 0x10a847f0





	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(200, 200, 0), ) // FUNCTION: SHH 0x10a84810
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(201, 299, -1), ) // FUNCTION: SHH 0x10a84830
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(300, 300, 0), if (c.iSuccessfulDodges <= 3) { c.Blend(sq_idx_Asph_Taunt2, 0, 10, false); c.iSuccessfulDodges = 0; }) // FUNCTION: SHH 0x10a84850





	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(301, -1, -1), ) // FUNCTION: SHH 0x10a848a0
SCRIPT_SEQUENCE_TICK(seq_Asph_Idle_Forced, char_script_Asphyxia) // FUNCTION: SHH 0x10a848c0
	if (c.TargetInFOV(200.0f, 4, false, c.stalkTarget)) c.Blend(sq_idx_Asph_Taunt2, 0, 10, false);
	if (c.Target_DistanceBeyond(175.0f, c.stalkTarget)) c.Blend(sq_idx_Asph_Taunt3, 0, 10, false);



SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Idle_Forced)
