#include "AIGoalSuppressWhileExposed.h"
#include "AIWorldState.h"
#include "AITools.h"

































TAIGoalSuppressWhileExposed::TAIGoalSuppressWhileExposed() // FUNCTION: SHH 0x1068ab60
{

}

TAIGoalSuppressWhileExposed::~TAIGoalSuppressWhileExposed() // FUNCTION: SHH 0x1068ab80
{

}










void TAIGoalSuppressWhileExposed::CalculateGoalRelevance() // STUB: SHH 0x1068aba0
{


	// Recover the relevance checks and thresholds.

































































}









bool TAIGoalSuppressWhileExposed::ReplanRequired() // STUB: SHH 0x1068ade0
{
	// Recover the retail control flow and call sites.


	return false;













}









void TAIGoalSuppressWhileExposed::ActivateGoal() // FUNCTION: SHH 0x1068ae80
{
	Parent::ActivateGoal();
}









void TAIGoalSuppressWhileExposed::DeactivateGoal() // FUNCTION: SHH 0x1068aea0
{
	Parent::DeactivateGoal();
}









void TAIGoalSuppressWhileExposed::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x1068aec0
{
	worldState.SetWSProp(WSK_TargetIsSuppressed, TAITools::GetAIObjectID(m_pAI), WST_Int, 1);
}









bool TAIGoalSuppressWhileExposed::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x1068aef0
{
	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068aff0 ??_GTAIGoalSuppressWhileExposed@@UAEPAXI@Z
