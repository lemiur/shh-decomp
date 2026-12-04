#include "AIActionGotoObject.h"




























TAIActionGotoObject::TAIActionGotoObject() // FUNCTION: SHH 0x1067c530
{

}

TAIActionGotoObject::~TAIActionGotoObject() // FUNCTION: SHH 0x1067c550
{

}









void TAIActionGotoObject::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067c570
{
	Parent::InitAction(pActionRecord);











	m_worldStateEffects.SetWSProp(WSK_AtObjectPos, 0, WST_Variable, WSK_AtObjectPos);

}









bool TAIActionGotoObject::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x1067c5a0
{


	// Recover the condition checks and early returns.

	return false;

































}









void TAIActionGotoObject::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x1067c660
{

	// Recover the activation and state-machine calls.














}









void TAIActionGotoObject::DeactivateAction(TAI* pAI) // STUB: SHH 0x1067c6e0
{
	// Recover the activation and state-machine calls.


}









bool TAIActionGotoObject::ValidateAction(TAI* pAI) // STUB: SHH 0x1067c710
{
	// Recover the condition checks and early returns.

	return false;











}









bool TAIActionGotoObject::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067c750
{
	if (StateComplete(pAI, STATE_Goto))
		return true;
	return false;



}









void TAIActionGotoObject::DebugText(TArray<TString>& debugText, TAI* pAI) const // STUB: SHH 0x1067c780
{
	// Recover the debug formatting and output calls.







}









unsigned int TAIActionGotoObject::GetWorldStateObject(TAIWorldState& worldStateGoal) // STUB: SHH 0x1067c840
{
	// Recover the retail control flow and call sites.
	return 0;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067c950 ??_ETAIActionGotoObject@@UAEPAXI@Z
