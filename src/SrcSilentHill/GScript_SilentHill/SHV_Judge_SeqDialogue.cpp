// SHV_Judge_SeqDialogue.cpp
#include "SHV_JudgeCharacter.h"
#include "AutoGenCharSeq.h"
// Declared ahead of its definition in retail: its .bss order shows it (the Xbox 360 build agrees). The form is inferred.
namespace seq_JDG_F_LookL_HeadShake_namespace { struct seq_JDG_F_LookL_HeadShake; }


// The Judge sits leaning back, in a loop. Attacks up to power level 100 do no damage to her.
short sq_idx_JDG_Back_Idle;
SCRIPT_SEQUENCE(seq_JDG_Back_Idle, char_script_Judge, "JDG_Back_Idle", sq_idx_JDG_Back_Idle) // FUNCTION: SHH 0x10928a30

SCRIPT_SEQUENCE_INIT(seq_JDG_Back_Idle) // FUNCTION: SHH 0x10928a80
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_BLn_Idle";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Back_Idle) // FUNCTION: SHH 0x10928b10

	SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Idle, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10928bb0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Idle, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Idle, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10928bd0 // FUNCTION: SHH 0x10928c10
SCRIPT_SEQUENCE_TICK(seq_JDG_Back_Idle, char_script_Judge) // FUNCTION: SHH 0x10928c30

SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Back_Idle)


// The Judge leans forward and looks up, in a loop: the pose between her gestures. Attacks up to power level 100
// do no damage to her.
short sq_idx_JDG_Front_LookUp_Idle;
SCRIPT_SEQUENCE(seq_JDG_Front_LookUp_Idle, char_script_Judge, "JDG_Front_LookUp_Idle", sq_idx_JDG_Front_LookUp_Idle) // FUNCTION: SHH 0x10928c60

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_LookUp_Idle) // FUNCTION: SHH 0x10928cb0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLn_LookUp_Idle";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_LookUp_Idle) // FUNCTION: SHH 0x10928d40

	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Idle, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10928de0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Idle, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Idle, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10928e00 // FUNCTION: SHH 0x10928e40
SCRIPT_SEQUENCE_TICK(seq_JDG_Front_LookUp_Idle, char_script_Judge) // FUNCTION: SHH 0x10928e60

SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_LookUp_Idle)


// The Judge moves from leaning back to leaning forward and starts to read the left page. The interactive mesh
// she uses moves along from frame 1.
short sq_idx_JDG_Back_Trans_Front;
SCRIPT_SEQUENCE(seq_JDG_Back_Trans_Front, char_script_Judge, "JDG_Back_Trans_Front", sq_idx_JDG_Back_Trans_Front) // FUNCTION: SHH 0x10928e90

SCRIPT_SEQUENCE_INIT(seq_JDG_Back_Trans_Front) // FUNCTION: SHH 0x10928ee0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_BLnToFLn_Trans";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Back_Trans_Front) // FUNCTION: SHH 0x10928f60

	SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Trans_Front, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x109290c0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Trans_Front, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x109290e0


	SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Trans_Front, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_Read_LeftPage, 0, 10, false);) // FUNCTION: SHH 0x10929120
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Trans_Front, char_script_Judge, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10929150

	SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Trans_Front, char_script_Judge, TFrameRangeCondition condition(1, 1, 0), c.IMS_MeshAnimation("cdb_blntofln_trans", false, 0, -1, -1, 1.0f, 0.0f, true, false);) SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Trans_Front, char_script_Judge, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x10929170 // FUNCTION: SHH 0x109291b0
SCRIPT_SEQUENCE_TICK(seq_JDG_Back_Trans_Front, char_script_Judge) // FUNCTION: SHH 0x109291d0

SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Back_Trans_Front)

// The Judge goes from looking up to leaning back and stays in that idle loop. The interactive mesh moves along
// from frame 1.
short sq_idx_JDG_Front_LookUp_Trans_Back;
SCRIPT_SEQUENCE(seq_JDG_Front_LookUp_Trans_Back, char_script_Judge, "JDG_Front_LookUp_Trans_Back", sq_idx_JDG_Front_LookUp_Trans_Back) // FUNCTION: SHH 0x10929200

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_LookUp_Trans_Back) // FUNCTION: SHH 0x10929250
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLn_LookupToBLn_Trans";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_LookUp_Trans_Back) // FUNCTION: SHH 0x109292d0

	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Trans_Back, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10929430
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Trans_Back, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10929450


	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Trans_Back, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) // FUNCTION: SHH 0x10929490
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Trans_Back, char_script_Judge, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x109294c0

	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Trans_Back, char_script_Judge, TFrameRangeCondition condition(1, 1, 0), c.IMS_MeshAnimation("cdb_fln_lookuptobln_trans", false, 0, -1, -1, 1.0f, 0.0f, true, false);) SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Trans_Back, char_script_Judge, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x109294e0 // FUNCTION: SHH 0x10929520
SCRIPT_SEQUENCE_TICK(seq_JDG_Front_LookUp_Trans_Back, char_script_Judge) // FUNCTION: SHH 0x10929540

SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_LookUp_Trans_Back)


// The Judge lowers her eyes from looking up and starts to read the left page.
short sq_idx_JDG_Front_LookUpToRead_Trans;
SCRIPT_SEQUENCE(seq_JDG_Front_LookUpToRead_Trans, char_script_Judge, "JDG_Front_LookUpToRead_Trans", sq_idx_JDG_Front_LookUpToRead_Trans) // FUNCTION: SHH 0x10929570

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_LookUpToRead_Trans) // FUNCTION: SHH 0x109295c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLn_LookUpToRead_Trans";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_LookUpToRead_Trans) // FUNCTION: SHH 0x10929640
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUpToRead_Trans, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10929700
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUpToRead_Trans, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10929720
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUpToRead_Trans, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_Read_LeftPage, 0, 10, false);) // FUNCTION: SHH 0x10929760
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUpToRead_Trans, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10929790

SCRIPT_SEQUENCE_TICK(seq_JDG_Front_LookUpToRead_Trans, char_script_Judge) // FUNCTION: SHH 0x109297b0

SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_LookUpToRead_Trans)


// The Judge reads the left page, in a loop.
short sq_idx_JDG_Front_Read_LeftPage;
SCRIPT_SEQUENCE(seq_JDG_Front_Read_LeftPage, char_script_Judge, "JDG_Front_Read_LeftPage", sq_idx_JDG_Front_Read_LeftPage) // FUNCTION: SHH 0x109297e0

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_Read_LeftPage) // FUNCTION: SHH 0x10929830
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLn_Read_LPage";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_Read_LeftPage) // FUNCTION: SHH 0x109298c0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_LeftPage, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10929960
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_LeftPage, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_LeftPage, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10929980 // FUNCTION: SHH 0x109299c0
SCRIPT_SEQUENCE_TICK(seq_JDG_Front_Read_LeftPage, char_script_Judge) // FUNCTION: SHH 0x109299e0

SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_Read_LeftPage)


// The Judge's eyes move from the left page to the right page, where she goes on reading.
short sq_idx_JDG_Front_Read_LtoR_Page;
SCRIPT_SEQUENCE(seq_JDG_Front_Read_LtoR_Page, char_script_Judge, "JDG_Front_Read_LtoR_Page", sq_idx_JDG_Front_Read_LtoR_Page) // FUNCTION: SHH 0x10929a10

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_Read_LtoR_Page) // FUNCTION: SHH 0x10929a60
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLn_Read_LToRPage";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_Read_LtoR_Page) // FUNCTION: SHH 0x10929ae0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_LtoR_Page, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10929ba0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_LtoR_Page, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10929bc0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_LtoR_Page, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_Read_Right_Page, 0, 10, false);) // FUNCTION: SHH 0x10929c00
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_LtoR_Page, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10929c30

SCRIPT_SEQUENCE_TICK(seq_JDG_Front_Read_LtoR_Page, char_script_Judge) // FUNCTION: SHH 0x10929c50

SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_Read_LtoR_Page)


// The Judge turns the page and goes on with the left one. The interactive mesh moves along from frame 1.
short sq_idx_JDG_Front_Read_PageTurn;
SCRIPT_SEQUENCE(seq_JDG_Front_Read_PageTurn, char_script_Judge, "JDG_Front_Read_PageTurn", sq_idx_JDG_Front_Read_PageTurn) // FUNCTION: SHH 0x10929c80

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_Read_PageTurn) // FUNCTION: SHH 0x10929cd0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLn_Read_PageTurn";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_Read_PageTurn) // FUNCTION: SHH 0x10929d50

	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_PageTurn, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10929eb0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_PageTurn, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10929ed0


	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_PageTurn, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_Read_LeftPage, 0, 10, false);) // FUNCTION: SHH 0x10929f10
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_PageTurn, char_script_Judge, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10929f40

	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_PageTurn, char_script_Judge, TFrameRangeCondition condition(1, 1, 0), c.IMS_MeshAnimation("cdb_fln_read_pageturn", false, 0, -1, -1, 1.0f, 0.0f, true, false);) SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_PageTurn, char_script_Judge, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x10929f60 // FUNCTION: SHH 0x10929fa0
SCRIPT_SEQUENCE_TICK(seq_JDG_Front_Read_PageTurn, char_script_Judge) // FUNCTION: SHH 0x10929fc0

SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_Read_PageTurn)


// The Judge reads the right page, in a loop.
short sq_idx_JDG_Front_Read_Right_Page;
SCRIPT_SEQUENCE(seq_JDG_Front_Read_Right_Page, char_script_Judge, "JDG_Front_Read_Right_Page", sq_idx_JDG_Front_Read_Right_Page) // FUNCTION: SHH 0x10929ff0

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_Read_Right_Page) // FUNCTION: SHH 0x1092a040
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLn_Read_RPage";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_Read_Right_Page) // FUNCTION: SHH 0x1092a0d0

	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_Right_Page, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x1092a170
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_Right_Page, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_Right_Page, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1092a190 // FUNCTION: SHH 0x1092a1d0
SCRIPT_SEQUENCE_TICK(seq_JDG_Front_Read_Right_Page, char_script_Judge) // FUNCTION: SHH 0x1092a1f0

SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_Read_Right_Page)


// The Judge stops reading and looks up, then stays in the look-up idle loop.
short sq_idx_JDG_Front_ReadLookUp_Trans;
SCRIPT_SEQUENCE(seq_JDG_Front_ReadLookUp_Trans, char_script_Judge, "JDG_Front_ReadLookUp_Trans", sq_idx_JDG_Front_ReadLookUp_Trans) // FUNCTION: SHH 0x1092a220

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_ReadLookUp_Trans) // FUNCTION: SHH 0x1092a270
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLn_ReadToLookUp_Trans";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_ReadLookUp_Trans) // FUNCTION: SHH 0x1092a2f0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_ReadLookUp_Trans, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x1092a3b0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_ReadLookUp_Trans, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1092a3d0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_ReadLookUp_Trans, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) // FUNCTION: SHH 0x1092a410
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_ReadLookUp_Trans, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1092a440

SCRIPT_SEQUENCE_TICK(seq_JDG_Front_ReadLookUp_Trans, char_script_Judge) // FUNCTION: SHH 0x1092a460

SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_ReadLookUp_Trans)

// The Judge goes from reading to leaning back and stays in that idle loop. The interactive mesh plays the clip
// that belongs to the change from looking up.
short sq_idx_JDG_Front_Trans_Back;
SCRIPT_SEQUENCE(seq_JDG_Front_Trans_Back, char_script_Judge, "JDG_Front_Trans_Back", sq_idx_JDG_Front_Trans_Back) // FUNCTION: SHH 0x1092a490

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_Trans_Back) // FUNCTION: SHH 0x1092a4e0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLnToBLn_Trans";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_Trans_Back) // FUNCTION: SHH 0x1092a560
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Trans_Back, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x1092a6c0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Trans_Back, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1092a6e0


	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Trans_Back, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) // FUNCTION: SHH 0x1092a720
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Trans_Back, char_script_Judge, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x1092a750

	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Trans_Back, char_script_Judge, TFrameRangeCondition condition(1, 1, 0), c.IMS_MeshAnimation("cdb_fln_lookuptobln_trans", false, 0, -1, -1, 1.0f, 0.0f, true, false);) SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Trans_Back, char_script_Judge, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x1092a770 // FUNCTION: SHH 0x1092a7b0
SCRIPT_SEQUENCE_TICK(seq_JDG_Front_Trans_Back, char_script_Judge) // FUNCTION: SHH 0x1092a7d0

SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_Trans_Back)























// Gestures of the Judge while she leans forward, starting with a head bobble. Each clip plays once and returns
// to the look-up idle loop.
short sq_idx_JDG_F_HeadBobble;
SCRIPT_SEQUENCE(seq_JDG_F_HeadBobble, char_script_Judge, "JDG_F_HeadBobble", sq_idx_JDG_F_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdBble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadBobble) short sq_idx_JDG_F_HeadBobbleVar; // FUNCTION: SHH 0x1092a800 // FUNCTION: SHH 0x1092a850 // FUNCTION: SHH 0x1092a8e0 // FUNCTION: SHH 0x1092a940 // FUNCTION: SHH 0x1092a960 // FUNCTION: SHH 0x1092a990
SCRIPT_SEQUENCE(seq_JDG_F_HeadBobbleVar, char_script_Judge, "JDG_F_HeadBobbleVar", sq_idx_JDG_F_HeadBobbleVar) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadBobbleVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadBobbleVar, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadBobbleVar, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadBobbleVar, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadBobbleVar) short sq_idx_JDG_F_HeadNod; // FUNCTION: SHH 0x1092a9c0 // FUNCTION: SHH 0x1092aa10 // FUNCTION: SHH 0x1092aaa0 // FUNCTION: SHH 0x1092ab00 // FUNCTION: SHH 0x1092ab20 // FUNCTION: SHH 0x1092ab50
SCRIPT_SEQUENCE(seq_JDG_F_HeadNod, char_script_Judge, "JDG_F_HeadNod", sq_idx_JDG_F_HeadNod) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadNod) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdNod"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadNod) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadNod, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadNod, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadNod, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadNod) short sq_idx_JDG_F_HeadShake; // FUNCTION: SHH 0x1092ab80 // FUNCTION: SHH 0x1092abd0 // FUNCTION: SHH 0x1092ac60 // FUNCTION: SHH 0x1092acc0 // FUNCTION: SHH 0x1092ace0 // FUNCTION: SHH 0x1092ad10
SCRIPT_SEQUENCE(seq_JDG_F_HeadShake, char_script_Judge, "JDG_F_HeadShake", sq_idx_JDG_F_HeadShake) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdShke1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadShake, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadShake, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadShake, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadShake) short sq_idx_JDG_F_HeadShakeVar; // FUNCTION: SHH 0x1092ad40 // FUNCTION: SHH 0x1092ad90 // FUNCTION: SHH 0x1092ae20 // FUNCTION: SHH 0x1092ae80 // FUNCTION: SHH 0x1092aea0 // FUNCTION: SHH 0x1092aed0
SCRIPT_SEQUENCE(seq_JDG_F_HeadShakeVar, char_script_Judge, "JDG_F_HeadShakeVar", sq_idx_JDG_F_HeadShakeVar) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadShakeVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdShke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadShakeVar) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadShakeVar, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadShakeVar, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadShakeVar, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadShakeVar) short sq_idx_JDG_F_HeadShakeBobble; // FUNCTION: SHH 0x1092af00 // FUNCTION: SHH 0x1092af50 // FUNCTION: SHH 0x1092afe0 // FUNCTION: SHH 0x1092b040 // FUNCTION: SHH 0x1092b060 // FUNCTION: SHH 0x1092b090
SCRIPT_SEQUENCE(seq_JDG_F_HeadShakeBobble, char_script_Judge, "JDG_F_HeadShakeBobble", sq_idx_JDG_F_HeadShakeBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadShakeBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdShkeBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadShakeBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadShakeBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadShakeBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadShakeBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadShakeBobble) short sq_idx_JDG_F_HeadTiltBobble; // FUNCTION: SHH 0x1092b0c0 // FUNCTION: SHH 0x1092b110 // FUNCTION: SHH 0x1092b1a0 // FUNCTION: SHH 0x1092b200 // FUNCTION: SHH 0x1092b220 // FUNCTION: SHH 0x1092b250
SCRIPT_SEQUENCE(seq_JDG_F_HeadTiltBobble, char_script_Judge, "JDG_F_HeadTiltBobble", sq_idx_JDG_F_HeadTiltBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadTiltBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdTiltBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadTiltBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadTiltBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadTiltBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadTiltBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadTiltBobble) short sq_idx_JDG_F_HeadTiltHold; // FUNCTION: SHH 0x1092b280 // FUNCTION: SHH 0x1092b2d0 // FUNCTION: SHH 0x1092b360 // FUNCTION: SHH 0x1092b3c0 // FUNCTION: SHH 0x1092b3e0 // FUNCTION: SHH 0x1092b410
SCRIPT_SEQUENCE(seq_JDG_F_HeadTiltHold, char_script_Judge, "JDG_F_HeadTiltHold", sq_idx_JDG_F_HeadTiltHold) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadTiltHold) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdTiltHld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadTiltHold) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadTiltHold, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadTiltHold, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadTiltHold, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadTiltHold) short sq_idx_JDG_F_HeadTiltR; // FUNCTION: SHH 0x1092b440 // FUNCTION: SHH 0x1092b490 // FUNCTION: SHH 0x1092b520 // FUNCTION: SHH 0x1092b580 // FUNCTION: SHH 0x1092b5a0 // FUNCTION: SHH 0x1092b5d0
SCRIPT_SEQUENCE(seq_JDG_F_HeadTiltR, char_script_Judge, "JDG_F_HeadTiltR", sq_idx_JDG_F_HeadTiltR) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadTiltR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdTiltR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadTiltR) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadTiltR, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadTiltR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadTiltR, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadTiltR) short sq_idx_JDG_F_LeanBack; // FUNCTION: SHH 0x1092b600 // FUNCTION: SHH 0x1092b650 // FUNCTION: SHH 0x1092b6e0 // FUNCTION: SHH 0x1092b740 // FUNCTION: SHH 0x1092b760 // FUNCTION: SHH 0x1092b790
SCRIPT_SEQUENCE(seq_JDG_F_LeanBack, char_script_Judge, "JDG_F_LeanBack", sq_idx_JDG_F_LeanBack) SCRIPT_SEQUENCE_INIT(seq_JDG_F_LeanBack) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_LeanBck"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_LeanBack) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LeanBack, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LeanBack, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_LeanBack, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_LeanBack) short sq_idx_JDG_F_LookL; // FUNCTION: SHH 0x1092b7c0 // FUNCTION: SHH 0x1092b810 // FUNCTION: SHH 0x1092b8a0 // FUNCTION: SHH 0x1092b900 // FUNCTION: SHH 0x1092b920 // FUNCTION: SHH 0x1092b950
SCRIPT_SEQUENCE(seq_JDG_F_LookL, char_script_Judge, "JDG_F_LookL", sq_idx_JDG_F_LookL) SCRIPT_SEQUENCE_INIT(seq_JDG_F_LookL) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_LkL1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_LookL) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookL, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookL, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_LookL, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_LookL) short sq_idx_JDG_F_LookL_Var; // FUNCTION: SHH 0x1092b980 // FUNCTION: SHH 0x1092b9d0 // FUNCTION: SHH 0x1092ba60 // FUNCTION: SHH 0x1092bac0 // FUNCTION: SHH 0x1092bae0 // FUNCTION: SHH 0x1092bb10
SCRIPT_SEQUENCE(seq_JDG_F_LookL_Var, char_script_Judge, "JDG_F_LookL_Var", sq_idx_JDG_F_LookL_Var) SCRIPT_SEQUENCE_INIT(seq_JDG_F_LookL_Var) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_LkL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_LookL_Var) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookL_Var, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookL_Var, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_LookL_Var, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_LookL_Var) short sq_idx_JDG_F_LookL_HeadBobble; // FUNCTION: SHH 0x1092bb40 // FUNCTION: SHH 0x1092bb90 // FUNCTION: SHH 0x1092bc20 // FUNCTION: SHH 0x1092bc80 // FUNCTION: SHH 0x1092bca0 // FUNCTION: SHH 0x1092bcd0
SCRIPT_SEQUENCE(seq_JDG_F_LookL_HeadBobble, char_script_Judge, "JDG_F_LookL_HeadBobble", sq_idx_JDG_F_LookL_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_F_LookL_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_LkLHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_LookL_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookL_HeadBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookL_HeadBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_LookL_HeadBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_LookL_HeadBobble) short sq_idx_JDG_F_LookL_HeadShake; // FUNCTION: SHH 0x1092bd00 // FUNCTION: SHH 0x1092bd50 // FUNCTION: SHH 0x1092bde0 // FUNCTION: SHH 0x1092be40 // FUNCTION: SHH 0x1092be60 // FUNCTION: SHH 0x1092be90
SCRIPT_SEQUENCE(seq_JDG_F_LookL_HeadShake, char_script_Judge, "JDG_F_LookL_HeadShake", sq_idx_JDG_F_LookL_HeadShake) SCRIPT_SEQUENCE_INIT(seq_JDG_F_LookL_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_LkLHdShke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_LookL_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookL_HeadShake, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookL_HeadShake, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_LookL_HeadShake, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_LookL_HeadShake) short sq_idx_JDG_F_LookR; // FUNCTION: SHH 0x1092bec0 // FUNCTION: SHH 0x1092bf10 // FUNCTION: SHH 0x1092bfa0 // FUNCTION: SHH 0x1092c000 // FUNCTION: SHH 0x1092c020 // FUNCTION: SHH 0x1092c050
SCRIPT_SEQUENCE(seq_JDG_F_LookR, char_script_Judge, "JDG_F_LookR", sq_idx_JDG_F_LookR) SCRIPT_SEQUENCE_INIT(seq_JDG_F_LookR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_LkR1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_LookR) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookR, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_LookR, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_LookR) short sq_idx_JDG_F_LookR_Var; // FUNCTION: SHH 0x1092c080 // FUNCTION: SHH 0x1092c0d0 // FUNCTION: SHH 0x1092c160 // FUNCTION: SHH 0x1092c1c0 // FUNCTION: SHH 0x1092c1e0 // FUNCTION: SHH 0x1092c210
SCRIPT_SEQUENCE(seq_JDG_F_LookR_Var, char_script_Judge, "JDG_F_LookR_Var", sq_idx_JDG_F_LookR_Var) SCRIPT_SEQUENCE_INIT(seq_JDG_F_LookR_Var) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_LkR2"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_LookR_Var) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookR_Var, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookR_Var, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_LookR_Var, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_LookR_Var) short sq_idx_JDG_F_ShiftHeadShake; // FUNCTION: SHH 0x1092c240 // FUNCTION: SHH 0x1092c290 // FUNCTION: SHH 0x1092c320 // FUNCTION: SHH 0x1092c380 // FUNCTION: SHH 0x1092c3a0 // FUNCTION: SHH 0x1092c3d0
SCRIPT_SEQUENCE(seq_JDG_F_ShiftHeadShake, char_script_Judge, "JDG_F_ShiftHeadShake", sq_idx_JDG_F_ShiftHeadShake) SCRIPT_SEQUENCE_INIT(seq_JDG_F_ShiftHeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_ShiftHdShke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_ShiftHeadShake) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_ShiftHeadShake, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_ShiftHeadShake, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_ShiftHeadShake, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_ShiftHeadShake) short sq_idx_JDG_F_HeadNodDownUpOnce; // FUNCTION: SHH 0x1092c400 // FUNCTION: SHH 0x1092c450 // FUNCTION: SHH 0x1092c4e0 // FUNCTION: SHH 0x1092c540 // FUNCTION: SHH 0x1092c560 // FUNCTION: SHH 0x1092c590
SCRIPT_SEQUENCE(seq_JDG_F_HeadNodDownUpOnce, char_script_Judge, "JDG_F_HeadNodDownUpOnce", sq_idx_JDG_F_HeadNodDownUpOnce) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadNodDownUpOnce) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_SingHdNodDwnUp"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadNodDownUpOnce) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadNodDownUpOnce, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadNodDownUpOnce, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadNodDownUpOnce, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadNodDownUpOnce) short sq_idx_JDG_F_SlightHeadBobble; // FUNCTION: SHH 0x1092c5c0 // FUNCTION: SHH 0x1092c610 // FUNCTION: SHH 0x1092c6a0 // FUNCTION: SHH 0x1092c700 // FUNCTION: SHH 0x1092c720 // FUNCTION: SHH 0x1092c750
SCRIPT_SEQUENCE(seq_JDG_F_SlightHeadBobble, char_script_Judge, "JDG_F_SlightHeadBobble", sq_idx_JDG_F_SlightHeadBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_F_SlightHeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_SlightHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_SlightHeadBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_SlightHeadBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_SlightHeadBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_SlightHeadBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_SlightHeadBobble) // FUNCTION: SHH 0x1092c780 // FUNCTION: SHH 0x1092c7d0 // FUNCTION: SHH 0x1092c860 // FUNCTION: SHH 0x1092c8c0 // FUNCTION: SHH 0x1092c8e0 // FUNCTION: SHH 0x1092c910






















// Gestures of the Judge while she leans back, starting with a head bobble. Each clip plays once and returns to
// the leaning-back idle loop.
short sq_idx_JDG_B_HeadBobble;
SCRIPT_SEQUENCE(seq_JDG_B_HeadBobble, char_script_Judge, "JDG_B_HeadBobble", sq_idx_JDG_B_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_HdBble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HeadBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HeadBobble) short sq_idx_JDG_B_HeadBobbleVar; // FUNCTION: SHH 0x1092c940 // FUNCTION: SHH 0x1092c990 // FUNCTION: SHH 0x1092ca20 // FUNCTION: SHH 0x1092ca80 // FUNCTION: SHH 0x1092caa0 // FUNCTION: SHH 0x1092cad0
SCRIPT_SEQUENCE(seq_JDG_B_HeadBobbleVar, char_script_Judge, "JDG_B_HeadBobbleVar", sq_idx_JDG_B_HeadBobbleVar) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HeadBobbleVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_HdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HeadBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadBobbleVar, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadBobbleVar, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HeadBobbleVar, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HeadBobbleVar) short sq_idx_JDG_B_HeadNod; // FUNCTION: SHH 0x1092cb00 // FUNCTION: SHH 0x1092cb50 // FUNCTION: SHH 0x1092cbe0 // FUNCTION: SHH 0x1092cc40 // FUNCTION: SHH 0x1092cc60 // FUNCTION: SHH 0x1092cc90
SCRIPT_SEQUENCE(seq_JDG_B_HeadNod, char_script_Judge, "JDG_B_HeadNod", sq_idx_JDG_B_HeadNod) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HeadNod) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_HdNod"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HeadNod) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadNod, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadNod, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HeadNod, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HeadNod) short sq_idx_JDG_B_HeadShake; // FUNCTION: SHH 0x1092ccc0 // FUNCTION: SHH 0x1092cd10 // FUNCTION: SHH 0x1092cda0 // FUNCTION: SHH 0x1092ce00 // FUNCTION: SHH 0x1092ce20 // FUNCTION: SHH 0x1092ce50
SCRIPT_SEQUENCE(seq_JDG_B_HeadShake, char_script_Judge, "JDG_B_HeadShake", sq_idx_JDG_B_HeadShake) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_HdShke1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadShake, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadShake, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HeadShake, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HeadShake) short sq_idx_JDG_B_HeadShakeBobble; // FUNCTION: SHH 0x1092ce80 // FUNCTION: SHH 0x1092ced0 // FUNCTION: SHH 0x1092cf60 // FUNCTION: SHH 0x1092cfc0 // FUNCTION: SHH 0x1092cfe0 // FUNCTION: SHH 0x1092d010
SCRIPT_SEQUENCE(seq_JDG_B_HeadShakeBobble, char_script_Judge, "JDG_B_HeadShakeBobble", sq_idx_JDG_B_HeadShakeBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HeadShakeBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_HdShkeBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HeadShakeBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadShakeBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadShakeBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HeadShakeBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HeadShakeBobble) short sq_idx_JDG_B_HeadTiltBobble; // FUNCTION: SHH 0x1092d040 // FUNCTION: SHH 0x1092d090 // FUNCTION: SHH 0x1092d120 // FUNCTION: SHH 0x1092d180 // FUNCTION: SHH 0x1092d1a0 // FUNCTION: SHH 0x1092d1d0
SCRIPT_SEQUENCE(seq_JDG_B_HeadTiltBobble, char_script_Judge, "JDG_B_HeadTiltBobble", sq_idx_JDG_B_HeadTiltBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HeadTiltBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_HdTiltBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HeadTiltBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadTiltBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadTiltBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HeadTiltBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HeadTiltBobble) short sq_idx_JDG_B_HeadTiltHold; // FUNCTION: SHH 0x1092d200 // FUNCTION: SHH 0x1092d250 // FUNCTION: SHH 0x1092d2e0 // FUNCTION: SHH 0x1092d340 // FUNCTION: SHH 0x1092d360 // FUNCTION: SHH 0x1092d390
SCRIPT_SEQUENCE(seq_JDG_B_HeadTiltHold, char_script_Judge, "JDG_B_HeadTiltHold", sq_idx_JDG_B_HeadTiltHold) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HeadTiltHold) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_HdTiltHld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HeadTiltHold) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadTiltHold, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadTiltHold, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HeadTiltHold, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HeadTiltHold) short sq_idx_JDG_B_HeadTiltR; // FUNCTION: SHH 0x1092d3c0 // FUNCTION: SHH 0x1092d410 // FUNCTION: SHH 0x1092d4a0 // FUNCTION: SHH 0x1092d500 // FUNCTION: SHH 0x1092d520 // FUNCTION: SHH 0x1092d550
SCRIPT_SEQUENCE(seq_JDG_B_HeadTiltR, char_script_Judge, "JDG_B_HeadTiltR", sq_idx_JDG_B_HeadTiltR) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HeadTiltR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_HdTiltR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HeadTiltR) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadTiltR, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadTiltR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HeadTiltR, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HeadTiltR) short sq_idx_JDG_B_LeanBack; // FUNCTION: SHH 0x1092d580 // FUNCTION: SHH 0x1092d5d0 // FUNCTION: SHH 0x1092d660 // FUNCTION: SHH 0x1092d6c0 // FUNCTION: SHH 0x1092d6e0 // FUNCTION: SHH 0x1092d710
SCRIPT_SEQUENCE(seq_JDG_B_LeanBack, char_script_Judge, "JDG_B_LeanBack", sq_idx_JDG_B_LeanBack) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LeanBack) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LeanBck"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LeanBack) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LeanBack, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LeanBack, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LeanBack, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LeanBack) short sq_idx_JDG_B_HandRaiseL; // FUNCTION: SHH 0x1092d740 // FUNCTION: SHH 0x1092d790 // FUNCTION: SHH 0x1092d820 // FUNCTION: SHH 0x1092d880 // FUNCTION: SHH 0x1092d8a0 // FUNCTION: SHH 0x1092d8d0
SCRIPT_SEQUENCE(seq_JDG_B_HandRaiseL, char_script_Judge, "JDG_B_HandRaiseL", sq_idx_JDG_B_HandRaiseL) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HandRaiseL) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LHndRaise"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HandRaiseL) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HandRaiseL, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HandRaiseL, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HandRaiseL, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HandRaiseL) short sq_idx_JDB_B_HandRaiseL_HeadBobble; // FUNCTION: SHH 0x1092d900 // FUNCTION: SHH 0x1092d950 // FUNCTION: SHH 0x1092d9e0 // FUNCTION: SHH 0x1092da40 // FUNCTION: SHH 0x1092da60 // FUNCTION: SHH 0x1092da90
SCRIPT_SEQUENCE(seq_JDB_B_HandRaiseL_HeadBobble, char_script_Judge, "JDB_B_HandRaiseL_HeadBobble", sq_idx_JDB_B_HandRaiseL_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_JDB_B_HandRaiseL_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LHndRaiseHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDB_B_HandRaiseL_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_JDB_B_HandRaiseL_HeadBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDB_B_HandRaiseL_HeadBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDB_B_HandRaiseL_HeadBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDB_B_HandRaiseL_HeadBobble) short sq_idx_JDG_B_LookL; // FUNCTION: SHH 0x1092dac0 // FUNCTION: SHH 0x1092db10 // FUNCTION: SHH 0x1092dba0 // FUNCTION: SHH 0x1092dc00 // FUNCTION: SHH 0x1092dc20 // FUNCTION: SHH 0x1092dc50
SCRIPT_SEQUENCE(seq_JDG_B_LookL, char_script_Judge, "JDG_B_LookL", sq_idx_JDG_B_LookL) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookL) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkL1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookL) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookL, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookL) short sq_idx_JDG_B_LookL_Var; // FUNCTION: SHH 0x1092dc80 // FUNCTION: SHH 0x1092dcd0 // FUNCTION: SHH 0x1092dd60 // FUNCTION: SHH 0x1092ddc0 // FUNCTION: SHH 0x1092dde0 // FUNCTION: SHH 0x1092de10
SCRIPT_SEQUENCE(seq_JDG_B_LookL_Var, char_script_Judge, "JDG_B_LookL_Var", sq_idx_JDG_B_LookL_Var) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookL_Var) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookL_Var) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL_Var, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL_Var, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookL_Var, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookL_Var) short sq_idx_JDG_B_LookL_HeadBobble; // FUNCTION: SHH 0x1092de40 // FUNCTION: SHH 0x1092de90 // FUNCTION: SHH 0x1092df20 // FUNCTION: SHH 0x1092df80 // FUNCTION: SHH 0x1092dfa0 // FUNCTION: SHH 0x1092dfd0
SCRIPT_SEQUENCE(seq_JDG_B_LookL_HeadBobble, char_script_Judge, "JDG_B_LookL_HeadBobble", sq_idx_JDG_B_LookL_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookL_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkLHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookL_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL_HeadBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL_HeadBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookL_HeadBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookL_HeadBobble) short sq_idx_JDG_B_LookL_HeadBobbleShrug; // FUNCTION: SHH 0x1092e000 // FUNCTION: SHH 0x1092e050 // FUNCTION: SHH 0x1092e0e0 // FUNCTION: SHH 0x1092e140 // FUNCTION: SHH 0x1092e160 // FUNCTION: SHH 0x1092e190
SCRIPT_SEQUENCE(seq_JDG_B_LookL_HeadBobbleShrug, char_script_Judge, "JDG_B_LookL_HeadBobbleShrug", sq_idx_JDG_B_LookL_HeadBobbleShrug) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookL_HeadBobbleShrug) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkLHdBbleShrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookL_HeadBobbleShrug) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL_HeadBobbleShrug, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL_HeadBobbleShrug, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookL_HeadBobbleShrug, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookL_HeadBobbleShrug) short sq_idx_JDG_B_LookL_HeadShake; // FUNCTION: SHH 0x1092e1c0 // FUNCTION: SHH 0x1092e210 // FUNCTION: SHH 0x1092e2a0 // FUNCTION: SHH 0x1092e300 // FUNCTION: SHH 0x1092e320 // FUNCTION: SHH 0x1092e350
SCRIPT_SEQUENCE(seq_JDG_B_LookL_HeadShake, char_script_Judge, "JDG_B_LookL_HeadShake", sq_idx_JDG_B_LookL_HeadShake) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookL_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkLHdShke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookL_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL_HeadShake, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL_HeadShake, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookL_HeadShake, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookL_HeadShake) short sq_idx_JDG_B_LookR; // FUNCTION: SHH 0x1092e380 // FUNCTION: SHH 0x1092e3d0 // FUNCTION: SHH 0x1092e460 // FUNCTION: SHH 0x1092e4c0 // FUNCTION: SHH 0x1092e4e0 // FUNCTION: SHH 0x1092e510
SCRIPT_SEQUENCE(seq_JDG_B_LookR, char_script_Judge, "JDG_B_LookR", sq_idx_JDG_B_LookR) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkR1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookR) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookR, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookR, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookR) short sq_idx_JDG_B_LookR_Var; // FUNCTION: SHH 0x1092e540 // FUNCTION: SHH 0x1092e590 // FUNCTION: SHH 0x1092e620 // FUNCTION: SHH 0x1092e680 // FUNCTION: SHH 0x1092e6a0 // FUNCTION: SHH 0x1092e6d0
SCRIPT_SEQUENCE(seq_JDG_B_LookR_Var, char_script_Judge, "JDG_B_LookR_Var", sq_idx_JDG_B_LookR_Var) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookR_Var) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkR2"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookR_Var) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookR_Var, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookR_Var, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookR_Var, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookR_Var) short sq_idx_JDG_B_LookR_Var2; // FUNCTION: SHH 0x1092e700 // FUNCTION: SHH 0x1092e750 // FUNCTION: SHH 0x1092e7e0 // FUNCTION: SHH 0x1092e840 // FUNCTION: SHH 0x1092e860 // FUNCTION: SHH 0x1092e890
SCRIPT_SEQUENCE(seq_JDG_B_LookR_Var2, char_script_Judge, "JDG_B_LookR_Var2", sq_idx_JDG_B_LookR_Var2) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookR_Var2) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookR_Var2) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookR_Var2, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookR_Var2, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookR_Var2, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookR_Var2) short sq_idx_JDG_B_LookUpR; // FUNCTION: SHH 0x1092e8c0 // FUNCTION: SHH 0x1092e910 // FUNCTION: SHH 0x1092e9a0 // FUNCTION: SHH 0x1092ea00 // FUNCTION: SHH 0x1092ea20 // FUNCTION: SHH 0x1092ea50
SCRIPT_SEQUENCE(seq_JDG_B_LookUpR, char_script_Judge, "JDG_B_LookUpR", sq_idx_JDG_B_LookUpR) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookUpR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkUR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookUpR) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookUpR, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookUpR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookUpR, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookUpR) short sq_idx_JDG_B_Medium_HeadShake; // FUNCTION: SHH 0x1092ea80 // FUNCTION: SHH 0x1092ead0 // FUNCTION: SHH 0x1092eb60 // FUNCTION: SHH 0x1092ebc0 // FUNCTION: SHH 0x1092ebe0 // FUNCTION: SHH 0x1092ec10
SCRIPT_SEQUENCE(seq_JDG_B_Medium_HeadShake, char_script_Judge, "JDG_B_Medium_HeadShake", sq_idx_JDG_B_Medium_HeadShake) SCRIPT_SEQUENCE_INIT(seq_JDG_B_Medium_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_Medm_HdShke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_Medium_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_Medium_HeadShake, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_Medium_HeadShake, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_Medium_HeadShake, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_Medium_HeadShake) short sq_idx_JDG_B_Reposition; // FUNCTION: SHH 0x1092ec40 // FUNCTION: SHH 0x1092ec90 // FUNCTION: SHH 0x1092ed20 // FUNCTION: SHH 0x1092ed80 // FUNCTION: SHH 0x1092eda0 // FUNCTION: SHH 0x1092edd0
SCRIPT_SEQUENCE(seq_JDG_B_Reposition, char_script_Judge, "JDG_B_Reposition", sq_idx_JDG_B_Reposition) SCRIPT_SEQUENCE_INIT(seq_JDG_B_Reposition) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_Repose"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_Reposition) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_Reposition, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_Reposition, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_Reposition, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_Reposition) short sq_idx_JDG_B_HandUpR; // FUNCTION: SHH 0x1092ee00 // FUNCTION: SHH 0x1092ee50 // FUNCTION: SHH 0x1092eee0 // FUNCTION: SHH 0x1092ef40 // FUNCTION: SHH 0x1092ef60 // FUNCTION: SHH 0x1092ef90
SCRIPT_SEQUENCE(seq_JDG_B_HandUpR, char_script_Judge, "JDG_B_HandUpR", sq_idx_JDG_B_HandUpR) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HandUpR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_RHndUp1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HandUpR) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HandUpR, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HandUpR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HandUpR, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HandUpR) short sq_idx_JDG_B_HandUpR_Var; // FUNCTION: SHH 0x1092efc0 // FUNCTION: SHH 0x1092f010 // FUNCTION: SHH 0x1092f0a0 // FUNCTION: SHH 0x1092f100 // FUNCTION: SHH 0x1092f120 // FUNCTION: SHH 0x1092f150
SCRIPT_SEQUENCE(seq_JDG_B_HandUpR_Var, char_script_Judge, "JDG_B_HandUpR_Var", sq_idx_JDG_B_HandUpR_Var) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HandUpR_Var) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_RHndUp"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HandUpR_Var) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HandUpR_Var, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HandUpR_Var, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HandUpR_Var, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HandUpR_Var) short sq_idx_JDG_B_ShiftHeadShake; // FUNCTION: SHH 0x1092f180 // FUNCTION: SHH 0x1092f1d0 // FUNCTION: SHH 0x1092f260 // FUNCTION: SHH 0x1092f2c0 // FUNCTION: SHH 0x1092f2e0 // FUNCTION: SHH 0x1092f310
SCRIPT_SEQUENCE(seq_JDG_B_ShiftHeadShake, char_script_Judge, "JDG_B_ShiftHeadShake", sq_idx_JDG_B_ShiftHeadShake) SCRIPT_SEQUENCE_INIT(seq_JDG_B_ShiftHeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_ShiftHdShke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_ShiftHeadShake) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_ShiftHeadShake, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_ShiftHeadShake, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_ShiftHeadShake, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_ShiftHeadShake) short sq_idx_JDG_B_NodDownUpOnce; // FUNCTION: SHH 0x1092f340 // FUNCTION: SHH 0x1092f390 // FUNCTION: SHH 0x1092f420 // FUNCTION: SHH 0x1092f480 // FUNCTION: SHH 0x1092f4a0 // FUNCTION: SHH 0x1092f4d0
SCRIPT_SEQUENCE(seq_JDG_B_NodDownUpOnce, char_script_Judge, "JDG_B_NodDownUpOnce", sq_idx_JDG_B_NodDownUpOnce) SCRIPT_SEQUENCE_INIT(seq_JDG_B_NodDownUpOnce) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_SingHdNodDwnUp1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_NodDownUpOnce) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_NodDownUpOnce, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_NodDownUpOnce, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_NodDownUpOnce, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_NodDownUpOnce) short sq_idx_JDG_B_SlightHeadBobble; // FUNCTION: SHH 0x1092f500 // FUNCTION: SHH 0x1092f550 // FUNCTION: SHH 0x1092f5e0 // FUNCTION: SHH 0x1092f640 // FUNCTION: SHH 0x1092f660 // FUNCTION: SHH 0x1092f690
SCRIPT_SEQUENCE(seq_JDG_B_SlightHeadBobble, char_script_Judge, "JDG_B_SlightHeadBobble", sq_idx_JDG_B_SlightHeadBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_B_SlightHeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_SlightHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_SlightHeadBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_SlightHeadBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_SlightHeadBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_SlightHeadBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_SlightHeadBobble) // FUNCTION: SHH 0x1092f6c0 // FUNCTION: SHH 0x1092f710 // FUNCTION: SHH 0x1092f7a0 // FUNCTION: SHH 0x1092f800 // FUNCTION: SHH 0x1092f820 // FUNCTION: SHH 0x1092f850

// The Judge moves her chair and returns to the leaning-back idle loop. The interactive mesh plays its part
// backward.
short sq_idx_JDG_B_ChairReposition;
SCRIPT_SEQUENCE(seq_JDG_B_ChairReposition, char_script_Judge, "JDG_B_ChairReposition", sq_idx_JDG_B_ChairReposition) // FUNCTION: SHH 0x1092f880

SCRIPT_SEQUENCE_INIT(seq_JDG_B_ChairReposition) // FUNCTION: SHH 0x1092f8d0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_BLn_ChairRepose";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_ChairReposition) // FUNCTION: SHH 0x1092f950

	SCRIPT_SEQUENCE_EVENT(seq_JDG_B_ChairReposition, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x1092fa90
	SCRIPT_SEQUENCE_EVENT(seq_JDG_B_ChairReposition, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) // FUNCTION: SHH 0x1092fab0


	SCRIPT_SEQUENCE_EVENT(seq_JDG_B_ChairReposition, char_script_Judge, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x1092fae0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_B_ChairReposition, char_script_Judge, TFrameRangeCondition condition(1, 1, 0),
		c.IMS_MeshAnimation("cdb_bln_chairrepose", true, 0, -1, -1, 1.0f, 0.0f, true, false);) // FUNCTION: SHH 0x1092fb00
	SCRIPT_SEQUENCE_EVENT(seq_JDG_B_ChairReposition, char_script_Judge, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x1092fb40
SCRIPT_SEQUENCE_TICK(seq_JDG_B_ChairReposition, char_script_Judge) // FUNCTION: SHH 0x1092fb60

SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_ChairReposition)
