#include "AIActionGotoHint.h"
#include "AI.h"
#include "AIStateBase.h"
#include "AIStateGoto.h"
#include "IAIHint.h"
#include "AIWorkingMemory.h"
#include "AIDatabase.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
#include "StdAssert.h"
#include "VariableOperationNames.h"






















// Creates the action that walks to a hint; its effects are set in InitAction().
TAIActionGotoHint::TAIActionGotoHint() // FUNCTION: SHH 0x1067bdc0
{

}
// Nothing to release beyond the members.
TAIActionGotoHint::~TAIActionGotoHint() // FUNCTION: SHH 0x1067bde0
{

}









// Offers this action to the planner as the way to get to whichever hint the goal asks for.
void TAIActionGotoHint::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067be00
{
	Parent::InitAction(pActionRecord);













	m_worldStateEffects.SetWSProp(WSK_AtNode, 0, WST_Variable, WSK_AtNode);
	m_worldStateEffects.SetWSProp(WSK_AtNodeType, 0, WST_EnumNodeType, NODETYPE_Hint);

}







// Moves the AI to the hint that the plan names. The remembered task to use this hint can forbid attacking on
// the way (task flag 2).
void TAIActionGotoHint::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067be40
{
	TAIWorldStateProperty* pProp = worldState.GetWSProp(WSK_AtNode);
	if (pProp)
	{
		IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(pProp->m_hWSValue));





		ASSERT(pHint);
		pAI->SetState(STATE_Goto);
		TAIStateGoto* pGoto = static_cast<TAIStateGoto*>(pAI->GetActiveState(STATE_Goto));
		if (pGoto)
		{
			if (pHint->IsCombatHint())
			{
				pGoto->SetDestHintCombat(pHint->id, 0, false);
			}
			else
			{
				pGoto->SetDestHint(pHint->id);
			}

			TAIWMFact factQuery;
			factQuery.SetFactType(FACT_Task, 1.0f);
			factQuery.SetTaskType(TASK_UseHint, 1.0f);
			factQuery.SetTargetObject(pHint->GetID(), 1.0f);
			TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
			if (pFact && pFact->IsSet(TAIWMFact::FACTMASK_FactFlags) && (pFact->GetFactFlags() & 2))
			{
				pGoto->SetAllowAttacking(false);
			}

			pAI->GetBrain()->Set_SlideToFinalDest(true);
		}
	}

	Parent::ActivateAction(pAI, worldState);
}








// Does nothing: the hint itself is told about the AI's arrival by the movement state.
void TAIActionGotoHint::ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // FUNCTION: SHH 0x1067c050
{

}







// Allows the action if the goal names a hint of the right type that this character may use, that is tactically
// valid and that it can reach. A containment region or a hint already in use can keep the AI from going.
bool TAIActionGotoHint::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067c060
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	IAIHint* pGoalHint = GetWorldStateHint(worldStateGoal);
	if (!pGoalHint)
	{

















		AI_DEBUG_MSG(2, pAI, "Action: \"AIActionGotoHint\"", TString("Failed precons because the hint could not be retrieved."));
		return false;
	}

	if (m_pActionRecord->eHintType != HINTTYPE_INVALID && pGoalHint->GetHintType() != m_pActionRecord->eHintType)
		return false;

	if (!pGoalHint->ValidForCharacter(pAI->m_pCharacter))
		return false;

	if (!TAITools::CanMoveToHint(pAI, pGoalHint, 6.0f))
		return false;

	if (!HintIsValid(pAI, pGoalHint, 0, TACTICS_Standard))
		return false;

	const TVector& vUsePos = pGoalHint->GetHintUsePosition(pAI);
	if (!TAIMgr::GetPathFinder()->HasPath(pAI, vUsePos, PATHTYPE_INVALID))
		return false;

	return true;





















































}










// Stops the action if the movement fails.
bool TAIActionGotoHint::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067c210
{

	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}

	if (StateFailed(pAI, STATE_Goto))
	{
		return false;
	}



	return true;
}








// Returns true once the AI has arrived at the hint.
bool TAIActionGotoHint::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067c250
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;








}







// Clears the brain's flag for sliding into the exact final position, which ActivateAction() set. No code reads
// this flag.
void TAIActionGotoHint::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067c290
{
	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
		return;
	}








	pAI->GetBrain()->Set_SlideToFinalDest(false);

}
// Returns the hint that the goal wants to be used or reached, or null if it names none.
IAIHint* TAIActionGotoHint::GetWorldStateHint(TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x1067c2d0
{
	TAIWorldStateProperty* pPropNode = worldStateGoal.GetWSProp((EAIWorldStatePropKey)2);
	if (!pPropNode)
	{
		pPropNode = worldStateGoal.GetWSProp(WSK_AtNode);
		if (!pPropNode)
			return 0;
	}

	TAIWorldStateProperty* pPropType = worldStateGoal.GetWSProp(WSK_AtNodeType);
	if (pPropType && pPropType->m_nWSValue != NODETYPE_Hint)
		return 0;

	IObject* pObj = TAITools::GetObject(pPropNode->m_hWSValue);
	IAIHint* pGoalHint = rtti_cast<IAIHint>(pObj);
	if (!pGoalHint)
		return 0;

	return pGoalHint;
























}
// Adds nothing to the standard debug text of name and running time.
void TAIActionGotoHint::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x1067c360
{
	Parent::DebugText(debugText, pAI);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x1067c4f0 ??_GTAIActionGotoHint@@UAEPAXI@Z
