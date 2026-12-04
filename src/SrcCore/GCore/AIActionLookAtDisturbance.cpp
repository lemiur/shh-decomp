#include "AIActionLookAtDisturbance.h"





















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


void TAIActionLookAtDisturbance::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // STUB: SHH 0x1067d0a0
{




	// Recover the activation and state-machine calls.






































}

bool TAIActionLookAtDisturbance::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067d1b0
{
	if (StateComplete(pAI, STATE_Sequence))
		return true;
	return false;






}
