#include "AIActionAttackObject.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"




























void TAIActionAttackObject::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10678740
{
	Parent::InitAction(pActionRecord);







	m_worldStatePreconditions.SetWSProp(WSK_WeaponLoaded, 0, WST_Int, 1);
	m_worldStatePreconditions.SetWSProp(WSK_WeaponArmed, 0, WST_Int, 1);







	m_worldStateEffects.SetWSProp(WSK_ObjectDestroyed, 0, WST_Variable, WSK_ObjectDestroyed);
}









void TAIActionAttackObject::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x106787a0
{
	// Recover the activation and state-machine calls.







}









void TAIActionAttackObject::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10678800
{
	Parent::DeactivateAction(pAI);
}









bool TAIActionAttackObject::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x10678820
{


	// Recover the condition checks and early returns.

	return false;


























}









bool TAIActionAttackObject::ValidateAction(TAI* pAI) // STUB: SHH 0x106788d0
{
	// Recover the condition checks and early returns.

	return false;




















}









bool TAIActionAttackObject::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10678960
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (!pState || pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;



}
