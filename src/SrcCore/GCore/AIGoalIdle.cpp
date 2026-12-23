#include "AIGoalIdle.h"
#include "AIWorldState.h"
#include "AIDatabase.h"
#include "AITools.h"

























// Starts with the plain goal defaults.
TAIGoalIdle::TAIGoalIdle() // FUNCTION: SHH 0x10687590
{

}
// Nothing to release beyond the members.
TAIGoalIdle::~TAIGoalIdle() // FUNCTION: SHH 0x106875b0
{

}







// Always relevant, at the fixed value from the database, so the AI falls back on it when nothing else matters
// more.
void TAIGoalIdle::CalculateGoalRelevance() // FUNCTION: SHH 0x106875d0
{
	m_fGoalRelevance = m_pGoalRecord->fIntrinsicRelevance;




}








// The goal is simply to be idling.
void TAIGoalIdle::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x106875f0
{
	TAI* pAI = m_pAI;
	worldState.SetWSProp(WSK_Idling, TAITools::GetAIObjectID(pAI), WST_Int, 1);
}







// Never satisfied: the AI can idle for as long as it likes.
bool TAIGoalIdle::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x10687630
{


	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10687670 ??_GTAIGoalIdle@@UAEPAXI@Z
