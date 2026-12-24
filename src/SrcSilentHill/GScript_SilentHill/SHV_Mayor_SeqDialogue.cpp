// SHV_Mayor_SeqDialogue.cpp
#include "SHV_MayorCharacter.h"
#include "AutoGenCharSeq.h"




// Returns one of the four drunken idle clips of the Mayor at random.
short char_script_Mayor::Mayor_GetRandom_Idle() // FUNCTION: SHH 0x109246d0
{
	char_script_Mayor& c = *this;

	switch (c.giRandom(0, 3))
	{
		default:
		case 0: return sq_idx_Mayor_Drunk_Idle1;
		case 1: return sq_idx_Mayor_Drunk_Idle2;
		case 2: return sq_idx_Mayor_Drunk_Idle3;
		case 3: return sq_idx_Mayor_Drunk_Idle4;
	}
}
// First of the Mayor's drunken idles, with the wine bottle in hand. A random idle follows, maybe the same.
short sq_idx_Mayor_Drunk_Idle1;
SCRIPT_SEQUENCE(seq_Mayor_Drunk_Idle1, char_script_Mayor, "Mayor_Drunk_Idle1", sq_idx_Mayor_Drunk_Idle1) // FUNCTION: SHH 0x10924730

SCRIPT_SEQUENCE_INIT(seq_Mayor_Drunk_Idle1) // FUNCTION: SHH 0x10924780
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM05"));
	m_animName = "MYR_Dialog_Drunk_Idle1";


SCRIPT_SEQUENCE_EVENTS(seq_Mayor_Drunk_Idle1) // FUNCTION: SHH 0x10924800
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle1, char_script_Mayor, TDummyCondition condition, ) // FUNCTION: SHH 0x109248c0
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle1, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) // FUNCTION: SHH 0x109248e0


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle1, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Mayor_GetRandom_Idle(), 0, 10, true);) // FUNCTION: SHH 0x10924920


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle1, char_script_Mayor, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10924950
SCRIPT_SEQUENCE_TICK(seq_Mayor_Drunk_Idle1, char_script_Mayor) // FUNCTION: SHH 0x10924970

SCRIPT_SEQUENCE_INSTANCE(seq_Mayor_Drunk_Idle1)


// Second of the Mayor's drunken idles, which also ends in a random one.
short sq_idx_Mayor_Drunk_Idle2;
SCRIPT_SEQUENCE(seq_Mayor_Drunk_Idle2, char_script_Mayor, "Mayor_Drunk_Idle2", sq_idx_Mayor_Drunk_Idle2) // FUNCTION: SHH 0x109249a0

SCRIPT_SEQUENCE_INIT(seq_Mayor_Drunk_Idle2) // FUNCTION: SHH 0x109249f0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM05"));
	m_animName = "MYR_Dialog_Drunk_Idle2";

SCRIPT_SEQUENCE_EVENTS(seq_Mayor_Drunk_Idle2) // FUNCTION: SHH 0x10924a70
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle2, char_script_Mayor, TDummyCondition condition, ) // FUNCTION: SHH 0x10924b30
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle2, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) // FUNCTION: SHH 0x10924b50


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle2, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Mayor_GetRandom_Idle(), 0, 10, true);) // FUNCTION: SHH 0x10924b90


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle2, char_script_Mayor, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10924bc0
SCRIPT_SEQUENCE_TICK(seq_Mayor_Drunk_Idle2, char_script_Mayor) // FUNCTION: SHH 0x10924be0

SCRIPT_SEQUENCE_INSTANCE(seq_Mayor_Drunk_Idle2)


// Third of the Mayor's drunken idles, which also ends in a random one.
short sq_idx_Mayor_Drunk_Idle3;
SCRIPT_SEQUENCE(seq_Mayor_Drunk_Idle3, char_script_Mayor, "Mayor_Drunk_Idle3", sq_idx_Mayor_Drunk_Idle3) // FUNCTION: SHH 0x10924c10

SCRIPT_SEQUENCE_INIT(seq_Mayor_Drunk_Idle3) // FUNCTION: SHH 0x10924c60
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM05"));
	m_animName = "MYR_Dialog_Drunk_Idle3";


SCRIPT_SEQUENCE_EVENTS(seq_Mayor_Drunk_Idle3) // FUNCTION: SHH 0x10924ce0
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle3, char_script_Mayor, TDummyCondition condition, ) // FUNCTION: SHH 0x10924da0
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle3, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) // FUNCTION: SHH 0x10924dc0


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle3, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Mayor_GetRandom_Idle(), 0, 10, true);) // FUNCTION: SHH 0x10924e00


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle3, char_script_Mayor, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10924e30
SCRIPT_SEQUENCE_TICK(seq_Mayor_Drunk_Idle3, char_script_Mayor) // FUNCTION: SHH 0x10924e50

SCRIPT_SEQUENCE_INSTANCE(seq_Mayor_Drunk_Idle3)


// Fourth of the Mayor's drunken idles, which also ends in a random one.
short sq_idx_Mayor_Drunk_Idle4;
SCRIPT_SEQUENCE(seq_Mayor_Drunk_Idle4, char_script_Mayor, "Mayor_Drunk_Idle4", sq_idx_Mayor_Drunk_Idle4) // FUNCTION: SHH 0x10924e80

SCRIPT_SEQUENCE_INIT(seq_Mayor_Drunk_Idle4) // FUNCTION: SHH 0x10924ed0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM05"));
	m_animName = "MYR_Dialog_Drunk_Idle4";


SCRIPT_SEQUENCE_EVENTS(seq_Mayor_Drunk_Idle4) // FUNCTION: SHH 0x10924f50
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle4, char_script_Mayor, TDummyCondition condition, ) // FUNCTION: SHH 0x10925010
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle4, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) // FUNCTION: SHH 0x10925030


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle4, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Mayor_GetRandom_Idle(), 0, 10, true);) // FUNCTION: SHH 0x10925070


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle4, char_script_Mayor, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109250a0
SCRIPT_SEQUENCE_TICK(seq_Mayor_Drunk_Idle4, char_script_Mayor) // FUNCTION: SHH 0x109250c0

SCRIPT_SEQUENCE_INSTANCE(seq_Mayor_Drunk_Idle4)


// The Mayor turns around with the wine bottle in his hand, and goes on with a random drunken idle.
short sq_idx_Mayor_Turn_180;
SCRIPT_SEQUENCE(seq_Mayor_Turn_180, char_script_Mayor, "Mayor_Turn_180", sq_idx_Mayor_Turn_180) // FUNCTION: SHH 0x109250f0

SCRIPT_SEQUENCE_INIT(seq_Mayor_Turn_180) // FUNCTION: SHH 0x10925140
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM05"));
	m_animName = "MYR_TurnToFace180";


SCRIPT_SEQUENCE_EVENTS(seq_Mayor_Turn_180) // FUNCTION: SHH 0x109251c0
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Turn_180, char_script_Mayor, TDummyCondition condition, ) // FUNCTION: SHH 0x10925280
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Turn_180, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) // FUNCTION: SHH 0x109252a0


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Turn_180, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Mayor_GetRandom_Idle(), 0, 10, true);) // FUNCTION: SHH 0x109252e0


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Turn_180, char_script_Mayor, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10925310
SCRIPT_SEQUENCE_TICK(seq_Mayor_Turn_180, char_script_Mayor) // FUNCTION: SHH 0x10925330

SCRIPT_SEQUENCE_INSTANCE(seq_Mayor_Turn_180)

// The Mayor stands less drunk during the dialogue, in a loop: the pose between his gestures. Holds the wine
// bottle.
short sq_idx_Mayor_Drunk_Dialogue_Idle;
SCRIPT_SEQUENCE(seq_Mayor_Drunk_Dialogue_Idle, char_script_Mayor, "Mayor_Drunk_Dialogue_Idle", sq_idx_Mayor_Drunk_Dialogue_Idle) // FUNCTION: SHH 0x10925360

SCRIPT_SEQUENCE_INIT(seq_Mayor_Drunk_Dialogue_Idle) // FUNCTION: SHH 0x109253b0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("levelM05"));
	m_animName = "myr_dialog_lessdrunk";


SCRIPT_SEQUENCE_EVENTS(seq_Mayor_Drunk_Dialogue_Idle) // FUNCTION: SHH 0x10925440
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Dialogue_Idle, char_script_Mayor, TDummyCondition condition, ) // FUNCTION: SHH 0x109254e0
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Dialogue_Idle, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) // FUNCTION: SHH 0x10925500


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Dialogue_Idle, char_script_Mayor, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10925540
SCRIPT_SEQUENCE_TICK(seq_Mayor_Drunk_Dialogue_Idle, char_script_Mayor) // FUNCTION: SHH 0x10925560

SCRIPT_SEQUENCE_INSTANCE(seq_Mayor_Drunk_Dialogue_Idle)























// Gestures of the Mayor during the dialogue, starting with a look to the right. Each clip plays once with the
// wine bottle in his hand, and returns to the dialogue idle loop.
short sq_idx_MYR_C_M_LookR;
SCRIPT_SEQUENCE(seq_MYR_C_M_LookR, char_script_Mayor, "MYR_C_M_LookR", sq_idx_MYR_C_M_LookR) SCRIPT_SEQUENCE_INIT(seq_MYR_C_M_LookR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Cas_Medm_LkR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_C_M_LookR) SCRIPT_SEQUENCE_EVENT(seq_MYR_C_M_LookR, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_C_M_LookR, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_C_M_LookR, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_C_M_LookR, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_C_M_LookR) short sq_idx_MYR_C_S_HeadBobble; // FUNCTION: SHH 0x10925590 // FUNCTION: SHH 0x109255e0 // FUNCTION: SHH 0x10925670 // FUNCTION: SHH 0x109256f0 // FUNCTION: SHH 0x10925710 // FUNCTION: SHH 0x10925750 // FUNCTION: SHH 0x10925780
SCRIPT_SEQUENCE(seq_MYR_C_S_HeadBobble, char_script_Mayor, "MYR_C_S_HeadBobble", sq_idx_MYR_C_S_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_MYR_C_S_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Cas_Subt_HdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_C_S_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_MYR_C_S_HeadBobble, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_C_S_HeadBobble, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_C_S_HeadBobble, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_C_S_HeadBobble, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_C_S_HeadBobble) short sq_idx_MYR_B_L_LeftHandSwingUp; // FUNCTION: SHH 0x109257b0 // FUNCTION: SHH 0x10925800 // FUNCTION: SHH 0x10925890 // FUNCTION: SHH 0x10925910 // FUNCTION: SHH 0x10925930 // FUNCTION: SHH 0x10925970 // FUNCTION: SHH 0x109259a0
SCRIPT_SEQUENCE(seq_MYR_B_L_LeftHandSwingUp, char_script_Mayor, "MYR_B_L_LeftHandSwingUp", sq_idx_MYR_B_L_LeftHandSwingUp) SCRIPT_SEQUENCE_INIT(seq_MYR_B_L_LeftHandSwingUp) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Loud_LHndSwngUp"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_L_LeftHandSwingUp) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_L_LeftHandSwingUp, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_L_LeftHandSwingUp, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_L_LeftHandSwingUp, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_L_LeftHandSwingUp, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_L_LeftHandSwingUp) short sq_idx_MYR_B_L_Shrug; // FUNCTION: SHH 0x109259d0 // FUNCTION: SHH 0x10925a20 // FUNCTION: SHH 0x10925ab0 // FUNCTION: SHH 0x10925b30 // FUNCTION: SHH 0x10925b50 // FUNCTION: SHH 0x10925b90 // FUNCTION: SHH 0x10925bc0
SCRIPT_SEQUENCE(seq_MYR_B_L_Shrug, char_script_Mayor, "MYR_B_L_Shrug", sq_idx_MYR_B_L_Shrug) SCRIPT_SEQUENCE_INIT(seq_MYR_B_L_Shrug) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Loud_Shrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_L_Shrug) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_L_Shrug, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_L_Shrug, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_L_Shrug, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_L_Shrug, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_L_Shrug) short sq_idx_MYR_B_M_HeadNod; // FUNCTION: SHH 0x10925bf0 // FUNCTION: SHH 0x10925c40 // FUNCTION: SHH 0x10925cd0 // FUNCTION: SHH 0x10925d50 // FUNCTION: SHH 0x10925d70 // FUNCTION: SHH 0x10925db0 // FUNCTION: SHH 0x10925de0
SCRIPT_SEQUENCE(seq_MYR_B_M_HeadNod, char_script_Mayor, "MYR_B_M_HeadNod", sq_idx_MYR_B_M_HeadNod) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_HeadNod) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_HdNod"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_HeadNod) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_HeadNod, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_HeadNod, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_HeadNod, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_HeadNod, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_HeadNod) short sq_idx_MYR_B_M_LeanF_HeadBobble; // FUNCTION: SHH 0x10925e10 // FUNCTION: SHH 0x10925e60 // FUNCTION: SHH 0x10925ef0 // FUNCTION: SHH 0x10925f70 // FUNCTION: SHH 0x10925f90 // FUNCTION: SHH 0x10925fd0 // FUNCTION: SHH 0x10926000
SCRIPT_SEQUENCE(seq_MYR_B_M_LeanF_HeadBobble, char_script_Mayor, "MYR_B_M_LeanF_HeadBobble", sq_idx_MYR_B_M_LeanF_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_LeanF_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_LeanFwdHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_LeanF_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LeanF_HeadBobble, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LeanF_HeadBobble, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LeanF_HeadBobble, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_LeanF_HeadBobble, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_LeanF_HeadBobble) short sq_idx_MYR_B_M_LookL; // FUNCTION: SHH 0x10926030 // FUNCTION: SHH 0x10926080 // FUNCTION: SHH 0x10926110 // FUNCTION: SHH 0x10926190 // FUNCTION: SHH 0x109261b0 // FUNCTION: SHH 0x109261f0 // FUNCTION: SHH 0x10926220
SCRIPT_SEQUENCE(seq_MYR_B_M_LookL, char_script_Mayor, "MYR_B_M_LookL", sq_idx_MYR_B_M_LookL) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_LookL) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_LkL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_LookL) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookL, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookL, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookL, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_LookL, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_LookL) short sq_idx_MYR_B_M_LookR; // FUNCTION: SHH 0x10926250 // FUNCTION: SHH 0x109262a0 // FUNCTION: SHH 0x10926330 // FUNCTION: SHH 0x109263b0 // FUNCTION: SHH 0x109263d0 // FUNCTION: SHH 0x10926410 // FUNCTION: SHH 0x10926440
SCRIPT_SEQUENCE(seq_MYR_B_M_LookR, char_script_Mayor, "MYR_B_M_LookR", sq_idx_MYR_B_M_LookR) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_LookR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_LkR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_LookR) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookR, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookR, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookR, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_LookR, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_LookR) short sq_idx_MYR_B_M_LookR_HeadBobble; // FUNCTION: SHH 0x10926470 // FUNCTION: SHH 0x109264c0 // FUNCTION: SHH 0x10926550 // FUNCTION: SHH 0x109265d0 // FUNCTION: SHH 0x109265f0 // FUNCTION: SHH 0x10926630 // FUNCTION: SHH 0x10926660
SCRIPT_SEQUENCE(seq_MYR_B_M_LookR_HeadBobble, char_script_Mayor, "MYR_B_M_LookR_HeadBobble", sq_idx_MYR_B_M_LookR_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_LookR_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_LkRHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_LookR_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookR_HeadBobble, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookR_HeadBobble, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookR_HeadBobble, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_LookR_HeadBobble, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_LookR_HeadBobble) short sq_idx_MYR_B_M_LeanF_HeadBobbleVar; // FUNCTION: SHH 0x10926690 // FUNCTION: SHH 0x109266e0 // FUNCTION: SHH 0x10926770 // FUNCTION: SHH 0x109267f0 // FUNCTION: SHH 0x10926810 // FUNCTION: SHH 0x10926850 // FUNCTION: SHH 0x10926880
SCRIPT_SEQUENCE(seq_MYR_B_M_LeanF_HeadBobbleVar, char_script_Mayor, "MYR_B_M_LeanF_HeadBobbleVar", sq_idx_MYR_B_M_LeanF_HeadBobbleVar) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_LeanF_HeadBobbleVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_LnFwdHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_LeanF_HeadBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LeanF_HeadBobbleVar, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LeanF_HeadBobbleVar, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LeanF_HeadBobbleVar, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_LeanF_HeadBobbleVar, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_LeanF_HeadBobbleVar) short sq_idx_MYR_B_M_PointDismiss; // FUNCTION: SHH 0x109268b0 // FUNCTION: SHH 0x10926900 // FUNCTION: SHH 0x10926990 // FUNCTION: SHH 0x10926a10 // FUNCTION: SHH 0x10926a30 // FUNCTION: SHH 0x10926a70 // FUNCTION: SHH 0x10926aa0
SCRIPT_SEQUENCE(seq_MYR_B_M_PointDismiss, char_script_Mayor, "MYR_B_M_PointDismiss", sq_idx_MYR_B_M_PointDismiss) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_PointDismiss) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_PointDismiss"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_PointDismiss) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_PointDismiss, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_PointDismiss, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_PointDismiss, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_PointDismiss, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_PointDismiss) short sq_idx_MYR_B_M_ShrugVar; // FUNCTION: SHH 0x10926ad0 // FUNCTION: SHH 0x10926b20 // FUNCTION: SHH 0x10926bb0 // FUNCTION: SHH 0x10926c30 // FUNCTION: SHH 0x10926c50 // FUNCTION: SHH 0x10926c90 // FUNCTION: SHH 0x10926cc0
SCRIPT_SEQUENCE(seq_MYR_B_M_ShrugVar, char_script_Mayor, "MYR_B_M_ShrugVar", sq_idx_MYR_B_M_ShrugVar) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_ShrugVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_Shrg2"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_ShrugVar) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_ShrugVar, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_ShrugVar, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_ShrugVar, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_ShrugVar, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_ShrugVar) short sq_idx_MYR_B_M_Shrug; // FUNCTION: SHH 0x10926cf0 // FUNCTION: SHH 0x10926d40 // FUNCTION: SHH 0x10926dd0 // FUNCTION: SHH 0x10926e50 // FUNCTION: SHH 0x10926e70 // FUNCTION: SHH 0x10926eb0 // FUNCTION: SHH 0x10926ee0
SCRIPT_SEQUENCE(seq_MYR_B_M_Shrug, char_script_Mayor, "MYR_B_M_Shrug", sq_idx_MYR_B_M_Shrug) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_Shrug) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_Shrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_Shrug) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_Shrug, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_Shrug, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_Shrug, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_Shrug, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_Shrug) short sq_idx_MYR_B_M_ShrugWaveDismiss; // FUNCTION: SHH 0x10926f10 // FUNCTION: SHH 0x10926f60 // FUNCTION: SHH 0x10926ff0 // FUNCTION: SHH 0x10927070 // FUNCTION: SHH 0x10927090 // FUNCTION: SHH 0x109270d0 // FUNCTION: SHH 0x10927100
SCRIPT_SEQUENCE(seq_MYR_B_M_ShrugWaveDismiss, char_script_Mayor, "MYR_B_M_ShrugWaveDismiss", sq_idx_MYR_B_M_ShrugWaveDismiss) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_ShrugWaveDismiss) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_ShrgWaveDismiss"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_ShrugWaveDismiss) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_ShrugWaveDismiss, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_ShrugWaveDismiss, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_ShrugWaveDismiss, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_ShrugWaveDismiss, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_ShrugWaveDismiss) // FUNCTION: SHH 0x10927130 // FUNCTION: SHH 0x10927180 // FUNCTION: SHH 0x10927210 // FUNCTION: SHH 0x10927290 // FUNCTION: SHH 0x109272b0 // FUNCTION: SHH 0x109272f0 // FUNCTION: SHH 0x10927320
