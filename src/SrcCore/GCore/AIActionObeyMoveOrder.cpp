#include "AIActionObeyMoveOrder.h"
#include "GObjects/AI.h"
#include "AIBrain.h"
#include "AIWorkingMemory.h"
#include "AIStateGoto.h"
#include "GObjects/ICharacter.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
























void TAIActionObeyMoveOrder::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067d5b0
{
	Parent::InitAction(pActionRecord);











	m_worldStateEffects.SetWSProp(WSK_ReactedToWorldStateEvent, 0, WST_WorldStateEvent, 10);
}









bool TAIActionObeyMoveOrder::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x1067d5e0
{


	// Recover the condition checks and early returns.

	return false;


































































}









void TAIActionObeyMoveOrder::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067dcc0
{
	Parent::ActivateAction(pAI, worldState);



	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Desire, 1.0f);
	factQuery.SetDesireType(DESIRE_Move, 1.0f);
	TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);



	pAI->SetState(STATE_Goto);
	TAIStateGoto* pGoto = static_cast<TAIStateGoto*>(pAI->GetActiveState(STATE_Goto));
	if (pGoto)
	{
		pGoto->SetDestPosition(m_vCacheDest, TVector::ZERO, false);
		pGoto->SetDistanceThreshold(pAI->GetCharacter()->GetPrimaryBoundRadius());

		if (pFact && pFact->IsSet(TAIWMFact::FACTMASK_Index))
		{
			pAI->GetBrain()->Set_MovementUrgency((EAIMoveUrgency)pFact->GetIndex());
		}
		else
		{
			pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Jog);
		}
	}
}









void TAIActionObeyMoveOrder::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067de50
{
	Parent::DeactivateAction(pAI);



	TAIWMFact factDelete;
	factDelete.SetFactType(FACT_Desire, 1.0f);
	factDelete.SetDesireType(DESIRE_Move, 1.0f);
	pAI->GetWorkingMemory()->ClearWMFact(factDelete);

	pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_None);
}









bool TAIActionObeyMoveOrder::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067df20
{
	if (StateFailed(pAI, STATE_Goto))
	{
		return false;
	}





	if (!TAIMgr::GetPathFinder()->StraightPathExists(pAI, m_vCacheDest, 0, 0))
	{
		return false;
	}

	return true;
}









bool TAIActionObeyMoveOrder::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067df80
{
	if (StateComplete(pAI, STATE_Goto))
		return true;
	return false;



}
