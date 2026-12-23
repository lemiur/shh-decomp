#include "AIGoalEscapeDanger.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "AI.h"
#include "AIWorkingMemory.h"
#include "AIBrain.h"
#include "AIDatabase.h"
#include "VariableOperationNames.h"



































// Starts with the plain goal defaults.
TAIGoalEscapeDanger::TAIGoalEscapeDanger() // FUNCTION: SHH 0x10686c80
{

}
// Nothing to release beyond the members.
TAIGoalEscapeDanger::~TAIGoalEscapeDanger() // FUNCTION: SHH 0x10686ca0
{

}








// Does nothing: there is no state to save.
void TAIGoalEscapeDanger::Save() // FUNCTION: SHH 0x10686cc0
{

}
// Does nothing: there is no state to load.
void TAIGoalEscapeDanger::Load() // FUNCTION: SHH 0x10686cd0
{

}







// Relevant while the AI remembers a danger and a disturbance is still going on, unless the AI is on its way to
// a hint.
void TAIGoalEscapeDanger::CalculateGoalRelevance() // FUNCTION: SHH 0x10686ce0
{




	if (m_pAI->GetBrain()->Get_DestinationHint() && !m_pAI->GetCurrentHint(true))
	{

		ClearGoalRelevance();
		return;
	}


	TAIWorldStateProperty* pProp = m_pAI->GetWorldState()->GetWSProp(WSK_DisturbanceExists);
	if (!pProp || pProp->m_nWSValue <= 0)
	{
		ClearGoalRelevance();
		return;
	}



	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Danger, 1.0f);

	TAIWMFact* pFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (!pFact)
	{

		ClearGoalRelevance();
		return;
	}
	m_fGoalRelevance = m_pGoalRecord->fIntrinsicRelevance;

}








// Never asks for a new plan.
bool TAIGoalEscapeDanger::ReplanRequired() // FUNCTION: SHH 0x10686e80
{



	return false;

}








// Makes the AI run.
void TAIGoalEscapeDanger::ActivateGoal() // FUNCTION: SHH 0x10686e90
{
	Parent::ActivateGoal();



	m_pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Run);

}








// Ends the goal without any extra cleanup.
void TAIGoalEscapeDanger::DeactivateGoal() // FUNCTION: SHH 0x10686ec0
{
	Parent::DeactivateGoal();
}








// The goal is reached when the disturbance no longer exists.
void TAIGoalEscapeDanger::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10686ee0
{
	TAI* pAI = m_pAI;
	worldState.SetWSProp(WSK_DisturbanceExists, TAITools::GetAIObjectID(pAI), WST_Int, 0);
}







// Returns true once the disturbance is over, and then also makes the AI forget the danger.
bool TAIGoalEscapeDanger::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x10686f20
{
	TAIWorldStateProperty* pProp = worldState.GetWSProp(WSK_DisturbanceExists);
	if (pProp && !pProp->m_bWSValue)
	{
		ClearDangerFacts();
		return true;
	}
	return false;








}
// Drops the relevance to 0 if no plan can be made. The danger stays in memory.
void TAIGoalEscapeDanger::HandleBuildPlanFailure() // FUNCTION: SHH 0x10686f60
{
	m_fGoalRelevance = 0.0f;









}
// Makes the AI forget all dangers.
void TAIGoalEscapeDanger::ClearDangerFacts() // FUNCTION: SHH 0x10686f80
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Danger, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10687100 ??_GTAIGoalEscapeDanger@@UAEPAXI@Z
