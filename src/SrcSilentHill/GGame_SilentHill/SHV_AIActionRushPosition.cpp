#include "SHV_AIActionRushPosition.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIStateBase.h"


































TAIActionRushPosition::TAIActionRushPosition() // FUNCTION: SHH 0x10e02900
{

}

TAIActionRushPosition::~TAIActionRushPosition() // FUNCTION: SHH 0x10e02920
{

}










void TAIActionRushPosition::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e02940
{
	Parent::InitAction(pActionRecord);
	m_worldStateEffects.SetWSProp(WSK_TargetFound, 0, WST_Bool, 1);










}









void TAIActionRushPosition::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x10e02970
{
	// Pending the action-specific state and navigation setup.















}









bool TAIActionRushPosition::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x10e02a10
{
	// Pending the planner context and action prerequisites.
	return false;








































}









bool TAIActionRushPosition::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e02bc0
{
	if (!Parent::ValidateAction(pAI))
		return false;

	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Failed)
		return false;

	return true;








}









bool TAIActionRushPosition::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e02c10
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;

	if (pAI->GetBrain()->Get_TargetVisibleFromWeapon())
		return true;

	return false;








}









void TAIActionRushPosition::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10e02c70
{
	Parent::DeactivateAction(pAI);
	if (!pAI)
		return;

	pAI->GetBrain()->Set_HeadTrackTarget(false);
	if (pAI->GetBrain()->Get_TargetVisibleFromWeapon())
		pAI->ClearState(STATE_Goto);








}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e02dc0 ??_GTAIActionRushPosition@@UAEPAXI@Z
