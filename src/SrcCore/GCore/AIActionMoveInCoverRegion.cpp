#include "AIActionMoveInCoverRegion.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"





























TAIActionMoveInCoverRegion::TAIActionMoveInCoverRegion() // FUNCTION: SHH 0x1067d2a0
{

}

TAIActionMoveInCoverRegion::~TAIActionMoveInCoverRegion() // FUNCTION: SHH 0x1067d2c0
{

}










void TAIActionMoveInCoverRegion::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067d2e0
{
	Parent::InitAction(pActionRecord);







	m_worldStateEffects.SetWSProp(WSK_DisturbanceExists, 0, WST_Int, 0);

}

bool TAIActionMoveInCoverRegion::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x1067d310
{


	// Recover the condition checks and early returns.

	return false;


















}

bool TAIActionMoveInCoverRegion::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067d3a0
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	if (!AtValidHint(pAI, 0, HINTTYPE_CoverRegion, true, TACTICS_Standard))
	{
		return false;
	}

	return true;
}

void TAIActionMoveInCoverRegion::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // STUB: SHH 0x1067d3f0
{

	// Recover the activation and state-machine calls.





















}

bool TAIActionMoveInCoverRegion::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067d470
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;







}

void TAIActionMoveInCoverRegion::ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // FUNCTION: SHH 0x1067d4b0
{
	ApplyWSEffect(pAI, pWorldStateCur, pWorldStateGoal);


}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067d570 ??_GTAIActionMoveInCoverRegion@@UAEPAXI@Z
