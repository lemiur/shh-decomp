// SHV_Alex_SeqIMS.cpp
// flags: /D GCORE_IMPORT
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "SHV_AlexCharacter.h"
#include "AutoGenCharSeq.h"
#include "ICameraAnim.h"

// Alex lies strapped to the gurney, in a loop, before the player can struggle. Switches the flashlight off, but
// one that was on comes back on at once, unless the flashlight button is blocked.
short sq_idx_Gurney_Struggle_Pre_Idle;
SCRIPT_SEQUENCE(seq_Gurney_Struggle_Pre_Idle, char_script_Alex, "Gurney_Struggle_Pre_Idle", sq_idx_Gurney_Struggle_Pre_Idle) // FUNCTION: SHH 0x10bc9300

SCRIPT_SEQUENCE_INIT(seq_Gurney_Struggle_Pre_Idle) // FUNCTION: SHH 0x10bc9350
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_gurney_struggle_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Gurney_Struggle_Pre_Idle) // FUNCTION: SHH 0x10bc9390
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Pre_Idle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc9430
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Pre_Idle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Flashlight_Enable(false);) // FUNCTION: SHH 0x10bc9450


	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Pre_Idle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc9470
SCRIPT_SEQUENCE_TICK(seq_Gurney_Struggle_Pre_Idle, char_script_Alex) // FUNCTION: SHH 0x10bc9490

SCRIPT_SEQUENCE_INSTANCE(seq_Gurney_Struggle_Pre_Idle)
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
static bool s_bGurneyEnter = true; static bool s_bGurneyPrompt = true; static bool s_bChairEnter = true; static bool s_bChairPrompt = true;
short sq_idx_Gurney_Struggle_Idle;
SCRIPT_SEQUENCE(seq_Gurney_Struggle_Idle, char_script_Alex, "Gurney_Struggle_Idle", sq_idx_Gurney_Struggle_Idle) // FUNCTION: SHH 0x10bc94c0

// Alex waits strapped to the gurney, in a loop, with the flashlight button blocked. After 11 seconds the first
// time, and at once later, the struggle prompt appears and a press of its button (light attack or left mouse
// button) starts the struggle.
SCRIPT_SEQUENCE_INIT(seq_Gurney_Struggle_Idle) // FUNCTION: SHH 0x10bc9510
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_gurney_struggle_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Gurney_Struggle_Idle) // FUNCTION: SHH 0x10bc9550
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Idle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc9610
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Idle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), if (s_bGurneyEnter) { c.FV.PlayerInputBlocked = true; c.tTimeInIMSTimer = 0; s_bGurneyEnter = false; } if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_IMS_ALX_Gurney_Struggle_Idle); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); c.AnimCam_SetLooping(true); } c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x10bc9630




















	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Idle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), s_bGurneyEnter = true; s_bGurneyPrompt = true; c.bGurneyIdleStartedOnce = true;) // FUNCTION: SHH 0x10bc97f0


	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Idle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc9820
SCRIPT_SEQUENCE_TICK(seq_Gurney_Struggle_Idle, char_script_Alex) // FUNCTION: SHH 0x10bc9840
	c.tTimeInIMSTimer++;
	if (c.bGurneyIdleStartedOnce || c.tTimeInIMSTimer.time > 11.0)
	{
		c.bGurneyIdleStartedOnce = true;
		if (s_bGurneyPrompt)
		{
			c.Hud_TriggerStrugglePrompt((static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) ? 5 : 0x4f);
			s_bGurneyPrompt = false;
		}
		if (c.gbCommand_WasOn((static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) ? 5 : 0x4f, 5, 0, 2))
			c.IMS_SwitchState("Struggle", "attachmentPoint1", false);
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Gurney_Struggle_Idle)

// Alex pulls at the gurney straps. He falls back to the idle if the player does not press the button for 15
// ticks, and breaks free if the clip reaches its end.
short sq_idx_Gurney_Struggle;
SCRIPT_SEQUENCE(seq_Gurney_Struggle, char_script_Alex, "Gurney_Struggle", sq_idx_Gurney_Struggle) // FUNCTION: SHH 0x10bc9980

SCRIPT_SEQUENCE_INIT(seq_Gurney_Struggle) // FUNCTION: SHH 0x10bc99d0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "IMS_ALX_Gurney_Struggle";

SCRIPT_SEQUENCE_EVENTS(seq_Gurney_Struggle) // FUNCTION: SHH 0x10bc9a00
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc9ac0
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_IMS_ALX_Gurney_Struggle); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); c.AnimCam_SetLooping(true); }) // FUNCTION: SHH 0x10bc9ae0









	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Success", "attachmentPoint1", false);) // FUNCTION: SHH 0x10bc9c60


	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc9c90
SCRIPT_SEQUENCE_TICK(seq_Gurney_Struggle, char_script_Alex) // FUNCTION: SHH 0x10bc9cb0
	if (c.Sequence_GetTick(0) > 15 && !c.gbCommand_WasOn((static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) ? 5 : 0x4f, 15, 0, 2))
		c.IMS_SwitchState("Idle", "attachmentPoint1", false);

SCRIPT_SEQUENCE_INSTANCE(seq_Gurney_Struggle)

// Alex breaks free of the gurney, shown by an animated camera. When it is over, the flashlight button works
// again and normal control returns.
short sq_idx_Gurney_Struggle_Success;
SCRIPT_SEQUENCE(seq_Gurney_Struggle_Success, char_script_Alex, "Gurney_Struggle_Success", sq_idx_Gurney_Struggle_Success) // FUNCTION: SHH 0x10bc9d60

SCRIPT_SEQUENCE_INIT(seq_Gurney_Struggle_Success) // FUNCTION: SHH 0x10bc9db0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_gurney_struggle_suc";

SCRIPT_SEQUENCE_EVENTS(seq_Gurney_Struggle_Success) // FUNCTION: SHH 0x10bc9de0
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Success, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc9ec0
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Success, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Hud_UntriggerStrugglePrompt(); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_IMS_ALX_Gurney_Struggle_Success); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); c.AnimCam_SetLooping(true); }) // FUNCTION: SHH 0x10bc9ee0











	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Success, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bca060


	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Success, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.FV.PlayerInputBlocked = false;) // FUNCTION: SHH 0x10bca090
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Success, char_script_Alex, TFrameRangeCondition condition(0, 445, -1), ) // FUNCTION: SHH 0x10bca0b0
SCRIPT_SEQUENCE_TICK(seq_Gurney_Struggle_Success, char_script_Alex) // FUNCTION: SHH 0x10bca0d0

SCRIPT_SEQUENCE_INSTANCE(seq_Gurney_Struggle_Success)







// Alex sits in the torture chair while the Judge drills into his leg, in a loop that costs 0.25 health per
// update. After 4 seconds in total a prompt appears and a press of the button starts the struggle with the
// straps. At 2 health or less Alex dies, and the Judge is dealt deadly damage too.
short sq_idx_IMS_Alex_Chair_Idle_GA;
SCRIPT_SEQUENCE(seq_IMS_Alex_Chair_Idle_GA, char_script_Alex, "IMS_Alex_Chair_Idle_GA", sq_idx_IMS_Alex_Chair_Idle_GA) // FUNCTION: SHH 0x10bca100




SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Chair_Idle_GA) // FUNCTION: SHH 0x10bca150
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_looped);
	m_speed = 1.0f;
	m_animName = "IMS_TortureChairS1_Drill_Alex";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Chair_Idle_GA) // FUNCTION: SHH 0x10bca1b0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bca270
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),
		if (!c.unk16F0) { c.SoundPlay(c.sfxTortureChairDrilling, 1.0f); c.unk16F0 = true; }
		if (s_bChairEnter) { c.FV.PlayerInputBlocked = true; s_bChairEnter = false; }
		c.AnimCam_StandardPlay(c.IMS_TortureChairS1_Drill_Cam, 0.0f, 0.0f, false, ITP_NONE, true);
		c.FX_SpawnTransient(c.fxLegBlood, TIDStringLiteral("IDS_FX_BLOOD_SPRAY06"));
		c.FX_AttachBone(c.fxLegBlood, TIDStringLiteral("bind_leftUpLegroll"), false, 0);
		c.FX_SetOffset(c.fxLegBlood, -2.0f, 4.0f, 2.0f, 0.0f, 0.0f, 0.0f, 1);
		c.FX_SendEvent(c.fxLegBlood, PEM_TRIGGER);
		c.Target_SetTarget(0x293c);
		c.stalkTarget = 0x293c;
		c.Target_Trans("IMS_Alex_Chair_Idle_GR", 0, c.Sequence_GetTick(0), false, c.stalkTarget, 0.0f, false, 0);
		c.Grapple_Grab(false, false, false);) // FUNCTION: SHH 0x10bca290







	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), s_bChairEnter = true; s_bChairPrompt = true;) // FUNCTION: SHH 0x10bca480







	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bca4b0
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Chair_Idle_GA, char_script_Alex) // FUNCTION: SHH 0x10bca4d0
	c.Damage(0.25f, 0);
	c.tTimeInIMSTimer++;
	if (c.Health_GetPoints() <= 2.0f)
	{
		c.FX_SendEvent(c.fxLegBlood, PEM_UNTRIGGER);
		c.Damage_Target(10000.0f, 0, 0x293c);
		c.Health_SetAmount(2.0f);
		c.SoundStop(c.sfxTortureChairDrilling);
		c.IMS_SwitchState("AlexDiesStage1", "attachmentPoint1", false);
		c.Hud_DeactivateHealthBar();
		c.Hud_UntriggerStrugglePrompt();
		c.Phys_TurnOffAllCollisions();
		c.IMS_ClearIMS();
		c.Damage_Kill();
		c.Death_Begin(15);
	}
	else if (c.tTimeInIMSTimer.time > 4.0)
	{
		if (s_bChairPrompt)
		{
			c.Hud_TriggerStrugglePrompt((static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) ? 5 : 0x4f);
			s_bChairPrompt = false;
		}
		if (c.gbCommand_WasOn((static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) ? 5 : 0x4f, 5, 0, 2))
			c.IMS_SwitchState("Struggle", "attachmentPoint1", false);
	}







SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Chair_Idle_GA)

// Alex pulls at the straps of the torture chair. He loses health until tick 220 and dies at 2 or less. Without
// a press for 15 ticks the clip runs backward; from tick 265 success is certain. The end breaks the straps.
short sq_idx_IMS_Alex_Chair_Struggle_Straps_GA;
SCRIPT_SEQUENCE(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, "IMS_Alex_Chair_Struggle_Straps_GA", sq_idx_IMS_Alex_Chair_Struggle_Straps_GA) // FUNCTION: SHH 0x10bca6c0

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Chair_Struggle_Straps_GA) // FUNCTION: SHH 0x10bca710
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "IMS_TortureChairS1_Struggle_Alex";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Chair_Struggle_Straps_GA) // FUNCTION: SHH 0x10bca750
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bca8d0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_TortureChairS1_Struggle_Cam, 0.0f, 0.0f, false, ITP_NONE, true); c.Target_Trans("IMS_Alex_Chair_Struggle_Straps_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x10bca8f0




	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.FX_SendEvent(c.fxLegBlood, PEM_UNTRIGGER);
		c.Hud_UntriggerStrugglePrompt();
		c.Grapple_Release();
		c.Hud_DeactivateHealthBar();
		c.SoundStop(c.sfxTortureChairDrilling);
		c.IMS_SwitchState("AlexBreaksStraps", "attachmentPoint1", false);) // FUNCTION: SHH 0x10bca950
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10bca9c0






	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, TFrameRangeCondition condition(0, 264, -1), ) // FUNCTION: SHH 0x10bca9e0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, TFrameRangeCondition condition(265, 265, 0), c.FX_SendEvent(c.fxLegBlood, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10bcaa00

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, TFrameRangeCondition condition(266, -1, -1), ) // FUNCTION: SHH 0x10bcaa30
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex) // FUNCTION: SHH 0x10bcaa50
	if (c.Anim_GetTick(0) < 220)
		c.Damage(0.05f, 0);
	if (c.Health_GetPoints() <= 2.0f)
	{
		c.FX_SendEvent(c.fxLegBlood, PEM_UNTRIGGER);
		c.Damage_Target(10000.0f, 0, 0x293c);
		c.Health_SetAmount(2.0f);
		c.SoundStop(c.sfxTortureChairDrilling);
		c.IMS_SwitchState("AlexDiesStage1", "attachmentPoint1", false);
		c.Hud_DeactivateHealthBar();
		c.Hud_UntriggerStrugglePrompt();
		c.Phys_TurnOffAllCollisions();
		c.IMS_ClearIMS();
		c.Damage_Kill();
		c.Death_Begin(15);
	}
	if (c.Sequence_GetTick(0) > 15 && !c.gbCommand_WasOn((static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) ? 5 : 0x4f, 15, 0, 2) && c.Anim_GetTick(0) < 265)
	{
		c.Trans(sq_idx_IMS_Alex_Chair_Straps_Reverse_GA, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
		c.IMS_NotifyTrans(sq_idx_IMS_Alex_Chair_Straps_Reverse_GA);
	}









SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Chair_Struggle_Straps_GA)

// The strap struggle played backward at 1.5 times the speed. Alex keeps losing health, and at the start of the
// clip he is back in the chair idle.
short sq_idx_IMS_Alex_Chair_Straps_Reverse_GA;
SCRIPT_SEQUENCE(seq_IMS_Alex_Chair_Straps_Reverse_GA, char_script_Alex, "IMS_Alex_Chair_Straps_Reverse_GA", sq_idx_IMS_Alex_Chair_Straps_Reverse_GA) // FUNCTION: SHH 0x10bcac10

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Chair_Straps_Reverse_GA) // FUNCTION: SHH 0x10bcac60
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "IMS_TortureChairS1_Struggle_Alex";
	m_speed = 1.5f;
SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Chair_Straps_Reverse_GA) // FUNCTION: SHH 0x10bcacb0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Straps_Reverse_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bcad90
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Straps_Reverse_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_TortureChairS1_Struggle_Cam, 0.0f, 0.0f, false, ITP_NONE, true); c.IMS_MeshAnimation("IMS_TortureChairS1_Struggle_Chair", true, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.Target_Trans("IMS_Alex_Chair_Straps_Reverse_GR", 0, c.Sequence_GetTick(0), false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x10bcadb0





	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Straps_Reverse_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Idle", "attachmentPoint1", false);) // FUNCTION: SHH 0x10bcae40


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Straps_Reverse_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10bcae70





	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Straps_Reverse_GA, char_script_Alex, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x10bcae90
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Chair_Straps_Reverse_GA, char_script_Alex) // FUNCTION: SHH 0x10bcaeb0
	c.Damage(0.05f, 0);
	if (c.Health_GetPoints() <= 2.0f)
	{
		c.Damage_Target(10000.0f, 0, 0x293c);
		c.FX_SendEvent(c.fxLegBlood, PEM_UNTRIGGER);
		c.Health_SetAmount(2.0f);
		c.Hud_DeactivateHealthBar();
		c.SoundStop(c.sfxTortureChairDrilling);
		c.IMS_SwitchState("AlexDiesStage1", "attachmentPoint1", false);
		c.Hud_UntriggerStrugglePrompt();
		c.IMS_ClearIMS();
		c.Damage_Kill();
		c.Death_Begin(15);
	}










SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Chair_Straps_Reverse_GA)

// Second stage of the torture chair: the Judge pushes the drill toward Alex. Tapping heavy attack slows the
// clip down, and when it is slow enough Alex pushes back. If it reaches tick 188, Alex dies.
short sq_idx_IMS_Alex_Losing_GA;
SCRIPT_SEQUENCE(seq_IMS_Alex_Losing_GA, char_script_Alex, "IMS_Alex_Losing_GA", sq_idx_IMS_Alex_Losing_GA) // FUNCTION: SHH 0x10bcafa0

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Losing_GA) // FUNCTION: SHH 0x10bcaff0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "IMS_TortureChairS2_Loose_Alex";



SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Losing_GA) // FUNCTION: SHH 0x10bcb030
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bcb110
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),
		if (!c.unk16F1) { c.SoundPlay(c.sfxTortureChairStanding, 1.0f); c.unk16F1 = true; }
		c.iButtonPressCounter = 0;
		c.AnimCam_StandardPlay(c.IMS_TortureChairS2_Loose_Cam, 0.0f, 0.0f, false, ITP_NONE, true);
		c.Grapple_Grab(false, false, false);
		c.Target_Trans("IMS_Alex_Losing_GR", 0, c.Sequence_GetTick(0), false, 0, 0.0f, false, 0);
		c.IMS_MeshAnimation("IMS_TortureChairS2_Loose_Chair", false, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false);
		c.Hud_TriggerStrugglePrompt(4);) // FUNCTION: SHH 0x10bcb130

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerStrugglePrompt(); c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10bcb220





	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // FUNCTION: SHH 0x10bcb250
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bcb270
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Losing_GA, char_script_Alex) // FUNCTION: SHH 0x10bcb290
	if (c.bFirstTimeLosing) { c.Anim_SetSpeed(0.1f, 0); c.bFirstTimeLosing = false; }
	float fAnimSpeed = c.Anim_GetSpeed(0);
	if (c.iForcedPushBack > 0) { c.bFirstTimeWinning = false; fAnimSpeed += 0.5f; c.iForcedPushBack--; }
	else if (!c.gbCommand_WasOn(4, 10, 0, 2)) fAnimSpeed += 0.1f;
	else if (c.gbCommand_WasOn(4, 0, 0, 2)) fAnimSpeed -= 0.15f;
	if (fAnimSpeed < 0.0f) fAnimSpeed = 0.0f;
	if (fAnimSpeed > 1.5f) fAnimSpeed = 1.5f;
	if (fAnimSpeed >= 0.0f) c.Anim_SetSpeed(fAnimSpeed, 0);
	if (c.Anim_GetSpeed(0) <= 0.3f)
	{
		c.iForcedPushBack = 0;
		c.Trans(sq_idx_IMS_Alex_Losing_Reverse_GA, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
		c.IMS_NotifyTrans(sq_idx_IMS_Alex_Losing_Reverse_GA);
	}
	else if (c.Anim_GetTick(0) >= 188)
	{
		c.bDoNotSetDeathAnimation = true;
		c.Hud_UntriggerStrugglePrompt();
		c.SoundStop(c.sfxTortureChairStanding);
		c.IMS_SwitchState("AlexDiesStage2", "attachmentPoint1", false);
		c.IMS_ClearIMS();
		c.Damage_Kill();
		c.Death_Begin(1);
	}








































SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Losing_GA)

// Alex pushes the Judge back: the losing clip runs backward while the player taps heavy attack. If he slows
// down too much he is losing again; reaching the start of the clip puts him in the lead.
short sq_idx_IMS_Alex_Losing_Reverse_GA;
SCRIPT_SEQUENCE(seq_IMS_Alex_Losing_Reverse_GA, char_script_Alex, "IMS_Alex_Losing_Reverse_GA", sq_idx_IMS_Alex_Losing_Reverse_GA) // FUNCTION: SHH 0x10bcb4c0

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Losing_Reverse_GA) // FUNCTION: SHH 0x10bcb510
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "IMS_TortureChairS2_Loose_Alex";
	m_speed = 0.3f;

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Losing_Reverse_GA) // FUNCTION: SHH 0x10bcb560
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_Reverse_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bcb640
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_Reverse_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_TortureChairS2_Loose_Cam, 0.0f, 0.0f, false, ITP_NONE, true); c.Target_Trans("IMS_Alex_Losing_Reverse_GR", 0, c.Sequence_GetTick(0), false, 0, 0.0f, false, 0); c.IMS_MeshAnimation("IMS_TortureChairS2_Loose_Chair", true, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.Hud_TriggerStrugglePrompt(4);) // FUNCTION: SHH 0x10bcb660







	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_Reverse_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10bcb700




	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_Reverse_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // FUNCTION: SHH 0x10bcb720
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_Reverse_GA, char_script_Alex, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x10bcb740
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Losing_Reverse_GA, char_script_Alex) // FUNCTION: SHH 0x10bcb760
	float rSpeed = c.Anim_GetSpeed(0);

	if (!c.gbCommand_WasOn(4, 10, 0, 2))
		rSpeed -= 0.35f;
	else if (c.gbCommand_WasOn(4, 0, 0, 2))
		rSpeed += 0.25f;

	if (rSpeed < 0.0f)
		rSpeed = 0.0f;
	if (rSpeed > 1.5f)
		rSpeed = 1.5f;

	if (rSpeed >= 0.0f)
		c.Anim_SetSpeed(rSpeed, 0);

	if (c.Anim_GetSpeed(0) <= 0.2f)
	{
		c.Trans(sq_idx_IMS_Alex_Losing_GA, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
		c.IMS_NotifyTrans(sq_idx_IMS_Alex_Losing_GA);
	}
	else if (c.Anim_GetTick(0) == 0)
	{
		c.Trans(sq_idx_IMS_Alex_Winning_GA, 0, 0, 0.0f, false);
		c.IMS_NotifyTrans(sq_idx_IMS_Alex_Winning_GA);
	}















SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Losing_Reverse_GA)

// Alex leads while heavy attack is tapped; at tick 100 the Judge dies. The first time this fails at frame 50.
short sq_idx_IMS_Alex_Winning_GA;
SCRIPT_SEQUENCE(seq_IMS_Alex_Winning_GA, char_script_Alex, "IMS_Alex_Winning_GA", sq_idx_IMS_Alex_Winning_GA) // FUNCTION: SHH 0x10bcb8f0

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Winning_GA) // FUNCTION: SHH 0x10bcb940
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "IMS_TortureChairS2_Win_Alex";
	m_speed = 0.3f;

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Winning_GA) // FUNCTION: SHH 0x10bcb990
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bcbbb0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_TortureChairS2_Win_Cam, 0.0f, 0.0f, false, ITP_NONE, true); c.Target_Trans("IMS_Alex_Winning_GR", 0, c.Sequence_GetTick(0), false, 0, 0.0f, false, 0); c.IMS_MeshAnimation("IMS_TortureChairS2_Win_Chair", false, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.Hud_TriggerStrugglePrompt(4);) // FUNCTION: SHH 0x10bcbbd0







	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10bcbc70


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("JudgeDies", "attachmentPoint1", false);) // FUNCTION: SHH 0x10bcbc90


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10bcbcc0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TFrameRangeCondition condition(50, 50, 0), if (c.bFirstTimeWinning) { c.iForcedPushBack = 50; }) // FUNCTION: SHH 0x10bcbce0





	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TFrameRangeCondition condition(51, 99, -1), ) // FUNCTION: SHH 0x10bcbd20
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TFrameRangeCondition condition(100, 100, 0), c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10bcbd40

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TFrameRangeCondition condition(101, -1, -1), ) // FUNCTION: SHH 0x10bcbd60
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Winning_GA, char_script_Alex) // FUNCTION: SHH 0x10bcbd80
	float fAnimSpeed = c.Anim_GetSpeed(0);
	if (c.iForcedPushBack > 0) { fAnimSpeed -= 0.125f; c.iForcedPushBack--; }
	else if (!c.gbCommand_WasOn(4, 10, 0, 2)) fAnimSpeed -= 0.1f;
	else if (c.gbCommand_WasOn(4, 0, 0, 2)) fAnimSpeed += 0.15f;
	if (fAnimSpeed < 0.0f) fAnimSpeed = 0.0f;
	if (fAnimSpeed > 1.5f) fAnimSpeed = 1.5f;
	if (fAnimSpeed >= 0.0f) c.Anim_SetSpeed(fAnimSpeed, 0);
	if (c.Anim_GetSpeed(0) <= 0.2f)
	{
		c.Trans(sq_idx_IMS_Alex_Winning_Reverse_GA, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
		c.IMS_NotifyTrans(sq_idx_IMS_Alex_Winning_Reverse_GA);
	}
	else if (c.Anim_GetTick(0) >= 100)
	{
		c.Hud_UntriggerStrugglePrompt();
		c.SoundStop(c.sfxTortureChairStanding);
		c.IMS_SwitchState("JudgeDies", "attachmentPoint1", false);
		c.FV.PlayerInputBlocked = false;
		c.BlendFromCommittedState(-1, -1);
	}






























SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Winning_GA)

// The Judge pushes back while Alex is in the lead: the winning clip runs backward until Alex is losing again.
// The first time nothing stops it; later, tapping heavy attack slows it and returns the lead to Alex.
short sq_idx_IMS_Alex_Winning_Reverse_GA;
SCRIPT_SEQUENCE(seq_IMS_Alex_Winning_Reverse_GA, char_script_Alex, "IMS_Alex_Winning_Reverse_GA", sq_idx_IMS_Alex_Winning_Reverse_GA) // FUNCTION: SHH 0x10bcbf60

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Winning_Reverse_GA) // FUNCTION: SHH 0x10bcbfb0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "IMS_TortureChairS2_Win_Alex";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Winning_Reverse_GA) // FUNCTION: SHH 0x10bcc000
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_Reverse_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bcc0c0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_Reverse_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_TortureChairS2_Win_Cam, 0.0f, 0.0f, false, ITP_NONE, true); c.Target_Trans("IMS_Alex_Winning_Reverse_GR", 0, c.Sequence_GetTick(0), false, 0, 0.0f, false, 0); c.IMS_MeshAnimation("IMS_TortureChairS2_Win_Chair", true, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.Hud_TriggerStrugglePrompt(4);) // FUNCTION: SHH 0x10bcc0e0






	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_Reverse_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10bcc180


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_Reverse_GA, char_script_Alex, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x10bcc1a0
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Winning_Reverse_GA, char_script_Alex) // FUNCTION: SHH 0x10bcc1c0
	float rSpeed = c.Anim_GetSpeed(0);

	if (c.bFirstTimeWinning)
	{
		c.Anim_SetSpeed(1.5f, 0);
	}
	else
	{
		if (!c.gbCommand_WasOn(4, 10, 0, 2))
			rSpeed += 0.035f;
		else if (c.gbCommand_WasOn(4, 0, 0, 2))
			rSpeed -= 0.25f;

		if (rSpeed < 0.0f)
			rSpeed = 0.0f;
		if (rSpeed > 1.5f)
			rSpeed = 1.5f;

		if (rSpeed >= 0.0f)
			c.Anim_SetSpeed(rSpeed, 0);
	}

	if (c.Anim_GetSpeed(0) <= 0.3f)
	{
		c.iForcedPushBack = 0;
		c.Trans(sq_idx_IMS_Alex_Winning_GA, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
		c.IMS_NotifyTrans(sq_idx_IMS_Alex_Winning_GA);
	}
	else if (c.Anim_GetTick(0) == 0)
	{
		if (c.bFirstTimeWinning)
			c.iForcedPushBack = 10;
		c.Trans(sq_idx_IMS_Alex_Losing_GA, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
		c.IMS_NotifyTrans(sq_idx_IMS_Alex_Losing_GA);
	}

















SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Winning_Reverse_GA)
