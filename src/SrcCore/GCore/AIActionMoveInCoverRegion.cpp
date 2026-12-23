#include "AIActionMoveInCoverRegion.h"
#include "AI.h"
#include "AIStateBase.h"
#include "AIStateGoto.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "GObjects/IObject.h"
#include "VariableOperationNames.h"
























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

bool TAIActionMoveInCoverRegion::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067d310
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}

	if (!(pAI->GetBrain()->Get_HintUsageInfo().m_coverFlags & COVERFLAG_MoveLeft)
		&& !(pAI->GetBrain()->Get_HintUsageInfo().m_coverFlags & COVERFLAG_MoveRight))
	{
		return false;
	}

	if (!AtValidHint(pAI, 0, HINTTYPE_CoverRegion, true, TACTICS_Standard))
	{
		return false;
	}

	return true;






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

void TAIActionMoveInCoverRegion::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x1067d3f0
{

	TAIWorldStateProperty* pProp = pAI->GetWorldState()->GetWSProp(WSK_AtNode);

	if (pProp)
	{


		IObject* pObject = TAITools::GetObject(pProp->m_hWSValue);

		pAI->SetState(STATE_Goto);
		TAIStateGoto* pState = static_cast<TAIStateGoto*>(pAI->GetActiveState(STATE_Goto));
		if (pState)
		{



			pState->SetDestHintCombat(pObject->id, 0, true);
		}
	}



	Parent::ActivateAction(pAI, worldStateGoal);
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
