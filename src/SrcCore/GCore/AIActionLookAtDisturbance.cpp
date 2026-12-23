#include "AIActionLookAtDisturbance.h"
#include "AI.h"
#include "AIBrain.h"
#include "AIWorkingMemory.h"
#include "AIStateBase.h"
#include "AITools.h"
#include "GObjects/GO.h"













// Offers this action to the planner as a way to survey the area without walking anywhere.
void TAIActionLookAtDisturbance::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067cec0
{
	Parent::InitAction(pActionRecord);











	m_worldStateEffects.SetWSProp(WSK_SurveyedArea, 0, WST_Int, 1);

}
// Allows the action if the AI has a clear view of a known disturbance, unless that is a target it sees already.
bool TAIActionLookAtDisturbance::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067cef0
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	unsigned int hDisturbance = 0;
	if (pAI->GetBrain()->Get_TargetType() != TARGET_Disturbance)
	{
		TAIWMFact* pFact = pAI->GetWorkingMemory()->FindFactDisturbanceMax();
		if (!pFact || pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus) == 0.0f)
			return false;
		hDisturbance = pFact->GetTargetObject();
	}
	else
	{
		hDisturbance = pAI->GetBrain()->Get_TargetObject();
		if (pAI->GetBrain()->Get_TargetVisibleFromEye())
			return false;
	}

	TCollision col;
	TVector vEyePos;
	TVector vDistPos;
	if (!TAITools::GetObjectEyePosition(pAI->GetHOBJECT(), vEyePos))
		return false;
	if (!TAITools::GetObjectEyePosition(hDisturbance, vDistPos))
		return false;

	if (TAITools::TargetVisibleFrom(pAI, 0, 0, 0, hDisturbance))
		return true;

	return false;
















































}
// Always returns true: the action sets no condition that would stop it once it has started.
bool TAIActionLookAtDisturbance::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067d090
{
	return true;
}

// Turns the AI towards the disturbance and starts the animation sequence. Does nothing if it knows none.
void TAIActionLookAtDisturbance::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x1067d0a0
{




	unsigned int hDisturbance = 0;
	TAIWMFact* pDisturbanceFact;
	if (pAI->GetBrain()->Get_TargetType() == TARGET_Disturbance)
	{
		hDisturbance = pAI->GetBrain()->Get_TargetObject();
	}
	else
	{
		pDisturbanceFact = pAI->GetWorkingMemory()->FindFactDisturbanceMax();



		if (!pDisturbanceFact)
			return;



		hDisturbance = pDisturbanceFact->GetTargetObject();
	}

	pAI->SetState(STATE_Sequence);




	Parent::ActivateAction(pAI, worldStateGoal);





	pAI->GetBrain()->Set_FaceObject(0);
	pAI->GetBrain()->Set_FaceType(FACETYPE_None);

	TAIStateBase* pActiveState = pAI->GetActiveState(STATE_Goto);
	if (!pActiveState || pActiveState->GetStatus() != STATESTATUS_Ready)
	{
		pAI->GetBrain()->Set_FaceObject(hDisturbance);
		pAI->GetBrain()->Set_FaceType(FACETYPE_Object);
	}
}
bool TAIActionLookAtDisturbance::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067d1b0
{
	if (StateComplete(pAI, STATE_Sequence))
		return true;
	return false;






}
