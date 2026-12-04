#include "AIGoalReacquireTarget.h"
#include "AIWorldState.h"
#include "AITools.h"

































TAIGoalReacquireTarget::TAIGoalReacquireTarget() : m_hReacquireTarget(0) // FUNCTION: SHH 0x106891e0
{

}

TAIGoalReacquireTarget::~TAIGoalReacquireTarget() // FUNCTION: SHH 0x10689210
{

}









void TAIGoalReacquireTarget::CalculateGoalRelevance() // STUB: SHH 0x10689230
{


	// Recover the relevance checks and thresholds.


















































}









void TAIGoalReacquireTarget::ActivateGoal() // STUB: SHH 0x10689600
{
	// Recover the activation and state-machine calls.



}

void TAIGoalReacquireTarget::DeactivateGoal() // STUB: SHH 0x10689630
{
	// Recover the activation and state-machine calls.




}

void TAIGoalReacquireTarget::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10689670
{
	worldState.SetWSProp(WSK_TargetFound, TAITools::GetAIObjectID(m_pAI), WST_Int, 1);

}

bool TAIGoalReacquireTarget::ReplanRequired() // STUB: SHH 0x106896a0
{


	// Recover the retail control flow and call sites.

	return false;










}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10689850 ??_GTAIGoalReacquireTarget@@UAEPAXI@Z
