// SHV_Feral_SeqGrapple.cpp
#include "SHV_FeralCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"








// Pulls the target down by the arm after a leaping bite that connected. At the end it shows the button prompt
// and goes on to the Feral_ArmMaul_Shake_GA loop. The matching player sequences end in GR.
short sq_idx_Feral_ArmMaul_Takedown_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, "Feral_ArmMaul_Takedown_GA", sq_idx_Feral_ArmMaul_Takedown_GA) // FUNCTION: SHH 0x1096ac00

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Takedown_GA) // FUNCTION: SHH 0x1096ac50
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_ArmMaul_Pounce";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Takedown_GA) // FUNCTION: SHH 0x1096aca0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096aec0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false); c.iButtonPressCounter = 0; c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_Pounce_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096aee0





	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x1096af40



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.DisplayButtonPressPrompt(true, -1);

		c.Blend(sq_idx_Feral_ArmMaul_Shake_GA, 0, 0, false);) // FUNCTION: SHH 0x1096af60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x1096afa0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), ) // FUNCTION: SHH 0x1096afc0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(6, 9, -1), ) // FUNCTION: SHH 0x1096afe0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(10, 10, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x1096b000

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(11, 51, -1), ) // FUNCTION: SHH 0x1096b030
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral) // FUNCTION: SHH 0x1096b050

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Takedown_GA)

// Loop of the Feral shaking the target's arm. Three button presses let the target strike back
// (Feral_ArmMaul_React_GA). Once Alex has 1 health point or less left, the finisher follows.
short sq_idx_Feral_ArmMaul_Shake_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Shake_GA, char_script_Feral, "Feral_ArmMaul_Shake_GA", sq_idx_Feral_ArmMaul_Shake_GA) // FUNCTION: SHH 0x1096b080

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Shake_GA) // FUNCTION: SHH 0x1096b0d0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "GA_FRL_ArmMaul_Shake";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Shake_GA) // FUNCTION: SHH 0x1096b130
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096b210
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.Target_Trans("Feral_ArmMaul_Shake_Knife_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x1096b230
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_GA, char_script_Feral, TFrameRangeCondition condition(0, 0, 0), c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_Shake_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096b270


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_GA, char_script_Feral, TFrameRangeCondition condition(1, 53, -1), ) // FUNCTION: SHH 0x1096b2c0
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Shake_GA, char_script_Feral) // FUNCTION: SHH 0x1096b2e0
	if (c.iButtonPressCounter >= 3) { c.Trans(sq_idx_Feral_ArmMaul_React_GA, 0, 0, 0.0f, false); } else { if (c.TargetHealth_GetPoints(c.stalkTarget) <= 1.0f && c.GetCharacterClass(c.stalkTarget) == 1) { c.Trans(sq_idx_Feral_ArmMaul_Finisher_GA, 0, 0, 0.0f, false); } }








SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Shake_GA)


// Arm shake that plays only once and always ends in the finisher, whatever the player presses.
short sq_idx_Feral_ArmMaul_Shake2_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Shake2_GA, char_script_Feral, "Feral_ArmMaul_Shake2_GA", sq_idx_Feral_ArmMaul_Shake2_GA) // FUNCTION: SHH 0x1096b380

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Shake2_GA) // FUNCTION: SHH 0x1096b3d0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_ArmMaul_Shake";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Shake2_GA) // FUNCTION: SHH 0x1096b420
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake2_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096b4e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake2_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Target_Trans("Feral_ArmMaul_Shake_Knife_GR", 0, 0, false, 0, 0.0f, false, 0); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_Shake_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096b500




	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake2_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_ArmMaul_Finisher_GA, 0, 0, false);) // FUNCTION: SHH 0x1096b570


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake2_GA, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1096b5a0
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Shake2_GA, char_script_Feral) // FUNCTION: SHH 0x1096b5c0
	if (c.TargetHealth_GetPoints(c.stalkTarget) <= 1.0f && c.GetCharacterClass(c.stalkTarget) == 1)
	{
		c.Blend(sq_idx_Feral_ArmMaul_Finisher_GA, 0, 0, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Shake2_GA)

// First blow against the Feral during the arm maul. At the end, 8 presses throw it off, 3 lead to a second
// blow, and fewer return to the shaking. If Alex has 1 health point or less left, the finisher starts at once.
short sq_idx_Feral_ArmMaul_React_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_React_GA, char_script_Feral, "Feral_ArmMaul_React_GA", sq_idx_Feral_ArmMaul_React_GA) // FUNCTION: SHH 0x1096b630

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_React_GA) // FUNCTION: SHH 0x1096b680
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_ArmMaul_ShakeHit_React";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_React_GA) // FUNCTION: SHH 0x1096b6d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096b830
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0; c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_ShakeHit_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckStab"), TIDStringLiteral("pect_L")); if (c.Item_IsWeaponInHand(2, c.stalkTarget) || c.Item_IsWeaponInHand(8, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Knife_Hit_GR", 0, 0, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(4, c.stalkTarget) || c.Item_IsWeaponInHand(5, c.stalkTarget) || c.Item_IsWeaponInHand(7, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Pipe_Hit_GR", 0, 0, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(10, c.stalkTarget) || c.Item_IsWeaponInHand(9, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Shotgun_Hit_GR", 0, 0, false, 0, 0.0f, false, 0); } else { c.Target_Trans("Feral_ArmMaul_Knife_Hit_GR", 0, 0, false, 0, 0.0f, false, 0); } } }) // FUNCTION: SHH 0x1096b850























	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.iButtonPressCounter >= 8) { c.Blend(sq_idx_Feral_ArmMaul_Knockoff_GA, 0, 0, false); } else { if (c.iButtonPressCounter >= 3) { c.Blend(sq_idx_Feral_ArmMaul_React2_GA, 0, 0, false); } else { c.Blend(sq_idx_Feral_ArmMaul_Shake_GA, 0, 0, false); } }) // FUNCTION: SHH 0x1096bac0







	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React_GA, char_script_Feral, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x1096bb30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React_GA, char_script_Feral, TFrameRangeCondition condition(15, 15, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckStab"), TIDStringLiteral("pect_L"));) // FUNCTION: SHH 0x1096bb50

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React_GA, char_script_Feral, TFrameRangeCondition condition(16, 43, -1), ) // FUNCTION: SHH 0x1096bc40
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_React_GA, char_script_Feral) // FUNCTION: SHH 0x1096bc60
	if (c.TargetHealth_GetPoints(c.stalkTarget) <= 1.0f && c.GetCharacterClass(c.stalkTarget) == 1)
	{
		c.Blend(sq_idx_Feral_ArmMaul_Finisher_GA, 0, 0, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_React_GA)


// Second blow against the Feral during the arm maul. At the end, 6 presses throw it off, 3 lead to the third
// blow, and fewer return to the shaking. If Alex has 1 health point or less left, the finisher starts at once.
short sq_idx_Feral_ArmMaul_React2_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_React2_GA, char_script_Feral, "Feral_ArmMaul_React2_GA", sq_idx_Feral_ArmMaul_React2_GA) // FUNCTION: SHH 0x1096bcd0

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_React2_GA) // FUNCTION: SHH 0x1096bd20
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_ArmMaul_ShakeHit_React";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_React2_GA) // FUNCTION: SHH 0x1096bd70
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React2_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096bed0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React2_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0; c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_ShakeHit_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); if (c.Item_IsWeaponInHand(2, c.stalkTarget) || c.Item_IsWeaponInHand(8, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Knife_Hit2_GR", 0, 12, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(4, c.stalkTarget) || c.Item_IsWeaponInHand(5, c.stalkTarget) || c.Item_IsWeaponInHand(7, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Pipe_Hit2_GR", 0, 12, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(10, c.stalkTarget) || c.Item_IsWeaponInHand(9, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Shotgun_Hit2_GR", 0, 12, false, 0, 0.0f, false, 0); } else { c.Target_Trans("Feral_ArmMaul_Knife_Hit2_GR", 0, 12, false, 0, 0.0f, false, 0); } } }) // FUNCTION: SHH 0x1096bef0






















	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React2_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.iButtonPressCounter >= 6) { c.Blend(sq_idx_Feral_ArmMaul_Knockoff_GA, 0, 0, false); } else { if (c.iButtonPressCounter >= 3) { c.Blend(sq_idx_Feral_ArmMaul_React3_GA, 0, 0, false); } else { c.Blend(sq_idx_Feral_ArmMaul_Shake_GA, 0, 0, false); } }) // FUNCTION: SHH 0x1096c080







	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React2_GA, char_script_Feral, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x1096c0f0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React2_GA, char_script_Feral, TFrameRangeCondition condition(15, 15, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckStab"), TIDStringLiteral("pect_L"));) // FUNCTION: SHH 0x1096c110

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React2_GA, char_script_Feral, TFrameRangeCondition condition(16, 43, -1), ) // FUNCTION: SHH 0x1096c200
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_React2_GA, char_script_Feral) // FUNCTION: SHH 0x1096c220
	if (c.TargetHealth_GetPoints(c.stalkTarget) <= 1.0f && c.GetCharacterClass(c.stalkTarget) == 1)
	{
		c.Blend(sq_idx_Feral_ArmMaul_Finisher_GA, 0, 0, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_React2_GA)

// Third blow against the Feral during the arm maul. It always throws the Feral off, unless Alex is down to 1
// health point.
short sq_idx_Feral_ArmMaul_React3_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_React3_GA, char_script_Feral, "Feral_ArmMaul_React3_GA", sq_idx_Feral_ArmMaul_React3_GA) // FUNCTION: SHH 0x1096c290

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_React3_GA) // FUNCTION: SHH 0x1096c2e0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_ArmMaul_ShakeHit_React";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_React3_GA) // FUNCTION: SHH 0x1096c330
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React3_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096c490
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React3_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0; c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_ShakeHit_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckStab"), TIDStringLiteral("pect_L")); if (c.Item_IsWeaponInHand(2, c.stalkTarget) || c.Item_IsWeaponInHand(8, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Knife_Hit3_GR", 0, 12, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(4, c.stalkTarget) || c.Item_IsWeaponInHand(5, c.stalkTarget) || c.Item_IsWeaponInHand(7, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Pipe_Hit3_GR", 0, 12, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(10, c.stalkTarget) || c.Item_IsWeaponInHand(9, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Shotgun_Hit3_GR", 0, 12, false, 0, 0.0f, false, 0); } else { c.Target_Trans("Feral_ArmMaul_Knife_Hit3_GR", 0, 12, false, 0, 0.0f, false, 0); } } }) // FUNCTION: SHH 0x1096c4b0
























	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React3_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();

		c.Blend(sq_idx_Feral_ArmMaul_Knockoff_GA, 0, 0, false);) // FUNCTION: SHH 0x1096c720
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React3_GA, char_script_Feral, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x1096c760
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React3_GA, char_script_Feral, TFrameRangeCondition condition(15, 15, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckStab"), TIDStringLiteral("pect_L"));) // FUNCTION: SHH 0x1096c780


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React3_GA, char_script_Feral, TFrameRangeCondition condition(16, 43, -1), ) // FUNCTION: SHH 0x1096c870
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_React3_GA, char_script_Feral) // FUNCTION: SHH 0x1096c890
	if (c.TargetHealth_GetPoints(c.stalkTarget) <= 1.0f && c.GetCharacterClass(c.stalkTarget) == 1)
	{
		c.Blend(sq_idx_Feral_ArmMaul_Finisher_GA, 0, 0, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_React3_GA)


// The target throws the Feral off after the arm maul. It lets go and gets up through FRL_RightSide_Recovery.
short sq_idx_Feral_ArmMaul_Knockoff_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Knockoff_GA, char_script_Feral, "Feral_ArmMaul_Knockoff_GA", sq_idx_Feral_ArmMaul_Knockoff_GA) // FUNCTION: SHH 0x1096c900

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Knockoff_GA) // FUNCTION: SHH 0x1096c950
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "GA_FRL_ArmMaul_KnockOff";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Knockoff_GA) // FUNCTION: SHH 0x1096c9b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096ca90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); c.iButtonPressCounter = 0; c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_KnockOff_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); c.Target_Trans("Feral_ArmMaul_Knockoff_Knife_GR", 0, 0, false, 0, 0.0f, false, 0); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x1096cab0






	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x1096cb50


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();

		c.Blend(sq_idx_FRL_RightSide_Recovery, 0, 0, false);) // FUNCTION: SHH 0x1096cb80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_GA, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1096cbc0
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Knockoff_GA, char_script_Feral) // FUNCTION: SHH 0x1096cbe0
	c.Anim_Translate(true, false, true);
	c.Anim_Translate(true, false, false);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Knockoff_GA)

// Kills the target at the end of the arm maul. Lets go at frame 61, then goes on to
// Feral_ArmMaul_Death_Idle_GA.
short sq_idx_Feral_ArmMaul_Finisher_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Finisher_GA, char_script_Feral, "Feral_ArmMaul_Finisher_GA", sq_idx_Feral_ArmMaul_Finisher_GA) // FUNCTION: SHH 0x1096cc30

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Finisher_GA) // FUNCTION: SHH 0x1096cc80
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_ArmMaul_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Finisher_GA) // FUNCTION: SHH 0x1096ccd0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096ce30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); c.Target_Trans("Feral_ArmMaul_Finisher_Knife_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x1096ce50




	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.RemoveBoundFromWorld(c.combatBound);

		c.Blend(sq_idx_Feral_ArmMaul_Death_Idle_GA, 0, 0, false);) // FUNCTION: SHH 0x1096cec0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_GA, char_script_Feral, TFrameRangeCondition condition(0, 60, -1), ) // FUNCTION: SHH 0x1096cf00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_GA, char_script_Feral, TFrameRangeCondition condition(61, 61, 0), c.Grapple_Release();) // FUNCTION: SHH 0x1096cf20

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_GA, char_script_Feral, TFrameRangeCondition condition(62, 125, -1), ) // FUNCTION: SHH 0x1096cf40
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Finisher_GA, char_script_Feral) // FUNCTION: SHH 0x1096cf60

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Finisher_GA)

// Loop of the Feral over the body of its victim after the arm maul, with its own camera and without its combat
// bound.
short sq_idx_Feral_ArmMaul_Death_Idle_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Death_Idle_GA, char_script_Feral, "Feral_ArmMaul_Death_Idle_GA", sq_idx_Feral_ArmMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096cf90

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096cfe0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "GA_FRL_ArmMaul_DeathIdle";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096d020
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Death_Idle_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096d100
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Death_Idle_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RemoveBoundFromWorld(c.combatBound);) // FUNCTION: SHH 0x1096d120


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Death_Idle_GA, char_script_Feral, TFrameRangeCondition condition(0, 0, 0), c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_DeathIdle_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096d150

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Death_Idle_GA, char_script_Feral, TFrameRangeCondition condition(1, 69, -1), ) // FUNCTION: SHH 0x1096d1a0
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Death_Idle_GA, char_script_Feral) // FUNCTION: SHH 0x1096d1c0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Death_Idle_GA)









// Knocks the target onto its back to maul its face. At the end it shows the button prompt and goes on to
// Feral_FaceMaul_Shake_GA. The test for 8 presses does nothing, as presses are not counted during the takedown.
short sq_idx_Feral_FaceMaul_Takedown_GA;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Takedown_GA, char_script_Feral, "Feral_FaceMaul_Takedown_GA", sq_idx_Feral_FaceMaul_Takedown_GA) // FUNCTION: SHH 0x1096d1f0

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Takedown_GA) // FUNCTION: SHH 0x1096d240
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_FrontMaul_Pounce";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Takedown_GA) // FUNCTION: SHH 0x1096d290
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096d350
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false); c.nFinisherCameraPath = -1; c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_FrontMaul_Pounce_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x1096d370






	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.DisplayButtonPressPrompt(true, -1);

		c.Blend(sq_idx_Feral_FaceMaul_Shake_GA, 0, 0, false);) // FUNCTION: SHH 0x1096d3e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1096d420
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Takedown_GA, char_script_Feral) // FUNCTION: SHH 0x1096d440
	if (c.iButtonPressCounter >= 8) { c.Blend(sq_idx_Feral_ArmMaul_Knockoff_GA, 0, 0, false); }


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Takedown_GA)

// Loop of the Feral mauling the target's face. Five presses in one loop throw it off, with the target's clip
// for its weapon. Once Alex has 1 health point or less left, the finisher follows.
short sq_idx_Feral_FaceMaul_Shake_GA;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Shake_GA, char_script_Feral, "Feral_FaceMaul_Shake_GA", sq_idx_Feral_FaceMaul_Shake_GA) // FUNCTION: SHH 0x1096d490

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Shake_GA) // FUNCTION: SHH 0x1096d4e0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "GA_FRL_FrontMaul_Shake";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Shake_GA) // FUNCTION: SHH 0x1096d540
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096d640
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_FrontMaul_Shake_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); if (c.Item_IsWeaponInHand(2, c.stalkTarget) || c.Item_IsWeaponInHand(8, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Shake_Knife_GR", 0, 0, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(4, c.stalkTarget) || c.Item_IsWeaponInHand(5, c.stalkTarget) || c.Item_IsWeaponInHand(7, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Shake_Pipe_GR", 0, 0, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(10, c.stalkTarget) || c.Item_IsWeaponInHand(9, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Shake_Shotgun_GR", 0, 0, false, 0, 0.0f, false, 0); } else { c.Target_Trans("Feral_FaceMaul_Shake_Knife_GR", 0, 0, false, 0, 0.0f, false, 0); } } }) // FUNCTION: SHH 0x1096d660





















	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x1096d800


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_GA, char_script_Feral, TFrameRangeCondition condition(0, 0, 0), c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_FrontMaul_Shake_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096d820

	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_GA, char_script_Feral, TFrameRangeCondition condition(1, 53, -1), ) // FUNCTION: SHH 0x1096d870
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Shake_GA, char_script_Feral) // FUNCTION: SHH 0x1096d890
	if (c.iButtonPressCounter >= 5) { if (c.Item_IsWeaponInHand(2, c.stalkTarget) || c.Item_IsWeaponInHand(8, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Knockoff_Knife_GR", 5, 8, false, 0, 0.0f, false, 0); c.Trans(sq_idx_Feral_FaceMaul_Knockoff_GA, 5, 8, 0.0f, false); c.iButtonPressCounter = 0; } else { if (c.Item_IsWeaponInHand(4, c.stalkTarget) || c.Item_IsWeaponInHand(5, c.stalkTarget) || c.Item_IsWeaponInHand(7, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Knockoff_Pipe_GR", 5, 8, false, 0, 0.0f, false, 0); c.Trans(sq_idx_Feral_FaceMaul_Knockoff_GA, 5, 8, 0.0f, false); c.iButtonPressCounter = 0; } else { if (c.Item_IsWeaponInHand(10, c.stalkTarget) || c.Item_IsWeaponInHand(9, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Knockoff_Shotgun_GR", 5, 8, false, 0, 0.0f, false, 0); c.Trans(sq_idx_Feral_FaceMaul_Knockoff_GA, 5, 8, 0.0f, false); c.iButtonPressCounter = 0; } else { c.Target_Trans("Feral_FaceMaul_Knockoff_Knife_GR", 5, 8, false, 0, 0.0f, false, 0); c.Trans(sq_idx_Feral_FaceMaul_Knockoff_GA, 5, 8, 0.0f, false); c.iButtonPressCounter = 0; } } } } else { if (c.TargetHealth_GetPoints(c.stalkTarget) <= 1.0f && c.GetCharacterClass(c.stalkTarget) == 1) { c.Blend(sq_idx_Feral_FaceMaul_Finisher_GA, 0, 0, false); } }






































SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Shake_GA)


// The target throws the Feral off after the face maul. The Feral gets up through FRL_RightSide_Recovery.
short sq_idx_Feral_FaceMaul_Knockoff_GA;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Knockoff_GA, char_script_Feral, "Feral_FaceMaul_Knockoff_GA", sq_idx_Feral_FaceMaul_Knockoff_GA) // FUNCTION: SHH 0x1096daf0

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Knockoff_GA) // FUNCTION: SHH 0x1096db40
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);


	m_animName = "GA_FRL_FrontMaul_KnockOff";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Knockoff_GA) // FUNCTION: SHH 0x1096dba0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096dc80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_FrontMaul_KnockOff_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x1096dca0




	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x1096dd10


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_FRL_RightSide_Recovery, 0, 0, false);) // FUNCTION: SHH 0x1096dd40


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_GA, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1096dd70
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Knockoff_GA, char_script_Feral) // FUNCTION: SHH 0x1096dd90
	c.Anim_Translate(true, false, true);
	c.Anim_Translate(true, false, false);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Knockoff_GA)

// Kills the target at the end of the face maul, with the target's clip for its weapon, then goes on to
// Feral_FaceMaul_Death_Idle_GA.
short sq_idx_Feral_FaceMaul_Finisher_GA;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Finisher_GA, char_script_Feral, "Feral_FaceMaul_Finisher_GA", sq_idx_Feral_FaceMaul_Finisher_GA) // FUNCTION: SHH 0x1096dde0

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Finisher_GA) // FUNCTION: SHH 0x1096de30
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_FrontMaul_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Finisher_GA) // FUNCTION: SHH 0x1096de80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096df60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_FrontMaul_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); if (c.Item_IsWeaponInHand(2, c.stalkTarget) || c.Item_IsWeaponInHand(8, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Finisher_GR_Knife", 0, 0, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(4, c.stalkTarget) || c.Item_IsWeaponInHand(5, c.stalkTarget) || c.Item_IsWeaponInHand(7, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Finisher_GR_Pipe", 0, 0, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(10, c.stalkTarget) || c.Item_IsWeaponInHand(9, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Finisher_GR_Shotgun", 0, 0, false, 0, 0.0f, false, 0); } else { c.Target_Trans("Feral_FaceMaul_Finisher_GR_Knife", 0, 0, false, 0, 0.0f, false, 0); } } }) // FUNCTION: SHH 0x1096df80





















	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_FaceMaul_Death_Idle_GA, 0, 0, false);) // FUNCTION: SHH 0x1096e120


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Grapple_Release();) // FUNCTION: SHH 0x1096e150


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GA, char_script_Feral, TFrameRangeCondition condition(0, 127, -1), ) // FUNCTION: SHH 0x1096e170
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Finisher_GA, char_script_Feral) // FUNCTION: SHH 0x1096e190

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Finisher_GA)


// Loop of the Feral over the body of its victim after the face maul, with its own camera and without its combat
// bound.
short sq_idx_Feral_FaceMaul_Death_Idle_GA;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Death_Idle_GA, char_script_Feral, "Feral_FaceMaul_Death_Idle_GA", sq_idx_Feral_FaceMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096e1c0

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096e210
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "GA_FRL_FrontMaul_DeathIdle";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096e250
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Death_Idle_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096e330
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Death_Idle_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RemoveBoundFromWorld(c.combatBound);) // FUNCTION: SHH 0x1096e350


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Death_Idle_GA, char_script_Feral, TFrameRangeCondition condition(0, 0, 0), c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_FrontMaul_DeathIdle_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096e380

	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Death_Idle_GA, char_script_Feral, TFrameRangeCondition condition(1, -1, -1), ) // FUNCTION: SHH 0x1096e3d0
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Death_Idle_GA, char_script_Feral) // FUNCTION: SHH 0x1096e3f0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Death_Idle_GA)










// Jumps on the target from behind and pulls it down, then goes on to Feral_Back_Shake_GA. The player cannot
// shake off a maul from behind with button presses.
short sq_idx_Feral_Back_Takedown_GA;
SCRIPT_SEQUENCE(seq_Feral_Back_Takedown_GA, char_script_Feral, "Feral_Back_Takedown_GA", sq_idx_Feral_Back_Takedown_GA) // FUNCTION: SHH 0x1096e420

SCRIPT_SEQUENCE_INIT(seq_Feral_Back_Takedown_GA) // FUNCTION: SHH 0x1096e470
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_BackMaul_Pounce";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Back_Takedown_GA) // FUNCTION: SHH 0x1096e4c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096e620
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_BackMaul_Pounce_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096e640




	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_Back_Shake_GA, 0, 0, false);) // FUNCTION: SHH 0x1096e6a0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(0, 9, -1), ) // FUNCTION: SHH 0x1096e6d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(10, 10, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x1096e6f0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(11, -1, -1), ) // FUNCTION: SHH 0x1096e720
SCRIPT_SEQUENCE_TICK(seq_Feral_Back_Takedown_GA, char_script_Feral) // FUNCTION: SHH 0x1096e740

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Back_Takedown_GA)


// Shakes the target once from behind. The Feral then gets off by itself, or kills Alex if he has 1 health point
// or less left.
short sq_idx_Feral_Back_Shake_GA;
SCRIPT_SEQUENCE(seq_Feral_Back_Shake_GA, char_script_Feral, "Feral_Back_Shake_GA", sq_idx_Feral_Back_Shake_GA) // FUNCTION: SHH 0x1096e770

SCRIPT_SEQUENCE_INIT(seq_Feral_Back_Shake_GA) // FUNCTION: SHH 0x1096e7c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_BackMaul_Shake";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Back_Shake_GA) // FUNCTION: SHH 0x1096e810
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Shake_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096e8d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Shake_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Target_Trans("Feral_Back_Shake_GR", 0, 0, false, 0, 0.0f, false, 0); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_BackMaul_Shake_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096e8f0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Shake_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_Back_Dismount_GA, 0, 0, false);) // FUNCTION: SHH 0x1096e960


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Shake_GA, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1096e990
SCRIPT_SEQUENCE_TICK(seq_Feral_Back_Shake_GA, char_script_Feral) // FUNCTION: SHH 0x1096e9b0
	if (c.TargetHealth_GetPoints(c.stalkTarget) <= 1.0f && c.GetCharacterClass(c.stalkTarget) == 1)
	{
		c.Blend(sq_idx_Feral_Back_Finish_GA, 0, 0, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Back_Shake_GA)


// The Feral gets off the target's back, lets go and returns to normal behaviour.
short sq_idx_Feral_Back_Dismount_GA;
SCRIPT_SEQUENCE(seq_Feral_Back_Dismount_GA, char_script_Feral, "Feral_Back_Dismount_GA", sq_idx_Feral_Back_Dismount_GA) // FUNCTION: SHH 0x1096ea20

SCRIPT_SEQUENCE_INIT(seq_Feral_Back_Dismount_GA) // FUNCTION: SHH 0x1096ea70
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_BackMaul_Dismount";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Back_Dismount_GA) // FUNCTION: SHH 0x1096eac0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096ec20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Target_Trans("Feral_Back_Dismount_GR", 0, 0, false, 0, 0.0f, false, 0); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_BackMaul_Dismount_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096ec40



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1096ecb0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GA, char_script_Feral, TFrameRangeCondition condition(0, 51, -1), ) // FUNCTION: SHH 0x1096ece0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GA, char_script_Feral, TFrameRangeCondition condition(52, 52, 0), ) // FUNCTION: SHH 0x1096ed00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GA, char_script_Feral, TFrameRangeCondition condition(53, -1, -1), ) // FUNCTION: SHH 0x1096ed20
SCRIPT_SEQUENCE_TICK(seq_Feral_Back_Dismount_GA, char_script_Feral) // FUNCTION: SHH 0x1096ed40

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Back_Dismount_GA)


// Kills the target with a maul from behind, then goes on to Feral_BackMaul_Death_Idle_GA.
short sq_idx_Feral_Back_Finish_GA;
SCRIPT_SEQUENCE(seq_Feral_Back_Finish_GA, char_script_Feral, "Feral_Back_Finish_GA", sq_idx_Feral_Back_Finish_GA) // FUNCTION: SHH 0x1096ed70

SCRIPT_SEQUENCE_INIT(seq_Feral_Back_Finish_GA) // FUNCTION: SHH 0x1096edc0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_BackMaul_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Back_Finish_GA) // FUNCTION: SHH 0x1096ee10
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finish_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096eed0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finish_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false); c.Target_Trans("Feral_Back_Finisher_GR", 0, 0, false, 0, 0.0f, false, 0); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_BackMaul_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096eef0




	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finish_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Grapple_Release(); c.Blend(sq_idx_Feral_BackMaul_Death_Idle_GA, 0, 0, false);) // FUNCTION: SHH 0x1096ef60


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finish_GA, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1096efa0
SCRIPT_SEQUENCE_TICK(seq_Feral_Back_Finish_GA, char_script_Feral) // FUNCTION: SHH 0x1096efc0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Back_Finish_GA)

// Loop of the Feral over the body of its victim after the maul from behind, with its own camera and without its
// combat bound.
short sq_idx_Feral_BackMaul_Death_Idle_GA;
SCRIPT_SEQUENCE(seq_Feral_BackMaul_Death_Idle_GA, char_script_Feral, "Feral_BackMaul_Death_Idle_GA", sq_idx_Feral_BackMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096eff0

SCRIPT_SEQUENCE_INIT(seq_Feral_BackMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096f040
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "GA_FRL_BackMaul_DeathIdle";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_BackMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096f080
	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackMaul_Death_Idle_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096f160
	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackMaul_Death_Idle_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RemoveBoundFromWorld(c.combatBound);) // FUNCTION: SHH 0x1096f180


	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackMaul_Death_Idle_GA, char_script_Feral, TFrameRangeCondition condition(0, 0, 0), c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_BackMaul_DeathIdle_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096f1b0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackMaul_Death_Idle_GA, char_script_Feral, TFrameRangeCondition condition(1, -1, -1), ) // FUNCTION: SHH 0x1096f200
SCRIPT_SEQUENCE_TICK(seq_Feral_BackMaul_Death_Idle_GA, char_script_Feral) // FUNCTION: SHH 0x1096f220

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_BackMaul_Death_Idle_GA)
