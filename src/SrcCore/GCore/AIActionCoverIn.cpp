#include "AIActionCoverIn.h"
#include "AI.h"
#include "AIStateBase.h"
#include "VariableOperationNames.h"


























TAIActionCoverIn::TAIActionCoverIn() // FUNCTION: SHH 0x1067a150
{

}

TAIActionCoverIn::~TAIActionCoverIn() // FUNCTION: SHH 0x1067a170
{

}

void TAIActionCoverIn::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067a190
{
	Parent::InitAction(pActionRecord);





	m_worldStateEffects.SetWSProp(WSK_CoverStatus, 0, WST_EnumCoverStatus, WS_CS_Covered);

}


bool TAIActionCoverIn::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067a1c0
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!AtValidHint(pAI, 0, HINTTYPE_INVALID, false, TACTICS_Standard))
	{
		return false;
	}

































	return true;

}

bool TAIActionCoverIn::ValidateWSPreconditions(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal, EAIWorldStatePropKey* pFailedWSK) // FUNCTION: SHH 0x1067a210
{
	if (!Parent::ValidateWSPreconditions(pAI, worldStateCur, worldStateGoal, pFailedWSK))
		return false;
	return true;







}

void TAIActionCoverIn::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x1067a250
{
	Parent::ActivateAction(pAI, worldStateGoal);
	pAI->SetState(STATE_Sequence);









}

void TAIActionCoverIn::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067a280
{
	Parent::DeactivateAction(pAI);
}


bool TAIActionCoverIn::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067a2a0
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;





}

bool TAIActionCoverIn::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067a2e0
{
	if (!Parent::ValidateAction(pAI))
		return false;
	return true;



}

void TAIActionCoverIn::ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // FUNCTION: SHH 0x1067a310
{
	ApplyWSEffect(pAI, pWorldStateCur, pWorldStateGoal);

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067a3b0 ??_ETAIActionCoverIn@@UAEPAXI@Z
