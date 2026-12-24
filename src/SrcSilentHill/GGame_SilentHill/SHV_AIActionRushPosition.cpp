#include "SHV_AIActionRushPosition.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIStateBase.h"
#include "../../SrcCore/GCore/AIStateGoto.h"
#include "../../SrcCore/GCore/AITools.h"
#include "AIMgr.h"
#include "../../SrcCore/GCore/AIPathFinder.h"
#include "../../SrcCore/GCore/AIWorkingMemory.h"



















TIDString TAIActionRushPosition::AGGRESSIVE_ID = TIDStringLiteral("Aggressive"); // GLOBAL: SHH 0x11debee8







// Sets nothing up beyond the base action. InitAction() adds the "target found" effect.
TAIActionRushPosition::TAIActionRushPosition() // FUNCTION: SHH 0x10e02900
{

}
// Has nothing to release beyond the base action.
TAIActionRushPosition::~TAIActionRushPosition() // FUNCTION: SHH 0x10e02920
{

}









// Declares that rushing to the target's position ends with the target found.
void TAIActionRushPosition::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e02940
{
	Parent::InitAction(pActionRecord);
	m_worldStateEffects.SetWSProp(WSK_TargetFound, 0, WST_Bool, 1);










}







// Runs toward the target's current position. The move counts as finished within 120 units. Also sets the flag
// for turning the head to the target, but nothing reads that flag.
void TAIActionRushPosition::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10e02970
{
	Parent::ActivateAction(pAI, worldState);

	pAI->SetState(STATE_Goto);
	TAIStateGoto* pState = (TAIStateGoto*)pAI->GetActiveState(STATE_Goto);
	if (pState)
	{
		pState->SetDestPosition(pAI->GetBrain()->Get_TargetPosition(), TVector::ZERO, false);
		pState->SetDistanceThreshold(120.0f);
		pAI->GetBrain()->Set_HeadTrackTarget(true);
		pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Run);
	}




}







// Requires an alert AI without a task that is too aggressive to take cover, and a target position that it is
// allowed to go to and can reach.
bool TAIActionRushPosition::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10e02a10
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	if (TAITools::AllowCover(pAI))
		return false;

	if (pAI->GetBrain()->Get_Awareness() < AWARE_Alert)
		return false;

	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	if (pAI->GetWorkingMemory()->FindWMFact(factQuery))
		return false;

	if (TAITools::CanMoveTo(pAI, pAI->GetBrain()->Get_TargetPosition(), 6.0f))
	{
		if (TAIMgr::GetPathFinder()->HasPath(pAI, pAI->GetBrain()->Get_TargetPosition(), PATHTYPE_INVALID))
			return true;
	}
	return false;





















}








// Returns false once the move has failed. Without an active move, the action stays valid.
bool TAIActionRushPosition::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e02bc0
{
	if (!Parent::ValidateAction(pAI))
		return false;

	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Failed)
		return false;

	return true;








}








// Returns true once the AI has arrived, or as soon as it has a clear shot at the target.
bool TAIActionRushPosition::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e02c10
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;

	if (pAI->GetBrain()->Get_TargetVisibleFromWeapon())
		return true;

	return false;








}







// Stops the move if the AI has a clear shot at the target; otherwise the move goes on. Also clears the flag for
// turning the head to the target, which nothing reads.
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
