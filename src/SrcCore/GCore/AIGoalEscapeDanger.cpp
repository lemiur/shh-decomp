#include "AIGoalEscapeDanger.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "GObjects/AI.h"
#include "AIWorkingMemory.h"







































TAIGoalEscapeDanger::TAIGoalEscapeDanger() // FUNCTION: SHH 0x10686c80
{

}

TAIGoalEscapeDanger::~TAIGoalEscapeDanger() // FUNCTION: SHH 0x10686ca0
{

}









void TAIGoalEscapeDanger::Save() // FUNCTION: SHH 0x10686cc0
{

}

void TAIGoalEscapeDanger::Load() // FUNCTION: SHH 0x10686cd0
{

}









void TAIGoalEscapeDanger::CalculateGoalRelevance() // STUB: SHH 0x10686ce0
{




	// Recover the relevance checks and thresholds.




























}









bool TAIGoalEscapeDanger::ReplanRequired() // FUNCTION: SHH 0x10686e80
{



	return false;

}









void TAIGoalEscapeDanger::ActivateGoal() // FUNCTION: SHH 0x10686e90
{
	Parent::ActivateGoal();



	m_pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Run);

}









void TAIGoalEscapeDanger::DeactivateGoal() // FUNCTION: SHH 0x10686ec0
{
	Parent::DeactivateGoal();
}









void TAIGoalEscapeDanger::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10686ee0
{
	TAI* pAI = m_pAI;
	worldState.SetWSProp(WSK_DisturbanceExists, TAITools::GetAIObjectID(pAI), WST_Int, 0);
}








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

void TAIGoalEscapeDanger::HandleBuildPlanFailure() // FUNCTION: SHH 0x10686f60
{
	m_fGoalRelevance = 0.0f;









}

void TAIGoalEscapeDanger::ClearDangerFacts() // FUNCTION: SHH 0x10686f80
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Danger, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10687100 ??_GTAIGoalEscapeDanger@@UAEPAXI@Z
