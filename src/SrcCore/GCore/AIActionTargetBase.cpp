#include "AIActionTargetBase.h"



























TAIActionTargetBase::TAIActionTargetBase() // FUNCTION: SHH 0x10680d90
{

}

TAIActionTargetBase::~TAIActionTargetBase() // FUNCTION: SHH 0x10680db0
{

}









void TAIActionTargetBase::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10680dd0
{

}











bool TAIActionTargetBase::CanSolvePlanWS(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal) // STUB: SHH 0x10680de0
{


	// Recover the retail control flow and call sites.

	return false;
}

void TAIActionTargetBase::SolvePlanWSVariable(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal) // STUB: SHH 0x10680ed0
{


	// Recover the retail control flow and call sites.
}

void TAIActionTargetBase::SetPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal) // STUB: SHH 0x10680fc0
{


	// Recover the retail control flow and call sites.
}

void TAIActionTargetBase::ApplyWSEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // STUB: SHH 0x106810b0
{


	// Recover the retail control flow and call sites.
}

bool TAIActionTargetBase::ValidateWSEffects(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal) // STUB: SHH 0x106811a0
{


	// Recover the condition checks and early returns.

	return false;

}

bool TAIActionTargetBase::ValidateWSPreconditions(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal, EAIWorldStatePropKey* pFailedWSK) // STUB: SHH 0x10681290
{


	// Recover the condition checks and early returns.

	return false;

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10681510 ??_ETAIActionTargetBase@@UAEPAXI@Z
