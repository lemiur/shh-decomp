#include "AIActionLookAtDisturbance.h"
#include "GObjects/AI.h"
#include "AIBrain.h"
#include "AIWorkingMemory.h"
#include "AIStateBase.h"

















void TAIActionLookAtDisturbance::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067cec0
{
	Parent::InitAction(pActionRecord);











	m_worldStateEffects.SetWSProp(WSK_SurveyedArea, 0, WST_Int, 1);

}

bool TAIActionLookAtDisturbance::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x1067cef0
{


	// Recover the condition checks and early returns.

	return false;
















































}

bool TAIActionLookAtDisturbance::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067d090
{
	return true;
}


void TAIActionLookAtDisturbance::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // STUB: SHH 0x1067d0a0 // Slot order: retail puts hDisturbance, pFact, pState at -4, -8, -0xc; ours differ by local naming.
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
