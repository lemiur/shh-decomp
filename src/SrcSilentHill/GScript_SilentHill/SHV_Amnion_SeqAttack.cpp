// SHV_Amnion_SeqAttack.cpp
#include "SHV_AmnionCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "GO.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"




// First form: a swipe with the front left arm, which can hit between frames 36 and 51. The player can dodge to
// the right just before. The arm's collision is off during the swipe. At frame 75 a heavy attack input leads on
// to the left stomp that ends the combo.
short sq_idx_Amnion_HF_LArmSwipe;
SCRIPT_SEQUENCE(seq_Amnion_HF_LArmSwipe, char_script_Amnion, "Amnion_HF_LArmSwipe", sq_idx_Amnion_HF_LArmSwipe) // FUNCTION: SHH 0x10a8e470

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_LArmSwipe) // FUNCTION: SHH 0x10a8e4c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_LArmSwipe";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_LArmSwipe) // FUNCTION: SHH 0x10a8e510
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a8e900
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AddBoundToWorld(c.m_HFFrontLULeg); c.AddBoundToWorld(c.m_HFFrontLDLeg);) // FUNCTION: SHH 0x10a8e920



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a8e960


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10a8e990
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(36, 36, 0), c.Anim_SetSpeed(1.0f, 0); c.RemoveBoundFromWorld(c.m_HFFrontLULeg); c.RemoveBoundFromWorld(c.m_HFFrontLDLeg); c.Coll_EnableOffensive(c.m_capsule_DleftTopHand, true); c.Coll_CapsuleScale(c.m_capsule_DleftTopHand, 1.5f, 1.5f); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm1, true);) // FUNCTION: SHH 0x10a8e9b0







	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(37, 50, -1), ) // FUNCTION: SHH 0x10a8ea60
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(51, 51, 0), c.Coll_EnableOffensive(c.m_capsule_DleftTopHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftTopHand); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm1, false);) // FUNCTION: SHH 0x10a8ea80




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(52, 74, -1), ) // FUNCTION: SHH 0x10a8eaf0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(75, 75, 0), c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Amnion_HF_LArmImpale_ComboEnder, 30, 20, false, 24);) // FUNCTION: SHH 0x10a8eb10

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(76, 84, -1), ) // FUNCTION: SHH 0x10a8eb50
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(85, 85, 0), c.AddBoundToWorld(c.m_HFFrontLULeg); c.AddBoundToWorld(c.m_HFFrontLDLeg);) // FUNCTION: SHH 0x10a8eb70


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(86, 100, -1), ) // FUNCTION: SHH 0x10a8ebb0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(101, 101, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("leftTopHandEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a8ebd0



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(102, -1, -1), ) // FUNCTION: SHH 0x10a8ecb0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_LArmSwipe, char_script_Amnion) // FUNCTION: SHH 0x10a8ecd0
	c.Melee_OfferPerfectDefense("Dodge_R_Amn", 34, 34, 19);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_LArmSwipe)
// First form: a swipe with the front right arm. A heavy attack input at frame 80 adds the right-arm slam.
short sq_idx_Amnion_HF_RArmSwipe;
SCRIPT_SEQUENCE(seq_Amnion_HF_RArmSwipe, char_script_Amnion, "Amnion_HF_RArmSwipe", sq_idx_Amnion_HF_RArmSwipe) // FUNCTION: SHH 0x10a8ed10

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_RArmSwipe) // FUNCTION: SHH 0x10a8ed60
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_RArmSwipe";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_RArmSwipe) // FUNCTION: SHH 0x10a8edb0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a8f1a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AddBoundToWorld(c.m_HFFrontRULeg); c.AddBoundToWorld(c.m_HFFrontRDLeg);) // FUNCTION: SHH 0x10a8f1c0



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a8f200


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10a8f230
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(36, 36, 0), c.Anim_SetSpeed(1.0f, 0); c.RemoveBoundFromWorld(c.m_HFFrontRULeg); c.RemoveBoundFromWorld(c.m_HFFrontRDLeg); c.Coll_EnableOffensive(c.m_capsule_DrightTopHand, true); c.Coll_CapsuleScale(c.m_capsule_DrightTopHand, 1.5f, 1.5f); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm1, true);) // FUNCTION: SHH 0x10a8f250







	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(37, 50, -1), ) // FUNCTION: SHH 0x10a8f300
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(51, 51, 0), c.Coll_EnableOffensive(c.m_capsule_DrightTopHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DrightTopHand); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm1, false);) // FUNCTION: SHH 0x10a8f320




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(52, 79, -1), ) // FUNCTION: SHH 0x10a8f390
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(80, 80, 0), c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Amnion_HF_RArmImpale_ComboEnder, 25, 20, false, 24);) // FUNCTION: SHH 0x10a8f3b0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(81, 84, -1), ) // FUNCTION: SHH 0x10a8f3f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(85, 85, 0), c.AddBoundToWorld(c.m_HFFrontRULeg); c.AddBoundToWorld(c.m_HFFrontRDLeg);) // FUNCTION: SHH 0x10a8f410


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(86, 100, -1), ) // FUNCTION: SHH 0x10a8f450
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(101, 101, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("rightTopHandEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a8f470



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(102, -1, -1), ) // FUNCTION: SHH 0x10a8f550
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_RArmSwipe, char_script_Amnion) // FUNCTION: SHH 0x10a8f570
	c.Melee_OfferPerfectDefense("Dodge_L_Amn", 34, 34, 19);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_RArmSwipe)
// First form: sprays acid, one projectile every 0.15 s. It stops turning toward the player at tick 40.
short sq_idx_Amnion_HF_AcidSpit;
SCRIPT_SEQUENCE(seq_Amnion_HF_AcidSpit, char_script_Amnion, "Amnion_HF_AcidSpit", sq_idx_Amnion_HF_AcidSpit) // FUNCTION: SHH 0x10a8f5b0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_AcidSpit) // FUNCTION: SHH 0x10a8f600
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_AcidSpit";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_AcidSpit) // FUNCTION: SHH 0x10a8f640
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a8fb50
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bFirstAcidProjFired = false;) // FUNCTION: SHH 0x10a8fb70
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AddBoundToWorld(c.m_HFFrontLDLeg); c.AddBoundToWorld(c.m_HFFrontLULeg); c.AddBoundToWorld(c.m_HFFrontRDLeg); c.AddBoundToWorld(c.m_HFFrontRULeg); c.bAllowAcidProjectile = false; c.FX_SendEvent(c.fxAmnHFAcidTell, PEM_UNTRIGGER); c.FX_SendEvent(c.fxAmnHFAcid, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10a8fb90










	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a8fc20


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(0, 21, -1), ) // FUNCTION: SHH 0x10a8fc50
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(22, 22, 0), c.FX_SpawnTransient(c.fxAmnHFAcidTell, TIDStringLiteral("IDS_FX_AMN_HF_ACIDTELL")); c.FX_AttachBone(c.fxAmnHFAcidTell, TIDStringLiteral("ambilicalUpperBase"), false, 0); c.FX_SendEvent(c.fxAmnHFAcidTell, PEM_TRIGGER);) // FUNCTION: SHH 0x10a8fc70



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(23, 39, -1), ) // FUNCTION: SHH 0x10a8fd50
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(40, 40, 0), c.Anim_SetSpeed(0.9f, 0);) // FUNCTION: SHH 0x10a8fd70

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(41, 49, -1), ) // FUNCTION: SHH 0x10a8fda0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(50, 50, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("rightTopHandEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a8fdc0



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(51, 51, 0), c.FX_SpawnTransient(c.fxAmnHFClearOutDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnHFClearOutDust, TIDStringLiteral("leftTopHandEnd"), false, 0); c.FX_SendEvent(c.fxAmnHFClearOutDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a8fea0




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(52, 60, -1), ) // FUNCTION: SHH 0x10a8ff80
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(61, 61, 0), c.bAllowAcidProjectile = true; c.rAcidSpitTimer = TGO::GetTotalElapsedGameTime(); c.FX_SpawnTransient(c.fxAmnHFAcid, TIDStringLiteral("IDS_FX_AMN_HF_ACID")); c.FX_AttachBone(c.fxAmnHFAcid, TIDStringLiteral("ambilicalUpper9"), false, 0); c.FX_SendEvent(c.fxAmnHFAcid, PEM_TRIGGER);) // FUNCTION: SHH 0x10a8ffa0





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(62, 103, -1), ) // FUNCTION: SHH 0x10a900a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(94, 103, -1), ) // FUNCTION: SHH 0x10a900c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(94, 113, -1), ) // FUNCTION: SHH 0x10a900e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(115, 115, 0), c.Anim_SetSpeed(0.4f, 0);) // FUNCTION: SHH 0x10a90100

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(116, -1, -1), ) // FUNCTION: SHH 0x10a90130
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_AcidSpit, char_script_Amnion) // FUNCTION: SHH 0x10a90150
	TVector vToTarget;
	c.AI_GetFacingToObjectByID(c.Get_PlayerID(), vToTarget);
	float fDegsToFacing = c.AI_GetAngleToFacing(vToTarget);
	if (fDegsToFacing > 0.0f)
	{
		c.Melee_OfferPerfectDefense("DodgeRoll_L", 54, 54, 25);
	}
	else
	{
		c.Melee_OfferPerfectDefense("DodgeRoll_R", 54, 54, 25);
	}
	int t = c.Anim_GetTick(0);
	if (t < 40)
	{
		c.Rotate_FacePlayer(100.0f, 0, 0.0f);
	}
	else
	{
		c.CancelHoming(0);
	}
	if (t >= 29 && t <= 54 && c.Target_IsSqCat(_sqcat_perfectDefense, -1))
	{
		c.RemoveBoundFromWorld(c.m_HFFrontLDLeg);
		c.RemoveBoundFromWorld(c.m_HFFrontLULeg);
		c.RemoveBoundFromWorld(c.m_HFFrontRDLeg);
		c.RemoveBoundFromWorld(c.m_HFFrontRULeg);
	}
	float time = TGO::GetTotalElapsedGameTime();
	if (t > 61 && t < 106 && c.bAllowAcidProjectile && time > c.rAcidSpitTimer)
	{
		c.rAcidSpitTimer = time + 0.15f;
		int iProjType = 9;
		if (!c.bFirstAcidProjFired)
		{
			iProjType = 6;
			c.bFirstAcidProjFired = true;
		}
		c.Projectile(iProjType, TProjectileInfo(TIDString("ambilicalUpper9"), 0.0f, 0.0f, 0.0f), TProjectileInfo(0.0f, 0.0f), 0);
	}













SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_AcidSpit)
// First form: a hard slam with the right arm that a block does not stop. A sideways dodge roll avoids it.
short sq_idx_Amnion_HF_RArmImpale;
SCRIPT_SEQUENCE(seq_Amnion_HF_RArmImpale, char_script_Amnion, "Amnion_HF_RArmImpale", sq_idx_Amnion_HF_RArmImpale) // FUNCTION: SHH 0x10a904c0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_RArmImpale) // FUNCTION: SHH 0x10a90510
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_RArmImpaleSlam";
	m_speed = 0.85f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_RArmImpale) // FUNCTION: SHH 0x10a90560
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a90a70
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("AmnionHasHit"), 0);) // FUNCTION: SHH 0x10a90a90


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bHFImpaleHit = false;


		c.AddBoundToWorld(c.m_HFFrontRDLeg);) // FUNCTION: SHH 0x10a90b00


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a90b40












	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x10a90b70
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(40, 40, 0), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10a90b90

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(41, 44, -1), ) // FUNCTION: SHH 0x10a90bc0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(45, 45, 0), c.Anim_SetSpeed(0.85f, 0);) // FUNCTION: SHH 0x10a90be0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(46, 51, -1), ) // FUNCTION: SHH 0x10a90c10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(52, 52, 0), c.RemoveBoundFromWorld(c.m_HFFrontRDLeg); c.Coll_EnableOffensive(c.m_capsule_DrightTopHand, true); c.Coll_CapsuleScale(c.m_capsule_DrightTopHand, 2.5f, 2.5f); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm1, true);) // FUNCTION: SHH 0x10a90c30






	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(53, 53, 0), ) // FUNCTION: SHH 0x10a90cc0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(54, 54, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_ARMIMPALE_IMPACT")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("rightTopHand_pullerMainEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER); c.FX_ScreenShake(0, 0.6f, 20.0f, 100.0f, 0.2f);) // FUNCTION: SHH 0x10a90ce0





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(55, 55, 0), c.Coll_EnableOffensive(c.m_capsule_DrightTopHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DrightTopHand); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm1, false);) // FUNCTION: SHH 0x10a90df0




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(56, 80, -1), ) // FUNCTION: SHH 0x10a90e60

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(81, 81, 0), c.AddBoundToWorld(c.m_HFFrontRDLeg);) // FUNCTION: SHH 0x10a90e80

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(82, 140, -1), ) // FUNCTION: SHH 0x10a90eb0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(141, 141, 0), c.FX_SpawnTransient(c.fxAmnHFClearOutDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnHFClearOutDust, TIDStringLiteral("rightTopHandEnd"), false, 0); c.FX_SendEvent(c.fxAmnHFClearOutDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a90ed0




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(142, -1, -1), ) // FUNCTION: SHH 0x10a90fb0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_RArmImpale, char_script_Amnion) // FUNCTION: SHH 0x10a90fd0
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 36, 36, 19);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_RArmImpale)
// First form: slow left stomp that ends the swipe combo. Most attacks then have to wait for 1.5 s.
short sq_idx_Amnion_HF_LArmImpale_ComboEnder;
SCRIPT_SEQUENCE(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, "Amnion_HF_LArmImpale_ComboEnder", sq_idx_Amnion_HF_LArmImpale_ComboEnder) // FUNCTION: SHH 0x10a91010

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_LArmImpale_ComboEnder) // FUNCTION: SHH 0x10a91060
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_LStomp";
	m_speed = 0.2f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_LArmImpale_ComboEnder) // FUNCTION: SHH 0x10a910b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a915a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5; c.AddBoundToWorld(c.m_HFFrontLDLeg);) // FUNCTION: SHH 0x10a915c0



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a91600


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(0, 40, -1), ) // FUNCTION: SHH 0x10a91630
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(41, 41, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a91650

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(42, 45, -1), ) // FUNCTION: SHH 0x10a91680
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(46, 46, 0), c.RemoveBoundFromWorld(c.m_HFFrontLDLeg); c.Coll_EnableOffensive(c.m_capsule_DleftTopHand, true); c.Coll_CapsuleScale(c.m_capsule_DleftTopHand, 1.5f, 1.5f); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm1, true);) // FUNCTION: SHH 0x10a916a0





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(47, 48, -1), ) // FUNCTION: SHH 0x10a91730
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(49, 49, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_ARMIMPALE_IMPACT")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("leftTopHand_pullerMainEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER); c.FX_ScreenShake(0, 1.0f, 7.5f, 100.0f, 0.2f);) // FUNCTION: SHH 0x10a91750





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(50, 50, 0), c.Anim_SetSpeed(0.25f, 0);) // FUNCTION: SHH 0x10a91860

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(51, 52, -1), ) // FUNCTION: SHH 0x10a91890
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(53, 53, 0), c.AddBoundToWorld(c.m_HFFrontLDLeg); c.Coll_EnableOffensive(c.m_capsule_DleftTopHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftTopHand); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm1, false);) // FUNCTION: SHH 0x10a918b0





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(54, 58, -1), ) // FUNCTION: SHH 0x10a91930
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(59, 59, 0), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x10a91950

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(60, 77, -1), ) // FUNCTION: SHH 0x10a91980
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(78, 78, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("leftTopHand_pullerMainEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a919a0



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(79, -1, -1), ) // FUNCTION: SHH 0x10a91a80
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion) // FUNCTION: SHH 0x10a91aa0
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 40, 40, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_LArmImpale_ComboEnder)
// First form: slower right-arm slam that ends the swipe combo. Most attacks then have to wait for 1.5 s.
short sq_idx_Amnion_HF_RArmImpale_ComboEnder;
SCRIPT_SEQUENCE(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, "Amnion_HF_RArmImpale_ComboEnder", sq_idx_Amnion_HF_RArmImpale_ComboEnder) // FUNCTION: SHH 0x10a91ae0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_RArmImpale_ComboEnder) // FUNCTION: SHH 0x10a91b30
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_RArmImpaleSlam";
	m_speed = 0.4f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_RArmImpale_ComboEnder) // FUNCTION: SHH 0x10a91b80
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a92090
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("AmnionHasHit"), 0);) // FUNCTION: SHH 0x10a920b0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5; c.bHFImpaleHit = false; c.AddBoundToWorld(c.m_HFFrontRDLeg);) // FUNCTION: SHH 0x10a92120




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a92170


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x10a921a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(40, 40, 0), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10a921c0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(41, 44, -1), ) // FUNCTION: SHH 0x10a921f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(45, 45, 0), c.Anim_SetSpeed(0.85f, 0);) // FUNCTION: SHH 0x10a92210

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(46, 51, -1), ) // FUNCTION: SHH 0x10a92240
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(52, 52, 0), c.RemoveBoundFromWorld(c.m_HFFrontRDLeg); c.Coll_EnableOffensive(c.m_capsule_DrightTopHand, true); c.Coll_CapsuleScale(c.m_capsule_DrightTopHand, 2.5f, 2.5f); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm1, true);) // FUNCTION: SHH 0x10a92260





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(53, 53, 0), ) // FUNCTION: SHH 0x10a922f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(54, 54, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_ARMIMPALE_IMPACT")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("rightTopHand_pullerMainEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER); c.FX_ScreenShake(0, 1.0f, 7.5f, 100.0f, 0.2f);) // FUNCTION: SHH 0x10a92310





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(55, 55, 0), c.Coll_EnableOffensive(c.m_capsule_DrightTopHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DrightTopHand); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm1, false);) // FUNCTION: SHH 0x10a92420




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(56, 80, -1), ) // FUNCTION: SHH 0x10a92490
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(81, 81, 0), c.AddBoundToWorld(c.m_HFFrontRDLeg);) // FUNCTION: SHH 0x10a924b0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(82, 140, -1), ) // FUNCTION: SHH 0x10a924e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(141, 141, 0), c.FX_SpawnTransient(c.fxAmnHFClearOutDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnHFClearOutDust, TIDStringLiteral("rightTopHandEnd"), false, 0); c.FX_SendEvent(c.fxAmnHFClearOutDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a92500




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(142, -1, -1), ) // FUNCTION: SHH 0x10a925e0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion) // FUNCTION: SHH 0x10a92600
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 36, 36, 19);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_RArmImpale_ComboEnder)
// First form: stomp with the front left arm. The Amnion taunts afterwards if the hit made its target react.
short sq_idx_Amnion_HF_GroundAttack;
SCRIPT_SEQUENCE(seq_Amnion_HF_GroundAttack, char_script_Amnion, "Amnion_HF_GroundAttack", sq_idx_Amnion_HF_GroundAttack) // FUNCTION: SHH 0x10a92640

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_GroundAttack) // FUNCTION: SHH 0x10a92690
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_LStomp";
	m_speed = 0.85f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_GroundAttack) // FUNCTION: SHH 0x10a926e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a92990
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AddBoundToWorld(c.m_HFFrontLDLeg);) // FUNCTION: SHH 0x10a929b0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Target_IsSqCat(_sqcat_reaction, -1)) { c.Blend(sq_idx_Amnion_HF_Taunt, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10a929e0









	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10a92a30
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TFrameRangeCondition condition(46, 46, 0), c.RemoveBoundFromWorld(c.m_HFFrontLDLeg); c.Coll_EnableOffensive(c.m_capsule_DleftTopHand, true); c.Coll_CapsuleScale(c.m_capsule_DleftTopHand, 1.5f, 1.5f); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm1, true);) // FUNCTION: SHH 0x10a92a50





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TFrameRangeCondition condition(47, 48, -1), ) // FUNCTION: SHH 0x10a92ae0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TFrameRangeCondition condition(49, 49, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_ARMIMPALE_IMPACT")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("leftTopHand_pullerMainEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER); c.FX_ScreenShake(0, 1.0f, 10.0f, 100.0f, 0.15f);) // FUNCTION: SHH 0x10a92b00





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TFrameRangeCondition condition(50, 52, -1), ) // FUNCTION: SHH 0x10a92c10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TFrameRangeCondition condition(53, 53, 0), c.AddBoundToWorld(c.m_HFFrontLDLeg); c.Coll_EnableOffensive(c.m_capsule_DleftTopHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftTopHand); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm1, false);) // FUNCTION: SHH 0x10a92c30





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x10a92cb0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_GroundAttack, char_script_Amnion) // FUNCTION: SHH 0x10a92cd0
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 40, 40, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_GroundAttack)
// First form: opens the ground pound with a left stomp, unhurt by attacks, then slams with the right arm.
short sq_idx_Amnion_HF_GroundPoundStarter;
SCRIPT_SEQUENCE(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, "Amnion_HF_GroundPoundStarter", sq_idx_Amnion_HF_GroundPoundStarter) // FUNCTION: SHH 0x10a92d10

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_GroundPoundStarter) // FUNCTION: SHH 0x10a92d60
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_LStomp";
	m_speed = 0.85f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_GroundPoundStarter) // FUNCTION: SHH 0x10a92db0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a93120
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a93140


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AddBoundToWorld(c.m_HFFrontLDLeg);) // FUNCTION: SHH 0x10a93180
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_HF_RArmImpale, 0, 10, false);) // FUNCTION: SHH 0x10a931c0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10a931f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(46, 46, 0), c.RemoveBoundFromWorld(c.m_HFFrontLDLeg); c.Coll_EnableOffensive(c.m_capsule_DleftTopHand, true); c.Coll_CapsuleScale(c.m_capsule_DleftTopHand, 1.5f, 1.5f); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm1, true);) // FUNCTION: SHH 0x10a93210





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(47, 48, -1), ) // FUNCTION: SHH 0x10a932a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(49, 49, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_ARMIMPALE_IMPACT")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("leftTopHand_pullerMainEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER); c.FX_ScreenShake(0, 1.0f, 10.0f, 100.0f, 0.2f);) // FUNCTION: SHH 0x10a932c0





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(50, 52, -1), ) // FUNCTION: SHH 0x10a933d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(53, 53, 0), c.AddBoundToWorld(c.m_HFFrontLDLeg); c.Coll_EnableOffensive(c.m_capsule_DleftTopHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftTopHand); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm1, false);) // FUNCTION: SHH 0x10a933f0





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(54, 78, -1), ) // FUNCTION: SHH 0x10a93470
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(79, 79, 0), c.FX_SpawnTransient(c.fxAmnHFClearOutDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnHFClearOutDust, TIDStringLiteral("leftTopHandEnd"), false, 0); c.FX_SendEvent(c.fxAmnHFClearOutDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a93490




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(80, -1, -1), ) // FUNCTION: SHH 0x10a93570
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion) // FUNCTION: SHH 0x10a93590
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 40, 40, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_GroundPoundStarter)
// First form: jumps and lands on its body, hitting all around it. It takes damage but is not pushed back.
short sq_idx_Amnion_HF_ClearOut;
SCRIPT_SEQUENCE(seq_Amnion_HF_ClearOut, char_script_Amnion, "Amnion_HF_ClearOut", sq_idx_Amnion_HF_ClearOut) // FUNCTION: SHH 0x10a935d0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_ClearOut) // FUNCTION: SHH 0x10a93620
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_JumpClearOut";
	m_speed = 0.8f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_ClearOut) // FUNCTION: SHH 0x10a93680
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a93b30
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 1.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a93b50



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a93b90



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a93bb0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(0, 53, -1), ) // FUNCTION: SHH 0x10a93be0





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(54, 54, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a93c00

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(55, 57, -1), ) // FUNCTION: SHH 0x10a93c30
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(58, 58, 0), c.RemoveCombatBoundFromWorld();) // FUNCTION: SHH 0x10a93c50

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(58, 60, -1), ) // FUNCTION: SHH 0x10a93c70
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(61, 61, 0), c.FX_SpawnTransient(c.fxAmnHFClearOutDust, TIDStringLiteral("IDS_FX_DUST_HUMAN_DODGE_ROLL")); c.FX_AttachBone(c.fxAmnHFClearOutDust, TIDStringLiteral("origin"), false, 0); c.FX_SendEvent(c.fxAmnHFClearOutDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a93c90



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(62, 98, -1), ) // FUNCTION: SHH 0x10a93d70
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(99, 99, 0), c.RemoveBoundFromWorld(c.m_HFFrontLDLeg); c.RemoveBoundFromWorld(c.m_HFFrontRDLeg); c.RemoveBoundFromWorld(c.m_HFMidLDLeg); c.RemoveBoundFromWorld(c.m_HFMidRDLeg); c.RemoveBoundFromWorld(c.m_HFBackLDLeg); c.RemoveBoundFromWorld(c.m_HFBackRDLeg); c.Coll_EnableOffensive(c.m_capsule_DupperChair, true); c.Coll_CapsuleScale(c.m_capsule_DupperChair, 6.0f, 6.0f);) // FUNCTION: SHH 0x10a93d90









	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(100, 101, -1), ) // FUNCTION: SHH 0x10a93e50
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(102, 102, 0), c.FX_SpawnTransient(c.fxAmnHFClearOutDust, TIDStringLiteral("IDS_FX_AMN_HF_BODYLANDIMPACT")); c.FX_AttachBone(c.fxAmnHFClearOutDust, TIDStringLiteral("origin"), false, 0); c.FX_SendEvent(c.fxAmnHFClearOutDust, PEM_TRIGGER); c.FX_ScreenShake(0, 1.0f, 20.0f, 150.0f, 0.1f); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10a93e70













	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(103, 119, -1), ) // FUNCTION: SHH 0x10a944d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(120, 120, 0), c.AddCombatBoundToWorld(); c.AddBoundToWorld(c.m_HFFrontLDLeg); c.AddBoundToWorld(c.m_HFFrontRDLeg); c.AddBoundToWorld(c.m_HFMidLDLeg); c.AddBoundToWorld(c.m_HFMidRDLeg); c.AddBoundToWorld(c.m_HFBackLDLeg); c.AddBoundToWorld(c.m_HFBackRDLeg); c.Coll_EnableOffensive(c.m_capsule_DupperChair, false); c.Coll_CapsuleScaleReset(c.m_capsule_DupperChair); c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a944f0












	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(121, 155, -1), ) // FUNCTION: SHH 0x10a945b0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_ClearOut, char_script_Amnion) // FUNCTION: SHH 0x10a945d0
	c.Melee_OfferPerfectDefense("DodgeRoll_B", 80, 80, 35);
































SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_ClearOut)
// Plays the first 45 frames of the body slam backward. It cannot hit, and attacks do not hurt it.
short sq_idx_Amnion_HF_ClearOutFake;
SCRIPT_SEQUENCE(seq_Amnion_HF_ClearOutFake, char_script_Amnion, "Amnion_HF_ClearOutFake", sq_idx_Amnion_HF_ClearOutFake) // FUNCTION: SHH 0x10a94610

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_ClearOutFake) // FUNCTION: SHH 0x10a94660
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_JumpClearOut";
	m_speed = 1.2f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_ClearOutFake) // FUNCTION: SHH 0x10a946a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOutFake, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a94780
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOutFake, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.bDisallowCombatCam = true;) // FUNCTION: SHH 0x10a947a0



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOutFake, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.bDisallowCombatCam = false;) // FUNCTION: SHH 0x10a947e0



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOutFake, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a94810


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOutFake, char_script_Amnion, TFrameRangeCondition condition(45, 0, -1), ) // FUNCTION: SHH 0x10a94840
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_ClearOutFake, char_script_Amnion) // FUNCTION: SHH 0x10a94860
	c.Melee_OfferPerfectDefense("DodgeRoll_B", 45, 45, 45);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_ClearOutFake)


// Second form: a swipe with the bottom left arm, which can hit between frames 32 and 53. At frame 58 the AI may
// follow it with a backhand from the same arm, with or without a turn of the body.
short sq_idx_Amnion_BF_LArmSwipe;
SCRIPT_SEQUENCE(seq_Amnion_BF_LArmSwipe, char_script_Amnion, "Amnion_BF_LArmSwipe", sq_idx_Amnion_BF_LArmSwipe) // FUNCTION: SHH 0x10a948a0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_LArmSwipe) // FUNCTION: SHH 0x10a948f0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_LArmSwipe";
	m_speed = 0.7f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_LArmSwipe) // FUNCTION: SHH 0x10a94950
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a94dc0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a94de0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(0, 18, -1), ) // FUNCTION: SHH 0x10a94e10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(19, 19, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a94e30

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(20, 31, -1), ) // FUNCTION: SHH 0x10a94f20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(32, 32, 0), c.Anim_SetSpeed(1.0f, 0); c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm1, true); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a94f40







	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(33, 46, -1), ) // FUNCTION: SHH 0x10a95080
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(47, 47, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a950a0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(48, 52, -1), ) // FUNCTION: SHH 0x10a95190
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(53, 53, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm1, false); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rleftTopHandEnd"));) // FUNCTION: SHH 0x10a951b0





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(54, 57, -1), ) // FUNCTION: SHH 0x10a952e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(58, 58, 0),
		c.AI_Blend(true, sq_idx_Amnion_BF_LBackHand, 0, 0, false, 24);
		c.AI_Blend(true, sq_idx_Amnion_BF_LBackHandTurn, 0, 0, false, 24);) // FUNCTION: SHH 0x10a95300
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(59, 86, -1), ) // FUNCTION: SHH 0x10a95350
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(87, 87, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a95370

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(88, -1, -1), ) // FUNCTION: SHH 0x10a95460
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_LArmSwipe, char_script_Amnion) // FUNCTION: SHH 0x10a95480
	c.Melee_OfferPerfectDefense("Dodge_R_Amn", 29, 29, 21);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_LArmSwipe)
// Second form: a swipe with the bottom right arm. At frame 54 the AI may follow it with a right backhand.
short sq_idx_Amnion_BF_RArmSwipe;
SCRIPT_SEQUENCE(seq_Amnion_BF_RArmSwipe, char_script_Amnion, "Amnion_BF_RArmSwipe", sq_idx_Amnion_BF_RArmSwipe) // FUNCTION: SHH 0x10a954c0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_RArmSwipe) // FUNCTION: SHH 0x10a95510
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_RArmSwipe";
	m_speed = 0.7f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_RArmSwipe) // FUNCTION: SHH 0x10a95570
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a95a90
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a95ab0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(0, 18, -1), ) // FUNCTION: SHH 0x10a95ae0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(19, 19, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a95b00

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(20, 30, -1), ) // FUNCTION: SHH 0x10a95bf0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(31, 31, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a95c10

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(32, 32, 0), c.Anim_SetSpeed(1.0f, 0); c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm1, true); c.Coll_CapsuleScale(c.m_capsule_DrightBottomHand, 2.0f, 2.0f);) // FUNCTION: SHH 0x10a95d00






	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(33, 40, -1), ) // FUNCTION: SHH 0x10a95d90
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(41, 41, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a95db0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(42, 50, -1), ) // FUNCTION: SHH 0x10a95ea0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(51, 51, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10a95ec0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(52, 52, 0), ) // FUNCTION: SHH 0x10a95fb0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(53, 53, 0), c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm1, false); c.Coll_CapsuleScaleReset(c.m_capsule_DrightBottomHand);) // FUNCTION: SHH 0x10a95fd0




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(54, 54, 0),
		c.AI_Blend(true, sq_idx_Amnion_BF_RBackHand, 0, 0, false, 24);
		c.AI_Blend(true, sq_idx_Amnion_BF_RBackHandTurn, 0, 0, false, 24);) // FUNCTION: SHH 0x10a96040
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(55, 84, -1), ) // FUNCTION: SHH 0x10a96090
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(85, 85, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a960b0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(86, -1, -1), ) // FUNCTION: SHH 0x10a961a0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_RArmSwipe, char_script_Amnion) // FUNCTION: SHH 0x10a961c0
	c.Melee_OfferPerfectDefense("Dodge_L_Amn", 29, 29, 21);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_RArmSwipe)
// Second form: backhand with the bottom left arm after the swipe. Most attacks then have to wait for 1.5 s.
short sq_idx_Amnion_BF_LBackHand;
SCRIPT_SEQUENCE(seq_Amnion_BF_LBackHand, char_script_Amnion, "Amnion_BF_LBackHand", sq_idx_Amnion_BF_LBackHand) // FUNCTION: SHH 0x10a96200

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_LBackHand) // FUNCTION: SHH 0x10a96250
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_BackHandL";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_LBackHand) // FUNCTION: SHH 0x10a962a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a96790
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5;) // FUNCTION: SHH 0x10a967b0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a967e0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(0, 32, -1), ) // FUNCTION: SHH 0x10a96810
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(33, 33, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm1, true); c.Coll_CapsuleScale(c.m_capsule_DleftBottomHand, 2.0f, 2.0f);) // FUNCTION: SHH 0x10a96830




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(34, 37, -1), ) // FUNCTION: SHH 0x10a968b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(38, 38, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a968d0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(39, 44, -1), ) // FUNCTION: SHH 0x10a969c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm1, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftBottomHand);) // FUNCTION: SHH 0x10a969e0




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(46, 46, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a96a50

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(47, 69, -1), ) // FUNCTION: SHH 0x10a96b40
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(70, 70, 0), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x10a96b60

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(71, 74, -1), ) // FUNCTION: SHH 0x10a96b90
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(75, 75, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a96bb0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(76, 98, -1), ) // FUNCTION: SHH 0x10a96ca0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(99, 99, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10a96cc0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(100, -1, -1), ) // FUNCTION: SHH 0x10a96db0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_LBackHand, char_script_Amnion) // FUNCTION: SHH 0x10a96dd0
	c.Melee_OfferPerfectDefense("Dodge_L_Amn", 30, 30, 21);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_LBackHand)
// Second form: left backhand with a turn of the body. It keeps turning toward the player after tick 57.
short sq_idx_Amnion_BF_LBackHandTurn;
SCRIPT_SEQUENCE(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, "Amnion_BF_LBackHandTurn", sq_idx_Amnion_BF_LBackHandTurn) // FUNCTION: SHH 0x10a96e10

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_LBackHandTurn) // FUNCTION: SHH 0x10a96e60
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_BackHandLTurn";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_LBackHandTurn) // FUNCTION: SHH 0x10a96eb0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a975e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5;) // FUNCTION: SHH 0x10a97600


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a97630


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(0, 30, -1), ) // FUNCTION: SHH 0x10a97660
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(31, 31, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10a97680

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(32, 33, -1), ) // FUNCTION: SHH 0x10a97770
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(34, 34, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm1, true); c.Coll_CapsuleScale(c.m_capsule_DleftBottomHand, 2.0f, 2.0f);) // FUNCTION: SHH 0x10a97790




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(35, 36, -1), ) // FUNCTION: SHH 0x10a97810
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(37, 37, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a97830

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(38, 41, -1), ) // FUNCTION: SHH 0x10a97920
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm1, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftBottomHand);) // FUNCTION: SHH 0x10a97940




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(43, 45, -1), ) // FUNCTION: SHH 0x10a979b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(46, 46, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a979d0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(47, 49, -1), ) // FUNCTION: SHH 0x10a97ac0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(50, 50, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10a97ae0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(51, 55, -1), ) // FUNCTION: SHH 0x10a97bd0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(56, 56, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10a97bf0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(57, 64, -1), ) // FUNCTION: SHH 0x10a97ce0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(65, 65, 0), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x10a97d00

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(66, 66, 0), ) // FUNCTION: SHH 0x10a97d30
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(67, 67, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a97d50

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(68, 79, -1), ) // FUNCTION: SHH 0x10a97e40
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(80, 80, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a97e60

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(81, -1, -1), ) // FUNCTION: SHH 0x10a97f50
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_LBackHandTurn, char_script_Amnion) // FUNCTION: SHH 0x10a97f70
	const int iTick = c.Anim_GetTick(0);
	if (iTick > 57)
		c.Rotate_FacePlayer(200.0f, 0, 0.0f);
	else if (iTick > 90)
		c.CancelHoming(0);
	c.Melee_OfferPerfectDefense("Dodge_L_Amn", 31, 31, 17);








SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_LBackHandTurn)
// Second form: backhand with the bottom right arm after the swipe. Most attacks then have to wait for 1.5 s.
short sq_idx_Amnion_BF_RBackHand;
SCRIPT_SEQUENCE(seq_Amnion_BF_RBackHand, char_script_Amnion, "Amnion_BF_RBackHand", sq_idx_Amnion_BF_RBackHand) // FUNCTION: SHH 0x10a97ff0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_RBackHand) // FUNCTION: SHH 0x10a98040
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_BackHandR";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_RBackHand) // FUNCTION: SHH 0x10a98090
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a98620
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5;) // FUNCTION: SHH 0x10a98640


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a98670


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(0, 32, -1), ) // FUNCTION: SHH 0x10a986a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(33, 33, 0), c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm1, true); c.Coll_CapsuleScale(c.m_capsule_DrightBottomHand, 2.0f, 2.0f);) // FUNCTION: SHH 0x10a986c0




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(34, 40, -1), ) // FUNCTION: SHH 0x10a98740
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(41, 41, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a98760

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(42, 44, -1), ) // FUNCTION: SHH 0x10a98850
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm1, false); c.Coll_CapsuleScaleReset(c.m_capsule_DrightBottomHand);) // FUNCTION: SHH 0x10a98870




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(46, 46, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10a988e0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(47, 48, -1), ) // FUNCTION: SHH 0x10a989d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(49, 49, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a989f0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(50, 69, -1), ) // FUNCTION: SHH 0x10a98ae0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(70, 70, 0), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x10a98b00

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(71, 74, -1), ) // FUNCTION: SHH 0x10a98b30
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(75, 75, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a98b50

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(76, 90, -1), ) // FUNCTION: SHH 0x10a98c40
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(91, 91, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10a98c60

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(92, -1, -1), ) // FUNCTION: SHH 0x10a98d50
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_RBackHand, char_script_Amnion) // FUNCTION: SHH 0x10a98d70
	c.Melee_OfferPerfectDefense("Dodge_R_Amn", 30, 30, 21);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_RBackHand)
// Second form: right backhand with a turn of the body. It keeps turning toward the player after tick 57.
short sq_idx_Amnion_BF_RBackHandTurn;
SCRIPT_SEQUENCE(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, "Amnion_BF_RBackHandTurn", sq_idx_Amnion_BF_RBackHandTurn) // FUNCTION: SHH 0x10a98db0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_RBackHandTurn) // FUNCTION: SHH 0x10a98e00
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_BackHandRTurn";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_RBackHandTurn) // FUNCTION: SHH 0x10a98e50
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a99430
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5;) // FUNCTION: SHH 0x10a99450


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a99480


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x10a994b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(30, 30, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10a994d0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(31, 31, 0), ) // FUNCTION: SHH 0x10a995c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(32, 32, 0), c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm1, true); c.Coll_CapsuleScale(c.m_capsule_DrightBottomHand, 2.0f, 2.0f);) // FUNCTION: SHH 0x10a995e0




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(33, 35, -1), ) // FUNCTION: SHH 0x10a99660
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(36, 36, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a99680

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(37, 41, -1), ) // FUNCTION: SHH 0x10a99770
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm1, false); c.Coll_CapsuleScaleReset(c.m_capsule_DrightBottomHand);) // FUNCTION: SHH 0x10a99790




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(43, 48, -1), ) // FUNCTION: SHH 0x10a99800
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(49, 49, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a99820

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(50, 56, -1), ) // FUNCTION: SHH 0x10a99910
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(57, 57, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10a99930

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(58, 64, -1), ) // FUNCTION: SHH 0x10a99a20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(65, 65, 0), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x10a99a40

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(66, 75, -1), ) // FUNCTION: SHH 0x10a99a70
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(77, 77, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a99a90

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(78, -1, -1), ) // FUNCTION: SHH 0x10a99b80
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_RBackHandTurn, char_script_Amnion) // FUNCTION: SHH 0x10a99ba0
	const int iTick = c.Anim_GetTick(0);
	if (iTick > 57)
		c.Rotate_FacePlayer(200.0f, 0, 0.0f);
	else if (iTick > 90)
		c.CancelHoming(0);
	c.Melee_OfferPerfectDefense("Dodge_R_Amn", 29, 29, 17);








SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_RBackHandTurn)
// Second form: a snap with the bottom left arm. Another light attack input leads on to the right arm.
short sq_idx_Amnion_BF_LArmSnap;
SCRIPT_SEQUENCE(seq_Amnion_BF_LArmSnap, char_script_Amnion, "Amnion_BF_LArmSnap", sq_idx_Amnion_BF_LArmSnap) // FUNCTION: SHH 0x10a99c20

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_LArmSnap) // FUNCTION: SHH 0x10a99c70
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_LSnap";
	m_speed = 0.35f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_LArmSnap) // FUNCTION: SHH 0x10a99cc0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a9a090
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a9a0b0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x10a9a0e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(11, 11, 0), c.Anim_SetSpeed(0.8f, 0);) // FUNCTION: SHH 0x10a9a100

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(12, 16, -1), ) // FUNCTION: SHH 0x10a9a130
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(17, 17, 0), c.Anim_SetSpeed(0.8f, 0); c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm2, true); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a9a150





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(18, 30, -1), ) // FUNCTION: SHH 0x10a9a280
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(31, 31, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm2, false);) // FUNCTION: SHH 0x10a9a2a0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(32, 41, -1), ) // FUNCTION: SHH 0x10a9a2e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(42, 42, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Amnion_BF_RArmSnap, 0, 10, false, 24);) // FUNCTION: SHH 0x10a9a300



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(43, 49, -1), ) // FUNCTION: SHH 0x10a9a340
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(50, 50, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a9a360

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10a9a450
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_LArmSnap, char_script_Amnion) // FUNCTION: SHH 0x10a9a470
	c.Melee_OfferPerfectDefense("Dodge_LR_Amn", 15, 15, 14);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_LArmSnap)
// Second form: a snap with the bottom right arm. Another light attack input leads on to the left arm.
short sq_idx_Amnion_BF_RArmSnap;
SCRIPT_SEQUENCE(seq_Amnion_BF_RArmSnap, char_script_Amnion, "Amnion_BF_RArmSnap", sq_idx_Amnion_BF_RArmSnap) // FUNCTION: SHH 0x10a9a4b0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_RArmSnap) // FUNCTION: SHH 0x10a9a500
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_RSnap";
	m_speed = 0.35f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_RArmSnap) // FUNCTION: SHH 0x10a9a550
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a9a9c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a9a9e0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x10a9aa10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(11, 11, 0), c.Anim_SetSpeed(0.8f, 0);) // FUNCTION: SHH 0x10a9aa30

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(12, 16, -1), ) // FUNCTION: SHH 0x10a9aa60
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(17, 17, 0), c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm2, true);) // FUNCTION: SHH 0x10a9aa80


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(18, 19, -1), ) // FUNCTION: SHH 0x10a9aac0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(20, 20, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a9aae0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(21, 30, -1), ) // FUNCTION: SHH 0x10a9abd0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(31, 31, 0), c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm2, false);) // FUNCTION: SHH 0x10a9abf0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(32, 41, -1), ) // FUNCTION: SHH 0x10a9ac30
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(42, 42, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Amnion_BF_LArmSnap, 0, 10, false, 24);) // FUNCTION: SHH 0x10a9ac50



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(43, 51, -1), ) // FUNCTION: SHH 0x10a9ac90
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(52, 52, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a9acb0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(53, -1, -1), ) // FUNCTION: SHH 0x10a9ada0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_RArmSnap, char_script_Amnion) // FUNCTION: SHH 0x10a9adc0
	c.Melee_OfferPerfectDefense("Dodge_LR_Amn", 15, 15, 14);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_RArmSnap)
// Second form: spits a spread of five acid projectiles every 0.2 s. Attacks do not hurt it meanwhile.
short sq_idx_Amnion_BF_AcidSpit;
SCRIPT_SEQUENCE(seq_Amnion_BF_AcidSpit, char_script_Amnion, "Amnion_BF_AcidSpit", sq_idx_Amnion_BF_AcidSpit) // FUNCTION: SHH 0x10a9ae00

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_AcidSpit) // FUNCTION: SHH 0x10a9ae50
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_AcidSpit";
	m_speed = 0.4f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_AcidSpit) // FUNCTION: SHH 0x10a9aea0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a9b3b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bFirstAcidProjFired = false;
		c.AddBoundToWorld(c.m_OriginBound);

		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a9b3d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bAllowAcidProjectile = false;
		c.RemoveBoundFromWorld(c.m_OriginBound);

		c.ClearImmunity(0);) // FUNCTION: SHH 0x10a9b430
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a9b470


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(0, 18, -1), ) // FUNCTION: SHH 0x10a9b4a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(19, 19, 0), c.RemoveCombatBoundFromWorld();) // FUNCTION: SHH 0x10a9b4c0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(20, 29, -1), ) // FUNCTION: SHH 0x10a9b4e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(30, 30, 0), c.Anim_SetSpeed(0.5f, 0); c.FX_SpawnTransient(c.fxAmnHFAcid, TIDStringLiteral("IDS_FX_AMN_BF_ACID")); c.FX_AttachBone(c.fxAmnHFAcid, TIDStringLiteral("ambilicalUpper9"), false, 0); c.FX_SendEvent(c.fxAmnHFAcid, PEM_TRIGGER);) // FUNCTION: SHH 0x10a9b500





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(31, 55, -1), ) // FUNCTION: SHH 0x10a9b5f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(45, 47, -1), ) // FUNCTION: SHH 0x10a9b610
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(48, 48, 0), c.bAllowAcidProjectile = true; c.rAcidSpitTimer = TGO::GetTotalElapsedGameTime();) // FUNCTION: SHH 0x10a9b630


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(49, 55, -1), ) // FUNCTION: SHH 0x10a9b660
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(45, 55, -1), ) // FUNCTION: SHH 0x10a9b680
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(45, 57, -1), ) // FUNCTION: SHH 0x10a9b6a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(58, 58, 0), c.AddCombatBoundToWorld();) // FUNCTION: SHH 0x10a9b6c0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(59, 67, -1), ) // FUNCTION: SHH 0x10a9b6e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(68, 68, 0),
		c.CurSequence_SetCategory(41, false, -1);
		c.CurSequence_SetCategory(65, true, -1);) // FUNCTION: SHH 0x10a9b700
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(69, -1, -1), ) // FUNCTION: SHH 0x10a9b740
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_AcidSpit, char_script_Amnion) // FUNCTION: SHH 0x10a9b760
	float time = TGO::GetTotalElapsedGameTime();
	if (c.bAllowAcidProjectile && time > c.rAcidSpitTimer)
	{
		c.rAcidSpitTimer = time + 0.2f;
		int iProjType = 10;
		if (!c.bFirstAcidProjFired)
		{
			iProjType = 7;
			c.bFirstAcidProjFired = true;
		}
		int i = c.giRandom(-25, 25);
		c.Projectile(iProjType, TProjectileInfo(TIDString("ambilicalUpper9"), 0.0f, (float)(i * 2) + -200.0f, 25.0f), TProjectileInfo(0.0f, -66.0f), 0);
		i = c.giRandom(-25, 25);
		c.Projectile(iProjType, TProjectileInfo(TIDString("ambilicalUpper9"), 25.0f, (float)(i * 2) + -200.0f, 25.0f), TProjectileInfo(33.0f, -66.0f), 0);
		i = c.giRandom(-25, 25);
		c.Projectile(iProjType, TProjectileInfo(TIDString("ambilicalUpper9"), -25.0f, (float)(i * 2) + -200.0f, 25.0f), TProjectileInfo(-33.0f, -66.0f), 0);
		i = c.giRandom(0, 25);
		c.Projectile(iProjType, TProjectileInfo(TIDString("ambilicalUpper9"), 0.0f, (float)i + -250.0f, 37.5f), TProjectileInfo(0.0f, -50.0f), 0);
		i = c.giRandom(0, 25);
		c.Projectile(iProjType, TProjectileInfo(TIDString("ambilicalUpper9"), 0.0f, (float)(-150.0 - i), 18.75f), TProjectileInfo(0.0f, -80.0f), 0);
	}
	if (c.Target_IsSqCat(_sqcat_stalk, -1))
	{
		c.AddBoundToWorld(c.m_OriginBound);
	}
	else
	{
		c.RemoveBoundFromWorld(c.m_OriginBound);
	}








SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_AcidSpit)
// Second form: plays the two-arm close animation only. No arm can hit, and normal behavior follows.
short sq_idx_Amnion_BF_TwoArmClose;
SCRIPT_SEQUENCE(seq_Amnion_BF_TwoArmClose, char_script_Amnion, "Amnion_BF_TwoArmClose", sq_idx_Amnion_BF_TwoArmClose) // FUNCTION: SHH 0x10a9bf60

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TwoArmClose) // FUNCTION: SHH 0x10a9bfb0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmClose";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TwoArmClose) // FUNCTION: SHH 0x10a9bff0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmClose, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a9c090
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmClose, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a9c0b0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmClose, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a9c0e0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TwoArmClose, char_script_Amnion) // FUNCTION: SHH 0x10a9c100

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TwoArmClose)
// Second form: smashes both bottom arms into the ground, unhurt by attacks. The arms then stay stuck.
short sq_idx_Amnion_BF_TwoArmSmash;
SCRIPT_SEQUENCE(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, "Amnion_BF_TwoArmSmash", sq_idx_Amnion_BF_TwoArmSmash) // FUNCTION: SHH 0x10a9c130

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TwoArmSmash) // FUNCTION: SHH 0x10a9c180
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmSmash";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TwoArmSmash) // FUNCTION: SHH 0x10a9c1e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a9c550
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);

		c.bDoBFSmashOnly = false;) // FUNCTION: SHH 0x10a9c570
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a9c5b0



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.rStartStunTime = TGO::GetTotalElapsedGameTime(); c.Blend(sq_idx_Amnion_BF_TwoArmsStuck, 0, 10, false); c.bBFImpaleHit = false; c.rBFStuckMinHealth = c.Health_GetPoints() - 100.0;) // FUNCTION: SHH 0x10a9c5d0














	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(0, 24, -1), ) // FUNCTION: SHH 0x10a9c630
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(25, 25, 0), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x10a9c650

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(26, 43, -1), ) // FUNCTION: SHH 0x10a9c680
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(44, 44, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, true); c.Coll_CapsuleScale(c.m_capsule_DleftBottomHand, 3.0f, 3.0f); c.Coll_CapsuleScale(c.m_capsule_DrightBottomHand, 3.0f, 3.0f);) // FUNCTION: SHH 0x10a9c6a0




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(45, 45, 0), c.FX_ScreenShake(0, 1.0f, 20.0f, 100.0f, 0.2f); c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("leftBottomHand_pullerMain4"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER); c.FX_CreateDecal("AmnionDecal", TAttachmentInfo(c.GetMyID(), TIDString("leftBottomHand_pullerMain4"), 0.0f, 0.0f, 19.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x10a9c730







	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(46, 47, -1), ) // FUNCTION: SHH 0x10a9c9e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(48, 48, 0), c.FX_ScreenShake(0, 1.0f, 20.0f, 100.0f, 0.2f); c.FX_SpawnTransient(c.fxAmnHFClearOutDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnHFClearOutDust, TIDStringLiteral("rightBottomHand_pullerMain4"), false, 0); c.FX_SendEvent(c.fxAmnHFClearOutDust, PEM_TRIGGER); c.FX_CreateDecal("AmnionDecal", TAttachmentInfo(c.GetMyID(), TIDString("rightBottomHand_pullerMain4"), 0.0f, 0.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x10a9ca00








	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(49, 49, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftBottomHand); c.Coll_CapsuleScaleReset(c.m_capsule_DrightBottomHand);) // FUNCTION: SHH 0x10a9ccb0




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(50, -1, -1), ) // FUNCTION: SHH 0x10a9cd20
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TwoArmSmash, char_script_Amnion) // FUNCTION: SHH 0x10a9cd40
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 31, 31, 18);
	int t = c.Anim_GetTick(0);
	if (t < 27)
	{
		c.Rotate_FacePlayer(200.0f, 0, 0.0f);
	}
	else
	{
		c.CancelHoming(0);
	}




SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TwoArmSmash)
// The 'ground' version of the two-arm smash. Attacks can hurt the Amnion here, unlike in the other version.
short sq_idx_Amnion_BF_GroundTwoArmSmash;
SCRIPT_SEQUENCE(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, "Amnion_BF_GroundTwoArmSmash", sq_idx_Amnion_BF_GroundTwoArmSmash) // FUNCTION: SHH 0x10a9cdc0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_GroundTwoArmSmash) // FUNCTION: SHH 0x10a9ce10
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmSmash";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_GroundTwoArmSmash) // FUNCTION: SHH 0x10a9ce70
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a9d1a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.rStartStunTime = TGO::GetTotalElapsedGameTime(); c.Blend(sq_idx_Amnion_BF_TwoArmsStuck, 0, 10, false); c.bBFImpaleHit = false; c.rBFStuckMinHealth = c.Health_GetPoints() - 100.0;) // FUNCTION: SHH 0x10a9d1c0






	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(0, 24, -1), ) // FUNCTION: SHH 0x10a9d220
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(25, 25, 0), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x10a9d240

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(26, 43, -1), ) // FUNCTION: SHH 0x10a9d270
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(44, 44, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, true); c.Coll_CapsuleScale(c.m_capsule_DleftBottomHand, 3.0f, 3.0f); c.Coll_CapsuleScale(c.m_capsule_DrightBottomHand, 3.0f, 3.0f);) // FUNCTION: SHH 0x10a9d290




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(45, 45, 0), c.FX_ScreenShake(0, 1.0f, 20.0f, 100.0f, 0.2f); c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("leftBottomHand_pullerMain4"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER); c.FX_CreateDecal("AmnionDecal", TAttachmentInfo(c.GetMyID(), TIDString("leftBottomHand_pullerMain4"), 0.0f, 0.0f, 19.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x10a9d320







	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(46, 47, -1), ) // FUNCTION: SHH 0x10a9d5d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(48, 48, 0), c.FX_ScreenShake(0, 1.0f, 20.0f, 100.0f, 0.2f); c.FX_SpawnTransient(c.fxAmnHFClearOutDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnHFClearOutDust, TIDStringLiteral("rightBottomHand_pullerMain4"), false, 0); c.FX_SendEvent(c.fxAmnHFClearOutDust, PEM_TRIGGER); c.FX_CreateDecal("AmnionDecal", TAttachmentInfo(c.GetMyID(), TIDString("rightBottomHand_pullerMain4"), 0.0f, 0.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x10a9d5f0








	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(49, 49, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftBottomHand); c.Coll_CapsuleScaleReset(c.m_capsule_DrightBottomHand);) // FUNCTION: SHH 0x10a9d8a0




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(50, -1, -1), ) // FUNCTION: SHH 0x10a9d910
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion) // FUNCTION: SHH 0x10a9d930
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 31, 31, 18);
	int t = c.Anim_GetTick(0);
	if (t < 27)
	{
		c.Rotate_FacePlayer(200.0f, 0, 0.0f);
	}
	else
	{
		c.CancelHoming(0);
	}




SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_GroundTwoArmSmash)
