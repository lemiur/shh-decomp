#include "AIActionCoverIn.h"
#include "AI.h"
#include "AIStateBase.h"
#include "VariableOperationNames.h"

























// Creates the action that takes cover at a hint; its effect is set in InitAction().
TAIActionCoverIn::TAIActionCoverIn() // FUNCTION: SHH 0x1067a150
{

}
// Nothing to release beyond the members.
TAIActionCoverIn::~TAIActionCoverIn() // FUNCTION: SHH 0x1067a170
{

}
// Offers this action to the planner as the way to get into cover.
void TAIActionCoverIn::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067a190
{
	Parent::InitAction(pActionRecord);





	m_worldStateEffects.SetWSProp(WSK_CoverStatus, 0, WST_EnumCoverStatus, WS_CS_Covered);

}

// Allows taking cover only while the AI stands at a hint that is still tactically valid.
bool TAIActionCoverIn::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067a1c0
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!AtValidHint(pAI, 0, HINTTYPE_INVALID, false, TACTICS_Standard))
	{
		return false;
	}

































	return true;

}
// Adds no preconditions of its own.
bool TAIActionCoverIn::ValidateWSPreconditions(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal, EAIWorldStatePropKey* pFailedWSK) // FUNCTION: SHH 0x1067a210
{
	if (!Parent::ValidateWSPreconditions(pAI, worldStateCur, worldStateGoal, pFailedWSK))
		return false;
	return true;







}
// Tells the character's script that the action starts, then enters the sequence state for the animation.
void TAIActionCoverIn::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x1067a250
{
	Parent::ActivateAction(pAI, worldStateGoal);
	pAI->SetState(STATE_Sequence);









}
// Only does the standard end of an action.
void TAIActionCoverIn::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067a280
{
	Parent::DeactivateAction(pAI);
}

// Returns true once the animation sequence is complete.
bool TAIActionCoverIn::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067a2a0
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;





}
// Adds no conditions of its own that could stop a character on its way into cover.
bool TAIActionCoverIn::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067a2e0
{
	if (!Parent::ValidateAction(pAI))
		return false;
	return true;



}
// Records in the AI's world state that it is now in cover.
void TAIActionCoverIn::ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // FUNCTION: SHH 0x1067a310
{
	ApplyWSEffect(pAI, pWorldStateCur, pWorldStateGoal);

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067a3b0 ??_ETAIActionCoverIn@@UAEPAXI@Z
