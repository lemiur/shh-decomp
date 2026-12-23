#include "AIActionCoverOut.h"
#include "AI.h"
#include "AIStateBase.h"
#include "VariableOperationNames.h"























// Creates the action that leaves cover; its effects are set in InitAction().
TAIActionCoverOut::TAIActionCoverOut() // FUNCTION: SHH 0x1067a780
{

}
// Nothing to release beyond the members.
TAIActionCoverOut::~TAIActionCoverOut() // FUNCTION: SHH 0x1067a7a0
{

}
// Offers this action to the planner as the way to get out of cover and stop using the current hint.
void TAIActionCoverOut::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067a7c0
{
	Parent::InitAction(pActionRecord);





	m_worldStateEffects.SetWSProp(WSK_CoverStatus, 0, WST_EnumCoverStatus, WS_CS_Uncovered);
	m_worldStateEffects.SetWSProp(WSK_UsingNode, 0, WST_HObject, 0);

}

// Allows leaving only if the AI is using a hint that still exists.
bool TAIActionCoverOut::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067a800
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	TAIWorldStateProperty* pUsingNode = pAI->GetWorldState()->GetWSProp(WSK_UsingNode);
	if (!pUsingNode)
	{
		return false;
	}

	IObject* pUsedObject = TAITools::GetObject(pUsingNode->m_hWSValue);
	if (!pUsedObject)
	{
		return false;
	}





































	return true;
}
// Adds no preconditions of its own.
bool TAIActionCoverOut::ValidateWSPreconditions(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal, EAIWorldStatePropKey* pFailedWSK) // FUNCTION: SHH 0x1067a870
{
	if (!Parent::ValidateWSPreconditions(pAI, worldStateCur, worldStateGoal, pFailedWSK))
		return false;
	return true;







}
// Tells the character's script that the action starts, then enters the sequence state for the animation.
void TAIActionCoverOut::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x1067a8b0
{
	Parent::ActivateAction(pAI, worldStateGoal);
	pAI->SetState(STATE_Sequence);















}
// Only does the standard end of an action.
void TAIActionCoverOut::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067a8e0
{
	Parent::DeactivateAction(pAI);
}

// Returns true once the animation sequence is complete.
bool TAIActionCoverOut::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067a900
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;





}
// Adds no conditions of its own that could stop a character on its way out of cover.
bool TAIActionCoverOut::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067a940
{
	if (!Parent::ValidateAction(pAI))
		return false;
	return true;



}
// Records in the AI's world state that it is out of cover and no longer uses a hint.
void TAIActionCoverOut::ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // FUNCTION: SHH 0x1067a970
{
	ApplyWSEffect(pAI, pWorldStateCur, pWorldStateGoal);

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067aa20 ??_ETAIActionCoverOut@@UAEPAXI@Z
