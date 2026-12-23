#include "AIActionCoverInSuppressed.h"
#include "AI.h"
#include "AIStateBase.h"
#include "AITools.h"
#include "IAIHint.h"
#include "AIWorkingMemory.h"
#include "VariableOperationNames.h"






















TAIActionCoverInSuppressed::TAIActionCoverInSuppressed() // FUNCTION: SHH 0x1067a3f0
{

}

TAIActionCoverInSuppressed::~TAIActionCoverInSuppressed() // FUNCTION: SHH 0x1067a410
{

}

void TAIActionCoverInSuppressed::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067a430
{
	Parent::InitAction(pActionRecord);




	m_worldStateEffects.SetWSProp(WSK_DisturbanceExists, 0, WST_Int, 0);

}

bool TAIActionCoverInSuppressed::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067a460
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	if (!AtValidCoverHint(pAI, 0, true, TACTICS_Standard))
		return false;

	if (bIsPlanning)
	{
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Danger, 1.0f);
		factQuery.SetDangerType((EAIDangerType)0, 1.0f);
		TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
		if (!pFact)
			return false;
	}

	return true;




























}

void TAIActionCoverInSuppressed::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x1067a580
{






	Parent::ActivateAction(pAI, worldStateGoal);

	TAITools::OfferDialog(pAI, "SCM");

	pAI->SetState(STATE_Sequence);
}

void TAIActionCoverInSuppressed::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067a5c0
{
	Parent::DeactivateAction(pAI);
}


bool TAIActionCoverInSuppressed::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067a5e0
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;





}

bool TAIActionCoverInSuppressed::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067a620
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}

	if (!AtValidCoverHint(pAI, 0, true, TACTICS_Standard))
	{
		return false;
	}

	return true;
}

void TAIActionCoverInSuppressed::ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // FUNCTION: SHH 0x1067a670
{
	ApplyWSEffect(pAI, pWorldStateCur, pWorldStateGoal);

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067a740 ??_GTAIActionCoverInSuppressed@@UAEPAXI@Z
