#include "SHV_AIActionDestroyBreakables.h"
#include "AI.h"
#include "SHV_AIEnumValues.h"
#include "SHV_CharClassNames.h"























TAIActionDestroyBreakables::TAIActionDestroyBreakables() // FUNCTION: SHH 0x10e009a0
{

}

TAIActionDestroyBreakables::~TAIActionDestroyBreakables() // FUNCTION: SHH 0x10e009c0
{

}










void TAIActionDestroyBreakables::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e009e0
{
	Parent::InitAction(pActionRecord);
	m_worldStatePreconditions.SetWSProp(WSK_AtObjectPos, 0, WST_Variable, static_cast<EAIWorldStatePropKey>(WSK_BreakableDestroyed));
	m_worldStateEffects.SetWSProp(static_cast<EAIWorldStatePropKey>(WSK_BreakableDestroyed), 0, WST_Variable, static_cast<EAIWorldStatePropKey>(WSK_BreakableDestroyed));













}










void TAIActionDestroyBreakables::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10e00a20
{
	Parent::ActivateAction(pAI, worldState);
	pAI->LayerState(STATE_Sequence);







}









bool TAIActionDestroyBreakables::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10e00a50
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;
	return true;







}









bool TAIActionDestroyBreakables::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e00a80
{
	if (!Parent::ValidateAction(pAI))
		return false;
	if (StateFailed(pAI, STATE_Sequence))
		return false;
	return true;








}










bool TAIActionDestroyBreakables::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e00ac0
{
	if (StateComplete(pAI, STATE_Sequence))
		return true;
	return false;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e00b40 ??_GTAIActionDestroyBreakables@@UAEPAXI@Z
