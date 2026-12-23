#include "AIGoalSatisfyInterest.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "AI.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "AIDatabase.h"
#include "AIWorkingMemory.h"
#include "VariableOperationNames.h"
























// Starts without an interest point.
TAIGoalSatisfyInterest::TAIGoalSatisfyInterest() : m_nBestHintID(0), m_nCurrentHintID(0) // FUNCTION: SHH 0x10689f00
{

}
// Nothing to release beyond the members.
TAIGoalSatisfyInterest::~TAIGoalSatisfyInterest() // FUNCTION: SHH 0x10689f40
{

}








// Relevant while the AI is on its way to an interest point, or knows one that it could go to next.
void TAIGoalSatisfyInterest::CalculateGoalRelevance() // FUNCTION: SHH 0x10689f60
{

	if (m_pAI->GetBrain()->Get_CurrentGoal() == this && m_nBestHintID != -1 && m_nBestHintID != m_pAI->GetWorldState()->GetWSProp(WSK_AtNode)->m_hWSValue)
	{

		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_pGoalRecord->eGoalType);
		return;
	}
	m_nBestHintID = -1;
	if (!FindBestHint())
	{
		ClearGoalRelevance();
		return;
	}




	m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_pGoalRecord->eGoalType);
}








// The goal is reached when the AI is using the interest point.
void TAIGoalSatisfyInterest::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x1068a050
{
	TAI* pAI = m_pAI;
	unsigned int subjectID = TAITools::GetAIObjectID(pAI);
	worldState.SetWSProp(WSK_UsingNode, subjectID, WST_HObject, m_nBestHintID);
}







// Returns true while the AI is using the interest point that it set out for.
bool TAIGoalSatisfyInterest::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x1068a090
{
	TAIWorldStateProperty* pProp = worldState.GetWSProp(WSK_UsingNode, TAITools::GetAIObjectID(m_pAI));
	if (pProp && pProp->m_nWSValue && pProp->m_nWSValue == m_nCurrentHintID)
		return true;
	return false;





}
// Picks the best interest point that the AI knows, other than the one it is at. Returns false if none.
bool TAIGoalSatisfyInterest::FindBestHint() // FUNCTION: SHH 0x1068a0e0
{


	unsigned int hExclude = 0;

	TAIWorldStateProperty* pProp = m_pAI->GetWorldState()->GetWSProp(WSK_AtNode);
	if (pProp)
	{
		hExclude = pProp->m_hWSValue;
	}



	TAIWMFact* pInterestFact = m_pAI->GetWorkingMemory()->FindFactHintMax(m_pAI, HINTTYPE_InterestPoint, hExclude, TACTICS_Standard, 0);

	if (!pInterestFact)
	{

		m_nBestHintID = 0;
		return false;
	}


	m_nBestHintID = pInterestFact->GetTargetObject();
	return true;
}
// Remembers which interest point the AI has set out for.
void TAIGoalSatisfyInterest::ActivateGoal() // FUNCTION: SHH 0x1068a170
{
	Parent::ActivateGoal();
	m_nCurrentHintID = m_nBestHintID;

}
// Forgets the interest point.
void TAIGoalSatisfyInterest::DeactivateGoal() // FUNCTION: SHH 0x1068a190
{
	Parent::DeactivateGoal();
	m_nCurrentHintID = 0;

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068a260 ??_ETAIGoalSatisfyInterest@@UAEPAXI@Z
