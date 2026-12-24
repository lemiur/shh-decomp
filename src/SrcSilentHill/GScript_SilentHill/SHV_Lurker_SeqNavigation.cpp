// SHV_Lurker_SeqNavigation.cpp
#include "SHV_LurkerCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"





// The Lurker waits with its body raised, in a loop. The middle of the clip runs at 70 to 100 percent speed,
// chosen at random. Like most clips here, it uses the timed events for water (_Water) or for a Lurker without a
// head (_Headless) when they apply.
short sq_idx_Lurker_Idle_Raised;
SCRIPT_SEQUENCE(seq_Lurker_Idle_Raised, char_script_Lurker, "Lurker_Idle_Raised", sq_idx_Lurker_Idle_Raised) // FUNCTION: SHH 0x109b4250

SCRIPT_SEQUENCE_INIT(seq_Lurker_Idle_Raised) // FUNCTION: SHH 0x109b42a0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "LRK_Idle_Raised";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Idle_Raised) // FUNCTION: SHH 0x109b42d0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Raised, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b44b0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109b44d0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Raised, char_script_Lurker, TFrameRangeCondition condition(0, 25, -1), ) // FUNCTION: SHH 0x109b45d0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Raised, char_script_Lurker, TFrameRangeCondition condition(26, 26, 0), float fRandSpeed = (float)c.giRandom(7, 10) * 0.1f; c.Anim_SetSpeed(fRandSpeed, 0);) // FUNCTION: SHH 0x109b45f0


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Raised, char_script_Lurker, TFrameRangeCondition condition(27, 50, -1), ) // FUNCTION: SHH 0x109b4640
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Raised, char_script_Lurker, TFrameRangeCondition condition(51, 51, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109b4660
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Raised, char_script_Lurker, TFrameRangeCondition condition(52, -1, -1), ) // FUNCTION: SHH 0x109b4690
SCRIPT_SEQUENCE_TICK(seq_Lurker_Idle_Raised, char_script_Lurker) // FUNCTION: SHH 0x109b46b0

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Idle_Raised)


// The Lurker lies low, in a loop: its waiting pose while it hides in water.
short sq_idx_Lurker_Idle_Down;
SCRIPT_SEQUENCE(seq_Lurker_Idle_Down, char_script_Lurker, "Lurker_Idle_Down", sq_idx_Lurker_Idle_Down) // FUNCTION: SHH 0x109b46e0

SCRIPT_SEQUENCE_INIT(seq_Lurker_Idle_Down) // FUNCTION: SHH 0x109b4730
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "lrk_idle_down_vb";


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Idle_Down) // FUNCTION: SHH 0x109b4770
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Down, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b4810
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109b4830


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Down, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b4930
SCRIPT_SEQUENCE_TICK(seq_Lurker_Idle_Down, char_script_Lurker) // FUNCTION: SHH 0x109b4950

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Idle_Down)






















// Roar with which the Lurker taunts its target or breaks a long wait in the water. Counts as ambient behavior,
// which keeps the idle state from choosing another clip.
short sq_idx_Lurker_Roar;
SCRIPT_SEQUENCE(seq_Lurker_Roar, char_script_Lurker, "Lurker_Roar", sq_idx_Lurker_Roar) SCRIPT_SEQUENCE_INIT(seq_Lurker_Roar) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "lrk_roar"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Roar) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Roar, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Roar, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerAmbient = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Roar, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Roar, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerAmbient = false; c.iTicksSinceLastEmerge = 0;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Roar, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Roar, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Roar) // FUNCTION: SHH 0x109b4980 // FUNCTION: SHH 0x109b49d0 // FUNCTION: SHH 0x109b4a00 // FUNCTION: SHH 0x109b4ae0 // FUNCTION: SHH 0x109b4b00 // FUNCTION: SHH 0x109b4c10 // FUNCTION: SHH 0x109b4c40 // FUNCTION: SHH 0x109b4c70 // FUNCTION: SHH 0x109b4c90



// First crawl clip, in a loop, with a random voice sound at the start. It is marked as in mid-cycle until the
// end, so that the other crawl clip is not chosen before that.
short sq_idx_Lurker_Crawl;
SCRIPT_SEQUENCE(seq_Lurker_Crawl, char_script_Lurker, "Lurker_Crawl", sq_idx_Lurker_Crawl) // FUNCTION: SHH 0x109b4cc0

SCRIPT_SEQUENCE_INIT(seq_Lurker_Crawl) // FUNCTION: SHH 0x109b4d10
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "lrk_crawl_f_2";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Crawl) // FUNCTION: SHH 0x109b4d50
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b4e30
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.LurkerPlayNavSound(); c.bLurkerMidCrawlCycle = true;) // FUNCTION: SHH 0x109b4e50


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.bLurkerMidCrawlCycle = false;) // FUNCTION: SHH 0x109b4f60
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bLurkerMidCrawlCycle = false;) // FUNCTION: SHH 0x109b4f80
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b4fa0
SCRIPT_SEQUENCE_TICK(seq_Lurker_Crawl, char_script_Lurker) // FUNCTION: SHH 0x109b4fc0

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Crawl)


// Second crawl clip, which works like the first one.
short sq_idx_Lurker_Crawl_V2;
SCRIPT_SEQUENCE(seq_Lurker_Crawl_V2, char_script_Lurker, "Lurker_Crawl_V2", sq_idx_Lurker_Crawl_V2) // FUNCTION: SHH 0x109b4ff0

SCRIPT_SEQUENCE_INIT(seq_Lurker_Crawl_V2) // FUNCTION: SHH 0x109b5040
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "lrk_crawl_f_3";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Crawl_V2) // FUNCTION: SHH 0x109b5080
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_V2, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b5160
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_V2, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.LurkerPlayNavSound(); c.bLurkerMidCrawlCycle = true;) // FUNCTION: SHH 0x109b5180


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_V2, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.bLurkerMidCrawlCycle = false;) // FUNCTION: SHH 0x109b5290
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_V2, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bLurkerMidCrawlCycle = false;) // FUNCTION: SHH 0x109b52b0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_V2, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b52d0
SCRIPT_SEQUENCE_TICK(seq_Lurker_Crawl_V2, char_script_Lurker) // FUNCTION: SHH 0x109b52f0

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Crawl_V2)



// Fast crawl in a low pose, in a loop at 80 percent speed. The Lurker's states use the slither clip instead.
short sq_idx_Lurker_Scurry;
SCRIPT_SEQUENCE(seq_Lurker_Scurry, char_script_Lurker, "Lurker_Scurry", sq_idx_Lurker_Scurry) // FUNCTION: SHH 0x109b5320

SCRIPT_SEQUENCE_INIT(seq_Lurker_Scurry) // FUNCTION: SHH 0x109b5370
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "lrk_scurry_f";
	m_speed = 0.8f;


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Scurry) // FUNCTION: SHH 0x109b53d0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scurry, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b5470
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scurry, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109b5490

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scurry, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b5590
SCRIPT_SEQUENCE_TICK(seq_Lurker_Scurry, char_script_Lurker) // FUNCTION: SHH 0x109b55b0

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Scurry)







// The Lurker rises from the low pose with a splash, and goes to the raised idle.
short sq_idx_Lurker_Down_Trans_Raised;
SCRIPT_SEQUENCE(seq_Lurker_Down_Trans_Raised, char_script_Lurker, "Lurker_Down_Trans_Raised", sq_idx_Lurker_Down_Trans_Raised) // FUNCTION: SHH 0x109b55e0

SCRIPT_SEQUENCE_INIT(seq_Lurker_Down_Trans_Raised) // FUNCTION: SHH 0x109b5630

	m_animName = "lrk_idled_trans_idler";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Down_Trans_Raised) // FUNCTION: SHH 0x109b5650
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_Trans_Raised, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b5730
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_Trans_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.LurkerSplashEffect(TString("bind_head"), TString("IDS_FX_LURKERSCRATCHLEFT"), false);) // FUNCTION: SHH 0x109b5750

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_Trans_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x109b5890


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_Trans_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_Trans_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b58c0 // FUNCTION: SHH 0x109b58e0
SCRIPT_SEQUENCE_TICK(seq_Lurker_Down_Trans_Raised, char_script_Lurker) // FUNCTION: SHH 0x109b5900

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Down_Trans_Raised)

// Meant to lower the Lurker from the raised to the low idle, with a splash. It plays the same clip as the rise,
// not a reversed one.
short sq_idx_Lurker_Raised_Trans_Down;
SCRIPT_SEQUENCE(seq_Lurker_Raised_Trans_Down, char_script_Lurker, "Lurker_Raised_Trans_Down", sq_idx_Lurker_Raised_Trans_Down) // FUNCTION: SHH 0x109b5930

SCRIPT_SEQUENCE_INIT(seq_Lurker_Raised_Trans_Down) // FUNCTION: SHH 0x109b5980
	m_animName = "lrk_idled_trans_idler";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Raised_Trans_Down) // FUNCTION: SHH 0x109b59a0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_Trans_Down, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b5a80
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_Trans_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.LurkerSplashEffect(TString("bind_head"), TString("IDS_FX_LURKERSCRATCHLEFT"), false);) // FUNCTION: SHH 0x109b5aa0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_Trans_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdleDown, 0, 10, false);) // FUNCTION: SHH 0x109b5be0


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_Trans_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_Trans_Down, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b5c10 // FUNCTION: SHH 0x109b5c30
SCRIPT_SEQUENCE_TICK(seq_Lurker_Raised_Trans_Down, char_script_Lurker) // FUNCTION: SHH 0x109b5c50

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Raised_Trans_Down)


// The Lurker stops crawling and goes to the raised idle.
short sq_idx_Lurker_Crawl_To_Raised;
SCRIPT_SEQUENCE(seq_Lurker_Crawl_To_Raised, char_script_Lurker, "Lurker_Crawl_To_Raised", sq_idx_Lurker_Crawl_To_Raised) // FUNCTION: SHH 0x109b5c80

SCRIPT_SEQUENCE_INIT(seq_Lurker_Crawl_To_Raised) // FUNCTION: SHH 0x109b5cd0
	m_animName = "LRK_CrawlFToIdleRaised_Trans";
	m_speed = 0.7f;



SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Crawl_To_Raised) // FUNCTION: SHH 0x109b5d00
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_To_Raised, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b5dc0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_To_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109b5de0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_To_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x109b5ee0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_To_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b5f10
SCRIPT_SEQUENCE_TICK(seq_Lurker_Crawl_To_Raised, char_script_Lurker) // FUNCTION: SHH 0x109b5f30

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Crawl_To_Raised)


// The Lurker starts to crawl from the raised idle, and goes on with one of the two crawl clips at random.
short sq_idx_Lurker_Raised_To_Crawl;
SCRIPT_SEQUENCE(seq_Lurker_Raised_To_Crawl, char_script_Lurker, "Lurker_Raised_To_Crawl", sq_idx_Lurker_Raised_To_Crawl) // FUNCTION: SHH 0x109b5f60

SCRIPT_SEQUENCE_INIT(seq_Lurker_Raised_To_Crawl) // FUNCTION: SHH 0x109b5fb0
	m_animName = "LRK_IdleRaisedToCrawlF3_Trans";
	m_speed = 0.7f;


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Raised_To_Crawl) // FUNCTION: SHH 0x109b5fe0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_To_Crawl, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b60a0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_To_Crawl, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109b60c0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_To_Crawl, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.RandomLurkerCrawlSequence(), 0, 10, false);) // FUNCTION: SHH 0x109b61c0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_To_Crawl, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b61f0
SCRIPT_SEQUENCE_TICK(seq_Lurker_Raised_To_Crawl, char_script_Lurker) // FUNCTION: SHH 0x109b6210

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Raised_To_Crawl)


// The Lurker stops slithering, with a splash, and goes to the raised idle.
short sq_idx_Lurker_Slither_To_Raised;
SCRIPT_SEQUENCE(seq_Lurker_Slither_To_Raised, char_script_Lurker, "Lurker_Slither_To_Raised", sq_idx_Lurker_Slither_To_Raised) // FUNCTION: SHH 0x109b6240

SCRIPT_SEQUENCE_INIT(seq_Lurker_Slither_To_Raised) // FUNCTION: SHH 0x109b6290
	m_animName = "LRK_ScurryF2ToIdleRaised_Trans";
	m_speed = 0.7f;


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Slither_To_Raised) // FUNCTION: SHH 0x109b62c0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither_To_Raised, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b6380
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither_To_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.LurkerSplashEffect(TString("bind_head"), TString("IDS_FX_LURKERSCRATCHLEFT"), false);) // FUNCTION: SHH 0x109b63a0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither_To_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x109b64e0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither_To_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b6510
SCRIPT_SEQUENCE_TICK(seq_Lurker_Slither_To_Raised, char_script_Lurker) // FUNCTION: SHH 0x109b6530

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Slither_To_Raised)

// The Lurker starts to slither from the low pose.
short sq_idx_Lurker_Down_To_Slither;
SCRIPT_SEQUENCE(seq_Lurker_Down_To_Slither, char_script_Lurker, "Lurker_Down_To_Slither", sq_idx_Lurker_Down_To_Slither) // FUNCTION: SHH 0x109b6560

SCRIPT_SEQUENCE_INIT(seq_Lurker_Down_To_Slither) // FUNCTION: SHH 0x109b65b0
	m_animName = "lrk_idled_trans_scurry";
	m_speed = 0.7f;


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Down_To_Slither) // FUNCTION: SHH 0x109b65e0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_To_Slither, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b66a0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_To_Slither, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109b66c0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_To_Slither, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sSlither, 0, 10, false);) // FUNCTION: SHH 0x109b67c0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_To_Slither, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b67f0
SCRIPT_SEQUENCE_TICK(seq_Lurker_Down_To_Slither, char_script_Lurker) // FUNCTION: SHH 0x109b6810

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Down_To_Slither)


// The Lurker starts to slither from the raised idle, with a splash.
short sq_idx_Lurker_Raised_To_Slither;
SCRIPT_SEQUENCE(seq_Lurker_Raised_To_Slither, char_script_Lurker, "Lurker_Raised_To_Slither", sq_idx_Lurker_Raised_To_Slither) // FUNCTION: SHH 0x109b6840

SCRIPT_SEQUENCE_INIT(seq_Lurker_Raised_To_Slither) // FUNCTION: SHH 0x109b6890
	m_animName = "LRK_IdleRaisedToScurryF2_Trans";
	m_speed = 0.7f;


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Raised_To_Slither) // FUNCTION: SHH 0x109b68c0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_To_Slither, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b6980
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_To_Slither, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.LurkerSplashEffect(TString("bind_head"), TString("IDS_FX_LURKERSCRATCHLEFT"), false);) // FUNCTION: SHH 0x109b69a0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_To_Slither, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sSlither, 0, 10, false);) // FUNCTION: SHH 0x109b6ae0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_To_Slither, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b6b10
SCRIPT_SEQUENCE_TICK(seq_Lurker_Raised_To_Slither, char_script_Lurker) // FUNCTION: SHH 0x109b6b30

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Raised_To_Slither)


// Fast slither close to the ground, in a loop, with a random voice sound at the start. Used for running.
short sq_idx_Lurker_Slither;
SCRIPT_SEQUENCE(seq_Lurker_Slither, char_script_Lurker, "Lurker_Slither", sq_idx_Lurker_Slither) // FUNCTION: SHH 0x109b6b60

SCRIPT_SEQUENCE_INIT(seq_Lurker_Slither) // FUNCTION: SHH 0x109b6bb0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "lrk_scurry_f_2";
	m_speed = 0.85f;


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Slither) // FUNCTION: SHH 0x109b6c10
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b6d50
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.LurkerPlayNavSound();) // FUNCTION: SHH 0x109b6d70

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither, char_script_Lurker, TFrameRangeCondition condition(0, 25, -1), ) // FUNCTION: SHH 0x109b6e70

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither, char_script_Lurker, TFrameRangeCondition condition(26, 26, 0), ) // FUNCTION: SHH 0x109b6e90
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither, char_script_Lurker, TFrameRangeCondition condition(27, -1, -1), ) // FUNCTION: SHH 0x109b6eb0
SCRIPT_SEQUENCE_TICK(seq_Lurker_Slither, char_script_Lurker) // FUNCTION: SHH 0x109b6ed0

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Slither)
































// The Lurker climbs out of a car. It gets its initial wounds at the start and has no collision until the clip
// ends. The three clips below work the same way for leaving or entering a drain; only Lurker_IMS_Drain_Emerge
// goes on to a slither, the others return to the normal state.
short sq_idx_Lurker_IMS_Car_Emerge;
SCRIPT_SEQUENCE(seq_Lurker_IMS_Car_Emerge, char_script_Lurker, "Lurker_IMS_Car_Emerge", sq_idx_Lurker_IMS_Car_Emerge) SCRIPT_SEQUENCE_INIT(seq_Lurker_IMS_Car_Emerge) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "lrk_ims_car_emerge"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_IMS_Car_Emerge) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Car_Emerge, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Car_Emerge, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("InitDamage"), TIDStringLiteral("bind_spine1")); c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Car_Emerge, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Car_Emerge, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.CurSequence_GetIndex() == sq_idx_Lurker_IMS_Drain_Emerge) { c.Blend(sq_idx_Lurker_IMS_Drain_SlitherOut, 0, 0, false); } else { c.BlendFromCommittedState(-1, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Car_Emerge, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_IMS_Car_Emerge, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_IMS_Car_Emerge) short sq_idx_Lurker_IMS_Drain_Emerge; // FUNCTION: SHH 0x109b6f00 // FUNCTION: SHH 0x109b6f50 // FUNCTION: SHH 0x109b6f90 // FUNCTION: SHH 0x109b7070 // FUNCTION: SHH 0x109b7090 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x109b7240 // FUNCTION: SHH 0x109b7270 // seqgen: functor statement // FUNCTION: SHH 0x109b72c0 // FUNCTION: SHH 0x109b72e0
SCRIPT_SEQUENCE(seq_Lurker_IMS_Drain_Emerge, char_script_Lurker, "Lurker_IMS_Drain_Emerge", sq_idx_Lurker_IMS_Drain_Emerge) SCRIPT_SEQUENCE_INIT(seq_Lurker_IMS_Drain_Emerge) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "lrk_ims_drain_emerge"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_IMS_Drain_Emerge) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("InitDamage"), TIDStringLiteral("bind_spine1")); c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.CurSequence_GetIndex() == sq_idx_Lurker_IMS_Drain_Emerge) { c.Blend(sq_idx_Lurker_IMS_Drain_SlitherOut, 0, 0, false); } else { c.BlendFromCommittedState(-1, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_IMS_Drain_Emerge, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_IMS_Drain_Emerge) short sq_idx_Lurker_IMS_Drain_Emerge_Sloped; // FUNCTION: SHH 0x109b7310 // FUNCTION: SHH 0x109b7360 // FUNCTION: SHH 0x109b73a0 // FUNCTION: SHH 0x109b7480 // FUNCTION: SHH 0x109b74a0 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x109b7650 // FUNCTION: SHH 0x109b7680 // seqgen: functor statement // FUNCTION: SHH 0x109b76d0 // FUNCTION: SHH 0x109b76f0
SCRIPT_SEQUENCE(seq_Lurker_IMS_Drain_Emerge_Sloped, char_script_Lurker, "Lurker_IMS_Drain_Emerge_Sloped", sq_idx_Lurker_IMS_Drain_Emerge_Sloped) SCRIPT_SEQUENCE_INIT(seq_Lurker_IMS_Drain_Emerge_Sloped) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "lrk_ims_drain_retreat_v2"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_IMS_Drain_Emerge_Sloped) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge_Sloped, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge_Sloped, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("InitDamage"), TIDStringLiteral("bind_spine1")); c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge_Sloped, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge_Sloped, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.CurSequence_GetIndex() == sq_idx_Lurker_IMS_Drain_Emerge) { c.Blend(sq_idx_Lurker_IMS_Drain_SlitherOut, 0, 0, false); } else { c.BlendFromCommittedState(-1, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge_Sloped, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_IMS_Drain_Emerge_Sloped, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_IMS_Drain_Emerge_Sloped) short sq_idx_Lurker_IMS_Drain_Exit; // FUNCTION: SHH 0x109b7720 // FUNCTION: SHH 0x109b7770 // FUNCTION: SHH 0x109b77b0 // FUNCTION: SHH 0x109b7890 // FUNCTION: SHH 0x109b78b0 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x109b7a60 // FUNCTION: SHH 0x109b7a90 // seqgen: functor statement // FUNCTION: SHH 0x109b7ae0 // FUNCTION: SHH 0x109b7b00
SCRIPT_SEQUENCE(seq_Lurker_IMS_Drain_Exit, char_script_Lurker, "Lurker_IMS_Drain_Exit", sq_idx_Lurker_IMS_Drain_Exit) SCRIPT_SEQUENCE_INIT(seq_Lurker_IMS_Drain_Exit) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "lrk_ims_drain_retreat"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_IMS_Drain_Exit) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Exit, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Exit, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("InitDamage"), TIDStringLiteral("bind_spine1")); c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Exit, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Exit, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.CurSequence_GetIndex() == sq_idx_Lurker_IMS_Drain_Emerge) { c.Blend(sq_idx_Lurker_IMS_Drain_SlitherOut, 0, 0, false); } else { c.BlendFromCommittedState(-1, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Exit, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_IMS_Drain_Exit, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_IMS_Drain_Exit) // FUNCTION: SHH 0x109b7b30 // FUNCTION: SHH 0x109b7b80 // FUNCTION: SHH 0x109b7bc0 // FUNCTION: SHH 0x109b7ca0 // FUNCTION: SHH 0x109b7cc0 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x109b7e70 // FUNCTION: SHH 0x109b7ea0 // seqgen: functor statement // FUNCTION: SHH 0x109b7ef0 // FUNCTION: SHH 0x109b7f10


// Slither that follows when the Lurker has come out of a drain. Plays once and ends in the raised idle.
short sq_idx_Lurker_IMS_Drain_SlitherOut;
SCRIPT_SEQUENCE(seq_Lurker_IMS_Drain_SlitherOut, char_script_Lurker, "Lurker_IMS_Drain_SlitherOut", sq_idx_Lurker_IMS_Drain_SlitherOut) // FUNCTION: SHH 0x109b7f40

SCRIPT_SEQUENCE_INIT(seq_Lurker_IMS_Drain_SlitherOut) // FUNCTION: SHH 0x109b7f90
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "lrk_scurry_f_2";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_IMS_Drain_SlitherOut) // FUNCTION: SHH 0x109b7fe0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_SlitherOut, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b8120
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_SlitherOut, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Lurker_Slither_To_Raised, 0, 10, false);) // FUNCTION: SHH 0x109b8140

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_SlitherOut, char_script_Lurker, TFrameRangeCondition condition(0, 25, -1), ) // FUNCTION: SHH 0x109b8170

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_SlitherOut, char_script_Lurker, TFrameRangeCondition condition(26, 26, 0), ) // FUNCTION: SHH 0x109b8190
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_SlitherOut, char_script_Lurker, TFrameRangeCondition condition(27, -1, -1), ) // FUNCTION: SHH 0x109b81b0
SCRIPT_SEQUENCE_TICK(seq_Lurker_IMS_Drain_SlitherOut, char_script_Lurker) // FUNCTION: SHH 0x109b81d0

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_IMS_Drain_SlitherOut)






















// Quarter turn to the left with the body raised. The turns below work the same way: no other turn starts while
// one plays. Those for the low pose use the clips of the raised one.
short sq_idx_Lurker_Turn_L90_Raised;
SCRIPT_SEQUENCE(seq_Lurker_Turn_L90_Raised, char_script_Lurker, "Lurker_Turn_L90_Raised", sq_idx_Lurker_Turn_L90_Raised) SCRIPT_SEQUENCE_INIT(seq_Lurker_Turn_L90_Raised) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "lrk_turn_l_raised"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Turn_L90_Raised) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Raised, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerTurning = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(0, 0);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerTurning = false;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Turn_L90_Raised, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Turn_L90_Raised) short sq_idx_Lurker_Turn_R90_Raised; // FUNCTION: SHH 0x109b8200 // FUNCTION: SHH 0x109b8250 // FUNCTION: SHH 0x109b8280 // FUNCTION: SHH 0x109b8360 // FUNCTION: SHH 0x109b8380 // FUNCTION: SHH 0x109b8490 // FUNCTION: SHH 0x109b84c0 // FUNCTION: SHH 0x109b84e0 // FUNCTION: SHH 0x109b8500
SCRIPT_SEQUENCE(seq_Lurker_Turn_R90_Raised, char_script_Lurker, "Lurker_Turn_R90_Raised", sq_idx_Lurker_Turn_R90_Raised) SCRIPT_SEQUENCE_INIT(seq_Lurker_Turn_R90_Raised) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "lrk_turn_r_raised"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Turn_R90_Raised) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Raised, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerTurning = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(0, 0);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerTurning = false;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Turn_R90_Raised, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Turn_R90_Raised) short sq_idx_Lurker_Turn_L90_Down; // FUNCTION: SHH 0x109b8530 // FUNCTION: SHH 0x109b8580 // FUNCTION: SHH 0x109b85b0 // FUNCTION: SHH 0x109b8690 // FUNCTION: SHH 0x109b86b0 // FUNCTION: SHH 0x109b87c0 // FUNCTION: SHH 0x109b87f0 // FUNCTION: SHH 0x109b8810 // FUNCTION: SHH 0x109b8830
SCRIPT_SEQUENCE(seq_Lurker_Turn_L90_Down, char_script_Lurker, "Lurker_Turn_L90_Down", sq_idx_Lurker_Turn_L90_Down) SCRIPT_SEQUENCE_INIT(seq_Lurker_Turn_L90_Down) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "lrk_turn_l_raised"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Turn_L90_Down) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Down, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerTurning = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(0, 0);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerTurning = false;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Down, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Turn_L90_Down, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Turn_L90_Down) short sq_idx_Lurker_Turn_R90_Down; // FUNCTION: SHH 0x109b8860 // FUNCTION: SHH 0x109b88b0 // FUNCTION: SHH 0x109b88e0 // FUNCTION: SHH 0x109b89c0 // FUNCTION: SHH 0x109b89e0 // FUNCTION: SHH 0x109b8af0 // FUNCTION: SHH 0x109b8b20 // FUNCTION: SHH 0x109b8b40 // FUNCTION: SHH 0x109b8b60
SCRIPT_SEQUENCE(seq_Lurker_Turn_R90_Down, char_script_Lurker, "Lurker_Turn_R90_Down", sq_idx_Lurker_Turn_R90_Down) SCRIPT_SEQUENCE_INIT(seq_Lurker_Turn_R90_Down) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "lrk_turn_r_raised"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Turn_R90_Down) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Down, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerTurning = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(0, 0);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerTurning = false;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Down, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Turn_R90_Down, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Turn_R90_Down) short sq_idx_Lurker_Turn_L180_Raised; // FUNCTION: SHH 0x109b8b90 // FUNCTION: SHH 0x109b8be0 // FUNCTION: SHH 0x109b8c10 // FUNCTION: SHH 0x109b8cf0 // FUNCTION: SHH 0x109b8d10 // FUNCTION: SHH 0x109b8e20 // FUNCTION: SHH 0x109b8e50 // FUNCTION: SHH 0x109b8e70 // FUNCTION: SHH 0x109b8e90
SCRIPT_SEQUENCE(seq_Lurker_Turn_L180_Raised, char_script_Lurker, "Lurker_Turn_L180_Raised", sq_idx_Lurker_Turn_L180_Raised) SCRIPT_SEQUENCE_INIT(seq_Lurker_Turn_L180_Raised) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "lrk_turn_l_180_raised"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Turn_L180_Raised) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Raised, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerTurning = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(0, 0);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerTurning = false;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Turn_L180_Raised, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Turn_L180_Raised) short sq_idx_Lurker_Turn_R180_Raised; // FUNCTION: SHH 0x109b8ec0 // FUNCTION: SHH 0x109b8f10 // FUNCTION: SHH 0x109b8f40 // FUNCTION: SHH 0x109b9020 // FUNCTION: SHH 0x109b9040 // FUNCTION: SHH 0x109b9150 // FUNCTION: SHH 0x109b9180 // FUNCTION: SHH 0x109b91a0 // FUNCTION: SHH 0x109b91c0
SCRIPT_SEQUENCE(seq_Lurker_Turn_R180_Raised, char_script_Lurker, "Lurker_Turn_R180_Raised", sq_idx_Lurker_Turn_R180_Raised) SCRIPT_SEQUENCE_INIT(seq_Lurker_Turn_R180_Raised) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "lrk_turn_r_180_raised"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Turn_R180_Raised) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Raised, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerTurning = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(0, 0);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerTurning = false;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Turn_R180_Raised, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Turn_R180_Raised) short sq_idx_Lurker_Turn_L180_Down; // FUNCTION: SHH 0x109b91f0 // FUNCTION: SHH 0x109b9240 // FUNCTION: SHH 0x109b9270 // FUNCTION: SHH 0x109b9350 // FUNCTION: SHH 0x109b9370 // FUNCTION: SHH 0x109b9480 // FUNCTION: SHH 0x109b94b0 // FUNCTION: SHH 0x109b94d0 // FUNCTION: SHH 0x109b94f0
SCRIPT_SEQUENCE(seq_Lurker_Turn_L180_Down, char_script_Lurker, "Lurker_Turn_L180_Down", sq_idx_Lurker_Turn_L180_Down) SCRIPT_SEQUENCE_INIT(seq_Lurker_Turn_L180_Down) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "lrk_turn_l_180_raised"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Turn_L180_Down) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Down, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerTurning = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(0, 0);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerTurning = false;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Down, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Turn_L180_Down, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Turn_L180_Down) short sq_idx_Lurker_Turn_R180_Down; // FUNCTION: SHH 0x109b9520 // FUNCTION: SHH 0x109b9570 // FUNCTION: SHH 0x109b95a0 // FUNCTION: SHH 0x109b9680 // FUNCTION: SHH 0x109b96a0 // FUNCTION: SHH 0x109b97b0 // FUNCTION: SHH 0x109b97e0 // FUNCTION: SHH 0x109b9800 // FUNCTION: SHH 0x109b9820
SCRIPT_SEQUENCE(seq_Lurker_Turn_R180_Down, char_script_Lurker, "Lurker_Turn_R180_Down", sq_idx_Lurker_Turn_R180_Down) SCRIPT_SEQUENCE_INIT(seq_Lurker_Turn_R180_Down) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "lrk_turn_r_180_raised"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Turn_R180_Down) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Down, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerTurning = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(0, 0);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerTurning = false;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Down, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Turn_R180_Down, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Turn_R180_Down) // FUNCTION: SHH 0x109b9850 // FUNCTION: SHH 0x109b98a0 // FUNCTION: SHH 0x109b98d0 // FUNCTION: SHH 0x109b99b0 // FUNCTION: SHH 0x109b99d0 // FUNCTION: SHH 0x109b9ae0 // FUNCTION: SHH 0x109b9b10 // FUNCTION: SHH 0x109b9b30 // FUNCTION: SHH 0x109b9b50
