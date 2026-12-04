#include "AIGoalFlee.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "IAIHint.h"
























TAIGoalFlee::TAIGoalFlee() : m_pFleeHint(0) // FUNCTION: SHH 0x10687140
{

}

TAIGoalFlee::~TAIGoalFlee() // FUNCTION: SHH 0x10687170
{

}

void TAIGoalFlee::CalculateGoalRelevance() // STUB: SHH 0x10687190
{




	// Recover the relevance checks and thresholds.





























}

void TAIGoalFlee::ActivateGoal() // STUB: SHH 0x106872f0
{
	// Recover the activation and state-machine calls.






}

void TAIGoalFlee::DeactivateGoal() // FUNCTION: SHH 0x10687350
{
	Parent::DeactivateGoal();
}

void TAIGoalFlee::SetWSSatisfaction(TAIWorldState& worldState) // STUB: SHH 0x10687370 // Resolve the retail stack layout for the flee node property.
{
	TAI* pAI = m_pAI;
	int nObjectID = TAITools::GetAIObjectID(pAI);
	worldState.SetWSProp(WSK_UsingNode, nObjectID, WST_HObject, m_pFleeHint->id);
}
bool TAIGoalFlee::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x106873c0
{
	TAIWorldStateProperty* pProp = worldState.GetWSProp(WSK_UsingNode);
	if (m_pFleeHint && pProp && pProp->m_nWSValue == m_pFleeHint->id)
		return true;
	return false;






}

IAIHint* TAIGoalFlee::FindValidFleeHint() // STUB: SHH 0x10687410
{
	// Recover the retail control flow and call sites.
	return 0;






}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10687550 ??_GTAIGoalFlee@@UAEPAXI@Z
