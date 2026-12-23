#include "AIGoalObeyMoveOrder.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "AI.h"
#include "AIWorkingMemory.h"
#include "AIAttributes.h"



















// Relevant while the AI has an order to move in its memory.
void TAIGoalObeyMoveOrder::CalculateGoalRelevance() // FUNCTION: SHH 0x106880b0
{


	TAIWMFact factDesireQuery;
	factDesireQuery.SetFactType(FACT_Desire, 1.0f);
	factDesireQuery.SetDesireType(DESIRE_Move, 1.0f);
	if (m_pAI->GetWorkingMemory()->FindWMFact(factDesireQuery))
	{
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_eGoalType);
		return;
	}

	ClearGoalRelevance();
}








// The goal is reached when the AI has reacted to the move order.
void TAIGoalObeyMoveOrder::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x106881c0
{
	TAI* pAI = m_pAI;
	worldState.SetWSProp(WSK_ReactedToWorldStateEvent, TAITools::GetAIObjectID(pAI), WST_WorldStateEvent, WSE_MoveOrder);
}







// Drops the move order if no plan can be made to follow it.
void TAIGoalObeyMoveOrder::HandleBuildPlanFailure() // FUNCTION: SHH 0x10688200
{


	ClearGoalRelevance();

	TAIWMFact factDelete;
	factDelete.SetFactType(FACT_Desire, 1.0f);
	factDelete.SetDesireType(DESIRE_Move, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFact(factDelete);
}
