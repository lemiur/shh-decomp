#include "SHV_AIActionRushPosition.h"




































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









bool TAIActionRushPosition::ValidateAction(TAI* pAI) // STUB: SHH 0x10e02bc0
{
	// Pending the action's state transition and status checks.
	return false;














}









bool TAIActionRushPosition::IsActionComplete(TAI* pAI) // STUB: SHH 0x10e02c10
{
	// Pending the action's state transition and status checks.
	return false;














}









void TAIActionRushPosition::DeactivateAction(TAI* pAI) // STUB: SHH 0x10e02c70
{
	// Pending the state cleanup and movement controls.














}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e02dc0 ??_GTAIActionRushPosition@@UAEPAXI@Z
