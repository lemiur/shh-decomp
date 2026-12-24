#include "AIActionSearchFromCover.h"
#include "AI.h"
#include "AIStateBase.h"
#include "AIBrain.h"
#include "AITools.h"
#include "AISensorMgr.h"
#include "AISensorSeeCharacter.h"
#include "VariableOperationNames.h"


















TIDString TAIActionSearchFromCover::PASSIVE_ID = TIDStringLiteral("Passive");








// Creates the action that looks for the target from a cover point; its effect is set in InitAction().
TAIActionSearchFromCover::TAIActionSearchFromCover() // FUNCTION: SHH 0x1067fc20
{

}
// Nothing to release beyond the members.
TAIActionSearchFromCover::~TAIActionSearchFromCover() // FUNCTION: SHH 0x1067fc40
{

}








// Offers this action to the planner as a way to find the target again.
void TAIActionSearchFromCover::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067fc60
{
	Parent::InitAction(pActionRecord);









	m_worldStateEffects.SetWSProp(WSK_TargetFound, 0, WST_Int, 1);

}







// Allows the search if the AI is using a valid cover point. Unless its aggression level is "Passive", the AI is
// refused when it has not seen the target for a while, last finished using a hint more than 2 seconds ago and
// could move to the target.
bool TAIActionSearchFromCover::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067fc90
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}




	bool bAggressive = (pAI->GetBrain()->Get_AggressionLevelName() != PASSIVE_ID);



	if (bAggressive && !pAI->GetBrain()->Get_TargetVisibleRecently() && TAITools::GetElapsedTime() - pAI->GetBrain()->Get_LastHintUseTime() > 2.0 && TAITools::CanMoveTo(pAI, pAI->GetBrain()->Get_TargetPosition(), 6.0f))
	{
		return false;
	}




	if (!AtValidCoverHint(pAI, 0, true, TACTICS_Standard))
		return false;

	return true;



}
// Stops the search under the same conditions that would keep it from starting.
bool TAIActionSearchFromCover::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067fe10
{


	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}




	bool bAggressive = (pAI->GetBrain()->Get_AggressionLevelName() != PASSIVE_ID);



	if (bAggressive && !pAI->GetBrain()->Get_TargetVisibleRecently() && TAITools::GetElapsedTime() - pAI->GetBrain()->Get_LastHintUseTime() > 2.0 && TAITools::CanMoveTo(pAI, pAI->GetBrain()->Get_TargetPosition(), 6.0f))
	{
		return false;
	}




	if (!AtValidCoverHint(pAI, 0, true, TACTICS_Standard))
		return false;

	return true;


}
// Returns true once the search animation is complete.
bool TAIActionSearchFromCover::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067ff80
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;





}
// Starts the search animation. The target's visibility is no longer taken from the cache while it runs.
void TAIActionSearchFromCover::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067ffc0
{


	RefreshHintFlags(pAI);



	pAI->SetState(STATE_Sequence);

	SetSearchTarget(pAI, pAI->GetBrain()->Get_TargetObject());

	Parent::ActivateAction(pAI, worldState);
}









// Lets the sight sensor use cached visibility again, and clears the head tracking flag that nothing reads.
void TAIActionSearchFromCover::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10680020
{
	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
		return;
	}

	pAI->GetBrain()->Set_HeadTrackTarget(false);
	SetSearchTarget(pAI, 0);
}







// Makes the sight sensor check this object's visibility anew each time instead of using the cached result; 0
// turns that off.
void TAIActionSearchFromCover::SetSearchTarget(TAI* pAI, unsigned int hTarget) // FUNCTION: SHH 0x10680070
{

	TAISensorSeeCharacter* pSensor = static_cast<TAISensorSeeCharacter*>(pAI->GetSensorMgr()->FindSensor(SENSORTYPE_SeeCharacter));

	if (pSensor)
	{
		pSensor->SetForceNoCacheObject(hTarget);
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106801c0 ??_ETAIActionSearchFromCover@@UAEPAXI@Z
