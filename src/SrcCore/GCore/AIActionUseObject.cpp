#include "AIActionUseObject.h"















TAIActionUseObject::TAIActionUseObject() // FUNCTION: SHH 0x10683be0
{

}

TAIActionUseObject::~TAIActionUseObject() // FUNCTION: SHH 0x10683c00
{

}

void TAIActionUseObject::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10683c20
{
	Parent::InitAction(pActionRecord);





	m_worldStatePreconditions.SetWSProp(WSK_AtObjectPos, 0, WST_Variable, WSK_ObjectUsed);





	m_worldStateEffects.SetWSProp(WSK_ObjectUsed, 0, WST_Variable, WSK_ObjectUsed);

}

bool TAIActionUseObject::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10683c60
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;
	return true;







}

void TAIActionUseObject::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x10683c90
{
	// Recover the activation and state-machine calls.









}

void TAIActionUseObject::DeactivateAction(TAI* pAI) // STUB: SHH 0x10683d00
{
	// Recover the activation and state-machine calls.



}

bool TAIActionUseObject::ValidateAction(TAI* pAI) // STUB: SHH 0x10683d50
{
	// Recover the condition checks and early returns.

	return false;








}

bool TAIActionUseObject::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10683d90
{
	if (StateComplete(pAI, STATE_Sequence))
		return true;
	return false;



}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10683e30 ??_GTAIActionUseObject@@UAEPAXI@Z
