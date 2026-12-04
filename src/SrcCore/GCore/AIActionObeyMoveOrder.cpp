#include "AIActionObeyMoveOrder.h"
#include "GObjects/AI.h"
#include "AIBrain.h"
#include "AIWorkingMemory.h"




























void TAIActionObeyMoveOrder::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067d5b0
{
	Parent::InitAction(pActionRecord);











	m_worldStateEffects.SetWSProp(WSK_ReactedToWorldStateEvent, 0, WST_WorldStateEvent, 10);
}









bool TAIActionObeyMoveOrder::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x1067d5e0
{


	// Recover the condition checks and early returns.

	return false;


































































}









void TAIActionObeyMoveOrder::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x1067dcc0
{
	// Recover the activation and state-machine calls.


























}









void TAIActionObeyMoveOrder::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067de50
{
	Parent::DeactivateAction(pAI);



	TAIWMFact factDelete;
	factDelete.SetFactType(FACT_Desire, 1.0f);
	factDelete.SetDesireType(DESIRE_Move, 1.0f);
	pAI->GetWorkingMemory()->ClearWMFact(factDelete);

	pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_None);
}









bool TAIActionObeyMoveOrder::ValidateAction(TAI* pAI) // STUB: SHH 0x1067df20
{
	// Recover the condition checks and early returns.

	return false;












}









bool TAIActionObeyMoveOrder::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067df80
{
	if (StateComplete(pAI, STATE_Goto))
		return true;
	return false;



}
