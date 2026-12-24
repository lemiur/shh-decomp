// SHV_Human_ReactionsKnockDowns.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"



// Heavy hit high from the front: the character falls on his back and goes on to OnBack_Idle, or to OnBack_Death
// if he is dead. A button press timed for frames 41 to 51 gives a handspring instead, but not if the player
// already pressed one just before frame 36. The death of Curtis gets its own sounds and an animated camera.
short sq_idx_R4_Hit_High_Front;
SCRIPT_SEQUENCE(seq_R4_Hit_High_Front, char_script_Human, "R4_Hit_High_Front", sq_idx_R4_Hit_High_Front) // FUNCTION: SHH 0x10b9fe90

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_High_Front) // FUNCTION: SHH 0x10b9fee0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_HighFU";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_High_Front) // FUNCTION: SHH 0x10b9ff30
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba0340
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.GetCharacterClass(0) == 5) { c.Reticule_Disable(); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.bGetUp_InputInvalid = false; c.rGetUp_AnimSpeed = c.Anim_GetSpeed(0); c.SnapFriction();) // FUNCTION: SHH 0x10ba0360












	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Reticule_Enable();
		c.bDoNotSetDeathAnimation = false;

		c.Phys_DisableMomentum(); c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba0420
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba0460


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10ba0490
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(1, 1, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { c.CharEventManager_OverrideSequence("Curtis_Slow_Death_Fall", 0); }) // FUNCTION: SHH 0x10ba04b0





	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(2, 8, -1), ) // FUNCTION: SHH 0x10ba0500
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(9, 9, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { c.bDoNotPlayDeathDialog = true; int iCameraPath = 1; if (c.Target_Distance(-1, 0.0f, 0.0f, 0.0f) >= 130.0) { iCameraPath = 2; } c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ALX_R4_High_Front_CAM, iCameraPath, 0.0f, 0.0f, false, ITP_NONE, false); }) // FUNCTION: SHH 0x10ba0520












	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(10, 28, -1), ) // FUNCTION: SHH 0x10ba05d0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(29, 29, 0), c.GroundEffect(TString("bind_root"), true, 4); c.SetSqCat(14, true);) // FUNCTION: SHH 0x10ba05f0



	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(30, 35, -1), ) // FUNCTION: SHH 0x10ba0640
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(36, 36, 0), if (c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; }) // FUNCTION: SHH 0x10ba0660


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(37, 40, -1), ) // FUNCTION: SHH 0x10ba0730
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(41, 51, -1), if (!c.bGetUp_InputInvalid && (c.Player_Controlled() && (c.gbCommand_WasOn(34, 15, 0, 2) || c.gbCommand_WasOn(6, 15, 0, 2) || c.gbCommand_WasOn(5, 15, 0, 2) || c.gbCommand_WasOn(4, 15, 0, 2) || c.gbCommand_WasOn(24, 15, 0, 2) || c.gbCommand_WasOn(63, 15, 0, 2) || c.gbCommand_WasOn(7, 15, 0, 2)))) { if (c.Health_GetPoints() > 0.0f) { c.Blend(sq_idx_OnBack_GetUp_Handspring, 0, 10, false); } }) // FUNCTION: SHH 0x10ba0750


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(52, -1, -1), if (c.Health_GetPoints() > 0.0) { c.Melee_HandleGetUpSpeed(); } else { if (c.Sequence_GetTick(0) >= 53) { c.bDoNotSetDeathAnimation = false; c.Blend(sq_idx_OnBack_Death, 0, 10, false); } }) // FUNCTION: SHH 0x10ba0860







SCRIPT_SEQUENCE_TICK(seq_R4_Hit_High_Front, char_script_Human) // FUNCTION: SHH 0x10ba08c0

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_High_Front)

// Heavy hit high from behind: the character falls on his face and goes on to OnFront_Idle, or to OnFront_Death
// if he is dead. The handspring window is frames 52 to 62, and it is lost if the player already pressed a
// button just before frame 38.
short sq_idx_R4_Hit_High_Back;
SCRIPT_SEQUENCE(seq_R4_Hit_High_Back, char_script_Human, "R4_Hit_High_Back", sq_idx_R4_Hit_High_Back) // FUNCTION: SHH 0x10ba08f0

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_High_Back) // FUNCTION: SHH 0x10ba0940
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_HighB";

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_High_Back) // FUNCTION: SHH 0x10ba0980
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba0e30
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.GetCharacterClass(0) == 5) { c.Reticule_Disable(); } if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.SnapFriction();) // FUNCTION: SHH 0x10ba0e50










	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Reticule_Enable();
		c.bDoNotSetDeathAnimation = false;

		c.Phys_DisableMomentum(); c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba0ef0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnFront_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba0f30


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10ba0f60
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(1, 1, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { c.CharEventManager_OverrideSequence("Curtis_Slow_Death_Fall", 0); }) // FUNCTION: SHH 0x10ba0f80




	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(2, 8, -1), ) // FUNCTION: SHH 0x10ba0fd0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(9, 9, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { c.bDoNotPlayDeathDialog = true; c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ALX_R4_High_Front_CAM, 1, 0.0f, 0.0f, false, ITP_NONE, false); }) // FUNCTION: SHH 0x10ba0ff0







	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(10, 34, -1), ) // FUNCTION: SHH 0x10ba1060
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.SetSqCat(17, true);) // FUNCTION: SHH 0x10ba1080

	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(36, 37, -1), ) // FUNCTION: SHH 0x10ba10b0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(38, 38, 0), if (c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; }) // FUNCTION: SHH 0x10ba10d0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(39, 41, -1), ) // FUNCTION: SHH 0x10ba11a0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(42, 42, 0), c.GroundEffect(TString("bind_root"), true, 4);) // FUNCTION: SHH 0x10ba11c0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(43, 51, -1), ) // FUNCTION: SHH 0x10ba1200
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(52, 62, -1), if (!c.bGetUp_InputInvalid && (c.Player_Controlled() && (c.gbCommand_WasOn(34, 15, 0, 2) || c.gbCommand_WasOn(6, 15, 0, 2) || c.gbCommand_WasOn(5, 15, 0, 2) || c.gbCommand_WasOn(4, 15, 0, 2) || c.gbCommand_WasOn(24, 15, 0, 2) || c.gbCommand_WasOn(63, 15, 0, 2) || c.gbCommand_WasOn(7, 15, 0, 2)))) { if (c.Health_GetPoints() > 0.0f) { c.Blend(sq_idx_OnFront_GetUp_Handspring, 0, 10, false); } }) // FUNCTION: SHH 0x10ba1220


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(62, -1, -1), if (c.Health_GetPoints() > 0.0) { c.Melee_HandleGetUpSpeed(); } else { if (c.Sequence_GetTick(0) >= 73) { c.bDoNotSetDeathAnimation = false; c.Blend(sq_idx_OnFront_Death, 0, 10, false); } }) // FUNCTION: SHH 0x10ba1330







SCRIPT_SEQUENCE_TICK(seq_R4_Hit_High_Back, char_script_Human) // FUNCTION: SHH 0x10ba1390

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_High_Back)

// Heavy hit in the middle from the front: the character falls on his back and goes on to OnBack_Idle, or
// OnBack_Death if he is dead. The handspring window is frames 81 to 91.
short sq_idx_R4_Hit_Mid_Front;
SCRIPT_SEQUENCE(seq_R4_Hit_Mid_Front, char_script_Human, "R4_Hit_Mid_Front", sq_idx_R4_Hit_Mid_Front) // FUNCTION: SHH 0x10ba13c0

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_Mid_Front) // FUNCTION: SHH 0x10ba1410
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_Mid_Front";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_Mid_Front) // FUNCTION: SHH 0x10ba1460
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba1730
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.bGetUp_InputInvalid = false; c.rGetUp_AnimSpeed = c.Anim_GetSpeed(0); c.SnapFriction();) // FUNCTION: SHH 0x10ba1750












	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();

		c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba1800
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba1840


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(0, 20, -1), ) // FUNCTION: SHH 0x10ba1870
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(21, 21, 0), c.SetSqCat(14, true);) // FUNCTION: SHH 0x10ba1890


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(22, 27, -1), ) // FUNCTION: SHH 0x10ba18c0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(28, 28, 0), if (c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; } c.GroundEffect(TString("bind_root"), true, 4);) // FUNCTION: SHH 0x10ba18e0




	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(29, 80, -1), ) // FUNCTION: SHH 0x10ba19d0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(81, 91, -1), if (!c.bGetUp_InputInvalid && (c.Player_Controlled() && (c.gbCommand_WasOn(34, 15, 0, 2) || c.gbCommand_WasOn(6, 15, 0, 2) || c.gbCommand_WasOn(5, 15, 0, 2) || c.gbCommand_WasOn(4, 15, 0, 2) || c.gbCommand_WasOn(24, 15, 0, 2) || c.gbCommand_WasOn(63, 15, 0, 2) || c.gbCommand_WasOn(7, 15, 0, 2)))) { if (c.Health_GetPoints() > 0.0f) { c.Blend(sq_idx_OnBack_GetUp_Handspring, 0, 10, false); } }) // FUNCTION: SHH 0x10ba19f0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(92, -1, -1), if (c.Health_GetPoints() > 0.0) { c.Melee_HandleGetUpSpeed(); } else { if (c.Sequence_GetTick(0) >= 93) { c.bDoNotSetDeathAnimation = false; c.Blend(sq_idx_OnBack_Death, 0, 10, false); } }) // FUNCTION: SHH 0x10ba1b00







SCRIPT_SEQUENCE_TICK(seq_R4_Hit_Mid_Front, char_script_Human) // FUNCTION: SHH 0x10ba1b60

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_Mid_Front)


// Heavy hit low from the front: the character falls on his face and goes on to OnFront_Idle, or to
// OnFront_Death if he is dead. The handspring window is frames 51 to 61.
short sq_idx_R4_Hit_Low_Front;
SCRIPT_SEQUENCE(seq_R4_Hit_Low_Front, char_script_Human, "R4_Hit_Low_Front", sq_idx_R4_Hit_Low_Front) // FUNCTION: SHH 0x10ba1b90

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_Low_Front) // FUNCTION: SHH 0x10ba1be0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_Low_Front";

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_Low_Front) // FUNCTION: SHH 0x10ba1c20
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba1ef0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.SnapFriction();) // FUNCTION: SHH 0x10ba1f10










	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();

		c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba1fa0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnFront_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba1fe0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(0, 36, -1), ) // FUNCTION: SHH 0x10ba2010
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(37, 37, 0), if (c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; }) // FUNCTION: SHH 0x10ba2030


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(38, 40, -1), ) // FUNCTION: SHH 0x10ba2100
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(41, 41, 0), c.GroundEffect(TString("bind_root"), true, 4);) // FUNCTION: SHH 0x10ba2120


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(42, 50, -1), ) // FUNCTION: SHH 0x10ba2160
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(51, 61, -1), if (!c.bGetUp_InputInvalid && (c.Player_Controlled() && (c.gbCommand_WasOn(34, 15, 0, 2) || c.gbCommand_WasOn(6, 15, 0, 2) || c.gbCommand_WasOn(5, 15, 0, 2) || c.gbCommand_WasOn(4, 15, 0, 2) || c.gbCommand_WasOn(24, 15, 0, 2) || c.gbCommand_WasOn(63, 15, 0, 2) || c.gbCommand_WasOn(7, 15, 0, 2)))) { if (c.Health_GetPoints() > 0.0f) { c.Blend(sq_idx_OnFront_GetUp_Handspring, 0, 10, false); } }) // FUNCTION: SHH 0x10ba2180


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(62, -1, -1), if (c.Health_GetPoints() > 0.0) { c.Melee_HandleGetUpSpeed(); } else { if (c.Sequence_GetTick(0) >= 73) { c.bDoNotSetDeathAnimation = false; c.Blend(sq_idx_OnFront_Death, 0, 10, false); } }) // FUNCTION: SHH 0x10ba2290








SCRIPT_SEQUENCE_TICK(seq_R4_Hit_Low_Front, char_script_Human) // FUNCTION: SHH 0x10ba22f0

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_Low_Front)

// Heavy hit low from behind: the character falls on his back and goes on to OnBack_Idle, or OnBack_Death if he
// is dead. The handspring window is frames 48 to 58; the handspring then starts at its frame 25.
short sq_idx_R4_Hit_Low_Back;
SCRIPT_SEQUENCE(seq_R4_Hit_Low_Back, char_script_Human, "R4_Hit_Low_Back", sq_idx_R4_Hit_Low_Back) // FUNCTION: SHH 0x10ba2320

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_Low_Back) // FUNCTION: SHH 0x10ba2370
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_Low_Back";

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_Low_Back) // FUNCTION: SHH 0x10ba23b0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba2680
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.SnapFriction();) // FUNCTION: SHH 0x10ba26a0









	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();

		c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba2730
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba2770


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(0, 33, -1), ) // FUNCTION: SHH 0x10ba27a0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(34, 34, 0), if (c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; }) // FUNCTION: SHH 0x10ba27c0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(35, 37, -1), ) // FUNCTION: SHH 0x10ba2890
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(38, 38, 0), c.GroundEffect(TString("bind_root"), true, 4);) // FUNCTION: SHH 0x10ba28b0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(39, 47, -1), ) // FUNCTION: SHH 0x10ba28f0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(48, 58, -1), if (!c.bGetUp_InputInvalid && (c.Player_Controlled() && (c.gbCommand_WasOn(34, 15, 0, 2) || c.gbCommand_WasOn(6, 15, 0, 2) || c.gbCommand_WasOn(5, 15, 0, 2) || c.gbCommand_WasOn(4, 15, 0, 2) || c.gbCommand_WasOn(24, 15, 0, 2) || c.gbCommand_WasOn(63, 15, 0, 2) || c.gbCommand_WasOn(7, 15, 0, 2)))) { if (c.Health_GetPoints() > 0.0f) { c.Blend(sq_idx_OnBack_GetUp_Handspring, 25, 10, false); } }) // FUNCTION: SHH 0x10ba2910


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(59, -1, -1), if (c.Health_GetPoints() > 0.0) { c.Melee_HandleGetUpSpeed(); } else { if (c.Sequence_GetTick(0) >= 113) { c.bDoNotSetDeathAnimation = false; c.Blend(sq_idx_OnBack_Death, 0, 10, false); } }) // FUNCTION: SHH 0x10ba2a20








SCRIPT_SEQUENCE_TICK(seq_R4_Hit_Low_Back, char_script_Human) // FUNCTION: SHH 0x10ba2a80

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_Low_Back)

// Heavy hit low from the left: the character ends on his back in OnBack_Idle, even if he is dead. The
// handspring window is frames 39 to 49. Leaves the normal death animation switched off.
short sq_idx_R4_Hit_Low_Left;
SCRIPT_SEQUENCE(seq_R4_Hit_Low_Left, char_script_Human, "R4_Hit_Low_Left", sq_idx_R4_Hit_Low_Left) // FUNCTION: SHH 0x10ba2ab0

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_Low_Left) // FUNCTION: SHH 0x10ba2b00
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_Low_Left";

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_Low_Left) // FUNCTION: SHH 0x10ba2b40
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba2e10
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.bDoNotSetDeathAnimation = true; c.SnapFriction();) // FUNCTION: SHH 0x10ba2e30









	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Phys_DisableMomentum();
		c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba2ec0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba2ef0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(0, 24, -1), ) // FUNCTION: SHH 0x10ba2f20
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(25, 25, 0), if (c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; }) // FUNCTION: SHH 0x10ba2f40


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(26, 28, -1), ) // FUNCTION: SHH 0x10ba3010
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(29, 29, 0), c.GroundEffect(TString("bind_root"), true, 4);) // FUNCTION: SHH 0x10ba3030


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(30, 38, -1), ) // FUNCTION: SHH 0x10ba3070
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(39, 49, -1), if (!c.bGetUp_InputInvalid && (c.Player_Controlled() && (c.gbCommand_WasOn(34, 15, 0, 2) || c.gbCommand_WasOn(6, 15, 0, 2) || c.gbCommand_WasOn(5, 15, 0, 2) || c.gbCommand_WasOn(4, 15, 0, 2) || c.gbCommand_WasOn(24, 15, 0, 2) || c.gbCommand_WasOn(63, 15, 0, 2) || c.gbCommand_WasOn(7, 15, 0, 2)))) { if (c.Health_GetPoints() > 0.0f) { c.Blend(sq_idx_OnBack_GetUp_Handspring, 0, 10, false); } }) // FUNCTION: SHH 0x10ba3090


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(50, -1, -1), c.Melee_HandleGetUpSpeed();) // FUNCTION: SHH 0x10ba31a0

SCRIPT_SEQUENCE_TICK(seq_R4_Hit_Low_Left, char_script_Human) // FUNCTION: SHH 0x10ba31c0

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_Low_Left)

// Heavy hit low from the right: the character ends on his face in OnFront_Idle, even if he is dead. The
// handspring window is frames 43 to 53. Leaves the normal death animation switched off.
short sq_idx_R4_Hit_Low_Right;
SCRIPT_SEQUENCE(seq_R4_Hit_Low_Right, char_script_Human, "R4_Hit_Low_Right", sq_idx_R4_Hit_Low_Right) // FUNCTION: SHH 0x10ba31f0

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_Low_Right) // FUNCTION: SHH 0x10ba3240
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_Low_Right";

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_Low_Right) // FUNCTION: SHH 0x10ba3280
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba3550
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.bDoNotSetDeathAnimation = true; c.SnapFriction();) // FUNCTION: SHH 0x10ba3570









	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x10ba3600


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnFront_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba3620


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(0, 28, -1), ) // FUNCTION: SHH 0x10ba3650
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(29, 29, 0), if (c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; }) // FUNCTION: SHH 0x10ba3670


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(30, 32, -1), ) // FUNCTION: SHH 0x10ba3740
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(33, 33, 0), c.GroundEffect(TString("bind_root"), true, 4);) // FUNCTION: SHH 0x10ba3760


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(34, 42, -1), ) // FUNCTION: SHH 0x10ba37a0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(43, 53, -1), if (!c.bGetUp_InputInvalid && (c.Player_Controlled() && (c.gbCommand_WasOn(34, 15, 0, 2) || c.gbCommand_WasOn(6, 15, 0, 2) || c.gbCommand_WasOn(5, 15, 0, 2) || c.gbCommand_WasOn(4, 15, 0, 2) || c.gbCommand_WasOn(24, 15, 0, 2) || c.gbCommand_WasOn(63, 15, 0, 2) || c.gbCommand_WasOn(7, 15, 0, 2)))) { if (c.Health_GetPoints() > 0.0f) { c.Blend(sq_idx_OnFront_GetUp_Handspring, 0, 10, false); } }) // FUNCTION: SHH 0x10ba37c0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(54, -1, -1), c.Melee_HandleGetUpSpeed();) // FUNCTION: SHH 0x10ba38d0

SCRIPT_SEQUENCE_TICK(seq_R4_Hit_Low_Right, char_script_Human) // FUNCTION: SHH 0x10ba38f0

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_Low_Right)





// Default death of a standing human: he sinks to his knees and falls on his face, then the last frame is held
// for 120 ticks and frozen. If he holds the saw, it stalls.
short sq_idx_Death;
SCRIPT_SEQUENCE(seq_Death, char_script_Human, "Death", sq_idx_Death) // FUNCTION: SHH 0x10ba3920

SCRIPT_SEQUENCE_INIT(seq_Death) // FUNCTION: SHH 0x10ba3970
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_D_Saw_KneesToFront_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Death) // FUNCTION: SHH 0x10ba39b0
	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba3b10
	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10ba3b30



	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10ba3b90
	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ba3bb0
	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TFrameRangeCondition condition(-1, -1, 120), ) // FUNCTION: SHH 0x10ba3bd0
	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TFrameRangeCondition condition(-1, -1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10ba3bf0





SCRIPT_SEQUENCE_TICK(seq_Death, char_script_Human) // FUNCTION: SHH 0x10ba3c20

SCRIPT_SEQUENCE_INSTANCE(seq_Death)

// Another death, frozen at the end like Death. The names are swapped: this one plays the "FlopBack" clip, from
// frame 15, although it counts as knocked face down.
short sq_idx_Death_FlopFront;
SCRIPT_SEQUENCE(seq_Death_FlopFront, char_script_Human, "Death_FlopFront", sq_idx_Death_FlopFront) // FUNCTION: SHH 0x10ba3c50

SCRIPT_SEQUENCE_INIT(seq_Death_FlopFront) // FUNCTION: SHH 0x10ba3ca0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_D_Saw_FlopBack";

SCRIPT_SEQUENCE_EVENTS(seq_Death_FlopFront) // FUNCTION: SHH 0x10ba3ce0
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba3e40
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10ba3e60



	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10ba3ec0
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TFrameRangeCondition condition(15, -1, -1), ) // FUNCTION: SHH 0x10ba3ee0
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TFrameRangeCondition condition(-1, -1, 120), ) // FUNCTION: SHH 0x10ba3f00
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TFrameRangeCondition condition(-1, -1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10ba3f20

SCRIPT_SEQUENCE_TICK(seq_Death_FlopFront, char_script_Human) // FUNCTION: SHH 0x10ba3f50

SCRIPT_SEQUENCE_INSTANCE(seq_Death_FlopFront)

// Another death, frozen at the end like Death. Despite the name, the character falls from his knees on his face
// (clip KneesToFront, from frame 10).
short sq_idx_Death_FlopBack;
SCRIPT_SEQUENCE(seq_Death_FlopBack, char_script_Human, "Death_FlopBack", sq_idx_Death_FlopBack) // FUNCTION: SHH 0x10ba3f80

SCRIPT_SEQUENCE_INIT(seq_Death_FlopBack) // FUNCTION: SHH 0x10ba3fd0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_D_Gen_KneesToFront";

SCRIPT_SEQUENCE_EVENTS(seq_Death_FlopBack) // FUNCTION: SHH 0x10ba4010
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba4170
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10ba4190



	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10ba41f0
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TFrameRangeCondition condition(10, -1, -1), ) // FUNCTION: SHH 0x10ba4210
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TFrameRangeCondition condition(-1, -1, 120), ) // FUNCTION: SHH 0x10ba4230
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TFrameRangeCondition condition(-1, -1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10ba4250


SCRIPT_SEQUENCE_TICK(seq_Death_FlopBack, char_script_Human) // FUNCTION: SHH 0x10ba4280

SCRIPT_SEQUENCE_INSTANCE(seq_Death_FlopBack)

// An electric fence throws the character on his back, with a wound effect and rumble. He goes on to R_OnBack,
// or OnBack_Death if he is dead. Within 7 seconds of the last shock he returns to normal instead.
short sq_idx_R4_ElectricFence_Front;
SCRIPT_SEQUENCE(seq_R4_ElectricFence_Front, char_script_Human, "R4_ElectricFence_Front", sq_idx_R4_ElectricFence_Front) // FUNCTION: SHH 0x10ba42b0

SCRIPT_SEQUENCE_INIT(seq_R4_ElectricFence_Front) // FUNCTION: SHH 0x10ba4300
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_HighFU";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_R4_ElectricFence_Front) // FUNCTION: SHH 0x10ba4350
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba4710
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if ((c.unk12C4 < 7.0f)) { c.BlendFromCommittedState(-1, -1); } else { c.unk12C4 = 0; } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.bGetUp_InputInvalid = false; c.rGetUp_AnimSpeed = c.Anim_GetSpeed(0); c.SnapFriction();) // FUNCTION: SHH 0x10ba4730












	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();

		c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba4820
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_R_OnBack, 0, 10, false);) // FUNCTION: SHH 0x10ba4860


	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10ba4890
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(1, 1, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("ElectricFence"), TIDStringLiteral("bind_spine4")); c.PlayRumble("ElectricFence", 0.0f, 0.0f, 0.0f, false, 60.0f);) // FUNCTION: SHH 0x10ba48b0


	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(2, 8, -1), ) // FUNCTION: SHH 0x10ba49d0
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(9, 9, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { c.bDoNotPlayDeathDialog = true; int iCameraPath = 1; if (c.Target_Distance(-1, 0.0f, 0.0f, 0.0f) >= 130.0) { iCameraPath = 2; } c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ALX_R4_High_Front_CAM, iCameraPath, 0.0f, 0.0f, false, ITP_NONE, false); }) // FUNCTION: SHH 0x10ba49f0












	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(10, 28, -1), ) // FUNCTION: SHH 0x10ba4aa0
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(29, 29, 0), c.GroundEffect(TString("bind_root"), true, 4); c.SetSqCat(14, true);) // FUNCTION: SHH 0x10ba4ac0



	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(30, 35, -1), ) // FUNCTION: SHH 0x10ba4b10
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(36, 36, 0), if (c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; }) // FUNCTION: SHH 0x10ba4b30


	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(37, 52, -1), ) // FUNCTION: SHH 0x10ba4c00
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(53, -1, -1), if (!(c.Health_GetPoints() > 0.0f)) { c.bDoNotSetDeathAnimation = false; c.Blend(sq_idx_OnBack_Death, 0, 10, false); }) // FUNCTION: SHH 0x10ba4c20





SCRIPT_SEQUENCE_TICK(seq_R4_ElectricFence_Front, char_script_Human) // FUNCTION: SHH 0x10ba4c70

SCRIPT_SEQUENCE_INSTANCE(seq_R4_ElectricFence_Front)
