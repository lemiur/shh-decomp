// SHV_Swarm_SeqNavigation.cpp
#include "SHV_SwarmCharacter.h"
#include "AutoGenCharSeq.h"
#include "StdMathTrig.h"






// Standing idle. Each time the animation ends, it is an even chance whether it repeats or changes to
// Swarm_Idle_Sniff.
short sq_idx_Swarm_Idle;
SCRIPT_SEQUENCE(seq_Swarm_Idle, char_script_Swarm, "Swarm_Idle", sq_idx_Swarm_Idle) // FUNCTION: SHH 0x109d67b0
SCRIPT_SEQUENCE_INIT(seq_Swarm_Idle) // FUNCTION: SHH 0x109d6800
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Idle";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Idle) // FUNCTION: SHH 0x109d6840
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Idle, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d68e0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Idle, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.giRandom(0, 1)) { c.sIdle = sq_idx_Swarm_Idle_Sniff; } else { c.sIdle = sq_idx_Swarm_Idle; } c.Blend(c.sIdle, 0, 12, false);) // FUNCTION: SHH 0x109d6900




	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Idle, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d6970
SCRIPT_SEQUENCE_TICK(seq_Swarm_Idle, char_script_Swarm) // FUNCTION: SHH 0x109d6990
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Idle)

// Idle in which the Swarm sniffs around once, then goes back to Swarm_Idle.
short sq_idx_Swarm_Idle_Sniff;
SCRIPT_SEQUENCE(seq_Swarm_Idle_Sniff, char_script_Swarm, "Swarm_Idle_Sniff", sq_idx_Swarm_Idle_Sniff) // FUNCTION: SHH 0x109d69c0
SCRIPT_SEQUENCE_INIT(seq_Swarm_Idle_Sniff) // FUNCTION: SHH 0x109d6a10
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Idle_Sniff";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Idle_Sniff) // FUNCTION: SHH 0x109d6a50
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Idle_Sniff, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d6af0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Idle_Sniff, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_Idle, 0, 12, false);) // FUNCTION: SHH 0x109d6b10
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Idle_Sniff, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d6b40
SCRIPT_SEQUENCE_TICK(seq_Swarm_Idle_Sniff, char_script_Swarm) // FUNCTION: SHH 0x109d6b60
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Idle_Sniff)








// Looping forward walk.
short sq_idx_Swarm_WalkF;
SCRIPT_SEQUENCE(seq_Swarm_WalkF, char_script_Swarm, "Swarm_WalkF", sq_idx_Swarm_WalkF) // FUNCTION: SHH 0x109d6b90
SCRIPT_SEQUENCE_INIT(seq_Swarm_WalkF) // FUNCTION: SHH 0x109d6be0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Walk";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_WalkF) // FUNCTION: SHH 0x109d6c30
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_WalkF, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_WalkF, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d6cb0 // FUNCTION: SHH 0x109d6cd0
SCRIPT_SEQUENCE_TICK(seq_Swarm_WalkF, char_script_Swarm) // FUNCTION: SHH 0x109d6cf0
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_WalkF)

// Leaps into the air, with gravity off, and goes on to free flight in Swarm_OmniFlyF.
short sq_idx_Swarm_Leap;
SCRIPT_SEQUENCE(seq_Swarm_Leap, char_script_Swarm, "Swarm_Leap", sq_idx_Swarm_Leap) // FUNCTION: SHH 0x109d6d20
SCRIPT_SEQUENCE_INIT(seq_Swarm_Leap) // FUNCTION: SHH 0x109d6d70
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_inair);
	m_animName = "Swm_Leap";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Leap) // FUNCTION: SHH 0x109d6db0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Leap, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d6e70
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Leap, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SetStickToGround(false); c.Phys_ScaleMyGravity(0.0f);) // FUNCTION: SHH 0x109d6e90


	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Leap, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_OmniFlyF, 0, 6, false);) // FUNCTION: SHH 0x109d6ec0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Leap, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d6ef0
SCRIPT_SEQUENCE_TICK(seq_Swarm_Leap, char_script_Swarm) // FUNCTION: SHH 0x109d6f10
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Leap)

// Free flight, drifting mostly downward. Lands after 420 ticks, or when 7 units or less above the ground.
short sq_idx_Swarm_OmniFlyF;
SCRIPT_SEQUENCE(seq_Swarm_OmniFlyF, char_script_Swarm, "Swarm_OmniFlyF", sq_idx_Swarm_OmniFlyF) // FUNCTION: SHH 0x109d6f40
SCRIPT_SEQUENCE_INIT(seq_Swarm_OmniFlyF) // FUNCTION: SHH 0x109d6f90
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_inair);
	m_animName = "Swm_Fly_Forward, Swm_Fly_Right, Swm_Fly_Back, Swm_Fly_Left, Swm_Fly_Idle";
	m_style = 7;
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_OmniFlyF) // FUNCTION: SHH 0x109d6fd0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OmniFlyF, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d7070
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OmniFlyF, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.fTimeInFlight = 0.0f;) // FUNCTION: SHH 0x109d7090
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OmniFlyF, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d70c0
SCRIPT_SEQUENCE_TICK(seq_Swarm_OmniFlyF, char_script_Swarm) // FUNCTION: SHH 0x109d70e0
	if (c.fTimeInFlight > 420)
	{
		c.Blend(sq_idx_Swarm_Land, 0, 8, false);
	}
	else
	{
		c.fTimeInFlight++;
		if (c.rDistanceToGround > 7.0f)
		{
			c.Phys_AddVeloc(0.0f, (float)c.giRandom(-10, 1) / 10.0f, 0.0f);
			if ((true ? !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) : !(c.replicatedControls.ctrlCameraSpeed <= 0.1f)) && c.Control_DetermineStickInput(true, 0.0f, 90.0f))
			{
				c.Phys_AddVeloc(0.0f, 0.0f, MClamp(c.fTimeInFlight.time, 0.0f, 2.75f));
			}
		}
		else
		{
			c.Blend(sq_idx_Swarm_Land, 0, 8, false);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_OmniFlyF)

// Lands after a flight. Gravity comes back when the sequence ends.
short sq_idx_Swarm_Land;
SCRIPT_SEQUENCE(seq_Swarm_Land, char_script_Swarm, "Swarm_Land", sq_idx_Swarm_Land) // FUNCTION: SHH 0x109d72e0
SCRIPT_SEQUENCE_INIT(seq_Swarm_Land) // FUNCTION: SHH 0x109d7330
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_inair);
	m_animName = "Swm_Land";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Land) // FUNCTION: SHH 0x109d7360
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Land, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d7420
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Land, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f); c.SetStickToGround(true);) // FUNCTION: SHH 0x109d7440


	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Land, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 8);) // FUNCTION: SHH 0x109d7470
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Land, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d74a0
SCRIPT_SEQUENCE_TICK(seq_Swarm_Land, char_script_Swarm) // FUNCTION: SHH 0x109d74c0
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Land)

// Looping fall. The swarm_fall state plays it and decides when it ends.
short sq_idx_Swarm_Fall;
SCRIPT_SEQUENCE(seq_Swarm_Fall, char_script_Swarm, "Swarm_Fall", sq_idx_Swarm_Fall) // FUNCTION: SHH 0x109d74f0
SCRIPT_SEQUENCE_INIT(seq_Swarm_Fall) // FUNCTION: SHH 0x109d7540
	m_defaultCategory.Set(_sqcat_falling);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "Swm_Falling_Loop";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Fall) // FUNCTION: SHH 0x109d7580
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Fall, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_Fall, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d7600 // FUNCTION: SHH 0x109d7620
SCRIPT_SEQUENCE_TICK(seq_Swarm_Fall, char_script_Swarm) // FUNCTION: SHH 0x109d7640
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Fall)

// Lands on the ground after a longer fall (more than 30 ticks).
short sq_idx_Swarm_FallLand;
SCRIPT_SEQUENCE(seq_Swarm_FallLand, char_script_Swarm, "Swarm_FallLand", sq_idx_Swarm_FallLand) // FUNCTION: SHH 0x109d7670
SCRIPT_SEQUENCE_INIT(seq_Swarm_FallLand) // FUNCTION: SHH 0x109d76c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Swm_Falling_Land";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_FallLand) // FUNCTION: SHH 0x109d76f0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_FallLand, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d7790
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_FallLand, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 8);) // FUNCTION: SHH 0x109d77b0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_FallLand, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d77e0
SCRIPT_SEQUENCE_TICK(seq_Swarm_FallLand, char_script_Swarm) // FUNCTION: SHH 0x109d7800
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_FallLand)

// Jumps to the right while turning to its target. At frame 43 an attack command can start the next attack.
short sq_idx_Swarm_Jump_Right;
SCRIPT_SEQUENCE(seq_Swarm_Jump_Right, char_script_Swarm, "Swarm_Jump_Right", sq_idx_Swarm_Jump_Right) // FUNCTION: SHH 0x109d7830
SCRIPT_SEQUENCE_INIT(seq_Swarm_Jump_Right) // FUNCTION: SHH 0x109d7880
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Jump_Right";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Jump_Right) // FUNCTION: SHH 0x109d78b0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Right, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d79f0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Right, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 8);) // FUNCTION: SHH 0x109d7a10

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Right, char_script_Swarm, TFrameRangeCondition condition(0, 42, -1), ) // FUNCTION: SHH 0x109d7a40
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Right, char_script_Swarm, TFrameRangeCondition condition(43, 43, 0), c.AI_Blend(c.gbCommand_WasOn(5, 5, 0, 2), sq_idx_Swarm_Grapple_Tell, 0, 6, false, 24);) // FUNCTION: SHH 0x109d7a60
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Right, char_script_Swarm, TFrameRangeCondition condition(44, -1, -1), ) // FUNCTION: SHH 0x109d7aa0
SCRIPT_SEQUENCE_TICK(seq_Swarm_Jump_Right, char_script_Swarm) // FUNCTION: SHH 0x109d7ac0
	c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Jump_Right)

// Jumps to the left while turning to its target. At frame 43 an attack command can start the next attack.
short sq_idx_Swarm_Jump_Left;
SCRIPT_SEQUENCE(seq_Swarm_Jump_Left, char_script_Swarm, "Swarm_Jump_Left", sq_idx_Swarm_Jump_Left) // FUNCTION: SHH 0x109d7b10
SCRIPT_SEQUENCE_INIT(seq_Swarm_Jump_Left) // FUNCTION: SHH 0x109d7b60
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Jump_Left";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Jump_Left) // FUNCTION: SHH 0x109d7b90
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Left, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d7cd0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Left, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 8);) // FUNCTION: SHH 0x109d7cf0

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Left, char_script_Swarm, TFrameRangeCondition condition(0, 42, -1), ) // FUNCTION: SHH 0x109d7d20
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Left, char_script_Swarm, TFrameRangeCondition condition(43, 43, 0), c.AI_Blend(c.gbCommand_WasOn(5, 5, 0, 2), sq_idx_Swarm_Grapple_Tell, 0, 6, false, 24);) // FUNCTION: SHH 0x109d7d40
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Left, char_script_Swarm, TFrameRangeCondition condition(44, -1, -1), ) // FUNCTION: SHH 0x109d7d80
SCRIPT_SEQUENCE_TICK(seq_Swarm_Jump_Left, char_script_Swarm) // FUNCTION: SHH 0x109d7da0
	c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Jump_Left)

// Scurries to the right while turning to its target.
short sq_idx_Swarm_Scurry_Right;
SCRIPT_SEQUENCE(seq_Swarm_Scurry_Right, char_script_Swarm, "Swarm_Scurry_Right", sq_idx_Swarm_Scurry_Right) // FUNCTION: SHH 0x109d7df0
SCRIPT_SEQUENCE_INIT(seq_Swarm_Scurry_Right) // FUNCTION: SHH 0x109d7e40
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Scurry_Right";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Scurry_Right) // FUNCTION: SHH 0x109d7e70
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Scurry_Right, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d7f10
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Scurry_Right, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 8);) // FUNCTION: SHH 0x109d7f30
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Scurry_Right, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d7f60
SCRIPT_SEQUENCE_TICK(seq_Swarm_Scurry_Right, char_script_Swarm) // FUNCTION: SHH 0x109d7f80
	c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Scurry_Right)

// Scurries to the left while turning to its target.
short sq_idx_Swarm_Scurry_Left;
SCRIPT_SEQUENCE(seq_Swarm_Scurry_Left, char_script_Swarm, "Swarm_Scurry_Left", sq_idx_Swarm_Scurry_Left) // FUNCTION: SHH 0x109d7fd0
SCRIPT_SEQUENCE_INIT(seq_Swarm_Scurry_Left) // FUNCTION: SHH 0x109d8020
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Scurry_Left";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Scurry_Left) // FUNCTION: SHH 0x109d8050
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Scurry_Left, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d80f0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Scurry_Left, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 8);) // FUNCTION: SHH 0x109d8110
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Scurry_Left, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d8140
SCRIPT_SEQUENCE_TICK(seq_Swarm_Scurry_Left, char_script_Swarm) // FUNCTION: SHH 0x109d8160
	c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Scurry_Left)
