// SHV_AxeHead_SeqGrapple.cpp
#include "SHV_AxeHeadCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
// Grabs the player by the throat: starts his matching sequence and a camera, then goes on to the choke hold.
short sq_idx_AxeHead_Suspend_Grab_GA;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_Grab_GA, char_script_AxeHead, "AxeHead_Suspend_Grab_GA", sq_idx_AxeHead_Suspend_Grab_GA) // FUNCTION: SHH 0x10996c40
SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_Grab_GA) // FUNCTION: SHH 0x10996c90
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_AHD_Choke_Grab";
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_Grab_GA) // FUNCTION: SHH 0x10996cc0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GA, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10996da0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.Target_ForceUpdate(0); c.Grapple_Grab(true, false, false); c.Target_Trans("AxeHead_Suspend_Grab_GR", 0, 0, false, 0, 0.0f, false, 0); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_AHD_Choke_Grab_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x10996dc0





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_Suspend_Loop_GA, 0, 10, false);) // FUNCTION: SHH 0x10996e60

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10996e90
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GA, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10996eb0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_Grab_GA, char_script_AxeHead) // FUNCTION: SHH 0x10996ed0
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_Grab_GA)

// Holds the choked player. His own sequence decides what follows: more than 6 button presses free him, fewer
// lead to the finisher.
short sq_idx_AxeHead_Suspend_Loop_GA;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_Loop_GA, char_script_AxeHead, "AxeHead_Suspend_Loop_GA", sq_idx_AxeHead_Suspend_Loop_GA) // FUNCTION: SHH 0x10996f00
SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_Loop_GA) // FUNCTION: SHH 0x10996f50
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_AHD_Choke_Hold";
	m_speed = 1.25f;
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_Loop_GA) // FUNCTION: SHH 0x10996f90
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GA, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10997050
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.nLastCameraPath = c.AnimCam_PreferLastPath(c.GA_AHD_Choke_Hold_CAM, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x10997070


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x109970e0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GA, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10997100
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_Loop_GA, char_script_AxeHead) // FUNCTION: SHH 0x10997120
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_Loop_GA)


// The player breaks free of the choke hold and kicks the AxeHead, which is wounded and cries out.
short sq_idx_AxeHead_Suspend_Release_GA;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead, "AxeHead_Suspend_Release_GA", sq_idx_AxeHead_Suspend_Release_GA) // FUNCTION: SHH 0x10997150
SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_Release_GA) // FUNCTION: SHH 0x109971a0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_AHD_Choke_Release";
	m_speed = 1.15f;
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_Release_GA) // FUNCTION: SHH 0x109971e0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10997360
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.nLastCameraPath = c.AnimCam_PreferLastPath(c.GA_AHD_Choke_Release_CAM, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x10997380


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x109973f0

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10997410

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead, TFrameRangeCondition condition(0, 47, -1), ) // FUNCTION: SHH 0x10997440
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead, TFrameRangeCondition condition(48, 48, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SuspendReleaseKick"), TIDStringLiteral("bind_rightAxe2")); c.PlayDialogLine("PGH", 0, true, true, 0);) // FUNCTION: SHH 0x10997460

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead, TFrameRangeCondition condition(49, -1, -1), ) // FUNCTION: SHH 0x10997560
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead) // FUNCTION: SHH 0x10997580
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_Release_GA)

// First part of the finisher after a lost choke struggle, in which the AxeHead splits the body of the player.
// The bound around the AxeHead grows meanwhile.
short sq_idx_AxeHead_Suspend_FinisherA_GA;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_FinisherA_GA, char_script_AxeHead, "AxeHead_Suspend_FinisherA_GA", sq_idx_AxeHead_Suspend_FinisherA_GA) // FUNCTION: SHH 0x109975b0
SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_FinisherA_GA) // FUNCTION: SHH 0x10997600
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_AHD_Choke_Finisher";
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_FinisherA_GA) // FUNCTION: SHH 0x10997630
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GA, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109976f0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.nLastCameraPath = c.AnimCam_PreferLastPath(c.GA_AHD_Choke_Finisher_CAM, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, false); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x10997710



	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);
		c.GrowingBound_Enable(false, 0, 0.1f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GA, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109977a0 // FUNCTION: SHH 0x109977e0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_FinisherA_GA, char_script_AxeHead) // FUNCTION: SHH 0x10997800
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_FinisherA_GA)


// Second part of the finisher, while the player lies dead. Ends by returning to the AxeHead's normal states.
short sq_idx_AxeHead_Suspend_FinisherB_GA;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_FinisherB_GA, char_script_AxeHead, "AxeHead_Suspend_FinisherB_GA", sq_idx_AxeHead_Suspend_FinisherB_GA) // FUNCTION: SHH 0x10997830
SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_FinisherB_GA) // FUNCTION: SHH 0x10997880
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_AHD_Choke_DeathIdle";
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_FinisherB_GA) // FUNCTION: SHH 0x109978b0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherB_GA, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10997990
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherB_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.nLastCameraPath = c.AnimCam_PreferLastPath(c.GA_AHD_Choke_Finisher_P2_CAM, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x109979b0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherB_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10997a20

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherB_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10997a40
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherB_GA, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10997a70
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_FinisherB_GA, char_script_AxeHead) // FUNCTION: SHH 0x10997a90
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_FinisherB_GA)
