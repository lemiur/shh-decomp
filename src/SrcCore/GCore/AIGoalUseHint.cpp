#include "AIGoalUseHint.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"

















































TAIGoalUseHint::TAIGoalUseHint() : m_pTaskHint(0), m_pCurrentHint(0), m_pPrimaryHint(0), m_bScripted(false) // FUNCTION: SHH 0x1068b030
{

}

TAIGoalUseHint::~TAIGoalUseHint() // FUNCTION: SHH 0x1068b090
{

}









void TAIGoalUseHint::Save() // FUNCTION: SHH 0x1068b0b0
{

}

void TAIGoalUseHint::Load() // FUNCTION: SHH 0x1068b0c0
{

}









void TAIGoalUseHint::CalculateGoalRelevance() // STUB: SHH 0x1068b0d0
{



	// Recover the relevance checks and thresholds.






























































































}

bool TAIGoalUseHint::IsHintValid(IAIHint* pHint) // FUNCTION: SHH 0x1068b6e0
{
	if (pHint)
		return pHint->IsTacticallyValid(m_pAI, 0, 0, TACTICS_Standard);

	return false;
}









bool TAIGoalUseHint::ReplanRequired() // FUNCTION: SHH 0x1068b720
{


	if (m_pTaskHint != m_pCurrentHint)
	{
		return true;
	}



	if (m_pCurrentHint && !IsHintValid(m_pCurrentHint))
	{
		return true;
	}



	return false;

}









void TAIGoalUseHint::ActivateGoal() // STUB: SHH 0x1068b7a0
{
	// Recover the activation and state-machine calls.
























}









void TAIGoalUseHint::DeactivateGoal() // STUB: SHH 0x1068b890
{
	// Recover the activation and state-machine calls.




















}









void TAIGoalUseHint::OnMapUnload() // STUB: SHH 0x1068b9d0
{
	// Recover the load and state restoration calls.



}









void TAIGoalUseHint::SetWSSatisfaction(TAIWorldState& worldState) // STUB: SHH 0x1068ba60
{
	// Recover the world-state satisfaction checks.
}









bool TAIGoalUseHint::IsWSSatisfied(TAIWorldState& worldState) // STUB: SHH 0x1068bab0
{


	// Recover the world-state satisfaction checks.
	return false;










}

void TAIGoalUseHint::UpdateTaskStatus() // FUNCTION: SHH 0x1068bb50
{
	if (IsWSSatisfied(*m_pAI->GetWorldState()))
	{


		ClearTasks(false);
	}
}

void TAIGoalUseHint::HandleBuildPlanFailure() // STUB: SHH 0x1068bb90
{


	// Recover the retail control flow and call sites.








}

void TAIGoalUseHint::ClearTasks(bool bForceClear) // STUB: SHH 0x1068bd00
{


	// Recover the retail control flow and call sites.





















}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068c260 ??_ETAIGoalUseHint@@UAEPAXI@Z
