// SHV_Curtis_SeqDialogue.cpp
#include "SHV_CurtisCharacter.h"
#include "AutoGenCharSeq.h"

// Curtis's idle loop while he talks to the player with the revolver at hand (level M04). The gestures below
// return to it.
short sq_idx_CUR_Gun_Dialogue_Idle;
SCRIPT_SEQUENCE(seq_CUR_Gun_Dialogue_Idle, char_script_Curtis, "CUR_Gun_Dialogue_Idle", sq_idx_CUR_Gun_Dialogue_Idle) // FUNCTION: SHH 0x108fece0

SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_Dialogue_Idle) // FUNCTION: SHH 0x108fed30
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("charCurtis & levelM04"));
	m_animName = "cts_revolver_dialog_idle";


SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_Dialogue_Idle) // FUNCTION: SHH 0x108fedc0
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Dialogue_Idle, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH 0x108fee40
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Dialogue_Idle, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108fee60
SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_Dialogue_Idle, char_script_Curtis) // FUNCTION: SHH 0x108fee80

SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_Dialogue_Idle)


// Turns Curtis from the conversation back to the revolver, then goes on to the CUR_Gun_Examine_Idle loop.
short sq_idx_CUR_Gun_Dialogue_To_Examine;
SCRIPT_SEQUENCE(seq_CUR_Gun_Dialogue_To_Examine, char_script_Curtis, "CUR_Gun_Dialogue_To_Examine", sq_idx_CUR_Gun_Dialogue_To_Examine) // FUNCTION: SHH 0x108feeb0

SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_Dialogue_To_Examine) // FUNCTION: SHH 0x108fef00
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charCurtis & levelM04"));
	m_animName = "cts_revolver_dialogtoexamine";


SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_Dialogue_To_Examine) // FUNCTION: SHH 0x108fef80
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Dialogue_To_Examine, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH 0x108ff020
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Dialogue_To_Examine, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Examine_Idle, 0, 10, false);) // FUNCTION: SHH 0x108ff040


	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Dialogue_To_Examine, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108ff070
SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_Dialogue_To_Examine, char_script_Curtis) // FUNCTION: SHH 0x108ff090

SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_Dialogue_To_Examine)

// Loop of Curtis examining the revolver when he is not talking. Puts the revolver in his hand and a cigarette
// on him at the start.
short sq_idx_CUR_Gun_Examine_Idle;
SCRIPT_SEQUENCE(seq_CUR_Gun_Examine_Idle, char_script_Curtis, "CUR_Gun_Examine_Idle", sq_idx_CUR_Gun_Examine_Idle) // FUNCTION: SHH 0x108ff0c0

SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_Examine_Idle) // FUNCTION: SHH 0x108ff110
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("charCurtis & levelM04"));
	m_animName = "cts_revolver_examine_idle";


SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_Examine_Idle) // FUNCTION: SHH 0x108ff1a0
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Examine_Idle, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH 0x108ff240
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Examine_Idle, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M04_Revolver_Curtis"), true, 0, false); c.Item_AttachToOwner("Cigarette");) // FUNCTION: SHH 0x108ff260



	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Examine_Idle, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108ff2a0
SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_Examine_Idle, char_script_Curtis) // FUNCTION: SHH 0x108ff2c0

SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_Examine_Idle)


// Turns Curtis from the revolver to the player for a conversation, then goes on to CUR_Gun_Dialogue_Idle.
short sq_idx_CUR_Gun_Examine_To_Dialogue;
SCRIPT_SEQUENCE(seq_CUR_Gun_Examine_To_Dialogue, char_script_Curtis, "CUR_Gun_Examine_To_Dialogue", sq_idx_CUR_Gun_Examine_To_Dialogue) // FUNCTION: SHH 0x108ff2f0

SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_Examine_To_Dialogue) // FUNCTION: SHH 0x108ff340
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charCurtis & levelM04"));
	m_animName = "cts_revolver_examinetodialog";


SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_Examine_To_Dialogue) // FUNCTION: SHH 0x108ff3c0
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Examine_To_Dialogue, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH 0x108ff460
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Examine_To_Dialogue, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) // FUNCTION: SHH 0x108ff480


	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Examine_To_Dialogue, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108ff4b0
SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_Examine_To_Dialogue, char_script_Curtis) // FUNCTION: SHH 0x108ff4d0

SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_Examine_To_Dialogue)






















// Curtis's gestures for the revolver conversation, one per line; each returns to CUR_Gun_Dialogue_Idle. In the
// names, A, C and B stand for aggressive, casual and regular, and M and S for a medium or a subtle movement.
short sq_idx_CUR_Gun_A_M_Shrug;
SCRIPT_SEQUENCE(seq_CUR_Gun_A_M_Shrug, char_script_Curtis, "CUR_Gun_A_M_Shrug", sq_idx_CUR_Gun_A_M_Shrug) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_A_M_Shrug) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_agg_medm_shrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_A_M_Shrug) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_A_M_Shrug, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_A_M_Shrug, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_A_M_Shrug, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_A_M_Shrug) short sq_idx_CUR_Gun_C_M_DblPalmShrugNod; // FUNCTION: SHH 0x108ff500 // FUNCTION: SHH 0x108ff550 // FUNCTION: SHH 0x108ff5e0 // FUNCTION: SHH 0x108ff640 // FUNCTION: SHH 0x108ff660 // FUNCTION: SHH 0x108ff690
SCRIPT_SEQUENCE(seq_CUR_Gun_C_M_DblPalmShrugNod, char_script_Curtis, "CUR_Gun_C_M_DblPalmShrugNod", sq_idx_CUR_Gun_C_M_DblPalmShrugNod) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_M_DblPalmShrugNod) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_medm_dblpalmshrgnod"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_M_DblPalmShrugNod) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_M_DblPalmShrugNod, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_M_DblPalmShrugNod, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_M_DblPalmShrugNod, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_M_DblPalmShrugNod) short sq_idx_CUR_Gun_C_M_HeadTiltR_Hold; // FUNCTION: SHH 0x108ff6c0 // FUNCTION: SHH 0x108ff710 // FUNCTION: SHH 0x108ff7a0 // FUNCTION: SHH 0x108ff800 // FUNCTION: SHH 0x108ff820 // FUNCTION: SHH 0x108ff850
SCRIPT_SEQUENCE(seq_CUR_Gun_C_M_HeadTiltR_Hold, char_script_Curtis, "CUR_Gun_C_M_HeadTiltR_Hold", sq_idx_CUR_Gun_C_M_HeadTiltR_Hold) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_M_HeadTiltR_Hold) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_medm_hdtiltrhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_M_HeadTiltR_Hold) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_M_HeadTiltR_Hold, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_M_HeadTiltR_Hold, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_M_HeadTiltR_Hold, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_M_HeadTiltR_Hold) short sq_idx_CUR_Gun_C_M_PalmUpDblBeat; // FUNCTION: SHH 0x108ff880 // FUNCTION: SHH 0x108ff8d0 // FUNCTION: SHH 0x108ff960 // FUNCTION: SHH 0x108ff9c0 // FUNCTION: SHH 0x108ff9e0 // FUNCTION: SHH 0x108ffa10
SCRIPT_SEQUENCE(seq_CUR_Gun_C_M_PalmUpDblBeat, char_script_Curtis, "CUR_Gun_C_M_PalmUpDblBeat", sq_idx_CUR_Gun_C_M_PalmUpDblBeat) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_M_PalmUpDblBeat) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_medm_palmupdblbeat"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_M_PalmUpDblBeat) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_M_PalmUpDblBeat, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_M_PalmUpDblBeat, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_M_PalmUpDblBeat, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_M_PalmUpDblBeat) short sq_idx_CUR_Gun_C_S_HeadBobble; // FUNCTION: SHH 0x108ffa40 // FUNCTION: SHH 0x108ffa90 // FUNCTION: SHH 0x108ffb20 // FUNCTION: SHH 0x108ffb80 // FUNCTION: SHH 0x108ffba0 // FUNCTION: SHH 0x108ffbd0
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadBobble, char_script_Curtis, "CUR_Gun_C_S_HeadBobble", sq_idx_CUR_Gun_C_S_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_hdbble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadBobble, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadBobble, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadBobble, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadBobble) short sq_idx_CUR_Gun_C_S_HeadDownShakeShrug; // FUNCTION: SHH 0x108ffc00 // FUNCTION: SHH 0x108ffc50 // FUNCTION: SHH 0x108ffce0 // FUNCTION: SHH 0x108ffd40 // FUNCTION: SHH 0x108ffd60 // FUNCTION: SHH 0x108ffd90
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadDownShakeShrug, char_script_Curtis, "CUR_Gun_C_S_HeadDownShakeShrug", sq_idx_CUR_Gun_C_S_HeadDownShakeShrug) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadDownShakeShrug) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_hddwnrshkeshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadDownShakeShrug) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadDownShakeShrug, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadDownShakeShrug, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadDownShakeShrug, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadDownShakeShrug) short sq_idx_CUR_Gun_C_S_HeadNodBobble; // FUNCTION: SHH 0x108ffdc0 // FUNCTION: SHH 0x108ffe10 // FUNCTION: SHH 0x108ffea0 // FUNCTION: SHH 0x108fff00 // FUNCTION: SHH 0x108fff20 // FUNCTION: SHH 0x108fff50
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadNodBobble, char_script_Curtis, "CUR_Gun_C_S_HeadNodBobble", sq_idx_CUR_Gun_C_S_HeadNodBobble) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadNodBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_hdnodbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadNodBobble) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadNodBobble, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadNodBobble, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadNodBobble, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadNodBobble) short sq_idx_CUR_Gun_C_S_HeadShake; // FUNCTION: SHH 0x108fff80 // FUNCTION: SHH 0x108fffd0 // FUNCTION: SHH 0x10900060 // FUNCTION: SHH 0x109000c0 // FUNCTION: SHH 0x109000e0 // FUNCTION: SHH 0x10900110
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadShake, char_script_Curtis, "CUR_Gun_C_S_HeadShake", sq_idx_CUR_Gun_C_S_HeadShake) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_hdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadShake, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadShake, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadShake, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadShake) short sq_idx_CUR_Gun_C_S_HeadTiltBobble; // FUNCTION: SHH 0x10900140 // FUNCTION: SHH 0x10900190 // FUNCTION: SHH 0x10900220 // FUNCTION: SHH 0x10900280 // FUNCTION: SHH 0x109002a0 // FUNCTION: SHH 0x109002d0
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadTiltBobble, char_script_Curtis, "CUR_Gun_C_S_HeadTiltBobble", sq_idx_CUR_Gun_C_S_HeadTiltBobble) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadTiltBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_hdtiltbble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadTiltBobble) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadTiltBobble, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadTiltBobble, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadTiltBobble, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadTiltBobble) short sq_idx_CUR_Gun_C_S_HeadTiltBobbleVar; // FUNCTION: SHH 0x10900300 // FUNCTION: SHH 0x10900350 // FUNCTION: SHH 0x109003e0 // FUNCTION: SHH 0x10900440 // FUNCTION: SHH 0x10900460 // FUNCTION: SHH 0x10900490
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadTiltBobbleVar, char_script_Curtis, "CUR_Gun_C_S_HeadTiltBobbleVar", sq_idx_CUR_Gun_C_S_HeadTiltBobbleVar) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadTiltBobbleVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_hdtiltbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadTiltBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadTiltBobbleVar, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadTiltBobbleVar, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadTiltBobbleVar, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadTiltBobbleVar) short sq_idx_CUR_Gun_C_S_HeadTiltHold; // FUNCTION: SHH 0x109004c0 // FUNCTION: SHH 0x10900510 // FUNCTION: SHH 0x109005a0 // FUNCTION: SHH 0x10900600 // FUNCTION: SHH 0x10900620 // FUNCTION: SHH 0x10900650
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadTiltHold, char_script_Curtis, "CUR_Gun_C_S_HeadTiltHold", sq_idx_CUR_Gun_C_S_HeadTiltHold) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadTiltHold) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_hdtilthld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadTiltHold) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadTiltHold, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadTiltHold, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadTiltHold, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadTiltHold) short sq_idx_CUR_Gun_C_S_LookL_HeadShake; // FUNCTION: SHH 0x10900680 // FUNCTION: SHH 0x109006d0 // FUNCTION: SHH 0x10900760 // FUNCTION: SHH 0x109007c0 // FUNCTION: SHH 0x109007e0 // FUNCTION: SHH 0x10900810
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_LookL_HeadShake, char_script_Curtis, "CUR_Gun_C_S_LookL_HeadShake", sq_idx_CUR_Gun_C_S_LookL_HeadShake) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_LookL_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_lklhdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_LookL_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_LookL_HeadShake, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_LookL_HeadShake, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_LookL_HeadShake, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_LookL_HeadShake) short sq_idx_CUR_Gun_C_S_PalmOut; // FUNCTION: SHH 0x10900840 // FUNCTION: SHH 0x10900890 // FUNCTION: SHH 0x10900920 // FUNCTION: SHH 0x10900980 // FUNCTION: SHH 0x109009a0 // FUNCTION: SHH 0x109009d0
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_PalmOut, char_script_Curtis, "CUR_Gun_C_S_PalmOut", sq_idx_CUR_Gun_C_S_PalmOut) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_PalmOut) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_palmout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_PalmOut) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_PalmOut, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_PalmOut, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_PalmOut, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_PalmOut) short sq_idx_CUR_Gun_C_S_PalmsOut; // FUNCTION: SHH 0x10900a00 // FUNCTION: SHH 0x10900a50 // FUNCTION: SHH 0x10900ae0 // FUNCTION: SHH 0x10900b40 // FUNCTION: SHH 0x10900b60 // FUNCTION: SHH 0x10900b90
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_PalmsOut, char_script_Curtis, "CUR_Gun_C_S_PalmsOut", sq_idx_CUR_Gun_C_S_PalmsOut) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_PalmsOut) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_palmsout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_PalmsOut) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_PalmsOut, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_PalmsOut, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_PalmsOut, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_PalmsOut) short sq_idx_CUR_Gun_C_S_PalmsOutLeanBack; // FUNCTION: SHH 0x10900bc0 // FUNCTION: SHH 0x10900c10 // FUNCTION: SHH 0x10900ca0 // FUNCTION: SHH 0x10900d00 // FUNCTION: SHH 0x10900d20 // FUNCTION: SHH 0x10900d50
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_PalmsOutLeanBack, char_script_Curtis, "CUR_Gun_C_S_PalmsOutLeanBack", sq_idx_CUR_Gun_C_S_PalmsOutLeanBack) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_PalmsOutLeanBack) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_palmsoutlnbckhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_PalmsOutLeanBack) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_PalmsOutLeanBack, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_PalmsOutLeanBack, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_PalmsOutLeanBack, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_PalmsOutLeanBack) short sq_idx_CUR_Gun_C_S_PalmsShrug; // FUNCTION: SHH 0x10900d80 // FUNCTION: SHH 0x10900dd0 // FUNCTION: SHH 0x10900e60 // FUNCTION: SHH 0x10900ec0 // FUNCTION: SHH 0x10900ee0 // FUNCTION: SHH 0x10900f10
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_PalmsShrug, char_script_Curtis, "CUR_Gun_C_S_PalmsShrug", sq_idx_CUR_Gun_C_S_PalmsShrug) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_PalmsShrug) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_palmsshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_PalmsShrug) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_PalmsShrug, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_PalmsShrug, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_PalmsShrug, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_PalmsShrug) short sq_idx_CUR_Gun_C_S_HeadNodDownUp; // FUNCTION: SHH 0x10900f40 // FUNCTION: SHH 0x10900f90 // FUNCTION: SHH 0x10901020 // FUNCTION: SHH 0x10901080 // FUNCTION: SHH 0x109010a0 // FUNCTION: SHH 0x109010d0
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadNodDownUp, char_script_Curtis, "CUR_Gun_C_S_HeadNodDownUp", sq_idx_CUR_Gun_C_S_HeadNodDownUp) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadNodDownUp) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_singhdnoddownup"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadNodDownUp) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadNodDownUp, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadNodDownUp, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadNodDownUp, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadNodDownUp) short sq_idx_CUR_Gun_C_S_HeadNodDownUpVar; // FUNCTION: SHH 0x10901100 // FUNCTION: SHH 0x10901150 // FUNCTION: SHH 0x109011e0 // FUNCTION: SHH 0x10901240 // FUNCTION: SHH 0x10901260 // FUNCTION: SHH 0x10901290
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadNodDownUpVar, char_script_Curtis, "CUR_Gun_C_S_HeadNodDownUpVar", sq_idx_CUR_Gun_C_S_HeadNodDownUpVar) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadNodDownUpVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_singhdnoddwnup1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadNodDownUpVar) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadNodDownUpVar, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadNodDownUpVar, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadNodDownUpVar, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadNodDownUpVar) short sq_idx_CUR_Gun_C_S_HeadNodUpDown; // FUNCTION: SHH 0x109012c0 // FUNCTION: SHH 0x10901310 // FUNCTION: SHH 0x109013a0 // FUNCTION: SHH 0x10901400 // FUNCTION: SHH 0x10901420 // FUNCTION: SHH 0x10901450
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadNodUpDown, char_script_Curtis, "CUR_Gun_C_S_HeadNodUpDown", sq_idx_CUR_Gun_C_S_HeadNodUpDown) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadNodUpDown) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_singhdnodupdwn"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadNodUpDown) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadNodUpDown, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadNodUpDown, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadNodUpDown, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadNodUpDown) short sq_idx_CUR_Gun_C_S_SlightBodySway; // FUNCTION: SHH 0x10901480 // FUNCTION: SHH 0x109014d0 // FUNCTION: SHH 0x10901560 // FUNCTION: SHH 0x109015c0 // FUNCTION: SHH 0x109015e0 // FUNCTION: SHH 0x10901610
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_SlightBodySway, char_script_Curtis, "CUR_Gun_C_S_SlightBodySway", sq_idx_CUR_Gun_C_S_SlightBodySway) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_SlightBodySway) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_slightbodysway"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_SlightBodySway) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_SlightBodySway, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_SlightBodySway, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_SlightBodySway, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_SlightBodySway) short sq_idx_CUR_Gun_B_M_ArmsShrugHeadBob; // FUNCTION: SHH 0x10901640 // FUNCTION: SHH 0x10901690 // FUNCTION: SHH 0x10901720 // FUNCTION: SHH 0x10901780 // FUNCTION: SHH 0x109017a0 // FUNCTION: SHH 0x109017d0
SCRIPT_SEQUENCE(seq_CUR_Gun_B_M_ArmsShrugHeadBob, char_script_Curtis, "CUR_Gun_B_M_ArmsShrugHeadBob", sq_idx_CUR_Gun_B_M_ArmsShrugHeadBob) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_B_M_ArmsShrugHeadBob) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_reg_medm_armsshrghdbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_B_M_ArmsShrugHeadBob) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_ArmsShrugHeadBob, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_ArmsShrugHeadBob, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_B_M_ArmsShrugHeadBob, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_B_M_ArmsShrugHeadBob) short sq_idx_CUR_Gun_B_M_HeadShakeHandsUp; // FUNCTION: SHH 0x10901800 // FUNCTION: SHH 0x10901850 // FUNCTION: SHH 0x109018e0 // FUNCTION: SHH 0x10901940 // FUNCTION: SHH 0x10901960 // FUNCTION: SHH 0x10901990
SCRIPT_SEQUENCE(seq_CUR_Gun_B_M_HeadShakeHandsUp, char_script_Curtis, "CUR_Gun_B_M_HeadShakeHandsUp", sq_idx_CUR_Gun_B_M_HeadShakeHandsUp) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_B_M_HeadShakeHandsUp) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_reg_medm_hdshkehndsupbeat"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_B_M_HeadShakeHandsUp) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_HeadShakeHandsUp, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_HeadShakeHandsUp, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_B_M_HeadShakeHandsUp, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_B_M_HeadShakeHandsUp) short sq_idx_CUR_Gun_B_M_HeadShakePalmsUp; // FUNCTION: SHH 0x109019c0 // FUNCTION: SHH 0x10901a10 // FUNCTION: SHH 0x10901aa0 // FUNCTION: SHH 0x10901b00 // FUNCTION: SHH 0x10901b20 // FUNCTION: SHH 0x10901b50
SCRIPT_SEQUENCE(seq_CUR_Gun_B_M_HeadShakePalmsUp, char_script_Curtis, "CUR_Gun_B_M_HeadShakePalmsUp", sq_idx_CUR_Gun_B_M_HeadShakePalmsUp) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_B_M_HeadShakePalmsUp) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_reg_medm_hdshkepalmsupbeat"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_B_M_HeadShakePalmsUp) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_HeadShakePalmsUp, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_HeadShakePalmsUp, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_B_M_HeadShakePalmsUp, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_B_M_HeadShakePalmsUp) short sq_idx_CUR_Gun_B_M_LookAround; // FUNCTION: SHH 0x10901b80 // FUNCTION: SHH 0x10901bd0 // FUNCTION: SHH 0x10901c60 // FUNCTION: SHH 0x10901cc0 // FUNCTION: SHH 0x10901ce0 // FUNCTION: SHH 0x10901d10
SCRIPT_SEQUENCE(seq_CUR_Gun_B_M_LookAround, char_script_Curtis, "CUR_Gun_B_M_LookAround", sq_idx_CUR_Gun_B_M_LookAround) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_B_M_LookAround) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_reg_medm_lkarnd"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_B_M_LookAround) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_LookAround, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_LookAround, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_B_M_LookAround, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_B_M_LookAround) short sq_idx_CUR_Gun_B_M_LookAroundShrug; // FUNCTION: SHH 0x10901d40 // FUNCTION: SHH 0x10901d90 // FUNCTION: SHH 0x10901e20 // FUNCTION: SHH 0x10901e80 // FUNCTION: SHH 0x10901ea0 // FUNCTION: SHH 0x10901ed0
SCRIPT_SEQUENCE(seq_CUR_Gun_B_M_LookAroundShrug, char_script_Curtis, "CUR_Gun_B_M_LookAroundShrug", sq_idx_CUR_Gun_B_M_LookAroundShrug) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_B_M_LookAroundShrug) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_reg_medm_lkarndshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_B_M_LookAroundShrug) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_LookAroundShrug, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_LookAroundShrug, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_B_M_LookAroundShrug, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_B_M_LookAroundShrug) short sq_idx_CUR_Gun_B_M_ShoulderShrugShake; // FUNCTION: SHH 0x10901f00 // FUNCTION: SHH 0x10901f50 // FUNCTION: SHH 0x10901fe0 // FUNCTION: SHH 0x10902040 // FUNCTION: SHH 0x10902060 // FUNCTION: SHH 0x10902090
SCRIPT_SEQUENCE(seq_CUR_Gun_B_M_ShoulderShrugShake, char_script_Curtis, "CUR_Gun_B_M_ShoulderShrugShake", sq_idx_CUR_Gun_B_M_ShoulderShrugShake) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_B_M_ShoulderShrugShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_reg_medm_shldrshrghdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_B_M_ShoulderShrugShake) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_ShoulderShrugShake, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_ShoulderShrugShake, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_B_M_ShoulderShrugShake, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_B_M_ShoulderShrugShake) short sq_idx_CUR_Gun_B_M_Shrug; // FUNCTION: SHH 0x109020c0 // FUNCTION: SHH 0x10902110 // FUNCTION: SHH 0x109021a0 // FUNCTION: SHH 0x10902200 // FUNCTION: SHH 0x10902220 // FUNCTION: SHH 0x10902250
SCRIPT_SEQUENCE(seq_CUR_Gun_B_M_Shrug, char_script_Curtis, "CUR_Gun_B_M_Shrug", sq_idx_CUR_Gun_B_M_Shrug) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_B_M_Shrug) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_reg_medm_shrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_B_M_Shrug) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_Shrug, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_Shrug, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_B_M_Shrug, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_B_M_Shrug) short sq_idx_CUR_Gun_B_S_LeanBack; // FUNCTION: SHH 0x10902280 // FUNCTION: SHH 0x109022d0 // FUNCTION: SHH 0x10902360 // FUNCTION: SHH 0x109023c0 // FUNCTION: SHH 0x109023e0 // FUNCTION: SHH 0x10902410
SCRIPT_SEQUENCE(seq_CUR_Gun_B_S_LeanBack, char_script_Curtis, "CUR_Gun_B_S_LeanBack", sq_idx_CUR_Gun_B_S_LeanBack) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_B_S_LeanBack) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_reg_subt_leanbck"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_B_S_LeanBack) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_S_LeanBack, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_S_LeanBack, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_B_S_LeanBack, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_B_S_LeanBack) // FUNCTION: SHH 0x10902440 // FUNCTION: SHH 0x10902490 // FUNCTION: SHH 0x10902520 // FUNCTION: SHH 0x10902580 // FUNCTION: SHH 0x109025a0 // FUNCTION: SHH 0x109025d0



// Curtis examines the clock, with the clock in his hand and a cigarette on him. Alternates with
// CUR_Clock_Examine_Idle2.
short sq_idx_CUR_Clock_Examine_Idle;
SCRIPT_SEQUENCE(seq_CUR_Clock_Examine_Idle, char_script_Curtis, "CUR_Clock_Examine_Idle", sq_idx_CUR_Clock_Examine_Idle) // FUNCTION: SHH 0x10902600

SCRIPT_SEQUENCE_INIT(seq_CUR_Clock_Examine_Idle) // FUNCTION: SHH 0x10902650
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "cts_clock_examine1";
	m_ScriptBinds.Add(TString("charCurtis & levelM04"));

SCRIPT_SEQUENCE_EVENTS(seq_CUR_Clock_Examine_Idle) // FUNCTION: SHH 0x109026d0
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Examine_Idle, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH 0x10902790
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Examine_Idle, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M04_Clock"), true, 0, false); c.Item_AttachToOwner("Cigarette");) // FUNCTION: SHH 0x109027b0



	SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Examine_Idle, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Clock_Examine_Idle2, 0, 10, false);) // FUNCTION: SHH 0x109027f0


	SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Examine_Idle, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10902820
SCRIPT_SEQUENCE_TICK(seq_CUR_Clock_Examine_Idle, char_script_Curtis) // FUNCTION: SHH 0x10902840

SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Clock_Examine_Idle)


// Second clip of Curtis examining the clock. Leads back to CUR_Clock_Examine_Idle.
short sq_idx_CUR_Clock_Examine_Idle2;
SCRIPT_SEQUENCE(seq_CUR_Clock_Examine_Idle2, char_script_Curtis, "CUR_Clock_Examine_Idle2", sq_idx_CUR_Clock_Examine_Idle2) // FUNCTION: SHH 0x10902870

SCRIPT_SEQUENCE_INIT(seq_CUR_Clock_Examine_Idle2) // FUNCTION: SHH 0x109028c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "cts_clock_examine2";
	m_ScriptBinds.Add(TString("charCurtis & levelM04"));

SCRIPT_SEQUENCE_EVENTS(seq_CUR_Clock_Examine_Idle2) // FUNCTION: SHH 0x10902940
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Examine_Idle2, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH 0x109029e0
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Examine_Idle2, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Clock_Examine_Idle, 0, 10, false);) // FUNCTION: SHH 0x10902a00


	SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Examine_Idle2, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10902a30
SCRIPT_SEQUENCE_TICK(seq_CUR_Clock_Examine_Idle2, char_script_Curtis) // FUNCTION: SHH 0x10902a50

SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Clock_Examine_Idle2)






















// Curtis listens to the clock, ponders over it or tinkers with it, one per line. Each returns to
// CUR_Clock_Examine_Idle.
short sq_idx_CUR_Clock_Listen;
SCRIPT_SEQUENCE(seq_CUR_Clock_Listen, char_script_Curtis, "CUR_Clock_Listen", sq_idx_CUR_Clock_Listen) SCRIPT_SEQUENCE_INIT(seq_CUR_Clock_Listen) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "cts_clock_listen"; m_speed = 1.0f; m_ScriptBinds.Add(TString("charCurtis & levelM04")); SCRIPT_SEQUENCE_EVENTS(seq_CUR_Clock_Listen) SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Listen, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Listen, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Clock_Examine_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Clock_Listen, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Clock_Listen) short sq_idx_CUR_Clock_Ponder; // FUNCTION: SHH 0x10902a80 // FUNCTION: SHH 0x10902ad0 // FUNCTION: SHH 0x10902b60 // FUNCTION: SHH 0x10902bc0 // FUNCTION: SHH 0x10902be0 // FUNCTION: SHH 0x10902c10
SCRIPT_SEQUENCE(seq_CUR_Clock_Ponder, char_script_Curtis, "CUR_Clock_Ponder", sq_idx_CUR_Clock_Ponder) SCRIPT_SEQUENCE_INIT(seq_CUR_Clock_Ponder) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "cts_clock_ponder"; m_speed = 1.0f; m_ScriptBinds.Add(TString("charCurtis & levelM04")); SCRIPT_SEQUENCE_EVENTS(seq_CUR_Clock_Ponder) SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Ponder, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Ponder, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Clock_Examine_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Clock_Ponder, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Clock_Ponder) short sq_idx_CUR_Clock_Tinker; // FUNCTION: SHH 0x10902c40 // FUNCTION: SHH 0x10902c90 // FUNCTION: SHH 0x10902d20 // FUNCTION: SHH 0x10902d80 // FUNCTION: SHH 0x10902da0 // FUNCTION: SHH 0x10902dd0
SCRIPT_SEQUENCE(seq_CUR_Clock_Tinker, char_script_Curtis, "CUR_Clock_Tinker", sq_idx_CUR_Clock_Tinker) SCRIPT_SEQUENCE_INIT(seq_CUR_Clock_Tinker) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "cts_clock_tinker"; m_speed = 1.0f; m_ScriptBinds.Add(TString("charCurtis & levelM04")); SCRIPT_SEQUENCE_EVENTS(seq_CUR_Clock_Tinker) SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Tinker, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Tinker, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Clock_Examine_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Clock_Tinker, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Clock_Tinker) // FUNCTION: SHH 0x10902e00 // FUNCTION: SHH 0x10902e50 // FUNCTION: SHH 0x10902ee0 // FUNCTION: SHH 0x10902f40 // FUNCTION: SHH 0x10902f60 // FUNCTION: SHH 0x10902f90
