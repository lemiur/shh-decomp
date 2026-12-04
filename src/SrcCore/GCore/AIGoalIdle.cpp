#include "AIGoalIdle.h"
#include "AIWorldState.h"
#include "AIDatabase.h"
#include "AITools.h"


























TAIGoalIdle::TAIGoalIdle() // FUNCTION: SHH 0x10687590
{

}

TAIGoalIdle::~TAIGoalIdle() // FUNCTION: SHH 0x106875b0
{

}









void TAIGoalIdle::CalculateGoalRelevance() // FUNCTION: SHH 0x106875d0
{
	m_fGoalRelevance = m_pGoalRecord->fIntrinsicRelevance;




}









void TAIGoalIdle::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x106875f0
{
	TAI* pAI = m_pAI;
	worldState.SetWSProp(WSK_Idling, TAITools::GetAIObjectID(pAI), WST_Int, 1);
}








bool TAIGoalIdle::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x10687630
{


	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10687670 ??_GTAIGoalIdle@@UAEPAXI@Z
