#include "AIActionGotoDisturbance.h"
#include "GObjects/AI.h"
#include "AIBrain.h"
#include "AITools.h"
#include "AIWeaponTools.h"
#include "GObjects/ICharacter.h"
#include "AIStateGoto.h"
#include "AIWorkingMemory.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
#include "IAIHint.h"

























TAIActionGotoDisturbance::TAIActionGotoDisturbance() // FUNCTION: SHH 0x1067b410
{

}

TAIActionGotoDisturbance::~TAIActionGotoDisturbance() // FUNCTION: SHH 0x1067b430
{

}









void TAIActionGotoDisturbance::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067b450
{
	Parent::InitAction(pActionRecord);











	m_worldStateEffects.SetWSProp(WSK_SurveyedArea, 0, WST_Int, 1);

}









void TAIActionGotoDisturbance::SetDynPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x1067b480
{
	Parent::SetDynPlanWSPreconditions(pAI, worldStateGoal);


	if (TAIWeaponTools::HasRangedWeaponDrawn(pAI, false) && TAITools::ShouldAttack(pAI, pAI->GetBrain()->Get_TargetObject(), true))
	{
		m_dynWorldStatePreconditions.SetWSProp(WSK_WeaponLoaded, 0, WST_Int, 1);
	}
}









float GetDisturbanceDistanceThreshold(TAI* pAI) // STUB: SHH 0x1067b500 // MathMax<float>(radius * 4.0, 48.0) as an argument reproduces the dispatch order and double jmp, but retail also copies a return temp at -0xc into the local
{
	float fRange = pAI->m_pCharacter->GetPrimaryBoundRadius() * 4.0;
	float fDistThreshold = (fRange > 48.0) ? fRange : 48.0f;
	return fDistThreshold;
}

void TAIActionGotoDisturbance::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067b570
{
	Parent::ActivateAction(pAI, worldState);



	pAI->SetState(STATE_Goto);
	TAIStateGoto* pGoto = static_cast<TAIStateGoto*>(pAI->GetActiveState(STATE_Goto));
	if (pGoto)
	{


		TAIWMFact factDisturbance;
		factDisturbance.SetFactType(FACT_Disturbance, 1.0f);
		factDisturbance.SetTargetObject(pAI->GetBrain()->Get_TargetObject(), 1.0f);
		TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factDisturbance);
		if (pFact && pFact->IsSet(TAIWMFact::FACTMASK_Position))
		{
			pGoto->SetDestPosition(pFact->GetPos(), TVector::ZERO, false);
		}
		else
		{
			pGoto->SetDestObject(pAI->GetBrain()->Get_TargetObject(), TVector::ZERO);
		}

		pGoto->SetDistanceThreshold(GetDisturbanceDistanceThreshold(pAI));
	}

	pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Jog);

	Parent::ActivateAction(pAI, worldState);
}

void TAIActionGotoDisturbance::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067b720
{


	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState)
	{
		pAI->ClearState(STATE_Goto);
	}

	Parent::DeactivateAction(pAI);
}









bool TAIActionGotoDisturbance::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067b760
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (pAI->GetBrain()->Get_TargetType() != TARGET_Disturbance)
	{
		return false;
	}



	IAIHint* pHint = pAI->GetCurrentHint(false);
	if (pHint && pHint->GetHintType() == HINTTYPE_AmbushPoint)
	{
		return false;
	}


	TVector vDisturbancePosition;

	TAIWMFact factDisturbance;
	factDisturbance.SetFactType(FACT_Disturbance, 1.0f);
	factDisturbance.SetTargetObject(pAI->GetBrain()->Get_TargetObject(), 1.0f);
	TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factDisturbance);
	if (pFact && pFact->IsSet(TAIWMFact::FACTMASK_Position))
	{
		vDisturbancePosition = pFact->GetPos();
	}
	else
	{
		vDisturbancePosition = pAI->GetBrain()->Get_TargetPosition();
	}

	if (TAITools::DistanceWithinThreshold(pAI, vDisturbancePosition, pAI->GetPosition(), GetDisturbanceDistanceThreshold(pAI)))
	{
		return false;
	}



	if (!TAITools::CanMoveTo(pAI, pAI->GetBrain()->Get_TargetPosition(), 6.0f))
	{
		return false;
	}




	if (!TAIMgr::GetPathFinder()->HasPath(pAI, pAI->GetBrain()->Get_TargetPosition(), PATHTYPE_INVALID))
	{
		return false;
	}

	return true;
}









bool TAIActionGotoDisturbance::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067ba30
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}





	if (pAI->GetBrain()->Get_TargetType() != TARGET_Disturbance)
	{
		return false;
	}



	if (StateFailed(pAI, STATE_Goto))
	{
		return false;
	}
	return true;

}









bool TAIActionGotoDisturbance::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067ba90
{
	if (StateComplete(pAI, STATE_Goto))
	{
		if (pAI->GetBrain()->Get_TargetType() == TARGET_Disturbance)
		{
			TAIWMFact factQuery;
			factQuery.SetFactType(FACT_Disturbance, 1.0f);
			factQuery.SetTargetObject(pAI->GetBrain()->Get_TargetObject(), 1.0f);
			pAI->GetWorkingMemory()->ClearWMFact(factQuery);
		}
		return true;
	}
	return false;




}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067bd80 ??_ETAIActionGotoDisturbance@@UAEPAXI@Z
