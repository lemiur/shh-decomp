#include "AIActionUseObject.h"
#include "GObjects/AI.h"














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

void TAIActionUseObject::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10683d00
{
	Parent::DeactivateAction(pAI);

	pAI->GetBrain()->Set_FaceType(FACETYPE_None);
	pAI->GetBrain()->Set_FaceObject(0);
}

bool TAIActionUseObject::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10683d50
{
	if (!Parent::ValidateAction(pAI))
		return false;

	if (StateFailed(pAI, STATE_Sequence))
		return false;

	return true;








}

bool TAIActionUseObject::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10683d90
{
	if (StateComplete(pAI, STATE_Sequence))
		return true;
	return false;



}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10683e30 ??_GTAIActionUseObject@@UAEPAXI@Z
