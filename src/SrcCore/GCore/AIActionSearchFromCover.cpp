#include "AIActionSearchFromCover.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"
#include "AIBrain.h"
#include "AITools.h"
#include "AISensorMgr.h"
#include "AISensorSeeCharacter.h"





























TAIActionSearchFromCover::TAIActionSearchFromCover() // FUNCTION: SHH 0x1067fc20
{

}

TAIActionSearchFromCover::~TAIActionSearchFromCover() // FUNCTION: SHH 0x1067fc40
{

}









void TAIActionSearchFromCover::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067fc60
{
	Parent::InitAction(pActionRecord);









	m_worldStateEffects.SetWSProp(WSK_TargetFound, 0, WST_Int, 1);

}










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

bool TAIActionSearchFromCover::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067ff80
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;





}

void TAIActionSearchFromCover::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067ffc0
{


	RefreshHintFlags(pAI);



	pAI->SetState(STATE_Sequence);

	SetSearchTarget(pAI, pAI->GetBrain()->Get_TargetObject());

	Parent::ActivateAction(pAI, worldState);
}










void TAIActionSearchFromCover::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10680020 // MATCH-PENDING: R17, empty then-branch: the retail code branches around an empty block; its source is not recorded
{
	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
	}
	else
	{
		pAI->GetBrain()->Set_HeadTrackTarget(false);
		SetSearchTarget(pAI, 0);
	}
}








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
