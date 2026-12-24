// SHV_Human_ReactionsGrapple.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"









// A swarm bug lands on the character: plays the first five frames of a light hit reaction and interrupts any
// use of an interactive mesh. Then he returns to normal behavior.
short sq_idx_Human_SwarmAttach_React;
SCRIPT_SEQUENCE(seq_Human_SwarmAttach_React, char_script_Human, "Human_SwarmAttach_React", sq_idx_Human_SwarmAttach_React) // FUNCTION: SHH 0x10b8a7f0

SCRIPT_SEQUENCE_INIT(seq_Human_SwarmAttach_React) // FUNCTION: SHH 0x10b8a840
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R2_HighFU";

SCRIPT_SEQUENCE_EVENTS(seq_Human_SwarmAttach_React) // FUNCTION: SHH 0x10b8a870
	SCRIPT_SEQUENCE_EVENT(seq_Human_SwarmAttach_React, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8a930
	SCRIPT_SEQUENCE_EVENT(seq_Human_SwarmAttach_React, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_Interrupt();) // FUNCTION: SHH 0x10b8a950

	SCRIPT_SEQUENCE_EVENT(seq_Human_SwarmAttach_React, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 12);) // FUNCTION: SHH 0x10b8a970


	SCRIPT_SEQUENCE_EVENT(seq_Human_SwarmAttach_React, char_script_Human, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x10b8a9a0
SCRIPT_SEQUENCE_TICK(seq_Human_SwarmAttach_React, char_script_Human) // FUNCTION: SHH 0x10b8a9c0

SCRIPT_SEQUENCE_INSTANCE(seq_Human_SwarmAttach_React)














































































// Pulling a swarm bug off the body, one sequence per attachment point (head, arms, legs), one per line. The bug
// plays the matching GR_ clip. Pressing the prompted button in time costs the bug 200 stun points; it is let go
// in any case.
short sq_idx_GA_Swarm_Remove_Head;
SCRIPT_SEQUENCE(seq_GA_Swarm_Remove_Head, char_script_Human, "GA_Swarm_Remove_Head", sq_idx_GA_Swarm_Remove_Head) SCRIPT_SEQUENCE_INIT(seq_GA_Swarm_Remove_Head) m_ScriptBinds.Add(TString("charSwarm")); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_animName = "GA_Grapple_BugRemove_Face2"; SCRIPT_SEQUENCE_EVENTS(seq_GA_Swarm_Remove_Head) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.swarmAttachID = c.Swarm_GetNextOccupiedAttachment(-1); c.swarmID = c.Swarm_GetBugOnAttachment(c.swarmAttachID); c.Swarm_DetachBugOnAttachment(c.swarmAttachID); c.Swarm_ClaimOrUnClaimBone(true, c.swarmAttachID, c.swarmID); c.Target_Trans("GR_Swarm_Remove_Head", 0, 0, false, c.swarmID, 1.0f, false, 0); c.Grapple_GrabTarget(c.swarmID, false, false, false); c.iButtonPressCounter = 0;) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TFrameRangeCondition condition(0, 59, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TFrameRangeCondition condition(60, 60, 0), c.DisplayButtonPressPrompt(true, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TFrameRangeCondition condition(61, 110, -1), if (c.iButtonPressCounter == 0 && c.gbCommand_WasOn(c.iButtonPressID, 6, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; c.Stun_ChangeTarget(-200.0f, -1); c.DisplayButtonPressPrompt(false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TFrameRangeCondition condition(111, 111, 0), if (c.iButtonPressCounter == 0) { c.DisplayButtonPressPrompt(false, -1); } c.Grapple_Release(); c.Swarm_ClaimOrUnClaimBone(false, c.swarmAttachID, c.swarmID);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TFrameRangeCondition condition(112, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_Swarm_Remove_Head, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_GA_Swarm_Remove_Head) short sq_idx_GA_Swarm_Remove_RightArm; // FUNCTION: SHH 0x10b8a9f0 // FUNCTION: SHH 0x10b8aa40 // FUNCTION: SHH 0x10b8aae0 // FUNCTION: SHH 0x10b8ad00 // FUNCTION: SHH 0x10b8ad20 // FUNCTION: SHH 0x10b8ade0 // FUNCTION: SHH 0x10b8ae10 // FUNCTION: SHH 0x10b8ae40 // FUNCTION: SHH 0x10b8ae60 // FUNCTION: SHH 0x10b8ae90 // FUNCTION: SHH 0x10b8af00 // FUNCTION: SHH 0x10b8af60 // FUNCTION: SHH 0x10b8af80
SCRIPT_SEQUENCE(seq_GA_Swarm_Remove_RightArm, char_script_Human, "GA_Swarm_Remove_RightArm", sq_idx_GA_Swarm_Remove_RightArm) SCRIPT_SEQUENCE_INIT(seq_GA_Swarm_Remove_RightArm) m_ScriptBinds.Add(TString("charSwarm")); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_animName = "GA_Grapple_BugRemove_RightArm_MoCp"; SCRIPT_SEQUENCE_EVENTS(seq_GA_Swarm_Remove_RightArm) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.swarmAttachID = c.Swarm_GetNextOccupiedAttachment(-1); c.swarmID = c.Swarm_GetBugOnAttachment(c.swarmAttachID); c.Swarm_DetachBugOnAttachment(c.swarmAttachID); c.Swarm_ClaimOrUnClaimBone(true, c.swarmAttachID, c.swarmID); c.Target_Trans("GR_Swarm_Remove_RightArm", 0, 0, false, c.swarmID, 1.0f, false, 0); c.Grapple_GrabTarget(c.swarmID, false, false, false); c.iButtonPressCounter = 0;) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TFrameRangeCondition condition(0, 49, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.DisplayButtonPressPrompt(true, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TFrameRangeCondition condition(51, 80, -1), if (c.iButtonPressCounter == 0 && c.gbCommand_WasOn(c.iButtonPressID, 6, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; c.Stun_ChangeTarget(-200.0f, -1); c.DisplayButtonPressPrompt(false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TFrameRangeCondition condition(81, 81, 0), if (c.iButtonPressCounter == 0) { c.DisplayButtonPressPrompt(false, -1); } c.Grapple_Release(); c.Swarm_ClaimOrUnClaimBone(false, c.swarmAttachID, c.swarmID);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TFrameRangeCondition condition(82, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_Swarm_Remove_RightArm, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_GA_Swarm_Remove_RightArm) short sq_idx_GA_Swarm_Remove_LeftArm; // FUNCTION: SHH 0x10b8afb0 // FUNCTION: SHH 0x10b8b000 // FUNCTION: SHH 0x10b8b0a0 // FUNCTION: SHH 0x10b8b2c0 // FUNCTION: SHH 0x10b8b2e0 // FUNCTION: SHH 0x10b8b3a0 // FUNCTION: SHH 0x10b8b3d0 // FUNCTION: SHH 0x10b8b400 // FUNCTION: SHH 0x10b8b420 // FUNCTION: SHH 0x10b8b450 // FUNCTION: SHH 0x10b8b4c0 // FUNCTION: SHH 0x10b8b520 // FUNCTION: SHH 0x10b8b540
SCRIPT_SEQUENCE(seq_GA_Swarm_Remove_LeftArm, char_script_Human, "GA_Swarm_Remove_LeftArm", sq_idx_GA_Swarm_Remove_LeftArm) SCRIPT_SEQUENCE_INIT(seq_GA_Swarm_Remove_LeftArm) m_ScriptBinds.Add(TString("charSwarm")); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_animName = "GA_Grapple_BugRemove_LeftArm"; SCRIPT_SEQUENCE_EVENTS(seq_GA_Swarm_Remove_LeftArm) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.swarmAttachID = c.Swarm_GetNextOccupiedAttachment(-1); c.swarmID = c.Swarm_GetBugOnAttachment(c.swarmAttachID); c.Swarm_DetachBugOnAttachment(c.swarmAttachID); c.Swarm_ClaimOrUnClaimBone(true, c.swarmAttachID, c.swarmID); c.Target_Trans("GR_Swarm_Remove_LeftArm", 0, 0, false, c.swarmID, 1.0f, false, 0); c.Grapple_GrabTarget(c.swarmID, false, false, false); c.iButtonPressCounter = 0;) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TFrameRangeCondition condition(0, 65, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TFrameRangeCondition condition(66, 66, 0), c.DisplayButtonPressPrompt(true, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TFrameRangeCondition condition(67, 116, -1), if (c.iButtonPressCounter == 0 && c.gbCommand_WasOn(c.iButtonPressID, 6, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; c.Stun_ChangeTarget(-200.0f, -1); c.DisplayButtonPressPrompt(false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TFrameRangeCondition condition(117, 117, 0), if (c.iButtonPressCounter == 0) { c.DisplayButtonPressPrompt(false, -1); } c.Grapple_Release(); c.Swarm_ClaimOrUnClaimBone(false, c.swarmAttachID, c.swarmID);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TFrameRangeCondition condition(118, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_Swarm_Remove_LeftArm, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_GA_Swarm_Remove_LeftArm) short sq_idx_GA_Swarm_Remove_RightLeg; // FUNCTION: SHH 0x10b8b570 // FUNCTION: SHH 0x10b8b5c0 // FUNCTION: SHH 0x10b8b660 // FUNCTION: SHH 0x10b8b880 // FUNCTION: SHH 0x10b8b8a0 // FUNCTION: SHH 0x10b8b960 // FUNCTION: SHH 0x10b8b990 // FUNCTION: SHH 0x10b8b9c0 // FUNCTION: SHH 0x10b8b9e0 // FUNCTION: SHH 0x10b8ba10 // FUNCTION: SHH 0x10b8ba80 // FUNCTION: SHH 0x10b8bae0 // FUNCTION: SHH 0x10b8bb00
SCRIPT_SEQUENCE(seq_GA_Swarm_Remove_RightLeg, char_script_Human, "GA_Swarm_Remove_RightLeg", sq_idx_GA_Swarm_Remove_RightLeg) SCRIPT_SEQUENCE_INIT(seq_GA_Swarm_Remove_RightLeg) m_ScriptBinds.Add(TString("charSwarm")); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_animName = "GA_Grapple_BugRemove_RightLeg"; SCRIPT_SEQUENCE_EVENTS(seq_GA_Swarm_Remove_RightLeg) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.swarmAttachID = c.Swarm_GetNextOccupiedAttachment(-1); c.swarmID = c.Swarm_GetBugOnAttachment(c.swarmAttachID); c.Swarm_DetachBugOnAttachment(c.swarmAttachID); c.Swarm_ClaimOrUnClaimBone(true, c.swarmAttachID, c.swarmID); c.Target_Trans("GR_Swarm_Remove_RightLeg", 0, 0, false, c.swarmID, 1.0f, false, 0); c.Grapple_GrabTarget(c.swarmID, false, false, false); c.iButtonPressCounter = 0;) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TFrameRangeCondition condition(0, 69, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TFrameRangeCondition condition(70, 70, 0), c.DisplayButtonPressPrompt(true, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TFrameRangeCondition condition(71, 120, -1), if (c.iButtonPressCounter == 0 && c.gbCommand_WasOn(c.iButtonPressID, 6, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; c.Stun_ChangeTarget(-200.0f, -1); c.DisplayButtonPressPrompt(false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TFrameRangeCondition condition(121, 121, 0), if (c.iButtonPressCounter == 0) { c.DisplayButtonPressPrompt(false, -1); } c.Grapple_Release(); c.Swarm_ClaimOrUnClaimBone(false, c.swarmAttachID, c.swarmID);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TFrameRangeCondition condition(122, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_Swarm_Remove_RightLeg, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_GA_Swarm_Remove_RightLeg) short sq_idx_GA_Swarm_Remove_LeftLeg; // FUNCTION: SHH 0x10b8bb30 // FUNCTION: SHH 0x10b8bb80 // FUNCTION: SHH 0x10b8bc20 // FUNCTION: SHH 0x10b8be40 // FUNCTION: SHH 0x10b8be60 // FUNCTION: SHH 0x10b8bf20 // FUNCTION: SHH 0x10b8bf50 // FUNCTION: SHH 0x10b8bf80 // FUNCTION: SHH 0x10b8bfa0 // FUNCTION: SHH 0x10b8bfd0 // FUNCTION: SHH 0x10b8c040 // FUNCTION: SHH 0x10b8c0a0 // FUNCTION: SHH 0x10b8c0c0
SCRIPT_SEQUENCE(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, "GA_Swarm_Remove_LeftLeg", sq_idx_GA_Swarm_Remove_LeftLeg) SCRIPT_SEQUENCE_INIT(seq_GA_Swarm_Remove_LeftLeg) m_ScriptBinds.Add(TString("charSwarm")); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_animName = "GA_Grapple_BugRemove_LeftLeg"; SCRIPT_SEQUENCE_EVENTS(seq_GA_Swarm_Remove_LeftLeg) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.swarmAttachID = c.Swarm_GetNextOccupiedAttachment(-1); c.swarmID = c.Swarm_GetBugOnAttachment(c.swarmAttachID); c.Swarm_DetachBugOnAttachment(c.swarmAttachID); c.Swarm_ClaimOrUnClaimBone(true, c.swarmAttachID, c.swarmID); c.Target_Trans("GR_Swarm_Remove_LeftLeg", 0, 0, false, c.swarmID, 1.0f, false, 0); c.Grapple_GrabTarget(c.swarmID, false, false, false); c.iButtonPressCounter = 0;) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TFrameRangeCondition condition(0, 54, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TFrameRangeCondition condition(55, 55, 0), c.DisplayButtonPressPrompt(true, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TFrameRangeCondition condition(56, 105, -1), if (c.iButtonPressCounter == 0 && c.gbCommand_WasOn(c.iButtonPressID, 6, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; c.Stun_ChangeTarget(-200.0f, -1); c.DisplayButtonPressPrompt(false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TFrameRangeCondition condition(106, 106, 0), if (c.iButtonPressCounter == 0) { c.DisplayButtonPressPrompt(false, -1); } c.Grapple_Release(); c.Swarm_ClaimOrUnClaimBone(false, c.swarmAttachID, c.swarmID);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TFrameRangeCondition condition(107, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_Swarm_Remove_LeftLeg, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_GA_Swarm_Remove_LeftLeg) short sq_idx_GA_Swarm_Remove_RightLeg2; // FUNCTION: SHH 0x10b8c0f0 // FUNCTION: SHH 0x10b8c140 // FUNCTION: SHH 0x10b8c1e0 // FUNCTION: SHH 0x10b8c400 // FUNCTION: SHH 0x10b8c420 // FUNCTION: SHH 0x10b8c4e0 // FUNCTION: SHH 0x10b8c510 // FUNCTION: SHH 0x10b8c540 // FUNCTION: SHH 0x10b8c560 // FUNCTION: SHH 0x10b8c590 // FUNCTION: SHH 0x10b8c600 // FUNCTION: SHH 0x10b8c660 // FUNCTION: SHH 0x10b8c680
SCRIPT_SEQUENCE(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, "GA_Swarm_Remove_RightLeg2", sq_idx_GA_Swarm_Remove_RightLeg2) SCRIPT_SEQUENCE_INIT(seq_GA_Swarm_Remove_RightLeg2) m_ScriptBinds.Add(TString("charSwarm")); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_animName = "GA_Grapple_BugRemove_RightLeg2"; SCRIPT_SEQUENCE_EVENTS(seq_GA_Swarm_Remove_RightLeg2) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.swarmAttachID = c.Swarm_GetNextOccupiedAttachment(-1); c.swarmID = c.Swarm_GetBugOnAttachment(c.swarmAttachID); c.Swarm_DetachBugOnAttachment(c.swarmAttachID); c.Swarm_ClaimOrUnClaimBone(true, c.swarmAttachID, c.swarmID); c.Target_Trans("GR_Swarm_Remove_RightLeg2", 0, 0, false, c.swarmID, 1.0f, false, 0); c.Grapple_GrabTarget(c.swarmID, false, false, false); c.iButtonPressCounter = 0;) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TFrameRangeCondition condition(0, 57, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TFrameRangeCondition condition(58, 58, 0), c.DisplayButtonPressPrompt(true, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TFrameRangeCondition condition(59, 108, -1), if (c.iButtonPressCounter == 0 && c.gbCommand_WasOn(c.iButtonPressID, 6, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; c.Stun_ChangeTarget(-200.0f, -1); c.DisplayButtonPressPrompt(false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TFrameRangeCondition condition(109, 109, 0), if (c.iButtonPressCounter == 0) { c.DisplayButtonPressPrompt(false, -1); } c.Grapple_Release(); c.Swarm_ClaimOrUnClaimBone(false, c.swarmAttachID, c.swarmID);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TFrameRangeCondition condition(110, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_Swarm_Remove_RightLeg2, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_GA_Swarm_Remove_RightLeg2) short sq_idx_GA_Swarm_Remove_LeftLeg2; // FUNCTION: SHH 0x10b8c6b0 // FUNCTION: SHH 0x10b8c700 // FUNCTION: SHH 0x10b8c7a0 // FUNCTION: SHH 0x10b8c9c0 // FUNCTION: SHH 0x10b8c9e0 // FUNCTION: SHH 0x10b8caa0 // FUNCTION: SHH 0x10b8cad0 // FUNCTION: SHH 0x10b8cb00 // FUNCTION: SHH 0x10b8cb20 // FUNCTION: SHH 0x10b8cb50 // FUNCTION: SHH 0x10b8cbc0 // FUNCTION: SHH 0x10b8cc20 // FUNCTION: SHH 0x10b8cc40
SCRIPT_SEQUENCE(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, "GA_Swarm_Remove_LeftLeg2", sq_idx_GA_Swarm_Remove_LeftLeg2) SCRIPT_SEQUENCE_INIT(seq_GA_Swarm_Remove_LeftLeg2) m_ScriptBinds.Add(TString("charSwarm")); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_animName = "GA_Grapple_BugRemove_LeftLeg2"; SCRIPT_SEQUENCE_EVENTS(seq_GA_Swarm_Remove_LeftLeg2) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.swarmAttachID = c.Swarm_GetNextOccupiedAttachment(-1); c.swarmID = c.Swarm_GetBugOnAttachment(c.swarmAttachID); c.Swarm_DetachBugOnAttachment(c.swarmAttachID); c.Swarm_ClaimOrUnClaimBone(true, c.swarmAttachID, c.swarmID); c.Target_Trans("GR_Swarm_Remove_LeftLeg2", 0, 0, false, c.swarmID, 1.0f, false, 0); c.Grapple_GrabTarget(c.swarmID, false, false, false); c.iButtonPressCounter = 0;) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TFrameRangeCondition condition(0, 65, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TFrameRangeCondition condition(66, 66, 0), c.DisplayButtonPressPrompt(true, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TFrameRangeCondition condition(67, 116, -1), if (c.iButtonPressCounter == 0 && c.gbCommand_WasOn(c.iButtonPressID, 6, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; c.Stun_ChangeTarget(-200.0f, -1); c.DisplayButtonPressPrompt(false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TFrameRangeCondition condition(117, 117, 0), if (c.iButtonPressCounter == 0) { c.DisplayButtonPressPrompt(false, -1); } c.Grapple_Release(); c.Swarm_ClaimOrUnClaimBone(false, c.swarmAttachID, c.swarmID);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TFrameRangeCondition condition(118, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_GA_Swarm_Remove_LeftLeg2) // FUNCTION: SHH 0x10b8cc70 // FUNCTION: SHH 0x10b8ccc0 // FUNCTION: SHH 0x10b8cd60 // FUNCTION: SHH 0x10b8cf80 // FUNCTION: SHH 0x10b8cfa0 // FUNCTION: SHH 0x10b8d060 // FUNCTION: SHH 0x10b8d090 // FUNCTION: SHH 0x10b8d0c0 // FUNCTION: SHH 0x10b8d0e0 // FUNCTION: SHH 0x10b8d110 // FUNCTION: SHH 0x10b8d180 // FUNCTION: SHH 0x10b8d1e0 // FUNCTION: SHH 0x10b8d200













// A Feral pounces on the character and goes for his arm. This is the victim's half of the grapple; the Feral's
// sequences (ending in _GA) lead it on. The victim's growing collision bounds are on meanwhile.
short sq_idx_Feral_ArmMaul_Takedown_Knife_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Takedown_Knife_GR, char_script_Human, "Feral_ArmMaul_Takedown_Knife_GR", sq_idx_Feral_ArmMaul_Takedown_Knife_GR) // FUNCTION: SHH 0x10b8d230

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Takedown_Knife_GR) // FUNCTION: SHH 0x10b8d280
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_FRL_ArmMaul_Pounce_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Takedown_Knife_GR) // FUNCTION: SHH 0x10b8d330
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_Knife_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8d410
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.SnapFriction();

		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x10b8d430
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10b8d470


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b8d4a0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_Knife_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8d4d0
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Takedown_Knife_GR, char_script_Human) // FUNCTION: SHH 0x10b8d4f0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Takedown_Knife_GR)

// The Feral shakes the victim's arm. Used for every weapon, not only the knife. Costs 0.6 health per update,
// tears the arm open twice and counts the button presses; three of them let the victim strike back.
short sq_idx_Feral_ArmMaul_Shake_Knife_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, "Feral_ArmMaul_Shake_Knife_GR", sq_idx_Feral_ArmMaul_Shake_Knife_GR) // FUNCTION: SHH 0x10b8d520

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Shake_Knife_GR) // FUNCTION: SHH 0x10b8d570
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_Shake_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Shake_Knife_GR) // FUNCTION: SHH 0x10b8d630
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8d840
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8d860


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8d880


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, TFrameRangeCondition condition(0, 1, -1), ) // FUNCTION: SHH 0x10b8d8a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, TFrameRangeCondition condition(2, 2, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x10000000, TIDStringLiteral("ArmTear"), TIDStringLiteral("bind_leftforearmroll"));) // FUNCTION: SHH 0x10b8d8c0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, TFrameRangeCondition condition(3, 40, -1), ) // FUNCTION: SHH 0x10b8d9b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, TFrameRangeCondition condition(41, 41, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x10000000, TIDStringLiteral("ArmTear"), TIDStringLiteral("bind_leftforearmroll"));) // FUNCTION: SHH 0x10b8d9d0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, TFrameRangeCondition condition(42, -1, -1), ) // FUNCTION: SHH 0x10b8dac0
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human) // FUNCTION: SHH 0x10b8dae0
	c.Damage(0.6f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Shake_Knife_GR)

// The victim strikes the Feral for the first time, with any weapon that has no version of its own below. Counts
// the button presses: 8 knock the Feral off, 3 lead to a second strike, fewer go back to the arm shake.
short sq_idx_Feral_ArmMaul_Knife_Hit_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Knife_Hit_GR, char_script_Human, "Feral_ArmMaul_Knife_Hit_GR", sq_idx_Feral_ArmMaul_Knife_Hit_GR) // FUNCTION: SHH 0x10b8db50

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Knife_Hit_GR) // FUNCTION: SHH 0x10b8dba0
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Knife_Hit_GR) // FUNCTION: SHH 0x10b8dc60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8dd20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8dd40


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8dd60


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8dd80
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Knife_Hit_GR, char_script_Human) // FUNCTION: SHH 0x10b8dda0
	c.Damage(0.06f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Knife_Hit_GR)

// Second knife strike at the Feral on the arm. Here 6 button presses knock it off, 3 lead to the third strike,
// and fewer go back to the arm shake.
short sq_idx_Feral_ArmMaul_Knife_Hit2_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Knife_Hit2_GR, char_script_Human, "Feral_ArmMaul_Knife_Hit2_GR", sq_idx_Feral_ArmMaul_Knife_Hit2_GR) // FUNCTION: SHH 0x10b8de10

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Knife_Hit2_GR) // FUNCTION: SHH 0x10b8de60
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Knife_Hit2_GR) // FUNCTION: SHH 0x10b8df20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit2_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8dfe0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit2_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8e000


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit2_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8e020


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit2_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8e040
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Knife_Hit2_GR, char_script_Human) // FUNCTION: SHH 0x10b8e060
	c.Damage(0.06f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Knife_Hit2_GR)

// Third knife strike at the Feral on the arm. Ends in knocking it off, unless the victim is Alex with 1 health
// or less: then the finisher follows. Lets go of the grapple at the end and costs no more health.
short sq_idx_Feral_ArmMaul_Knife_Hit3_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Knife_Hit3_GR, char_script_Human, "Feral_ArmMaul_Knife_Hit3_GR", sq_idx_Feral_ArmMaul_Knife_Hit3_GR) // FUNCTION: SHH 0x10b8e0d0

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Knife_Hit3_GR) // FUNCTION: SHH 0x10b8e120
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Knife_Hit3_GR) // FUNCTION: SHH 0x10b8e1e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit3_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8e2a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit3_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8e2c0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit3_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Grapple_Release();) // FUNCTION: SHH 0x10b8e2e0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit3_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8e300
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Knife_Hit3_GR, char_script_Human) // FUNCTION: SHH 0x10b8e320


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Knife_Hit3_GR)

// The victim strikes the Feral on the arm for the first time with a pipe, an axe or the sword. Health loss and
// button presses count as in the knife version.
short sq_idx_Feral_ArmMaul_Pipe_Hit_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Pipe_Hit_GR, char_script_Human, "Feral_ArmMaul_Pipe_Hit_GR", sq_idx_Feral_ArmMaul_Pipe_Hit_GR) // FUNCTION: SHH 0x10b8e350

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Pipe_Hit_GR) // FUNCTION: SHH 0x10b8e3a0
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Pipe";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Pipe_Hit_GR) // FUNCTION: SHH 0x10b8e460
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8e520
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8e540


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8e560


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8e580
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Pipe_Hit_GR, char_script_Human) // FUNCTION: SHH 0x10b8e5a0
	c.Damage(0.06f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Pipe_Hit_GR)

// Second strike with the pipe, axe or sword at the Feral on the arm. Costs a little health and counts the
// button presses, like the second knife strike.
short sq_idx_Feral_ArmMaul_Pipe_Hit2_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Pipe_Hit2_GR, char_script_Human, "Feral_ArmMaul_Pipe_Hit2_GR", sq_idx_Feral_ArmMaul_Pipe_Hit2_GR) // FUNCTION: SHH 0x10b8e610

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Pipe_Hit2_GR) // FUNCTION: SHH 0x10b8e660
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Pipe";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Pipe_Hit2_GR) // FUNCTION: SHH 0x10b8e720
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit2_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8e7e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit2_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8e800


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit2_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8e820


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit2_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8e840
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Pipe_Hit2_GR, char_script_Human) // FUNCTION: SHH 0x10b8e860
	c.Damage(0.06f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Pipe_Hit2_GR)

// Third strike with the pipe, axe or sword. Ends in knocking the Feral off, unless the victim is Alex with 1
// health or less: then the finisher follows. Lets go of the grapple at the end.
short sq_idx_Feral_ArmMaul_Pipe_Hit3_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Pipe_Hit3_GR, char_script_Human, "Feral_ArmMaul_Pipe_Hit3_GR", sq_idx_Feral_ArmMaul_Pipe_Hit3_GR) // FUNCTION: SHH 0x10b8e8d0

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Pipe_Hit3_GR) // FUNCTION: SHH 0x10b8e920
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Pipe";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Pipe_Hit3_GR) // FUNCTION: SHH 0x10b8e9e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit3_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8eaa0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit3_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8eac0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit3_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Grapple_Release();) // FUNCTION: SHH 0x10b8eae0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit3_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8eb00
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Pipe_Hit3_GR, char_script_Human) // FUNCTION: SHH 0x10b8eb20


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Pipe_Hit3_GR)



// The victim strikes the Feral on the arm for the first time with a shotgun or rifle. Health loss and button
// presses count as in the knife version.
short sq_idx_Feral_ArmMaul_Shotgun_Hit_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Shotgun_Hit_GR, char_script_Human, "Feral_ArmMaul_Shotgun_Hit_GR", sq_idx_Feral_ArmMaul_Shotgun_Hit_GR) // FUNCTION: SHH 0x10b8eb50

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Shotgun_Hit_GR) // FUNCTION: SHH 0x10b8eba0
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Shotgun";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Shotgun_Hit_GR) // FUNCTION: SHH 0x10b8ec60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8ed20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8ed40


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8ed60


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8ed80
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Shotgun_Hit_GR, char_script_Human) // FUNCTION: SHH 0x10b8eda0
	c.Damage(0.06f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Shotgun_Hit_GR)

// Second strike with the shotgun or rifle at the Feral on the arm. Costs a little health and counts the button
// presses, like the second knife strike.
short sq_idx_Feral_ArmMaul_Shotgun_Hit2_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Shotgun_Hit2_GR, char_script_Human, "Feral_ArmMaul_Shotgun_Hit2_GR", sq_idx_Feral_ArmMaul_Shotgun_Hit2_GR) // FUNCTION: SHH 0x10b8ee10

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Shotgun_Hit2_GR) // FUNCTION: SHH 0x10b8ee60
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Shotgun";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Shotgun_Hit2_GR) // FUNCTION: SHH 0x10b8ef20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit2_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8efe0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit2_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8f000


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit2_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8f020


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit2_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8f040
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Shotgun_Hit2_GR, char_script_Human) // FUNCTION: SHH 0x10b8f060
	c.Damage(0.06f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Shotgun_Hit2_GR)

// Third strike with the shotgun or rifle. Ends in knocking the Feral off, unless the victim is Alex with 1
// health or less: then the finisher follows. Lets go of the grapple at the end.
short sq_idx_Feral_ArmMaul_Shotgun_Hit3_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Shotgun_Hit3_GR, char_script_Human, "Feral_ArmMaul_Shotgun_Hit3_GR", sq_idx_Feral_ArmMaul_Shotgun_Hit3_GR) // FUNCTION: SHH 0x10b8f0d0

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Shotgun_Hit3_GR) // FUNCTION: SHH 0x10b8f120
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Shotgun";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Shotgun_Hit3_GR) // FUNCTION: SHH 0x10b8f1e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit3_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8f2a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit3_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8f2c0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit3_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Grapple_Release();) // FUNCTION: SHH 0x10b8f2e0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit3_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8f300
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Shotgun_Hit3_GR, char_script_Human) // FUNCTION: SHH 0x10b8f320

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Shotgun_Hit3_GR)


// The victim knocks the Feral off the arm, with the same clip for every weapon. He takes the lead in the
// grapple, lets go at frame 73 and then gets up from his back.
short sq_idx_Feral_ArmMaul_Knockoff_Knife_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Knockoff_Knife_GR, char_script_Human, "Feral_ArmMaul_Knockoff_Knife_GR", sq_idx_Feral_ArmMaul_Knockoff_Knife_GR) // FUNCTION: SHH 0x10b8f350

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Knockoff_Knife_GR) // FUNCTION: SHH 0x10b8f3a0
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GR_FRL_ArmMaul_KnockOff_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Knockoff_Knife_GR) // FUNCTION: SHH 0x10b8f450
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_Knife_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8f5b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false);) // FUNCTION: SHH 0x10b8f5d0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_GetUp, 10, 0, false);) // FUNCTION: SHH 0x10b8f600


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_Knife_GR, char_script_Human, TFrameRangeCondition condition(0, 72, -1), ) // FUNCTION: SHH 0x10b8f630
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_Knife_GR, char_script_Human, TFrameRangeCondition condition(73, 73, 0), c.Grapple_Release();) // FUNCTION: SHH 0x10b8f650


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_Knife_GR, char_script_Human, TFrameRangeCondition condition(74, -1, -1), ) // FUNCTION: SHH 0x10b8f670
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Knockoff_Knife_GR, char_script_Human) // FUNCTION: SHH 0x10b8f690

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Knockoff_Knife_GR)

// The Feral kills the victim it holds by the arm: it tears the throat at frame 60. The inventory wheel is
// disabled from then on until the sequence ends. Leads to the death idle.
short sq_idx_Feral_ArmMaul_Finisher_Knife_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Finisher_Knife_GR, char_script_Human, "Feral_ArmMaul_Finisher_Knife_GR", sq_idx_Feral_ArmMaul_Finisher_Knife_GR) // FUNCTION: SHH 0x10b8f6c0

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Finisher_Knife_GR) // FUNCTION: SHH 0x10b8f710
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Finisher_Knife_GR) // FUNCTION: SHH 0x10b8f7d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_Knife_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8f930
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_ArmMaul_Death_Idle_GR, 0, 0, false);) // FUNCTION: SHH 0x10b8f950


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_DisableInventoryWheel(false);) // FUNCTION: SHH 0x10b8f980
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_Knife_GR, char_script_Human, TFrameRangeCondition condition(0, 59, -1), ) // FUNCTION: SHH 0x10b8f9a0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_Knife_GR, char_script_Human, TFrameRangeCondition condition(60, 60, 0), c.Hud_DisableInventoryWheel(true); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Throat_Tear"), TIDStringLiteral("bind_neck1"));) SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_Knife_GR, char_script_Human, TFrameRangeCondition condition(61, 125, -1), ) // FUNCTION: SHH 0x10b8f9c0 // FUNCTION: SHH 0x10b8fac0
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Finisher_Knife_GR, char_script_Human) // FUNCTION: SHH 0x10b8fae0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Finisher_Knife_GR)

// The victim lies dead after the arm finisher. Kills the character on entry, without the normal death
// animation.
short sq_idx_Feral_ArmMaul_Death_Idle_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Death_Idle_GR, char_script_Human, "Feral_ArmMaul_Death_Idle_GR", sq_idx_Feral_ArmMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b8fb10

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b8fb60
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_FRL_ArmMaul_DeathIdle";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b8fc00

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Death_Idle_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8fca0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Death_Idle_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10b8fcc0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Death_Idle_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8fce0
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Death_Idle_GR, char_script_Human) // FUNCTION: SHH 0x10b8fd00

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Death_Idle_GR)





// A Feral pounces on the character from the front, knife version. The victim stops sliding and his growing
// collision bounds are on; the Feral's own sequence leads on.
short sq_idx_Feral_FaceMaul_Takedown_Knife_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Takedown_Knife_GR, char_script_Human, "Feral_FaceMaul_Takedown_Knife_GR", sq_idx_Feral_FaceMaul_Takedown_Knife_GR) // FUNCTION: SHH 0x10b8fd30

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Takedown_Knife_GR) // FUNCTION: SHH 0x10b8fd80
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_FRL_FrontMaul_Pounce_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Takedown_Knife_GR) // FUNCTION: SHH 0x10b8fe30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Knife_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8fef0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.SnapFriction();

		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x10b8ff10
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10b8ff50


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Knife_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8ff80
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Takedown_Knife_GR, char_script_Human) // FUNCTION: SHH 0x10b8ffa0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Takedown_Knife_GR)

// The Feral bites at the face of a victim on the ground, with blood from the neck. Costs 0.3 health per update
// and counts the button presses; five knock the Feral off. Also used when no other weapon set fits.
short sq_idx_Feral_FaceMaul_Shake_Knife_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Shake_Knife_GR, char_script_Human, "Feral_FaceMaul_Shake_Knife_GR", sq_idx_Feral_FaceMaul_Shake_Knife_GR) // FUNCTION: SHH 0x10b8ffd0

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Shake_Knife_GR) // FUNCTION: SHH 0x10b90020
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_FrontMaul_Shake_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Shake_Knife_GR) // FUNCTION: SHH 0x10b900e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Knife_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b90220
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), char_script_BaseCharacter::iButtonPressCounter = 0; GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NeckSpurt"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10b90240



	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Knife_GR, char_script_Human, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x10b90340
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Knife_GR, char_script_Human, TFrameRangeCondition condition(40, 40, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NeckSpurt"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10b90360


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Knife_GR, char_script_Human, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x10b90450
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Shake_Knife_GR, char_script_Human) // FUNCTION: SHH 0x10b90470
	c.Damage(0.3f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Shake_Knife_GR)

// The victim knocks the Feral off his face, lets go of it and gets up from his back. For a knife, a pistol,
// bare hands and any weapon without a version of its own.
short sq_idx_Feral_FaceMaul_Knockoff_Knife_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Knockoff_Knife_GR, char_script_Human, "Feral_FaceMaul_Knockoff_Knife_GR", sq_idx_Feral_FaceMaul_Knockoff_Knife_GR) // FUNCTION: SHH 0x10b904e0

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Knockoff_Knife_GR) // FUNCTION: SHH 0x10b90530
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GR_FRL_FrontMaul_KnockOff_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Knockoff_Knife_GR) // FUNCTION: SHH 0x10b905e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Knife_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b906c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false);) // FUNCTION: SHH 0x10b906e0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Grapple_Release();) // FUNCTION: SHH 0x10b90710


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_GetUp, 10, 0, false);) // FUNCTION: SHH 0x10b90730


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Knife_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b90760
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Knockoff_Knife_GR, char_script_Human) // FUNCTION: SHH 0x10b90780

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Knockoff_Knife_GR)

// A Feral pounces on the character from the front, pipe version. Apart from the clip it is the same as the
// knife version.
short sq_idx_Feral_FaceMaul_Takedown_Pipe_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Takedown_Pipe_GR, char_script_Human, "Feral_FaceMaul_Takedown_Pipe_GR", sq_idx_Feral_FaceMaul_Takedown_Pipe_GR) // FUNCTION: SHH 0x10b907b0

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Takedown_Pipe_GR) // FUNCTION: SHH 0x10b90800
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_FRL_FrontMaul_Pounce_Pipe";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Takedown_Pipe_GR) // FUNCTION: SHH 0x10b908b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Pipe_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b90970
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x10b90990
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10b909d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Pipe_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b90a00


SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Takedown_Pipe_GR, char_script_Human) // FUNCTION: SHH 0x10b90a20

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Takedown_Pipe_GR)

// The Feral bites at the face of a victim who holds a pipe, an axe or the sword. Health loss, blood and button
// presses are the same as in the knife version, but the press counter is not reset on entry.
short sq_idx_Feral_FaceMaul_Shake_Pipe_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Shake_Pipe_GR, char_script_Human, "Feral_FaceMaul_Shake_Pipe_GR", sq_idx_Feral_FaceMaul_Shake_Pipe_GR) // FUNCTION: SHH 0x10b90a50

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Shake_Pipe_GR) // FUNCTION: SHH 0x10b90aa0
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_FrontMaul_Shake_Pipe";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Shake_Pipe_GR) // FUNCTION: SHH 0x10b90b60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Pipe_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b90ca0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NeckSpurt"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10b90cc0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Pipe_GR, char_script_Human, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x10b90db0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Pipe_GR, char_script_Human, TFrameRangeCondition condition(40, 40, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NeckSpurt"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10b90dd0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Pipe_GR, char_script_Human, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x10b90ec0
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Shake_Pipe_GR, char_script_Human) // FUNCTION: SHH 0x10b90ee0
	c.Damage(0.3f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Shake_Pipe_GR)

// The victim knocks the Feral off his face with the pipe, axe or sword, lets go of it and gets up from his
// back.
short sq_idx_Feral_FaceMaul_Knockoff_Pipe_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Knockoff_Pipe_GR, char_script_Human, "Feral_FaceMaul_Knockoff_Pipe_GR", sq_idx_Feral_FaceMaul_Knockoff_Pipe_GR) // FUNCTION: SHH 0x10b90f50

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Knockoff_Pipe_GR) // FUNCTION: SHH 0x10b90fa0
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GR_FRL_FrontMaul_KnockOff_Pipe";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Knockoff_Pipe_GR) // FUNCTION: SHH 0x10b91050
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Pipe_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b91130
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false);) // FUNCTION: SHH 0x10b91150



	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Grapple_Release();) // FUNCTION: SHH 0x10b91180


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_GetUp, 10, 0, false);) // FUNCTION: SHH 0x10b911a0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Pipe_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b911d0
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Knockoff_Pipe_GR, char_script_Human) // FUNCTION: SHH 0x10b911f0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Knockoff_Pipe_GR)

// A Feral pounces on the character from the front, shotgun version. Apart from the clip it is the same as the
// knife version.
short sq_idx_Feral_FaceMaul_Takedown_Shotgun_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Takedown_Shotgun_GR, char_script_Human, "Feral_FaceMaul_Takedown_Shotgun_GR", sq_idx_Feral_FaceMaul_Takedown_Shotgun_GR) // FUNCTION: SHH 0x10b91220

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Takedown_Shotgun_GR) // FUNCTION: SHH 0x10b91270
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_FRL_FrontMaul_Pounce_Shotgun";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Takedown_Shotgun_GR) // FUNCTION: SHH 0x10b91320
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Shotgun_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b913e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Shotgun_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x10b91400
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Shotgun_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10b91440
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Shotgun_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b91470


SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Takedown_Shotgun_GR, char_script_Human) // FUNCTION: SHH 0x10b91490

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Takedown_Shotgun_GR)

// The Feral bites at the face of a victim who holds a shotgun or rifle. Health loss, blood and button presses
// are the same as in the pipe version.
short sq_idx_Feral_FaceMaul_Shake_Shotgun_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Shake_Shotgun_GR, char_script_Human, "Feral_FaceMaul_Shake_Shotgun_GR", sq_idx_Feral_FaceMaul_Shake_Shotgun_GR) // FUNCTION: SHH 0x10b914c0

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Shake_Shotgun_GR) // FUNCTION: SHH 0x10b91510
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_FrontMaul_Shake_Shotgun";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Shake_Shotgun_GR) // FUNCTION: SHH 0x10b915d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Shotgun_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b91710
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Shotgun_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NeckSpurt"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10b91730


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Shotgun_GR, char_script_Human, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x10b91820
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Shotgun_GR, char_script_Human, TFrameRangeCondition condition(40, 40, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NeckSpurt"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10b91840


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Shotgun_GR, char_script_Human, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x10b91930
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Shake_Shotgun_GR, char_script_Human) // FUNCTION: SHH 0x10b91950
	c.Damage(0.3f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Shake_Shotgun_GR)


// The victim knocks the Feral off his face with the shotgun or rifle, lets go of it and gets up from his back.
short sq_idx_Feral_FaceMaul_Knockoff_Shotgun_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Knockoff_Shotgun_GR, char_script_Human, "Feral_FaceMaul_Knockoff_Shotgun_GR", sq_idx_Feral_FaceMaul_Knockoff_Shotgun_GR) // FUNCTION: SHH 0x10b919c0

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Knockoff_Shotgun_GR) // FUNCTION: SHH 0x10b91a10
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GR_FRL_FrontMaul_KnockOff_Shotgun";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Knockoff_Shotgun_GR) // FUNCTION: SHH 0x10b91ac0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Shotgun_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b91ba0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Shotgun_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false);) // FUNCTION: SHH 0x10b91bc0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Shotgun_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Grapple_Release();) // FUNCTION: SHH 0x10b91bf0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Shotgun_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_GetUp, 10, 0, false);) // FUNCTION: SHH 0x10b91c10


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Shotgun_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b91c40
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Knockoff_Shotgun_GR, char_script_Human) // FUNCTION: SHH 0x10b91c60

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Knockoff_Shotgun_GR)

// The Feral kills a victim from the front who holds a knife, a pistol, nothing or a weapon without a version of
// its own: it tears the throat at frame 48, where the grapple ends. Leads to the death idle.
short sq_idx_Feral_FaceMaul_Finisher_GR_Knife;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Finisher_GR_Knife, char_script_Human, "Feral_FaceMaul_Finisher_GR_Knife", sq_idx_Feral_FaceMaul_Finisher_GR_Knife) // FUNCTION: SHH 0x10b91c90

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Finisher_GR_Knife) // FUNCTION: SHH 0x10b91ce0
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_FrontMaul_Finisher_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Finisher_GR_Knife) // FUNCTION: SHH 0x10b91da0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Knife, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b91ee0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_FaceMaul_Death_Idle_GR, 0, 0, false);) // FUNCTION: SHH 0x10b91f00


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Knife, char_script_Human, TFrameRangeCondition condition(0, 47, -1), ) // FUNCTION: SHH 0x10b91f30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Knife, char_script_Human, TFrameRangeCondition condition(48, 48, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Throat_Tear"), TIDStringLiteral("bind_neck1")); c.Grapple_Release();) // FUNCTION: SHH 0x10b91f50


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Knife, char_script_Human, TFrameRangeCondition condition(49, 127, -1), ) // FUNCTION: SHH 0x10b92050
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Finisher_GR_Knife, char_script_Human) // FUNCTION: SHH 0x10b92070

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Finisher_GR_Knife)


// The Feral kills a victim who holds a pipe, an axe or the sword. Only the clip differs from the knife version.
short sq_idx_Feral_FaceMaul_Finisher_GR_Pipe;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Finisher_GR_Pipe, char_script_Human, "Feral_FaceMaul_Finisher_GR_Pipe", sq_idx_Feral_FaceMaul_Finisher_GR_Pipe) // FUNCTION: SHH 0x10b920a0

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Finisher_GR_Pipe) // FUNCTION: SHH 0x10b920f0
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_FrontMaul_Finisher_Pipe";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Finisher_GR_Pipe) // FUNCTION: SHH 0x10b921b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Pipe, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b922f0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Pipe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_FaceMaul_Death_Idle_GR, 0, 0, false);) // FUNCTION: SHH 0x10b92310


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Pipe, char_script_Human, TFrameRangeCondition condition(0, 47, -1), ) // FUNCTION: SHH 0x10b92340
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Pipe, char_script_Human, TFrameRangeCondition condition(48, 48, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Throat_Tear"), TIDStringLiteral("bind_neck1")); c.Grapple_Release();) // FUNCTION: SHH 0x10b92360



	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Pipe, char_script_Human, TFrameRangeCondition condition(49, 127, -1), ) // FUNCTION: SHH 0x10b92460
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Finisher_GR_Pipe, char_script_Human) // FUNCTION: SHH 0x10b92480

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Finisher_GR_Pipe)


// The Feral kills a victim who holds a shotgun or rifle. Only the clip differs from the knife version.
short sq_idx_Feral_FaceMaul_Finisher_GR_Shotgun;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Finisher_GR_Shotgun, char_script_Human, "Feral_FaceMaul_Finisher_GR_Shotgun", sq_idx_Feral_FaceMaul_Finisher_GR_Shotgun) // FUNCTION: SHH 0x10b924b0

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Finisher_GR_Shotgun) // FUNCTION: SHH 0x10b92500
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_FrontMaul_Finisher_Shotgun";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Finisher_GR_Shotgun) // FUNCTION: SHH 0x10b925c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Shotgun, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b92700
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Shotgun, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_FaceMaul_Death_Idle_GR, 0, 0, false);) // FUNCTION: SHH 0x10b92720


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Shotgun, char_script_Human, TFrameRangeCondition condition(0, 47, -1), ) // FUNCTION: SHH 0x10b92750
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Shotgun, char_script_Human, TFrameRangeCondition condition(48, 48, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Throat_Tear"), TIDStringLiteral("bind_neck1")); c.Grapple_Release();) // FUNCTION: SHH 0x10b92770



	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Shotgun, char_script_Human, TFrameRangeCondition condition(49, 127, -1), ) // FUNCTION: SHH 0x10b92870
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Finisher_GR_Shotgun, char_script_Human) // FUNCTION: SHH 0x10b92890

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Finisher_GR_Shotgun)

// The victim lies dead after the frontal finisher. Kills the character on entry, without the normal death
// animation.
short sq_idx_Feral_FaceMaul_Death_Idle_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Death_Idle_GR, char_script_Human, "Feral_FaceMaul_Death_Idle_GR", sq_idx_Feral_FaceMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b928c0

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b92910
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_FRL_FrontMaul_DeathIdle";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b929b0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Death_Idle_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b92a50
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Death_Idle_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10b92a70

	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Death_Idle_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b92a90
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Death_Idle_GR, char_script_Human) // FUNCTION: SHH 0x10b92ab0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Death_Idle_GR)





// A Feral pounces on the character from behind. The victim's growing collision bounds are on meanwhile; the
// Feral's own sequence leads on.
short sq_idx_Feral_Back_Takedown_GR;
SCRIPT_SEQUENCE(seq_Feral_Back_Takedown_GR, char_script_Human, "Feral_Back_Takedown_GR", sq_idx_Feral_Back_Takedown_GR) // FUNCTION: SHH 0x10b92ae0

SCRIPT_SEQUENCE_INIT(seq_Feral_Back_Takedown_GR) // FUNCTION: SHH 0x10b92b30
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_FRL_BackMaul_Pounce";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_Back_Takedown_GR) // FUNCTION: SHH 0x10b92be0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b92ca0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b92cc0 // FUNCTION: SHH 0x10b92cf0 // FUNCTION: SHH 0x10b92d20
SCRIPT_SEQUENCE_TICK(seq_Feral_Back_Takedown_GR, char_script_Human) // FUNCTION: SHH 0x10b92d40

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Back_Takedown_GR)

// The Feral bites the back of the victim, who loses 1 health per update and cannot shake it off by pressing
// buttons. The Feral then gets off, or kills him if he is Alex and down to 1 health.
short sq_idx_Feral_Back_Shake_GR;
SCRIPT_SEQUENCE(seq_Feral_Back_Shake_GR, char_script_Human, "Feral_Back_Shake_GR", sq_idx_Feral_Back_Shake_GR) // FUNCTION: SHH 0x10b92d70

SCRIPT_SEQUENCE_INIT(seq_Feral_Back_Shake_GR) // FUNCTION: SHH 0x10b92dc0
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_BackMaul_Shake";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_Back_Shake_GR) // FUNCTION: SHH 0x10b92e80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Shake_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b92f40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Shake_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Shoulder"), TIDStringLiteral("neck1"));) // FUNCTION: SHH 0x10b92f60


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Shake_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnFront_GetUp, 10, 0, false);) // FUNCTION: SHH 0x10b93050


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Shake_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b93080
SCRIPT_SEQUENCE_TICK(seq_Feral_Back_Shake_GR, char_script_Human) // FUNCTION: SHH 0x10b930a0
	c.Damage(1.0f, 0);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Back_Shake_GR)


// The Feral gets off the victim's back; afterwards he returns to normal behavior.
short sq_idx_Feral_Back_Dismount_GR;
SCRIPT_SEQUENCE(seq_Feral_Back_Dismount_GR, char_script_Human, "Feral_Back_Dismount_GR", sq_idx_Feral_Back_Dismount_GR) // FUNCTION: SHH 0x10b930e0

SCRIPT_SEQUENCE_INIT(seq_Feral_Back_Dismount_GR) // FUNCTION: SHH 0x10b93130
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_BackMaul_Dismount";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_Back_Dismount_GR) // FUNCTION: SHH 0x10b931f0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b93290
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b932b0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b932e0
SCRIPT_SEQUENCE_TICK(seq_Feral_Back_Dismount_GR, char_script_Human) // FUNCTION: SHH 0x10b93300

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Back_Dismount_GR)

// The Feral kills the victim from behind. The grapple ends at frame 100, and a "PGH" dialog line plays before
// the death idle.
short sq_idx_Feral_Back_Finisher_GR;
SCRIPT_SEQUENCE(seq_Feral_Back_Finisher_GR, char_script_Human, "Feral_Back_Finisher_GR", sq_idx_Feral_Back_Finisher_GR) // FUNCTION: SHH 0x10b93330

SCRIPT_SEQUENCE_INIT(seq_Feral_Back_Finisher_GR) // FUNCTION: SHH 0x10b93380
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_BackMaul_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_Back_Finisher_GR) // FUNCTION: SHH 0x10b93440
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finisher_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b93580
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finisher_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), // FUNCTION: SHH 0x10b935a0
		c.PlayDialogLine("PGH", 0, true, true, 0);
		c.Blend(sq_idx_Feral_BackMaul_Death_Idle_GR, 0, 0, false);)
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finisher_GR, char_script_Human, TFrameRangeCondition condition(0, 99, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finisher_GR, char_script_Human, TFrameRangeCondition condition(100, 100, 0), c.Grapple_Release();) // FUNCTION: SHH 0x10b935f0 // FUNCTION: SHH 0x10b93610
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finisher_GR, char_script_Human, TFrameRangeCondition condition(101, -1, -1), ) // FUNCTION: SHH 0x10b93630

SCRIPT_SEQUENCE_TICK(seq_Feral_Back_Finisher_GR, char_script_Human) // FUNCTION: SHH 0x10b93650

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Back_Finisher_GR)

// The victim lies dead after the finisher from behind. Kills the character on entry, without the normal death
// animation.
short sq_idx_Feral_BackMaul_Death_Idle_GR;
SCRIPT_SEQUENCE(seq_Feral_BackMaul_Death_Idle_GR, char_script_Human, "Feral_BackMaul_Death_Idle_GR", sq_idx_Feral_BackMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b93680

SCRIPT_SEQUENCE_INIT(seq_Feral_BackMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b936d0
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_FRL_BackMaul_DeathIdle";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_BackMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b93770

	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackMaul_Death_Idle_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b93810
	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackMaul_Death_Idle_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10b93830


	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackMaul_Death_Idle_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b93850
SCRIPT_SEQUENCE_TICK(seq_Feral_BackMaul_Death_Idle_GR, char_script_Human) // FUNCTION: SHH 0x10b93870

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_BackMaul_Death_Idle_GR)







// The AxeHead grabs the character and lifts him up by the throat. His held item disappears at once, without a
// fade. Leads to the choke loop.
short sq_idx_AxeHead_Suspend_Grab_GR;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_Grab_GR, char_script_Human, "AxeHead_Suspend_Grab_GR", sq_idx_AxeHead_Suspend_Grab_GR) // FUNCTION: SHH 0x10b938a0
SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_Grab_GR) // FUNCTION: SHH 0x10b938f0
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_AHD_Choke_Grab";
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_Grab_GR) // FUNCTION: SHH 0x10b93980
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b93a40
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_FadeDown(-1.0f);
		c.SnapFriction();) // FUNCTION: SHH 0x10b93a60
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_Suspend_Loop_GR, 0, 10, false);) // FUNCTION: SHH 0x10b93a90
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b93ac0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_Grab_GR, char_script_Human) // FUNCTION: SHH 0x10b93ae0
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_Grab_GR)

// The AxeHead chokes the character while a button prompt is shown. More than 6 presses before the clip ends
// free him; otherwise the finisher follows.
short sq_idx_AxeHead_Suspend_Loop_GR;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_Loop_GR, char_script_Human, "AxeHead_Suspend_Loop_GR", sq_idx_AxeHead_Suspend_Loop_GR) // FUNCTION: SHH 0x10b93b10
SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_Loop_GR) // FUNCTION: SHH 0x10b93b60
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_AHD_Choke_Hold";
	m_speed = 1.25f;
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_Loop_GR) // FUNCTION: SHH 0x10b93c00
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b93ce0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); c.Target_Trans("AxeHead_Suspend_Loop_GA", 0, 0, false, 0, 0.0f, false, 0); c.iButtonPressCounter = 0; c.DisplayButtonPressPrompt(true, -1);) // FUNCTION: SHH 0x10b93d00







	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.iButtonPressCounter > 6) { c.Blend(sq_idx_AxeHead_Suspend_Release_GR, 0, 10, false); } else { c.Blend(sq_idx_AxeHead_Suspend_FinisherA_GR, 0, 10, false); }) // FUNCTION: SHH 0x10b93d60








	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b93db0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b93de0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_Loop_GR, char_script_Human) // FUNCTION: SHH 0x10b93e00
	if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; } if (c.iButtonPressCounter > 6) { c.Trans(sq_idx_AxeHead_Suspend_Release_GR, 6, 0, 0.0f, false); }





SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_Loop_GR)

// The AxeHead lets the character go. The grapple ends and he returns to normal behavior. His held item is
// visible again at once when the sequence ends, without a fade.
short sq_idx_AxeHead_Suspend_Release_GR;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_Release_GR, char_script_Human, "AxeHead_Suspend_Release_GR", sq_idx_AxeHead_Suspend_Release_GR) // FUNCTION: SHH 0x10b93e80
SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_Release_GR) // FUNCTION: SHH 0x10b93ed0
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_AHD_Choke_Release";
	m_speed = 1.15f;
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_Release_GR) // FUNCTION: SHH 0x10b93f70
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b940f0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Target_Trans("AxeHead_Suspend_Release_GA", 6, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x10b94110
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_FadeUp(-1.0f);) // FUNCTION: SHH 0x10b94150

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();
		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b94180
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GR, char_script_Human, TFrameRangeCondition condition(0, 135, -1), ) // FUNCTION: SHH 0x10b941b0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GR, char_script_Human, TFrameRangeCondition condition(136, 136, 0), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GR, char_script_Human, TFrameRangeCondition condition(137, -1, -1), ) // FUNCTION: SHH 0x10b941d0 // FUNCTION: SHH 0x10b941f0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_Release_GR, char_script_Human) // FUNCTION: SHH 0x10b94210
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_Release_GR)

// The AxeHead kills the character: his body is split at frame 101, his health is set to 1 and the inventory
// wheel is disabled. The actual death follows in FinisherB.
short sq_idx_AxeHead_Suspend_FinisherA_GR;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, "AxeHead_Suspend_FinisherA_GR", sq_idx_AxeHead_Suspend_FinisherA_GR) // FUNCTION: SHH 0x10b94240

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_FinisherA_GR) // FUNCTION: SHH 0x10b94290
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_AHD_Choke_Finisher";
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_FinisherA_GR) // FUNCTION: SHH 0x10b94320
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b94540
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Target_Trans("AxeHead_Suspend_FinisherA_GA", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x10b94560
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_Suspend_FinisherB_GR, 0, 10, false);) // FUNCTION: SHH 0x10b945a0

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_DisableInventoryWheel(false);) // FUNCTION: SHH 0x10b945d0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TFrameRangeCondition condition(0, 100, -1), ) // FUNCTION: SHH 0x10b945f0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TFrameRangeCondition condition(101, 101, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SplitBody"), TIDStringLiteral("bind_spine3")); c.bDoNotPlayDeathDialog = true; GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("GushSpine3"), TIDStringLiteral("bind_spine3")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("GushSpine4"), TIDStringLiteral("bind_spine4")); int tbTorsoBound = c.CreateBoundToBoneCharacterProxyBoundCapsule(true, 5.0f, TVector(0.0f, -10.0f, 2.0f), TVector(0.0f, 10.0f, 2.0f), TIDStringLiteral("bind_spine4"), TVector::ZERO); c.AddBoundToWorld(tbTorsoBound); c.Health_SetAmount(1.0f); c.Hud_DisableInventoryWheel(true);) // FUNCTION: SHH 0x10b94610








	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TFrameRangeCondition condition(102, 345, -1), ) // FUNCTION: SHH 0x10b94a50
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TFrameRangeCondition condition(346, 346, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x10b94a70
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TFrameRangeCondition condition(346, -1, -1), ) // FUNCTION: SHH 0x10b94ac0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human) // FUNCTION: SHH 0x10b94ae0
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_FinisherA_GR)

// The victim lies dead after the AxeHead's choke finisher. Kills the character on entry without a death
// animation, with the death screen one tick later if it is the player, and ends the grapple.
short sq_idx_AxeHead_Suspend_FinisherB_GR;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_FinisherB_GR, char_script_Human, "AxeHead_Suspend_FinisherB_GR", sq_idx_AxeHead_Suspend_FinisherB_GR) // FUNCTION: SHH 0x10b94b10

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_FinisherB_GR) // FUNCTION: SHH 0x10b94b60
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_AHD_Choke_DeathIdle";
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_FinisherB_GR) // FUNCTION: SHH 0x10b94bf0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherB_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b94c90
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherB_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Target_Trans("AxeHead_Suspend_FinisherB_GA", 0, 0, false, 0, 0.0f, false, 0);
		c.iOverrideDeathTicks = -1;
		c.Death_KillCharacter(false);
		c.Grapple_Release();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherB_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b94cb0 // FUNCTION: SHH 0x10b94d10
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_FinisherB_GR, char_script_Human) // FUNCTION: SHH 0x10b94d30
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_FinisherB_GR)







// The Needler grabs the character. It leads to the struggle, which the Needler starts from its own sequence.
// Elle, or anyone whose attacker does not really play the grab, returns to normal behavior at once.
short sq_idx_GR_NDL_Grab_Connect;
SCRIPT_SEQUENCE(seq_GR_NDL_Grab_Connect, char_script_Human, "GR_NDL_Grab_Connect", sq_idx_GR_NDL_Grab_Connect) // FUNCTION: SHH 0x10b94d60

SCRIPT_SEQUENCE_INIT(seq_GR_NDL_Grab_Connect) // FUNCTION: SHH 0x10b94db0
	m_ScriptBinds.Add(TString("charNeedler"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_NDL_Grapple_Grab";


SCRIPT_SEQUENCE_EVENTS(seq_GR_NDL_Grab_Connect) // FUNCTION: SHH 0x10b94e50
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Connect, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b94f10
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Connect, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); if (!c.Target_CurSequence_Named("GA_NDL_Grab_Connect", 0) || c.GetCharacterClass(0) == 2) { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b94f30







	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Connect, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b94f80


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Connect, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b94fb0
SCRIPT_SEQUENCE_TICK(seq_GR_NDL_Grab_Connect, char_script_Human) // FUNCTION: SHH 0x10b94fd0

SCRIPT_SEQUENCE_INSTANCE(seq_GR_NDL_Grab_Connect)

// Struggle with the Needler. Button presses speed the clip up, the Needler slows it down. If it ends within 200
// ticks the character breaks free, otherwise the Needler wins. AI characters always count as pressing.
short sq_idx_GR_NDL_Grab_Struggle;
SCRIPT_SEQUENCE(seq_GR_NDL_Grab_Struggle, char_script_Human, "GR_NDL_Grab_Struggle", sq_idx_GR_NDL_Grab_Struggle) // FUNCTION: SHH 0x10b95000

SCRIPT_SEQUENCE_INIT(seq_GR_NDL_Grab_Struggle) // FUNCTION: SHH 0x10b95050
	m_ScriptBinds.Add(TString("charNeedler"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_NDL_Grapple_Struggle";
	m_speed = 0.3f;


SCRIPT_SEQUENCE_EVENTS(seq_GR_NDL_Grab_Struggle) // FUNCTION: SHH 0x10b95100
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Struggle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b951e0
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; c.tTicksUntilNextSeqEvent = 0; c.rHumanGrapplePowerPool = -2.5f; c.bInitialSeqValues = true; c.Grapple_Grab(true, false, false); c.Target_Trans("GA_NDL_Grab_Struggle", 0, 0, false, 0, 0.0f, false, 0); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.DisplayButtonPressPrompt(true, -1); }) // FUNCTION: SHH 0x10b95200








	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b952c0


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if ((c.tTicksSpentInSeq >= 200)) { c.Blend(sq_idx_GR_NDL_Grab_Win, 0, 0, false); } else { c.Blend(sq_idx_GR_NDL_Grab_Fail, 0, 0, false); }) // FUNCTION: SHH 0x10b952f0




	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Struggle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b95350
SCRIPT_SEQUENCE_TICK(seq_GR_NDL_Grab_Struggle, char_script_Human) // FUNCTION: SHH 0x10b95370
	c.tTicksSpentInSeq++;
	c.tTicksUntilNextSeqEvent++;
	if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID() || (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && c.gbCommand_WasOn(char_script_BaseCharacter::iButtonPressID, 0, 0, 2)))
	{
		c.rHumanGrapplePowerPool += 1.0f;
	}
	if (c.bInitialSeqValues)
	{
		c.rEnemyGrapplePower = -0.075f;
	}
	if (c.tTicksUntilNextSeqEvent > 60)
	{
		c.bInitialSeqValues = false;
		c.tTicksUntilNextSeqEvent = 0;
		int iRandomMultiplier = c.giRandom(1, 4);
		c.rEnemyGrapplePower = (float)((float)iRandomMultiplier * -0.022f);
	}
	c.rHumanGrapplePowerPool += c.rEnemyGrapplePower;
	float rMaxHumanPool = 5.0f;
	if (c.rHumanGrapplePowerPool < rMaxHumanPool && c.rHumanGrapplePowerPool > 0.0)
	{
		c.rIntendedGrappleSpeed = c.rHumanGrapplePowerPool / rMaxHumanPool;
	}
	else if (c.rHumanGrapplePowerPool <= 0.0)
	{
		c.rIntendedGrappleSpeed = 0.1f;
	}
	else
	{
		c.rIntendedGrappleSpeed = 1.3f;
	}
	if (c.tTicksSpentInSeq < 200)
	{
		c.Anim_SetSpeed(c.rIntendedGrappleSpeed, 0);
	}
	else
	{
		c.Anim_SetSpeed(1.0f, 0);
	}SCRIPT_SEQUENCE_INSTANCE(seq_GR_NDL_Grab_Struggle)

// The character breaks free: "Fail" is meant from the Needler's side. He lets go at frame 60, can defend
// himself from frame 61 to 75, and can move away from frame 76 on.
short sq_idx_GR_NDL_Grab_Fail;
SCRIPT_SEQUENCE(seq_GR_NDL_Grab_Fail, char_script_Human, "GR_NDL_Grab_Fail", sq_idx_GR_NDL_Grab_Fail) // FUNCTION: SHH 0x10b955e0

SCRIPT_SEQUENCE_INIT(seq_GR_NDL_Grab_Fail) // FUNCTION: SHH 0x10b95630
	m_ScriptBinds.Add(TString("charNeedler"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_NDL_Grapple_Fail";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_GR_NDL_Grab_Fail) // FUNCTION: SHH 0x10b956d0
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Fail, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b95880
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Fail, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Grapple_Grab(true, false, false);

		c.Target_Trans("GA_NDL_Grab_Fail", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x10b958a0
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Fail, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b958f0


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Fail, char_script_Human, TFrameRangeCondition condition(0, 59, -1), ) // FUNCTION: SHH 0x10b95920
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Fail, char_script_Human, TFrameRangeCondition condition(60, 60, 0), c.Grapple_Release();) // FUNCTION: SHH 0x10b95940

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Fail, char_script_Human, TFrameRangeCondition condition(61, 75, -1), c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b95960

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Fail, char_script_Human, TFrameRangeCondition condition(76, -1, -1), if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min)) { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b95990


SCRIPT_SEQUENCE_TICK(seq_GR_NDL_Grab_Fail, char_script_Human) // FUNCTION: SHH 0x10b959d0

SCRIPT_SEQUENCE_INSTANCE(seq_GR_NDL_Grab_Fail)

// The Needler wins the struggle and stabs the character, for 40 points of damage at frame 44. He then lies on
// his back. A player who presses a button just before frame 105, but not already at frame 95, gets up with a
// handspring.
short sq_idx_GR_NDL_Grab_Win;
SCRIPT_SEQUENCE(seq_GR_NDL_Grab_Win, char_script_Human, "GR_NDL_Grab_Win", sq_idx_GR_NDL_Grab_Win) // FUNCTION: SHH 0x10b95a00

SCRIPT_SEQUENCE_INIT(seq_GR_NDL_Grab_Win) // FUNCTION: SHH 0x10b95a50
	m_ScriptBinds.Add(TString("charNeedler"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_NDL_Grapple_Succ";
	m_speed = 1.35f;


SCRIPT_SEQUENCE_EVENTS(seq_GR_NDL_Grab_Win) // FUNCTION: SHH 0x10b95af0
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b95ee0
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Grapple_Grab(true, false, false);

		c.Target_Trans("GA_NDL_Grab_Win", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x10b95f00
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10b95f50


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x10b95f80
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(40, 40, 0), c.Anim_SetSpeed(0.8f, 0);) // FUNCTION: SHH 0x10b95fa0

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(41, 43, -1), ) // FUNCTION: SHH 0x10b95fd0
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(44, 44, 0), c.Damage(40.0f, 0); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("GushSpine3"), TIDStringLiteral("bind_spine3"));) // FUNCTION: SHH 0x10b95ff0


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(45, 88, -1), ) // FUNCTION: SHH 0x10b960f0
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(89, 89, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("Rifle"), TIDStringLiteral("bind_spine4"));) // FUNCTION: SHH 0x10b96110

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(90, 94, -1), ) // FUNCTION: SHH 0x10b96200
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(95, 95, 0), c.Grapple_Release(); if (c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; }) // FUNCTION: SHH 0x10b96220



	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(96, 104, -1), ) // FUNCTION: SHH 0x10b962f0
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(105, 105, 0), if (!c.bGetUp_InputInvalid && (c.Player_Controlled() && (c.gbCommand_WasOn(34, 8, 0, 2) || c.gbCommand_WasOn(6, 8, 0, 2) || c.gbCommand_WasOn(5, 8, 0, 2) || c.gbCommand_WasOn(4, 8, 0, 2) || c.gbCommand_WasOn(24, 8, 0, 2) || c.gbCommand_WasOn(63, 8, 0, 2) || c.gbCommand_WasOn(7, 8, 0, 2)))) { if (c.Health_GetPoints() > 0.0f) { c.Blend(sq_idx_OnBack_GetUp_Handspring, 0, 10, false); } }) // FUNCTION: SHH 0x10b96310


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(106, -1, -1), ) // FUNCTION: SHH 0x10b96420
SCRIPT_SEQUENCE_TICK(seq_GR_NDL_Grab_Win, char_script_Human) // FUNCTION: SHH 0x10b96440

SCRIPT_SEQUENCE_INSTANCE(seq_GR_NDL_Grab_Win)








// Death of an Order soldier, or of Curtis in level 14, by Alex's knife finisher. Other attacks cannot harm him
// meanwhile, his saw stops, and he dies at the end without the normal death animation or cry.
short sq_idx_Alex_Finisher_Order_Knife_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, "Alex_Finisher_Order_Knife_GR", sq_idx_Alex_Finisher_Order_Knife_GR) // FUNCTION: SHH 0x10b96470

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Order_Knife_GR) // FUNCTION: SHH 0x10b964c0
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALX_Knife_ODR_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Order_Knife_GR) // FUNCTION: SHH 0x10b965b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b967d0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.SoundStop(c.sfxSawIdleLoop); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 0.25f); c.bDoNotSetDeathAnimation = true; c.bDoNotPlayDeathDialog = true;) // FUNCTION: SHH 0x10b967f0







	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),

		c.ClearImmunity(0);
		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10b968b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10b968e0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TFrameRangeCondition condition(0, 84, -1), ) // FUNCTION: SHH 0x10b96910
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TFrameRangeCondition condition(85, 85, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Neckblood"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10b96930

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TFrameRangeCondition condition(86, 114, -1), ) // FUNCTION: SHH 0x10b96a20
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TFrameRangeCondition condition(115, 115, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NeckFinish"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10b96a40
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TFrameRangeCondition condition(116, -1, -1), ) // FUNCTION: SHH 0x10b96b30
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Order_Knife_GR, char_script_Human) // FUNCTION: SHH 0x10b96b50

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Order_Knife_GR)

// Death of an Order soldier, or of Curtis in level 14, by Alex's pipe finisher, with wounds to the knee and
// then the head. Otherwise the same as the knife version.
short sq_idx_Alex_Finisher_Order_Pipe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, "Alex_Finisher_Order_Pipe_GR", sq_idx_Alex_Finisher_Order_Pipe_GR) // FUNCTION: SHH 0x10b96b80

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Order_Pipe_GR) // FUNCTION: SHH 0x10b96bd0
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALX_Pipe_ODR_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Order_Pipe_GR) // FUNCTION: SHH 0x10b96cc0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b96ee0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.SoundStop(c.sfxSawIdleLoop); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 0.25f); c.bDoNotSetDeathAnimation = true; c.bDoNotPlayDeathDialog = true;) // FUNCTION: SHH 0x10b96f00









	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),

		c.ClearImmunity(0);

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10b96fc0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10b96ff0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TFrameRangeCondition condition(0, 36, -1), ) // FUNCTION: SHH 0x10b97020
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TFrameRangeCondition condition(37, 37, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("PipeToKnee"), TIDStringLiteral("bind_rightUpLeg"));) // FUNCTION: SHH 0x10b97040

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TFrameRangeCondition condition(38, 86, -1), ) // FUNCTION: SHH 0x10b97130
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TFrameRangeCondition condition(87, 87, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("PipeFinisherBlood"), TIDStringLiteral("bind_head"));) // FUNCTION: SHH 0x10b97150

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TFrameRangeCondition condition(88, -1, -1), ) // FUNCTION: SHH 0x10b97240
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human) // FUNCTION: SHH 0x10b97260

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Order_Pipe_GR)

// Death of an Order soldier, or of Curtis in level 14, by Alex's axe finisher, with a wound to the head.
// Otherwise the same as the knife version.
short sq_idx_Alex_Finisher_Order_Axe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Order_Axe_GR, char_script_Human, "Alex_Finisher_Order_Axe_GR", sq_idx_Alex_Finisher_Order_Axe_GR) // FUNCTION: SHH 0x10b97290

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Order_Axe_GR) // FUNCTION: SHH 0x10b972e0
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALX_Axe_ODR_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Order_Axe_GR) // FUNCTION: SHH 0x10b973d0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b97550
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.SoundStop(c.sfxSawIdleLoop); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 0.25f); c.bDoNotSetDeathAnimation = true; c.bDoNotPlayDeathDialog = true;) // FUNCTION: SHH 0x10b97570








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),

		c.ClearImmunity(0);

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10b97630
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10b97660


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GR, char_script_Human, TFrameRangeCondition condition(0, 53, -1), ) // FUNCTION: SHH 0x10b97690
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GR, char_script_Human, TFrameRangeCondition condition(54, 54, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("AxeFinisherBlood"), TIDStringLiteral("bind_head"));) // FUNCTION: SHH 0x10b976b0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GR, char_script_Human, TFrameRangeCondition condition(55, -1, -1), ) // FUNCTION: SHH 0x10b977a0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Order_Axe_GR, char_script_Human) // FUNCTION: SHH 0x10b977c0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Order_Axe_GR)


// The character is cut up with the circular saw. He loses 2 health per update down to about 3, other attacks
// cannot harm him, and 999 points of damage kill him when the clip ends or is left early.
short sq_idx_Saw_HeavyEnder_GR;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_GR, char_script_Human, "Saw_HeavyEnder_GR", sq_idx_Saw_HeavyEnder_GR) // FUNCTION: SHH 0x10b977f0

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_GR) // FUNCTION: SHH 0x10b97840
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "GR_ALX_Saw_Heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_GR) // FUNCTION: SHH 0x10b97890
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b97970
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); if ((c.Player_Controlled() && c.GetID() == c.GetPlayerID()) || c.AI_GetTargetCharClass() == 1) { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Player_Start"), TIDStringLiteral("bind_spine2")); } else { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Start"), TIDStringLiteral("bind_spine2")); } c.bDoNotPlayDeathDialog = true; c.PlayDialogLine("EFL", 0, true, true, 0);) // FUNCTION: SHH 0x10b97990















	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_End"), TIDStringLiteral("bind_spine2")); c.Damage(999.0f, 0);) // FUNCTION: SHH 0x10b97bb0




	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);


		c.Tween(sq_idx_R3_Hit_High_Front_Up, 3, 3, false);) // FUNCTION: SHH 0x10b97cb0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b97cf0
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_GR, char_script_Human) // FUNCTION: SHH 0x10b97d10
	if (c.Health_GetPoints() > 3.0f) { c.Damage(2.0f, 0); }


SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_GR)







// A Nurse grabs the character and stabs his right shoulder. Costs 15 health at once; the second stab at tick 45
// only shows a wound. He then returns to normal behavior.
short sq_idx_Nurse_Grapple_GR;
SCRIPT_SEQUENCE(seq_Nurse_Grapple_GR, char_script_Human, "Nurse_Grapple_GR", sq_idx_Nurse_Grapple_GR) // FUNCTION: SHH 0x10b97d70

SCRIPT_SEQUENCE_INIT(seq_Nurse_Grapple_GR) // FUNCTION: SHH 0x10b97dc0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charNurse"));
	m_animName = "GR_NRS_StabGrapple";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Grapple_GR) // FUNCTION: SHH 0x10b97e70
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b97f30
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("ShoulderStab"), TIDStringLiteral("bind_rightShoulder")); c.Damage(15.0f, 0);) // FUNCTION: SHH 0x10b97f50


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b98050


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b98080
SCRIPT_SEQUENCE_TICK(seq_Nurse_Grapple_GR, char_script_Human) // FUNCTION: SHH 0x10b980a0
	if (c.Sequence_GetTick(0) == 45)
	{
		GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("Stab"), TIDStringLiteral("bind_rightShoulder"));
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Grapple_GR)
