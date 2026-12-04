#include "SHV_AIActionGotoEnemyVisiblePosition.h"

























TAIActionGotoEnemyVisiblePosition::TAIActionGotoEnemyVisiblePosition() // FUNCTION: SHH 0x10e01d50
{

}

TAIActionGotoEnemyVisiblePosition::~TAIActionGotoEnemyVisiblePosition() // FUNCTION: SHH 0x10e01d70
{

}

void TAIActionGotoEnemyVisiblePosition::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e01d90
{
	Parent::InitAction(pActionRecord);
	m_worldStateEffects.SetWSProp(WSK_TargetFound, 0, WST_Bool, 1);










}

bool TAIActionGotoEnemyVisiblePosition::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x10e01dc0
{
	// Pending the planner context and action prerequisites.
	return false;












































}

void TAIActionGotoEnemyVisiblePosition::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x10e02070
{
	// Pending the action-specific state and navigation setup.


















}

bool TAIActionGotoEnemyVisiblePosition::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e02140
{
	if (!Parent::ValidateAction(pAI))
		return false;
	return true;



}

bool TAIActionGotoEnemyVisiblePosition::IsActionComplete(TAI* pAI) // STUB: SHH 0x10e02170
{
	if (StateFailed(pAI, STATE_Goto))
		return true;
	if (StateComplete(pAI, STATE_Goto))
		return true;
	return false;

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e022d0 ??_GTAIActionGotoEnemyVisiblePosition@@UAEPAXI@Z
