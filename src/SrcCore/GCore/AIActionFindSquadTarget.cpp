#include "AIActionFindSquadTarget.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"







































TAIActionFindSquadTarget::TAIActionFindSquadTarget() : m_hCachedPartner(0) // FUNCTION: SHH 0x1067ad50
{

}

TAIActionFindSquadTarget::~TAIActionFindSquadTarget() // FUNCTION: SHH 0x1067ad80
{

}









void TAIActionFindSquadTarget::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067ada0
{
	Parent::InitAction(pActionRecord);







	m_worldStateEffects.SetWSProp(WSK_TargetFound, 0, WST_Int, 1);

}









void TAIActionFindSquadTarget::SetDynPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal) // STUB: SHH 0x1067add0
{
	// Recover the retail control flow and call sites.







}









void TAIActionFindSquadTarget::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x1067ae60
{
	// Recover the activation and state-machine calls.





































}









bool TAIActionFindSquadTarget::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x1067af70
{


	// Recover the condition checks and early returns.

	return false;




























































}









bool TAIActionFindSquadTarget::ValidateAction(TAI* pAI) // STUB: SHH 0x1067b170
{
	// Recover the condition checks and early returns.

	return false;




















}









bool TAIActionFindSquadTarget::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067b1e0
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;







}









void TAIActionFindSquadTarget::DeactivateAction(TAI* pAI) // STUB: SHH 0x1067b220
{
	// Recover the activation and state-machine calls.















}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067b3d0 ??_GTAIActionFindSquadTarget@@UAEPAXI@Z
