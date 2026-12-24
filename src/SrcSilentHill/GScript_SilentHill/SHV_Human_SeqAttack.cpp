// SHV_Human_SeqAttack.cpp
#include "SHV_HumanCharacter.h"









// Pose layer that bends the body up or down toward the aimed-at bone of the target during melee. While the
// character dodges, the aim data is reset at every tick, so it does not stay on one bone.
short sq_idx_Melee_AimBlend;
SCRIPT_SEQUENCE(seq_Melee_AimBlend, char_script_Human, "Melee_AimBlend", sq_idx_Melee_AimBlend) // FUNCTION: SHH 0x10afd260

SCRIPT_SEQUENCE_INIT(seq_Melee_AimBlend) // FUNCTION: SHH 0x10afd2b0
	m_defaultCategory.Set(_sqcat_stalk);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ALX_Pipe_Stalk_Idle_AimPoses";
	m_style = 2;
	m_speed = 0.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Melee_AimBlend) // FUNCTION: SHH 0x10afd300
	SCRIPT_SEQUENCE_EVENT(seq_Melee_AimBlend, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10afd3c0
	SCRIPT_SEQUENCE_EVENT(seq_Melee_AimBlend, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bTrackingTarget = false;) // FUNCTION: SHH 0x10afd3e0
	SCRIPT_SEQUENCE_EVENT(seq_Melee_AimBlend, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bTrackingTarget = false; c.Melee_ResetAimBlendData();) // FUNCTION: SHH 0x10afd400


	SCRIPT_SEQUENCE_EVENT(seq_Melee_AimBlend, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10afd430
SCRIPT_SEQUENCE_TICK(seq_Melee_AimBlend, char_script_Human) // FUNCTION: SHH 0x10afd450
	if (!c.IsSqCat(_sqcat_dodge, -1))
	{
		c.Melee_UpdateAimBlend();
	}
	else
	{
		c.bTrackingTarget = false;
		c.Melee_ResetAimBlendData();
		c.Melee_UpdateAimBlend();
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Melee_AimBlend)







// Pose layer that tilts the arms and pistol up or down while aiming. For the player it starts from the camera's
// pitch and follows the camera input; an AI character aims at its living stalk target.
short sq_idx_Pistol_AimBlend;
SCRIPT_SEQUENCE(seq_Pistol_AimBlend, char_script_Human, "Pistol_AimBlend", sq_idx_Pistol_AimBlend) // FUNCTION: SHH 0x10afd4b0

SCRIPT_SEQUENCE_INIT(seq_Pistol_AimBlend) // FUNCTION: SHH 0x10afd500
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ALX_Pistol_Aim_PoseBlend";
	m_style = 2;
	m_speed = 0.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_AimBlend) // FUNCTION: SHH 0x10afd540
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_AimBlend, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10afd5e0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_AimBlend, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.rAimDirection = sinf(c.Camera_LookDirection().y);) // FUNCTION: SHH 0x10afd600


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_AimBlend, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10afd640
SCRIPT_SEQUENCE_TICK(seq_Pistol_AimBlend, char_script_Human) // FUNCTION: SHH 0x10afd660
	c.Ranged_UpdateAimBlend();

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_AimBlend)

// Pose layer that tilts the arms and gun up or down while aiming, for the shotgun and the rifle. It replaces
// Pistol_AimBlend when one of them is the selected weapon.
short sq_idx_Shotgun_AimBlend;
SCRIPT_SEQUENCE(seq_Shotgun_AimBlend, char_script_Human, "Shotgun_AimBlend", sq_idx_Shotgun_AimBlend) // FUNCTION: SHH 0x10afd690

SCRIPT_SEQUENCE_INIT(seq_Shotgun_AimBlend) // FUNCTION: SHH 0x10afd6e0
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_animName = "ALX_Shotgun_Aim_PoseBlend";
	m_style = 2;
	m_speed = 0.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_AimBlend) // FUNCTION: SHH 0x10afd7c0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_AimBlend, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10afd860
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_AimBlend, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.rAimDirection = sinf(c.Camera_LookDirection().y);) // FUNCTION: SHH 0x10afd880


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_AimBlend, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10afd8c0
SCRIPT_SEQUENCE_TICK(seq_Shotgun_AimBlend, char_script_Human) // FUNCTION: SHH 0x10afd8e0
	c.Ranged_UpdateAimBlend();

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_AimBlend)
