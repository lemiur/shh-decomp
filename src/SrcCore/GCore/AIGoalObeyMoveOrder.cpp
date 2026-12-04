#include "AIGoalObeyMoveOrder.h"
#include "AIWorldState.h"
#include "AITools.h"























void TAIGoalObeyMoveOrder::CalculateGoalRelevance() // STUB: SHH 0x106880b0
{


	// Recover the relevance checks and thresholds.









}









void TAIGoalObeyMoveOrder::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x106881c0
{
	TAI* pAI = m_pAI;
	worldState.SetWSProp(WSK_ReactedToWorldStateEvent, TAITools::GetAIObjectID(pAI), WST_WorldStateEvent, WSE_MoveOrder);
}








void TAIGoalObeyMoveOrder::HandleBuildPlanFailure() // STUB: SHH 0x10688200
{




	// Recover the retail control flow and call sites.



}
