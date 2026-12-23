#include "AIActionMoveInCoverRegion.h"
#include "AI.h"
#include "AIStateBase.h"
#include "AIStateGoto.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "GObjects/IObject.h"
#include "VariableOperationNames.h"























// Creates the action that shifts to another spot in a cover region; its effect is set in InitAction().
TAIActionMoveInCoverRegion::TAIActionMoveInCoverRegion() // FUNCTION: SHH 0x1067d2a0
{

}
// Nothing to release beyond the members.
TAIActionMoveInCoverRegion::~TAIActionMoveInCoverRegion() // FUNCTION: SHH 0x1067d2c0
{

}









// Offers this action to the planner as a way to deal with a disturbance.
void TAIActionMoveInCoverRegion::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067d2e0
{
	Parent::InitAction(pActionRecord);







	m_worldStateEffects.SetWSProp(WSK_DisturbanceExists, 0, WST_Int, 0);

}
// Allows the move if the AI is using a valid cover region whose flags permit moving to the left or right.
bool TAIActionMoveInCoverRegion::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067d310
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}

	if (!(pAI->GetBrain()->Get_HintUsageInfo().m_coverFlags & COVERFLAG_MoveLeft)
		&& !(pAI->GetBrain()->Get_HintUsageInfo().m_coverFlags & COVERFLAG_MoveRight))
	{
		return false;
	}

	if (!AtValidHint(pAI, 0, HINTTYPE_CoverRegion, true, TACTICS_Standard))
	{
		return false;
	}

	return true;






}
// Keeps the move going while the cover region stays tactically valid.
bool TAIActionMoveInCoverRegion::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067d3a0
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	if (!AtValidHint(pAI, 0, HINTTYPE_CoverRegion, true, TACTICS_Standard))
	{
		return false;
	}

	return true;
}
// Moves the AI within the cover region where it is, without leaving the hint.
void TAIActionMoveInCoverRegion::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x1067d3f0
{

	TAIWorldStateProperty* pProp = pAI->GetWorldState()->GetWSProp(WSK_AtNode);

	if (pProp)
	{


		IObject* pObject = TAITools::GetObject(pProp->m_hWSValue);

		pAI->SetState(STATE_Goto);
		TAIStateGoto* pState = static_cast<TAIStateGoto*>(pAI->GetActiveState(STATE_Goto));
		if (pState)
		{



			pState->SetDestHintCombat(pObject->id, 0, true);
		}
	}



	Parent::ActivateAction(pAI, worldStateGoal);
}
// Returns true once the AI has arrived at its new spot.
bool TAIActionMoveInCoverRegion::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067d470
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;







}
// Records in the AI's world state that the disturbance is over.
void TAIActionMoveInCoverRegion::ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // FUNCTION: SHH 0x1067d4b0
{
	ApplyWSEffect(pAI, pWorldStateCur, pWorldStateGoal);


}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067d570 ??_GTAIActionMoveInCoverRegion@@UAEPAXI@Z
