#include "AIActionFaceTarget.h"
#include "AI.h"
#include "AIStateBase.h"
#include "IContainmentRegion.h"
























// Creates the action that turns to the target; its effect is set in InitAction().
TAIActionFaceTarget::TAIActionFaceTarget() // FUNCTION: SHH 0x1067aa60
{

}
// Nothing to release beyond the members.
TAIActionFaceTarget::~TAIActionFaceTarget() // FUNCTION: SHH 0x1067aa80
{

}









// Offers this action to the planner as a way to find the target.
void TAIActionFaceTarget::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067aaa0
{
	Parent::InitAction(pActionRecord);









	m_worldStateEffects.SetWSProp(WSK_TargetFound, 0, WST_Int, 1);

}








// Starts the animation sequence. The turning itself comes from the action's record, which can make the AI face
// its target.
void TAIActionFaceTarget::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067aad0
{
	Parent::ActivateAction(pAI, worldState);
	pAI->SetState(STATE_Sequence);

}







// Allows the action if the target is a character with nothing in the way between the two pairs of eyes. A
// containment region that also limits the AI's senses must contain the target.
bool TAIActionFaceTarget::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067ab00
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	if (!TAITools::TargetVisibleFrom(pAI, 0, 0, 0, 0))
		return false;

	if (!(pAI->GetBrain()->Get_TargetType() & TARGET_Character))
		return false;

	if (pAI->GetBrain()->Get_ContainmentRegion())
	{
		IContainmentRegion* pRegion = pAI->GetBrain()->Get_ContainmentRegion();
		if (pRegion->ContainsSenses() && !pRegion->PointInRegion(pAI->GetBrain()->Get_TargetPosition(), 6.0f))
			return false;
	}

	return true;
















}








// Keeps the action going while the target is a character. Stops it in a cutscene that forbids combat.
bool TAIActionFaceTarget::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067abf0
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	if (!TAITools::CanAttackMelee(pAI))
	{
		return false;
	}



	if (!(pAI->GetBrain()->Get_TargetType() & TARGET_Character))
	{
		return false;
	}
	return true;




}








// Returns true once the animation sequence is complete.
bool TAIActionFaceTarget::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067ac50
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067ad10 ??_GTAIActionFaceTarget@@UAEPAXI@Z
