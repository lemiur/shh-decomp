#include "SHV_AIGoalDodgeGunfire.h"























TAIGoalDodgeGunfire::TAIGoalDodgeGunfire() // FUNCTION: SHH 0x10e04620
{

}

TAIGoalDodgeGunfire::~TAIGoalDodgeGunfire() // FUNCTION: SHH 0x10e04640
{

}

void TAIGoalDodgeGunfire::CalculateGoalRelevance() // STUB: SHH 0x10e04660
{

	// Read the dodge world-state property and look up the dodge desire in working memory.





















}

bool TAIGoalDodgeGunfire::ReplanRequired() // FUNCTION: SHH 0x10e047c0
{
	return false;
}

void TAIGoalDodgeGunfire::ActivateGoal() // FUNCTION: SHH 0x10e047d0
{
	Parent::ActivateGoal();
}

void TAIGoalDodgeGunfire::DeactivateGoal() // FUNCTION: SHH 0x10e047f0
{
	Parent::DeactivateGoal();

	ClearDodgeDesire();
}

void TAIGoalDodgeGunfire::SetWSSatisfaction(TAIWorldState& worldState) // STUB: SHH 0x10e04810
{
	// Set the dodge property and require a safe attack position when necessary.





}

bool TAIGoalDodgeGunfire::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x10e04860
{
	return false;
}

void TAIGoalDodgeGunfire::HandleBuildPlanFailure() // FUNCTION: SHH 0x10e04870
{
	ClearGoalRelevance();
	ClearDodgeDesire();
}


void TAIGoalDodgeGunfire::ClearDodgeDesire() // STUB: SHH 0x10e048a0
{


	// Clear the dodge desire through the AI's working memory.



}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e04a10 ??_ETAIGoalDodgeGunfire@@UAEPAXI@Z
