// SHV_Alex_SeqGrapple.cpp
#include "SHV_AlexCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "GO.h"
// Knife finisher on a Feral, with a finisher camera. Alex cannot be hurt until it ends.
short sq_idx_Alex_Finisher_Feral_Knife_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Feral_Knife_GA, char_script_Alex, "Alex_Finisher_Feral_Knife_GA", sq_idx_Alex_Finisher_Feral_Knife_GA) // FUNCTION: SHH 0x108e8fe0

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Feral_Knife_GA) // FUNCTION: SHH 0x108e9030
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_ALX_Knife_FRL_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Feral_Knife_GA) // FUNCTION: SHH 0x108e90e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e91c0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Knife_FRL_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108e91e0




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108e9250
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108e9280
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e92b0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Feral_Knife_GA, char_script_Alex) // FUNCTION: SHH 0x108e92d0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Feral_Knife_GA)

// Pipe finisher on a Feral. Alex grabs his target, cannot be hurt meanwhile, and lets go when the clip ends. A
// finisher camera plays if Alex is the player.
short sq_idx_Alex_Finisher_Feral_Pipe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex, "Alex_Finisher_Feral_Pipe_GA", sq_idx_Alex_Finisher_Feral_Pipe_GA) // FUNCTION: SHH 0x108e9300

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Feral_Pipe_GA) // FUNCTION: SHH 0x108e9350
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_ALX_Pipe_FRL_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Feral_Pipe_GA) // FUNCTION: SHH 0x108e9400
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e9580
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Pipe_FRL_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108e95a0




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108e9610
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108e9640
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(0, 154, -1), ) // FUNCTION: SHH 0x108e9670
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(155, 155, 0), ) // FUNCTION: SHH 0x108e9690
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(156, -1, -1), ) // FUNCTION: SHH 0x108e96b0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex) // FUNCTION: SHH 0x108e96d0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Feral_Pipe_GA)

// Finisher on a Feral with the circular saw, from the left side. It is the only Feral finisher here that does
// not start a finisher camera.
short sq_idx_Alex_Finisher_Feral_Saw_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Feral_Saw_GA, char_script_Alex, "Alex_Finisher_Feral_Saw_GA", sq_idx_Alex_Finisher_Feral_Saw_GA) // FUNCTION: SHH 0x108e9700

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Feral_Saw_GA) // FUNCTION: SHH 0x108e9750
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_ALX_Saw_FRL_LSide_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Feral_Saw_GA) // FUNCTION: SHH 0x108e9800
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Saw_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e98e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Saw_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);

		c.Grapple_Grab(true, false, false);) // FUNCTION: SHH 0x108e9900
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Saw_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x108e9950


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Saw_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108e9970
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Saw_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e99a0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Feral_Saw_GA, char_script_Alex) // FUNCTION: SHH 0x108e99c0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Feral_Saw_GA)


// Axe finisher on a Feral: grabs it, shows the kill through a finisher camera and releases it at the end.
short sq_idx_Alex_Finisher_Feral_Axe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Feral_Axe_GA, char_script_Alex, "Alex_Finisher_Feral_Axe_GA", sq_idx_Alex_Finisher_Feral_Axe_GA) // FUNCTION: SHH 0x108e99f0

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Feral_Axe_GA) // FUNCTION: SHH 0x108e9a40
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_ALX_Axe_FRL_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Feral_Axe_GA) // FUNCTION: SHH 0x108e9af0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e9bd0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Axe_FRL_Finisher_Cam, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108e9bf0




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108e9c60
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108e9c90
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e9cc0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Feral_Axe_GA, char_script_Alex) // FUNCTION: SHH 0x108e9ce0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Feral_Axe_GA)

// Pipe finisher on an Axehead. The screen shakes at three impacts, and the last one also throws up dust at
// Alex's left hand.
short sq_idx_Alex_Finisher_Axehead_Pipe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, "Alex_Finisher_Axehead_Pipe_GA", sq_idx_Alex_Finisher_Axehead_Pipe_GA) // FUNCTION: SHH 0x108e9d10

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Axehead_Pipe_GA) // FUNCTION: SHH 0x108e9d60
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_ALX_Pipe_AHD_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Axehead_Pipe_GA) // FUNCTION: SHH 0x108e9e10
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ea0e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Pipe_AHD_Finisher_Cam, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108ea100




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ea170
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108ea1a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(0, 42, -1), ) // FUNCTION: SHH 0x108ea1d0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(43, 43, 0), c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f);) // FUNCTION: SHH 0x108ea1f0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(44, 98, -1), ) // FUNCTION: SHH 0x108ea240
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(99, 99, 0), c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f);) // FUNCTION: SHH 0x108ea260


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(100, 170, -1), ) // FUNCTION: SHH 0x108ea2b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(171, 171, 0), c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f); c.FX_SpawnTransient(c.fxGroundAttackDust, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxGroundAttackDust, TIDStringLiteral("bind_leftHand"), false, 0); c.FX_SendEvent(c.fxGroundAttackDust, PEM_TRIGGER);) // FUNCTION: SHH 0x108ea2d0



	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(172, 250, -1), ) // FUNCTION: SHH 0x108ea3e0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex) // FUNCTION: SHH 0x108ea400

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Axehead_Pipe_GA)



static bool bGrappleGuard = false;
short sq_idx_Alex_Finisher_Axehead_Knife_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex, "Alex_Finisher_Axehead_Knife_GA", sq_idx_Alex_Finisher_Axehead_Knife_GA) // FUNCTION: SHH 0x108ea430
// Knife finisher on an Axehead. At frame 85 the Axehead takes the lead in the grapple, once per run.
SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Axehead_Knife_GA) // FUNCTION: SHH 0x108ea480
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_ALX_Knife_AHD_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Axehead_Knife_GA) // FUNCTION: SHH 0x108ea530
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ea6b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Knife_AHD_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true); bGrappleGuard = false;) // FUNCTION: SHH 0x108ea6d0





	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ea740
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108ea770
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex, TFrameRangeCondition condition(0, 84, -1), ) // FUNCTION: SHH 0x108ea7a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex, TFrameRangeCondition condition(85, 85, 0), if (!bGrappleGuard) { c.Grapple_FlipAttackerAndDefender(); bGrappleGuard = true; }) // FUNCTION: SHH 0x108ea7c0





	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex, TFrameRangeCondition condition(86, -1, -1), ) // FUNCTION: SHH 0x108ea7f0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex) // FUNCTION: SHH 0x108ea810

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Axehead_Knife_GA)

// Axe finisher on an Axehead, with a screen shake at each of two impacts (frames 44 and 197). The animation
// itself moves Alex.
short sq_idx_Alex_Finisher_Axehead_Axe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, "Alex_Finisher_Axehead_Axe_GA", sq_idx_Alex_Finisher_Axehead_Axe_GA) // FUNCTION: SHH 0x108ea840

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Axehead_Axe_GA) // FUNCTION: SHH 0x108ea890
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_ALX_Axe_AHD_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Axehead_Axe_GA) // FUNCTION: SHH 0x108ea940
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108eab60
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Axe_AHD_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108eab80




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108eabf0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108eac20
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TFrameRangeCondition condition(0, 43, -1), ) // FUNCTION: SHH 0x108eac50
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TFrameRangeCondition condition(44, 44, 0), c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f);) // FUNCTION: SHH 0x108eac70


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TFrameRangeCondition condition(45, 196, -1), ) // FUNCTION: SHH 0x108eacc0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TFrameRangeCondition condition(197, 197, 0), c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f);) // FUNCTION: SHH 0x108eace0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TFrameRangeCondition condition(198, -1, -1), ) // FUNCTION: SHH 0x108ead30
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex) // FUNCTION: SHH 0x108ead50
	c.Anim_Translate(true, false, true);
	c.Anim_Translate(true, false, false);

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Axehead_Axe_GA)








// Knife finisher on a Nurse. Unlike the other Nurse finishers it makes a melee impact noise at its start and
// end, which other AI characters can hear. The screen shakes at frames 65 and 104.
short sq_idx_Alex_Finisher_Nurse_Knife_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, "Alex_Finisher_Nurse_Knife_GA", sq_idx_Alex_Finisher_Nurse_Knife_GA) // FUNCTION: SHH 0x108eada0

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Nurse_Knife_GA) // FUNCTION: SHH 0x108eadf0
	m_ScriptBinds.Add(TString("charNurse"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ga_alx_knife_nrs_finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Nurse_Knife_GA) // FUNCTION: SHH 0x108eaea0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108eb0c0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.Cam_alx_knife_nrs_finisher, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108eb0e0





	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108eb170




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108eb1c0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x108eb1f0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TFrameRangeCondition condition(65, 65, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x108eb210

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TFrameRangeCondition condition(66, 103, -1), ) // FUNCTION: SHH 0x108eb260
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TFrameRangeCondition condition(104, 104, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x108eb280

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TFrameRangeCondition condition(105, 190, -1), ) // FUNCTION: SHH 0x108eb2d0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex) // FUNCTION: SHH 0x108eb2f0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Nurse_Knife_GA)


// Pipe finisher on a Nurse: Alex is protected and holds her through two screen-shaking blows, then lets go.
short sq_idx_Alex_Finisher_Nurse_Pipe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, "Alex_Finisher_Nurse_Pipe_GA", sq_idx_Alex_Finisher_Nurse_Pipe_GA) // FUNCTION: SHH 0x108eb320

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Nurse_Pipe_GA) // FUNCTION: SHH 0x108eb370
	m_ScriptBinds.Add(TString("charNurse"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ga_alx_pipe_nrs_finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Nurse_Pipe_GA) // FUNCTION: SHH 0x108eb420
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108eb640
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.Cam_alx_pipe_nrs_finisher, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108eb660




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108eb6d0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108eb700
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x108eb730
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(65, 65, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x108eb750

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(66, 103, -1), ) // FUNCTION: SHH 0x108eb7a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(104, 104, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x108eb7c0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(105, 238, -1), ) // FUNCTION: SHH 0x108eb810
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex) // FUNCTION: SHH 0x108eb830

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Nurse_Pipe_GA)


// Axe finisher on a Nurse, with two screen shakes and its own finisher camera.
short sq_idx_Alex_Finisher_Nurse_Axe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, "Alex_Finisher_Nurse_Axe_GA", sq_idx_Alex_Finisher_Nurse_Axe_GA) // FUNCTION: SHH 0x108eb860

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Nurse_Axe_GA) // FUNCTION: SHH 0x108eb8b0
	m_ScriptBinds.Add(TString("charNurse"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ga_alx_axe_nrs_finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Nurse_Axe_GA) // FUNCTION: SHH 0x108eb960
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ebb80
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.Cam_Axe_NRS_Finisher, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108ebba0




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ebc10
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108ebc40
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x108ebc70
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TFrameRangeCondition condition(65, 65, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x108ebc90

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TFrameRangeCondition condition(66, 103, -1), ) // FUNCTION: SHH 0x108ebce0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TFrameRangeCondition condition(104, 104, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x108ebd00
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TFrameRangeCondition condition(105, -1, -1), ) // FUNCTION: SHH 0x108ebd50
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex) // FUNCTION: SHH 0x108ebd70

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Nurse_Axe_GA)

// Finisher on a Nurse with the circular saw. Its camera takes a second to blend out; the other Nurse finishers
// cut at once.
short sq_idx_Alex_Finisher_Nurse_Saw_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, "Alex_Finisher_Nurse_Saw_GA", sq_idx_Alex_Finisher_Nurse_Saw_GA) // FUNCTION: SHH 0x108ebda0

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Nurse_Saw_GA) // FUNCTION: SHH 0x108ebdf0
	m_ScriptBinds.Add(TString("charNurse"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ga_alx_saw_nrs_finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Nurse_Saw_GA) // FUNCTION: SHH 0x108ebea0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ec0c0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.Cam_alx_saw_nrs_finisher, 0.0f, 1.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108ec0e0




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ec150
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108ec180
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x108ec1b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TFrameRangeCondition condition(65, 65, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x108ec1d0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TFrameRangeCondition condition(66, 103, -1), ) // FUNCTION: SHH 0x108ec220
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TFrameRangeCondition condition(104, 104, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x108ec240
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TFrameRangeCondition condition(105, 238, -1), ) // FUNCTION: SHH 0x108ec290
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex) // FUNCTION: SHH 0x108ec2b0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Nurse_Saw_GA)







// Knife finisher on a Smog. Alex grabs it, cannot be hurt until the end, and returns to normal control after
// letting go.
short sq_idx_Alex_Finisher_Smog_Knife_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Smog_Knife_GA, char_script_Alex, "Alex_Finisher_Smog_Knife_GA", sq_idx_Alex_Finisher_Smog_Knife_GA) // FUNCTION: SHH 0x108ec2e0

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Smog_Knife_GA) // FUNCTION: SHH 0x108ec330
	m_ScriptBinds.Add(TString("charSmog"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Knife_SMG_Finisher";


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Smog_Knife_GA) // FUNCTION: SHH 0x108ec3d0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ec4b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Knife_SMG_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108ec4d0




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ec540
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108ec570
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108ec5a0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Smog_Knife_GA, char_script_Alex) // FUNCTION: SHH 0x108ec5c0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Smog_Knife_GA)


// Pipe finisher on a Smog, shown through its own finisher camera.
short sq_idx_Alex_Finisher_Smog_Pipe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Smog_Pipe_GA, char_script_Alex, "Alex_Finisher_Smog_Pipe_GA", sq_idx_Alex_Finisher_Smog_Pipe_GA) // FUNCTION: SHH 0x108ec5f0

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Smog_Pipe_GA) // FUNCTION: SHH 0x108ec640
	m_ScriptBinds.Add(TString("charSmog"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Pipe_SMG_Finisher";


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Smog_Pipe_GA) // FUNCTION: SHH 0x108ec6e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ec7c0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Pipe_SMG_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108ec7e0




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ec850
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108ec880
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108ec8b0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Smog_Pipe_GA, char_script_Alex) // FUNCTION: SHH 0x108ec8d0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Smog_Pipe_GA)


// Axe finisher on a Smog, shown through its own finisher camera.
short sq_idx_Alex_Finisher_Smog_Axe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Smog_Axe_GA, char_script_Alex, "Alex_Finisher_Smog_Axe_GA", sq_idx_Alex_Finisher_Smog_Axe_GA) // FUNCTION: SHH 0x108ec900

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Smog_Axe_GA) // FUNCTION: SHH 0x108ec950
	m_ScriptBinds.Add(TString("charSmog"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Axe_SMG_Finisher";


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Smog_Axe_GA) // FUNCTION: SHH 0x108ec9f0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ecad0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Axe_SMG_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108ecaf0




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ecb60
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108ecb90
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108ecbc0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Smog_Axe_GA, char_script_Alex) // FUNCTION: SHH 0x108ecbe0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Smog_Axe_GA)


// Heavy axe swing that kills the stunned Sepulcher outright as soon as it starts. It also fires the triggers in
// list 1 of Alex's script events.
short sq_idx_Alex_Sepulcher_Finisher_Attempt;
SCRIPT_SEQUENCE(seq_Alex_Sepulcher_Finisher_Attempt, char_script_Alex, "Alex_Sepulcher_Finisher_Attempt", sq_idx_Alex_Sepulcher_Finisher_Attempt) // FUNCTION: SHH 0x108ecc10

SCRIPT_SEQUENCE_INIT(seq_Alex_Sepulcher_Finisher_Attempt) // FUNCTION: SHH 0x108ecc60
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_Heavy_Swing";


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Sepulcher_Finisher_Attempt) // FUNCTION: SHH 0x108ecd40
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Sepulcher_Finisher_Attempt, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ece00
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Sepulcher_Finisher_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FV.SetGrappleFLTarget(false); c.Sepulcher_Kill(c.stalkTarget); c.SendTriggerEvent(1, false);) // FUNCTION: SHH 0x108ece20




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Sepulcher_Finisher_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108ece70


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Sepulcher_Finisher_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108ecea0
SCRIPT_SEQUENCE_TICK(seq_Alex_Sepulcher_Finisher_Attempt, char_script_Alex) // FUNCTION: SHH 0x108ecec0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Sepulcher_Finisher_Attempt)


// Start of prying open the stunned blood boss: Alex swaps his weapon for the pipe, remembers the old one, and
// grabs the boss. The clip slows down near its end and leads into the struggle.
short sq_idx_Alex_Pipe_BiPry_Into_GA;
SCRIPT_SEQUENCE(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, "Alex_Pipe_BiPry_Into_GA", sq_idx_Alex_Pipe_BiPry_Into_GA) // FUNCTION: SHH 0x108ecef0

SCRIPT_SEQUENCE_INIT(seq_Alex_Pipe_BiPry_Into_GA) // FUNCTION: SHH 0x108ecf40
	m_ScriptBinds.Add(TString("charBloodboss"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Pipe_BB_Pry";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Pipe_BiPry_Into_GA) // FUNCTION: SHH 0x108ecfe0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ed1f0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.StopLayeredSequence(1, 0); c.IV.WeaponToRestore_ID = c.Inventory_GetPickupID(0); c.Inventory_EquipID(c.Weapon_GetID("pipe"), true, 0, false); c.Grapple_Grab(true, false, false); c.Target_Trans("BloodBoss_Pipe_BiPry_Into_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x108ed210








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Pipe_BiPry_Struggle_GA, 0, 10, false);) // FUNCTION: SHH 0x108ed290


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, TFrameRangeCondition condition(0, 109, -1), ) // FUNCTION: SHH 0x108ed2c0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, TFrameRangeCondition condition(110, 110, 0), c.Anim_SetSpeed(0.1f, 0);) // FUNCTION: SHH 0x108ed2e0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, TFrameRangeCondition condition(111, 114, -1), ) // FUNCTION: SHH 0x108ed310
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, TFrameRangeCondition condition(115, 115, 0), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x108ed330

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, TFrameRangeCondition condition(117, 120, -1), ) // FUNCTION: SHH 0x108ed360
SCRIPT_SEQUENCE_TICK(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex) // FUNCTION: SHH 0x108ed380

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Pipe_BiPry_Into_GA)


// Struggle to pry the blood boss open. Until tick 292 the player must press light attack at least 6 times in
// each second; one second with fewer presses leads to the failure. Reaching the end of the clip is the success.
short sq_idx_Alex_Pipe_BiPry_Struggle_GA;
SCRIPT_SEQUENCE(seq_Alex_Pipe_BiPry_Struggle_GA, char_script_Alex, "Alex_Pipe_BiPry_Struggle_GA", sq_idx_Alex_Pipe_BiPry_Struggle_GA) // FUNCTION: SHH 0x108ed3b0

SCRIPT_SEQUENCE_INIT(seq_Alex_Pipe_BiPry_Struggle_GA) // FUNCTION: SHH 0x108ed400
	m_ScriptBinds.Add(TString("charBloodboss"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Pipe_BB_Pry";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Pipe_BiPry_Struggle_GA) // FUNCTION: SHH 0x108ed490
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Struggle_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ed570
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Struggle_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0; c.rScarletPryTime = TGO::GetTotalElapsedGameTime(); c.Target_Trans("BloodBoss_Pipe_BiPry_Struggle_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x108ed590




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Struggle_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x108ed5e0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Struggle_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Pipe_BiPry_Suc_GA, 0, 10, false);) // FUNCTION: SHH 0x108ed600


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Struggle_GA, char_script_Alex, TFrameRangeCondition condition(121, -1, -1), ) // FUNCTION: SHH 0x108ed630
SCRIPT_SEQUENCE_TICK(seq_Alex_Pipe_BiPry_Struggle_GA, char_script_Alex) // FUNCTION: SHH 0x108ed650
	if (c.Anim_GetTick(0) < 292)
	{
		if (c.gbCommand_WasOn(5, 0, 0, 2))
		{
			c.iButtonPressCounter++;
		}
		float rGameTime = TGO::GetTotalElapsedGameTime();
		if (rGameTime > c.rScarletPryTime + 1.0f)
		{
			if (c.iButtonPressCounter < 6)
			{
				c.Blend(sq_idx_Alex_Pipe_BiPry_Fail_GA, 0, 10, false);
			}
			else
			{
				c.rScarletPryTime = rGameTime;
				c.iButtonPressCounter = 0;
			}
		}
	}






SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Pipe_BiPry_Struggle_GA)


// Alex has pried the blood boss open and backs off, letting go at frame 75. It reuses the clip of the failed
// attempt. His previous weapon is not given back here, but when the next cinematic stops.
short sq_idx_Alex_Pipe_BiPry_Suc_GA;
SCRIPT_SEQUENCE(seq_Alex_Pipe_BiPry_Suc_GA, char_script_Alex, "Alex_Pipe_BiPry_Suc_GA", sq_idx_Alex_Pipe_BiPry_Suc_GA) // FUNCTION: SHH 0x108ed720

SCRIPT_SEQUENCE_INIT(seq_Alex_Pipe_BiPry_Suc_GA) // FUNCTION: SHH 0x108ed770
	m_ScriptBinds.Add(TString("charBloodboss"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Pipe_BB_Pry_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Pipe_BiPry_Suc_GA) // FUNCTION: SHH 0x108ed800
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Suc_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ed960
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Suc_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.Target_Trans("BloodBoss_Pipe_BiPry_Suc_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x108ed980
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Suc_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ResetCamera(1.0f);) // FUNCTION: SHH 0x108ed9c0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Suc_GA, char_script_Alex, TFrameRangeCondition condition(0, 74, -1), ) // FUNCTION: SHH 0x108ed9f0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Suc_GA, char_script_Alex, TFrameRangeCondition condition(75, 75, 0), c.Grapple_Release();) // FUNCTION: SHH 0x108eda10

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Suc_GA, char_script_Alex, TFrameRangeCondition condition(76, 100, -1), ) // FUNCTION: SHH 0x108eda30
SCRIPT_SEQUENCE_TICK(seq_Alex_Pipe_BiPry_Suc_GA, char_script_Alex) // FUNCTION: SHH 0x108eda50

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Pipe_BiPry_Suc_GA)


// The attempt to pry the blood boss open has failed, and the boss recovers some health. When the clip ends,
// Alex gets his previous weapon back, the camera resets and normal control returns.
short sq_idx_Alex_Pipe_BiPry_Fail_GA;
SCRIPT_SEQUENCE(seq_Alex_Pipe_BiPry_Fail_GA, char_script_Alex, "Alex_Pipe_BiPry_Fail_GA", sq_idx_Alex_Pipe_BiPry_Fail_GA) // FUNCTION: SHH 0x108eda80

SCRIPT_SEQUENCE_INIT(seq_Alex_Pipe_BiPry_Fail_GA) // FUNCTION: SHH 0x108edad0
	m_ScriptBinds.Add(TString("charBloodboss"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Pipe_BB_Pry_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Pipe_BiPry_Fail_GA) // FUNCTION: SHH 0x108edb60
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Fail_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108edc40
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Fail_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.Target_Trans("BloodBoss_Pipe_BiPry_Fail_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x108edc60
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Fail_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EquipID(c.IV.WeaponToRestore_ID, true, 0, false); c.IV.WeaponToRestore_ID = 0; c.ResetCamera(1.0f);) // FUNCTION: SHH 0x108edca0





	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Fail_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108edcf0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Fail_GA, char_script_Alex, TFrameRangeCondition condition(0, 160, -1), ) // FUNCTION: SHH 0x108edd20
SCRIPT_SEQUENCE_TICK(seq_Alex_Pipe_BiPry_Fail_GA, char_script_Alex) // FUNCTION: SHH 0x108edd40

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Pipe_BiPry_Fail_GA)


// Alex stabs the blood boss with the pipe while it is stunned on all fours. He gets his previous weapon back
// afterwards, unless the boss is dead.
short sq_idx_Alex_Pipe_QuadStunStab_GA;
SCRIPT_SEQUENCE(seq_Alex_Pipe_QuadStunStab_GA, char_script_Alex, "Alex_Pipe_QuadStunStab_GA", sq_idx_Alex_Pipe_QuadStunStab_GA) // FUNCTION: SHH 0x108edd70

SCRIPT_SEQUENCE_INIT(seq_Alex_Pipe_QuadStunStab_GA) // FUNCTION: SHH 0x108eddc0
	m_ScriptBinds.Add(TString("charBloodboss"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Pipe_BB_SemiFin_Att";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Pipe_QuadStunStab_GA) // FUNCTION: SHH 0x108ede60
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_QuadStunStab_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108edf40
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_QuadStunStab_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.StopLayeredSequence(1, 0); c.IV.WeaponToRestore_ID = c.Inventory_GetPickupID(0); c.Inventory_EquipID(c.Weapon_GetID("pipe"), true, 0, false); c.Grapple_Grab(true, false, false); c.Target_Trans("BloodBoss_Pipe_QuadStunStab_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x108edf60








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_QuadStunStab_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.TargetHealth_GetPoints(c.stalkTarget) != 0.0f) { c.Inventory_EquipID(c.IV.WeaponToRestore_ID, true, 0, false); } c.IV.WeaponToRestore_ID = 0; c.ResetCamera(1.0f);) // FUNCTION: SHH 0x108edfe0








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_QuadStunStab_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108ee050


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_QuadStunStab_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108ee080
SCRIPT_SEQUENCE_TICK(seq_Alex_Pipe_QuadStunStab_GA, char_script_Alex) // FUNCTION: SHH 0x108ee0a0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Pipe_QuadStunStab_GA)








// Knife finisher on a Needler. Alex starts the matching reaction on the Needler and lets it go at frame 167,
// before his own clip ends.
short sq_idx_GA_NDL_Knife_Finish;
SCRIPT_SEQUENCE(seq_GA_NDL_Knife_Finish, char_script_Alex, "GA_NDL_Knife_Finish", sq_idx_GA_NDL_Knife_Finish) // FUNCTION: SHH 0x108ee0d0

SCRIPT_SEQUENCE_INIT(seq_GA_NDL_Knife_Finish) // FUNCTION: SHH 0x108ee120
	m_ScriptBinds.Add(TString("charNeedler"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALXNDL_Knife_Finish";

SCRIPT_SEQUENCE_EVENTS(seq_GA_NDL_Knife_Finish) // FUNCTION: SHH 0x108ee1b0
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Knife_Finish, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ee330
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Knife_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.Target_Trans("GR_NDL_Knife_Finish", 0, 0, false, 0, 0.0f, false, 0); c.AnimCam_RandomPlay(c.CAM_GA_NDL_Knife_Finisher, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108ee350





	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Knife_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ee3e0
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Knife_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108ee410


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Knife_Finish, char_script_Alex, TFrameRangeCondition condition(0, 166, -1), ) // FUNCTION: SHH 0x108ee440
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Knife_Finish, char_script_Alex, TFrameRangeCondition condition(167, 167, 0), c.Grapple_Release();) // FUNCTION: SHH 0x108ee460

	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Knife_Finish, char_script_Alex, TFrameRangeCondition condition(168, -1, -1), ) // FUNCTION: SHH 0x108ee480
SCRIPT_SEQUENCE_TICK(seq_GA_NDL_Knife_Finish, char_script_Alex) // FUNCTION: SHH 0x108ee4a0

SCRIPT_SEQUENCE_INSTANCE(seq_GA_NDL_Knife_Finish)


// Pipe finisher on a Needler, which plays its matching reaction and is released at frame 145.
short sq_idx_GA_NDL_Pipe_Finish;
SCRIPT_SEQUENCE(seq_GA_NDL_Pipe_Finish, char_script_Alex, "GA_NDL_Pipe_Finish", sq_idx_GA_NDL_Pipe_Finish) // FUNCTION: SHH 0x108ee4d0

SCRIPT_SEQUENCE_INIT(seq_GA_NDL_Pipe_Finish) // FUNCTION: SHH 0x108ee520
	m_ScriptBinds.Add(TString("charNeedler"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALXNDL_Pipe_Finish";

SCRIPT_SEQUENCE_EVENTS(seq_GA_NDL_Pipe_Finish) // FUNCTION: SHH 0x108ee5b0
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Pipe_Finish, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ee730
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Pipe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.Target_Trans("GR_NDL_Pipe_Finish", 0, 0, false, 0, 0.0f, false, 0); c.AnimCam_RandomPlay(c.CAM_GA_NDL_Pipe_Finisher, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108ee750





	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Pipe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ee7e0
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Pipe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108ee810


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Pipe_Finish, char_script_Alex, TFrameRangeCondition condition(0, 144, -1), ) // FUNCTION: SHH 0x108ee840
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Pipe_Finish, char_script_Alex, TFrameRangeCondition condition(145, 145, 0), c.Grapple_Release();) // FUNCTION: SHH 0x108ee860

	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Pipe_Finish, char_script_Alex, TFrameRangeCondition condition(146, -1, -1), ) // FUNCTION: SHH 0x108ee880
SCRIPT_SEQUENCE_TICK(seq_GA_NDL_Pipe_Finish, char_script_Alex) // FUNCTION: SHH 0x108ee8a0

SCRIPT_SEQUENCE_INSTANCE(seq_GA_NDL_Pipe_Finish)


// Axe finisher on a Needler, which plays its matching reaction and is released at frame 127.
short sq_idx_GA_NDL_Axe_Finish;
SCRIPT_SEQUENCE(seq_GA_NDL_Axe_Finish, char_script_Alex, "GA_NDL_Axe_Finish", sq_idx_GA_NDL_Axe_Finish) // FUNCTION: SHH 0x108ee8d0

SCRIPT_SEQUENCE_INIT(seq_GA_NDL_Axe_Finish) // FUNCTION: SHH 0x108ee920
	m_ScriptBinds.Add(TString("charNeedler"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALXNDL_Axe_Finish";

SCRIPT_SEQUENCE_EVENTS(seq_GA_NDL_Axe_Finish) // FUNCTION: SHH 0x108ee9b0
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Axe_Finish, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108eeb30
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Axe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.Target_Trans("GR_NDL_Axe_Finish", 0, 0, false, 0, 0.0f, false, 0); c.AnimCam_RandomPlay(c.CAM_GA_NDL_Axe_Finisher, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108eeb50





	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Axe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108eebe0
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Axe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108eec10


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Axe_Finish, char_script_Alex, TFrameRangeCondition condition(0, 126, -1), ) // FUNCTION: SHH 0x108eec40
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Axe_Finish, char_script_Alex, TFrameRangeCondition condition(127, 127, 0), c.Grapple_Release();) // FUNCTION: SHH 0x108eec60

	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Axe_Finish, char_script_Alex, TFrameRangeCondition condition(128, -1, -1), ) // FUNCTION: SHH 0x108eec80
SCRIPT_SEQUENCE_TICK(seq_GA_NDL_Axe_Finish, char_script_Alex) // FUNCTION: SHH 0x108eeca0

SCRIPT_SEQUENCE_INSTANCE(seq_GA_NDL_Axe_Finish)









































// Finishers on a Siam with the knife, the pipe and the axe, one per line. Each starts the Siam's matching
// reaction and releases it at a set frame before the clip ends; the finisher camera plays only when Alex is the
// player.
short sq_idx_GA_SAM_Knife_Finish;
SCRIPT_SEQUENCE(seq_GA_SAM_Knife_Finish, char_script_Alex, "GA_SAM_Knife_Finish", sq_idx_GA_SAM_Knife_Finish) SCRIPT_SEQUENCE_INIT(seq_GA_SAM_Knife_Finish) m_ScriptBinds.Add(TString("charSiam")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "GA_ALX_Knife_SAM_Finisher"; SCRIPT_SEQUENCE_EVENTS(seq_GA_SAM_Knife_Finish) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Knife_Finish, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Knife_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.Target_Trans("GR_SAM_Knife_Finish", 0, 0, false, 0, 0.0f, false, 0); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.AnimCam_RandomPlay(c.GA_ALX_Knife_SAM_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true); }) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Knife_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.AnimCam_StopFinisherCam();) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Knife_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Knife_Finish, char_script_Alex, TFrameRangeCondition condition(0, 238, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Knife_Finish, char_script_Alex, TFrameRangeCondition condition(239, 239, 0), c.Grapple_Release();) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Knife_Finish, char_script_Alex, TFrameRangeCondition condition(240, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_SAM_Knife_Finish, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_GA_SAM_Knife_Finish) short sq_idx_GA_SAM_Pipe_Finish; // FUNCTION: SHH 0x108eecd0 // FUNCTION: SHH 0x108eed20 // FUNCTION: SHH 0x108eedb0 // FUNCTION: SHH 0x108eef30 // FUNCTION: SHH 0x108eef50 // FUNCTION: SHH 0x108ef000 // FUNCTION: SHH 0x108ef030 // FUNCTION: SHH 0x108ef060 // FUNCTION: SHH 0x108ef080 // FUNCTION: SHH 0x108ef0a0 // FUNCTION: SHH 0x108ef0c0
SCRIPT_SEQUENCE(seq_GA_SAM_Pipe_Finish, char_script_Alex, "GA_SAM_Pipe_Finish", sq_idx_GA_SAM_Pipe_Finish) SCRIPT_SEQUENCE_INIT(seq_GA_SAM_Pipe_Finish) m_ScriptBinds.Add(TString("charSiam")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "GA_ALX_Pipe_SAM_Finisher"; SCRIPT_SEQUENCE_EVENTS(seq_GA_SAM_Pipe_Finish) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Pipe_Finish, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Pipe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.Target_Trans("GR_SAM_Pipe_Finish", 0, 0, false, 0, 0.0f, false, 0); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.AnimCam_RandomPlay(c.GA_ALX_Pipe_SAM_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true); }) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Pipe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.AnimCam_StopFinisherCam();) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Pipe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Pipe_Finish, char_script_Alex, TFrameRangeCondition condition(0, 265, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Pipe_Finish, char_script_Alex, TFrameRangeCondition condition(266, 266, 0), c.Grapple_Release();) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Pipe_Finish, char_script_Alex, TFrameRangeCondition condition(267, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_SAM_Pipe_Finish, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_GA_SAM_Pipe_Finish) short sq_idx_GA_SAM_Axe_Finish; // FUNCTION: SHH 0x108ef0f0 // FUNCTION: SHH 0x108ef140 // FUNCTION: SHH 0x108ef1d0 // FUNCTION: SHH 0x108ef350 // FUNCTION: SHH 0x108ef370 // FUNCTION: SHH 0x108ef420 // FUNCTION: SHH 0x108ef450 // FUNCTION: SHH 0x108ef480 // FUNCTION: SHH 0x108ef4a0 // FUNCTION: SHH 0x108ef4c0 // FUNCTION: SHH 0x108ef4e0
SCRIPT_SEQUENCE(seq_GA_SAM_Axe_Finish, char_script_Alex, "GA_SAM_Axe_Finish", sq_idx_GA_SAM_Axe_Finish) SCRIPT_SEQUENCE_INIT(seq_GA_SAM_Axe_Finish) m_ScriptBinds.Add(TString("charSiam")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "GA_ALX_Axe_SAM_Finisher"; SCRIPT_SEQUENCE_EVENTS(seq_GA_SAM_Axe_Finish) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Axe_Finish, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Axe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.Target_Trans("GR_SAM_Axe_Finish", 0, 0, false, 0, 0.0f, false, 0); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.AnimCam_RandomPlay(c.GA_ALX_Axe_SAM_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true); }) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Axe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.AnimCam_StopFinisherCam();) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Axe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Axe_Finish, char_script_Alex, TFrameRangeCondition condition(0, 133, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Axe_Finish, char_script_Alex, TFrameRangeCondition condition(134, 134, 0), c.Grapple_Release();) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Axe_Finish, char_script_Alex, TFrameRangeCondition condition(135, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_SAM_Axe_Finish, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_GA_SAM_Axe_Finish) // FUNCTION: SHH 0x108ef510 // FUNCTION: SHH 0x108ef560 // FUNCTION: SHH 0x108ef5f0 // FUNCTION: SHH 0x108ef770 // FUNCTION: SHH 0x108ef790 // FUNCTION: SHH 0x108ef840 // FUNCTION: SHH 0x108ef870 // FUNCTION: SHH 0x108ef8a0 // FUNCTION: SHH 0x108ef8c0 // FUNCTION: SHH 0x108ef8e0 // FUNCTION: SHH 0x108ef900







// Knife finisher on an Order soldier, also loaded for Curtis in level M14. Alex grabs the target, cannot be
// hurt until the end, and lets go when the clip is over.
short sq_idx_Alex_Finisher_Order_Knife_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Order_Knife_GA, char_script_Alex, "Alex_Finisher_Order_Knife_GA", sq_idx_Alex_Finisher_Order_Knife_GA) // FUNCTION: SHH 0x108ef930

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Order_Knife_GA) // FUNCTION: SHH 0x108ef980
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Knife_ODR_Finisher";


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Order_Knife_GA) // FUNCTION: SHH 0x108efa60
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108efb40
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Knife_ORD_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108efb60




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108efbd0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108efc00
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108efc30
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Order_Knife_GA, char_script_Alex) // FUNCTION: SHH 0x108efc50

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Order_Knife_GA)


// Pipe finisher on an Order soldier, or on Curtis in level M14.
short sq_idx_Alex_Finisher_Order_Pipe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Order_Pipe_GA, char_script_Alex, "Alex_Finisher_Order_Pipe_GA", sq_idx_Alex_Finisher_Order_Pipe_GA) // FUNCTION: SHH 0x108efc80

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Order_Pipe_GA) // FUNCTION: SHH 0x108efcd0
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Pipe_ODR_Finisher";


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Order_Pipe_GA) // FUNCTION: SHH 0x108efdb0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108efe90
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Pipe_ORD_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108efeb0




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108eff20
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108eff50
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108eff80
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Order_Pipe_GA, char_script_Alex) // FUNCTION: SHH 0x108effa0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Order_Pipe_GA)


// Axe finisher on an Order soldier, or on Curtis in level M14.
short sq_idx_Alex_Finisher_Order_Axe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Order_Axe_GA, char_script_Alex, "Alex_Finisher_Order_Axe_GA", sq_idx_Alex_Finisher_Order_Axe_GA) // FUNCTION: SHH 0x108effd0

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Order_Axe_GA) // FUNCTION: SHH 0x108f0020
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Axe_ODR_Finisher";


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Order_Axe_GA) // FUNCTION: SHH 0x108f0100
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f01e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Axe_ORD_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108f0200




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108f0270
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108f02a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f02d0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Order_Axe_GA, char_script_Alex) // FUNCTION: SHH 0x108f02f0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Order_Axe_GA)
