#ifndef AIACTIONTARGETBASE_H
#define AIACTIONTARGETBASE_H

#include "AIActionBase.h"
#include "AIWorldState.h"

struct TAI;
struct TAIWorldState;
struct TAIActionTargetBase : public TAIActionBase
{
	TAIActionTargetBase(); // aiactiontargetbase.cpp:30
	virtual ~TAIActionTargetBase(); // override, aiactiontargetbase.cpp:35
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal); // override, aiactiontargetbase.cpp:48
	virtual bool CanSolvePlanWS(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal); // override, aiactiontargetbase.cpp:63
	void SolvePlanWSVariable(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal); // aiactiontargetbase.cpp:72
	virtual void SetPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal); // vtbl slot 19, aiactiontargetbase.cpp:79
	virtual void ApplyWSEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal); // override, aiactiontargetbase.cpp:86
	virtual bool ValidateWSEffects(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal); // override, aiactiontargetbase.cpp:93
	virtual bool ValidateWSPreconditions(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal, EAIWorldStatePropKey* pFailedWSK); // override, aiactiontargetbase.cpp:103
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) { return true; } // FUNCTION: SHH 0x106814f0
}; // sizeof 0xAC

#endif
