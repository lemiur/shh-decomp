#include "AIGoalAttackOpportunity.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"



































TAIGoalAttackOpportunity::TAIGoalAttackOpportunity() : m_pAttackOpportunity(0), m_hPrimaryTarget(0), m_hAttackObj(0) // FUNCTION: SHH 0x10685060
{

}









void TAIGoalAttackOpportunity::CalculateGoalRelevance() // STUB: SHH 0x106850a0
{


	// Recover the relevance checks and thresholds.





















}

bool TAIGoalAttackOpportunity::ReplanRequired() // FUNCTION: SHH 0x10685180
{
	if (!OpportunityStillExists())
		return true;
	return false;





}









void TAIGoalAttackOpportunity::ActivateGoal() // STUB: SHH 0x106851a0
{
	// Recover the activation and state-machine calls.











}









void TAIGoalAttackOpportunity::DeactivateGoal() // FUNCTION: SHH 0x10685290
{
	Parent::DeactivateGoal();

	m_pAI->GetBrain()->Set_ScriptedTargetObject(0);
}









void TAIGoalAttackOpportunity::SetWSSatisfaction(TAIWorldState& worldState) // STUB: SHH 0x106852c0
{
	// Recover the world-state satisfaction checks.











}









bool TAIGoalAttackOpportunity::IsWSSatisfied(TAIWorldState& worldState) // STUB: SHH 0x106853d0
{



	// Recover the world-state satisfaction checks.

	return false;



















}









IAttackOpportunity* TAIGoalAttackOpportunity::FindBestAttackOpportunity() // STUB: SHH 0x106854e0
{
	// Recover the retail control flow and call sites.
	return 0;











}









bool TAIGoalAttackOpportunity::OpportunityStillExists() // STUB: SHH 0x106855e0
{
	// Recover the retail control flow and call sites.

	return false;









}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106858c0 ??_ETAIGoalAttackOpportunity@@UAEPAXI@Z

// FUNCTION: SHH 0x10685880 ?HandleBuildPlanFailure@TAIGoalBase@@UAEXXZ
// FUNCTION: SHH 0x106858b0 ?UpdateTaskStatus@TAIGoalBase@@UAEXXZ
// STUB: SHH 0x10685900 ?GetAttackObject@IAttackOpportunity@@QAE?AU?$IInstancePtr@UIObject@@@@XZ // Needs the retail caller to emit the inline accessor.
