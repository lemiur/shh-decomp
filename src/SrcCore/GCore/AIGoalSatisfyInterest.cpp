#include "AIGoalSatisfyInterest.h"
#include "AIWorldState.h"
#include "AITools.h"































TAIGoalSatisfyInterest::TAIGoalSatisfyInterest() : m_nBestHintID(0), m_nCurrentHintID(0) // FUNCTION: SHH 0x10689f00
{

}

TAIGoalSatisfyInterest::~TAIGoalSatisfyInterest() // FUNCTION: SHH 0x10689f40
{

}









void TAIGoalSatisfyInterest::CalculateGoalRelevance() // STUB: SHH 0x10689f60
{

	// Recover the relevance checks and thresholds.
















}









void TAIGoalSatisfyInterest::SetWSSatisfaction(TAIWorldState& worldState) // STUB: SHH 0x1068a050 // Resolve the retail stack layout for the interest node property.
{
	TAI* pAI = m_pAI;
	int nObjectID = TAITools::GetAIObjectID(pAI);
	worldState.SetWSProp(WSK_UsingNode, nObjectID, WST_HObject, m_nBestHintID);
}








bool TAIGoalSatisfyInterest::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x1068a090
{
	TAIWorldStateProperty* pProp = worldState.GetWSProp(WSK_UsingNode, TAITools::GetAIObjectID(m_pAI));
	if (pProp && pProp->m_nWSValue && pProp->m_nWSValue == m_nCurrentHintID)
		return true;
	return false;





}

bool TAIGoalSatisfyInterest::FindBestHint() // STUB: SHH 0x1068a0e0
{




	// Recover the retail control flow and call sites.
	return false;


















}

void TAIGoalSatisfyInterest::ActivateGoal() // FUNCTION: SHH 0x1068a170
{
	Parent::ActivateGoal();
	m_nCurrentHintID = m_nBestHintID;

}

void TAIGoalSatisfyInterest::DeactivateGoal() // FUNCTION: SHH 0x1068a190
{
	Parent::DeactivateGoal();
	m_nCurrentHintID = 0;

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068a260 ??_ETAIGoalSatisfyInterest@@UAEPAXI@Z
