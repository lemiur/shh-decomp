#include "SHV_AIActionGotoRetreatPosition.h"

#include "SHV_AIEnumValues.h"



























TAIActionGotoRetreatPosition::TAIActionGotoRetreatPosition() // FUNCTION: SHH 0x10e02310
{

}

TAIActionGotoRetreatPosition::~TAIActionGotoRetreatPosition() // FUNCTION: SHH 0x10e02330
{

}









void TAIActionGotoRetreatPosition::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e02350
{
	Parent::InitAction(pActionRecord);
	m_worldStateEffects.SetWSProp(static_cast<EAIWorldStatePropKey>(WSK_AtRetreatPosition), 0, WST_Bool, 1);











}









bool TAIActionGotoRetreatPosition::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x10e02380
{
	// Pending the planner context and action prerequisites.
	return false;


























}









void TAIActionGotoRetreatPosition::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x10e02480
{
	// Pending the action-specific state and navigation setup.









}










bool TAIActionGotoRetreatPosition::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e024e0
{
	if (!Parent::ValidateAction(pAI))
		return false;
	if (StateFailed(pAI, STATE_Goto))
		return false;
	return true;







}









bool TAIActionGotoRetreatPosition::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e02520
{
	if (StateComplete(pAI, STATE_Goto))
		return true;
	return false;



}









void TAIActionGotoRetreatPosition::DebugText(TArray<TString>& debugText, TAI* pAI) const // STUB: SHH 0x10e02550
{
	// Pending debug formatting for the retreat state.





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e026d0 ??_ETAIActionGotoRetreatPosition@@UAEPAXI@Z
