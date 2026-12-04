#include "SHV_AIActionFollow.h"
#include "AI.h"



























TAIActionFollow::TAIActionFollow() // FUNCTION: SHH 0x10e01a30
{

}

TAIActionFollow::~TAIActionFollow() // FUNCTION: SHH 0x10e01a50
{

}










void TAIActionFollow::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e01a70
{
	Parent::InitAction(pActionRecord);
	m_worldStateEffects.SetWSProp(WSK_AtObjectPos, 0, WST_Variable, WSK_AtObjectPos);











}









void TAIActionFollow::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x10e01aa0
{
	// Pending the action-specific state and navigation setup.











}









void TAIActionFollow::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10e01b10
{
	Parent::DeactivateAction(pAI);

	pAI->GetBrain()->Set_DestIsDynamic(false);
}









bool TAIActionFollow::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x10e01b40
{
	// Pending the planner context and action prerequisites.
	return false;



























}









bool TAIActionFollow::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e01c10
{
	if (!Parent::ValidateAction(pAI))
		return false;
	if (StateFailed(pAI, STATE_Goto))
		return false;
	return true;








}










bool TAIActionFollow::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e01c50
{
	if (StateComplete(pAI, STATE_Goto))
		return true;
	return false;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e01d10 ??_ETAIActionFollow@@UAEPAXI@Z
