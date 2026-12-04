#include "AIActionApproachEnemy.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"

































TAIActionApproachEnemy::TAIActionApproachEnemy() // FUNCTION: SHH 0x106760c0
{

}

TAIActionApproachEnemy::~TAIActionApproachEnemy() // FUNCTION: SHH 0x106760e0
{

}










void TAIActionApproachEnemy::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10676100
{
	Parent::InitAction(pActionRecord);





	m_worldStatePreconditions.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 0);









	m_worldStateEffects.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 1);
}









void TAIActionApproachEnemy::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x10676140
{
	// Recover the activation and state-machine calls.






















}









bool TAIActionApproachEnemy::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x10676230
{


	// Recover the condition checks and early returns.

	return false;





















































}









bool TAIActionApproachEnemy::TargetInMeleeRange(TAI* pAI) // STUB: SHH 0x10676370
{

	// Recover the retail control flow and call sites.



	return false;












}









bool TAIActionApproachEnemy::ValidateAction(TAI* pAI) // STUB: SHH 0x10676440
{
	// Recover the condition checks and early returns.

	return false;
































}









bool TAIActionApproachEnemy::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10676510
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;






}









void TAIActionApproachEnemy::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10676550
{
	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
		return;
	}

	pAI->UpdateStalkTarget(0);

}

void TAIActionApproachEnemy::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10676580
{
	Parent::DebugText(debugText, pAI);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10676730 ??_ETAIActionApproachEnemy@@UAEPAXI@Z
// FUNCTION: SHH 0x106766e0 ?FailActionProbability@TAIActionBase@@UAEXPAUTAI@@@Z
// FUNCTION: SHH 0x106766f0 ?SetDynPlanWSPreconditions@TAIActionBase@@UAEXPAUTAI@@AAUTAIWorldState@@@Z
// FUNCTION: SHH 0x10676720 ?ApplyContextEffect@TAIActionBase@@UAEXPAUTAI@@PAUTAIWorldState@@1@Z
