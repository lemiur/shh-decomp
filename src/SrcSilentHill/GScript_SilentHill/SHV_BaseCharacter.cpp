#include "SHV_SwarmCharacter.h"
#include "StdRtti.h"
#include "SHV_HumanCharacter.h"
#include "SHV_BaseCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "SHV_BaseState_Interaction.h"
// flags: /DGCORE_IMPORT
// FUNCTION: SHH 0x10ada300 ?Init@?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAEXXZ

// FUNCTION: SHH 0x10ada320 ?Enter@?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAEXXZ

// FUNCTION: SHH 0x10ada390 ?Exit@?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAEXXZ

// FUNCTION: SHH 0x10ada3f0 ?SetAnim@?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAEXXZ

// FUNCTION: SHH 0x10ada410 ?ScoreControl@?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAE_NXZ

// FUNCTION: SHH 0x10ada430 ?ExecuteNavigation@?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAEXM@Z

// FUNCTION: SHH 0x10ada4b0 ?ExecuteMoves@?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAEXM@Z

// FUNCTION: SHH 0x10ada4d0 ?DuringCommitted@?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAEXM@Z

#include "../../SrcCore/GCore/GObjects/IObject.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"
// FUNCTION: SHH 0x10ada280 ?FindState@TScriptCharacter@scripting@@QBEHH@Z
// FUNCTION: SHH 0x10ada6d0 ??$rtti_cast@Uchar_script_Swarm@@@@YAPAUchar_script_Swarm@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10ada740 ??$rtti_cast@Uchar_script_Human@@@@YAPAUchar_script_Human@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10ada7b0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_BaseCharacter@@@scripting@@UAEPAUTScriptCharacter@2@XZ
#include "StdDynArray.hpp"



#include "AIBrain.h"
#include "../GGame_SilentHill/SHV_AIEnumValues.h"
#include "../../SrcCore/GCore/GObjects/CharScriptImplement.h"
#include "ICameraAnim.h"
#include "../../SrcCore/GCore/GObjects/IWoundManager.h"
#include "SHV_SequenceCategories.h"
#include "SHV_AlexCharacter.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/EGInterface.h"

static scripting::TScriptCharacterDefImpl<char_script_BaseCharacter> tmp_cs_BaseCharacter_("BaseCharacter");
bool char_script_BaseCharacter::m_unDeadStripped;
bool char_script_BaseCharacter::bKnife_Heavy = true; bool char_script_BaseCharacter::bKnife_Combo = true;
bool char_script_BaseCharacter::bKnife_Stun = true; bool char_script_BaseCharacter::bKnife_Finisher = true;
bool char_script_BaseCharacter::bKnife_Defense = true; bool char_script_BaseCharacter::bKnife_PerfectDefense = true;
bool char_script_BaseCharacter::bKnife_CounterAttack = true; bool char_script_BaseCharacter::bKnife_CounterStun = true;
bool char_script_BaseCharacter::bKnife_InstantFinisher = true;
bool char_script_BaseCharacter::bPipe_Heavy = true; bool char_script_BaseCharacter::bPipe_Combo = true;
bool char_script_BaseCharacter::bPipe_Stun = true; bool char_script_BaseCharacter::bPipe_Finisher = true;
bool char_script_BaseCharacter::bPipe_Defense = true; bool char_script_BaseCharacter::bPipe_PerfectDefense = true;
bool char_script_BaseCharacter::bPipe_CounterAttack = true; bool char_script_BaseCharacter::bPipe_CounterStun = true;
bool char_script_BaseCharacter::bPipe_InstantFinisher = true;
bool char_script_BaseCharacter::bAxe_Heavy = true; bool char_script_BaseCharacter::bAxe_Combo = true;
bool char_script_BaseCharacter::bAxe_Stun = true; bool char_script_BaseCharacter::bAxe_Finisher = true;
bool char_script_BaseCharacter::bAxe_Defense = true; bool char_script_BaseCharacter::bAxe_PerfectDefense = true;
bool char_script_BaseCharacter::bAxe_CounterAttack = true; bool char_script_BaseCharacter::bAxe_CounterStun = true;
bool char_script_BaseCharacter::bAxe_InstantFinisher = true;
bool char_script_BaseCharacter::bSaw_Heavy = true; bool char_script_BaseCharacter::bSaw_Combo = true;
bool char_script_BaseCharacter::bSaw_Stun = true; bool char_script_BaseCharacter::bSaw_Finisher = true;
bool char_script_BaseCharacter::bSaw_Defense = true; bool char_script_BaseCharacter::bSaw_PerfectDefense = true;
bool char_script_BaseCharacter::bSaw_CounterAttack = true; bool char_script_BaseCharacter::bSaw_CounterStun = true;
bool char_script_BaseCharacter::bSaw_InstantFinisher = true;
bool char_script_BaseCharacter::bFacingDisplayed;
bool char_script_BaseCharacter::bTargetDisplayed;
bool char_script_BaseCharacter::bFlashDisplayed;
bool char_script_BaseCharacter::bWallHitDisplayed;
bool char_script_BaseCharacter::bBumpDisplayed;
bool char_script_BaseCharacter::bTutorial_IsActive = false;
bool char_script_BaseCharacter::bPlayer_IsReadyForCombat = false;
int char_script_BaseCharacter::iBumpPollRate = 0;
bool char_script_BaseCharacter::bPlayer_PerfecDefenseIsUnlocked = false;
bool char_script_BaseCharacter::bDisallowCombatCam = false;
bool char_script_BaseCharacter::bBipedCanPry = false;
bool char_script_BaseCharacter::bFinishAsphyxia = false;
int char_script_BaseCharacter::iButtonPressCounter = 0;
int char_script_BaseCharacter::iButtonPressID = 0;
int char_script_BaseCharacter::iControlScheme = 0;
bool char_script_BaseCharacter::bUseStageTwoSepulCam = false;












// Points the script at the class data that all plain base characters share.
void char_script_BaseCharacter::SetupClassInfo() // FUNCTION: SHH 0x10abfcc0
{ static scripting::TScriptCharacterInfo classInfo; m_classInfo = &classInfo; }
void char_script_BaseCharacter::InitClassInfo() // FUNCTION: SHH 0x10abfd40
{ m_classInfo->m_initialized = true; SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter); m_classInfo->m_animPackages.Add("Obsolete"); m_classInfo->m_animPackages.Add("Grapple"); m_classInfo->m_animPackages.Add("Reaction"); m_classInfo->m_soundDir1 = "Common"; m_classInfo->m_soundDir2 = "Common"; }



// Gives the character its "interaction" state, which is active while it uses an object such as a ladder, a
// lever or a door, and during a dialogue. Derived classes either call this and add their own states, or replace
// the whole list.
void char_script_BaseCharacter::AddStates() // FUNCTION: SHH 0x10abfdd0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	TScriptState_interaction<char_script_BaseCharacter>* new_state_interaction = new TScriptState_interaction<char_script_BaseCharacter>(this); AddState(new_state_interaction);

}
void char_script_BaseCharacter::PreCache() // FUNCTION: SHH 0x10abfe80
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);

	c.SoundPreCache("Alex_Dodge_Water");
	c.SoundPreCache("hit_weapon_splash");

	c.FX_PreCache(TIDStringLiteral("IDS_FX_BLOOD_IMPACT_STAB01"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_BLOOD_TEAR01"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_BLOOD_REMOVE01"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LEAVES_TRELLIS01"));

	c.FX_PreCache(TIDStringLiteral("IDS_FX_WATER_WALK_SPLASH"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_WATER_RUN_SPLASH"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_WATER_ROLL_SPLASH"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_WATER_BODY_FALL-LG"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_WATER_ROLL_SPLASH02"));

	c.FX_PreCache(TIDStringLiteral("IDS_FX_DUST_HUMAN_DODGE_ROLL"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_DUST_HUMAN_BODY_FALL"));









	c.AnimCam_PreCache("CAM_ALX_OnBack_Recovery_180");


	c.AnimCam_PreCache("CAM_Asph_Finisher");


	c.AnimCam_PreCache("GA_ALX_Knife_FRL_Finisher_CAM");
	c.AnimCam_PreCache("GA_ALX_Pipe_FRL_Finisher_CAM");
	c.AnimCam_PreCache("GR_ALX_Saw_FRL_LSide_Finisher_CAM");
	c.AnimCam_PreCache("GA_ALX_Axe_FRL_Finisher_Cam");
	c.AnimCam_PreCache("GA_FRL_ArmMaul_Finisher_CAM");
	c.AnimCam_PreCache("GA_FRL_ArmMaul_DeathIdle_CAM");
	c.AnimCam_PreCache("GA_FRL_ArmMaul_KnockOff_CAM");
	c.AnimCam_PreCache("GA_FRL_ArmMaul_Pounce_CAM");
	c.AnimCam_PreCache("GA_FRL_ArmMaul_Shake_CAM");
	c.AnimCam_PreCache("GA_FRL_ArmMaul_ShakeHit_CAM");

	c.AnimCam_PreCache("GA_FRL_FrontMaul_DeathIdle_CAM");
	c.AnimCam_PreCache("GA_FRL_FrontMaul_Finisher_CAM");
	c.AnimCam_PreCache("GA_FRL_FrontMaul_KnockOff_CAM");
	c.AnimCam_PreCache("GA_FRL_FrontMaul_Pounce_CAM");
	c.AnimCam_PreCache("GA_FRL_FrontMaul_Shake_CAM");

	c.AnimCam_PreCache("GA_FRL_BackMaul_Dismount_CAM");
	c.AnimCam_PreCache("GA_FRL_BackMaul_Finisher_CAM");
	c.AnimCam_PreCache("GA_FRL_BackMaul_Pounce_CAM");
	c.AnimCam_PreCache("GA_FRL_BackMaul_Shake_CAM");
	c.AnimCam_PreCache("GA_FRL_BackMaul_DeathIdle_CAM");


	c.AnimCam_PreCache("GA_AHD_Choke_Finisher_CAM");
	c.AnimCam_PreCache("GA_AHD_Choke_DeathIdle_CAM");
	c.AnimCam_PreCache("GA_AHD_Choke_Grab_CAM");
	c.AnimCam_PreCache("GA_AHD_Choke_Hold_CAM");
	c.AnimCam_PreCache("GA_AHD_Choke_Release_CAM");
	c.AnimCam_PreCache("GA_ALX_Knife_AHD_Finisher_CAM");
	c.AnimCam_PreCache("GA_ALX_Pipe_AHD_Finisher_Cam");
	c.AnimCam_PreCache("GA_ALX_Axe_AHD_Finisher_CAM");
	c.AnimCam_PreCache("GA_ALX_Saw_AHD_Finisher_Cam");


	c.AnimCam_PreCache("GA_ALXNDL_Knife_Fnish_CAM");
	c.AnimCam_PreCache("GA_ALXNDL_Pipe_Finish_CAM");
	c.AnimCam_PreCache("GA_ALXNDL_Axe_Finish_CAM");


	c.AnimCam_PreCache("Cam_alx_knife_nrs_finisher");
	c.AnimCam_PreCache("Cam_alx_pipe_nrs_finisher");
	c.AnimCam_PreCache("Cam_Axe_NRS_Finisher");
	c.AnimCam_PreCache("Cam_alx_saw_nrs_finisher");


	c.AnimCam_PreCache("ga_alx_knife_sam_finisher_cam");
	c.AnimCam_PreCache("GA_ALX_Pipe_SAM_Finisher_CAM");
	c.AnimCam_PreCache("GA_ALX_Axe_SAM_Finisher_CAM");


	c.AnimCam_PreCache("Cam_alx_knife_smg_finisher");
	c.AnimCam_PreCache("Cam_alx_pipe_smg_finisher");
	c.AnimCam_PreCache("Cam_alx_axe_smg_finisher");


	c.AnimCam_PreCache("GA_ALX_Knife_ODR_Finisher_CAM");
	c.AnimCam_PreCache("GA_ALX_Pipe_ODR_Finisher_CAM");
	c.AnimCam_PreCache("GA_ALX_Axe_ODR_Finisher_CAM");










	c.AnimCam_PreCache("ims_alx_vault_cam");
	c.AnimCam_PreCache("ims_alx_lever_pull_cam");
	c.AnimCam_PreCache("IMS_ALX_ElecLever_Pull_cam");
	c.AnimCam_PreCache("ims_alx_gap_6ft_jump_cam");
	c.AnimCam_PreCache("ims_alx_push_4fth_6ft_cam");
	c.AnimCam_PreCache("ims_alx_push_fearreact_cam");
	c.AnimCam_PreCache("ims_alx_crouch_cam");
	c.AnimCam_PreCache("ims_helldoor_alx_openin_cam");
	c.AnimCam_PreCache("ims_alx_hole_bunnyreach_cam");
	c.AnimCam_PreCache("ims_alx_hole_struggle_cam");
	c.AnimCam_PreCache("ims_alx_hole_strug_bunnysucc_cam");
	c.AnimCam_PreCache("ims_alx_hole_strug_fail1_cam");
	c.AnimCam_PreCache("ims_alx_hole_strug_succ_cam");
	c.AnimCam_PreCache("ims_alx_hole_reach_cam");
	c.AnimCam_PreCache("ims_alx_hole_strug_keysucc_cam");

	c.AnimCam_PreCache("ims_alx_ledge_8ft_down_cam");
	c.AnimCam_PreCache("ims_alx_ledge_8ft_up_cam");
	c.AnimCam_PreCache("ims_alx_ledge_12ft_down_cam");
	c.AnimCam_PreCache("ims_alx_ledge_12ft_down_v2_cam");
	c.AnimCam_PreCache("ims_alx_ladder_12ft_climbdown_cam");
	c.AnimCam_PreCache("ims_alx_ladder_12ft_climbup_cam");
	c.AnimCam_PreCache("ims_alx_ladder_20ft_climbdown_cam");
	c.AnimCam_PreCache("ims_alx_ladder_20ft_climbup_cam");

	c.AnimCam_PreCache("ims_alx_fleshwall_in_cam");
	c.AnimCam_PreCache("IMS_ALX_FleshWall_Tug_CAM");
	c.AnimCam_PreCache("IMS_ALX_FleshWall_Struggle_CAM");
	c.AnimCam_PreCache("ims_alx_fleshwall_cut_cam");
	c.AnimCam_PreCache("ims_alx_fleshwall_idle_cam");
	c.AnimCam_PreCache("ims_alx_fleshwall_out_cam");

	c.AnimCam_PreCache("IMS_ALX_Pry_In_Cam");
	c.AnimCam_PreCache("IMS_ALX_Pry_Tug_Cam");
	c.AnimCam_PreCache("IMS_ALX_Pry_Cam");
	c.AnimCam_PreCache("IMS_ALX_Pry_Struggle_Cam");
	c.AnimCam_PreCache("IMS_ALX_Pry_Idle_Cam");
	c.AnimCam_PreCache("IMS_ALX_Pry_Out_Cam");

	c.AnimCam_PreCache("IMS_BoardedDoor_Idle_Cam");
	c.AnimCam_PreCache("IMS_BoardedDoor_Swing1_Cam");
	c.AnimCam_PreCache("IMS_BoardedDoor_Swing2_Cam");
	c.AnimCam_PreCache("IMS_BoardedDoor_Swing3_Cam");

	c.AnimCam_PreCache("ims_alx_weakwall_in_cam");
	c.AnimCam_PreCache("ims_alx_weakwall_idle_cam");
	c.AnimCam_PreCache("ims_alx_weakwall_tug_cam");
	c.AnimCam_PreCache("ims_alx_weakwall_struggle_cam");
	c.AnimCam_PreCache("ims_alx_weakwall_break_cam");
	c.AnimCam_PreCache("ims_alx_weakwall_out_cam");

	c.AnimCam_PreCache("cam_ims_gurney_struggle_idle");
	c.AnimCam_PreCache("CAM_IMS_Gurney_Struggle");
	c.AnimCam_PreCache("cam_ims_gurney_struggle_suc");













	c.AnimCam_PreCache("CAM_IMS_Squeeze_Through_Short");


	c.AnimCam_PreCache("IMS_ALX_Dagger_Cam");
	c.AnimCam_PreCache("ims_alx_elevator_buttonpush_CAM");
	c.AnimCam_PreCache("IMS_TortureChairS1_Drill_Cam");
	c.AnimCam_PreCache("IMS_TortureChairS1_Struggle_Cam");
	c.AnimCam_PreCache("IMS_TortureChairS2_Loose_Cam");
	c.AnimCam_PreCache("IMS_TortureChairS2_Win_Cam");
	c.AnimCam_PreCache("IMS_NMD_Turn_CAM");
	c.AnimCam_PreCache("IMS_NMD_Out_CAM");

	c.AnimCam_PreCache("alx_r4_highfu_cam");
	c.AnimCam_PreCache("alx_r4_highb_cam");
	c.AnimCam_PreCache("alx_d_onback_cam");
	c.AnimCam_PreCache("alx_d_onfront_cam");
}
void char_script_BaseCharacter::InitScript() // FUNCTION: SHH 0x10ac07d0
{
	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	idsName = TIDString(GetScriptName());
	c.AnimCam_Load("CAM_ALX_OnBack_Recovery_180");
	c.AnimCam_Load("CAM_Asph_Finisher");
	c.AnimCam_Load("GA_ALX_Knife_FRL_Finisher_CAM");
	c.AnimCam_Load("GA_ALX_Pipe_FRL_Finisher_CAM");
	c.AnimCam_Load("GR_ALX_Saw_FRL_LSide_Finisher_CAM");
	c.AnimCam_Load("GA_ALX_Axe_FRL_Finisher_Cam");
	c.AnimCam_Load("GA_FRL_ArmMaul_Finisher_CAM");
	c.AnimCam_Load("GA_FRL_ArmMaul_DeathIdle_CAM");
	c.AnimCam_Load("GA_FRL_ArmMaul_KnockOff_CAM");
	c.AnimCam_Load("GA_FRL_ArmMaul_Pounce_CAM");
	c.AnimCam_Load("GA_FRL_ArmMaul_Shake_CAM");
	c.AnimCam_Load("GA_FRL_ArmMaul_ShakeHit_CAM");
	c.AnimCam_Load("GA_FRL_FrontMaul_DeathIdle_CAM");
	c.AnimCam_Load("GA_FRL_FrontMaul_Finisher_CAM");
	c.AnimCam_Load("GA_FRL_FrontMaul_KnockOff_CAM");
	c.AnimCam_Load("GA_FRL_FrontMaul_Pounce_CAM");
	c.AnimCam_Load("GA_FRL_FrontMaul_Shake_CAM");
	c.AnimCam_Load("GA_FRL_BackMaul_Dismount_CAM");
	c.AnimCam_Load("GA_FRL_BackMaul_Finisher_CAM");
	c.AnimCam_Load("GA_FRL_BackMaul_Pounce_CAM");
	c.AnimCam_Load("GA_FRL_BackMaul_Shake_CAM");
	c.AnimCam_Load("GA_FRL_BackMaul_DeathIdle_CAM");
	c.AnimCam_Load("GA_AHD_Choke_Finisher_CAM");
	c.AnimCam_Load("GA_AHD_Choke_DeathIdle_CAM");
	c.AnimCam_Load("GA_AHD_Choke_Grab_CAM");
	c.AnimCam_Load("GA_AHD_Choke_Hold_CAM");
	c.AnimCam_Load("GA_AHD_Choke_Release_CAM");
	c.AnimCam_Load("GA_ALX_Knife_AHD_Finisher_CAM");
	c.AnimCam_Load("GA_ALX_Pipe_AHD_Finisher_Cam");
	c.AnimCam_Load("GA_ALX_Axe_AHD_Finisher_CAM");
	c.AnimCam_Load("GA_ALX_Saw_AHD_Finisher_Cam");
	c.AnimCam_Load("GA_ALXNDL_Knife_Fnish_CAM");
	c.AnimCam_Load("GA_ALXNDL_Pipe_Finish_CAM");
	c.AnimCam_Load("GA_ALXNDL_Axe_Finish_CAM");
	c.AnimCam_Load("Cam_alx_knife_nrs_finisher");
	c.AnimCam_Load("Cam_alx_pipe_nrs_finisher");
	c.AnimCam_Load("Cam_Axe_NRS_Finisher");
	c.AnimCam_Load("Cam_alx_saw_nrs_finisher");
	c.AnimCam_Load("ga_alx_knife_sam_finisher_cam");
	c.AnimCam_Load("GA_ALX_Pipe_SAM_Finisher_CAM");
	c.AnimCam_Load("GA_ALX_Axe_SAM_Finisher_CAM");
	c.AnimCam_Load("Cam_alx_knife_smg_finisher");
	c.AnimCam_Load("Cam_alx_pipe_smg_finisher");
	c.AnimCam_Load("Cam_alx_axe_smg_finisher");
	c.AnimCam_Load("GA_ALX_Knife_ODR_Finisher_CAM");
	c.AnimCam_Load("GA_ALX_Pipe_ODR_Finisher_CAM");
	c.AnimCam_Load("GA_ALX_Axe_ODR_Finisher_CAM");
	c.AnimCam_Load("ims_alx_vault_cam");
	c.AnimCam_Load("ims_alx_lever_pull_cam");
	c.AnimCam_Load("IMS_ALX_ElecLever_Pull_cam");
	c.AnimCam_Load("ims_alx_gap_6ft_jump_cam");
	c.AnimCam_Load("ims_alx_push_4fth_6ft_cam");
	c.AnimCam_Load("ims_alx_push_fearreact_cam");
	c.AnimCam_Load("ims_alx_crouch_cam");
	c.AnimCam_Load("ims_helldoor_alx_openin_cam");
	c.AnimCam_Load("ims_alx_hole_bunnyreach_cam");
	c.AnimCam_Load("ims_alx_hole_struggle_cam");
	c.AnimCam_Load("ims_alx_hole_strug_bunnysucc_cam");
	c.AnimCam_Load("ims_alx_hole_strug_fail1_cam");
	c.AnimCam_Load("ims_alx_hole_strug_succ_cam");
	c.AnimCam_Load("ims_alx_hole_reach_cam");
	c.AnimCam_Load("ims_alx_hole_strug_keysucc_cam");
	c.AnimCam_Load("ims_alx_ledge_8ft_down_cam");
	c.AnimCam_Load("ims_alx_ledge_8ft_up_cam");
	c.AnimCam_Load("ims_alx_ledge_12ft_down_cam");
	c.AnimCam_Load("ims_alx_ledge_12ft_down_v2_cam");
	c.AnimCam_Load("ims_alx_ladder_12ft_climbdown_cam");
	c.AnimCam_Load("ims_alx_ladder_12ft_climbup_cam");
	c.AnimCam_Load("ims_alx_ladder_20ft_climbdown_cam");
	c.AnimCam_Load("ims_alx_ladder_20ft_climbup_cam");
	c.AnimCam_Load("ims_alx_fleshwall_in_cam");
	c.AnimCam_Load("IMS_ALX_FleshWall_Tug_CAM");
	c.AnimCam_Load("IMS_ALX_FleshWall_Struggle_CAM");
	c.AnimCam_Load("ims_alx_fleshwall_cut_cam");
	c.AnimCam_Load("ims_alx_fleshwall_idle_cam");
	c.AnimCam_Load("ims_alx_fleshwall_out_cam");
	c.AnimCam_Load("IMS_ALX_Pry_In_Cam");
	c.AnimCam_Load("IMS_ALX_Pry_Tug_Cam");
	c.AnimCam_Load("IMS_ALX_Pry_Cam");
	c.AnimCam_Load("IMS_ALX_Pry_Struggle_Cam");
	c.AnimCam_Load("IMS_ALX_Pry_Idle_Cam");
	c.AnimCam_Load("IMS_ALX_Pry_Out_Cam");
	c.AnimCam_Load("IMS_BoardedDoor_Idle_Cam");
	c.AnimCam_Load("IMS_BoardedDoor_Swing1_Cam");
	c.AnimCam_Load("IMS_BoardedDoor_Swing2_Cam");
	c.AnimCam_Load("IMS_BoardedDoor_Swing3_Cam");
	c.AnimCam_Load("ims_alx_weakwall_in_cam");
	c.AnimCam_Load("ims_alx_weakwall_idle_cam");
	c.AnimCam_Load("ims_alx_weakwall_tug_cam");
	c.AnimCam_Load("ims_alx_weakwall_struggle_cam");
	c.AnimCam_Load("ims_alx_weakwall_break_cam");
	c.AnimCam_Load("ims_alx_weakwall_out_cam");
	c.AnimCam_Load("cam_ims_gurney_struggle_idle");
	c.AnimCam_Load("CAM_IMS_Gurney_Struggle");
	c.AnimCam_Load("cam_ims_gurney_struggle_suc");
	c.AnimCam_Load("CAM_IMS_Squeeze_Through_Short");
	c.AnimCam_Load("IMS_ALX_Dagger_Cam");
	c.AnimCam_Load("ims_alx_elevator_buttonpush_CAM");
	c.AnimCam_Load("IMS_TortureChairS1_Drill_Cam");
	c.AnimCam_Load("IMS_TortureChairS1_Struggle_Cam");
	c.AnimCam_Load("IMS_TortureChairS2_Loose_Cam");
	c.AnimCam_Load("IMS_TortureChairS2_Win_Cam");
	c.AnimCam_Load("IMS_NMD_Turn_CAM");
	c.AnimCam_Load("IMS_NMD_Out_CAM");
	c.AnimCam_Load("alx_r4_highfu_cam");
	c.AnimCam_Load("alx_r4_highb_cam");
	c.AnimCam_Load("alx_d_onback_cam");
	c.AnimCam_Load("alx_d_onfront_cam");
	c.iCurrentWatch = 1;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, replicatedControls.ctrlSpeed, "replicatedControls.ctrlSpeed", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, replicatedControls.ctrlAngle, "replicatedControls.ctrlAngle", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, replicatedControls.ctrlX, "replicatedControls.ctrlX", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, replicatedControls.ctrlZ, "replicatedControls.ctrlZ", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, replicatedControls.ctrlCameraSpeed, "replicatedControls.ctrlCameraSpeed", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, replicatedControls.ctrlCameraAngle, "replicatedControls.ctrlCameraAngle", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, replicatedControls.ctrlCameraX, "replicatedControls.ctrlCameraX", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, replicatedControls.ctrlCameraY, "replicatedControls.ctrlCameraY", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, turnSpeed, "turnSpeed", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, turnScale, "turnScale", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rCurNavX, "rCurNavX", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rCurNavZ, "rCurNavZ", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rLastNavX, "rLastNavX", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rLastNavZ, "rLastNavZ", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, bOnSolidGround, "bOnSolidGround", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rDistanceToGround, "rDistanceToGround", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rWorldPosX, "rWorldPosX", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rWorldPosY, "rWorldPosY", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rWorldPosZ, "rWorldPosZ", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rTargetWorldPosX, "rTargetWorldPosX", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rTargetWorldPosY, "rTargetWorldPosY", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rTargetWorldPosZ, "rTargetWorldPosZ", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rTargetHeightDiff, "rTargetHeightDiff", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	if (c.iCurrentWatch == c.iWatchSeparator && !c.bLastWatchWasSeparator) { TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, _________________________, "_________________________", m_watchList); c.bLastWatchWasSeparator = true; }
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, stalkTarget, "stalkTarget", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	c.CAM_ALX_OnBack_Recovery_180 = c.AnimCam_GetId("CAM_ALX_OnBack_Recovery_180");
	c.CAM_Asph_Finisher = c.AnimCam_GetId("CAM_Asph_Finisher");
	c.GA_ALX_Knife_FRL_Finisher_CAM = c.AnimCam_GetId("GA_ALX_Knife_FRL_Finisher_CAM");
	c.GA_ALX_Pipe_FRL_Finisher_CAM = c.AnimCam_GetId("GA_ALX_Pipe_FRL_Finisher_CAM");
	c.GR_ALX_Saw_FRL_LSide_Finisher_CAM = c.AnimCam_GetId("GR_ALX_Saw_FRL_LSide_Finisher_CAM");
	c.GA_ALX_Axe_FRL_Finisher_Cam = c.AnimCam_GetId("GA_ALX_Axe_FRL_Finisher_Cam");
	c.GA_FRL_ArmMaul_Finisher_CAM = c.AnimCam_GetId("GA_FRL_ArmMaul_Finisher_CAM");
	c.GA_FRL_ArmMaul_DeathIdle_CAM = c.AnimCam_GetId("GA_FRL_ArmMaul_DeathIdle_CAM");
	c.GA_FRL_ArmMaul_KnockOff_CAM = c.AnimCam_GetId("GA_FRL_ArmMaul_KnockOff_CAM");
	c.GA_FRL_ArmMaul_Pounce_CAM = c.AnimCam_GetId("GA_FRL_ArmMaul_Pounce_CAM");
	c.GA_FRL_ArmMaul_Shake_CAM = c.AnimCam_GetId("GA_FRL_ArmMaul_Shake_CAM");
	c.GA_FRL_ArmMaul_ShakeHit_CAM = c.AnimCam_GetId("GA_FRL_ArmMaul_ShakeHit_CAM");
	c.GA_FRL_FrontMaul_DeathIdle_CAM = c.AnimCam_GetId("GA_FRL_FrontMaul_DeathIdle_CAM");
	c.GA_FRL_FrontMaul_Finisher_CAM = c.AnimCam_GetId("GA_FRL_FrontMaul_Finisher_CAM");
	c.GA_FRL_FrontMaul_KnockOff_CAM = c.AnimCam_GetId("GA_FRL_FrontMaul_KnockOff_CAM");
	c.GA_FRL_FrontMaul_Pounce_CAM = c.AnimCam_GetId("GA_FRL_FrontMaul_Pounce_CAM");
	c.GA_FRL_FrontMaul_Shake_CAM = c.AnimCam_GetId("GA_FRL_FrontMaul_Shake_CAM");
	c.GA_FRL_BackMaul_Dismount_CAM = c.AnimCam_GetId("GA_FRL_BackMaul_Dismount_CAM");
	c.GA_FRL_BackMaul_Finisher_CAM = c.AnimCam_GetId("GA_FRL_BackMaul_Finisher_CAM");
	c.GA_FRL_BackMaul_Pounce_CAM = c.AnimCam_GetId("GA_FRL_BackMaul_Pounce_CAM");
	c.GA_FRL_BackMaul_Shake_CAM = c.AnimCam_GetId("GA_FRL_BackMaul_Shake_CAM");
	c.GA_FRL_BackMaul_DeathIdle_CAM = c.AnimCam_GetId("GA_FRL_BackMaul_DeathIdle_CAM");
	c.GA_AHD_Choke_Finisher_CAM = c.AnimCam_GetId("GA_AHD_Choke_Finisher_CAM");
	c.GA_AHD_Choke_Finisher_P2_CAM = c.AnimCam_GetId("GA_AHD_Choke_DeathIdle_CAM");
	c.GA_AHD_Choke_Grab_CAM = c.AnimCam_GetId("GA_AHD_Choke_Grab_CAM");
	c.GA_AHD_Choke_Hold_CAM = c.AnimCam_GetId("GA_AHD_Choke_Hold_CAM");
	c.GA_AHD_Choke_Release_CAM = c.AnimCam_GetId("GA_AHD_Choke_Release_CAM");
	c.GA_ALX_Knife_AHD_Finisher_CAM = c.AnimCam_GetId("GA_ALX_Knife_AHD_Finisher_CAM");
	c.GA_ALX_Pipe_AHD_Finisher_Cam = c.AnimCam_GetId("GA_ALX_Pipe_AHD_Finisher_Cam");
	c.GA_ALX_Axe_AHD_Finisher_CAM = c.AnimCam_GetId("GA_ALX_Axe_AHD_Finisher_CAM");
	c.GA_ALX_Saw_AHD_Finisher_Cam = c.AnimCam_GetId("GA_ALX_Saw_AHD_Finisher_Cam");
	c.CAM_GA_NDL_Knife_Finisher = c.AnimCam_GetId("GA_ALXNDL_Knife_Fnish_CAM");
	c.CAM_GA_NDL_Pipe_Finisher = c.AnimCam_GetId("GA_ALXNDL_Pipe_Finish_CAM");
	c.CAM_GA_NDL_Axe_Finisher = c.AnimCam_GetId("GA_ALXNDL_Axe_Finish_CAM");
	c.Cam_alx_knife_nrs_finisher = c.AnimCam_GetId("Cam_alx_knife_nrs_finisher");
	c.Cam_alx_pipe_nrs_finisher = c.AnimCam_GetId("Cam_alx_pipe_nrs_finisher");
	c.Cam_Axe_NRS_Finisher = c.AnimCam_GetId("Cam_Axe_NRS_Finisher");
	c.Cam_alx_saw_nrs_finisher = c.AnimCam_GetId("Cam_alx_saw_nrs_finisher");
	c.GA_ALX_Knife_SAM_Finisher_CAM = c.AnimCam_GetId("ga_alx_knife_sam_Finisher_cam");
	c.GA_ALX_Pipe_SAM_Finisher_CAM = c.AnimCam_GetId("GA_ALX_Pipe_SAM_Finisher_CAM");
	c.GA_ALX_Axe_SAM_Finisher_CAM = c.AnimCam_GetId("GA_ALX_Axe_SAM_Finisher_CAM");
	c.GA_ALX_Knife_SMG_Finisher_CAM = c.AnimCam_GetId("Cam_alx_knife_smg_finisher");
	c.GA_ALX_Pipe_SMG_Finisher_CAM = c.AnimCam_GetId("Cam_alx_pipe_smg_finisher");
	c.GA_ALX_Axe_SMG_Finisher_CAM = c.AnimCam_GetId("Cam_alx_axe_smg_finisher");
	c.GA_ALX_Knife_ORD_Finisher_CAM = c.AnimCam_GetId("GA_ALX_Knife_ODR_Finisher_CAM");
	c.GA_ALX_Pipe_ORD_Finisher_CAM = c.AnimCam_GetId("GA_ALX_Pipe_ODR_Finisher_CAM");
	c.GA_ALX_Axe_ORD_Finisher_CAM = c.AnimCam_GetId("GA_ALX_Axe_ODR_Finisher_CAM");
	c.CAM_ims_alx_vault_cam = c.AnimCam_GetId("ims_alx_vault_cam");
	c.CAM_ims_alx_lever_pull_cam = c.AnimCam_GetId("ims_alx_lever_pull_cam");
	c.IMS_ALX_ElecLever_Pull_cam = c.AnimCam_GetId("IMS_ALX_ElecLever_Pull_cam");
	c.CAM_ims_alx_gap_6ft_jump_cam = c.AnimCam_GetId("ims_alx_gap_6ft_jump_cam");
	c.CAM_ims_alx_push_4fth_6ft_cam = c.AnimCam_GetId("ims_alx_push_4fth_6ft_cam");
	c.CAM_ims_alx_push_freakout = c.AnimCam_GetId("ims_alx_push_fearreact_cam");
	c.CAM_ims_alx_crouch_cam = c.AnimCam_GetId("ims_alx_crouch_cam");
	c.CAM_ims_helldoor_alx_openin_cam = c.AnimCam_GetId("ims_helldoor_alx_openin_cam");
	c.CAM_ims_alx_hole_reach_cam = c.AnimCam_GetId("ims_alx_hole_bunnyreach_cam");
	c.CAM_ims_alx_Sentinel_reach_cam = c.AnimCam_GetId("ims_alx_hole_reach_cam");
	c.ims_alx_hole_strug_succ_cam = c.AnimCam_GetId("ims_alx_hole_strug_succ_cam");
	c.CAM_ims_alx_hole_struggle_cam = c.AnimCam_GetId("ims_alx_hole_struggle_cam");
	c.CAM_ims_alx_hole_strug_bunnysucc_cam = c.AnimCam_GetId("ims_alx_hole_strug_bunnysucc_cam");
	c.CAM_ims_alx_hole_strug_fail1_cam = c.AnimCam_GetId("ims_alx_hole_strug_fail1_cam");
	c.ims_alx_hole_strug_keysucc_cam = c.AnimCam_GetId("ims_alx_hole_strug_keysucc_cam");
	c.ims_alx_ledge_8ft_down_cam = c.AnimCam_GetId("ims_alx_ledge_8ft_down_cam");
	c.ims_alx_ledge_8ft_up_cam = c.AnimCam_GetId("ims_alx_ledge_8ft_up_cam");
	c.ims_alx_ledge_12ft_down_cam = c.AnimCam_GetId("ims_alx_ledge_12ft_down_cam");
	c.ims_alx_ledge_12ft_down_v2_cam = c.AnimCam_GetId("ims_alx_ledge_12ft_down_v2_cam");
	c.ims_alx_ladder_12ft_climbdown_cam = c.AnimCam_GetId("ims_alx_ladder_12ft_climbdown_cam");
	c.ims_alx_ladder_12ft_climbup_cam = c.AnimCam_GetId("ims_alx_ladder_12ft_climbup_cam");
	c.ims_alx_ladder_20ft_climbdown_cam = c.AnimCam_GetId("ims_alx_ladder_20ft_climbdown_cam");
	c.ims_alx_ladder_20ft_climbup_cam = c.AnimCam_GetId("ims_alx_ladder_20ft_climbup_cam");
	c.ims_alx_fleshwall_in_cam = c.AnimCam_GetId("ims_alx_fleshwall_in_cam");
	c.IMS_ALX_FleshWall_Tug_CAM = c.AnimCam_GetId("IMS_ALX_FleshWall_Tug_CAM");
	c.IMS_ALX_FleshWall_Struggle_CAM = c.AnimCam_GetId("IMS_ALX_FleshWall_Struggle_CAM");
	c.ims_alx_fleshwall_cut_cam = c.AnimCam_GetId("ims_alx_fleshwall_cut_cam");
	c.ims_alx_fleshwall_idle_cam = c.AnimCam_GetId("ims_alx_fleshwall_idle_cam");
	c.ims_alx_fleshwall_out_cam = c.AnimCam_GetId("ims_alx_fleshwall_out_cam");
	c.IMS_ALX_Pry_In_CAM = c.AnimCam_GetId("IMS_ALX_Pry_In_Cam");
	c.IMS_ALX_Pry_Idle_CAM = c.AnimCam_GetId("IMS_ALX_Pry_Idle_Cam");
	c.IMS_ALX_Pry_Tug_CAM = c.AnimCam_GetId("IMS_ALX_Pry_Tug_Cam");
	c.IMS_ALX_Pry_Struggle_CAM = c.AnimCam_GetId("IMS_ALX_Pry_Struggle_Cam");
	c.IMS_ALX_Pry_CAM = c.AnimCam_GetId("IMS_ALX_Pry_Cam");
	c.IMS_ALX_Pry_Out_CAM = c.AnimCam_GetId("IMS_ALX_Pry_Out_Cam");
	IMS_BoardedDoor_Idle_Cam = c.AnimCam_GetId("IMS_BoardedDoor_Idle_Cam");
	IMS_BoardedDoor_Swing1_Cam = c.AnimCam_GetId("IMS_BoardedDoor_Swing1_Cam");
	IMS_BoardedDoor_Swing2_Cam = c.AnimCam_GetId("IMS_BoardedDoor_Swing2_Cam");
	IMS_BoardedDoor_Swing3_Cam = c.AnimCam_GetId("IMS_BoardedDoor_Swing3_Cam");
	c.ims_alx_weakwall_in_cam = c.AnimCam_GetId("ims_alx_weakwall_in_cam");
	c.ims_alx_weakwall_idle_cam = c.AnimCam_GetId("ims_alx_weakwall_idle_cam");
	c.ims_alx_weakwall_tug_cam = c.AnimCam_GetId("ims_alx_weakwall_tug_cam");
	c.ims_alx_weakwall_struggle_cam = c.AnimCam_GetId("ims_alx_weakwall_struggle_cam");
	c.ims_alx_weakwall_break_cam = c.AnimCam_GetId("ims_alx_weakwall_break_cam");
	c.ims_alx_weakwall_out_cam = c.AnimCam_GetId("ims_alx_weakwall_out_cam");
	c.CAM_IMS_ALX_Gurney_Struggle_Success = c.AnimCam_GetId("cam_ims_gurney_struggle_suc");
	c.CAM_IMS_ALX_Gurney_Struggle_Idle = c.AnimCam_GetId("cam_ims_gurney_struggle_idle");
	c.CAM_IMS_ALX_Gurney_Struggle = c.AnimCam_GetId("CAM_IMS_Gurney_Struggle");
	c.CAM_IMS_SqueezeThrough_Short = c.AnimCam_GetId("CAM_IMS_Squeeze_Through_Short");
	c.CAM_IMS_SqueezeThrough_Long = c.AnimCam_GetId("CAM_IMS_ALX_Squeeze_Through_Long");
	c.IMS_ALX_Dagger_Cam = c.AnimCam_GetId("IMS_ALX_Dagger_Cam");
	c.ims_alx_elevator_buttonpush_CAM = c.AnimCam_GetId("ims_alx_elevator_buttonpush_CAM");
	c.IMS_TortureChairS1_Drill_Cam = c.AnimCam_GetId("IMS_TortureChairS1_Drill_Cam");
	c.IMS_TortureChairS1_Struggle_Cam = c.AnimCam_GetId("IMS_TortureChairS1_Struggle_Cam");
	c.IMS_TortureChairS2_Loose_Cam = c.AnimCam_GetId("IMS_TortureChairS2_Loose_Cam");
	c.IMS_TortureChairS2_Win_Cam = c.AnimCam_GetId("IMS_TortureChairS2_Win_Cam");
	c.IMS_NMD_Turn_CAM = c.AnimCam_GetId("IMS_NMD_Turn_CAM");
	c.IMS_NMD_Out_CAM = c.AnimCam_GetId("IMS_NMD_Out_CAM");
	c.ALX_R4_High_Front_CAM = c.AnimCam_GetId("alx_r4_highfu_cam");
	c.ALX_R4_High_Back_CAM = c.AnimCam_GetId("alx_r4_highb_cam");
	c.ALX_OnBack_Death_CAM = c.AnimCam_GetId("alx_d_onback_cam");
	c.ALX_OnFront_Death_CAM = c.AnimCam_GetId("alx_d_onfront_cam");
	c.bTriggeredDeathScreen = false;
}


















































































































































// Sets the names of the AI's own states for going somewhere, playing a sequence, stalking and using a hint, and
// looks up the sounds of a dodge and of a weapon hit in water.
void char_script_BaseCharacter::InitInLevel() // FUNCTION: SHH 0x10ac2700
{
	parent::InitInLevel();
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	NameAIState((EAIState)0, TIDStringLiteral("Goto"));
	NameAIState((EAIState)1, TIDStringLiteral("Sequence"));
	NameAIState((EAIState)3, TIDStringLiteral("Stalk"));
	NameAIState((EAIState)2, TIDStringLiteral("UseHint"));
	c.sfxSplashDodge = c.SoundCache("Alex_Dodge_Water", -1);
	c.sfxSplashWeapon = c.SoundCache("hit_weapon_splash", -1);
}
// Does nothing. The overrides in the derived classes only call this one, so no effect is started here.
void char_script_BaseCharacter::StartFX() // FUNCTION: SHH 0x10ac28c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter); // NOTE: original declares c and never uses it
}
void char_script_BaseCharacter::StopFX() // FUNCTION: SHH 0x10ac28e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter); // NOTE: original declares c and never uses it
}
// Runs the state manager, which picks the character's state and its moves for this tick.
void char_script_BaseCharacter::TickScript(float elapsed) // FUNCTION: SHH 0x10ac2900
{
	parent::TickScript(elapsed);
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	TickStateManager(elapsed);
}
// Adds the conditions "would kill" and "would stun", checked against the health and stun points that are left.
bool char_script_BaseCharacter::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10ac2940
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);
	if (moveCondition & 0x80000)
		pass &= Health_GetPoints() - damage <= 0.0f;
	if (moveCondition & 0x2000000)
		pass &= Stun_GetCurrent() - stun <= 0.0f;
	return pass;
}
void char_script_BaseCharacter::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10ac29e0
{ SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter); // NOTE: original declares c and never uses it
}
// Returns true for every action: at this level nothing keeps the AI from choosing one.
bool char_script_BaseCharacter::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10ac2a00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_BaseCharacter::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x10ac2a30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	switch (action)
	{
	case ACTIONTYPE_INVALID: switch (event) { default: break; } break;
	default: parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted); break;
	}
}
bool char_script_BaseCharacter::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x10ac2a90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (ScriptName == TIDStringLiteral("CallReturnFromCommittedState"))
	{
		c.BlendFromCommittedState(-1, -1);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("CallBlendFromCommittedState"))
	{
		c.BlendFromCommittedState(-1, -1);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("IsInCombat"))
	{
		bool* gamemessage = (bool*)__pOptionalData;
		c.Target_FindCharacterProspects();
		int target = c.GetCharacterTarget(false);
		*gamemessage = (target != 0);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("HitStun"))
	{
		const bool bIAmSiam = (c.AI_GetCharClass() == CHARCLASS_Siam);
		if (bIAmSiam)
			c.FX_ScreenShake(0, 0.2f, 3.0f, 15.0f, 0.2f);
		c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);
		if (c.rStoredPreStunAnimSpeed == -1.0 && c.tHitStunTimer <= 0)
			c.rStoredPreStunAnimSpeed = c.Anim_GetSpeed(0);
		if (c.rStoredPreStunAnimSpeed > 0.05)
		{
			if (c.stalkTarget != 0)
			{
				if (c.Item_IsWeaponInHand(2, c.stalkTarget))
				{
					c.iSuperArmorValue -= 200;
					if (bIAmSiam)
						c.Stun_Change(-6.0f);
				}
				else if (c.Item_IsWeaponInHand(4, c.stalkTarget))
				{
					c.iSuperArmorValue -= 350;
					if (bIAmSiam)
						c.Stun_Change(-8.0f);
				}
				else if (c.Item_IsWeaponInHand(5, c.stalkTarget))
				{
					c.iSuperArmorValue -= 500;
					if (bIAmSiam)
						c.Stun_Change(-10.0f);
				}
				else
				{
					c.iSuperArmorValue -= 300;
					if (bIAmSiam)
						c.Stun_Change(-8.0f);
				}
			}
			c.Anim_SetSpeed(0.05f, 0);
			if (bIAmSiam)
				c.tHitStunTimer = 15;
			else
				c.tHitStunTimer = 7;
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("HitSlowDown"))
	{
		c.rStoredPreStunAnimSpeed = c.Anim_GetSpeed(0);
		if (c.rStoredPreStunAnimSpeed > 0.0)
		{
			c.Anim_SetSpeed((float)(c.rStoredPreStunAnimSpeed * 0.5), 0);
			c.tHitStunTimer = 15;
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("HitDuringIMS"))
	{
		if (c.rStoredPreStunAnimSpeed == -1.0 && c.tHitStunTimer <= 0)
			c.rStoredPreStunAnimSpeed = c.Anim_GetSpeed(0);
		if (c.rStoredPreStunAnimSpeed > 0.05f && tHitStunTimer <= 0)
		{
			c.Anim_SetSpeed(0.05f, 0);
			c.tHitStunTimer = 15;
		}
		if (c.AI_GetCharClass() == CHARCLASS_Needler)
			c.Script_ExecuteScript(TIDStringLiteral("PlayNDLScreamSFX"), NULL);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Deal10DmgAfterIMS"))
	{
		c.rDeferredDmgValue = (float)(c.rDeferredDmgValue + 10.0);
		c.Script_ExecuteScript(TIDStringLiteral("HitDuringIMS"), NULL);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Deal25DmgAfterIMS"))
	{
		c.rDeferredDmgValue = (float)(c.rDeferredDmgValue + 25.0);
		c.Script_ExecuteScript(TIDStringLiteral("HitDuringIMS"), NULL);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Deal45DmgAfterIMS"))
	{
		c.rDeferredDmgValue = (float)(c.rDeferredDmgValue + 45.0);
		c.Script_ExecuteScript(TIDStringLiteral("HitDuringIMS"), NULL);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("Deal50DmgAfterIMS"))
	{
		c.rDeferredDmgValue = (float)(c.rDeferredDmgValue + 50.0);
		c.Script_ExecuteScript(TIDStringLiteral("HitDuringIMS"), NULL);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("IMS_Begin"))
	{
		if (!c.GetCurrentState() || c.GetCurrentState()->GetScore() != 10)
			c.SwitchState(10, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("ApplySmogReaction"))
	{
		if (c.rEnemyGrapplePower < 8.0)
			c.rEnemyGrapplePower = (float)(c.rEnemyGrapplePower + 1.0);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("CurtisProjectileDeath"))
	{
		c.SetGameSpeed(0.1f, 3, 80, 25);
		c.FX_ScreenMotionBlur(2.5f, false);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("NoReactionSeq"))
	{
		return true;
	}
	else if (ScriptName == TIDStringLiteral("IMS_Interrupt"))
	{
		if (c.Phys_GetGravityScale() == 0.0f)
			c.Phys_ScaleMyGravity(1.0f);
		c.Phys_RestoreCollisions();
		c.IMS_ClearIMS();
		c.bIMS_AttemptingToAttach = false;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("IMS_End"))
	{
		return true;
	}
	else if (ScriptName == TIDStringLiteral("IMS_DeathContinue"))
	{
		return true;
	}
	else if (ScriptName == TIDStringLiteral("ValidateEnvironmentalAttack"))
	{
		TWallRecoilMessage* gamemessage = (TWallRecoilMessage*)__pOptionalData;
		TVector vSurfaceNormal = gamemessage->m_Normal;
		if (vSurfaceNormal.y < 0.0)
			vSurfaceNormal.y = (float)(vSurfaceNormal.y * -1.0);
		if (vSurfaceNormal.x < 0.0)
			vSurfaceNormal.x = (float)(vSurfaceNormal.x * -1.0);
		if (vSurfaceNormal.z < 0.0)
			vSurfaceNormal.z = (float)(vSurfaceNormal.z * -1.0);
		if (bWallHitDisplayed)
		{
			TVector vFrom = gamemessage->m_ContactPoint;
			TVector vTo = vFrom + (vSurfaceNormal * 10.0f);
			c.Melee_WallHitDebug_Set(vFrom, vTo);
		}
		const bool bNormalIsWall = (MAbs(vSurfaceNormal.y) < 0.15f);
		if (bNormalIsWall)
			gamemessage->m_bReact = true;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("SetupFormation"))
	{
		TScriptData_FormationSector* gamemessage = (TScriptData_FormationSector*)__pOptionalData;
		if (gamemessage->m_formationName == TIDStringLiteral("TwoColumns"))
		{
			int iSector = gamemessage->m_nPositionID;
			int iCol = iSector % 2;
			int iRow = iSector / 2;
			if (iRow <= 8)
			{
				gamemessage->m_vCenter.Set((float)((float)iCol * 36.0 - 18.0), 0.0f, (float)((float)iRow * -36.0 - 18.0));
				gamemessage->m_fWidth = 36.0f;
				gamemessage->m_fLength = 36.0f;
				gamemessage->m_flags = 5;
				gamemessage->Continue();
			}
		}
		else if (gamemessage->m_formationName == TIDStringLiteral("SwarmSurround"))
		{
			TVector vForward(0.0f, 0.0f, 64.0f);
			if (gamemessage->m_nPositionID <= 8)
			{
				float fAngle = (float)((float)Ceil((float)(gamemessage->m_nPositionID * 0.5)) * 3.1415927f * 0.2f);
				if (gamemessage->m_nPositionID % 2 == 0)
					fAngle = (float)(fAngle * -1.0);
				vForward.RotateAroundVector(TVector::UNITY, fAngle);
				gamemessage->m_vCenter = vForward;
				gamemessage->m_fWidth = 48.0f;
				gamemessage->m_fLength = 48.0f;
				gamemessage->m_flags &= ~1;
				gamemessage->m_flags |= 0x10;
				gamemessage->Continue();
			}
		}
		else if (gamemessage->m_formationName == TIDStringLiteral("PyramidAndSwarm"))
		{
			switch (gamemessage->m_nPositionID)
			{
			case 1:
				gamemessage->m_vCenter.Set(-48.0f, 0.0f, 48.0f);
				gamemessage->Continue();
				break;
			case 2:
				gamemessage->m_vCenter.Set(48.0f, 0.0f, 48.0f);
				gamemessage->Continue();
				break;
			case 3:
				gamemessage->m_vCenter.Set(-48.0f, 0.0f, -48.0f);
				gamemessage->Continue();
				break;
			case 4:
				gamemessage->m_vCenter.Set(48.0f, 0.0f, -48.0f);
				gamemessage->Continue();
				break;
			}
			gamemessage->m_fWidth = 36.0f;
			gamemessage->m_fLength = 36.0f;
			gamemessage->m_flags &= ~2;
			gamemessage->m_flags |= 0x24;
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("FormationCondition"))
	{
		TScriptData_FormationAllowQuery* gamemessage = (TScriptData_FormationAllowQuery*)__pOptionalData;
		gamemessage->m_allow = false;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("R1_Hit_In_R1_Reaction"))
	{
		if (c.Sequence_GetTick(0) >= c.giRandom(10, 20) && !c.SlotIsTweening(0))
			c.Tween(c.CurSequence_GetIndex(), c.giRandom(0, c.Sequence_GetLength(0) - 3), 2, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("StartDialogueTree"))
	{
		c.SwitchState(10, true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("EndDialogueTree"))
	{
		c.BlendFromCommittedState(-1, -1);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("EnemyDeathAchievements"))
	{
		switch (c.GetCharacterClass(0))
		{
		case CHARCLASS_Nurse: c.SetAchievement(18); break;
		case CHARCLASS_Feral: c.SetAchievement(19); break;
		case CHARCLASS_Lurker: c.SetAchievement(20); break;
		case CHARCLASS_Needler: c.SetAchievement(21); break;
		case CHARCLASS_AxeHead: c.SetAchievement(22); break;
		case CHARCLASS_Siam: c.SetAchievement(23); break;
		case CHARCLASS_Smog: c.SetAchievement(24); break;
		case CHARCLASS_Amnion: c.SetAchievement(26); break;
		case CHARCLASS_Asphyxia: c.SetAchievement(28); break;
		case CHARCLASS_BloodBoss: c.SetAchievement(29); break;
		case CHARCLASS_Sepulcher: c.SetAchievement(30); break;
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("M04_DeleteMedals"))
	{
		c.Investigation_GhostAllPlaceItems();
		return true;
	}
	else
		return false;

















































































































}


// Names the wound that a hit leaves in damageType. The weapon decides first (slash, bruise, chop, gunshot;
// blade, pipe and axe wounds also depend on the side and weight of the swing), then the attacker's class. A hit
// on a blocking character counts as a block. Setting bHandled means no wound: for a dodge, a blocked smog
// breath, or a second shotgun pellet within 0.2 seconds.
void char_script_BaseCharacter::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10ac5740
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.IsSqCat(_sqcat_block, -1))
	{
		if (!bHandled && weaponName == TIDStringLiteral("Smog_Breath"))
			bHandled = true;
		else
			damageType = TIDStringLiteral("block");

		if (c.AI_GetCharClass() == CHARCLASS_Smog)
		{
			if (damageType != TIDStringLiteral("Undetermined"))
				damageType = TIDStringLiteral("SmogBlock");
		}

		if (!bHandled && weaponName == TIDStringLiteral("Pipe"))
		{
			if (c.IsSqCat(_sqcat_pipeHeld, -1))
				damageType = TIDStringLiteral("PipeDeflect");
		}

		if (!bHandled && weaponName == TIDStringLiteral("Saw"))
		{
			if (c.Item_IsWeaponInHand(4, -1))
				damageType = TIDStringLiteral("PipeBlockSaw");
			if (c.Item_IsWeaponInHand(5, -1))
				damageType = TIDStringLiteral("AxeBlockSaw");
		}
	}

	if (c.IsSqCat(_sqcat_block, -1))
	{
		if (c.IsSqCat(_sqcat_pipeHeld, -1))
		{
			if (damageType == TIDStringLiteral("Undetermined"))
				damageType = TIDStringLiteral("PipeDeflect");
		}
	}

	if (c.IsSqCat(_sqcat_dodge, -1) || c.IsSqCat(_sqcat_dodgeAttack, -1))
	{
		if (damageType == TIDStringLiteral("Undetermined"))
			bHandled = true;
	}

	if (damageType == TIDStringLiteral("Undetermined"))
	{
		if (!weaponName.IsEmpty())
		{
			if (!bHandled && attackerCharacterClass == CHARCLASS_INVALID)
			{
				GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("WallSplatter"), TIDStringLiteral("bind_head"));
			}

			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("Pistol_Bullet"))
					damageType = TIDStringLiteral("Pistol");

			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("Rifle_Bullet"))
					damageType = TIDStringLiteral("Rifle");

			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("Laser_Blast"))
					damageType = TIDStringLiteral("Laser");

			if (damageType == TIDStringLiteral("Undetermined"))
			{
				if (!bHandled && weaponName == TIDStringLiteral("Shotgun_Shell"))
				{
					damageType = TIDStringLiteral("Shotgun");
					if (c.tShotgunHitTimer.time < 0.2f)
						bHandled = true;
					else
					{
						c.tShotgunHitTimer = 0.0f;
						c.tImmuneToShotgunTime = 10;
					}
				}
			}

			if (damageType == TIDStringLiteral("Undetermined"))
			{
				if (!bHandled && weaponName == TIDStringLiteral("LargeKnife"))
				{
					if (c.Target_IsSqCat(_sqcat_leftAttack, -1))
					{
						if (c.Target_IsSqCat(_sqcat_lightAttack, -1))
							damageType = TIDStringLiteral("LeftSlash_Light");
						else
							damageType = TIDStringLiteral("LeftSlash");
					}
					else if (c.Target_IsSqCat(_sqcat_rightAttack, -1))
					{
						if (c.Target_IsSqCat(_sqcat_lightAttack, -1))
							damageType = TIDStringLiteral("RightSlash_Light");
						else
							damageType = TIDStringLiteral("RightSlash");
					}
					else
					{
						if (c.Target_IsSqCat(_sqcat_lightAttack, -1))
							damageType = TIDStringLiteral("Slash_Light");
						else
							damageType = TIDStringLiteral("Slash");
					}
				}
			}

			if (damageType == TIDStringLiteral("Undetermined"))
			{
				if (!bHandled && weaponName == TIDStringLiteral("Pipe"))
				{
					if (c.Target_IsSqCat(_sqcat_leftAttack, -1))
					{
						if (c.Target_IsSqCat(_sqcat_lightAttack, -1))
							damageType = TIDStringLiteral("LeftBruise_Light");
						else
							damageType = TIDStringLiteral("LeftBruise");
					}
					else if (c.Target_IsSqCat(_sqcat_rightAttack, -1))
					{
						if (c.Target_IsSqCat(_sqcat_lightAttack, -1))
							damageType = TIDStringLiteral("RightBruise_Light");
						else
							damageType = TIDStringLiteral("RightBruise");
					}
					else
					{
						if (c.Target_IsSqCat(_sqcat_lightAttack, -1))
							damageType = TIDStringLiteral("Bruise_Light");
						else
							damageType = TIDStringLiteral("Bruise");
					}
				}
			}

			if (damageType == TIDStringLiteral("Undetermined"))
			{
				if (weaponName == TIDStringLiteral("Laser") || weaponName == TIDStringLiteral("Pistol") || weaponName == TIDStringLiteral("Rifle") || weaponName == TIDStringLiteral("Shotgun"))
				{
					if (c.Target_IsSqCat(_sqcat_leftAttack, -1))
						damageType = TIDStringLiteral("LeftGunWhip");
					else if (c.Target_IsSqCat(_sqcat_rightAttack, -1))
						damageType = TIDStringLiteral("RightGunWhip");
					else
						damageType = TIDStringLiteral("GunWhip");
				}
			}

			if (damageType == TIDStringLiteral("Undetermined"))
			{
				if (!bHandled && weaponName == TIDStringLiteral("Axe"))
				{
					if (c.Target_IsSqCat(_sqcat_leftAttack, -1))
					{
						if (c.Target_IsSqCat(_sqcat_lightAttack, -1))
							damageType = TIDStringLiteral("LeftChop_Light");
						else
							damageType = TIDStringLiteral("LeftChop");
					}
					else if (c.Target_IsSqCat(_sqcat_rightAttack, -1))
					{
						if (c.Target_IsSqCat(_sqcat_lightAttack, -1))
							damageType = TIDStringLiteral("RightChop_Light");
						else
							damageType = TIDStringLiteral("RightChop");
					}
					else
					{
						if (c.Target_IsSqCat(_sqcat_lightAttack, -1))
							damageType = TIDStringLiteral("Chop_Light");
						else
							damageType = TIDStringLiteral("Chop");
					}
				}
			}

			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("Saw"))
					damageType = TIDStringLiteral("Sawed");

			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("Sword"))
					damageType = TIDStringLiteral("Chop");

			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("Smog_Breath"))
					damageType = TIDStringLiteral("SmogSmoke");
		}

		if (attackerCharacterClass != CHARCLASS_INVALID)
		{
			if (damageType == TIDStringLiteral("Undetermined"))
			{
				if (!bHandled && attackerCharacterClass == CHARCLASS_Asphyxia)
				{
					if (c.Target_IsSqCat(_sqcat_leftAttack, -1))
						damageType = TIDStringLiteral("AsphSlashL");
					else if (c.Target_IsSqCat(_sqcat_rightAttack, -1))
						damageType = TIDStringLiteral("AsphSlashR");
				}
			}

			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && attackerCharacterClass == CHARCLASS_AxeHead)
					damageType = TIDStringLiteral("Axehead");

			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && attackerCharacterClass == CHARCLASS_BloodBoss)
					damageType = TIDStringLiteral("BloodBoss");

			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && attackerCharacterClass == CHARCLASS_Feral)
					damageType = TIDStringLiteral("Feral");

			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && attackerCharacterClass == CHARCLASS_Lurker)
					damageType = TIDStringLiteral("Lurker");

			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && attackerCharacterClass == CHARCLASS_Sepulcher)
					damageType = TIDStringLiteral("SepulcherPunched");

			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && attackerCharacterClass == CHARCLASS_Needler)
					damageType = TIDStringLiteral("Needler");

			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && attackerCharacterClass == CHARCLASS_Nurse)
					damageType = TIDStringLiteral("Nurse");

			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && attackerCharacterClass == CHARCLASS_Order)
					damageType = TIDStringLiteral("Order");

			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && attackerCharacterClass == CHARCLASS_PyramidHead)
					damageType = TIDStringLiteral("PyramidHead");

			if (damageType == TIDStringLiteral("Undetermined"))
			{
				if (c.IsSqCat(_sqcat_block, -1))
					damageType = TIDStringLiteral("PipeDeflect");
				else if (!bHandled && attackerCharacterClass == CHARCLASS_Siam)
					damageType = TIDStringLiteral("Siam");
			}

			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && attackerCharacterClass == CHARCLASS_Smog)
					damageType = TIDStringLiteral("Smog");

			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && attackerCharacterClass == CHARCLASS_Swarm)
					damageType = TIDStringLiteral("Swarm");
		}
	}

	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);






































}
void char_script_BaseCharacter::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10ac95b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (damageType != TIDStringLiteral("Undetermined"))
	{
		if (!bHandled)
		{
			bHandled = true;
			GetWoundManager()->WoundCharacter(c.m_owner, hitLocation, damageType, boneIndex, impactPos, impactNormal);
		}
	}
	if (!bHandled)
		parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}










// Returns true if the character's sequence in the slot has the category (_sqcat_...). Slot -1 checks all slots.
bool char_script_BaseCharacter::IsSqCat(unsigned int category, int slot) // FUNCTION: SHH 0x10ac9700
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.CurSequence_IsCategory(category, slot);
}



// Returns true if the character's sequence in the slot has at least one of the categories. Slot -1 checks all
// slots.
bool char_script_BaseCharacter::IsSqCat(const TBitField<96>& categories, int slot) // FUNCTION: SHH 0x10ac9730
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.CurSequence_IsCategories(categories, slot);
}





// Returns true if the current target's sequence in the slot has the category. Slot -1 checks all slots.
bool char_script_BaseCharacter::Target_IsSqCat(unsigned int category, int slot) // FUNCTION: SHH 0x10ac9760
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.Target_CurSequence_IsCategory(category, slot, 0);
}



// Returns true if the current target's sequence in the slot has at least one of the categories. Slot -1 checks
// all slots.
bool char_script_BaseCharacter::Target_IsSqCat(const TBitField<96>& categories, int slot) // FUNCTION: SHH 0x10ac9790
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.Target_CurSequence_IsCategories(categories, slot, 0);
}





// Adds a category to the sequence in the main slot, or takes it away.
void char_script_BaseCharacter::SetSqCat(unsigned int category, bool bAdd) // FUNCTION: SHH 0x10ac97c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.CurSequence_SetCategory(category, bAdd, -1);
}




// Adds several categories to the sequence in the main slot, or takes them away.
void char_script_BaseCharacter::SetSqCat(const TBitField<96>& categories, bool bAdd) // FUNCTION: SHH 0x10ac97f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.CurSequence_SetCategories(categories, bAdd, -1);
}





// Adds a category to the target's sequence in the main slot, or takes it away. There must be a target.
void char_script_BaseCharacter::Target_SetSqCat(unsigned int category, bool bAdd) // FUNCTION: SHH 0x10ac9820
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.Target_CurSequence_SetCategory(category, bAdd, 0, -1);
}



// Adds several categories to the target's sequence in the main slot, or takes them away. There must be a
// target.
void char_script_BaseCharacter::Target_SetSqCat(const TBitField<96>& categories, bool bAdd) // FUNCTION: SHH 0x10ac9850
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.Target_CurSequence_SetCategories(categories, bAdd, 0, -1);
}




// Returns the index of the sequence in the main slot. If that one stands in for another through
// OverrideSequence(), returns the index of the sequence it replaces.
short char_script_BaseCharacter::GetBaseSeqIndex() // FUNCTION: SHH 0x10ac9880 // local names invented: the X360 PDB records no locals
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	scripting::TSequence* pSequence = c.CurSequence_Get(0);

	short sIndex = c.GetDefaultSeqIndex(pSequence);
	if (sIndex == -1)
		sIndex = c.GetSeqIndex(pSequence);
	return sIndex;




}



// Returns the index of the sequence that this one replaces through OverrideSequence(), or its own index if it
// replaces none.
short char_script_BaseCharacter::GetBaseSeqIndex(scripting::TSequence* pSequence) // FUNCTION: SHH 0x10ac98d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	short iSeqIndex = c.GetDefaultSeqIndex(pSequence);
	if (iSeqIndex == -1)
		iSeqIndex = c.GetSeqIndex(pSequence);
	return iSeqIndex;






}



// Returns the index of the sequence that is playing in the main slot, even if it stands in for another one.
short char_script_BaseCharacter::CurSequence_GetIndex() // FUNCTION: SHH 0x10ac9920
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.GetSeqIndex(c.CurSequence_Get(0));
}

// Offers an attack by name to the nearest squad member in a cone around the given direction (degrees from this
// character's facing) and within the distance; 0 means the AI's outer waiting radius. The member that is found
// is kept until this character leaves its sequence. Returns true if that member is free and can reach this
// character's AI target with the attack.
bool char_script_BaseCharacter::AI_ScriptBuddyTrans(float direction, float angle, const char* iSeqName, int iStartFrame, int iTransFrames, float bias, float distance, float rTweenAnimSpeed) // FUNCTION: SHH 0x10ac9950
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);


	return c.AI_BuddyTrans(direction, angle, iSeqName, iTransFrames, iStartFrame, distance, bias, rTweenAnimSpeed);

}



// Same as AI_BuddyBlend(), but the squad member's new animation stands still until the transition is over.
bool char_script_BaseCharacter::AI_BuddyTween(float direction, float angle, const char* iSeqName, int iStartFrame, int iTweenFrames, float bias, float distance) // FUNCTION: SHH 0x10ac99a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.AI_ScriptBuddyTrans(direction, angle, iSeqName, iStartFrame, iTweenFrames, bias, distance, 0.0f);


}



// Offers an attack to a nearby squad member. Its new animation already runs during the transition.
bool char_script_BaseCharacter::AI_BuddyBlend(float direction, float angle, const char* iSeqName, int iStartFrame, int iBlendFrames, float bias, float distance) // FUNCTION: SHH 0x10ac99f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.AI_ScriptBuddyTrans(direction, angle, iSeqName, iStartFrame, iBlendFrames, bias, distance, 1.0f);


}




// Offers an attack sequence to the AI, which may or may not use it. For a player character nothing happens
// unless bInputCondition is true. Returns true if a target is in reach or the attack needs none.
bool char_script_BaseCharacter::AI_ScriptTrans(bool bInputCondition, short iSeqIndex, int iStartFrame, int iTransFrames, int iTarget, float rTweenAnimSpeed, bool bTestStraightPath) // FUNCTION: SHH 0x10ac9a40
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.AI_Trans(bInputCondition, iSeqIndex, iTransFrames, iStartFrame, iTarget, TIDString(), 1.0f, rTweenAnimSpeed, bTestStraightPath);

}



// Offers an attack to the AI, or requests it for the player if the input condition is true. The new animation
// stands still on its start frame until the transition is over.
bool char_script_BaseCharacter::AI_Tween(bool bInputCondition, short iSeqIndex, int iStartFrame, int iTweenFrames, bool bTestStraightPath, int iTarget) // FUNCTION: SHH 0x10ac9ae0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.AI_ScriptTrans(bInputCondition, iSeqIndex, iStartFrame, iTweenFrames, iTarget, 0.0f, bTestStraightPath);
}



// Offers an attack to the AI, or requests it for the player if the input condition is true. The new animation
// already runs during the transition.
bool char_script_BaseCharacter::AI_Blend(bool bInputCondition, short iSeqIndex, int iStartFrame, int iBlendFrames, bool bTestStraightPath, int iTarget) // FUNCTION: SHH 0x10ac9b20
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.AI_ScriptTrans(bInputCondition, iSeqIndex, iStartFrame, iBlendFrames, iTarget, 1.0f, bTestStraightPath);
}




// Changes to another sequence. The new animation stands still on its start frame until the transition is over.
// bTransToSelf allows a restart of the sequence that is already playing.
void char_script_BaseCharacter::Tween(short iSeqIndex, int iStartFrame, int iTweenFrames, bool bTransToSelf) // FUNCTION: SHH 0x10ac9b60
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.Trans(iSeqIndex, iTweenFrames, iStartFrame, 0.0f, bTransToSelf);

}



// Changes to another sequence whose animation already runs during the transition. Also restores the full
// strength of the nudges that keep a reacting character off the walls.
void char_script_BaseCharacter::Blend(short iSeqIndex, int iStartFrame, int iBlendFrames, bool bTransToSelf) // FUNCTION: SHH 0x10ac9ba0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.Trans(iSeqIndex, iBlendFrames, iStartFrame, 1.0f, bTransToSelf);
	c.rBump_HarmonicDampener = 1.0f;



}




// Starts a sequence on one bone group (slot) on top of the others. It stands still until it is tweened in.
void char_script_BaseCharacter::TweenLayer(short iSeqIndex, int iSlot, int iStartFrame, int iTweenInFrames, int iTweenOutFrames, bool bTransToSelf) // FUNCTION: SHH 0x10ac9bf0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.PlayLayeredSequence(iSeqIndex, iSlot, iTweenInFrames, iTweenOutFrames, iStartFrame, 0.0f, bTransToSelf);

}




// Starts a sequence on one bone group (slot) on top of the others. It already runs while it is blended in.
void char_script_BaseCharacter::BlendLayer(short iSeqIndex, int iSlot, int iStartFrame, int iTweenInFrames, int iTweenOutFrames, bool bTransToSelf) // FUNCTION: SHH 0x10ac9c30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.PlayLayeredSequence(iSeqIndex, iSlot, iTweenInFrames, iTweenOutFrames, iStartFrame, 1.0f, bTransToSelf);

}



// Makes another character play a sequence, found by name: the grapple partner or else the target, unless an ID
// is given. rTweenAnimSpeed is how fast the new animation runs during the transition. Returns false if there is
// no such character or it lacks the sequence.
bool char_script_BaseCharacter::TransTarget(const char* sSequenceName, int iStartFrame, int iTweenFrames, float rTweenAnimSpeed, int iOptionalTarget, bool bTargetMustTargetUs, bool bAllowTransToSelf) // FUNCTION: SHH 0x10ac9c70
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.Target_Trans(sSequenceName, iTweenFrames, iStartFrame, bTargetMustTargetUs, iOptionalTarget, rTweenAnimSpeed, bAllowTransToSelf, 0);


}


// Makes the grapple partner or target play a sequence, which stands still until the transition is over.
// bTargetMustTargetUs refuses a character that is after somebody else.
bool char_script_BaseCharacter::TweenTarget(const char* sSequenceName, int iStartFrame, int iTweenFrames, int iOptionalTarget, bool bTargetMustTargetUs, bool bAllowTransToSelf) // FUNCTION: SHH 0x10ac9cb0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.Target_Trans(sSequenceName, iTweenFrames, iStartFrame, bTargetMustTargetUs, iOptionalTarget, 0.0f, bAllowTransToSelf, 0);


}


// Makes the grapple partner or target play a sequence, which already runs during the transition.
// bTargetMustTargetUs refuses a character that is after somebody else.
bool char_script_BaseCharacter::BlendTarget(const char* sSequenceName, int iStartFrame, int iBlendFrames, int iOptionalTarget, bool bTargetMustTargetUs, bool bAllowTransToSelf) // FUNCTION: SHH 0x10ac9cf0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.Target_Trans(sSequenceName, iBlendFrames, iStartFrame, bTargetMustTargetUs, iOptionalTarget, 1.0f, bAllowTransToSelf, 0);


}



// Makes the grapple partner or target play a sequence on one bone group. It stands still until the transition
// is over.
bool char_script_BaseCharacter::TweenTargetLayer(const char* sSequenceName, int iSlot, int iStartFrame, int iTweenFrames, int iOptionalTarget, bool bTargetMustTargetUs, bool bAllowTransToSelf) // FUNCTION: SHH 0x10ac9d30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.Target_Trans(sSequenceName, iTweenFrames, iStartFrame, bTargetMustTargetUs, iOptionalTarget, 0.0f, bAllowTransToSelf, iSlot);


}



// Makes the grapple partner or target play a sequence on one bone group. It already runs during the transition.
bool char_script_BaseCharacter::BlendTargetLayer(const char* sSequenceName, int iSlot, int iStartFrame, int iBlendFrames, int iOptionalTarget, bool bTargetMustTargetUs, bool bAllowTransToSelf) // FUNCTION: SHH 0x10ac9d70
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.Target_Trans(sSequenceName, iBlendFrames, iStartFrame, bTargetMustTargetUs, iOptionalTarget, 1.0f, bAllowTransToSelf, iSlot);


}



// Changes to the first state that wants control; the list is sorted with the highest score first. If that is
// the current state, or if none wants control, the state only picks its animation again, and only with setAnim.
void char_script_BaseCharacter::DetermineState(bool setAnim) // FUNCTION: SHH 0x10ac9db0
{
	scripting::TScriptState* best = 0;
	for (int i = 0; i < GetNumStates(); ++i)
	{
		scripting::TScriptState* state = (i != -1) ? GetState(i) : 0;
		if (state->ScoreControl())
		{
			best = state;
			break;
		}
	}
	if (best && best != (m_currentState != -1 ? GetState(m_currentState) : 0))
	{
		SwitchState(best->GetScore(), true);
	}
	else if (setAnim && m_currentState != -1)
	{
		GetState(m_currentState)->SetAnim();
	}

}



// Changes to the state with this score (10 interaction, 13 death, ...). Does nothing if the character has no
// such state.
void char_script_BaseCharacter::SwitchState(int score, bool setAnim) // FUNCTION: SHH 0x10ac9ef0
{
	m_currentStateUnset = false;
	int stateIndex = FindState(score);
	if (stateIndex != -1)
		SetState(stateIndex, setAnim);
}



// Leaves the current state and enters the next one; -1 means no state. With setAnim the new state first chooses
// its animation. Remembers the scores of both states.
void char_script_BaseCharacter::SetState(int nextState, bool setAnim) // FUNCTION: SHH 0x10ac9f30
{
	iNextStateScore = (nextState != -1) ? GetState(nextState)->GetScore() : 0;
	iPrevStateScore = (m_currentState != -1) ? GetState(m_currentState)->GetScore() : 0;
	if (m_currentState != -1)
		GetState(m_currentState)->Exit();
	if (setAnim && nextState != -1)
		GetState(nextState)->SetAnim();
	if (nextState != -1)
		GetState(nextState)->Enter();
	m_currentState = nextState;



}



// Ends a committed sequence: picks the state anew and blends to its animation. -1 keeps the state's own frame
// or blend time.
void char_script_BaseCharacter::BlendFromCommittedState(int iPreferredStartFrame, int iPreferredTweenTicks) // FUNCTION: SHH 0x10aca080
{ ReturnFromCommittedState(iPreferredStartFrame, iPreferredTweenTicks, 1.0f);

}


// Ends a committed sequence: picks the state anew and changes to its animation with the given start frame,
// blend time and animation speed during the blend, instead of the state's own values.
void char_script_BaseCharacter::ReturnFromCommittedState(int iPreferredStartFrame, int iPreferredTweenTicks, float rPreferredBlendWeight) // FUNCTION: SHH 0x10aca0b0
{
	ForceTransParameters(iPreferredTweenTicks, iPreferredStartFrame, rPreferredBlendWeight);
	DetermineState(true);

}

// Returns true if the character may change state now. A fully committed sequence prevents it, unless a switch
// is forced, and so does a cutscene, unless the character is on a scripted goto. The dead may change in both
// cases, if their death state is allowed.
bool char_script_BaseCharacter::AllowStateSwitch() // FUNCTION: SHH 0x10aca0e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);





	if (m_bEditorTick)
	{
		return false;
	}



	if (c.Health_GetPoints() <= 0.0f && c.bIsDeathStateAllowed)
		return true;

	if (c.CurSequence_IsCategory(_sqcat_fullycommitted, -1))
	{

		if (m_scriptData->m_bForceStateSwitch)
			m_scriptData->ForceStateSwitch(false);
		else
			return false;
	}


	if (c.IsExecutingGoto())
		return true;

	if (c.IsCinePlaying())
		return false;

	return true;
}


// Lets the current state move the character and choose its actions, after a check whether another state should
// take over. While no change is allowed (committed sequence, cutscene), the state only gets its
// DuringCommitted() call.
void char_script_BaseCharacter::TickStateManager(float elapsed) // FUNCTION: SHH 0x10aca190
{
	if (AllowStateSwitch())
	{
		DetermineState(false);
		if (m_currentState != -1)
			GetState(m_currentState)->ExecuteNavigation(elapsed);
		if (m_currentState != -1)
			GetState(m_currentState)->ExecuteMoves(elapsed);
		ExecuteCommonMoves(elapsed);
	}
	else if (m_currentState != -1)
		GetState(m_currentState)->DuringCommitted(elapsed);
}


// Refreshes what the script knows about the world this tick: input, positions, the ground, walls and ledges,
// shallow or waist-high water, and shallow blood. Also counts down the short freeze after a hit and then
// restores the animation speed.
void char_script_BaseCharacter::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10aca2b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);

	c.UpdateInput(0);

	if (c.bIMS_AttemptingToAttach)
		c.IMS_HandleAttachAttempt();






	TVector vWorldPos = c.GetCharacterPosition(-1);
	c.rWorldPosX = vWorldPos.x;
	c.rWorldPosY = vWorldPos.y;
	c.rWorldPosZ = vWorldPos.z;


	if (c.stalkTarget != 0)
	{
		vWorldPos = c.GetCharacterPosition(c.stalkTarget);
		c.rTargetWorldPosX = vWorldPos.x;
		c.rTargetWorldPosY = vWorldPos.y;
		c.rTargetWorldPosZ = vWorldPos.z;
		c.rTargetHeightDiff = MathAbs(c.rWorldPosY - c.rTargetWorldPosY);
	}
	else
	{
		c.rTargetWorldPosX = 0.0f;
		c.rTargetWorldPosY = 0.0f;
		c.rTargetWorldPosZ = 0.0f;
		c.rTargetHeightDiff = 1e+38f;
	}






	c.bOnSolidGround = (c.rDistanceToGround = c.DistToGround(bBumpDisplayed, NULL)) <= 10.0;




	if (c.bCharacterShouldDetectLedges)
	{
		if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min)
			|| c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_grab, _sqcat_dodge), -1)
			|| c.gbCommand_WasOn(6, 0, 0, 2))
		{
			c.Nav_DetectObstructions();
		}
	}




	if ((c.IsSqCat(_sqcat_reaction, -1) || !(c.Health_GetPoints() > 0.0f))
		&& !c.IsSqCat(TBitField<96>(_sqcat_grab, _sqcat_grabreact), -1)
		&& c.Anim_GetSpeed(0) > 0.0f
		&& c.GetCharacterClass(0) != CHARCLASS_Swarm)
	{
		c.React_DetectObstructions();
	}
	else if (c.iBump_PowerLevel != 0)
	{
		c.React_ClearBumpParameters();
	}



	c.bInWater_WalkBound = c.IsInInfoBound(26, NULL, NULL, NULL);
	c.bInWater_WadeBound = c.IsInInfoBound(27, NULL, NULL, NULL);
	c.bInBlood_WalkBound = c.IsInInfoBound(9, NULL, NULL, NULL);





	if (c.tNavSwitchTimer > 0)
		c.tNavSwitchTimer--;
	else if (c.tNavSwitchTimer < 0)
		c.tNavSwitchTimer = 0;




	c.UpdateReactionTimer();

	if (c.tHitStunTimer > 0)
		c.tHitStunTimer--;
	else if (c.bUseImmunityDuringIMS)
	{
		if (rStoredPreStunAnimSpeed != -1.0 && ((c.GetCurrentState() && c.GetCurrentState()->GetScore() == 10) || c.IMS_IsUsingIMS(0)))
			c.Anim_SetSpeed(1.0f, 0);
	}
	else if (c.rStoredPreStunAnimSpeed >= 0.0)
	{
		c.Anim_SetSpeed(c.rStoredPreStunAnimSpeed, 0);
		c.rStoredPreStunAnimSpeed = -1.0f;
		c.tHitStunTimer = 0;
	}





	c.bBump_DetectionAllowed = c.Nav_ObstructionDetectionAllowed();

	if (c.tTimeInReaction > 0)
		c.tTimeInReaction.ticks--;
}



// Notes that the first script tick has passed. Derived classes override it for work that must wait until then.
void char_script_BaseCharacter::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10aca8e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.bFirstScriptTick = false;



}

// Per-tick work that does not depend on the state: footsteps, the stalk target and the collision bounds of a
// living character, and the timers against repeated shotgun and smog hits. Plays the stun sequence once the
// stun points drop below 1, unless the character is down or in a reaction.
void char_script_BaseCharacter::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x10aca900
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.Health_GetPoints() > 0.0f)
	{
		if (c.nav_State == IDLING || c.nav_State == STALKING || c.nav_State == WALKING || c.nav_State == RUNNING || c.nav_State == SPLASHING || c.nav_State == WADING || c.nav_State == PRECISION)
			c.Nav_UpdateFootsteps();
		c.Stalk_UpdateAndValidateTarget();
		if (elapsed != 0.0f)
			c.Bounds_Update();
		if (bWallHitDisplayed)
			c.Melee_WallHitDebug_Update();
		if (c.Stun_GetCurrent() < 1.0f)
		{
			if (!c.IsSqCat(TBitField<96>(_sqcat_knockdown, _sqcat_knockedfacedown), 0))
			{
				if (!c.IsSqCat(TBitField<96>(_sqcat_reaction, _sqcat_grabreact), 0))
				{
					if (c.sStun != 0 && !c.IsCurSequence(c.sStun))
						c.Blend(c.sStun, 0, 10, false);
				}
				if (!c.IsSqCat(_sqcat_stunned, -1) && !c.IsSqCat(TBitField<96>(_sqcat_grab, _sqcat_grabreact), 0))
					c.SetSqCat(_sqcat_stunned, true);
			}
		}
	}
	else if (c.bCylinderIsInverted && elapsed != 0.0f)
	{
		c.Bounds_Update();
	}
	c.tShotgunHitTimer++;
	if (c.tImmuneToShotgunTime > 0)
		c.tImmuneToShotgunTime--;
	if (c.tImmuneToSmogProj > 0)
		c.tImmuneToSmogProj--;






















}




// Returns true while the character is using an interactive mesh. Despite the name, it changes nothing.
bool char_script_BaseCharacter::IMS_CheckDisengage() // FUNCTION: SHH 0x10acab90
{ if (IMS_IsUsingIMS(0))
		return true;
	return false;


























}


// Tells the interactive mesh in use that the character has changed to this sequence, so that it can follow.
// Ignores a negative index.
void char_script_BaseCharacter::IMS_NotifyTrans(short sIndex) // FUNCTION: SHH 0x10acabc0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (sIndex < 0)
		return;
	scripting::TSequence* pSequence = c.GetSeqPtr(sIndex);
	if (pSequence)
		c.IMS_NotifyCharacterTrans(pSequence->GetName());


}



// Makes the player use an interactive mesh. Without an attachment name, Alex must be touching it.
void char_script_BaseCharacter::IMS_PlayerUse(int idIMS, const char* sAttachment) // FUNCTION: SHH 0x10acac40
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);

	scripting::TScriptCharacter* pPlayer = c.GetScriptCharacter(TGO::GetPlayer()->GetID());
	if (pPlayer)
		pPlayer->IMS_Use(idIMS, sAttachment);
}

















// Sets how many degrees per second the character turns, and returns the same value. Must not be negative.
float char_script_BaseCharacter::SetTurnSpeed(float rTurnSpeed) // FUNCTION: SHH 0x10acac90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	ASSERT(rTurnSpeed >= 0.0f);
	c.turnSpeed = rTurnSpeed;
	return rTurnSpeed;
}

























// Returns how many degrees per second the character turns.
float char_script_BaseCharacter::GetTurnSpeed() // FUNCTION: SHH 0x10acacf0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.turnSpeed;
}



// Sets how hard the character turns, from 0 up; the turn speed is worked out from it. Negative values become 0.
float char_script_BaseCharacter::SetTurnScale(float rTurnScale) // FUNCTION: SHH 0x10acad10
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (rTurnScale < 0.0)
	{
		rTurnScale = 0.0f;
	}
	c.turnScale = rTurnScale;
	return rTurnScale;
}



// Returns how hard the character turns; 0 means not at all.
float char_script_BaseCharacter::GetTurnScale() // FUNCTION: SHH 0x10acad60
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.turnScale;
}



// Returns true if walls and ledges should stop this character: only for Alex, Elle and the sheriff, and not
// while they examine something or use an object.
bool char_script_BaseCharacter::Nav_ObstructionDetectionAllowed() // FUNCTION: SHH 0x10acad80
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	int charClass = c.GetCharacterClass(0);
	return (charClass == 1 || charClass == 2 || charClass == 3)
		&& !(c.GetCurrentState() && c.GetCurrentState()->GetScore() == 10)
		&& !(c.GetCurrentState() && c.GetCurrentState()->GetScore() == 9);



}


























// Checks for a wall or a ledge in the direction of movement (straight ahead for an attack) and stops the
// character there. It counts as a wall if the way is blocked ahead and 25 degrees to both sides, unless the
// obstacle slopes like stairs. At a ledge the animation can no longer move the character either.
void char_script_BaseCharacter::Nav_DetectObstructions() // FUNCTION: SHH 0x10acaec0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (!c.bBump_DetectionAllowed || c.GetCharacterClass(0) == CHARCLASS_BloodBoss)
	{
		c.bBump_AllowNav = true;
		return;
	}
	float rNavAngle = c.replicatedControls.ctrlAngle;
	if (c.IsSqCat(_sqcat_dodge, -1))
		rNavAngle = c.rDodgeNavAngle;
	else if (c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_grab), -1) || (c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min && c.gbCommand_WasOn(6, 0, 0, 2)))
		rNavAngle = 0.0f;
	bool bIsUnobstructed = !c.bBump_AtWall;
	if (c.tNavBump_PollTimer > 0)
		c.tNavBump_PollTimer--;
	else
	{
		c.tNavBump_PollTimer = iBumpPollRate;
		const float rFrontDist = c.DistToWall(rNavAngle, 40.0f, 75.0 + (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6 ? 50.0f : 0.0f) - 25.0, bBumpDisplayed, 0);
		const float rRightDist = c.DistToWall(rNavAngle + 25.0, 40.0f, (75.0 + (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6 ? 50.0f : 0.0f) - 25.0) * 0.5, bBumpDisplayed, 0);
		const float rLeftDist = c.DistToWall(rNavAngle - 25.0, 40.0f, (75.0 + (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6 ? 50.0f : 0.0f) - 25.0) * 0.5, bBumpDisplayed, 0);
		const bool bFrontBlock = rFrontDist < (float)((75.0 + (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6 ? 50.0f : 0.0f) - 25.0) * (75.0 + (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6 ? 50.0f : 0.0f) - 25.0));
		const bool bRightBlock = rRightDist < (float)((75.0 + (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6 ? 50.0f : 0.0f) - 25.0) * (75.0 + (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6 ? 50.0f : 0.0f) - 25.0));
		const bool bLeftBlock = rLeftDist < (float)((75.0 + (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6 ? 50.0f : 0.0f) - 25.0) * (75.0 + (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6 ? 50.0f : 0.0f) - 25.0));
		bIsUnobstructed = !(bFrontBlock && bRightBlock && bLeftBlock);
		if (!bIsUnobstructed)
		{
			const bool bHeadOK = c.DistToWall(rNavAngle, 65.0f, 75.0 + (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6 ? 50.0f : 0.0f), bBumpDisplayed, 0) >= (float)(rFrontDist + 225.0);
			const bool bFeetOK = c.DistToWall(rNavAngle, 15.0f, 75.0 + (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6 ? 50.0f : 0.0f) - 25.0 - 25.0, bBumpDisplayed, 0) <= (float)(rFrontDist - 225.0);
			bIsUnobstructed = bHeadOK && bFeetOK;
		}
		c.bBump_AtWall = !bIsUnobstructed;
	}
	c.bBump_AtLedge = c.DistToGroundOffset(rNavAngle, 30.0f, 25.0f, 40.0f, bBumpDisplayed, 0) == 1e+38f;
	if (c.bBump_AtLedge)
	{
		c.bBump_LedgeBlockedNav = true;
		c.bBlockAttackTranslation = true;
		c.Anim_EnableTranslation(false);
	}
	else if (c.bBump_LedgeBlockedNav)
	{
		c.bBump_LedgeBlockedNav = false;
		c.bBlockAttackTranslation = false;
		c.Anim_EnableTranslation(true);
	}
	c.bBump_AllowNav = !c.bBump_AtLedge && !c.bBump_AtWall;
}











































// Keeps a dead or reacting character out of the walls: if one is too close on any side, it nudges the character
// away and pushes the living characters nearby aside. Each check is made at another height. The nudge gets
// weaker if it goes back and forth. Only for reactions above power level 1.
void char_script_BaseCharacter::React_DetectObstructions() // FUNCTION: SHH 0x10acbc90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	int iPowerLevel = 0;
	if (!(c.Health_GetPoints() > 0.0f))
		iPowerLevel = 4;
	else
		iPowerLevel = c.GetLastReactionPowerLevel();
	if (iPowerLevel > c.iBump_PowerLevel)
		c.iBump_PowerLevel = iPowerLevel;
	if (c.iBump_PowerLevel <= 1)
	{
		c.bNudgedLastFrame = false;
		return;
	}
	if (c.tReactBump_PollTimer > 0)
	{
		c.tReactBump_PollTimer--;
		return;
	}
	c.tReactBump_PollTimer = 0;
	c.rBump_TestDirection = c.rBump_TestDirection_Override;
	float rWallAllowance = 0.0f;
	float rWallAllowance_2 = 0.0f;
	if (c.rBump_WallDistOverride >= 0.0)
	{
		rWallAllowance = c.rBump_WallDistOverride;
		rWallAllowance_2 = c.rBump_WallDistOverride * c.rBump_WallDistOverride;
	}
	else if (c.iBump_PowerLevel == 2)
	{
		rWallAllowance = 35.0f;
		rWallAllowance_2 = 1225.0f;
	}
	else if (c.iBump_PowerLevel == 3)
	{
		rWallAllowance = 45.0f;
		rWallAllowance_2 = 2125.0f;
	}
	else
	{
		rWallAllowance = 55.0f;
		rWallAllowance_2 = 3025.0f;
	}
	TVector vNudgeDir(0.0f, 0.0f, 0.0f);
	float rTestDist = 0.0f;
	if (c.rBump_TestDirection == 0.0 || c.rBump_TestDirection > 1000.0)
	{
		rTestDist = c.DistToWall(0.0f, c.rBump_TestHeight, rWallAllowance, bBumpDisplayed, 0);
		if (rTestDist < rWallAllowance_2)
			vNudgeDir.z += -(TTickTime::m_tps * c.GetElapsed() > 1.0f ? 2.0 * (TTickTime::m_tps * c.GetElapsed()) : 2.0);
	}
	if (c.rBump_TestDirection == 180.0 || c.rBump_TestDirection > 1000.0)
	{
		rTestDist = c.DistToWall(180.0f, c.rBump_TestHeight, rWallAllowance, bBumpDisplayed, 0);
		if (rTestDist < rWallAllowance_2)
			vNudgeDir.z += (TTickTime::m_tps * c.GetElapsed() > 1.0f ? 2.0 * (TTickTime::m_tps * c.GetElapsed()) : 2.0);
	}
	if (c.rBump_TestDirection == -90.0 || c.rBump_TestDirection > 1000.0)
	{
		rTestDist = c.DistToWall(-90.0f, c.rBump_TestHeight, rWallAllowance, bBumpDisplayed, 0);
		if (rTestDist < rWallAllowance_2)
			vNudgeDir.x += (TTickTime::m_tps * c.GetElapsed() > 1.0f ? 2.0 * (TTickTime::m_tps * c.GetElapsed()) : 2.0);
	}
	if (c.rBump_TestDirection == 90.0 || c.rBump_TestDirection > 1000.0)
	{
		rTestDist = c.DistToWall(90.0f, c.rBump_TestHeight, rWallAllowance, bBumpDisplayed, 0);
		if (rTestDist < rWallAllowance_2)
			vNudgeDir.x += -(TTickTime::m_tps * c.GetElapsed() > 1.0f ? 2.0 * (TTickTime::m_tps * c.GetElapsed()) : 2.0);
	}
	if (vNudgeDir.x != 0.0 || vNudgeDir.z != 0.0)
	{
		c.Nav_PushCharacters((TTickTime::m_tps * c.GetElapsed() > 1.0f ? 2.0 * (TTickTime::m_tps * c.GetElapsed()) : 2.0) + (TTickTime::m_tps * c.GetElapsed() > 1.0f ? 2.0 * (TTickTime::m_tps * c.GetElapsed()) : 2.0) * 0.5, 65.0f);
		c.Anim_Translate(false, false, false);
		if (c.bNudgedLastFrame)
		{
			if ((vNudgeDir.x != 0.0 && c.vLastNudgeDir.x != 0.0 && MathIsEqual(vNudgeDir.x * c.rBump_HarmonicDampener, -c.vLastNudgeDir.x, 1.5f))
				|| (vNudgeDir.z != 0.0 && c.vLastNudgeDir.z != 0.0 && MathIsEqual(vNudgeDir.z * c.rBump_HarmonicDampener, -c.vLastNudgeDir.z, 1.5f))
				|| (vNudgeDir.x != 0.0 && c.vLastNudgeDir.z != 0.0 && MathIsEqual(vNudgeDir.x * c.rBump_HarmonicDampener, -c.vLastNudgeDir.z, 1.5f))
				|| (vNudgeDir.z != 0.0 && c.vLastNudgeDir.x != 0.0 && MathIsEqual(vNudgeDir.z * c.rBump_HarmonicDampener, -c.vLastNudgeDir.x, 1.5f)))
			{
				c.rBump_HarmonicDampener *= 0.5;
			}
		}
		vNudgeDir *= c.rBump_HarmonicDampener;
		c.Phys_Nudge(vNudgeDir.x, 0.0f, vNudgeDir.z);
		c.bNudgedLastFrame = true;
		c.vLastNudgeDir = vNudgeDir;
	}
	else
	{
		c.bNudgedLastFrame = false;
	}
	if (c.rBump_TestHeight == 40.0)
		c.rBump_TestHeight = 15.0f;
	else if (c.rBump_TestHeight == 15.0)
		c.rBump_TestHeight = 65.0f;
	else
		c.rBump_TestHeight = 40.0f;
}




















































// Sets the wall distance and the only direction (0, 90, 180 or -90 degrees) that the wall check during a
// reaction uses, instead of the defaults.
void char_script_BaseCharacter::React_OverrideBumpParameters(float rWallDistOverride, float iDirectionOverride) // FUNCTION: SHH 0x10acc9e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.rBump_WallDistOverride = rWallDistOverride;
	c.rBump_TestDirection_Override = iDirectionOverride;

}



// Puts the wall check for reactions back to its defaults: distance by power level, and all four directions.
void char_script_BaseCharacter::React_ClearBumpParameters() // FUNCTION: SHH 0x10acca20
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.iBump_PowerLevel = 0;
	c.rBump_WallDistOverride = -1.0f;
	c.rBump_TestDirection = 1.0e38f;
	c.rBump_TestDirection_Override = 1.0e38f;
	c.rBump_TestHeight = 0.0f;




}




// Turns the adjustment of the feet to the ground on or off.
void char_script_BaseCharacter::FootLeveling_Enable(bool bEnable) // FUNCTION: SHH 0x10acca90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.EnableFootLeveling(bEnable);
}




// Plays an animated camera on the path nearest to the present view. Only works if the player takes part: as
// this character (bPlayerIsGA) or as Alex in the role of its stalk target. Returns -1 otherwise.
int char_script_BaseCharacter::AnimCam_StandardPlay(int AnimCamID, float blendIn, float blendOut, bool bMoveWhileBlending, TINTERPTYPE interpType, bool bPlayerIsGA) // FUNCTION: SHH 0x10accac0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);

	if (bPlayerIsGA ? (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) : c.GetCharacterClass(c.stalkTarget) == 1)
	{
		TAnimatedCameraPotentialPathSet pathSet(AnimCamID);
		c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, blendIn, blendOut, bMoveWhileBlending, interpType);
		return c.AnimCam_Play(pathSet);
	}
	return -1;
}

// Plays an animated camera with no preference among its five paths. -1 if the player does not take part.
int char_script_BaseCharacter::AnimCam_RandomPlay(int AnimCamID, float blendIn, float blendOut, bool bMoveWhileBlending, TINTERPTYPE interpType, bool bPlayerIsGA) // FUNCTION: SHH 0x10accc00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);

	if (bPlayerIsGA ? (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) : c.GetCharacterClass(c.stalkTarget) == 1)
	{
		TAnimatedCameraPotentialPathSet pathSet(AnimCamID);
		for (int i = 0; i < 5; i++)
		{
			pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(0, i, blendIn, blendOut, bMoveWhileBlending, interpType));
		}
		return c.AnimCam_Play(pathSet);
	}
	return -1;
}

// Plays an animated camera, preferably on the given path. Returns -1 if the player does not take part.
int char_script_BaseCharacter::AnimCam_PreferLastPath(int AnimCamID, int nLastPath, float blendIn, float blendOut, bool bMoveWhileBlending, TINTERPTYPE interpType, bool bPlayerIsGA) // FUNCTION: SHH 0x10accdc0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);

	if (bPlayerIsGA ? (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) : c.GetCharacterClass(c.stalkTarget) == 1)
	{
		TAnimatedCameraPotentialPathSet pathSet(AnimCamID);
		for (int i = 0; i < 5; i++)
		{
			pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(i != nLastPath, i, blendIn, blendOut, bMoveWhileBlending, interpType));
		}
		return c.AnimCam_Play(pathSet);
	}
	return -1;
}



// Picks the set of footstep sounds: a walk if the stick is pushed, or during a dodge or an interaction, and
// "Idle" otherwise. Needlers always use their own set, and walking Order soldiers have one too.
void char_script_BaseCharacter::Nav_UpdateFootsteps() // FUNCTION: SHH 0x10accf90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);


	if (c.GetCharacterClass(0) == CHARCLASS_Needler)
		c.SetFootstepState("Needler_Walk");

	else if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 10) || c.IsSqCat(_sqcat_dodge, -1))
	{

		if (c.GetCharacterClass(0) == CHARCLASS_Order)
			c.SetFootstepState("Order_Walk");
		else
			c.SetFootstepState("Walk");
	}
	else
		c.SetFootstepState("Idle");
}





// Fits the speed of the walk animation to how far the stick is pushed, within the limits of the present way of
// moving. Then updates the rotation and, unless the character aims, the direction blend. While the player aims,
// it looks for the character under the crosshair.
void char_script_BaseCharacter::Nav_UpdateStickControl() // FUNCTION: SHH 0x10acd0b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	const bool bBumpAllowNav = c.bBump_DetectionAllowed ? c.bBump_AllowNav : 1;
	float rStickSpeed = bBumpAllowNav ? c.replicatedControls.ctrlSpeed : 0.0f;
	bool bStickInNavState = bBumpAllowNav ? !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) : false;
	float rStickSpeedMin = c.Default_Stick_Min;
	float rStickSpeedMax = c.Default_Stick_Max;
	float rAnimSpeedMin = 0.0f;
	float rAnimSpeedMax = 0.0f;
	if ((c.nav_State == 5 || c.nav_State == 6 || c.nav_State == 7) && !bStickInNavState && c.Player_Controlled())
	{
		rStickSpeed = c.replicatedControls.ctrlCameraSpeed;
		bStickInNavState = !(c.replicatedControls.ctrlCameraSpeed <= 0.1f);
	}
	switch (c.nav_State)
	{
	case 3:
		bStickInNavState = c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max;
	case 2:
		rStickSpeedMin = c.Walk_Stick_Min; rStickSpeedMax = c.Run_Stick_Max;
		rAnimSpeedMin = c.Walk_Anim_Speed_Min; rAnimSpeedMax = c.Run_Anim_Speed_Max;
		break;
	case 6:
		rAnimSpeedMin = c.Stalk_Anim_Speed_Min; rAnimSpeedMax = c.Stalk_Anim_Speed_Max;
		break;
	case 7:
		rAnimSpeedMin = c.Precision_Anim_Speed_Min;
		rAnimSpeedMax = c.Precision_Anim_Speed_Max;
		break;
	case 4: rAnimSpeedMin = c.Splash_Anim_Speed_Min; rAnimSpeedMax = c.Splash_Anim_Speed_Max; break;
	case 5: rAnimSpeedMin = c.Wade_Anim_Speed_Min; rAnimSpeedMax = c.Wade_Anim_Speed_Max; break;
	default:
		ASSERT(0);
		break;
	}
	if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 2)
	{
		if (c.nav_State == 3)
		{
			rAnimSpeedMin = c.Walk_Anim_Speed_Min;
			rAnimSpeedMax = 1.5f;
		}
		else if (c.nav_State == 2)
		{
			rAnimSpeedMin = c.Walk_Anim_Speed_Min;
			rAnimSpeedMax = c.Walk_Anim_Speed_Max;
		}
	}




	const bool bStickInIdle = c.replicatedControls.ctrlSpeed == 0.0 && c.bBump_AllowNav;
	if (c.replicatedControls.ctrlCameraSpeed != 0.0 || !bStickInIdle || c.rLastNavX != 0.0 || c.rLastNavX != 0.0)
	{
		const float rAnimSpeed = bStickInNavState ? rStickSpeed : MMax(MathAbs(c.rLastNavX), MathAbs(c.rLastNavZ));
		const float rAnimScale = (rAnimSpeed - rStickSpeedMin) / (rStickSpeedMax - rStickSpeedMin);
		c.Anim_SetSpeed(rAnimSpeedMin + (rAnimSpeedMax - rAnimSpeedMin) * rAnimScale, 0);
	}
	else if (c.bIdleStalkTransition)
	{
		c.Anim_SetSpeed(1.25f, 0);
	}
	else
	{
		c.Anim_SetSpeed(1.0f, 0);
	}
	if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6)
	{
		if (c.fStickyTimer > 0.0)
			c.fStickyTimer -= c.GetElapsed();
		c.rangedTarget = Weapon_GetCharacterUnderCursor(2);
	}
	else
	{
		c.rangedTarget = 0;
		c.fStickyTimer = 0.0f;
	}
	c.Nav_UpdateRotation();
	if (!(c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6))
		c.Nav_UpdateBlendRatio();































}




// Stops the character's movement at once, without slowing down first.
void char_script_BaseCharacter::Nav_ClearDecel() // FUNCTION: SHH 0x10acd880
{ SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.rLastNavZ = 0.0f; c.rLastNavX = 0.0f;
	c.rCurNavZ = 0.0f; c.rCurNavX = 0.0f;

}


// Stops the movement at once. During a committed sequence it also ends any pending turn and, except in a dodge,
// puts the animation back to normal speed.
void char_script_BaseCharacter::Nav_Reset() // FUNCTION: SHH 0x10acd8e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.Nav_ClearDecel();
	if (c.IsSqCat(_sqcat_fullycommitted, -1))
	{
		if (!c.IsSqCat(_sqcat_dodge, -1))
			c.Anim_SetSpeed(1.0f, 0);
		c.ResetIntendedFacingDir();
	}



}



// Slows one movement axis down towards 0, at the rate for the present way of moving. Changes rLastNav and also
// returns it.
float char_script_BaseCharacter::Nav_UpdateDecel(float& rLastNav) // FUNCTION: SHH 0x10acd940
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);


	if (rLastNav != 0.0f)
	{
		float rDecel = c.Stalk_Decel_Inc;
		if (c.nav_State == WALKING || c.nav_State == SPLASHING)
			rDecel = c.Walk_Decel_Inc;
		else if (c.nav_State == RUNNING)
			rDecel = c.Run_Decel_Inc;
		else if (c.nav_State == PRECISION)
			rDecel = c.Precision_Decel_Inc;
		rDecel *= TTickTime::m_tps * c.GetElapsed();
		if (MAbs(rLastNav) > rDecel)
			rLastNav += rLastNav > 0.0f ? -rDecel : rDecel;
		else
			rLastNav = 0.0f;
	}



	return rLastNav;
}


// Returns the last movement value, moved one step towards the wanted one at the rate for the present way of
// moving.
float char_script_BaseCharacter::Nav_UpdateAccel(float rCurNav, float rLastNav) // FUNCTION: SHH 0x10acdab0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	float rNewNav = rLastNav;
	if (rCurNav != rLastNav)
	{
		float rAccelInc = c.Stalk_Accel_Inc;
		if (c.nav_State == WALKING || c.nav_State == SPLASHING)
			rAccelInc = c.Walk_Accel_Inc;
		else if (c.nav_State == RUNNING)
			rAccelInc = c.Run_Accel_Inc;
		else if (c.nav_State == PRECISION)
			rAccelInc = c.Precision_Accel_Inc;
		rAccelInc *= TTickTime::m_tps * c.GetElapsed();
		const float rNavDiff = MAbs(rCurNav - rLastNav);
		if (rNavDiff <= rAccelInc)
			rNewNav += (rCurNav < rLastNav) ? -rNavDiff : rNavDiff;
		else
			rNewNav += (rCurNav < rLastNav) ? -rAccelInc : rAccelInc;
	}
	return rNewNav;






}





// Turns the character for this tick. An aiming player follows the right stick or the mouse, and the stick is
// slowed down while a target is under the crosshair. A stalking character turns to its target, faster the
// further it is off. Otherwise it turns the way that the input points.
void char_script_BaseCharacter::Nav_UpdateRotation() // FUNCTION: SHH 0x10acdc70
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	const bool bPlayerControlled = c.Player_Controlled();
	const bool bUsingCharRel = c.IsUsingCharacterRelativeControls();
	if (bPlayerControlled)
	{
		if (c.bCombatCameraOn && !bUsingCharRel)
			c.StartUsingCharacterRelativeControls();
		else if (!c.bCombatCameraOn && bUsingCharRel)
			c.StopUsingCharacterRelativeControls();
	}
	else if (!bUsingCharRel)
		c.StartUsingCharacterRelativeControls();
	if (c.bDisableAllRotation)
		return;
	const bool bInPrecision = (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6);
	if (bInPrecision && c.Player_Controlled() && c.GetID() == c.GetPlayerID())
	{
		if (c.rangedTarget != 0)
		{
			float distance = c.Target_Distance(c.rangedTarget, 0.0f, 0.0f, 0.0f);
			if (distance > 200.0f)
				c.fStickyTimer = MMax(0.25f - (distance / 800.0f) * 0.15f, 0.1f);
			else
				c.fStickyTimer = 0.25f;
		}
		if ((!(c.replicatedControls.ctrlCameraSpeed <= 0.1f) && (c.replicatedControls.ctrlCameraX * c.replicatedControls.ctrlCameraX) > 0.01f) || (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()))
		{
			float inputRotation;
			if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
				inputRotation = c.replicatedControls.ctrlCameraX * 0.5f;
			else
				inputRotation = MMax(c.replicatedControls.ctrlCameraX * c.replicatedControls.ctrlCameraX, 0.01f);
			float targetScale = 1.0f;
			if (c.fStickyTimer > 0.0f && (IStandard->base.pIF->pDynamicParams->inputstream && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()))
			{
				if (c.rangedTarget != 0)
				{
					float distance = c.Target_Distance(c.rangedTarget, 0.0f, 0.0f, 0.0f);
					if (distance > 200.0f)
						targetScale = MMax(0.5f - (distance / 800.0f) * 0.2f, 0.3f);
					else
						targetScale = 0.5f;
				}
				else
					targetScale = 0.5f;
			}
			c.fHorizPrevInput = c.SmoothInput(c.fHorizPrevInput * targetScale, inputRotation * targetScale, c.fHorizStickVelocity, 0.3f, inputRotation * targetScale);
			float rotationScale;
			if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
			{
				static float s_fMouseHorizScale = -80.0f; rotationScale = c.replicatedControls.ctrlCameraX * s_fMouseHorizScale;
			}
			else
			{
				rotationScale = c.GetElapsed() * c.fHorizPrevInput * ((c.replicatedControls.ctrlCameraX > 0.0f) ? -100.0f : 100.0f);
			}
			c.RotateFacing(rotationScale);
			c.SetIntendedFacingDir(c.grCharFacingDir(0));
		}
		else
		{
			if (c.fStickyTimer > 0.0f)
			{
				bool bBumpAllowNav = c.bBump_DetectionAllowed ? c.bBump_AllowNav : 1;
				bool bStickInNavState = !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min);
				float extraRotation = 0.0f;
				if (bStickInNavState && bBumpAllowNav)
				{
					extraRotation = c.GetElapsed() * c.replicatedControls.ctrlX * 100.0 * 0.05f;
					c.RotateFacing(extraRotation);
					c.SetIntendedFacingDir(c.grCharFacingDir(0));
				}
			}
			c.fHorizPrevInput = 0.0f;
			c.fHorizStickVelocity = 0.0f;
		}
	}
	else if (c.stalkTarget != 0 && ((c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8) || (!(c.Player_Controlled() && c.GetID() == c.GetPlayerID()) && bInPrecision)))
	{
		c.SetTurnScale(MAbs(c.Target_Angle(c.stalkTarget)) / 180.0f);
		c.SetTurnSpeed((c.Stalk_TurnSpeed_Max - c.Stalk_TurnSpeed_Min) * c.GetTurnScale() + c.Stalk_TurnSpeed_Min);
		if (c.GetTurnSpeed() > 0.0f)
		{
			if (c.Rotate_FaceTarget(c.stalkTarget, c.GetTurnSpeed(), 0, 0.0f))
			{
				c.SetIntendedFacingDir(c.grCharFacingDir(0));
			}
		}
	}
	else
	{
		const bool bCameraLocked = c.IsCameraLocked() || c.IsLDCamera();
		const bool bNeedCamRel = bPlayerControlled && !bCameraLocked;
		float rCtrlX = c.replicatedControls.ctrlX;
		float rCtrlZ = c.replicatedControls.ctrlZ;
		float rCtrlSpeed = c.replicatedControls.ctrlSpeed;
		if (bNeedCamRel)
		{
			rCtrlX = c.replicatedControls.ctrlCameraX;
			rCtrlZ = 0.0f;
			rCtrlSpeed = (c.replicatedControls.ctrlCameraSpeed <= 0.1f) ? 0.0f : c.replicatedControls.ctrlCameraSpeed;
		}
		TVector vIntendedFacing = c.grCharFacingDir(0);
		if (rCtrlX != 0.0f || rCtrlZ != 0.0f)
		{
			if (bNeedCamRel || !bPlayerControlled)
				vIntendedFacing = c.grCtrlFacingDir_CharRel(rCtrlX, rCtrlZ);
			else
				vIntendedFacing = c.grCtrlFacingDir_CamRel(rCtrlX, rCtrlZ);
		}
		c.SetIntendedFacingDir(vIntendedFacing);
		const float rAbsAngleDelta = (rCtrlX != 0.0f || rCtrlZ != 0.0f) ? MAbs(c.grFacingAngle(c.IntendedFacingDir())) : 0.0f;
		if (bNeedCamRel)
		{
			float rTurnScale;
			if ((!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && !c.bIMS_AttemptingToAttach)
				rTurnScale = MAbs(rCtrlX);
			else
				rTurnScale = (MAbs(rCtrlX) >= c.Default_Stick_Min) ? rCtrlSpeed : 0.0f;
			if (rTurnScale != 0.0f && ((IStandard->base.pIF->pDynamicParams->inputstream && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) || c.bIMS_AttemptingToAttach))
			{
				float rAnglePeak = MAbs(c.replicatedControls.ctrlCameraAngle);
				if (rAnglePeak > 90.0f)
				{
					rAnglePeak = 90.0f - (rAnglePeak - 90.0f);
				}
				rTurnScale = (rAnglePeak / 90.0f) * c.replicatedControls.ctrlCameraSpeed;
				rTurnScale = rTurnScale * rTurnScale;
				if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
				{
					c.Turn_Duration++;
				}
			}
			if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && c.Turn_Duration.time > 0.0f && ((IStandard->base.pIF->pDynamicParams->inputstream && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) || c.bIMS_AttemptingToAttach))
			{
				float timeScale = (c.Turn_Duration.time / 1.3f) + 0.5f;
				timeScale = MClamp(timeScale, 0.5f, 1.1f);
				c.SetTurnScale(timeScale * rTurnScale);
			}
			else
			{
				c.SetTurnScale(rTurnScale);
			}
		}
		else if (rAbsAngleDelta != 0.0f)
		{
			c.SetTurnScale((rAbsAngleDelta / 180.0f) * rCtrlSpeed);
		}
		float rSpeedMin = 0.0f;
		float rSpeedRange = 0.0f;
		if (c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min)
		{
			rSpeedMin = c.Idle_TurnSpeed_Min;
			rSpeedRange = c.Idle_TurnSpeed_Max - rSpeedMin;
		}
		else
		{
			switch (c.nav_State)
			{
			default:
				rSpeedMin = c.Walk_TurnSpeed_Min;
				rSpeedRange = c.Walk_TurnSpeed_Max - rSpeedMin;
				break;
			case RUNNING:
				rSpeedMin = c.Run_TurnSpeed_Min;
				rSpeedRange = c.Run_TurnSpeed_Max - rSpeedMin;
				break;
			case PRECISION:
				rSpeedMin = c.Precision_TurnSpeed_Min;
				rSpeedRange = c.Precision_TurnSpeed_Max - rSpeedMin;
				break;
			}
		}
		float rTurnSpeed;
		if ((!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && !c.bIMS_AttemptingToAttach && bPlayerControlled)
		{
			static float s_fMouseTurnScale = 2800.0f; rTurnSpeed = c.GetTurnScale() * s_fMouseTurnScale;
			c.SetTurnScale((rTurnSpeed - rSpeedMin) / rSpeedRange);
		}
		else
		{
			rTurnSpeed = c.GetTurnScale() * rSpeedRange + rSpeedMin;
		}
		c.SetTurnSpeed(rTurnSpeed);
		if (c.GetTurnScale() == 0.0f)
		{
			c.ResetIntendedFacingDir();
			c.Turn_Duration = 0;
		}
		else if (c.IsCurSequence(c.sTurnL_Precision) || c.IsCurSequence(c.sTurnR_Precision) || c.IsCurSequence(c.sTurnL_Stalk) || c.IsCurSequence(c.sTurnR_Stalk) || c.IsCurSequence(c.sTurnL_Hurt) || c.IsCurSequence(c.sTurnR_Hurt) || c.IsCurSequence(c.sTurnL_Wade) || c.IsCurSequence(c.sTurnR_Wade) || c.IsCurSequence(c.sTurnL) || c.IsCurSequence(c.sTurnR))
		{
			const float rAnimSpeed = (bPlayerControlled && bCameraLocked) ? 2.0 : ((c.Turn_AnimSpeed_Max - c.Turn_AnimSpeed_Min) * c.GetTurnScale() + c.Turn_AnimSpeed_Min);
			c.Anim_SetSpeed(rAnimSpeed, 0);
		}
		if (!c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0) && rAbsAngleDelta != 0.0f)
		{
			if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6 && c.PrecisionMode == 0)
			{
				vIntendedFacing = c.Camera_LookDirection();
				vIntendedFacing.y = 0.0f;
				c.SetIntendedFacingDir(vIntendedFacing);
			}
			if (MAbs(c.AI_GetAngleToFacing(c.IntendedFacingDir())) > 5.0f)
			{
				c.Rotate_TowardsFacing(c.IntendedFacingDir(), c.GetTurnSpeed(), false, false);
			}
		}
	}
	if (!bInPrecision)
	{
		c.fHorizPrevInput = 0.0f;
		c.fHorizStickVelocity = 0.0f;
	}
	if (bFacingDisplayed)
	{
		TVector vFrom;
		vFrom = c.GetCharacterPosition(-1);
		vFrom.y += 5.0f;
		TVector vTo;
		vTo = vFrom + c.IntendedFacingDir() * 100.0f;
		c.ScriptDebug_Line(vFrom, vTo, 0.25f, TRGB(1.0f, 0.0f, 1.0f));
	}
}
























// Turns the stick input into the direction blend of the walk animations, with acceleration and slowing down.
// For human characters it also shifts the mix of walking and running gradually to the wanted one.
void char_script_BaseCharacter::Nav_UpdateBlendRatio() // FUNCTION: SHH 0x10acf860
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.bCharacterIsHuman && c.nav_State != STALKING && c.nav_State != WADING)
	{
		const bool bRatioOutOfSync = c.ActualBlendRatio != c.IntendedBlendRatio;
		const bool bAllowUpdate = bRatioOutOfSync && (c.IsCurSequence(c.sOmni_NavF) || c.IsCurSequence(c.sOmni_NavB) || c.IsCurSequence(c.sOmni_NavF_Hurt) || c.IsCurSequence(c.sOmni_NavB_Hurt));
		if (bAllowUpdate)
		{
			const float rBlendInc = 0.05f;
			float rRatioModifier = (c.IntendedBlendRatio == 0.0) ? (rBlendInc * -1.0) : rBlendInc;
			rRatioModifier *= TTickTime::m_tps * c.GetElapsed();
			c.ActualBlendRatio = MClamp(c.ActualBlendRatio + rRatioModifier, 0.0f, 1.0f);
		}
	}
	const bool bUseCamRelControls = !c.IsUsingCharacterRelativeControls();
	const bool bBumpAllowNav = c.bBump_DetectionAllowed ? c.bBump_AllowNav : 1;
	const bool bStickInIdle = bBumpAllowNav ? (c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) : 0;
	float rNavX = bBumpAllowNav ? c.replicatedControls.ctrlX : 0.0f;
	float rNavZ = bBumpAllowNav ? c.replicatedControls.ctrlZ : 0.0f;
	float rNavSpeed = bBumpAllowNav ? c.replicatedControls.ctrlSpeed : 0.0f;
	if (bUseCamRelControls && !bStickInIdle)
	{
		c.ConvertStickInputToCamRel(rNavX, rNavZ);
		rNavX = MClamp(rNavX, -rNavSpeed, rNavSpeed);
		rNavZ = MClamp(rNavZ, -rNavSpeed, rNavSpeed);
	}
	c.rCurNavX = bStickInIdle ? c.Nav_UpdateDecel(c.rLastNavX) : c.Nav_UpdateAccel(rNavX, c.rLastNavX);
	c.rCurNavZ = bStickInIdle ? c.Nav_UpdateDecel(c.rLastNavZ) : c.Nav_UpdateAccel(rNavZ, c.rLastNavZ);
	c.Nav_UpdateOmniBlend();









}



// Passes the present movement direction and the walk and run mix on to the animation that is playing.
void char_script_BaseCharacter::Nav_UpdateOmniBlend() // FUNCTION: SHH 0x10acfd60
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.Setup4AnimAndCenterBlend(c.rCurNavX, c.rCurNavZ, c.rLastNavX, c.rLastNavZ, c.Stalk_InnerRadius, c.GetElapsed(), 20.0f);
	c.Setup2AnimBlend(c.ActualBlendRatio);
	c.UpdateBlendRatio(0, 1.0f);
}



// Pushes all living characters within the radius away from this one, horizontally, by the given distance.
// Returns true if there was one; this character counts too while it is alive.
bool char_script_BaseCharacter::Nav_PushCharacters(float rNudgeDist, float rRadius) // FUNCTION: SHH 0x10acfdf0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	bool bPushedACharacter = false;
	const int iCharID = c.GetID();
	TArray<scripting::TScriptCharacter*> dCharacters;
	dCharacters.SetAllocLength(100);
	c.List_GetNearCharacters(dCharacters, rRadius);
	for (int i = 0, Count = dCharacters.Length(); i < Count; ++i)
	{
		if (dCharacters[i]->Health_GetPoints() <= 0.0f)
			continue;
		bPushedACharacter = true;
		TVector vNudgeDir = -dCharacters[i]->Target_DirLocal(iCharID);
		vNudgeDir.x *= rNudgeDist;
		vNudgeDir.y *= rNudgeDist;
		vNudgeDir.z *= rNudgeDist;
		dCharacters[i]->Phys_Nudge(vNudgeDir.x, 0.0f, vNudgeDir.z);
	}
	return bPushedACharacter;

















}


// Slows the swing down while the attack button is held between the start and end tick, so that a heavy attack
// can be charged. After iChargedTick ticks it goes on at full speed and gets the label, which marks it as a
// charged attack. The controller shakes meanwhile, harder once the attack is charged.
void char_script_BaseCharacter::Melee_ChargeUpAttack(const char* sLabelName, int iStartTick, int iEndTick, int iChargedTick, float rMinAnimSpeed, float rMaxAnimSpeed, float rAnimAccel) // FUNCTION: SHH 0x10ad0010
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	const int iLastTick = c.Sequence_GetLength(0);
	ASSERTMSG((iStartTick >= 0), "The start tick must be greater than zero.");
	ASSERTMSG((iStartTick < iEndTick), "The start tick must be less than the end tick.");
	ASSERTMSG((iEndTick < iLastTick), "The end tick must be less than the sequence's length.");
	const int iCurrentTick = c.Sequence_GetTick(0);
	const bool bAfterWindow = iCurrentTick > iEndTick;
	if (iCurrentTick <= iStartTick && c.tTicksSpentInSeq.time != 0.0f)
	{
		c.tTicksSpentInSeq = 0;
	}
	else if (iCurrentTick >= iStartTick)
	{
		c.tTicksSpentInSeq++;
		if (bAfterWindow)
		{
			c.Anim_SetSpeed(rMaxAnimSpeed, 0);
		}
		else if (c.tTicksSpentInSeq >= iChargedTick && c.giCommand_On(4, 0) > 0)
		{
			c.Anim_SetSpeed(rMaxAnimSpeed, 0);
			c.SetLabel(sLabelName);
		}
		else
		{
			const float iAccruedAccel = rAnimAccel * TTickTime::TimeToTicks(c.GetElapsed());
			const bool bReduceSpeed = c.giCommand_On(4, 0) > 0 && !bAfterWindow;
			float rAnimSpeed = c.Anim_GetSpeed(0) + (bReduceSpeed ? -iAccruedAccel : iAccruedAccel);
			rAnimSpeed = MClamp(rAnimSpeed, rMinAnimSpeed, rMaxAnimSpeed);
			c.Anim_SetSpeed(rAnimSpeed, 0);
		}
	}
	const bool bStartRumble = iCurrentTick >= iStartTick;
	const bool bEndRumble = iCurrentTick >= iEndTick + 5;
	if (c.giCommand_On(4, 0) > 0 && bStartRumble && !bEndRumble)
	{
		const bool bPlayHeavy = c.tTicksSpentInSeq >= iChargedTick - 1;
		if (bPlayHeavy)
		{
			c.StopRumble("FallLite");
			c.PlayRumble("FallHeavy", 0.175f, 0.0f, 0.0f, false, 60.0f);
		}
		else
		{
			c.PlayRumble("FallLite", 0.25f, 0.0f, 0.0f, false, 60.0f);
		}
	}
	else
	{
		c.StopRumble("FallLite");
	}











}


// Slows the block animation down while the player holds the dodge button, between the start and end tick. An AI
// character holds it for 10 to 25 ticks at a time, again and again.
void char_script_BaseCharacter::Melee_HoldBlockPose(int iStartTick, int iEndTick, float rMinAnimSpeed, float rMaxAnimSpeed, float rAnimAccel) // FUNCTION: SHH 0x10ad0460
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	const int iLastTick = c.Sequence_GetLength(0);
	ASSERTMSG((iStartTick >= 0), "The start tick must be greater than zero.");
	ASSERTMSG((iStartTick < iEndTick), "The start tick must be less than the end tick.");
	ASSERTMSG((iEndTick < iLastTick), "The end tick must be less than the sequence's length.");
	const int iCurrentTick = c.Sequence_GetTick(0);
	if (iCurrentTick <= iStartTick && c.tTicksSpentInSeq.time != 0.0f)
	{
		c.tTicksSpentInSeq = 0;
		c.tDefenseHeldTimer = 0;
	}
	else if (iCurrentTick >= iStartTick)
	{
		const bool bAfterWindow = iCurrentTick > iEndTick;
		c.tTicksSpentInSeq++;
		bool bDefenseHeld = c.giCommand_On(6, 0) > 0;
		if (!c.Player_Controlled())
		{
			if (c.tDefenseHeldTimer == 0)
				c.tDefenseHeldTimer = c.giRandom(10, 25);
			else if (c.tDefenseHeldTimer > 0)
				c.tDefenseHeldTimer--;
			else if (c.tDefenseHeldTimer != -1)
				c.tDefenseHeldTimer == -1; // Original typo: comparison instead of assignment.
			bDefenseHeld = c.tDefenseHeldTimer > 0;
		}
		const float iAccruedAccel = rAnimAccel * TTickTime::TimeToTicks(c.GetElapsed());
		const bool bReduceSpeed = bDefenseHeld && !bAfterWindow;
		float rAnimSpeed = c.Anim_GetSpeed(0) + (bReduceSpeed ? -iAccruedAccel : iAccruedAccel);
		rAnimSpeed = MClamp(rAnimSpeed, rMinAnimSpeed, rMaxAnimSpeed);
		c.Anim_SetSpeed(rAnimSpeed, 0);
	}

















}


// Lets the target make a perfect dodge around the moment at which the attack hits: from
// iBackFramesFromArmedFrame before it to 5 frames after it, or to the given end frame. Does nothing against
// Alex while that is not unlocked for his weapon. During the tutorial it also shows the defense hint.
void char_script_BaseCharacter::Melee_OfferPerfectDefense(const char* sDefenseTag, int iAttackArmedFrame, int iForceWindowEndFrame, int iBackFramesFromArmedFrame) // FUNCTION: SHH 0x10ad0840
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.GetCharacterClass(c.stalkTarget) == 1 && !bPlayer_PerfecDefenseIsUnlocked)
		return;
	const int iLastFrame = c.Sequence_GetLength(0);
	const int iSequenceTick = c.Sequence_GetTick(0);
	const int iWindowStart = iAttackArmedFrame - iBackFramesFromArmedFrame;
	const int iWindowEnd = (iForceWindowEndFrame == -1) ? (iAttackArmedFrame + 5) : iForceWindowEndFrame;
	const bool bBeforeWindow = iSequenceTick < iWindowStart;
	const bool bAfterWindow = iSequenceTick > iWindowEnd;
	const bool bInWindow = !bBeforeWindow && !bAfterWindow;
	if (bBeforeWindow && c.bOfferingPerfectDefense)
		c.bOfferingPerfectDefense = false;
	if (bInWindow)
	{
		if (!(c.Player_Controlled() && c.GetID() == c.GetPlayerID()) && c.GetCharacterClass(c.stalkTarget) == 1)
			c.SetMotionBlurNudge(5.0f, 5.0f, 5.0f, -1);
		if (!c.bOfferingPerfectDefense)
		{
			c.bOfferingPerfectDefense = true;
			c.AI_Offer_Dodge(sDefenseTag, 0, true);
		}
	}
	else if (c.bOfferingPerfectDefense)
	{
		c.bOfferingPerfectDefense = false;
		c.AI_Offer_Dodge(sDefenseTag, 0, false);
	}
	if (bTutorial_IsActive)
	{
		const int iTipStart = iWindowStart - 5;
		const bool bInTipWindow = iSequenceTick >= iTipStart && !bAfterWindow;
		if (!c.bTutorial_IsTipOn && bInTipWindow && bPlayer_IsReadyForCombat)
		{
			c.bTutorial_IsTipOn = true;
			c.Hud_TriggerTextMessage(TIDStringLiteral("IDS_COMBAT_DEFENSE"), -1.0f);
		}
		else if (c.bTutorial_IsTipOn && (!bPlayer_IsReadyForCombat || !bInTipWindow))
		{
			c.bTutorial_IsTipOn = false;
			c.Hud_UntriggerTextMessage(TIDStringLiteral("IDS_COMBAT_DEFENSE"));
		}
	}














}




// Remembers a debug line for a melee hit on a wall. Only the last five are kept.
void char_script_BaseCharacter::Melee_WallHitDebug_Set(const TVector& vFrom, const TVector& vTo) // FUNCTION: SHH 0x10ad0b40
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.iHitCount++;
	if (c.iHitCount > 5)
		c.iHitCount = 1;
	if (c.iHitCount == 1)
	{
		c.bHit_1 = true;
		c.vHitFrom_1 = vFrom;
		c.vHitTo_1 = vTo;
	}
	else if (c.iHitCount == 2)
	{
		c.bHit_2 = true;
		c.vHitFrom_2 = vFrom;
		c.vHitTo_2 = vTo;
	}
	else if (c.iHitCount == 3)
	{
		c.bHit_3 = true;
		c.vHitFrom_3 = vFrom;
		c.vHitTo_3 = vTo;
	}
	else if (c.iHitCount == 4)
	{
		c.bHit_4 = true;
		c.vHitFrom_4 = vFrom;
		c.vHitTo_4 = vTo;
	}
	else if (c.iHitCount == 5)
	{
		c.bHit_5 = true;
		c.vHitFrom_5 = vFrom;
		c.vHitTo_5 = vTo;
	}


}




// Draws the last five melee hits on walls as red lines, with a blue ball at the hit and a red one at the far
// end.
void char_script_BaseCharacter::Melee_WallHitDebug_Update() // FUNCTION: SHH 0x10ad0d60
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);

	if (c.bHit_1)
		c.ScriptDebug_Barbell(c.vHitFrom_1, c.vHitTo_1, 0.5f, TRGB(0.0f, 0.0f, 1.0f), TRGB(1.0f, 0.0f, 0.0f), TRGB(1.0f, 0.0f, 0.0f));
	if (c.bHit_2)
		c.ScriptDebug_Barbell(c.vHitFrom_2, c.vHitTo_2, 0.5f, TRGB(0.0f, 0.0f, 1.0f), TRGB(1.0f, 0.0f, 0.0f), TRGB(1.0f, 0.0f, 0.0f));
	if (c.bHit_3)
		c.ScriptDebug_Barbell(c.vHitFrom_3, c.vHitTo_3, 0.5f, TRGB(0.0f, 0.0f, 1.0f), TRGB(1.0f, 0.0f, 0.0f), TRGB(1.0f, 0.0f, 0.0f));
	if (c.bHit_4)
		c.ScriptDebug_Barbell(c.vHitFrom_4, c.vHitTo_4, 0.5f, TRGB(0.0f, 0.0f, 1.0f), TRGB(1.0f, 0.0f, 0.0f), TRGB(1.0f, 0.0f, 0.0f));
	if (c.bHit_5)
		c.ScriptDebug_Barbell(c.vHitFrom_5, c.vHitTo_5, 0.5f, TRGB(0.0f, 0.0f, 1.0f), TRGB(1.0f, 0.0f, 0.0f), TRGB(1.0f, 0.0f, 0.0f));
}

// Chooses the animation for turning on the spot, by the angle to the stalk target or by the stick or mouse.
// Returns false, and leaves sequence alone, if no turn is needed. Also allows rotation by the animation only
// while it turns, attacks, reacts, blocks or grapples.
bool char_script_BaseCharacter::Idle_SelectTurnSequence(short& sequence) // FUNCTION: SHH 0x10ad1500
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.bDisableAllRotation)
		return false;
	float rTurnAngle = 0.0f;
	bool bAllowTurnAnim = true;
	bool bTurnLeft = false;
	bool bTurnRight = false;
	const bool bCameraLocked = c.IsCameraLocked() || c.IsLDCamera();
	if (c.stalkTarget != 0 && (c.nav_State == STALKING || (!c.Player_Controlled() && c.nav_State == PRECISION)))
	{
		rTurnAngle = c.Target_Angle(c.stalkTarget);
		bTurnLeft = rTurnAngle < -45.0;
		bTurnRight = rTurnAngle > 45.0;
		rTurnAngle = MAbs(rTurnAngle);
	}
	else if (c.Player_Controlled() && !bCameraLocked)
	{
		if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		{
			// PC mouse turning: each counter decays by one a tick and gains two while the mouse moves its way.
			static int s_iMouseTurnLeft = 0;
			static int s_iMouseTurnRight = 0;
			s_iMouseTurnLeft--;
			s_iMouseTurnRight--;
			if (c.Command_MouseMovingLeft())
			{
				if (s_iMouseTurnLeft < 0) s_iMouseTurnLeft = 0;
				s_iMouseTurnLeft += 2;
				s_iMouseTurnRight -= 2;
				if (s_iMouseTurnLeft > 10) { bTurnLeft = true; bTurnRight = false; }
			}
			else if (c.Command_MouseMovingRight())
			{
				if (s_iMouseTurnRight < 0) s_iMouseTurnRight = 0;
				s_iMouseTurnRight += 2;
				s_iMouseTurnLeft -= 2;
				if (s_iMouseTurnRight > 10) { bTurnRight = true; bTurnLeft = false; }
			}
		}
		else
		{
			rTurnAngle = MAbs(c.replicatedControls.ctrlCameraAngle);
			bAllowTurnAnim = c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min && c.replicatedControls.ctrlCameraSpeed > 0.21f
					&& MAbs(c.replicatedControls.ctrlCameraX) > 0.05 && rTurnAngle > 20.0f && rTurnAngle <= 160.0f;
			bTurnLeft = STICK_IS_ACTIVE(c, false) && c.Control_DetermineStickInput(false, -90.0f, 180.0f);
			bTurnRight = STICK_IS_ACTIVE(c, false) && c.Control_DetermineStickInput(false, 90.0f, 180.0f);
		}
	}
	else
	{
		rTurnAngle = MAbs(c.replicatedControls.ctrlAngle);
		bAllowTurnAnim = !(STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f));
		bTurnLeft = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 180.0f);
		bTurnRight = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 180.0f);
	}
	const bool bSelectTurnSequence = bAllowTurnAnim && (bTurnLeft || bTurnRight);
	if (bSelectTurnSequence)
	{
		if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 6)
			sequence = bTurnLeft ? c.sTurnL_Precision : c.sTurnR_Precision;
		else if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8)
			sequence = bTurnLeft ? c.sTurnL_Stalk : c.sTurnR_Stalk;
		else if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 2)
			sequence = bTurnLeft ? c.sTurnL_Hurt : c.sTurnR_Hurt;
		else if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 4)
			sequence = bTurnLeft ? c.sTurnL_Wade : c.sTurnR_Wade;
		else
			sequence = bTurnLeft ? c.sTurnL : c.sTurnR;
	}
	c.Anim_EnableRotation(c.IsCurSequence(c.sTurnL_Precision) || c.IsCurSequence(c.sTurnR_Precision) || c.IsCurSequence(c.sTurnL_Stalk)
			|| c.IsCurSequence(c.sTurnR_Stalk) || c.IsCurSequence(c.sTurnL_Hurt) || c.IsCurSequence(c.sTurnR_Hurt)
			|| c.IsCurSequence(c.sTurnL_Wade) || c.IsCurSequence(c.sTurnR_Wade) || c.IsCurSequence(c.sTurnL) || c.IsCurSequence(c.sTurnR)
			|| c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0));
	return bSelectTurnSequence;
}


// Lets an armed human look around after a long wait: a chance of one in three at every 900th tick of idling, if
// no button is pressed. Returns true if sequence is now something other than the plain idle.
bool char_script_BaseCharacter::Idle_SelectIdleSequence(short& sequence) // FUNCTION: SHH 0x10ad2240
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (!c.bCharacterIsHuman || !c.Weapon_IsAnythingHeld(-1))
	{
		c.bIdle_FirstTime = false;
		return false;
	}
	const bool bUsingHurtNav = c.Nav_HurtStateNeeded();
	const short sIdle = bUsingHurtNav ? c.sIdle_Hurt : c.sIdle;
	const short sIdle_Look = bUsingHurtNav ? c.sIdle_Hurt : c.sIdle_Look;
	bool currSeqIsIdleLook = c.GetBaseSeqIndex() == c.sIdle_Look;
	if (!c.bHeadTracking && c.giCommand_On(7, 0) <= 0 && !c.gbCommand_WasOn(0x22, 0, 0, 2) && !c.gbCommand_WasOn(6, 0, 0, 2)
		&& !c.gbCommand_WasOn(5, 0, 0, 2) && !c.gbCommand_WasOn(4, 0, 0, 2) && !c.gbCommand_WasOn(0x18, 0, 0, 2)
		&& !c.gbCommand_WasOn(0x3f, 0, 0, 2) && !c.gbCommand_WasOn(7, 0, 0, 2)
		&& c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min && c.replicatedControls.ctrlCameraSpeed <= 0.1f
		&& (currSeqIsIdleLook || (c.giRandom(0, 2) == 0 && c.tTimeInIdle.ticks > 0 && c.tTimeInIdle.ticks % 900 == 0)))
	{
		sequence = sIdle_Look;
		c.tTimeInIdle = 0;
	}
	else
		c.bIdle_ForceLook = false;
	c.bIdle_FirstTime = false;
	return sequence != sIdle;
}


// Chooses the idle animation: the plain one, a turn, looking around, a duck on the dodge button, or the way out
// of the aiming pose. Injured characters have their own set.
void char_script_BaseCharacter::Idle_UpdateState() // FUNCTION: SHH 0x10ad24b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	const bool bUsingHurtNav = c.Nav_HurtStateNeeded();
	const short sIdle = bUsingHurtNav ? c.sIdle_Hurt : c.sIdle;
	const short sIdle_ToStalk = bUsingHurtNav ? c.sIdle_ToStalk_Hurt : c.sIdle_ToStalk;
	const short sIdle_FromStalk = bUsingHurtNav ? c.sIdle_FromStalk_Hurt : c.sIdle_FromStalk;
	const bool bUsingKnifeDuck = !c.Item_IsWeaponInHand(4, -1) && !c.Item_IsWeaponInHand(5, -1) && !c.Item_IsWeaponInHand(7, -1);
	const short sIdle_Duck = bUsingKnifeDuck ? c.sIdle_KnifeDuck : c.sIdle_PipeDuck;
	short sTargetSequence = sIdle;
	int iStartFrame = 0;
	int iBlendFrames = 30;
	if (c.IsCurSequence(c.sIdle_ToStalk) || c.IsCurSequence(c.sIdle_ToStalk_Hurt) || c.IsCurSequence(c.sIdle_FromStalk) || c.IsCurSequence(c.sIdle_FromStalk_Hurt))
	{
		c.Anim_SetSpeed(1.25f, 0);
		return;
	}
	else if (sIdle_Duck != 0 && c.bBump_AllowNav && c.Nav_DefenseValid() && c.gbCommand_WasOn(6, 20, 0, 2) && c.giCommand_On(10, 0) <= 0 && !c.Hud_IsPlayerInTextMessage() && c.tBlockTappedRecently <= 0 && !c.Swarm_IsAnyAttachmentPointOccupied())
	{
		sTargetSequence = sIdle_Duck;
		iStartFrame = 0;
		iBlendFrames = 10;
	}
	c.Idle_SelectTurnSequence(sTargetSequence);
	c.Idle_SelectIdleSequence(sTargetSequence);
	if (c.IsCurSequence(c.sOmni_Precision))
	{
		sTargetSequence = sIdle_FromStalk;
		iBlendFrames = 20;
	}
	c.Nav_UpdateRotation();
	if (c.bNeedStateEquipTrans)
	{
		c.bNeedStateEquipTrans = false;
		iBlendFrames = 10;
	}
	if (!c.IsCurSequence(sTargetSequence))
		c.Blend(sTargetSequence, iStartFrame, iBlendFrames, false);
	else
		c.tTimeInIdle++;














}


// Walks the AI character towards its destination, at the speed of its urgency, or at rCloseSpeed within 36
// units.
void char_script_BaseCharacter::Idle_UpdateAIInput(TAIBrain& Brain, float rCloseSpeed) // FUNCTION: SHH 0x10ad27d0
{

	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	bool bClose = Brain.Get_DistanceToDest() < 36.0f ? true : false;
	float rSpeed = bClose ? rCloseSpeed : c.UrgencyToMagnitude(Brain.Get_MoveUrgency());
	c.AI_PressMovementWorld(Brain.Get_MovementDir(), rSpeed, 0);
}



// Keeps the stalk animation playing and moves the character with it. Leaves attacks, reactions, blocks,
// knockdowns and other committed sequences alone, except that it stops the movement.
void char_script_BaseCharacter::Stalk_UpdateState() // FUNCTION: SHH 0x10ad2880
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if ((c.IsSqCat(TBitField<96>(_sqcat_grab, _sqcat_grabreact), 0) || c.IsSqCat(_sqcat_groundAttack, -1))
		&& c.IsLayeredSequencePlaying(7, true, -1))
		c.StopLayeredSequence(7, 4);

	const bool bIdleToStalkSeq = c.IsCurSequence(c.sIdle_ToStalk) || c.IsCurSequence(c.sIdle_ToStalk_Hurt);
	const bool bPlayingFromStalk = c.IsCurSequence(c.sIdle_FromStalk) || c.IsCurSequence(c.sIdle_FromStalk_Hurt);
	const bool bInTransition = bIdleToStalkSeq || bPlayingFromStalk;

	if (c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0)
		|| c.IsSqCat(TBitField<96>(_sqcat_knockdown, _sqcat_knockedfacedown), 0)
		|| (!bInTransition && c.IsSqCat(_sqcat_fullycommitted, -1)))
	{
		c.Nav_ClearDecel();
		return;
	}

	short sTargetSequence = c.sOmni_Stalk;
	const bool bHurtState = c.Nav_HurtStateNeeded();
	const short sIdleToStalkSeq = bHurtState ? c.sIdle_ToStalk_Hurt : c.sIdle_ToStalk;
	const short sStalkToIdle = bHurtState ? c.sIdle_FromStalk_Hurt : c.sIdle_FromStalk;
	if (bIdleToStalkSeq)
		sTargetSequence = sIdleToStalkSeq;
	else if (bPlayingFromStalk)
		sTargetSequence = sStalkToIdle;

	if (IStandard->base.pIF->pDynamicParams->inputstream && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		c.Idle_SelectTurnSequence(sTargetSequence);

	int iBlendFrames = 10;
	if (c.bNeedStateEquipTrans)
	{
		c.bNeedStateEquipTrans = false;
		iBlendFrames = 10; // Retail clears the equip flag and keeps the default blend length.
	}

	if (!c.IsCurSequence(sTargetSequence))
		c.Blend(sTargetSequence, 0, iBlendFrames, false);
	c.Nav_UpdateStickControl();
}




// Finds a stalk target if there is none, and drops one that is dead, gone, a swarm, a meat sack, a needler on
// the ceiling, no character, or not what the AI is after. Returns true if the target has changed.
bool char_script_BaseCharacter::Stalk_UpdateAndValidateTarget() // FUNCTION: SHH 0x10ad2bb0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	const bool bIsPlayer = c.bCharacterIsAlex && c.Player_Controlled() && c.GetID() == c.GetPlayerID();
	const int oldStalkTargetID = c.stalkTarget;
	if (c.stalkTarget == 0 && !bIsPlayer)
		c.stalkTarget = c.GetStalkTarget(false);
	if (c.stalkTarget == 0)
		c.stalkTarget = c.GetStalkTarget(bIsPlayer);
	if (c.stalkTarget != 0)
	{
		IObject* pObject = TGO::GetObject(c.stalkTarget, false);
		const bool bIsCharacter = pObject && (pObject->managerFlags & MANAGERFLAG_UNK100);
		const bool bTargIsInvalid = !c.ObjectValid(c.stalkTarget) || c.Self() == c.stalkTarget;
		const bool bTargIsSwarm = c.GetCharacterClass(c.stalkTarget) == 15;
		const bool bTargIsDead = c.Target_Dead(c.stalkTarget) || c.TargetHealth_GetPoints(c.stalkTarget) <= 0.0f;
		const bool bTargIsMeatSack = c.GetCharacterClass(c.stalkTarget) == 22;
		const bool bTargIsNDLOnCeil = c.GetCharacterClass(c.stalkTarget) == 17 && c.Target_IsSqCat(_sqcat_ceiling, -1);
		const int bTargetIsNotAITarget = !(c.Player_Controlled() && c.GetID() == c.GetPlayerID()) && c.AI_GetBrain().Get_TargetObject() != 0 && c.AI_GetBrain().Get_TargetType() == 1 && c.AI_GetBrain().Get_TargetObject() != c.stalkTarget;
		c.stalkTargetIsFar = c.Target_DistanceBeyond(c.Stalk_Distance + c.Stalk_Distance, c.stalkTarget);
		if (bTargetIsNotAITarget || bTargIsInvalid || bTargIsDead || bTargIsSwarm || bTargIsMeatSack || bTargIsNDLOnCeil || !bIsCharacter)
			c.stalkTarget = 0;
	}
	if (c.nav_State == STALKING)
	{
		const bool bAllowMovement = (c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0) || c.bIdleStalkTransition || c.replicatedControls.ctrlSpeed >= c.Default_Stick_Min) && !c.bBlockAttackTranslation;
		c.Anim_Translate(bAllowMovement, false, false);
	}
	return c.stalkTarget != oldStalkTargetID;
















}



// Makes the AI hold the stalk button. Once it is stalking, also moves it left, right, forwards or back as its
// brain asks. Returns true if the character is in the stalk state.
bool char_script_BaseCharacter::Stalk_UpdateAIInput(TAIBrain& Brain) // FUNCTION: SHH 0x10ad2f90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.PressButton(7);
	if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8)
	{
		switch (Brain.Get_StalkMode())
		{
		case 1: c.AI_PressMovementLocal(TVector(-1.0f, 0.0f, 0.0f), 1.0f, false); break;
		case 2: c.AI_PressMovementLocal(TVector(1.0f, 0.0f, 0.0f), 1.0f, false); break;
		case 3: c.AI_PressMovementLocal(TVector(0.0f, 0.0f, 1.0f), 1.0f, false); break;
		case 4: c.AI_PressMovementLocal(TVector(0.0f, 0.0f, -1.0f), 1.0f, false); break;
		}
		return true;
	}
	return false;





}





// Returns true if the character stands in water or blood that is shallow enough to walk in.
bool char_script_BaseCharacter::InShallowLiquid() // FUNCTION: SHH 0x10ad31a0
{

	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.bInWater_WalkBound || c.bInBlood_WalkBound;
}



// Returns the targetable status of a swarm: 0 means that it cannot be a stalk target. -1 if the ID is not a
// swarm.
int char_script_BaseCharacter::GetSwarmCombatStatus(int SwarmID) // FUNCTION: SHH 0x10ad31f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	scripting::TScriptCharacter* pCharacter = GetScriptCharacter(SwarmID);
	if (pCharacter)
	{
		char_script_Swarm* pSwarm = rtti_cast<char_script_Swarm>(pCharacter);
		if (pSwarm)
			return pSwarm->nSwarmTargetableStatus;
		else
			return -1;
	}
	else
		return -1;
}

// Returns true if a character is of a type: 1 Elle or the sheriff, 2 any human, 3 men except the mayor, 4 women
// and the mayor, 5 monsters. An ID of -1 checks this character, and 0 always gives false. For this character
// itself, type 4 misses Judge and Lillian.
bool char_script_BaseCharacter::IsCharacterType(int bCharType, int iTarget) // FUNCTION: SHH 0x10ad3250
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);

	if (iTarget == 0 || bCharType <= 0 || bCharType >= 6)
		return false;

	// Original dead local kept by /Od: iCharID is computed and unused (branches test iTarget directly).
	const int iCharID = (iTarget > 0) ? iTarget : c.GetID();
	bool bCharTypeMatches = false;

	switch (bCharType)
	{
	case 1:
		if (iTarget > 0)
			bCharTypeMatches = (c.GetCharacterClass(iTarget) == CHARCLASS_Elle || c.GetCharacterClass(iTarget) == CHARCLASS_Sheriff);
		else
			bCharTypeMatches = (c.GetCharacterClass(0) == CHARCLASS_Elle || c.GetCharacterClass(0) == CHARCLASS_Sheriff);
		break;

	case 2:
		if (iTarget > 0)
			bCharTypeMatches = (c.GetCharacterClass(iTarget) == CHARCLASS_Alex || c.GetCharacterClass(iTarget) == CHARCLASS_Elle || c.GetCharacterClass(iTarget) == CHARCLASS_Mayor || c.GetCharacterClass(iTarget) == CHARCLASS_Judge || c.GetCharacterClass(iTarget) == CHARCLASS_Lillian || c.GetCharacterClass(iTarget) == CHARCLASS_Sheriff || c.GetCharacterClass(iTarget) == CHARCLASS_Doctor || c.GetCharacterClass(iTarget) == CHARCLASS_Curtis || c.GetCharacterClass(iTarget) == CHARCLASS_Joshua || c.GetCharacterClass(iTarget) == CHARCLASS_Adam || c.GetCharacterClass(iTarget) == CHARCLASS_Order);
		else
			bCharTypeMatches = (c.GetCharacterClass(0) == CHARCLASS_Alex || c.GetCharacterClass(0) == CHARCLASS_Elle || c.GetCharacterClass(0) == CHARCLASS_Mayor || c.GetCharacterClass(0) == CHARCLASS_Judge || c.GetCharacterClass(0) == CHARCLASS_Lillian || c.GetCharacterClass(0) == CHARCLASS_Sheriff || c.GetCharacterClass(0) == CHARCLASS_Doctor || c.GetCharacterClass(0) == CHARCLASS_Curtis || c.GetCharacterClass(0) == CHARCLASS_Joshua || c.GetCharacterClass(0) == CHARCLASS_Adam || c.GetCharacterClass(0) == CHARCLASS_Order);
		break;

	case 3:
		if (iTarget > 0)
			bCharTypeMatches = (c.GetCharacterClass(iTarget) == CHARCLASS_Alex || c.GetCharacterClass(iTarget) == CHARCLASS_Sheriff || c.GetCharacterClass(iTarget) == CHARCLASS_Doctor || c.GetCharacterClass(iTarget) == CHARCLASS_Curtis || c.GetCharacterClass(iTarget) == CHARCLASS_Joshua || c.GetCharacterClass(iTarget) == CHARCLASS_Adam || c.GetCharacterClass(iTarget) == CHARCLASS_Order);
		else
			bCharTypeMatches = (c.GetCharacterClass(0) == CHARCLASS_Alex || c.GetCharacterClass(0) == CHARCLASS_Sheriff || c.GetCharacterClass(0) == CHARCLASS_Doctor || c.GetCharacterClass(0) == CHARCLASS_Curtis || c.GetCharacterClass(0) == CHARCLASS_Joshua || c.GetCharacterClass(0) == CHARCLASS_Adam || c.GetCharacterClass(0) == CHARCLASS_Order);
		break;

	case 4:
		if (iTarget > 0)
			bCharTypeMatches = (c.GetCharacterClass(iTarget) == CHARCLASS_Elle || c.GetCharacterClass(iTarget) == CHARCLASS_Judge || c.GetCharacterClass(iTarget) == CHARCLASS_Lillian || c.GetCharacterClass(iTarget) == CHARCLASS_Mayor);
		else
			// Original copy-paste bug: Judge and Lillian checks pass iTarget instead of 0.
			bCharTypeMatches = (c.GetCharacterClass(0) == CHARCLASS_Elle || c.GetCharacterClass(iTarget) == CHARCLASS_Judge || c.GetCharacterClass(iTarget) == CHARCLASS_Lillian || c.GetCharacterClass(0) == CHARCLASS_Mayor);
		break;

	case 5:
		if (iTarget > 0)
			bCharTypeMatches = !(c.GetCharacterClass(iTarget) == CHARCLASS_Alex || c.GetCharacterClass(iTarget) == CHARCLASS_Elle || c.GetCharacterClass(iTarget) == CHARCLASS_Mayor || c.GetCharacterClass(iTarget) == CHARCLASS_Judge || c.GetCharacterClass(iTarget) == CHARCLASS_Lillian || c.GetCharacterClass(iTarget) == CHARCLASS_Sheriff || c.GetCharacterClass(iTarget) == CHARCLASS_Doctor || c.GetCharacterClass(iTarget) == CHARCLASS_Curtis || c.GetCharacterClass(iTarget) == CHARCLASS_Joshua || c.GetCharacterClass(iTarget) == CHARCLASS_Adam || c.GetCharacterClass(iTarget) == CHARCLASS_Order);
		else
			bCharTypeMatches = !(c.GetCharacterClass(0) == CHARCLASS_Alex || c.GetCharacterClass(0) == CHARCLASS_Elle || c.GetCharacterClass(0) == CHARCLASS_Mayor || c.GetCharacterClass(0) == CHARCLASS_Judge || c.GetCharacterClass(0) == CHARCLASS_Lillian || c.GetCharacterClass(0) == CHARCLASS_Sheriff || c.GetCharacterClass(0) == CHARCLASS_Doctor || c.GetCharacterClass(0) == CHARCLASS_Curtis || c.GetCharacterClass(0) == CHARCLASS_Joshua || c.GetCharacterClass(0) == CHARCLASS_Adam || c.GetCharacterClass(0) == CHARCLASS_Order);
		break;
	}

	return bCharTypeMatches;























































































}



// Gives back a percentage of the maximum health, but not more than what is missing. Returns the hit points
// restored.
float char_script_BaseCharacter::Health_RestorePercent_UpToMax(float rRestorePercent) // FUNCTION: SHH 0x10ad38b0
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	float rMax = c.Health_GetMax();
	float rPoints = c.Health_GetPoints();
	rRestorePercent *= 0.01f;

	float rRestoreAmount = rMax * rRestorePercent;
	if (rPoints + rRestoreAmount > rMax)
		rRestoreAmount = rMax - rPoints;
	c.Health_RestorePoints(rRestoreAmount);
	return rRestoreAmount;


}




// Damages every living character within the radius, this one included. Returns true if there was one.
bool char_script_BaseCharacter::Damage_AreaEffect(float rAmount, float rRadius) // FUNCTION: SHH 0x10ad3950
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	bool bDamagedACharacter = false;
	TArray<scripting::TScriptCharacter*> dCharacters;
	dCharacters.SetAllocLength(100);
	c.List_GetNearCharacters(dCharacters, rRadius);
	for (int i = 0, Count = dCharacters.Length(); i < Count; ++i)
	{
		if (dCharacters[i]->Health_GetPoints() <= 0.0f)
			continue;
		bDamagedACharacter = true;
		dCharacters[i]->Damage(rAmount, 0);
	}
	return bDamagedACharacter;
















}









// Takes the health that is left and plays the death cry. The player gets the death screen after 180 ticks,
// unless iOverrideDeathTicks says otherwise. For all others the AI is switched off, and the body disappears
// after 3600 ticks.
void char_script_BaseCharacter::Death_Enter() // FUNCTION: SHH 0x10ad3a40
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);

	if (c.Health_GetPoints() != 0.0f)
		c.Damage(c.Health_GetPoints(), 0);



	if (c.Player_Controlled())
	{



		int iDeathTicks = 180;
		if (c.iOverrideDeathTicks < 0)
			iDeathTicks = 1;
		else if (c.iOverrideDeathTicks > 0)
			iDeathTicks = c.iOverrideDeathTicks;
		c.Death_Begin(iDeathTicks);
		c.tDeathScreenTimer = iDeathTicks;
		c.iOverrideDeathTicks = 0;
	}
	else
	{
		c.iDeathParticleStage = 0;
		c.tDeathParticleTimer = 0;
		c.Death_Play(3600);
		c.AI_Enable(false);
	}



	if (!c.bDoNotPlayDeathDialog)
		c.PlayDialogLine("DIE", 0, true, false, 0);




}



// Turns collision, hit detection and gravity back on for a character that leaves the death state.
void char_script_BaseCharacter::Death_Exit() // FUNCTION: SHH 0x10ad3b50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.bIsDeathStateAllowed = true;
	c.bDeathCollisionDisabled = false;
	c.Coll_EnableAllDefensive(true);
	c.Phys_RestoreCollisions();
	c.Phys_ScaleMyGravity(1.0f);



}


// Blends to the death animation, unless a sequence has asked to keep its own. A Siam that is killed in a
// grapple starts further into it, at the frame that fits the weapon of its killer.
void char_script_BaseCharacter::Death_SetAnim() // FUNCTION: SHH 0x10ad3ba0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);

	if (!c.bDoNotSetDeathAnimation)
	{
		int nStartFrame = 0;
		int nBlendFrames = 10;

		if (c.AI_GetCharClass() == CHARCLASS_Siam && IsSqCat(_sqcat_grabreact, -1))
		{
			if (c.Item_IsWeaponInHand(2, c.stalkTarget))
				nStartFrame = 245;
			else if (c.Item_IsWeaponInHand(4, c.stalkTarget))
				nStartFrame = 342;
			else
				nStartFrame = 193;
		}

		c.Blend(c.sDeath, nStartFrame, nBlendFrames, false);
	}
}

// Lays the body to rest: it can neither hit nor be hit, and once its animation has stopped on firm ground it no
// longer moves or collides. Stops the animation shortly before its end, unless bPlayOnGroundDeath is set. For
// the player it also counts down to the death screen. Waits while in a grapple.
void char_script_BaseCharacter::Death_UpdateState() // FUNCTION: SHH 0x10ad3c60
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.Grapple_Target() != 0)
		return;
	if (c.Sequence_GetTick(0) < 15)
		c.Anim_SetSpeed(1.0f, 0);
	c.Coll_EnableAllOffensive(false);
	c.Coll_EnableAllDefensive(false);
	if (!c.bDeathCollisionDisabled && c.Anim_GetSpeed(0) == 0.0f && IsSupported())
	{
		c.bDeathCollisionDisabled = true;
		c.Phys_ScaleVeloc(0.0f, 0.0f, 0.0f);
		c.Phys_ScaleMyGravity(0.0f);
		c.CurSequence_SetCategory(_sqcat_suspended, true, -1);
		c.Phys_TurnOffAllCollisions();
	}
	if (!bPlayOnGroundDeath && (float)c.Sequence_GetTick(0) >= (float)c.Sequence_GetLength(0) - 5.0f)
	{
		c.Anim_SetSpeed(0.0f, 0);
	}
	if (c.Player_Controlled())
	{
		c.Phys_SetCharacterCollision(false);
		if (c.tDeathScreenTimer > 0.0f)
			c.tDeathScreenTimer--;
		else if (!c.bTriggeredDeathScreen)
		{
			c.Hud_TriggerDeathScreen();
			c.bTriggeredDeathScreen = true;
			char_script_Alex* pAlex = (char_script_Alex*)c.GetScriptCharacter(c.Get_PlayerID());
			if (pAlex)
				pAlex->SetPlayerDied();
		}
	}





































}



// Puts the character in the death state, with the death animation or in the pose that it has now.
void char_script_BaseCharacter::Death_KillCharacter(bool bPlayDeathAnim) // FUNCTION: SHH 0x10ad3e20
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.bDoNotSetDeathAnimation = !bPlayDeathAnim;
	c.SwitchState(13, bPlayDeathAnim);
}




// Measures how long the character has been under attack without a break. Only reactions to dodge, heavy and
// ground attacks count, and light ones that it blocks. A pause of more than 60 ticks starts the count again.
void char_script_BaseCharacter::UpdateReactionTimer() // FUNCTION: SHH 0x10ad3e60
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (IsSqCat(_sqcat_reaction, -1) && !c.IsSqCat(_sqcat_stunned, -1) && !c.IsSqCat(_sqcat_grabreact, -1)
		&& (Target_IsSqCat(_sqcat_dodgeAttack, -1) || Target_IsSqCat(_sqcat_heavyAttack, -1) || Target_IsSqCat(_sqcat_groundAttack, -1) || (Target_IsSqCat(_sqcat_lightAttack, -1) && IsSqCat(_sqcat_block, -1))))
	{
		c.tReactionBuffer++;
		c.unkC60 = 60;
	}
	else if (c.unkC60.ticks > 0)
	{
		c.tReactionBuffer++;
		c.unkC60--;
	}
	else
	{
		c.tReactionBuffer = 0;
		c.unkC60 = 0;
	}







}


// Returns true if the character has been under attack for at least this many seconds; see
// UpdateReactionTimer().
bool char_script_BaseCharacter::InReactionForAmountOfTime(float rTime) // FUNCTION: SHH 0x10ad3fa0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (tReactionBuffer.time >= rTime)
		return true;
	else
		return false;


}


// Returns how far an AI character pushes its movement stick (0 to 1) for a given urgency.
float char_script_BaseCharacter::UrgencyToMagnitude(EAIMoveUrgency eUrgency) // FUNCTION: SHH 0x10ad3fe0
{
	switch (eUrgency)
	{
	case MOVEURGENCY_Stopped: return 0.0f;
	case MOVEURGENCY_None: return 0.4f;
	case MOVEURGENCY_FastWalk: return 0.7f;
	case MOVEURGENCY_Jog: return 0.85f;
	case MOVEURGENCY_Run: return 1.0f;
	default: return 0.5f;
	}
}





























// Returns true if a stick points to within half the width (in degrees) of the test angle: the movement stick if
// bStick is true, otherwise the camera stick. Does not check whether the stick is pushed at all.
bool char_script_BaseCharacter::Control_DetermineStickInput(bool bStick, float rTestAngle, float rAngleWidth) // FUNCTION: SHH 0x10ad4040
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	ASSERTMSG((MAbs(rTestAngle) <= 180.0f), "Angle should not be greater than 180 or less than -180.");
	ASSERTMSG((rAngleWidth >= 0.0f), "Angle width should be a positive value.");
	const float rAngleAllowance = rAngleWidth * 0.5f;
	const float rLowerAngleBound = rTestAngle - rAngleAllowance;
	const float rUpperAngleBound = rTestAngle + rAngleAllowance;
	float rStickAngle = bStick ? c.replicatedControls.ctrlAngle : c.replicatedControls.ctrlCameraAngle;
	while (rStickAngle > rUpperAngleBound)
		rStickAngle -= 360.0f;
	while (rStickAngle < rLowerAngleBound)
		rStickAngle += 360.0f;
	if (rStickAngle >= rLowerAngleBound && rStickAngle <= rUpperAngleBound)
		return true;
	return false;
}
// Shows or hides the struggle prompt. An ID outside 0 to 3 stands for a random button.
void char_script_BaseCharacter::DisplayButtonPressPrompt(bool bTrigger, int iButtonID) // FUNCTION: SHH 0x10ad4290
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (bTrigger)
	{
		if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		{
			if (iButtonID < 0 || iButtonID > 3) iButtonID = c.giRandom(0, 1);
			if (iButtonID > 1) iButtonID = 0;
			switch (iButtonID) {
			case 0: iButtonPressID = 0x4f; break;
			case 1: iButtonPressID = 0x50; break;
			}
		}
		else
		{
			if (iButtonID < 0 || iButtonID > 3) { iButtonID = c.giRandom(0, 2); if (iButtonID > 0) iButtonID++; }
			switch (iButtonID) {
			case 0: iButtonPressID = 5; break;
			case 2: iButtonPressID = 4; break;
			case 3: iButtonPressID = 6; break;
			default: iButtonPressID = 5; break;
			}
		}
		c.Hud_TriggerStrugglePrompt(iButtonPressID);
	} else { c.Hud_UntriggerStrugglePrompt(); iButtonPressID = -1; }
}
bool char_script_BaseCharacter::IsCharacterHuman(int* pOptionalID) // FUNCTION: SHH 0x10ad43d0
{
	scripting::TScriptCharacter* pCharacter = this;
	if (pOptionalID)

		pCharacter = GetScriptCharacter(*pOptionalID);

	if (pCharacter)
	{
		char_script_Human* pHuman = rtti_cast<char_script_Human>(pCharacter);
		return pHuman != 0;
	}
	return false;
}



// Returns true if this is an Order soldier who was set up with a pipe or holds one now.
bool char_script_BaseCharacter::IsCharacterPipeOrder() // FUNCTION: SHH 0x10ad4420
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.GetCharacterClass(0) != 11)
		return false;

	return c.Order_WeaponIsPipe() || c.Item_IsWeaponInHand(4, -1);
}



// Returns true if this is an Order soldier who was set up with a rifle or holds one now.
bool char_script_BaseCharacter::IsCharacterRifleOrder() // FUNCTION: SHH 0x10ad4480
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.GetCharacterClass(0) != 11)
		return false;

	return c.Order_WeaponIsRifle() || c.Item_IsWeaponInHand(10, -1);
}



// Returns true if this is an Order soldier who was set up without a weapon, even if he holds one now.
bool char_script_BaseCharacter::IsCharacterBareHandsOrder() // FUNCTION: SHH 0x10ad44e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.GetCharacterClass(0) != 11)
		return false;
	return c.Order_WeaponIsNone();



}



// Returns true if this is Curtis with his saw in hand.
bool char_script_BaseCharacter::IsCharacterSawCurtis() // FUNCTION: SHH 0x10ad4510
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.GetCharacterClass(0) == 5 && c.Item_IsWeaponInHand(6, -1))
		return true;
	else
		return false;

}



// Returns true if this is the "SawOrder" variation of the Order soldier. The weapon in his hand is not looked
// at.
bool char_script_BaseCharacter::IsCharacterSawOrder() // FUNCTION: SHH 0x10ad4550
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.GetCharacterClass(0) != 11)
		return false;
	TIDString sVariantName = c.GetCharacterVariationName(-1);

	if (sVariantName != TIDStringLiteral("SawOrder"))
		return false;
	return true;

}


// Returns true if this is the "PistolWheeler" variation of the sheriff, whatever he holds now.
bool char_script_BaseCharacter::IsCharacterPistolWheeler() // FUNCTION: SHH 0x10ad4680
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.GetCharacterClass(0) != 3)
		return false;
	TIDString sVariantName = c.GetCharacterVariationName(-1);

	if (sVariantName != TIDStringLiteral("PistolWheeler"))
		return false;
	return true;

}


// Returns true if this is the "ShotgunWheeler" variation of the sheriff, whatever he holds now.
bool char_script_BaseCharacter::IsCharacterShotgunWheeler() // FUNCTION: SHH 0x10ad47b0
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.GetCharacterClass(0) != 3)
		return false;
	TIDString sVariantName = c.GetCharacterVariationName(-1);

	if (sVariantName != TIDStringLiteral("ShotgunWheeler"))
		return false;
	return true;

}

// Sets off a splash at a bone, or dust for a roll or fall on dry ground. Returns false if there is no effect.
bool char_script_BaseCharacter::GroundEffect(TString boneName, bool bAllowOnDryGround, int actionType) // FUNCTION: SHH 0x10ad48e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);

	TIDString fxID;
	TIDString boneID(boneName);

	if (c.InShallowLiquid())
	{
		switch (actionType)
		{
		case 1: fxID = TIDString("IDS_FX_WATER_WALK_SPLASH"); break;
		case 2: fxID = TIDString("IDS_FX_WATER_RUN_SPLASH"); break;
		case 3: fxID = TIDString("IDS_FX_WATER_ROLL_SPLASH"); c.SoundPlay(c.sfxSplashDodge, 1.0f); break;
		case 4: fxID = TIDString("IDS_FX_WATER_BODY_FALL-LG"); c.SoundPlay(c.sfxSplashDodge, 1.0f); break;
		case 5: fxID = TIDString("IDS_FX_WATER_ROLL_SPLASH02"); c.SoundPlay(c.sfxSplashWeapon, 1.0f); break;
		case 6: fxID = TIDString("IDS_FX_WATER_ROLL_SPLASH02"); c.SoundPlay(c.sfxSplashWeapon, 1.0f); break;
		default: fxID = TIDString("IDS_FX_WATER_ROLL_SPLASH"); break;
		}
	}
	else if (bAllowOnDryGround && actionType >= 3)
	{
		switch (actionType)
		{
		case 3: fxID = TIDString("IDS_FX_DUST_HUMAN_DODGE_ROLL"); break;
		case 4: fxID = TIDString("IDS_FX_DUST_HUMAN_BODY_FALL"); break;
		default: fxID = TIDString("IDS_FX_DUST_HUMAN_DODGE_ROLL"); break;
		}
	}
	else
	{
		return false;
	}

	c.FX_SpawnTransient(c.fxGroundEffect, fxID);
	c.FX_AttachBone(c.fxGroundEffect, boneID, false, 0);
	c.FX_SendEvent(c.fxGroundEffect, PEM_TRIGGER);

	return true;
}

// Returns the name of one of the seven blood decals, picked at random.
const char* char_script_BaseCharacter::RandomBloodDecalStringID() // FUNCTION: SHH 0x10ad4d90 // local name invented: the X360 PDB records no locals
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);

	int iRandom = c.giRandom(0, 6);

	switch (iRandom)
	{
	case 0: return "BloodDecal";
	case 1: return "BloodDecal02";
	case 2: return "BloodDecal03";
	case 3: return "BloodDecal04";
	case 4: return "BloodDecal05";
	case 5: return "BloodDecal06";
	case 6: return "BloodDecal07";
	}
	return "BloodDecal";
	
	
	
	
	
	
	
}


// FUNCTION: SHH 0x10ada550 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_BaseCharacter@@@scripting@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10ada580 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_BaseCharacter@@@scripting@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x10ada600 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_BaseCharacter@@@scripting@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10ada630 ?GetTypeName@?$TScriptStateImpl@Uchar_script_BaseCharacter@@@scripting@@UAEPBDXZ


// Compiler-generated in this object:
// FUNCTION: SHH 0x10ada650 ??_E?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ada690 ??_E?$TScriptStateImpl@Uchar_script_BaseCharacter@@@scripting@@UAEPAXI@Z


