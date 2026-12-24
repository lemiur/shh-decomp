// SHV_BloodBoss_SeqGrappleReact.cpp
#include "SHV_BloodBossCharacter.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "GO.h"
#include "ICameraAnim.h"
#include "AutoGenCharSeq.h"

// The player drives the pipe into the stunned two-legged boss. Shows the button-mashing prompt at frame 104.
// The player's own sequence starts the next one.
short sq_idx_BloodBoss_Pipe_BiPry_Into_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss, "BloodBoss_Pipe_BiPry_Into_GR", sq_idx_BloodBoss_Pipe_BiPry_Into_GR) // FUNCTION: SHH 0x1094f380

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Pipe_BiPry_Into_GR) // FUNCTION: SHH 0x1094f3d0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALX_Pipe_BB_Pry";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Pipe_BiPry_Into_GR) // FUNCTION: SHH 0x1094f410
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094f5f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_ALX_Pipe_BiPry_Into_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x1094f610





	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x1094f660
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss, TFrameRangeCondition condition(46, 46, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x800, TIDStringLiteral("FirstBackPipeImpact"), TIDStringLiteral("bind_torsoHeart")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x800, TIDStringLiteral("Bullet"), TIDStringLiteral("bind_torsoHeart"));) // FUNCTION: SHH 0x1094f680


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss, TFrameRangeCondition condition(47, 103, -1), ) // FUNCTION: SHH 0x1094f820
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss, TFrameRangeCondition condition(104, 104, 0), c.Hud_TriggerStrugglePrompt(5);) // FUNCTION: SHH 0x1094f840

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss, TFrameRangeCondition condition(105, 120, -1), ) // FUNCTION: SHH 0x1094f860
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss) // FUNCTION: SHH 0x1094f880

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Pipe_BiPry_Into_GR)
// Second half of the pry clip, while the player mashes the button to lever the pipe. Wounds the heart.
short sq_idx_BloodBoss_Pipe_BiPry_Struggle_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, "BloodBoss_Pipe_BiPry_Struggle_GR", sq_idx_BloodBoss_Pipe_BiPry_Struggle_GR) // FUNCTION: SHH 0x1094f8b0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Pipe_BiPry_Struggle_GR) // FUNCTION: SHH 0x1094f900
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALX_Pipe_BB_Pry";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Pipe_BiPry_Struggle_GR) // FUNCTION: SHH 0x1094f940
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094fb50
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.nLastCameraPath = c.AnimCam_PreferLastPath(c.GA_ALX_Pipe_BiPry_Into_CAM, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1094fb70



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.AnimCam_Stop();

		c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x1094fbc0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, TFrameRangeCondition condition(121, 180, -1), ) // FUNCTION: SHH 0x1094fbf0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, TFrameRangeCondition condition(181, 181, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x800, TIDStringLiteral("BiBackPryHoldBlood"), TIDStringLiteral("bind_torsoHeart"));) // FUNCTION: SHH 0x1094fc10

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, TFrameRangeCondition condition(182, 307, -1), ) // FUNCTION: SHH 0x1094fd00
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, TFrameRangeCondition condition(308, 308, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x800, TIDStringLiteral("BiBackPipeDamage"), TIDStringLiteral("bind_torsoHeart")); c.PlayLayeredSequence(sq_idx_BloodBoss_HeartBeat_Layer, 26, 0, 0, 0, 0.0f, false);) // FUNCTION: SHH 0x1094fd20


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, TFrameRangeCondition condition(309, -1, -1), ) // FUNCTION: SHH 0x1094fe30
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss) // FUNCTION: SHH 0x1094fe50

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Pipe_BiPry_Struggle_GR)
// The pry succeeded: the stun ends, and with bBiStunTwoPast set the boss changes to all fours.
short sq_idx_BloodBoss_Pipe_BiPry_Suc_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Pipe_BiPry_Suc_GR, char_script_BloodBoss, "BloodBoss_Pipe_BiPry_Suc_GR", sq_idx_BloodBoss_Pipe_BiPry_Suc_GR) // FUNCTION: SHH 0x1094fe80

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Pipe_BiPry_Suc_GR) // FUNCTION: SHH 0x1094fed0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALX_Pipe_BB_Pry_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Pipe_BiPry_Suc_GR) // FUNCTION: SHH 0x1094ff10
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Suc_GR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094ffd0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Suc_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bBiStunTwoPast = true; c.iBiStunBackHits = 0; c.bStayStunned = false; c.bBipedCanPry = false; GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("PipeDamage"), TIDStringLiteral("bind_head")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x8000, TIDStringLiteral("PipeDamage"), TIDStringLiteral("bind_hips"));) // FUNCTION: SHH 0x1094fff0









	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Suc_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109501c0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Suc_GR, char_script_BloodBoss, TFrameRangeCondition condition(0, 75, -1), ) // FUNCTION: SHH 0x109501f0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Pipe_BiPry_Suc_GR, char_script_BloodBoss) // FUNCTION: SHH 0x10950210

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Pipe_BiPry_Suc_GR)
// The pry failed: the boss gets 35 health points back, leaves the stun and returns to normal behaviour.
short sq_idx_BloodBoss_Pipe_BiPry_Fail_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Pipe_BiPry_Fail_GR, char_script_BloodBoss, "BloodBoss_Pipe_BiPry_Fail_GR", sq_idx_BloodBoss_Pipe_BiPry_Fail_GR) // FUNCTION: SHH 0x10950240

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Pipe_BiPry_Fail_GR) // FUNCTION: SHH 0x10950290
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALX_Pipe_BB_Pry_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Pipe_BiPry_Fail_GR) // FUNCTION: SHH 0x109502d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Fail_GR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109503b0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Fail_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Health_RestorePoints(35.0f); c.bStayStunned = false; c.bBipedCanPry = false; TAnimatedCameraPotentialPathSet pathSet(c.GA_ALX_Pipe_BiPry_Fail_CAM); c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, 0.0f, 0.0f, false, ITP_LINEAR); c.AnimCam_Play(pathSet);) // FUNCTION: SHH 0x109503d0










	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Fail_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AnimCam_Stop();) // FUNCTION: SHH 0x109504b0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Fail_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109504d0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Fail_GR, char_script_BloodBoss, TFrameRangeCondition condition(0, 160, -1), ) // FUNCTION: SHH 0x10950500
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Pipe_BiPry_Fail_GR, char_script_BloodBoss) // FUNCTION: SHH 0x10950520

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Pipe_BiPry_Fail_GR)
// The player stabs the heart of the stunned four-legged boss. The third stab kills it with a cutscene.
short sq_idx_BloodBoss_Pipe_QuadStunStab_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss, "BloodBoss_Pipe_QuadStunStab_GR", sq_idx_BloodBoss_Pipe_QuadStunStab_GR) // FUNCTION: SHH 0x10950550

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Pipe_QuadStunStab_GR) // FUNCTION: SHH 0x109505a0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALX_Pipe_BB_SemiFin_Att";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Pipe_QuadStunStab_GR) // FUNCTION: SHH 0x109505e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10950760
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bStayStunned = false; if (c.bQuadStunOnePast && c.bQuadStunTwoPast) { c.BloodBoss_TriggerCine(2); c.Death_KillCharacter(false); } else { c.AnimCam_RandomPlay(c.GA_ALX_Pipe_QuadHeartStab_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); } c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10950780

















	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), if (!c.bQuadStunOnePast) { c.bQuadStunOnePast = true; } else { if (!c.bQuadStunTwoPast) { c.bQuadStunTwoPast = true; } } c.AnimCam_Stop();) // FUNCTION: SHH 0x10950800











	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10950850


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10950880
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss, TFrameRangeCondition condition(50, 50, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x800, TIDStringLiteral("QuadHeartStabBlood"), TIDStringLiteral("bind_torsoHeart"));) // FUNCTION: SHH 0x109508a0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10950990
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss) // FUNCTION: SHH 0x109509b0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Pipe_QuadStunStab_GR)
