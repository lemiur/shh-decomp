// SHV_Smog_SeqAttack.cpp
#include "SHV_SmogCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"
#include "StdMathTrig.h"
#include "StdTime.h"
// Rib swing at close range. The ribs do damage in frames 38 to 53. Offers the target a dodge to the right.
short sq_idx_Smog_RibAttack;
SCRIPT_SEQUENCE(seq_Smog_RibAttack, char_script_Smog, "Smog_RibAttack", sq_idx_Smog_RibAttack) // FUNCTION: SHH 0x109dc8c0

SCRIPT_SEQUENCE_INIT(seq_Smog_RibAttack) // FUNCTION: SHH 0x109dc910
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_Atk_RibFlail";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_RibAttack) // FUNCTION: SHH 0x109dc940
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109dcb60
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AddBoundToWorld(c.m_headBoundHandle);) // FUNCTION: SHH 0x109dcb80


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.RemoveBoundFromWorld(c.m_headBoundHandle); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftMRib1); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightMRib1);) // FUNCTION: SHH 0x109dcbb0



	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109dcc30


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x109dcc60
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TFrameRangeCondition condition(38, 38, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftMRib1, 1.0f, 3.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightMRib1, 1.0f, 3.0f);) // FUNCTION: SHH 0x109dcc80


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TFrameRangeCondition condition(39, 52, -1), ) // FUNCTION: SHH 0x109dcd10
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TFrameRangeCondition condition(53, 53, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftMRib1); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightMRib1);) // FUNCTION: SHH 0x109dcd30

	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x109dcda0
SCRIPT_SEQUENCE_TICK(seq_Smog_RibAttack, char_script_Smog) // FUNCTION: SHH 0x109dcdc0
	c.Melee_OfferPerfectDefense("Dodge_R", 45, -1, 15);
	if (c.Sequence_GetTick(0) <= 45 && c.stalkTarget != 0)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 400.0f, 0, 0.0f);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Smog_RibAttack)

// Variant of the rib swing with a shorter damage window (frames 43 to 48), after which the animation nearly
// stops for a few frames. The target is offered a dodge to either side.
short sq_idx_Smog_RibAttack_Desperation;
SCRIPT_SEQUENCE(seq_Smog_RibAttack_Desperation, char_script_Smog, "Smog_RibAttack_Desperation", sq_idx_Smog_RibAttack_Desperation) // FUNCTION: SHH 0x109dce40

SCRIPT_SEQUENCE_INIT(seq_Smog_RibAttack_Desperation) // FUNCTION: SHH 0x109dce90
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_Atk_RibFlail";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_RibAttack_Desperation) // FUNCTION: SHH 0x109dcec0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109dd170
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftMRib1); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightMRib1);) // FUNCTION: SHH 0x109dd190


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109dd200


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(0, 42, -1), ) // FUNCTION: SHH 0x109dd230
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(43, 43, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftMRib1, 1.0f, 3.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightMRib1, 1.0f, 3.0f);) // FUNCTION: SHH 0x109dd250



	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(44, 47, -1), ) // FUNCTION: SHH 0x109dd2e0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(48, 48, 0), c.Anim_SetSpeed(0.2f, 0); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftMRib1); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightMRib1);) // FUNCTION: SHH 0x109dd300



	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(49, 51, -1), ) // FUNCTION: SHH 0x109dd380
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(52, 52, 0), c.Anim_SetSpeed(0.85f, 0);) // FUNCTION: SHH 0x109dd3a0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(53, -1, -1), ) // FUNCTION: SHH 0x109dd3d0
SCRIPT_SEQUENCE_TICK(seq_Smog_RibAttack_Desperation, char_script_Smog) // FUNCTION: SHH 0x109dd3f0
	c.Melee_OfferPerfectDefense("Dodge_LR", 45, -1, 15);
	if (c.Sequence_GetTick(0) <= 45 && c.stalkTarget != 0)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 400.0f, 0, 0.0f);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Smog_RibAttack_Desperation)













// Wind-up of the bellow attack: the Smog breathes in, at double animation speed, and then goes on to
// Smog_BellowAttack. Its lungs are vulnerable from frame 135 to 244. It turns toward the target only in frames
// 240 to 242.
short sq_idx_Smog_BellowAttack_In;
SCRIPT_SEQUENCE(seq_Smog_BellowAttack_In, char_script_Smog, "Smog_BellowAttack_In", sq_idx_Smog_BellowAttack_In) // FUNCTION: SHH 0x109dd470

SCRIPT_SEQUENCE_INIT(seq_Smog_BellowAttack_In) // FUNCTION: SHH 0x109dd4c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_Atk_Below_Into";
	m_speed = 2.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_BellowAttack_In) // FUNCTION: SHH 0x109dd500
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109dd780
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AddBoundToWorld(c.m_headBoundHandle); if (!c.bTest_DisableSmogEffects) { c.FX_SpawnTransient(c.fxSmog_Suck, TIDStringLiteral("IDS_FX_SMOG_SUCK")); c.FX_AttachBone(c.fxSmog_Suck, TIDStringLiteral("bind_jaw"), false, 0); c.FX_SendEvent(c.fxSmog_Suck, PEM_TRIGGER); }) // FUNCTION: SHH 0x109dd7a0



	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.RemoveBoundFromWorld(c.m_headBoundHandle); if (!c.bTest_DisableSmogEffects) { c.FX_SendEvent(c.fxSmog_Suck, PEM_UNTRIGGER); } c.ResetIntendedFacingDir(); c.HackFunctionToStopCharEventSound("Smog_inhale");) // FUNCTION: SHH 0x109dd8a0





	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Smog_BellowAttack, 0, 10, false);) // FUNCTION: SHH 0x109dd900


	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(0, 134, -1), ) // FUNCTION: SHH 0x109dd930
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(135, 135, 0), c.CurSequence_SetCategory(66, true, -1);) // FUNCTION: SHH 0x109dd950

	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(136, 239, -1), ) // FUNCTION: SHH 0x109dd980
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(240, 242, -1), if (c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 75.0f, 0, 0.0f); }) // FUNCTION: SHH 0x109dd9a0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(243, 243, 0), c.CancelHoming(0);) // FUNCTION: SHH 0x109dd9f0

	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(244, 245, -1), c.CurSequence_SetCategory(66, false, -1);) // FUNCTION: SHH 0x109dda10

SCRIPT_SEQUENCE_TICK(seq_Smog_BellowAttack_In, char_script_Smog) // FUNCTION: SHH 0x109dda40

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_BellowAttack_In)

// Main part of the bellow attack: breathes smoke and fires a projectile every third tick at a target in front.
// Ends with the animation, after 200 ticks, or when the target is stunned or leaves the 160-degree arc.
short sq_idx_Smog_BellowAttack;
SCRIPT_SEQUENCE(seq_Smog_BellowAttack, char_script_Smog, "Smog_BellowAttack", sq_idx_Smog_BellowAttack) // FUNCTION: SHH 0x109dda70

SCRIPT_SEQUENCE_INIT(seq_Smog_BellowAttack) // FUNCTION: SHH 0x109ddac0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_Atk_Below_Loop";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_BellowAttack) // FUNCTION: SHH 0x109ddaf0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ddbd0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; if (!c.bTest_DisableSmogEffects) { c.FX_SpawnTransient(c.fxSmog_Bellow, TIDStringLiteral("IDS_FX_SMOG_BELLOW")); c.FX_SetOffset(c.fxSmog_Bellow, 0.0f, 0.0f, 0.0f, 0.0f, 35.0f, 0.0f, 1); c.FX_AttachBone(c.fxSmog_Bellow, TIDStringLiteral("bind_jaw"), true, 0); c.FX_SendEvent(c.fxSmog_Bellow, PEM_TRIGGER); } if (c.IsLayeredSequencePlaying(7, true, -1)) { c.StopLayeredSequence(7, 10); } c.BlendLayer(sq_idx_Smog_BellowAttack_AimBlends, 7, 2, 10, 10, false);) // FUNCTION: SHH 0x109ddbf0








	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), if (!c.bTest_DisableSmogEffects) { c.FX_SendEvent(c.fxSmog_Bellow, PEM_UNTRIGGER); } c.HackFunctionToStopCharEventSound("Smog_Vocal18"); c.HackFunctionToStopCharEventSound("Smog_exhale"); if (c.IsLayeredSequencePlaying(7, true, -1)) { c.StopLayeredSequence(7, 2); }) // FUNCTION: SHH 0x109ddd70









	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Smog_BellowAttack_Out, 0, 0, false);) // FUNCTION: SHH 0x109dddf0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109dde20
SCRIPT_SEQUENCE_TICK(seq_Smog_BellowAttack, char_script_Smog) // FUNCTION: SHH 0x109dde40
	const bool bTargetInAttackArea = c.TargetInFOV(160.0f, 0, false, c.stalkTarget);
	const bool bTargetIsStunned = c.Target_IsSqCat(_sqcat_stunned, -1);

	c.tTicksSpentInSeq++;
	if (c.tTicksSpentInSeq > 200 || !bTargetInAttackArea || bTargetIsStunned)
	{
		c.Blend(sq_idx_Smog_BellowAttack_Out, 0, 10, false);
	}

	if ((c.Anim_GetTick(0) % 3) == 0 && bTargetInAttackArea)
	{
		c.Projectile(4, TProjectileInfo(TIDString("bind_jaw"), 0.0f, 0.0f, 0.0f), TProjectileInfo(0.0f, 35.0f, 0.0f, 1), 0);
	}

	TVector vToTarget;
	c.AI_GetFacingToObjectByID(c.Get_PlayerID(), vToTarget);
	float fDegsToFacing = c.AI_GetAngleToFacing(vToTarget);
	if (fDegsToFacing > 0.0f)
		c.Melee_OfferPerfectDefense("DodgeRoll_L", 391, 391, 391);
	else
		c.Melee_OfferPerfectDefense("DodgeRoll_R", 391, 391, 391);



SCRIPT_SEQUENCE_INSTANCE(seq_Smog_BellowAttack)

// End of the bellow attack. The smoke breath starts again for the first five frames, then stops, and the Smog
// returns to its normal state.
short sq_idx_Smog_BellowAttack_Out;
SCRIPT_SEQUENCE(seq_Smog_BellowAttack_Out, char_script_Smog, "Smog_BellowAttack_Out", sq_idx_Smog_BellowAttack_Out) // FUNCTION: SHH 0x109de120

SCRIPT_SEQUENCE_INIT(seq_Smog_BellowAttack_Out) // FUNCTION: SHH 0x109de170
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_Atk_Below_Out";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_BellowAttack_Out) // FUNCTION: SHH 0x109de1a0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109de320
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.bTest_DisableSmogEffects) { c.FX_SpawnTransient(c.fxSmog_Bellow, TIDStringLiteral("IDS_FX_SMOG_BELLOW")); c.FX_SetOffset(c.fxSmog_Bellow, 0.0f, 0.0f, 0.0f, 0.0f, 35.0f, 0.0f, 1); c.FX_AttachBone(c.fxSmog_Bellow, TIDStringLiteral("bind_jaw"), true, 0); c.FX_SendEvent(c.fxSmog_Bellow, PEM_TRIGGER); }) // FUNCTION: SHH 0x109de340


	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.HackFunctionToStopCharEventSound("Smog_Vocal18"); c.HackFunctionToStopCharEventSound("Smog_exhale"); if (!c.bTest_DisableSmogEffects) { c.FX_SendEvent(c.fxSmog_Bellow, PEM_UNTRIGGER); }) // FUNCTION: SHH 0x109de470




	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 30);) // FUNCTION: SHH 0x109de4d0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x109de500
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TFrameRangeCondition condition(5, 5, 0), if (!c.bTest_DisableSmogEffects) { c.FX_SendEvent(c.fxSmog_Bellow, PEM_UNTRIGGER); } c.HackFunctionToStopCharEventSound("Smog_Vocal18"); c.HackFunctionToStopCharEventSound("Smog_exhale");) // FUNCTION: SHH 0x109de520



	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TFrameRangeCondition condition(6, -1, -1), ) // FUNCTION: SHH 0x109de580
SCRIPT_SEQUENCE_TICK(seq_Smog_BellowAttack_Out, char_script_Smog) // FUNCTION: SHH 0x109de5a0

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_BellowAttack_Out)

// Pose layer that turns the bellow toward the target, up to 90 degrees to each side. The aim starts straight
// ahead and follows the target gradually.
short sq_idx_Smog_BellowAttack_AimBlends;
SCRIPT_SEQUENCE(seq_Smog_BellowAttack_AimBlends, char_script_Smog, "Smog_BellowAttack_AimBlends", sq_idx_Smog_BellowAttack_AimBlends) // FUNCTION: SHH 0x109de5d0

SCRIPT_SEQUENCE_INIT(seq_Smog_BellowAttack_AimBlends) // FUNCTION: SHH 0x109de620
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "Smog_Atk_Below_Blends";
	m_style = 2;
	m_speed = 0.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_BellowAttack_AimBlends) // FUNCTION: SHH 0x109de660
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_AimBlends, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109de700
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_AimBlends, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.rAimDirection = 0.0f;) // FUNCTION: SHH 0x109de720
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_AimBlends, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109de750
SCRIPT_SEQUENCE_TICK(seq_Smog_BellowAttack_AimBlends, char_script_Smog) // FUNCTION: SHH 0x109de770
	const float rTargetAngle = MClamp(c.Target_Angle(0), -90.0f, 90.0f);
	const float rIntendedAimDir = rTargetAngle / 90.0f;
	const float rAimDelta = MAbs(c.rAimDirection - rIntendedAimDir);
	float rAimIncrement = (rAimDelta >= 0.05f) ? 0.05f : rAimDelta;
	rAimIncrement *= (float)TTickTime::TimeToTicks(c.GetElapsed());

	c.rAimDirection += (rIntendedAimDir > c.rAimDirection) ? rAimIncrement : -rAimIncrement;
	c.rAimDirection = MClamp(c.rAimDirection, -1.0f, 1.0f);

	c.rPoseParamsInput = c.rAimDirection * -1.0f;
	c.SetParams2Pose(c.rPoseParamsInput);
	c.UpdateBlendRatio(7, 1.0f);


SCRIPT_SEQUENCE_INSTANCE(seq_Smog_BellowAttack_AimBlends)

















// Taunt before the vomit attack; leads into Smog_VomitBlast. The Smog counts as blocking while it plays, and
// its smoke stays on for the first 200 ticks.
short sq_idx_Smog_Taunt_Vomit;
SCRIPT_SEQUENCE(seq_Smog_Taunt_Vomit, char_script_Smog, "Smog_Taunt_Vomit", sq_idx_Smog_Taunt_Vomit) SCRIPT_SEQUENCE_INIT(seq_Smog_Taunt_Vomit) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_RSaw"; m_speed = 1.4f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Taunt_Vomit) SCRIPT_SEQUENCE_EVENT(seq_Smog_Taunt_Vomit, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Taunt_Vomit, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CurSequence_SetCategory(_sqcat_block, true, -1); c.tSmokeResidualTimer = 200;) SCRIPT_SEQUENCE_EVENT(seq_Smog_Taunt_Vomit, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Taunt_Vomit, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Smog_VomitBlast, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Taunt_Vomit, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Taunt_Vomit, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Taunt_Vomit) // FUNCTION: SHH 0x109dea00 // FUNCTION: SHH 0x109dea50 // FUNCTION: SHH 0x109dea90 // FUNCTION: SHH 0x109deb70 // FUNCTION: SHH 0x109deb90 // FUNCTION: SHH 0x109debd0 // FUNCTION: SHH 0x109dec00 // FUNCTION: SHH 0x109dec30 // FUNCTION: SHH 0x109dec50

























// Vomit attack that cannot be blocked: turns toward the target for the first frames, then sprays acid from the
// chest and fires one projectile at frame 43. It uses the rib swing animation.
short sq_idx_Smog_VomitBlast;
SCRIPT_SEQUENCE(seq_Smog_VomitBlast, char_script_Smog, "Smog_VomitBlast", sq_idx_Smog_VomitBlast) // FUNCTION: SHH 0x109dec80

SCRIPT_SEQUENCE_INIT(seq_Smog_VomitBlast) // FUNCTION: SHH 0x109decd0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Smog_Atk_RibFlail";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_VomitBlast) // FUNCTION: SHH 0x109ded20
	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109def60
	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109def80


	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(0, 10, -1), if (c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 100.0f, 0, 0.0f); }) // FUNCTION: SHH 0x109defb0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(11, 42, -1), ) // FUNCTION: SHH 0x109df000
	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(43, 43, 0), c.FX_SpawnTransient(c.fxSmog_Spew, TIDStringLiteral("IDS_FX_AMN_HF_ACID")); c.FX_AttachBone(c.fxSmog_Spew, TIDStringLiteral("bind_spine2"), false, 0); c.FX_SetOffset(c.fxSmog_Spew, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -45.0f, 1); c.FX_SendEvent(c.fxSmog_Spew, PEM_TRIGGER); c.Projectile(5, TProjectileInfo(TIDString("bind_spine2"), 0.0f, 0.0f, 0.0f), TProjectileInfo(0.0f, 0.0f), 0);) // FUNCTION: SHH 0x109df020


	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(44, 52, -1), ) // FUNCTION: SHH 0x109df2a0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(53, 53, 0), c.FX_SendEvent(c.fxSmog_Spew, PEM_UNTRIGGER);) // FUNCTION: SHH 0x109df2c0

	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x109df2f0
SCRIPT_SEQUENCE_TICK(seq_Smog_VomitBlast, char_script_Smog) // FUNCTION: SHH 0x109df310

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_VomitBlast)


// Area blast around the Smog. From frame 70 to 110 the legs and ribs do damage with enlarged capsules, and from
// frame 70 to 101 the lungs are vulnerable. The target can roll back before the blast.
short sq_idx_Smog_SmokeBurst;
SCRIPT_SEQUENCE(seq_Smog_SmokeBurst, char_script_Smog, "Smog_SmokeBurst", sq_idx_Smog_SmokeBurst) // FUNCTION: SHH 0x109df340

SCRIPT_SEQUENCE_INIT(seq_Smog_SmokeBurst) // FUNCTION: SHH 0x109df390
	m_defaultCategory.Set(_sqcat_block);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Smog_Atk_AreaBlast";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_SmokeBurst) // FUNCTION: SHH 0x109df3d0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109df740
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tSmokeResidualTimer = 200;) // FUNCTION: SHH 0x109df760


	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftUpLeg, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightUpLeg, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftUpLeg); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightUpLeg); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftMRib1); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightMRib1);) // FUNCTION: SHH 0x109df790


	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109df840



	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(0, 69, -1), ) // FUNCTION: SHH 0x109df870
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(70, 70, 0), c.FX_SpawnTransient(c.fxSmog_Burst, TIDStringLiteral("IDS_FX_SMOG_CLEAROUT")); c.FX_AttachBone(c.fxSmog_Burst, TIDStringLiteral("bind_rightLeg2Blister"), false, 0); c.FX_SendEvent(c.fxSmog_Burst, PEM_TRIGGER); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftUpLeg, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightUpLeg, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftUpLeg, 4.0f, 4.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightUpLeg, 4.0f, 4.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftMRib1, 1.0f, 3.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightMRib1, 1.0f, 3.0f); c.CurSequence_SetCategory(_sqcat_vulnerable, true, -1);) // FUNCTION: SHH 0x109df890



	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(71, 83, -1), ) // FUNCTION: SHH 0x109dfa60
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(84, 84, 0), c.FX_SendEvent(c.fxSmog_Burst, PEM_UNTRIGGER);) // FUNCTION: SHH 0x109dfa80

	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(85, 100, -1), ) // FUNCTION: SHH 0x109dfab0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(101, 101, 0), c.CurSequence_SetCategory(66, false, -1);) // FUNCTION: SHH 0x109dfad0

	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(102, 109, -1), ) // FUNCTION: SHH 0x109dfb00
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(110, 110, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftUpLeg, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightUpLeg, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftUpLeg); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightUpLeg); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftMRib1); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightMRib1);) // FUNCTION: SHH 0x109dfb20

	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(111, -1, -1), ) // FUNCTION: SHH 0x109dfbd0
SCRIPT_SEQUENCE_TICK(seq_Smog_SmokeBurst, char_script_Smog) // FUNCTION: SHH 0x109dfbf0
	c.Melee_OfferPerfectDefense("DodgeRoll_B", 62, 62, 47);

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_SmokeBurst)
