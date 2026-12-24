// SHV_Asphyxia_SeqGrapple.cpp
#include "SHV_AsphyxiaCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"





// Tries to grab the player with both forearms and offers him a roll to the left. If nothing is caught, the
// Asphyxia falls down with a splash of blood and takes full damage from then on.
short sq_idx_Asph_Grab_Attempt;
SCRIPT_SEQUENCE(seq_Asph_Grab_Attempt, char_script_Asphyxia, "Asph_Grab_Attempt", sq_idx_Asph_Grab_Attempt) // FUNCTION: SHH 0x10a802d0

SCRIPT_SEQUENCE_INIT(seq_Asph_Grab_Attempt) // FUNCTION: SHH 0x10a80320
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Asph_Grab_Attempt";

SCRIPT_SEQUENCE_EVENTS(seq_Asph_Grab_Attempt) // FUNCTION: SHH 0x10a80350
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a80620
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(5, 0.5f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a80640

	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a80680


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Coll_EnableOffensive(c.m_capsule_DrightForearm_A, false); c.Coll_EnableOffensive(c.m_capsule_DleftForearm_A, false); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DleftForearm_A, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a806b0






	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TFrameRangeCondition condition(0, 53, -1), ) // FUNCTION: SHH 0x10a80740
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TFrameRangeCondition condition(54, 54, 0), c.Coll_EnableOffensive(c.m_capsule_DrightForearm_A, true); c.Coll_EnableOffensive(c.m_capsule_DleftForearm_A, true); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DleftForearm_A, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a80760



	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TFrameRangeCondition condition(55, 57, -1), ) // FUNCTION: SHH 0x10a807e0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TFrameRangeCondition condition(58, 58, 0), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10a80800


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TFrameRangeCondition condition(59, 60, -1), ) // FUNCTION: SHH 0x10a80830
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TFrameRangeCondition condition(61, 61, 0), c.Coll_EnableOffensive(c.m_capsule_DrightForearm_A, false); c.Coll_EnableOffensive(c.m_capsule_DleftForearm_A, false); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DleftForearm_A, 1.0f, 1.0f); c.FX_SpawnTransient(c.fxAsphAttackEvent, TIDStringLiteral("IDS_FX_ASPHYXIA_BODYFALL")); c.FX_AttachBone(c.fxAsphAttackEvent, TIDStringLiteral("jaw"), false, 0); c.FX_SetOffset(c.fxAsphAttackEvent, 0.0f, -15.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxAsphAttackEvent, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("jaw"), 0.0f, 0.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f); c.ClearImmunity(0);) // FUNCTION: SHH 0x10a80850







	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TFrameRangeCondition condition(62, -1, -1), ) // FUNCTION: SHH 0x10a80ba0
SCRIPT_SEQUENCE_TICK(seq_Asph_Grab_Attempt, char_script_Asphyxia) // FUNCTION: SHH 0x10a80bc0
	c.Melee_OfferPerfectDefense("DodgeRoll_L", 35, 45, 10);

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Grab_Attempt)

// First part of the grab: holds the player, shows the button prompt and plays the struggle camera. The player's
// own sequence moves both on to the second part.
short sq_idx_GA_Asph_Grapple;
SCRIPT_SEQUENCE(seq_GA_Asph_Grapple, char_script_Asphyxia, "GA_Asph_Grapple", sq_idx_GA_Asph_Grapple) // FUNCTION: SHH 0x10a80c00
SCRIPT_SEQUENCE_INIT(seq_GA_Asph_Grapple) // FUNCTION: SHH 0x10a80c50
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_Asph_Strug";

SCRIPT_SEQUENCE_EVENTS(seq_GA_Asph_Grapple) // FUNCTION: SHH 0x10a80c80
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Grapple, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a80d40
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Grapple, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false); c.DisplayButtonPressPrompt(true, -1); c.nLastCameraPath = c.AnimCam_RandomPlay(c.CAM_Asph_Strug, 0.0f, 0.0f, false, ITP_NONE, false);) // FUNCTION: SHH 0x10a80d60



	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Grapple, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10a80dc0

	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Grapple, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a80de0
SCRIPT_SEQUENCE_TICK(seq_GA_Asph_Grapple, char_script_Asphyxia) // FUNCTION: SHH 0x10a80e00

SCRIPT_SEQUENCE_INSTANCE(seq_GA_Asph_Grapple)

// Second part of the grab, with its own camera. When it ends, the player's sequence counts the button presses:
// more than 7 win the struggle.
short sq_idx_GA_Asph_GrappleP2;
SCRIPT_SEQUENCE(seq_GA_Asph_GrappleP2, char_script_Asphyxia, "GA_Asph_GrappleP2", sq_idx_GA_Asph_GrappleP2) // FUNCTION: SHH 0x10a80e30
SCRIPT_SEQUENCE_INIT(seq_GA_Asph_GrappleP2) // FUNCTION: SHH 0x10a80e80
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_Asph_Strug_P2";

SCRIPT_SEQUENCE_EVENTS(seq_GA_Asph_GrappleP2) // FUNCTION: SHH 0x10a80eb0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_GrappleP2, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a80f70
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_GrappleP2, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.nLastCameraPath = c.AnimCam_RandomPlay(c.CAM_Asph_StrugP2, 0.0f, 0.0f, false, ITP_NONE, false);) // FUNCTION: SHH 0x10a80f90









	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_GrappleP2, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10a80fe0

	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_GrappleP2, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a81000
SCRIPT_SEQUENCE_TICK(seq_GA_Asph_GrappleP2, char_script_Asphyxia) // FUNCTION: SHH 0x10a81020

SCRIPT_SEQUENCE_INSTANCE(seq_GA_Asph_GrappleP2)

// The player has lost the struggle: hides the button prompt, plays the face-hug effect at the jaw, and lets go
// of the player at the end.
short sq_idx_GA_Asph_Strug_Lose;
SCRIPT_SEQUENCE(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, "GA_Asph_Strug_Lose", sq_idx_GA_Asph_Strug_Lose) // FUNCTION: SHH 0x10a81050
SCRIPT_SEQUENCE_INIT(seq_GA_Asph_Strug_Lose) // FUNCTION: SHH 0x10a810a0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_Asph_Strug_Lose";

SCRIPT_SEQUENCE_EVENTS(seq_GA_Asph_Strug_Lose) // FUNCTION: SHH 0x10a810d0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a812e0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); c.nLastCameraPath = c.AnimCam_PreferLastPath(c.CAM_Asph_Strug_Lose, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_NONE, false);) // FUNCTION: SHH 0x10a81300









	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a81360
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, TFrameRangeCondition condition(0, 41, -1), ) // FUNCTION: SHH 0x10a81390
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, TFrameRangeCondition condition(42, 42, 0), c.FX_SpawnTransient(c.fxAsphAttackEvent, TIDStringLiteral("IDS_FX_ASPHYXIA_FACEHUG")); c.FX_AttachBone(c.fxAsphAttackEvent, TIDStringLiteral("jaw"), false, 0); c.FX_SendEvent(c.fxAsphAttackEvent, PEM_TRIGGER);) // FUNCTION: SHH 0x10a813b0

	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, TFrameRangeCondition condition(43, 179, -1), ) // FUNCTION: SHH 0x10a81490
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, TFrameRangeCondition condition(180, 180, 0), c.FX_SendEvent(c.fxAsphAttackEvent, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10a814b0

	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, TFrameRangeCondition condition(181, -1, -1), ) // FUNCTION: SHH 0x10a814e0
SCRIPT_SEQUENCE_TICK(seq_GA_Asph_Strug_Lose, char_script_Asphyxia) // FUNCTION: SHH 0x10a81500

SCRIPT_SEQUENCE_INSTANCE(seq_GA_Asph_Strug_Lose)


// The player has won the struggle: the Asphyxia is wounded in the breast, lets go of him and taunts.
short sq_idx_GA_Asph_Strug_Win;
SCRIPT_SEQUENCE(seq_GA_Asph_Strug_Win, char_script_Asphyxia, "GA_Asph_Strug_Win", sq_idx_GA_Asph_Strug_Win) // FUNCTION: SHH 0x10a81530
SCRIPT_SEQUENCE_INIT(seq_GA_Asph_Strug_Win) // FUNCTION: SHH 0x10a81580
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_Asph_Strug_Win";

SCRIPT_SEQUENCE_EVENTS(seq_GA_Asph_Strug_Win) // FUNCTION: SHH 0x10a815b0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Win, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a81710
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Win, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); c.nLastCameraPath = c.AnimCam_PreferLastPath(c.CAM_Asph_Strug_Win, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_NONE, false);) // FUNCTION: SHH 0x10a81730









	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Win, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.AnimCam_Stop();
		c.Grapple_Release();

		c.Blend(sq_idx_Asph_Taunt2, 10, 0, false);) // FUNCTION: SHH 0x10a81790
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Win, char_script_Asphyxia, TFrameRangeCondition condition(0, 18, -1), ) // FUNCTION: SHH 0x10a817d0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Win, char_script_Asphyxia, TFrameRangeCondition condition(19, 19, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("PipeBlood"), TIDStringLiteral("leftBreast_A"));) // FUNCTION: SHH 0x10a817f0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Win, char_script_Asphyxia, TFrameRangeCondition condition(20, -1, -1), ) // FUNCTION: SHH 0x10a818e0
SCRIPT_SEQUENCE_TICK(seq_GA_Asph_Strug_Win, char_script_Asphyxia) // FUNCTION: SHH 0x10a81900

SCRIPT_SEQUENCE_INSTANCE(seq_GA_Asph_Strug_Win)
