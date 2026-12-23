#include "AIActionObeyMoveOrder.h"
#include "AI.h"
#include "AIBrain.h"
#include "AIWorkingMemory.h"
#include "AIStateGoto.h"
#include "ICharacter.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
#include "AITools.h"
#include "VariableOperationNames.h"






















void TAIActionObeyMoveOrder::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067d5b0
{
	Parent::InitAction(pActionRecord);











	m_worldStateEffects.SetWSProp(WSK_ReactedToWorldStateEvent, 0, WST_WorldStateEvent, 10);
}









bool TAIActionObeyMoveOrder::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067d5e0
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (pAI->GetCurrentHint(true))
	{
		return false;
	}



	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Desire, 1.0f);
	factQuery.SetDesireType(DESIRE_Move, 1.0f);
	TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
	float fRadius = pAI->GetCharacter()->GetPrimaryBoundRadius();

	if (!pFact)
	{
		return false;
	}



	if (pFact->IsSet(TAIWMFact::FACTMASK_Direction))
	{
		float fDist = pFact->IsSet(TAIWMFact::FACTMASK_Radius) ? pFact->GetRadius() : 24.0f;
		const TVector& vDir = pFact->GetDir();
		TVector vTestPos = pAI->GetPosition() + (vDir * fDist) + 24.0f;
		m_vCacheDest = pAI->GetPosition() + (vDir * fDist);

		if (TAITools::DistanceWithinThreshold(pAI, pAI->GetPosition(), m_vCacheDest, fRadius))
		{
			return false;
		}

		if (!TAIMgr::GetPathFinder()->StraightPathExists(pAI, vTestPos, 0, 0))
		{
			return false;
		}
	}
	else if (pFact->IsSet(TAIWMFact::FACTMASK_Position))
	{
		m_vCacheDest = pFact->GetPos();

		if (TAITools::DistanceWithinThreshold(pAI, pAI->GetPosition(), m_vCacheDest, fRadius))
		{
			return false;
		}

		if (!TAIMgr::GetPathFinder()->StraightPathExists(pAI, m_vCacheDest, 0, 0))
		{
			return false;
		}
	}
	else
	{
		return false;
	}

	return true;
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
