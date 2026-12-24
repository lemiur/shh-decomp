// SHV_BloodBoss_SeqGrapple.cpp
#include "SHV_BloodBossCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"
// flags: /D GCORE_IMPORT
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "IWoundManager.h"
#include "GO.h"
#include "ICameraAnim.h"

// Drops from the ceiling to grab the player, with a dodge prompt from frame 51. A miss leads to DiveFail.
short sq_idx_BloodBoss_Quad_CeilingGrab_Dive;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, "BloodBoss_Quad_CeilingGrab_Dive", sq_idx_BloodBoss_Quad_CeilingGrab_Dive) // FUNCTION: SHH 0x1094cb80

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_CeilingGrab_Dive) // FUNCTION: SHH 0x1094cbd0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_falling);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_CeilingDiveGrab";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_CeilingGrab_Dive) // FUNCTION: SHH 0x1094cc20
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094cf40
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1094cf60


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SetQuadOnCeiling(false); c.Phys_ScaleMyGravity(1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftHand); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightHand); c.ClearImmunity(0); c.bCamResetAlready = false;) // FUNCTION: SHH 0x1094cfa0













	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Trans(sq_idx_BloodBoss_Quad_CeilingGrab_DiveFail, 0, 0, 0.0f, false);) // FUNCTION: SHH 0x1094d030


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x1094d070
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TFrameRangeCondition condition(50, 50, 0), c.FX_SpawnTransient(c.fxDustFall, TIDStringLiteral("IDS_FX_BB_CEILGRABDUST")); c.FX_AttachBone(c.fxDustFall, TIDStringLiteral("bind_hips"), false, 0); c.FX_SetOffset(c.fxDustFall, 0.0f, -305.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxDustFall, PEM_TRIGGER); c.SoundPlay(c.sfxCeilingBloodDrip, 1.0f);) // FUNCTION: SHH 0x1094d090





	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TFrameRangeCondition condition(51, 51, 0),
		c.Hud_TriggerStrugglePrompt(6);
		c.AI_Offer_Dodge("DodgeRoll_BLR_NoStalk", 0, true);) // FUNCTION: SHH 0x1094d1c0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TFrameRangeCondition condition(52, 89, -1), ) // FUNCTION: SHH 0x1094d200

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TFrameRangeCondition condition(90, 90, 0), c.Phys_ScaleMyGravity(0.0f);) // FUNCTION: SHH 0x1094d220

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TFrameRangeCondition condition(91, 91, 0), ) // FUNCTION: SHH 0x1094d250
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TFrameRangeCondition condition(92, 92, 0), c.Anim_SetSpeed(0.6f, 0); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 1.0f, 15.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 1.0f, 15.0f);) // FUNCTION: SHH 0x1094d270





	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TFrameRangeCondition condition(93, -1, -1), ) // FUNCTION: SHH 0x1094d310
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss) // FUNCTION: SHH 0x1094d330
	int t = c.Anim_GetTick(0);
	if (t >= 82 || c.Target_IsSqCat(_sqcat_perfectDefense, -1))
	{
		c.Hud_UntriggerStrugglePrompt();
		c.AI_Offer_Dodge("DodgeRoll_BLR_NoStalk", 0, false);
	}
	if (c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.bCamResetAlready)
	{
		c.bCamResetAlready = true;
		c.ResetCamera(0.5f);
	}








SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_CeilingGrab_Dive)
// Lands after a dive that missed its grab, then goes into the stunned loop and the stun state.
short sq_idx_BloodBoss_Quad_CeilingGrab_DiveFail;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss, "BloodBoss_Quad_CeilingGrab_DiveFail", sq_idx_BloodBoss_Quad_CeilingGrab_DiveFail) // FUNCTION: SHH 0x1094d3e0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_CeilingGrab_DiveFail) // FUNCTION: SHH 0x1094d430
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_CeilingDiveGrab_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_CeilingGrab_DiveFail) // FUNCTION: SHH 0x1094d460
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094d5e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_SetCharacterCollision(false); c.Phys_ScaleMyGravity(0.0f); if (c.bDisallowCombatCam) { c.bDisallowCombatCam = false; } c.Immunity(99, 1.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x1094d600











	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_SetCharacterCollision(true); c.Phys_ScaleMyGravity(1.0f); c.ClearImmunity(0);) // FUNCTION: SHH 0x1094d670






	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Blend(sq_idx_BloodBoss_Quad_Stunned, 0, 10, false);

		c.SwitchState(11, true);) // FUNCTION: SHH 0x1094d6b0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x1094d6f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss, TFrameRangeCondition condition(6, 6, 0), c.Phys_SetCharacterCollision(true); c.Phys_ScaleMyGravity(1.0f);) // FUNCTION: SHH 0x1094d710


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss, TFrameRangeCondition condition(7, -1, -1), ) // FUNCTION: SHH 0x1094d740
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss) // FUNCTION: SHH 0x1094d760

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_CeilingGrab_DiveFail)
// Forces the player down, but gives him the lead in the grapple. Ends in Struggle_GA, the button mashing.
short sq_idx_BloodBoss_Quad_CeilingGrab_GA;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_CeilingGrab_GA, char_script_BloodBoss, "BloodBoss_Quad_CeilingGrab_GA", sq_idx_BloodBoss_Quad_CeilingGrab_GA) // FUNCTION: SHH 0x1094d790

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_CeilingGrab_GA) // FUNCTION: SHH 0x1094d7e0
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_BB_Struggle_Into";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_CeilingGrab_GA) // FUNCTION: SHH 0x1094d810
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GA, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094d8f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_BB_StruggleInto_CAM); c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, 0.0f, 0.0f, false, ITP_LINEAR); c.AnimCam_Play(pathSet); c.Grapple_Grab(false, false, false); c.Grapple_FlipAttackerAndDefender(); c.Target_Trans("BloodBoss_Quad_CeilingGrab_GR", 0, 0, false, 0, 0.0f, false, 0); c.Phys_TurnOffAllCollisions(); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 0.05f);) // FUNCTION: SHH 0x1094d910












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.AnimCam_Stop();

		c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x1094da30
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Trans(sq_idx_BloodBoss_Quad_Struggle_GA, 0, 1, 0.0f, false); c.FX_SpawnTransient(c.fxMouthBloodDrip, TIDStringLiteral("IDS_FX_BB_MOUTHBLOODDRIP")); c.FX_AttachBone(c.fxMouthBloodDrip, TIDStringLiteral("bind_jaw"), false, 0); c.FX_SetOffset(c.fxMouthBloodDrip, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxMouthBloodDrip, PEM_TRIGGER); c.SendTriggerEvent(0, false); c.Hud_TriggerStrugglePrompt(5); c.SoundPlay(c.sfxStruggleGrunt, 1.0f);) // FUNCTION: SHH 0x1094da70















	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GA, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1094dbd0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_CeilingGrab_GA, char_script_BloodBoss) // FUNCTION: SHH 0x1094dbf0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_CeilingGrab_GA)
// Struggle that the boss is winning. The clip's end kills the player; mashing turns it into ReverseStruggle.
short sq_idx_BloodBoss_Quad_Struggle_GA;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Struggle_GA, char_script_BloodBoss, "BloodBoss_Quad_Struggle_GA", sq_idx_BloodBoss_Quad_Struggle_GA) // FUNCTION: SHH 0x1094dc20

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Struggle_GA) // FUNCTION: SHH 0x1094dc70
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_BB_OnTopStruggle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Struggle_GA) // FUNCTION: SHH 0x1094dca0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GA, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094dd80
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_BB_OnTopStruggle_CAM); c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, 0.0f, 0.0f, false, ITP_LINEAR); c.AnimCam_Play(pathSet); int t = c.Sequence_GetTick(0); c.Target_Trans("BloodBoss_Quad_Struggle_GR", 0, t, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x1094dda0







	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AnimCam_Stop();) // FUNCTION: SHH 0x1094de90


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_StruggleFail_GA, 0, 0, false);) // FUNCTION: SHH 0x1094deb0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GA, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1094dee0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Struggle_GA, char_script_BloodBoss) // FUNCTION: SHH 0x1094df00
	c.FX_ScreenShake(0, 0.2f, 0.1f, 10.0f, 0.2f);
	if (c.Sequence_GetTick(0) == 0)
	{
		c.Trans(sq_idx_BloodBoss_Quad_StruggleSucceed_GA, 0, 0, 0.0f, false);
	}
	else if (c.Anim_GetSpeed(0) <= 0.3f)
	{
		c.Trans(sq_idx_BloodBoss_Quad_ReverseStruggle_GA, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Struggle_GA)
// The player is winning the struggle. The clip's end frees him; slow mashing leads back to Struggle_GA.
short sq_idx_BloodBoss_Quad_ReverseStruggle_GA;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_ReverseStruggle_GA, char_script_BloodBoss, "BloodBoss_Quad_ReverseStruggle_GA", sq_idx_BloodBoss_Quad_ReverseStruggle_GA) // FUNCTION: SHH 0x1094dfd0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_ReverseStruggle_GA) // FUNCTION: SHH 0x1094e020
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_BB_OnTopStruggle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_ReverseStruggle_GA) // FUNCTION: SHH 0x1094e050
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GA, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094e130
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_BB_OnTopStruggle_CAM); c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, 0.0f, 0.0f, false, ITP_LINEAR); c.AnimCam_Play(pathSet); c.Target_Trans("BloodBoss_Quad_ReverseStruggle_GR", 0, c.Sequence_GetTick(0), false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x1094e150






	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AnimCam_Stop();) // FUNCTION: SHH 0x1094e230


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_StruggleSucceed_GA, 0, 0, false);) // FUNCTION: SHH 0x1094e250


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GA, char_script_BloodBoss, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x1094e280
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_ReverseStruggle_GA, char_script_BloodBoss) // FUNCTION: SHH 0x1094e2a0
	c.FX_ScreenShake(0, 0.2f, 0.1f, 10.0f, 0.2f);
	if (c.Sequence_GetTick(0) == 0)
	{
		c.Trans(sq_idx_BloodBoss_Quad_StruggleFail_GA, 0, 0, 0.0f, false);
	}
	else if (c.Anim_GetSpeed(0) <= 0.3f)
	{
		c.Trans(sq_idx_BloodBoss_Quad_Struggle_GA, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_ReverseStruggle_GA)
// The player loses the struggle: plays the boss's part of the kill, with blood at its jaw at frame 11.
short sq_idx_BloodBoss_Quad_StruggleFail_GA;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StruggleFail_GA, char_script_BloodBoss, "BloodBoss_Quad_StruggleFail_GA", sq_idx_BloodBoss_Quad_StruggleFail_GA) // FUNCTION: SHH 0x1094e370

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StruggleFail_GA) // FUNCTION: SHH 0x1094e3c0
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_BB_Struggle_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StruggleFail_GA) // FUNCTION: SHH 0x1094e3f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GA, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094e550
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_BB_StruggleFail_CAM); c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, 0.0f, 0.0f, false, ITP_LINEAR); c.AnimCam_Play(pathSet); c.FX_SendEvent(c.fxMouthBloodDrip, PEM_UNTRIGGER); c.SendTriggerEvent(0, true); c.Hud_UntriggerStrugglePrompt(); c.Target_Trans("BloodBoss_Quad_StruggleFail_GR", 0, 0, false, 0, 0.0f, false, 0); c.Phys_RestoreCollisions(); c.SoundStop(c.sfxStruggleGrunt);) // FUNCTION: SHH 0x1094e570















	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AnimCam_Stop();) // FUNCTION: SHH 0x1094e6a0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GA, char_script_BloodBoss, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x1094e6c0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GA, char_script_BloodBoss, TFrameRangeCondition condition(11, 11, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("CeilingGrabHeadBiteBlood"), TIDStringLiteral("bind_jaw"));) // FUNCTION: SHH 0x1094e6e0

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GA, char_script_BloodBoss, TFrameRangeCondition condition(12, -1, -1), ) // FUNCTION: SHH 0x1094e7d0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StruggleFail_GA, char_script_BloodBoss) // FUNCTION: SHH 0x1094e7f0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StruggleFail_GA)
// The player wins the struggle and gets free. The boss is then made to taunt.
short sq_idx_BloodBoss_Quad_StruggleSucceed_GA;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StruggleSucceed_GA, char_script_BloodBoss, "BloodBoss_Quad_StruggleSucceed_GA", sq_idx_BloodBoss_Quad_StruggleSucceed_GA) // FUNCTION: SHH 0x1094e820

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StruggleSucceed_GA) // FUNCTION: SHH 0x1094e870
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_BB_Struggle_Suc";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StruggleSucceed_GA) // FUNCTION: SHH 0x1094e8a0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GA, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094e980
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_BB_StruggleSuc_CAM); c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, 0.0f, 0.0f, false, ITP_LINEAR); c.AnimCam_Play(pathSet); c.FX_SendEvent(c.fxMouthBloodDrip, PEM_UNTRIGGER); c.SendTriggerEvent(0, true); c.Hud_UntriggerStrugglePrompt(); c.Target_Trans("BloodBoss_Quad_StruggleSucceed_GR", 0, 0, false, 0, 0.0f, false, 0); c.Phys_RestoreCollisions(); c.SoundStop(c.sfxStruggleGrunt);) // FUNCTION: SHH 0x1094e9a0















	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AnimCam_Stop(); c.bForceTaunt = true;) // FUNCTION: SHH 0x1094ead0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1094eb00
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GA, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1094eb30
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StruggleSucceed_GA, char_script_BloodBoss) // FUNCTION: SHH 0x1094eb50

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StruggleSucceed_GA)
