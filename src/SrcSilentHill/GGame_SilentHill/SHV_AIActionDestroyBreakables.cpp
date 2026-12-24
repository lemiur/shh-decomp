#include "SHV_AIActionDestroyBreakables.h"
#include "AI.h"
#include "SHV_AIEnumValues.h"
#include "SHV_CharClassNames.h"






















// Sets nothing up beyond the base action. InitAction() adds the "breakable destroyed" conditions.
TAIActionDestroyBreakables::TAIActionDestroyBreakables() // FUNCTION: SHH 0x10e009a0
{

}
// Has nothing to release beyond the base action.
TAIActionDestroyBreakables::~TAIActionDestroyBreakables() // FUNCTION: SHH 0x10e009c0
{

}









// Declares that the AI must be at the breakable, and that the action leaves that breakable destroyed.
void TAIActionDestroyBreakables::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e009e0
{
	Parent::InitAction(pActionRecord);
	m_worldStatePreconditions.SetWSProp(WSK_AtObjectPos, 0, WST_Variable, static_cast<EAIWorldStatePropKey>(WSK_BreakableDestroyed));
	m_worldStateEffects.SetWSProp(static_cast<EAIWorldStatePropKey>(WSK_BreakableDestroyed), 0, WST_Variable, static_cast<EAIWorldStatePropKey>(WSK_BreakableDestroyed));













}








// Starts the sequence state, which plays queued animations, next to the states that are already running. No
// animation is queued here.
void TAIActionDestroyBreakables::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10e00a20
{
	Parent::ActivateAction(pAI, worldState);
	pAI->LayerState(STATE_Sequence);







}








// Adds no conditions of its own: the character's script alone decides whether the action is possible.
bool TAIActionDestroyBreakables::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10e00a50
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;
	return true;







}








// Returns false once the sequence state has failed or is no longer active, which makes the plan invalid.
bool TAIActionDestroyBreakables::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e00a80
{
	if (!Parent::ValidateAction(pAI))
		return false;
	if (StateFailed(pAI, STATE_Sequence))
		return false;
	return true;








}








// Returns true once the sequence has finished or is no longer active. It does not check whether the breakable
// was really destroyed.
bool TAIActionDestroyBreakables::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e00ac0
{
	if (StateComplete(pAI, STATE_Sequence))
		return true;
	return false;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e00b40 ??_GTAIActionDestroyBreakables@@UAEPAXI@Z
