// SHV_Amnion_SeqReaction.cpp
#include "SHV_AmnionCharacter.h"
#include "SHV_HumanCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "GO.h"





// Head forward: reaction to a hit on the front left leg. At the end, the weapon the target holds decides how
// much damage is counted against the leg armor; enough of it leads to the big head reaction. In the sequence
// names, R1 is a light flinch, R2 a leg hit and R3 the big reaction.
short sq_idx_Amnion_HF_R2_FrontL;
SCRIPT_SEQUENCE(seq_Amnion_HF_R2_FrontL, char_script_Amnion, "Amnion_HF_R2_FrontL", sq_idx_Amnion_HF_R2_FrontL) // FUNCTION: SHH 0x10ab8410

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R2_FrontL) // FUNCTION: SHH 0x10ab8460
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R2_FrontLeft";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R2_FrontL) // FUNCTION: SHH 0x10ab8490
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_FrontL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab8530
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_FrontL, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.CheckForLegArmorBreakThrough();) // FUNCTION: SHH 0x10ab8550


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_FrontL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab8570
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R2_FrontL, char_script_Amnion) // FUNCTION: SHH 0x10ab8590

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R2_FrontL)
// Head forward: reaction to a hit on the front right leg, which counts against the leg armor.
short sq_idx_Amnion_HF_R2_FrontR;
SCRIPT_SEQUENCE(seq_Amnion_HF_R2_FrontR, char_script_Amnion, "Amnion_HF_R2_FrontR", sq_idx_Amnion_HF_R2_FrontR) // FUNCTION: SHH 0x10ab85c0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R2_FrontR) // FUNCTION: SHH 0x10ab8610
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R2_FrontRight";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R2_FrontR) // FUNCTION: SHH 0x10ab8640
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_FrontR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab86e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_FrontR, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.CheckForLegArmorBreakThrough();) // FUNCTION: SHH 0x10ab8700


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_FrontR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab8720
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R2_FrontR, char_script_Amnion) // FUNCTION: SHH 0x10ab8740

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R2_FrontR)
// Head forward: reaction to a hit on the back left leg, which counts against the leg armor.
short sq_idx_Amnion_HF_R2_BackL;
SCRIPT_SEQUENCE(seq_Amnion_HF_R2_BackL, char_script_Amnion, "Amnion_HF_R2_BackL", sq_idx_Amnion_HF_R2_BackL) // FUNCTION: SHH 0x10ab8770

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R2_BackL) // FUNCTION: SHH 0x10ab87c0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R2_BackLeft";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R2_BackL) // FUNCTION: SHH 0x10ab87f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_BackL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab8890
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_BackL, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.CheckForLegArmorBreakThrough();) // FUNCTION: SHH 0x10ab88b0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_BackL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab88d0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R2_BackL, char_script_Amnion) // FUNCTION: SHH 0x10ab88f0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R2_BackL)
// Head forward: reaction to a hit on the back right leg, which counts against the leg armor.
short sq_idx_Amnion_HF_R2_BackR;
SCRIPT_SEQUENCE(seq_Amnion_HF_R2_BackR, char_script_Amnion, "Amnion_HF_R2_BackR", sq_idx_Amnion_HF_R2_BackR) // FUNCTION: SHH 0x10ab8920

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R2_BackR) // FUNCTION: SHH 0x10ab8970
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R2_BackRight";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R2_BackR) // FUNCTION: SHH 0x10ab89a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_BackR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab8a40
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_BackR, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.CheckForLegArmorBreakThrough();) // FUNCTION: SHH 0x10ab8a60


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_BackR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab8a80
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R2_BackR, char_script_Amnion) // FUNCTION: SHH 0x10ab8aa0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R2_BackR)
// Light flinch from a hit to the head, with a head wound effect.
short sq_idx_Amnion_HF_R1_HeadHit;
SCRIPT_SEQUENCE(seq_Amnion_HF_R1_HeadHit, char_script_Amnion, "Amnion_HF_R1_HeadHit", sq_idx_Amnion_HF_R1_HeadHit) // FUNCTION: SHH 0x10ab8ad0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R1_HeadHit) // FUNCTION: SHH 0x10ab8b20
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R1_Head";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R1_HeadHit) // FUNCTION: SHH 0x10ab8b50
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHit, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab8c10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("HeadDamage"), TIDStringLiteral("ambilicalUpperBase"));) // FUNCTION: SHH 0x10ab8c30


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab8d20


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHit, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab8d50
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R1_HeadHit, char_script_Amnion) // FUNCTION: SHH 0x10ab8d70

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R1_HeadHit)
// Flinch from a projectile. Three within 4 seconds set bProjImmune, the ARMORED condition, for 3.5 seconds.
short sq_idx_Amnion_HF_R1_ProjectileHit;
SCRIPT_SEQUENCE(seq_Amnion_HF_R1_ProjectileHit, char_script_Amnion, "Amnion_HF_R1_ProjectileHit", sq_idx_Amnion_HF_R1_ProjectileHit) // FUNCTION: SHH 0x10ab8da0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R1_ProjectileHit) // FUNCTION: SHH 0x10ab8df0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R1_Head";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R1_ProjectileHit) // FUNCTION: SHH 0x10ab8e20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_ProjectileHit, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab8ee0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_ProjectileHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.iProjHitCtr == 0) { c.rProjHitTimer = TGO::GetTotalElapsedGameTime() + 4.0; } c.iProjHitCtr++;) // FUNCTION: SHH 0x10ab8f00






	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_ProjectileHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab8f50


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_ProjectileHit, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab8f80
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R1_ProjectileHit, char_script_Amnion) // FUNCTION: SHH 0x10ab8fa0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R1_ProjectileHit)
// Light flinch from a hit to the head from the left, with the matching wound effect.
short sq_idx_Amnion_HF_R1_HeadHitL;
SCRIPT_SEQUENCE(seq_Amnion_HF_R1_HeadHitL, char_script_Amnion, "Amnion_HF_R1_HeadHitL", sq_idx_Amnion_HF_R1_HeadHitL) // FUNCTION: SHH 0x10ab8fd0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R1_HeadHitL) // FUNCTION: SHH 0x10ab9020
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R1_HeadL";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R1_HeadHitL) // FUNCTION: SHH 0x10ab9050
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab9110
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitL, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("HeadDamageFromLeft"), TIDStringLiteral("ambilicalUpperBase"));) // FUNCTION: SHH 0x10ab9130


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitL, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab9220


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab9250
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R1_HeadHitL, char_script_Amnion) // FUNCTION: SHH 0x10ab9270

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R1_HeadHitL)
// Light flinch from a hit to the head from the right, with the matching wound effect.
short sq_idx_Amnion_HF_R1_HeadHitR;
SCRIPT_SEQUENCE(seq_Amnion_HF_R1_HeadHitR, char_script_Amnion, "Amnion_HF_R1_HeadHitR", sq_idx_Amnion_HF_R1_HeadHitR) // FUNCTION: SHH 0x10ab92a0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R1_HeadHitR) // FUNCTION: SHH 0x10ab92f0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R1_HeadR";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R1_HeadHitR) // FUNCTION: SHH 0x10ab9320
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab93e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitR, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("HeadDamageFromRight"), TIDStringLiteral("ambilicalUpperBase"));) // FUNCTION: SHH 0x10ab9400


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitR, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab94f0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab9520
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R1_HeadHitR, char_script_Amnion) // FUNCTION: SHH 0x10ab9540

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R1_HeadHitR)
// Light flinch that drives the head down, with a head wound effect.
short sq_idx_Amnion_HF_R1_HeadHitD;
SCRIPT_SEQUENCE(seq_Amnion_HF_R1_HeadHitD, char_script_Amnion, "Amnion_HF_R1_HeadHitD", sq_idx_Amnion_HF_R1_HeadHitD) // FUNCTION: SHH 0x10ab9570

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R1_HeadHitD) // FUNCTION: SHH 0x10ab95c0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R1_HeadDown";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R1_HeadHitD) // FUNCTION: SHH 0x10ab95f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitD, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab96b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitD, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("HeadDamage"), TIDStringLiteral("ambilicalUpperBase"));) // FUNCTION: SHH 0x10ab96d0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitD, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab97c0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitD, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab97f0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R1_HeadHitD, char_script_Amnion) // FUNCTION: SHH 0x10ab9810

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R1_HeadHitD)
// Big head reaction, immune to damage: the leg armor is broken or the health has passed the next mark.
short sq_idx_Amnion_HF_R3_HeadHit;
SCRIPT_SEQUENCE(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, "Amnion_HF_R3_HeadHit", sq_idx_Amnion_HF_R3_HeadHit) // FUNCTION: SHH 0x10ab9840

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R3_HeadHit) // FUNCTION: SHH 0x10ab9890
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R3_Head";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R3_HeadHit) // FUNCTION: SHH 0x10ab98c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab9ae0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("HeadDamage"), TIDStringLiteral("ambilicalUpperBase")); c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10ab9b00



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10ab9c10


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab9c30


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TFrameRangeCondition condition(0, 55, -1), ) // FUNCTION: SHH 0x10ab9c60
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TFrameRangeCondition condition(56, 56, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10ab9c80

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TFrameRangeCondition condition(57, 59, -1), ) // FUNCTION: SHH 0x10ab9d70
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TFrameRangeCondition condition(60, 60, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10ab9d90

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TFrameRangeCondition condition(61, -1, -1), ) // FUNCTION: SHH 0x10ab9e80
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R3_HeadHit, char_script_Amnion) // FUNCTION: SHH 0x10ab9ea0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R3_HeadHit)
// Flinch from a hit to the head while the right arm is stuck. Returns to the stuck loop.
short sq_idx_Amnion_HF_R1_RArmStuckHeadHit;
SCRIPT_SEQUENCE(seq_Amnion_HF_R1_RArmStuckHeadHit, char_script_Amnion, "Amnion_HF_R1_RArmStuckHeadHit", sq_idx_Amnion_HF_R1_RArmStuckHeadHit) // FUNCTION: SHH 0x10ab9ed0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R1_RArmStuckHeadHit) // FUNCTION: SHH 0x10ab9f20
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_RArmStuck_R1_Head";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R1_RArmStuckHeadHit) // FUNCTION: SHH 0x10ab9f60
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_RArmStuckHeadHit, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aba000
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_RArmStuckHeadHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_HF_RArmImpale_StuckIdle, 0, 10, false);) // FUNCTION: SHH 0x10aba020


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_RArmStuckHeadHit, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aba050
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R1_RArmStuckHeadHit, char_script_Amnion) // FUNCTION: SHH 0x10aba070

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R1_RArmStuckHeadHit)
// Another way of pulling the stuck right arm free, without dust. Immune to damage meanwhile.
short sq_idx_Amnion_HF_RArmStuck_Breakout;
SCRIPT_SEQUENCE(seq_Amnion_HF_RArmStuck_Breakout, char_script_Amnion, "Amnion_HF_RArmStuck_Breakout", sq_idx_Amnion_HF_RArmStuck_Breakout) // FUNCTION: SHH 0x10aba0a0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_RArmStuck_Breakout) // FUNCTION: SHH 0x10aba0f0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_RArmStuckToIdleA";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_RArmStuck_Breakout) // FUNCTION: SHH 0x10aba120
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuck_Breakout, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aba200
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuck_Breakout, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10aba220


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuck_Breakout, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10aba260


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuck_Breakout, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aba280


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuck_Breakout, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aba2b0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_RArmStuck_Breakout, char_script_Amnion) // FUNCTION: SHH 0x10aba2d0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_RArmStuck_Breakout)


// Belly forward: reaction to a hit on the front left leg. The four leg reactions of this form share a counter:
// every second one leads to the big stomach reaction and allows the two-arm smash.
short sq_idx_Amnion_BF_R2_FrontL;
SCRIPT_SEQUENCE(seq_Amnion_BF_R2_FrontL, char_script_Amnion, "Amnion_BF_R2_FrontL", sq_idx_Amnion_BF_R2_FrontL) // FUNCTION: SHH 0x10aba300

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R2_FrontL) // FUNCTION: SHH 0x10aba350
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R2_FrontLeft";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R2_FrontL) // FUNCTION: SHH 0x10aba390
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_FrontL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aba430
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_FrontL, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.iBFArmorBrokenCtr = c.iBFArmorBrokenCtr + 1; if (c.iBFArmorBrokenCtr >= 2) { c.bDoBFImpale = true; c.iBFArmorBrokenCtr = 0; c.Blend(sq_idx_Amnion_BF_R3_StomachHit, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10aba450












	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_FrontL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aba4d0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R2_FrontL, char_script_Amnion) // FUNCTION: SHH 0x10aba4f0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R2_FrontL)
// Belly forward: reaction to a hit on the front right leg. Every second leg hit leads to the big reaction.
short sq_idx_Amnion_BF_R2_FrontR;
SCRIPT_SEQUENCE(seq_Amnion_BF_R2_FrontR, char_script_Amnion, "Amnion_BF_R2_FrontR", sq_idx_Amnion_BF_R2_FrontR) // FUNCTION: SHH 0x10aba520

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R2_FrontR) // FUNCTION: SHH 0x10aba570
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R2_FrontRight";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R2_FrontR) // FUNCTION: SHH 0x10aba5b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_FrontR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aba650
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_FrontR, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.iBFArmorBrokenCtr = c.iBFArmorBrokenCtr + 1; if (c.iBFArmorBrokenCtr >= 2) { c.bDoBFImpale = true; c.iBFArmorBrokenCtr = 0; c.Blend(sq_idx_Amnion_BF_R3_StomachHit, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10aba670












	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_FrontR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aba6f0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R2_FrontR, char_script_Amnion) // FUNCTION: SHH 0x10aba710

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R2_FrontR)
// Belly forward: reaction to a hit on the back left leg. Every second leg hit leads to the big reaction.
short sq_idx_Amnion_BF_R2_BackL;
SCRIPT_SEQUENCE(seq_Amnion_BF_R2_BackL, char_script_Amnion, "Amnion_BF_R2_BackL", sq_idx_Amnion_BF_R2_BackL) // FUNCTION: SHH 0x10aba740

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R2_BackL) // FUNCTION: SHH 0x10aba790
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R2_BackLeft";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R2_BackL) // FUNCTION: SHH 0x10aba7d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_BackL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aba870
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_BackL, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.iBFArmorBrokenCtr = c.iBFArmorBrokenCtr + 1; if (c.iBFArmorBrokenCtr >= 2) { c.bDoBFImpale = true; c.iBFArmorBrokenCtr = 0; c.Blend(sq_idx_Amnion_BF_R3_StomachHit, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10aba890












	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_BackL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aba910
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R2_BackL, char_script_Amnion) // FUNCTION: SHH 0x10aba930

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R2_BackL)
// Belly forward: reaction to a hit on the back right leg. Every second leg hit leads to the big reaction.
short sq_idx_Amnion_BF_R2_BackR;
SCRIPT_SEQUENCE(seq_Amnion_BF_R2_BackR, char_script_Amnion, "Amnion_BF_R2_BackR", sq_idx_Amnion_BF_R2_BackR) // FUNCTION: SHH 0x10aba960

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R2_BackR) // FUNCTION: SHH 0x10aba9b0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R2_BackRight";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R2_BackR) // FUNCTION: SHH 0x10aba9f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_BackR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abaa90
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_BackR, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.iBFArmorBrokenCtr = c.iBFArmorBrokenCtr + 1; if (c.iBFArmorBrokenCtr >= 2) { c.bDoBFImpale = true; c.iBFArmorBrokenCtr = 0; c.Blend(sq_idx_Amnion_BF_R3_StomachHit, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10abaab0












	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_BackR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abab30
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R2_BackR, char_script_Amnion) // FUNCTION: SHH 0x10abab50

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R2_BackR)
// Flinch from a stomach hit. Three in 4 seconds set bProjImmune, the ARMORED condition, for 3.5 seconds.
short sq_idx_Amnion_BF_R1_StomachHit;
SCRIPT_SEQUENCE(seq_Amnion_BF_R1_StomachHit, char_script_Amnion, "Amnion_BF_R1_StomachHit", sq_idx_Amnion_BF_R1_StomachHit) // FUNCTION: SHH 0x10abab80

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R1_StomachHit) // FUNCTION: SHH 0x10ababd0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R1_Stomach";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R1_StomachHit) // FUNCTION: SHH 0x10abac10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHit, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abacd0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.iProjHitCtr == 0) { c.rProjHitTimer = TGO::GetTotalElapsedGameTime() + 4.0; } c.iProjHitCtr++;) // FUNCTION: SHH 0x10abacf0






	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10abad40


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHit, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abad70
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R1_StomachHit, char_script_Amnion) // FUNCTION: SHH 0x10abad90

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R1_StomachHit)
// Flinch from a hit to the left side of the stomach. Does not count toward the projectile immunity.
short sq_idx_Amnion_BF_R1_StomachHitL;
SCRIPT_SEQUENCE(seq_Amnion_BF_R1_StomachHitL, char_script_Amnion, "Amnion_BF_R1_StomachHitL", sq_idx_Amnion_BF_R1_StomachHitL) // FUNCTION: SHH 0x10abadc0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R1_StomachHitL) // FUNCTION: SHH 0x10abae10
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R1_StomachL";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R1_StomachHitL) // FUNCTION: SHH 0x10abae50
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abaef0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitL, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10abaf10


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abaf40
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R1_StomachHitL, char_script_Amnion) // FUNCTION: SHH 0x10abaf60

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R1_StomachHitL)
// Flinch from a hit to the right side of the stomach. Does not count toward the projectile immunity.
short sq_idx_Amnion_BF_R1_StomachHitR;
SCRIPT_SEQUENCE(seq_Amnion_BF_R1_StomachHitR, char_script_Amnion, "Amnion_BF_R1_StomachHitR", sq_idx_Amnion_BF_R1_StomachHitR) // FUNCTION: SHH 0x10abaf90

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R1_StomachHitR) // FUNCTION: SHH 0x10abafe0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R1_StomachR";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R1_StomachHitR) // FUNCTION: SHH 0x10abb020
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abb0c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitR, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10abb0e0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abb110
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R1_StomachHitR, char_script_Amnion) // FUNCTION: SHH 0x10abb130

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R1_StomachHitR)
// Flinch from a downward hit to the stomach. Does not count toward the projectile immunity.
short sq_idx_Amnion_BF_R1_StomachHitD;
SCRIPT_SEQUENCE(seq_Amnion_BF_R1_StomachHitD, char_script_Amnion, "Amnion_BF_R1_StomachHitD", sq_idx_Amnion_BF_R1_StomachHitD) // FUNCTION: SHH 0x10abb160

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R1_StomachHitD) // FUNCTION: SHH 0x10abb1b0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R1_StomachDown";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R1_StomachHitD) // FUNCTION: SHH 0x10abb1f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitD, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abb290
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitD, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10abb2b0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitD, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abb2e0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R1_StomachHitD, char_script_Amnion) // FUNCTION: SHH 0x10abb300

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R1_StomachHitD)
// Big stomach reaction. Then smashes a target within 240 units, or allows only smashes for up to 10 seconds.
short sq_idx_Amnion_BF_R3_StomachHit;
SCRIPT_SEQUENCE(seq_Amnion_BF_R3_StomachHit, char_script_Amnion, "Amnion_BF_R3_StomachHit", sq_idx_Amnion_BF_R3_StomachHit) // FUNCTION: SHH 0x10abb330

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R3_StomachHit) // FUNCTION: SHH 0x10abb380
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R3_Stomach";
	m_speed = 0.7f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R3_StomachHit) // FUNCTION: SHH 0x10abb3d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R3_StomachHit, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abb490
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R3_StomachHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10abb4b0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R3_StomachHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.ClearImmunity(0); if (c.Target_DistanceWithin(240.0f, -1)) { c.Blend(sq_idx_Amnion_BF_TwoArmSmash, 0, 10, false); } else { c.bDoBFSmashOnly = true; c.rDoBFSmashOnlyTimer = TGO::GetTotalElapsedGameTime(); c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10abb4f0














	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R3_StomachHit, char_script_Amnion, TFrameRangeCondition condition(0, 80, -1), ) // FUNCTION: SHH 0x10abb570
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R3_StomachHit, char_script_Amnion) // FUNCTION: SHH 0x10abb590

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R3_StomachHit)
// Flinch from a stomach hit while both arms are stuck. Returns to the stuck loop.
short sq_idx_Amnion_BF_R1_TwoArmsStuckStomach;
SCRIPT_SEQUENCE(seq_Amnion_BF_R1_TwoArmsStuckStomach, char_script_Amnion, "Amnion_BF_R1_TwoArmsStuckStomach", sq_idx_Amnion_BF_R1_TwoArmsStuckStomach) // FUNCTION: SHH 0x10abb5c0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R1_TwoArmsStuckStomach) // FUNCTION: SHH 0x10abb610
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmsStuck_R1_Stomach";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R1_TwoArmsStuckStomach) // FUNCTION: SHH 0x10abb660
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_TwoArmsStuckStomach, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abb700
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_TwoArmsStuckStomach, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_BF_TwoArmsStuck, 0, 10, false);) // FUNCTION: SHH 0x10abb720


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_TwoArmsStuckStomach, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abb750
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R1_TwoArmsStuckStomach, char_script_Amnion) // FUNCTION: SHH 0x10abb770

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R1_TwoArmsStuckStomach)
// Flinch from a downward attack while both arms are stuck. Returns to the stuck loop.
short sq_idx_Amnion_BF_R1_TwoArmsStuckStomachD;
SCRIPT_SEQUENCE(seq_Amnion_BF_R1_TwoArmsStuckStomachD, char_script_Amnion, "Amnion_BF_R1_TwoArmsStuckStomachD", sq_idx_Amnion_BF_R1_TwoArmsStuckStomachD) // FUNCTION: SHH 0x10abb7a0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R1_TwoArmsStuckStomachD) // FUNCTION: SHH 0x10abb7f0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmsStuck_R1_StomachD";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R1_TwoArmsStuckStomachD) // FUNCTION: SHH 0x10abb840
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_TwoArmsStuckStomachD, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abb8e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_TwoArmsStuckStomachD, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_BF_TwoArmsStuck, 0, 10, false);) // FUNCTION: SHH 0x10abb900


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_TwoArmsStuckStomachD, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abb930
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R1_TwoArmsStuckStomachD, char_script_Amnion) // FUNCTION: SHH 0x10abb950

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R1_TwoArmsStuckStomachD)
// Pulls both arms free when the 10 seconds of being stuck are over. Immune to damage meanwhile.
short sq_idx_Amnion_BF_TwoArmsStuck_Breakout;
SCRIPT_SEQUENCE(seq_Amnion_BF_TwoArmsStuck_Breakout, char_script_Amnion, "Amnion_BF_TwoArmsStuck_Breakout", sq_idx_Amnion_BF_TwoArmsStuck_Breakout) // FUNCTION: SHH 0x10abb980

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TwoArmsStuck_Breakout) // FUNCTION: SHH 0x10abb9d0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmsStuckToIdleAngry";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TwoArmsStuck_Breakout) // FUNCTION: SHH 0x10abba10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuck_Breakout, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abbaf0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuck_Breakout, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10abbb10


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuck_Breakout, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rBFImpaleHappenedTimer = TGO::GetTotalElapsedGameTime() + 15.0; c.RemoveBoundFromWorld(c.m_HFBackLDLeg); c.RemoveBoundFromWorld(c.m_HFBackRDLeg); c.ClearImmunity(0);) // FUNCTION: SHH 0x10abbb50






	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuck_Breakout, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10abbbb0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuck_Breakout, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abbbe0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TwoArmsStuck_Breakout, char_script_Amnion) // FUNCTION: SHH 0x10abbc00

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TwoArmsStuck_Breakout)
// Falls into the stun at critical health, immune to damage. Makes the player target the Amnion.
short sq_idx_Amnion_BF_IdleToStun;
SCRIPT_SEQUENCE(seq_Amnion_BF_IdleToStun, char_script_Amnion, "Amnion_BF_IdleToStun", sq_idx_Amnion_BF_IdleToStun) // FUNCTION: SHH 0x10abbc30

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_IdleToStun) // FUNCTION: SHH 0x10abbc80
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmsStuckToStun";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_IdleToStun) // FUNCTION: SHH 0x10abbcc0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToStun, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abbda0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToStun, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bAmnNearDeath = true; c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); TScriptCharacter* pPlayer = c.GetScriptCharacter(c.Get_PlayerID()); if (pPlayer != 0) { pPlayer->Target_FindProspects(); pPlayer->Target_FindCharacterProspects(); pPlayer->stalkTarget = c.GetMyID(); }) // FUNCTION: SHH 0x10abbdc0












	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToStun, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rStartStunTime = TGO::GetTotalElapsedGameTime(); c.ClearImmunity(0);) // FUNCTION: SHH 0x10abbe40



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToStun, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_BF_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10abbe70


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToStun, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abbea0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_IdleToStun, char_script_Amnion) // FUNCTION: SHH 0x10abbec0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_IdleToStun)
// Flinch from a stomach hit during the stun at critical health. Returns to the stun loop.
short sq_idx_Amnion_BF_R1_StunnedStomach;
SCRIPT_SEQUENCE(seq_Amnion_BF_R1_StunnedStomach, char_script_Amnion, "Amnion_BF_R1_StunnedStomach", sq_idx_Amnion_BF_R1_StunnedStomach) // FUNCTION: SHH 0x10abbef0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R1_StunnedStomach) // FUNCTION: SHH 0x10abbf40
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R1_Stun";


SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R1_StunnedStomach) // FUNCTION: SHH 0x10abbf90
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StunnedStomach, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abc030
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StunnedStomach, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_BF_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10abc050


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StunnedStomach, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abc080
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R1_StunnedStomach, char_script_Amnion) // FUNCTION: SHH 0x10abc0a0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R1_StunnedStomach)
// Flinch from a downward hit during the stun at critical health. Returns to the stun loop.
short sq_idx_Amnion_BF_R1_StunnedStomachD;
SCRIPT_SEQUENCE(seq_Amnion_BF_R1_StunnedStomachD, char_script_Amnion, "Amnion_BF_R1_StunnedStomachD", sq_idx_Amnion_BF_R1_StunnedStomachD) // FUNCTION: SHH 0x10abc0d0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R1_StunnedStomachD) // FUNCTION: SHH 0x10abc120
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R1_StunDown";


SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R1_StunnedStomachD) // FUNCTION: SHH 0x10abc170
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StunnedStomachD, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abc210
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StunnedStomachD, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_BF_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10abc230


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StunnedStomachD, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abc260
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R1_StunnedStomachD, char_script_Amnion) // FUNCTION: SHH 0x10abc280

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R1_StunnedStomachD)
// Answer to the player's finisher: puts the player's weapon away and sends the Amnion's first trigger event.
short sq_idx_Amnion_DeathSeq;
SCRIPT_SEQUENCE(seq_Amnion_DeathSeq, char_script_Amnion, "Amnion_DeathSeq", sq_idx_Amnion_DeathSeq) // FUNCTION: SHH 0x10abc2b0

SCRIPT_SEQUENCE_INIT(seq_Amnion_DeathSeq) // FUNCTION: SHH 0x10abc300
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R1_Stun";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_DeathSeq) // FUNCTION: SHH 0x10abc350
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_DeathSeq, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abc410
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_DeathSeq, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), char_script_Human* pPlayer = static_cast<char_script_Human*>(c.GetScriptCharacter(c.Get_PlayerID())); if (pPlayer != 0) { pPlayer->Item_UnequipSelected(false); pPlayer->Hud_TurnOffAmmoCountInstantly(); } c.SendTriggerEvent(0, false);) // FUNCTION: SHH 0x10abc430










	SCRIPT_SEQUENCE_EVENT(seq_Amnion_DeathSeq, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_BF_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10abc480


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_DeathSeq, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abc4b0
SCRIPT_SEQUENCE_TICK(seq_Amnion_DeathSeq, char_script_Amnion) // FUNCTION: SHH 0x10abc4d0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_DeathSeq)
