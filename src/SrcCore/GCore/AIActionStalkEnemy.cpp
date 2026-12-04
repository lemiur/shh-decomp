#include "AIActionStalkEnemy.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"




































TAIActionStalkEnemy::TAIActionStalkEnemy() // FUNCTION: SHH 0x10680200
{

}

TAIActionStalkEnemy::~TAIActionStalkEnemy() // FUNCTION: SHH 0x10680220
{

}










void TAIActionStalkEnemy::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10680240
{

	Parent::InitAction(pActionRecord);





	m_worldStatePreconditions.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 0);







}










void TAIActionStalkEnemy::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x10680270
{


	// Recover the activation and state-machine calls.
























}









bool TAIActionStalkEnemy::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x106803a0
{


	// Recover the condition checks and early returns.

	return false;





























































}










bool TAIActionStalkEnemy::ValidateAction(TAI* pAI) // STUB: SHH 0x10680580
{

	// Recover the condition checks and early returns.

	return false;


























}









bool TAIActionStalkEnemy::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10680600
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Stalk);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;







}









void TAIActionStalkEnemy::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10680640
{

	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
		return;
	}

	pAI->UpdateStalkTarget(0);
	pAI->ClearState(STATE_Stalk);
}

void TAIActionStalkEnemy::DebugText(TArray<TString>& debugText, TAI* pAI) const // STUB: SHH 0x10680680
{
	// Recover the debug formatting and output calls.






















}

bool TAIActionStalkEnemy::TargetInMeleeRange(TAI* pAI) // STUB: SHH 0x10680ab0
{


	// Recover the retail control flow and call sites.

	return false;



}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10680d50 ??_ETAIActionStalkEnemy@@UAEPAXI@Z
