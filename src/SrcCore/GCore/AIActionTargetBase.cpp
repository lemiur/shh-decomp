#include "AIActionTargetBase.h"
#include "AITools.h"
#include "StdAssert.h"
#include "StdString.h"























// Base of the actions that choose a target. They run outside the planner.
TAIActionTargetBase::TAIActionTargetBase() // FUNCTION: SHH 0x10680d90
{

}
// Nothing to release beyond the members.
TAIActionTargetBase::~TAIActionTargetBase() // FUNCTION: SHH 0x10680db0
{

}








// Does nothing: choosing a target is not reported to the character's script as the start of an action.
void TAIActionTargetBase::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10680dd0
{

}










// Asserts and returns false: the planner must never use target-finding actions.
bool TAIActionTargetBase::CanSolvePlanWS(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10680de0
{


	ASSERTMSG(0, TString("%s: CanSolvePlanWS() is not valid for target-finding actions.  Target-finding actions should never be used during planning.", TAITools::ActionNameFromEnum(m_eActionType)));

	return false;
}
// Asserts: the planner must never use target-finding actions.
void TAIActionTargetBase::SolvePlanWSVariable(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10680ed0
{


	ASSERTMSG(0, TString("%s: SolvePlanWSVariable() is not valid for target-finding actions.  Target-finding actions should never be used during planning.", TAITools::ActionNameFromEnum(m_eActionType)));
}
// Asserts: target-finding actions have no preconditions to add to a plan.
void TAIActionTargetBase::SetPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10680fc0
{


	ASSERTMSG(0, TString("%s: SetPlanWSPreconditions() is not valid for target-finding actions.  Target-finding actions should never be used during planning.", TAITools::ActionNameFromEnum(m_eActionType)));
}
// Asserts: target-finding actions have no effects to apply to a world state.
void TAIActionTargetBase::ApplyWSEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // FUNCTION: SHH 0x106810b0
{


	ASSERTMSG(0, TString("%s: ApplyWSEffect() is not valid for target-finding actions.  Target-finding actions should never be used during planning.", TAITools::ActionNameFromEnum(m_eActionType)));
}
// Asserts and returns false: target-finding actions have no effects to check.
bool TAIActionTargetBase::ValidateWSEffects(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x106811a0
{


	ASSERTMSG(0, TString("%s: ValidateWSEffects() is not valid for target-finding actions.  Target-finding actions should never be used during planning.", TAITools::ActionNameFromEnum(m_eActionType)));

	return false;

}
// Asserts and returns false: target-finding actions have no preconditions to check.
bool TAIActionTargetBase::ValidateWSPreconditions(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal, EAIWorldStatePropKey* pFailedWSK) // FUNCTION: SHH 0x10681290
{


	ASSERTMSG(0, TString("%s: ValidateWSPreconditions() is not valid for target-finding actions.  Target-finding actions should never be used during planning.", TAITools::ActionNameFromEnum(m_eActionType)));

	return false;

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10681510 ??_ETAIActionTargetBase@@UAEPAXI@Z
