#include "AIActionUseObject.h"
#include "AI.h"













// Creates the action that uses an object; its planner conditions are set in InitAction().
TAIActionUseObject::TAIActionUseObject() // FUNCTION: SHH 0x10683be0
{

}
// Nothing to release beyond the members.
TAIActionUseObject::~TAIActionUseObject() // FUNCTION: SHH 0x10683c00
{

}
// Offers this action as the way to use the object the goal names. The AI must be there first.
void TAIActionUseObject::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10683c20
{
	Parent::InitAction(pActionRecord);





	m_worldStatePreconditions.SetWSProp(WSK_AtObjectPos, 0, WST_Variable, WSK_ObjectUsed);





	m_worldStateEffects.SetWSProp(WSK_ObjectUsed, 0, WST_Variable, WSK_ObjectUsed);

}
// Adds no conditions of its own; only the character's script can refuse.
bool TAIActionUseObject::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10683c60
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;
	return true;







}
// Starts the animation sequence and turns the AI to the object.
void TAIActionUseObject::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10683c90
{
	Parent::ActivateAction(pAI, worldState);

	pAI->SetState(STATE_Sequence);

	TAIWorldStateProperty* pProp = worldState.GetWSProp(WSK_ObjectUsed);
	if (pProp)
	{
		pAI->GetBrain()->Set_FaceType(FACETYPE_Object);
		pAI->GetBrain()->Set_FaceObject(pProp->m_hWSValue);
	}
}
// Ends the action and stops facing the object.
void TAIActionUseObject::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10683d00
{
	Parent::DeactivateAction(pAI);

	pAI->GetBrain()->Set_FaceType(FACETYPE_None);
	pAI->GetBrain()->Set_FaceObject(0);
}
// Stops the action if the animation sequence fails or is no longer active.
bool TAIActionUseObject::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10683d50
{
	if (!Parent::ValidateAction(pAI))
		return false;

	if (StateFailed(pAI, STATE_Sequence))
		return false;

	return true;








}
// Returns true once the animation sequence is complete or no longer active.
bool TAIActionUseObject::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10683d90
{
	if (StateComplete(pAI, STATE_Sequence))
		return true;
	return false;



}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10683e30 ??_GTAIActionUseObject@@UAEPAXI@Z
