// SHV_Asphyxia_SeqReaction.cpp
#include "SHV_AsphyxiaCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"





// Light reaction to a hit from the front, which takes one off the count of dodged slashes. In the scream stage
// it leads to the coughing taunt; in the melee stage to a pause while that count is above zero, and otherwise
// to the second taunt.
short sq_idx_Asph_R1_Front;
SCRIPT_SEQUENCE(seq_Asph_R1_Front, char_script_Asphyxia, "Asph_R1_Front", sq_idx_Asph_R1_Front) // FUNCTION: SHH 0x10a85410

SCRIPT_SEQUENCE_INIT(seq_Asph_R1_Front) // FUNCTION: SHH 0x10a85460
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_R1_Front";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_R1_Front) // FUNCTION: SHH 0x10a854a0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Front, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a85560
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Front, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iSuccessfulDodges = c.iSuccessfulDodges - 1;) // FUNCTION: SHH 0x10a85580


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Front, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bStageScream) { c.Blend(sq_idx_Asph_Taunt, 0, 10, false); } else { if (c.iSuccessfulDodges > 0) { c.Blend(sq_idx_Asph_Idle_Forced, 0, 10, false); } else { if (c.bStageMelee) { c.Blend(sq_idx_Asph_Taunt2, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); } } }) // FUNCTION: SHH 0x10a855b0

















	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Front, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a85640
SCRIPT_SEQUENCE_TICK(seq_Asph_R1_Front, char_script_Asphyxia) // FUNCTION: SHH 0x10a85660

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R1_Front)


// Heavier reaction to a hit from the front, with the same follow-ups as the light one.
short sq_idx_Asph_R2_Front;
SCRIPT_SEQUENCE(seq_Asph_R2_Front, char_script_Asphyxia, "Asph_R2_Front", sq_idx_Asph_R2_Front) // FUNCTION: SHH 0x10a85690

SCRIPT_SEQUENCE_INIT(seq_Asph_R2_Front) // FUNCTION: SHH 0x10a856e0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_R2_Front";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_R2_Front) // FUNCTION: SHH 0x10a85720

	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Front, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a857e0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Front, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iSuccessfulDodges = c.iSuccessfulDodges - 1;) // FUNCTION: SHH 0x10a85800


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Front, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bStageScream) { c.Blend(sq_idx_Asph_Taunt, 0, 10, false); } else { if (c.iSuccessfulDodges > 0) { c.Blend(sq_idx_Asph_Idle_Forced, 0, 10, false); } else { if (c.bStageMelee) { c.Blend(sq_idx_Asph_Taunt2, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); } } }) // FUNCTION: SHH 0x10a85830

















	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Front, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a858c0
SCRIPT_SEQUENCE_TICK(seq_Asph_R2_Front, char_script_Asphyxia) // FUNCTION: SHH 0x10a858e0

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R2_Front)


// Light reaction to a hit from the left, with the same follow-ups as the one from the front.
short sq_idx_Asph_R1_Left;
SCRIPT_SEQUENCE(seq_Asph_R1_Left, char_script_Asphyxia, "Asph_R1_Left", sq_idx_Asph_R1_Left) // FUNCTION: SHH 0x10a85910

SCRIPT_SEQUENCE_INIT(seq_Asph_R1_Left) // FUNCTION: SHH 0x10a85960
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_R1_Left";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_R1_Left) // FUNCTION: SHH 0x10a859a0

	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Left, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a85a60
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Left, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iSuccessfulDodges = c.iSuccessfulDodges - 1;) // FUNCTION: SHH 0x10a85a80


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Left, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bStageScream) { c.Blend(sq_idx_Asph_Taunt, 0, 10, false); } else { if (c.iSuccessfulDodges > 0) { c.Blend(sq_idx_Asph_Idle_Forced, 0, 10, false); } else { if (c.bStageMelee) { c.Blend(sq_idx_Asph_Taunt2, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); } } }) // FUNCTION: SHH 0x10a85ab0

















	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Left, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a85b40
SCRIPT_SEQUENCE_TICK(seq_Asph_R1_Left, char_script_Asphyxia) // FUNCTION: SHH 0x10a85b60

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R1_Left)


// Light reaction to a hit from the right, with the same follow-ups as the one from the front.
short sq_idx_Asph_R1_Right;
SCRIPT_SEQUENCE(seq_Asph_R1_Right, char_script_Asphyxia, "Asph_R1_Right", sq_idx_Asph_R1_Right) // FUNCTION: SHH 0x10a85b90

SCRIPT_SEQUENCE_INIT(seq_Asph_R1_Right) // FUNCTION: SHH 0x10a85be0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_R1_Right";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_R1_Right) // FUNCTION: SHH 0x10a85c20

	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Right, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a85ce0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Right, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iSuccessfulDodges = c.iSuccessfulDodges - 1;) // FUNCTION: SHH 0x10a85d00


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Right, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bStageScream) { c.Blend(sq_idx_Asph_Taunt, 0, 10, false); } else { if (c.iSuccessfulDodges > 0) { c.Blend(sq_idx_Asph_Idle_Forced, 0, 10, false); } else { if (c.bStageMelee) { c.Blend(sq_idx_Asph_Taunt2, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); } } }) // FUNCTION: SHH 0x10a85d30

















	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Right, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a85dc0
SCRIPT_SEQUENCE_TICK(seq_Asph_R1_Right, char_script_Asphyxia) // FUNCTION: SHH 0x10a85de0

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R1_Right)







// Heavy reaction to a hit on the tail, which drops the Asphyxia into the stun loop. Counts toward the tail hits
// that allow the player to finish it. Immune to attacks up to power level 5 meanwhile.
short sq_idx_Asph_R2_Tail;
SCRIPT_SEQUENCE(seq_Asph_R2_Tail, char_script_Asphyxia, "Asph_R2_Tail", sq_idx_Asph_R2_Tail) // FUNCTION: SHH 0x10a85e10

SCRIPT_SEQUENCE_INIT(seq_Asph_R2_Tail) // FUNCTION: SHH 0x10a85e60
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_R2_Tail";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_R2_Tail) // FUNCTION: SHH 0x10a85ea0

	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Tail, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a85f80
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Tail, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.hitsToTail = c.hitsToTail + 1; c.Immunity(5, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a85fa0



	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Tail, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Asph_Stunned_Loop, 0, 0, false);) // FUNCTION: SHH 0x10a85ff0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Tail, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a86020



	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Tail, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a86040
SCRIPT_SEQUENCE_TICK(seq_Asph_R2_Tail, char_script_Asphyxia) // FUNCTION: SHH 0x10a86060









SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R2_Tail)


// Light reaction to a hit on the tail. Counts as a tail hit but leads to the second taunt instead of the stun.
short sq_idx_Asph_R1_Tail;
SCRIPT_SEQUENCE(seq_Asph_R1_Tail, char_script_Asphyxia, "Asph_R1_Tail", sq_idx_Asph_R1_Tail) // FUNCTION: SHH 0x10a86090

SCRIPT_SEQUENCE_INIT(seq_Asph_R1_Tail) // FUNCTION: SHH 0x10a860e0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_R1_Tail";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_R1_Tail) // FUNCTION: SHH 0x10a86120

	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Tail, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a861e0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Tail, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.hitsToTail = c.hitsToTail + 1;) // FUNCTION: SHH 0x10a86200


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Tail, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Asph_Taunt2, 20, 20, false);) // FUNCTION: SHH 0x10a86230



	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Tail, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a86260
SCRIPT_SEQUENCE_TICK(seq_Asph_R1_Tail, char_script_Asphyxia) // FUNCTION: SHH 0x10a86280









SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R1_Tail)

// Stun of about 400 ticks. Low health, 5 tail hits or 6 face hits let a target within 200 units finish it.
short sq_idx_Asph_Stunned_Loop;
SCRIPT_SEQUENCE(seq_Asph_Stunned_Loop, char_script_Asphyxia, "Asph_Stunned_Loop", sq_idx_Asph_Stunned_Loop) // FUNCTION: SHH 0x10a862b0

SCRIPT_SEQUENCE_INIT(seq_Asph_Stunned_Loop) // FUNCTION: SHH 0x10a86300
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_vulnerable);
	m_animName = "Asph_Stunned";
	m_speed = 1.0f;




SCRIPT_SEQUENCE_EVENTS(seq_Asph_Stunned_Loop) // FUNCTION: SHH 0x10a86350
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Stunned_Loop, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a864b0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Stunned_Loop, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; c.bFinishAsphyxia = false;) // FUNCTION: SHH 0x10a864d0




	SCRIPT_SEQUENCE_EVENT(seq_Asph_Stunned_Loop, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bFinishAsphyxia = false; c.Hud_UntriggerStrugglePrompt(); c.CurSequence_SetCategory(_sqcat_stunned, false, -1);) // FUNCTION: SHH 0x10a86510






	SCRIPT_SEQUENCE_EVENT(seq_Asph_Stunned_Loop, char_script_Asphyxia, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a86550
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Stunned_Loop, char_script_Asphyxia, TFrameRangeCondition condition(5, 5, 0), ) // FUNCTION: SHH 0x10a86570
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Stunned_Loop, char_script_Asphyxia, TFrameRangeCondition condition(6, -1, -1), ) // FUNCTION: SHH 0x10a86590
SCRIPT_SEQUENCE_TICK(seq_Asph_Stunned_Loop, char_script_Asphyxia) // FUNCTION: SHH 0x10a865b0
	if ((c.hitsToTail > 4 || c.Health_Critical() || c.iTotalFaceHits >= 6) && c.Target_Distance(-1, 0.0f, 0.0f, 0.0f) <= 200.0f) { c.Hud_TriggerStrugglePrompt(4); c.bFinishAsphyxia = true; } else { c.Hud_UntriggerStrugglePrompt(); c.bFinishAsphyxia = false; } c.tTicksSpentInSeq++; if ((c.tTicksSpentInSeq > 400)) { c.Blend(sq_idx_Asph_Taunt2, 20, 20, false); }


















SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Stunned_Loop)

// Flinch from a hit to the face during the stun. Every third one ends the stun with the second taunt.
short sq_idx_Asph_R1_Face;
SCRIPT_SEQUENCE(seq_Asph_R1_Face, char_script_Asphyxia, "Asph_R1_Face", sq_idx_Asph_R1_Face) // FUNCTION: SHH 0x10a86690

SCRIPT_SEQUENCE_INIT(seq_Asph_R1_Face) // FUNCTION: SHH 0x10a866e0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_vulnerable);
	m_animName = "Asph_R1_Face";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Asph_R1_Face) // FUNCTION: SHH 0x10a86740

	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Face, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a86800
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Face, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iFaceHits = c.iFaceHits + 1; c.iTotalFaceHits = c.iTotalFaceHits + 1;) // FUNCTION: SHH 0x10a86820



	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Face, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.iFaceHits < 3) { c.Blend(sq_idx_Asph_Stunned_Loop, 0, 10, false); } else { c.Blend(sq_idx_Asph_Taunt2, 20, 20, false); c.iFaceHits = 0; }) // FUNCTION: SHH 0x10a86860










	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Face, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a868c0
SCRIPT_SEQUENCE_TICK(seq_Asph_R1_Face, char_script_Asphyxia) // FUNCTION: SHH 0x10a868e0

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R1_Face)


// Flinch during the stun that uses the light face-hit clip but does not count as a face hit. Immune to damage
// meanwhile, then back to the stun loop.
short sq_idx_Asph_R_Stunned;
SCRIPT_SEQUENCE(seq_Asph_R_Stunned, char_script_Asphyxia, "Asph_R_Stunned", sq_idx_Asph_R_Stunned) // FUNCTION: SHH 0x10a86910

SCRIPT_SEQUENCE_INIT(seq_Asph_R_Stunned) // FUNCTION: SHH 0x10a86960
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_vulnerable);
	m_animName = "Asph_R1_Face";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Asph_R_Stunned) // FUNCTION: SHH 0x10a869c0

	SCRIPT_SEQUENCE_EVENT(seq_Asph_R_Stunned, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a86aa0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R_Stunned, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a86ac0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R_Stunned, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a86b00


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R_Stunned, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Asph_Stunned_Loop, 0, 10, false);) // FUNCTION: SHH 0x10a86b20


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R_Stunned, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a86b50
SCRIPT_SEQUENCE_TICK(seq_Asph_R_Stunned, char_script_Asphyxia) // FUNCTION: SHH 0x10a86b70

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R_Stunned)


// Heavy reaction to a hit to the face. Counts toward the hits that allow the player to finish the Asphyxia, and
// ends in the second taunt rather than the stun loop.
short sq_idx_Asph_R2_Face;
SCRIPT_SEQUENCE(seq_Asph_R2_Face, char_script_Asphyxia, "Asph_R2_Face", sq_idx_Asph_R2_Face) // FUNCTION: SHH 0x10a86ba0

SCRIPT_SEQUENCE_INIT(seq_Asph_R2_Face) // FUNCTION: SHH 0x10a86bf0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "Asph_R2_Face";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Asph_R2_Face) // FUNCTION: SHH 0x10a86c40
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Face, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a86d20
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Face, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iTotalFaceHits = c.iTotalFaceHits + 1; c.Immunity(5, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a86d40
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Face, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);) // FUNCTION: SHH 0x10a86d90
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Face, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.iFaceHits = 0; c.Blend(sq_idx_Asph_Taunt2, 20, 20, false);) // FUNCTION: SHH 0x10a86db0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Face, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a86df0














SCRIPT_SEQUENCE_TICK(seq_Asph_R2_Face, char_script_Asphyxia) // FUNCTION: SHH 0x10a86e10

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R2_Face)
