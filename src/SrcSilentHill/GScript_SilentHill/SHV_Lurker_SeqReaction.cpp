// SHV_Lurker_SeqReaction.cpp
#include "SHV_LurkerCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"

// The Lurker lies on its front after a knockdown or a fake death, for ticks 50 to 100 of the clip only. Then it
// gets up with Lurker_OnFront_Recovery2.
short sq_idx_Lurker_OnFront;
SCRIPT_SEQUENCE(seq_Lurker_OnFront, char_script_Lurker, "Lurker_OnFront", sq_idx_Lurker_OnFront) // FUNCTION: SHH 0x109bb1d0
SCRIPT_SEQUENCE_INIT(seq_Lurker_OnFront) // FUNCTION: SHH 0x109bb220
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "lrk_onfront";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_OnFront) // FUNCTION: SHH 0x109bb250
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bb310
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109bb330
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Lurker_OnFront_Recovery2, 0, 10, false);) // FUNCTION: SHH 0x109bb430
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront, char_script_Lurker, TFrameRangeCondition condition(50, 100, -1), ) // FUNCTION: SHH 0x109bb460
SCRIPT_SEQUENCE_TICK(seq_Lurker_OnFront, char_script_Lurker) // FUNCTION: SHH 0x109bb480
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_OnFront)

// The Lurker gets up from its front. At the end it tries to roar, and right after that asks for the normal
// state.
short sq_idx_Lurker_OnFront_Recovery;
SCRIPT_SEQUENCE(seq_Lurker_OnFront_Recovery, char_script_Lurker, "Lurker_OnFront_Recovery", sq_idx_Lurker_OnFront_Recovery) // FUNCTION: SHH 0x109bb4b0
SCRIPT_SEQUENCE_INIT(seq_Lurker_OnFront_Recovery) // FUNCTION: SHH 0x109bb500
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "lrk_onfront_recovery";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_OnFront_Recovery) // FUNCTION: SHH 0x109bb530
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront_Recovery, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bb5d0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront_Recovery, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.LurkerTauntAttempt();
		c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront_Recovery, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109bb5f0 // FUNCTION: SHH 0x109bb620
SCRIPT_SEQUENCE_TICK(seq_Lurker_OnFront_Recovery, char_script_Lurker) // FUNCTION: SHH 0x109bb640
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_OnFront_Recovery)


// Second way of getting up from the front, used after Lurker_OnFront. Ends like the first one.
short sq_idx_Lurker_OnFront_Recovery2;
SCRIPT_SEQUENCE(seq_Lurker_OnFront_Recovery2, char_script_Lurker, "Lurker_OnFront_Recovery2", sq_idx_Lurker_OnFront_Recovery2) // FUNCTION: SHH 0x109bb670
SCRIPT_SEQUENCE_INIT(seq_Lurker_OnFront_Recovery2) // FUNCTION: SHH 0x109bb6c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "lrk_onfront_recovery_2";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_OnFront_Recovery2) // FUNCTION: SHH 0x109bb6f0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront_Recovery2, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bb7b0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront_Recovery2, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109bb7d0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront_Recovery2, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.LurkerTauntAttempt();
		c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront_Recovery2, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109bb8d0 // FUNCTION: SHH 0x109bb900
SCRIPT_SEQUENCE_TICK(seq_Lurker_OnFront_Recovery2, char_script_Lurker) // FUNCTION: SHH 0x109bb920
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_OnFront_Recovery2)


// The Lurker drops dead from the raised pose, but only pretends. It uses the clip of the real death, and goes
// on to lie on its front, from where it gets up again.
short sq_idx_Lurker_FakeDeath_Raised;
SCRIPT_SEQUENCE(seq_Lurker_FakeDeath_Raised, char_script_Lurker, "Lurker_FakeDeath_Raised", sq_idx_Lurker_FakeDeath_Raised) // FUNCTION: SHH 0x109bb950
SCRIPT_SEQUENCE_INIT(seq_Lurker_FakeDeath_Raised) // FUNCTION: SHH 0x109bb9a0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "lrk_raised_d";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_FakeDeath_Raised) // FUNCTION: SHH 0x109bb9d0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Raised, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bbab0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109bbad0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x109bbbd0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Lurker_OnFront, 0, 10, false);) // FUNCTION: SHH 0x109bbbf0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109bbc20
SCRIPT_SEQUENCE_TICK(seq_Lurker_FakeDeath_Raised, char_script_Lurker) // FUNCTION: SHH 0x109bbc40
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_FakeDeath_Raised)

// The Lurker pretends to die while it is low or already on the ground, then gets up again by way of
// Lurker_OnFront.
short sq_idx_Lurker_FakeDeath_Low;
SCRIPT_SEQUENCE(seq_Lurker_FakeDeath_Low, char_script_Lurker, "Lurker_FakeDeath_Low", sq_idx_Lurker_FakeDeath_Low) // FUNCTION: SHH 0x109bbc70
SCRIPT_SEQUENCE_INIT(seq_Lurker_FakeDeath_Low) // FUNCTION: SHH 0x109bbcc0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "lrk_onfront_d";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_FakeDeath_Low) // FUNCTION: SHH 0x109bbcf0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Low, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bbdb0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Low, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109bbdd0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Low, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Lurker_OnFront, 0, 10, false);) // FUNCTION: SHH 0x109bbed0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Low, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109bbf00
SCRIPT_SEQUENCE_TICK(seq_Lurker_FakeDeath_Low, char_script_Lurker) // FUNCTION: SHH 0x109bbf20
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_FakeDeath_Low)



// The Lurker dies in a low pose or on the ground.
short sq_idx_Lurker_Death_Low;
SCRIPT_SEQUENCE(seq_Lurker_Death_Low, char_script_Lurker, "Lurker_Death_Low", sq_idx_Lurker_Death_Low) // FUNCTION: SHH 0x109bbf50
SCRIPT_SEQUENCE_INIT(seq_Lurker_Death_Low) // FUNCTION: SHH 0x109bbfa0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_onfront_d";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Death_Low) // FUNCTION: SHH 0x109bbfd0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Death_Low, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bc090
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Death_Low, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109bc0b0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Death_Low, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bc1b0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Death_Low, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109bc1e0
SCRIPT_SEQUENCE_TICK(seq_Lurker_Death_Low, char_script_Lurker) // FUNCTION: SHH 0x109bc200
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Death_Low)


// The Lurker drops dead from the raised pose.
short sq_idx_Lurker_Death_Raised;
SCRIPT_SEQUENCE(seq_Lurker_Death_Raised, char_script_Lurker, "Lurker_Death_Raised", sq_idx_Lurker_Death_Raised) // FUNCTION: SHH 0x109bc230
SCRIPT_SEQUENCE_INIT(seq_Lurker_Death_Raised) // FUNCTION: SHH 0x109bc280
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "lrk_raised_d";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Death_Raised) // FUNCTION: SHH 0x109bc2b0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Death_Raised, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bc370
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Death_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109bc390

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Death_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bc490
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Death_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109bc4c0
SCRIPT_SEQUENCE_TICK(seq_Lurker_Death_Raised, char_script_Lurker) // FUNCTION: SHH 0x109bc4e0
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Death_Raised)

// The Lurker's head is shot off. No attack up to power level 99 does damage meanwhile, and the normal death
// clip is held off until tick 20. If the Lurker still has health, the clip's end sets the headless timer to 0,
// which kills it.
short sq_idx_Lurker_Projectile_Decap;
SCRIPT_SEQUENCE(seq_Lurker_Projectile_Decap, char_script_Lurker, "Lurker_Projectile_Decap", sq_idx_Lurker_Projectile_Decap) // FUNCTION: SHH 0x109bc510
SCRIPT_SEQUENCE_INIT(seq_Lurker_Projectile_Decap) // FUNCTION: SHH 0x109bc560
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "lrk_r1_hit_f";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Projectile_Decap) // FUNCTION: SHH 0x109bc590
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Projectile_Decap, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bc710
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Projectile_Decap, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109bc730


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Projectile_Decap, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);
		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109bc860
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Projectile_Decap, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tHeadlessTimer = 0; c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bc890


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Projectile_Decap, char_script_Lurker, TFrameRangeCondition condition(0, 19, -1), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x109bc8d0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Projectile_Decap, char_script_Lurker, TFrameRangeCondition condition(20, 20, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109bc900



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Projectile_Decap, char_script_Lurker, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x109bc950
SCRIPT_SEQUENCE_TICK(seq_Lurker_Projectile_Decap, char_script_Lurker) // FUNCTION: SHH 0x109bc970
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Projectile_Decap)

// The Lurker's throat is cut with the knife; ticks 9 to 19 play in slow motion. At tick 20 it dies, whatever
// health it has left.
short sq_idx_Lurker_Throat_Slice;
SCRIPT_SEQUENCE(seq_Lurker_Throat_Slice, char_script_Lurker, "Lurker_Throat_Slice", sq_idx_Lurker_Throat_Slice) // FUNCTION: SHH 0x109bc9a0
SCRIPT_SEQUENCE_INIT(seq_Lurker_Throat_Slice) // FUNCTION: SHH 0x109bc9f0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_r1_hit_f";
SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Throat_Slice) // FUNCTION: SHH 0x109bca20
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Slice, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bcbf0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Slice, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109bcc10


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Slice, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109bcd30

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Slice, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bcd50

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Slice, char_script_Lurker, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x109bcd80
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Slice, char_script_Lurker, TFrameRangeCondition condition(9, 19, 40), ) // FUNCTION: SHH 0x109bcda0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Slice, char_script_Lurker, TFrameRangeCondition condition(20, 20, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); } else { c.Health_SetAmount(-1.0f); c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109bcdc0








	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Slice, char_script_Lurker, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x109bce40
SCRIPT_SEQUENCE_TICK(seq_Lurker_Throat_Slice, char_script_Lurker) // FUNCTION: SHH 0x109bce60
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Throat_Slice)

// The Lurker stands with its throat cut, in the raised idle clip at half speed. At tick 15 it dies, whatever
// health it has left.
short sq_idx_Lurker_Throat_Sliced_Standing;
SCRIPT_SEQUENCE(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker, "Lurker_Throat_Sliced_Standing", sq_idx_Lurker_Throat_Sliced_Standing) // FUNCTION: SHH 0x109bce90
SCRIPT_SEQUENCE_INIT(seq_Lurker_Throat_Sliced_Standing) // FUNCTION: SHH 0x109bcee0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "LRK_Idle_Raised";
SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Throat_Sliced_Standing) // FUNCTION: SHH 0x109bcf10
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bd090
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109bd0b0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109bd1b0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bd1d0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker, TFrameRangeCondition condition(0, 14, -1), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x109bd200

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker, TFrameRangeCondition condition(15, 15, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); } else { c.Health_SetAmount(-1.0f); c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109bd230







	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker, TFrameRangeCondition condition(16, -1, -1), ) // FUNCTION: SHH 0x109bd2b0
SCRIPT_SEQUENCE_TICK(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker) // FUNCTION: SHH 0x109bd2d0
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Throat_Sliced_Standing)


























































// Level 3 hit from behind, with a short push. At the end the Lurker may fake its death. The hits from the left
// and right below work the same way, with a splash at ticks 3 and 48 if it is in water or blood; after the one
// from the front it has to get up from the ground.
short sq_idx_Lurker_R3_Back;
SCRIPT_SEQUENCE(seq_Lurker_R3_Back, char_script_Lurker, "Lurker_R3_Back", sq_idx_Lurker_R3_Back) SCRIPT_SEQUENCE_INIT(seq_Lurker_R3_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "lrk_r1_hit_b"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R3_Back) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Back, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!c.LurkerFakeDeath()) c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Back, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_R3_Back, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R3_Back) short sq_idx_Lurker_R3_Front; // FUNCTION: SHH 0x109bd300 // FUNCTION: SHH 0x109bd350 // FUNCTION: SHH 0x109bd390 // FUNCTION: SHH 0x109bd470 // FUNCTION: SHH 0x109bd490 // FUNCTION: SHH 0x109bd5b0 // FUNCTION: SHH 0x109bd5d0 // FUNCTION: SHH 0x109bd610 // FUNCTION: SHH 0x109bd630
SCRIPT_SEQUENCE(seq_Lurker_R3_Front, char_script_Lurker, "Lurker_R3_Front", sq_idx_Lurker_R3_Front) SCRIPT_SEQUENCE_INIT(seq_Lurker_R3_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_knockedfacedown); m_animName = "lrk_r3_hit_f_v2"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R3_Front) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Front, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!c.LurkerFakeDeath()) c.Blend(sq_idx_Lurker_OnFront_Recovery, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Front, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_R3_Front, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R3_Front) short sq_idx_Lurker_R3_Left; // FUNCTION: SHH 0x109bd660 // FUNCTION: SHH 0x109bd6b0 // FUNCTION: SHH 0x109bd700 // FUNCTION: SHH 0x109bd7e0 // FUNCTION: SHH 0x109bd800 // FUNCTION: SHH 0x109bd920 // FUNCTION: SHH 0x109bd940 // FUNCTION: SHH 0x109bd980 // FUNCTION: SHH 0x109bd9a0
SCRIPT_SEQUENCE(seq_Lurker_R3_Left, char_script_Lurker, "Lurker_R3_Left", sq_idx_Lurker_R3_Left) SCRIPT_SEQUENCE_INIT(seq_Lurker_R3_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "lrk_r3_hit_l"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R3_Left) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!c.LurkerFakeDeath()) c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TFrameRangeCondition condition(3, 3, 0), c.LurkerSplashEffect(TString("bind_neck2"), TString("IDS_FX_LURKERSCRATCHLEFT"), false);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TFrameRangeCondition condition(4, 47, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TFrameRangeCondition condition(48, 48, 0), c.LurkerSplashEffect(TString("bind_neck2"), TString("IDS_FX_LURKERSCRATCHLEFT"), false);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TFrameRangeCondition condition(49, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_R3_Left, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R3_Left) short sq_idx_Lurker_R3_Right; // FUNCTION: SHH 0x109bd9d0 // FUNCTION: SHH 0x109bda20 // FUNCTION: SHH 0x109bda60 // FUNCTION: SHH 0x109bdc80 // FUNCTION: SHH 0x109bdca0 // FUNCTION: SHH 0x109bddc0 // FUNCTION: SHH 0x109bdde0 // FUNCTION: SHH 0x109bde20 // FUNCTION: SHH 0x109bde40 // FUNCTION: SHH 0x109bdec0 // FUNCTION: SHH 0x109bdee0 // FUNCTION: SHH 0x109bdf60 // FUNCTION: SHH 0x109bdf80
SCRIPT_SEQUENCE(seq_Lurker_R3_Right, char_script_Lurker, "Lurker_R3_Right", sq_idx_Lurker_R3_Right) SCRIPT_SEQUENCE_INIT(seq_Lurker_R3_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "lrk_r3_hit_r"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R3_Right) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!c.LurkerFakeDeath()) c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TFrameRangeCondition condition(3, 3, 0), c.LurkerSplashEffect(TString("bind_neck2"), TString("IDS_FX_LURKERSCRATCHLEFT"), false);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TFrameRangeCondition condition(4, 47, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TFrameRangeCondition condition(48, 48, 0), c.LurkerSplashEffect(TString("bind_neck2"), TString("IDS_FX_LURKERSCRATCHLEFT"), false);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TFrameRangeCondition condition(49, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_R3_Right, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R3_Right) // FUNCTION: SHH 0x109bdfb0 // FUNCTION: SHH 0x109be000 // FUNCTION: SHH 0x109be040 // FUNCTION: SHH 0x109be260 // FUNCTION: SHH 0x109be280 // FUNCTION: SHH 0x109be3a0 // FUNCTION: SHH 0x109be3c0 // FUNCTION: SHH 0x109be400 // FUNCTION: SHH 0x109be420 // FUNCTION: SHH 0x109be4a0 // FUNCTION: SHH 0x109be4c0 // FUNCTION: SHH 0x109be540 // FUNCTION: SHH 0x109be560
// Level 4 hit from behind. Plays the same clip as the lighter hits from there, without a knockdown.
short sq_idx_Lurker_R4_Back;
SCRIPT_SEQUENCE(seq_Lurker_R4_Back, char_script_Lurker, "Lurker_R4_Back", sq_idx_Lurker_R4_Back) SCRIPT_SEQUENCE_INIT(seq_Lurker_R4_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "lrk_r1_hit_b"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R4_Back) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Back, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!c.LurkerFakeDeath()) c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Back, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_R4_Back, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R4_Back) // FUNCTION: SHH 0x109be590 // FUNCTION: SHH 0x109be5e0 // FUNCTION: SHH 0x109be620 // FUNCTION: SHH 0x109be700 // FUNCTION: SHH 0x109be720 // FUNCTION: SHH 0x109be840 // FUNCTION: SHH 0x109be860 // FUNCTION: SHH 0x109be8a0 // FUNCTION: SHH 0x109be8c0

// Light hit from behind, with a short push. At tick 17 the Lurker goes on to its death if it has no health
// left; otherwise it may fake its death at the end or returns to the normal state.
short sq_idx_Lurker_R1_Back;
SCRIPT_SEQUENCE(seq_Lurker_R1_Back, char_script_Lurker, "Lurker_R1_Back", sq_idx_Lurker_R1_Back) // FUNCTION: SHH 0x109be8f0
SCRIPT_SEQUENCE_INIT(seq_Lurker_R1_Back) // FUNCTION: SHH 0x109be940
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_r1_hit_b";
SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R1_Back) // FUNCTION: SHH 0x109be970
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109beb90
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109bebb0


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109becd0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bed00

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TFrameRangeCondition condition(0, 11, -1), ) // FUNCTION: SHH 0x109bed40
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TFrameRangeCondition condition(12, 12, 0), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x109bed60

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TFrameRangeCondition condition(13, 16, -1), ) // FUNCTION: SHH 0x109bed90
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TFrameRangeCondition condition(17, 17, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109bedb0


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TFrameRangeCondition condition(18, -1, -1), ) // FUNCTION: SHH 0x109bee00
SCRIPT_SEQUENCE_TICK(seq_Lurker_R1_Back, char_script_Lurker) // FUNCTION: SHH 0x109bee20
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R1_Back)


// Light hit from the front. Works like the one from behind, but if the Lurker survives, the rest of the clip
// runs at 40 percent speed from tick 17 on.
short sq_idx_Lurker_R1_Front;
SCRIPT_SEQUENCE(seq_Lurker_R1_Front, char_script_Lurker, "Lurker_R1_Front", sq_idx_Lurker_R1_Front) // FUNCTION: SHH 0x109bee50
SCRIPT_SEQUENCE_INIT(seq_Lurker_R1_Front) // FUNCTION: SHH 0x109beea0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_r1_hit_f";
SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R1_Front) // FUNCTION: SHH 0x109beed0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Front, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bf050
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109bf070


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109bf190

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bf1c0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Front, char_script_Lurker, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x109bf200
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Front, char_script_Lurker, TFrameRangeCondition condition(17, 17, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); } else { c.Anim_SetSpeed(0.4f, 0); }) // FUNCTION: SHH 0x109bf220




	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Front, char_script_Lurker, TFrameRangeCondition condition(18, -1, -1), ) // FUNCTION: SHH 0x109bf290
SCRIPT_SEQUENCE_TICK(seq_Lurker_R1_Front, char_script_Lurker) // FUNCTION: SHH 0x109bf2b0
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R1_Front)



// Light hit from the right, with a check for death at tick 17 and a possible fake death at the end.
short sq_idx_Lurker_R1_Right;
SCRIPT_SEQUENCE(seq_Lurker_R1_Right, char_script_Lurker, "Lurker_R1_Right", sq_idx_Lurker_R1_Right) // FUNCTION: SHH 0x109bf2e0
SCRIPT_SEQUENCE_INIT(seq_Lurker_R1_Right) // FUNCTION: SHH 0x109bf330
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_r1_hit_r";
SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R1_Right) // FUNCTION: SHH 0x109bf360
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Right, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bf4e0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109bf500


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109bf620

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bf650

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Right, char_script_Lurker, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x109bf690
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Right, char_script_Lurker, TFrameRangeCondition condition(17, 17, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109bf6b0


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Right, char_script_Lurker, TFrameRangeCondition condition(18, -1, -1), ) // FUNCTION: SHH 0x109bf700
SCRIPT_SEQUENCE_TICK(seq_Lurker_R1_Right, char_script_Lurker) // FUNCTION: SHH 0x109bf720
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R1_Right)


// Light hit from the left, with a check for death at tick 17 and a possible fake death at the end.
short sq_idx_Lurker_R1_Left;
SCRIPT_SEQUENCE(seq_Lurker_R1_Left, char_script_Lurker, "Lurker_R1_Left", sq_idx_Lurker_R1_Left) // FUNCTION: SHH 0x109bf750
SCRIPT_SEQUENCE_INIT(seq_Lurker_R1_Left) // FUNCTION: SHH 0x109bf7a0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_r1_hit_l";
SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R1_Left) // FUNCTION: SHH 0x109bf7d0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Left, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bf950
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109bf970


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109bfa90

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bfac0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Left, char_script_Lurker, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x109bfb00
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Left, char_script_Lurker, TFrameRangeCondition condition(17, 17, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109bfb20


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Left, char_script_Lurker, TFrameRangeCondition condition(18, -1, -1), ) // FUNCTION: SHH 0x109bfb70
SCRIPT_SEQUENCE_TICK(seq_Lurker_R1_Left, char_script_Lurker) // FUNCTION: SHH 0x109bfb90
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R1_Left)

// A level 3 hit flattens the Lurker on the ground. From tick 53 on it dies if it has no health left; otherwise
// it lies on its front for a while.
short sq_idx_Lurker_R3_Splat;
SCRIPT_SEQUENCE(seq_Lurker_R3_Splat, char_script_Lurker, "Lurker_R3_Splat", sq_idx_Lurker_R3_Splat) // FUNCTION: SHH 0x109bfbc0
SCRIPT_SEQUENCE_INIT(seq_Lurker_R3_Splat) // FUNCTION: SHH 0x109bfc10
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "lrk_r3_splat";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R3_Splat) // FUNCTION: SHH 0x109bfc50
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Splat, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bfdd0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Splat, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109bfdf0


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Splat, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109bff10

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Splat, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.Blend(sq_idx_Lurker_OnFront, 0, 10, false);) // FUNCTION: SHH 0x109bff40

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Splat, char_script_Lurker, TFrameRangeCondition condition(0, 52, -1), ) // FUNCTION: SHH 0x109bff80
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Splat, char_script_Lurker, TFrameRangeCondition condition(53, 53, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109bffa0



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Splat, char_script_Lurker, TFrameRangeCondition condition(55, -1, -1), ) // FUNCTION: SHH 0x109bfff0
SCRIPT_SEQUENCE_TICK(seq_Lurker_R3_Splat, char_script_Lurker) // FUNCTION: SHH 0x109c0010
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R3_Splat)



// The Lurker dies from a level 3 hit from the left. The normal death clip is held off while this one plays.
short sq_idx_Lurker_R3_Death_Left;
SCRIPT_SEQUENCE(seq_Lurker_R3_Death_Left, char_script_Lurker, "Lurker_R3_Death_Left", sq_idx_Lurker_R3_Death_Left) // FUNCTION: SHH 0x109c0040
SCRIPT_SEQUENCE_INIT(seq_Lurker_R3_Death_Left) // FUNCTION: SHH 0x109c0090
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "lrk_r3_hit_l_d";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R3_Death_Left) // FUNCTION: SHH 0x109c00c0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Left, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109c01a0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109c01c0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109c02d0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109c02f0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Left, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109c0320
SCRIPT_SEQUENCE_TICK(seq_Lurker_R3_Death_Left, char_script_Lurker) // FUNCTION: SHH 0x109c0340
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R3_Death_Left)


// The Lurker dies from a level 3 hit from the right. The normal death clip is held off while this one plays.
short sq_idx_Lurker_R3_Death_Right;
SCRIPT_SEQUENCE(seq_Lurker_R3_Death_Right, char_script_Lurker, "Lurker_R3_Death_Right", sq_idx_Lurker_R3_Death_Right) // FUNCTION: SHH 0x109c0370
SCRIPT_SEQUENCE_INIT(seq_Lurker_R3_Death_Right) // FUNCTION: SHH 0x109c03c0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "lrk_r3_hit_r_d";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R3_Death_Right) // FUNCTION: SHH 0x109c03f0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Right, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109c04d0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109c04f0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109c0600
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109c0620

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Right, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109c0650
SCRIPT_SEQUENCE_TICK(seq_Lurker_R3_Death_Right, char_script_Lurker) // FUNCTION: SHH 0x109c0670
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R3_Death_Right)


// A level 4 hit from the left knocks the Lurker down, in water or blood with splashes at ticks 4 and 23. No
// attack up to power level 99 does damage until the clip ends. At tick 70 it dies if it has no health left;
// otherwise it lies on its front or fakes its death.
short sq_idx_Lurker_R4_Left;
SCRIPT_SEQUENCE(seq_Lurker_R4_Left, char_script_Lurker, "Lurker_R4_Left", sq_idx_Lurker_R4_Left) // FUNCTION: SHH 0x109c06a0
SCRIPT_SEQUENCE_INIT(seq_Lurker_R4_Left) // FUNCTION: SHH 0x109c06f0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "lrk_r4_hit_l";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R4_Left) // FUNCTION: SHH 0x109c0730
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109c0a00
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109c0a20



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);
		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109c0b60
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.Blend(sq_idx_Lurker_OnFront, 0, 10, false);) // FUNCTION: SHH 0x109c0ba0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TFrameRangeCondition condition(0, 3, -1), ) // FUNCTION: SHH 0x109c0be0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TFrameRangeCondition condition(4, 4, 0), c.LurkerSplashEffect(TString("bind_head"), TString("IDS_FX_LURKERLEAP"), false);) // FUNCTION: SHH 0x109c0c00

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TFrameRangeCondition condition(5, 22, -1), ) // FUNCTION: SHH 0x109c0c80
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TFrameRangeCondition condition(23, 23, 0), c.LurkerSplashEffect(TString("centerFoot"), TString("IDS_FX_LURKERLEAP"), false);) // FUNCTION: SHH 0x109c0ca0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TFrameRangeCondition condition(24, 69, -1), ) // FUNCTION: SHH 0x109c0d20
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TFrameRangeCondition condition(70, 70, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109c0d40



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TFrameRangeCondition condition(71, -1, -1), ) // FUNCTION: SHH 0x109c0d90
SCRIPT_SEQUENCE_TICK(seq_Lurker_R4_Left, char_script_Lurker) // FUNCTION: SHH 0x109c0db0
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R4_Left)


// A level 4 hit from the right knocks the Lurker down. Works like the one from the left.
short sq_idx_Lurker_R4_Right;
SCRIPT_SEQUENCE(seq_Lurker_R4_Right, char_script_Lurker, "Lurker_R4_Right", sq_idx_Lurker_R4_Right) // FUNCTION: SHH 0x109c0de0
SCRIPT_SEQUENCE_INIT(seq_Lurker_R4_Right) // FUNCTION: SHH 0x109c0e30
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "lrk_r4_hit_r";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R4_Right) // FUNCTION: SHH 0x109c0e70
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109c1140
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109c1160



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);
		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109c12a0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.Blend(sq_idx_Lurker_OnFront, 0, 10, false);) // FUNCTION: SHH 0x109c12e0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TFrameRangeCondition condition(0, 3, -1), ) // FUNCTION: SHH 0x109c1320
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TFrameRangeCondition condition(4, 4, 0), c.LurkerSplashEffect(TString("bind_head"), TString("IDS_FX_LURKERLEAP"), false);) // FUNCTION: SHH 0x109c1340

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TFrameRangeCondition condition(5, 22, -1), ) // FUNCTION: SHH 0x109c13c0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TFrameRangeCondition condition(23, 23, 0), c.LurkerSplashEffect(TString("centerFoot"), TString("IDS_FX_LURKERLEAP"), false);) // FUNCTION: SHH 0x109c13e0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TFrameRangeCondition condition(24, 69, -1), ) // FUNCTION: SHH 0x109c1460
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TFrameRangeCondition condition(70, 70, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109c1480



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TFrameRangeCondition condition(71, -1, -1), ) // FUNCTION: SHH 0x109c14d0
SCRIPT_SEQUENCE_TICK(seq_Lurker_R4_Right, char_script_Lurker) // FUNCTION: SHH 0x109c14f0
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R4_Right)

// Light hit while the Lurker is down. Attacks do no damage until the clip ends; at tick 43 it dies if it has no
// health left, otherwise it gets up at the end or fakes its death.
short sq_idx_Lurker_R1_FaceDown;
SCRIPT_SEQUENCE(seq_Lurker_R1_FaceDown, char_script_Lurker, "Lurker_R1_FaceDown", sq_idx_Lurker_R1_FaceDown) // FUNCTION: SHH 0x109c1520
SCRIPT_SEQUENCE_INIT(seq_Lurker_R1_FaceDown) // FUNCTION: SHH 0x109c1570
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "lrk_r1_idled";


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R1_FaceDown) // FUNCTION: SHH 0x109c15b0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_FaceDown, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109c1730
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_FaceDown, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109c1750



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_FaceDown, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);
		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109c1890
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_FaceDown, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.Blend(sq_idx_Lurker_OnFront_Recovery, 0, 10, false);) // FUNCTION: SHH 0x109c18d0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_FaceDown, char_script_Lurker, TFrameRangeCondition condition(0, 42, -1), ) // FUNCTION: SHH 0x109c1910
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_FaceDown, char_script_Lurker, TFrameRangeCondition condition(43, 43, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109c1930



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_FaceDown, char_script_Lurker, TFrameRangeCondition condition(44, -1, -1), ) // FUNCTION: SHH 0x109c1980
SCRIPT_SEQUENCE_TICK(seq_Lurker_R1_FaceDown, char_script_Lurker) // FUNCTION: SHH 0x109c19a0
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R1_FaceDown)


// A level 4 hit from the front knocks the Lurker down. Attacks do no damage until the clip ends. At tick 75 it
// dies if it has no health left; otherwise it lies on its front or fakes its death.
short sq_idx_Lurker_R4_Front;
SCRIPT_SEQUENCE(seq_Lurker_R4_Front, char_script_Lurker, "Lurker_R4_Front", sq_idx_Lurker_R4_Front) // FUNCTION: SHH 0x109c19d0
SCRIPT_SEQUENCE_INIT(seq_Lurker_R4_Front) // FUNCTION: SHH 0x109c1a20
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "lrk_r3_hit_f_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R4_Front) // FUNCTION: SHH 0x109c1a60
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Front, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109c1be0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109c1c00



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);
		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109c1d40
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.Blend(sq_idx_Lurker_OnFront, 0, 10, false);) // FUNCTION: SHH 0x109c1d80

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Front, char_script_Lurker, TFrameRangeCondition condition(0, 74, -1), ) // FUNCTION: SHH 0x109c1dc0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Front, char_script_Lurker, TFrameRangeCondition condition(75, 75, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109c1de0



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Front, char_script_Lurker, TFrameRangeCondition condition(76, -1, -1), ) // FUNCTION: SHH 0x109c1e30
SCRIPT_SEQUENCE_TICK(seq_Lurker_R4_Front, char_script_Lurker) // FUNCTION: SHH 0x109c1e50
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R4_Front)

// Alex drives the saw into the Lurker with the heavy finisher; this is the Lurker's half. The saw wound lasts
// as long as the clip, and leaving it does 999 damage.
short sq_idx_Saw_HeavyEnder_Lurker_GR;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Lurker_GR, char_script_Lurker, "Saw_HeavyEnder_Lurker_GR", sq_idx_Saw_HeavyEnder_Lurker_GR) // FUNCTION: SHH 0x109c1e80

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Lurker_GR) // FUNCTION: SHH 0x109c1ed0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "gr_alx_saw_lrk_heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Lurker_GR) // FUNCTION: SHH 0x109c1f20
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GR, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109c2000
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GR, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.AI_GetTargetCharClass() == 1) { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Player_Start"), TIDStringLiteral("bind_spine2")); } else { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Start"), TIDStringLiteral("bind_spine2")); }) // FUNCTION: SHH 0x109c2020








	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GR, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_End"), TIDStringLiteral("bind_spine2")); c.Damage(999.0f, 0);) // FUNCTION: SHH 0x109c22a0



	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GR, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109c23a0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GR, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109c23d0
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Lurker_GR, char_script_Lurker) // FUNCTION: SHH 0x109c23f0

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Lurker_GR)

// An electric fence knocks the Lurker down, and at tick 1 it gets the fence wound. The rest works like the
// level 4 hit from the front.
short sq_idx_Lurker_R4_ElectricFence;
SCRIPT_SEQUENCE(seq_Lurker_R4_ElectricFence, char_script_Lurker, "Lurker_R4_ElectricFence", sq_idx_Lurker_R4_ElectricFence) // FUNCTION: SHH 0x109c2420
SCRIPT_SEQUENCE_INIT(seq_Lurker_R4_ElectricFence) // FUNCTION: SHH 0x109c2470
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "lrk_r3_hit_f_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R4_ElectricFence) // FUNCTION: SHH 0x109c24b0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109c26d0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109c26f0



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);
		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109c2830
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.Blend(sq_idx_Lurker_OnFront, 0, 10, false);) // FUNCTION: SHH 0x109c2870

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x109c28b0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TFrameRangeCondition condition(1, 1, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("ElectricFence"), TIDStringLiteral("bind_spine4"));) // FUNCTION: SHH 0x109c28d0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TFrameRangeCondition condition(2, 74, -1), ) // FUNCTION: SHH 0x109c29c0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TFrameRangeCondition condition(75, 75, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109c29e0



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TFrameRangeCondition condition(76, -1, -1), ) // FUNCTION: SHH 0x109c2a30
SCRIPT_SEQUENCE_TICK(seq_Lurker_R4_ElectricFence, char_script_Lurker) // FUNCTION: SHH 0x109c2a50
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R4_ElectricFence)
