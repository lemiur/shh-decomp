#include "AIActionSearch.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"






































TAIActionSearch::TAIActionSearch() // FUNCTION: SHH 0x1067f100
{

}

TAIActionSearch::~TAIActionSearch() // FUNCTION: SHH 0x1067f120
{

}










void TAIActionSearch::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067f140
{
	Parent::InitAction(pActionRecord);







	m_worldStateEffects.SetWSProp(WSK_TargetFound, 0, WST_Int, 1);

}









void TAIActionSearch::SetDynPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal) // STUB: SHH 0x1067f170
{
	// Recover the retail control flow and call sites.











}








void TAIActionSearch::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x1067f210
{
	// Recover the activation and state-machine calls.















































}









bool TAIActionSearch::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x1067f460
{


	// Recover the condition checks and early returns.

	return false;





















































}









bool TAIActionSearch::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067f7e0
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Failed)
	{
		return false;
	}



	return true;
}









bool TAIActionSearch::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067f830
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;







}









void TAIActionSearch::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067f870 // MATCH-PENDING: R17, empty then-branch: the retail code branches around an empty block; its source is not recorded
{
	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
	}
	else
	{
		pAI->GetBrain()->Set_HeadTrackTarget(false);
		pAI->ClearState(STATE_Goto);

		SetSearchTarget(pAI, 0);
	}
}








void TAIActionSearch::ClearSearchTask(TAI* pAI, TAIWMFact* pFact) // STUB: SHH 0x1067f8c0
{
	// Recover the retail control flow and call sites.










}









void TAIActionSearch::SetSearchTarget(TAI* pAI, unsigned int hTarget) // STUB: SHH 0x1067f980
{

	// Recover the retail control flow and call sites.





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067fbe0 ??_ETAIActionSearch@@UAEPAXI@Z
