#include "AIActionPeekFromHint.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"
#include "AIDatabase.h"
#include "AIBrain.h"
#include "AISensorMgr.h"
#include "AISensorSeeCharacter.h"


























TAIActionPeekFromHint::TAIActionPeekFromHint() // FUNCTION: SHH 0x1067e230
{

}

TAIActionPeekFromHint::~TAIActionPeekFromHint() // FUNCTION: SHH 0x1067e250
{

}









void TAIActionPeekFromHint::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067e270
{
	Parent::InitAction(pActionRecord);










	m_worldStateEffects.SetWSProp(WSK_SurveyedArea, 0, WST_Int, 1);
}










bool TAIActionPeekFromHint::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x1067e2a0
{


	// Recover the condition checks and early returns.

	return false;








































}









bool TAIActionPeekFromHint::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067e390
{


	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	if (!AtValidHint(pAI, 0, m_pActionRecord->eHintType, true, TACTICS_Standard))
	{
		return false;
	}

	return true;
}









bool TAIActionPeekFromHint::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067e3f0
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;





}









void TAIActionPeekFromHint::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x1067e430
{


	RefreshHintFlags(pAI);



	pAI->SetState(STATE_Sequence);




	TAISensorSeeCharacter* pSensor = static_cast<TAISensorSeeCharacter*>(pAI->GetSensorMgr()->FindSensor(SENSORTYPE_SeeCharacter));
	if (pSensor)
	{
		pSensor->SetForceNoCacheObject(pAI->GetBrain()->Get_TargetObject());
	}

	Parent::ActivateAction(pAI, worldState);
}









void TAIActionPeekFromHint::DeactivateAction(TAI* pAI) // STUB: SHH 0x1067e4a0
{
	Parent::DeactivateAction(pAI);




	TAISensorSeeCharacter* pSensor = static_cast<TAISensorSeeCharacter*>(pAI->GetSensorMgr()->FindSensor(SENSORTYPE_SeeCharacter));
	if (pSensor)
	{
		pSensor->SetForceNoCacheObject(0);
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067e590 ??_GTAIActionPeekFromHint@@UAEPAXI@Z
