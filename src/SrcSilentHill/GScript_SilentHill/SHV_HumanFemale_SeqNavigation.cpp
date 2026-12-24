// SHV_HumanFemale_SeqNavigation.cpp
#include "SHV_HumanCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"





// Standing idle of the female characters (Elle, Lillian, the Judge), looped until something else takes over.
short sq_idx_Female_Idle;
SCRIPT_SEQUENCE(seq_Female_Idle, char_script_Human, "Female_Idle", sq_idx_Female_Idle) // FUNCTION: SHH 0x10b87f30

SCRIPT_SEQUENCE_INIT(seq_Female_Idle) // FUNCTION: SHH 0x10b87f80
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ELL_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Female_Idle) // FUNCTION: SHH 0x10b87fb0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b88030
	SCRIPT_SEQUENCE_EVENT(seq_Female_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b88050
SCRIPT_SEQUENCE_TICK(seq_Female_Idle, char_script_Human) // FUNCTION: SHH 0x10b88070

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Idle)

// The female look-around idle. It plays the normal idle clip once, at a random 0.5 to 0.8 of normal speed and
// with bIdle_ForceLook on, then returns to the character's idle.
short sq_idx_Female_Look;
SCRIPT_SEQUENCE(seq_Female_Look, char_script_Human, "Female_Look", sq_idx_Female_Look) // FUNCTION: SHH 0x10b880a0

SCRIPT_SEQUENCE_INIT(seq_Female_Look) // FUNCTION: SHH 0x10b880f0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ELL_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Female_Look) // FUNCTION: SHH 0x10b88120
	SCRIPT_SEQUENCE_EVENT(seq_Female_Look, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Female_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdle_ForceLook = true; c.Anim_SetSpeed((float)c.giRandom(0, 3) * 0.1f + 0.5, 0);) SCRIPT_SEQUENCE_EVENT(seq_Female_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdle_ForceLook = false;) SCRIPT_SEQUENCE_EVENT(seq_Female_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b88200 // FUNCTION: SHH 0x10b88220 // FUNCTION: SHH 0x10b88280 // FUNCTION: SHH 0x10b882a0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Look, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b882d0
SCRIPT_SEQUENCE_TICK(seq_Female_Look, char_script_Human) // FUNCTION: SHH 0x10b882f0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Look)


// Female forward movement: blends five walk clips with five run clips, for all directions. Uses the forward
// diagonals; NavB is its counterpart.
short sq_idx_Female_Omni_NavF;
SCRIPT_SEQUENCE(seq_Female_Omni_NavF, char_script_Human, "Female_Omni_NavF", sq_idx_Female_Omni_NavF) // FUNCTION: SHH 0x10b88320

SCRIPT_SEQUENCE_INIT(seq_Female_Omni_NavF) // FUNCTION: SHH 0x10b88370
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_WalkF, ELL_WalkFR, ELL_WalkB, ELL_WalkFL, ELL_Idle, \t\t\t\t\t\t\t\t\tELL_RunF, ELL_RunFR, ELL_RunB, ELL_RunFL, ELL_Idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Female_Omni_NavF) // FUNCTION: SHH 0x10b88420
	SCRIPT_SEQUENCE_EVENT(seq_Female_Omni_NavF, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b884a0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Omni_NavF, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b884c0
SCRIPT_SEQUENCE_TICK(seq_Female_Omni_NavF, char_script_Human) // FUNCTION: SHH 0x10b884e0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Omni_NavF)


// Female backward movement: the same blend of walk and run clips as NavF, but with the backward diagonals.
short sq_idx_Female_Omni_NavB;
SCRIPT_SEQUENCE(seq_Female_Omni_NavB, char_script_Human, "Female_Omni_NavB", sq_idx_Female_Omni_NavB) // FUNCTION: SHH 0x10b88510

SCRIPT_SEQUENCE_INIT(seq_Female_Omni_NavB) // FUNCTION: SHH 0x10b88560
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_WalkF, ELL_WalkBR, ELL_WalkB, ELL_WalkBL, ELL_Idle, \t\t\t\t\t\t\t\t\tELL_RunF, ELL_RunBR, ELL_RunB, ELL_RunBL, ELL_Idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Female_Omni_NavB) // FUNCTION: SHH 0x10b88610
	SCRIPT_SEQUENCE_EVENT(seq_Female_Omni_NavB, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b88690
	SCRIPT_SEQUENCE_EVENT(seq_Female_Omni_NavB, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b886b0
SCRIPT_SEQUENCE_TICK(seq_Female_Omni_NavB, char_script_Human) // FUNCTION: SHH 0x10b886d0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Omni_NavB)



// Elle turns left on the spot, in a loop. The animation does not move her from her place, only turns the body.
short sq_idx_Female_TurnL;
SCRIPT_SEQUENCE(seq_Female_TurnL, char_script_Human, "Female_TurnL", sq_idx_Female_TurnL) // FUNCTION: SHH 0x10b88700

SCRIPT_SEQUENCE_INIT(seq_Female_TurnL) // FUNCTION: SHH 0x10b88750
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_TurnL_inplace";


SCRIPT_SEQUENCE_EVENTS(seq_Female_TurnL) // FUNCTION: SHH 0x10b887f0
	SCRIPT_SEQUENCE_EVENT(seq_Female_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b888b0
	SCRIPT_SEQUENCE_EVENT(seq_Female_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b888d0


	SCRIPT_SEQUENCE_EVENT(seq_Female_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b88900


	SCRIPT_SEQUENCE_EVENT(seq_Female_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b88930
SCRIPT_SEQUENCE_TICK(seq_Female_TurnL, char_script_Human) // FUNCTION: SHH 0x10b88950

SCRIPT_SEQUENCE_INSTANCE(seq_Female_TurnL)


// Elle turns right on the spot, in a loop. The animation does not move her from her place, only turns the body.
short sq_idx_Female_TurnR;
SCRIPT_SEQUENCE(seq_Female_TurnR, char_script_Human, "Female_TurnR", sq_idx_Female_TurnR) // FUNCTION: SHH 0x10b88980

SCRIPT_SEQUENCE_INIT(seq_Female_TurnR) // FUNCTION: SHH 0x10b889d0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_TurnR_inplace";


SCRIPT_SEQUENCE_EVENTS(seq_Female_TurnR) // FUNCTION: SHH 0x10b88a70
	SCRIPT_SEQUENCE_EVENT(seq_Female_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b88b30
	SCRIPT_SEQUENCE_EVENT(seq_Female_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b88b50


	SCRIPT_SEQUENCE_EVENT(seq_Female_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b88b80


	SCRIPT_SEQUENCE_EVENT(seq_Female_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b88bb0
SCRIPT_SEQUENCE_TICK(seq_Female_TurnR, char_script_Human) // FUNCTION: SHH 0x10b88bd0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_TurnR)





// Death of a standing female character: she falls on her face (Elle's clip for a heavy hit) and stays frozen on
// the last frame. The normal death animation is switched off meanwhile.
short sq_idx_Female_Death;
SCRIPT_SEQUENCE(seq_Female_Death, char_script_Human, "Female_Death", sq_idx_Female_Death) // FUNCTION: SHH 0x10b88c00

SCRIPT_SEQUENCE_INIT(seq_Female_Death) // FUNCTION: SHH 0x10b88c50
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighFL";


SCRIPT_SEQUENCE_EVENTS(seq_Female_Death) // FUNCTION: SHH 0x10b88cf0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Death, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b88df0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10b88e10
	SCRIPT_SEQUENCE_EVENT(seq_Female_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10b88e30
	SCRIPT_SEQUENCE_EVENT(seq_Female_Death, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b88e50
	SCRIPT_SEQUENCE_EVENT(seq_Female_Death, char_script_Human, TFrameRangeCondition condition(-1, -1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10b88e70

SCRIPT_SEQUENCE_TICK(seq_Female_Death, char_script_Human) // FUNCTION: SHH 0x10b88ea0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Death)



// Cinematic gesture: Elle calls for help, then returns to normal behavior.
short sq_idx_Female_Cine_Gesture_Help;
SCRIPT_SEQUENCE(seq_Female_Cine_Gesture_Help, char_script_Human, "Female_Cine_Gesture_Help", sq_idx_Female_Cine_Gesture_Help) // FUNCTION: SHH 0x10b88ed0

SCRIPT_SEQUENCE_INIT(seq_Female_Cine_Gesture_Help) // FUNCTION: SHH 0x10b88f20
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Guesture_Help";


SCRIPT_SEQUENCE_EVENTS(seq_Female_Cine_Gesture_Help) // FUNCTION: SHH 0x10b88fa0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Gesture_Help, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b89040
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Gesture_Help, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b89060


	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Gesture_Help, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b89090
SCRIPT_SEQUENCE_TICK(seq_Female_Cine_Gesture_Help, char_script_Human) // FUNCTION: SHH 0x10b890b0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Cine_Gesture_Help)


// Cinematic gesture: Elle points at something, then returns to normal behavior.
short sq_idx_Female_Cine_Gesture_Point;
SCRIPT_SEQUENCE(seq_Female_Cine_Gesture_Point, char_script_Human, "Female_Cine_Gesture_Point", sq_idx_Female_Cine_Gesture_Point) // FUNCTION: SHH 0x10b890e0

SCRIPT_SEQUENCE_INIT(seq_Female_Cine_Gesture_Point) // FUNCTION: SHH 0x10b89130
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Guesture_Point";


SCRIPT_SEQUENCE_EVENTS(seq_Female_Cine_Gesture_Point) // FUNCTION: SHH 0x10b891b0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Gesture_Point, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b89250
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Gesture_Point, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b89270


	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Gesture_Point, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b892a0
SCRIPT_SEQUENCE_TICK(seq_Female_Cine_Gesture_Point, char_script_Human) // FUNCTION: SHH 0x10b892c0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Cine_Gesture_Point)


// Elle cowers down in fear and goes on to the cower loop. The AI plays it at the start of its flee-to-region
// action.
short sq_idx_Female_Cine_Cower_In;
SCRIPT_SEQUENCE(seq_Female_Cine_Cower_In, char_script_Human, "Female_Cine_Cower_In", sq_idx_Female_Cine_Cower_In) // FUNCTION: SHH 0x10b892f0

SCRIPT_SEQUENCE_INIT(seq_Female_Cine_Cower_In) // FUNCTION: SHH 0x10b89340
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Cower_In";


SCRIPT_SEQUENCE_EVENTS(seq_Female_Cine_Cower_In) // FUNCTION: SHH 0x10b893c0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Cower_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b89460
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Cower_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Female_Cine_Cower_Loop, 0, 0, false);) // FUNCTION: SHH 0x10b89480


	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Cower_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b894b0
SCRIPT_SEQUENCE_TICK(seq_Female_Cine_Cower_In, char_script_Human) // FUNCTION: SHH 0x10b894d0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Cine_Cower_In)

// Elle stays cowering, in a loop. Nothing in the sequence itself ends it; the AI plays the cower-out clip when
// its flee-to-region action ends.
short sq_idx_Female_Cine_Cower_Loop;
SCRIPT_SEQUENCE(seq_Female_Cine_Cower_Loop, char_script_Human, "Female_Cine_Cower_Loop", sq_idx_Female_Cine_Cower_Loop) // FUNCTION: SHH 0x10b89500

SCRIPT_SEQUENCE_INIT(seq_Female_Cine_Cower_Loop) // FUNCTION: SHH 0x10b89550
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Cower_Idle";


SCRIPT_SEQUENCE_EVENTS(seq_Female_Cine_Cower_Loop) // FUNCTION: SHH 0x10b895e0



	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Cower_Loop, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b89660
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Cower_Loop, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b89680
SCRIPT_SEQUENCE_TICK(seq_Female_Cine_Cower_Loop, char_script_Human) // FUNCTION: SHH 0x10b896a0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Cine_Cower_Loop)


// Elle gets up from cowering, then returns to normal behavior.
short sq_idx_Female_Cine_Cower_Out;
SCRIPT_SEQUENCE(seq_Female_Cine_Cower_Out, char_script_Human, "Female_Cine_Cower_Out", sq_idx_Female_Cine_Cower_Out) // FUNCTION: SHH 0x10b896d0

SCRIPT_SEQUENCE_INIT(seq_Female_Cine_Cower_Out) // FUNCTION: SHH 0x10b89720
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Cower_Out";


SCRIPT_SEQUENCE_EVENTS(seq_Female_Cine_Cower_Out) // FUNCTION: SHH 0x10b897a0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Cower_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b89840
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Cower_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b89860


	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Cower_Out, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b89890
SCRIPT_SEQUENCE_TICK(seq_Female_Cine_Cower_Out, char_script_Human) // FUNCTION: SHH 0x10b898b0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Cine_Cower_Out)
















// Elle ducks with her help gesture, slowed down in the middle. She counts as vulnerable meanwhile. One time in
// three she goes on to an angry pointing gesture (Female_Point), otherwise back to normal behavior.
short sq_idx_Female_Duck;
SCRIPT_SEQUENCE(seq_Female_Duck, char_script_Human, "Female_Duck", sq_idx_Female_Duck) // FUNCTION: SHH 0x10b898e0

SCRIPT_SEQUENCE_INIT(seq_Female_Duck) // FUNCTION: SHH 0x10b89930
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_vulnerable);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_Guesture_Help";


SCRIPT_SEQUENCE_EVENTS(seq_Female_Duck) // FUNCTION: SHH 0x10b899c0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Duck, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b89ba0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!c.giRandom(0, 2)) { c.Blend(sq_idx_Female_Point, 0, 0, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b89bc0





	SCRIPT_SEQUENCE_EVENT(seq_Female_Duck, char_script_Human, TFrameRangeCondition condition(28, 58, -1), ) // FUNCTION: SHH 0x10b89c10
	SCRIPT_SEQUENCE_EVENT(seq_Female_Duck, char_script_Human, TFrameRangeCondition condition(59, 89, -1), c.Anim_SetSpeed(0.4f, 0);) // FUNCTION: SHH 0x10b89c30

	SCRIPT_SEQUENCE_EVENT(seq_Female_Duck, char_script_Human, TFrameRangeCondition condition(90, 100, -1), c.Anim_SetSpeed(0.6f, 0);) // FUNCTION: SHH 0x10b89c60

	SCRIPT_SEQUENCE_EVENT(seq_Female_Duck, char_script_Human, TFrameRangeCondition condition(101, 101, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b89c90

	SCRIPT_SEQUENCE_EVENT(seq_Female_Duck, char_script_Human, TFrameRangeCondition condition(102, -1, -1), ) // FUNCTION: SHH 0x10b89cc0
SCRIPT_SEQUENCE_TICK(seq_Female_Duck, char_script_Human) // FUNCTION: SHH 0x10b89ce0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Duck)


// Elle points angrily, with one of three angry voice lines picked at random, then returns to normal behavior.
short sq_idx_Female_Point;
SCRIPT_SEQUENCE(seq_Female_Point, char_script_Human, "Female_Point", sq_idx_Female_Point) // FUNCTION: SHH 0x10b89d10

SCRIPT_SEQUENCE_INIT(seq_Female_Point) // FUNCTION: SHH 0x10b89d60
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_Guesture_Point";


SCRIPT_SEQUENCE_EVENTS(seq_Female_Point) // FUNCTION: SHH 0x10b89de0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Point, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b89ea0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Point, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), int iSoundChoice = c.giRandom(1, 3); switch (iSoundChoice) { case 1: c.SoundPlay(c.sfxElleAngry01, 1.0f); break; case 2: c.SoundPlay(c.sfxElleAngry02, 1.0f); break; case 3: c.SoundPlay(c.sfxElleAngry03, 1.0f); break; }) // FUNCTION: SHH 0x10b89ec0

	SCRIPT_SEQUENCE_EVENT(seq_Female_Point, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b89f50


	SCRIPT_SEQUENCE_EVENT(seq_Female_Point, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b89f80
SCRIPT_SEQUENCE_TICK(seq_Female_Point, char_script_Human) // FUNCTION: SHH 0x10b89fa0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Point)
