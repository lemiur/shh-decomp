#include "AIActionPeekFromHint.h"
#include "AI.h"
#include "AIStateBase.h"
#include "AIDatabase.h"
#include "AIBrain.h"
#include "AISensorMgr.h"
#include "AISensorSeeCharacter.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "IAIHint.h"
#include "VariableOperationNames.h"





















// Creates the action that peeks out from a hint; its effect is set in InitAction().
TAIActionPeekFromHint::TAIActionPeekFromHint() // FUNCTION: SHH 0x1067e230
{

}
// Nothing to release beyond the members.
TAIActionPeekFromHint::~TAIActionPeekFromHint() // FUNCTION: SHH 0x1067e250
{

}








// Offers this action to the planner as a way to survey the area.
void TAIActionPeekFromHint::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067e270
{
	Parent::InitAction(pActionRecord);










	m_worldStateEffects.SetWSProp(WSK_SurveyedArea, 0, WST_Int, 1);
}







// Allows peeking if the AI is using a hint of the type in the action's record, the hint is still tactically
// valid, and the brain holds cover flags for it, which say for example whether to look out to the left, to the
// right or over the top.
bool TAIActionPeekFromHint::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067e2a0
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	TAIWorldStateProperty* pWSProp = pAI->GetWorldState()->GetWSProp(WSK_AtNode);
	if (!pWSProp)
	{
		return false;
	}

	IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(pWSProp->m_hWSValue));
	if (!pHint)
	{
		return false;
	}




	if (m_pActionRecord->eHintType != HINTTYPE_INVALID && pHint->GetHintType() != m_pActionRecord->eHintType)
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_HintUsageInfo().m_coverFlags)
	{
		return false;
	}



	if (!AtValidHint(pAI, 0, m_pActionRecord->eHintType, true, TACTICS_Standard))
	{
		return false;
	}

	return true;

}








// Keeps the action going while the hint in use stays tactically valid.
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








// Returns true once the peek sequence is complete.
bool TAIActionPeekFromHint::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067e3f0
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;





}







// Works out how to look out from the hint and starts the peek sequence. While it runs, the visibility of the
// target is not taken from the cache, so the AI notices the target at once.
void TAIActionPeekFromHint::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067e430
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








// Lets the sight sensor use cached visibility results again.
void TAIActionPeekFromHint::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067e4a0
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
