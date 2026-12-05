#include "AIActionSearch.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"
#include "AIBrain.h"
#include "AITools.h"
#include "AIWeaponTools.h"
#include "AIWorkingMemory.h"
#include "AISensorMgr.h"
#include "AISensorSeeCharacter.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
#include "AIStateGoto.h"





























TAIActionSearch::TAIActionSearch() // FUNCTION: SHH 0x1067f100
{

}

TAIActionSearch::~TAIActionSearch() // FUNCTION: SHH 0x1067f120
{

}










void TAIActionSearch::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067f140
{
	Parent::InitAction(pActionRecord);







	m_worldStateEffects.SetWSProp(WSK_TargetFound, 0, WST_Int, 1);

}









void TAIActionSearch::SetDynPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x1067f170
{
	Parent::SetDynPlanWSPreconditions(pAI, worldStateGoal);



	if (TAIWeaponTools::HasAnyWeapon(pAI) && TAITools::ShouldAttack(pAI, pAI->GetBrain()->Get_TargetObject(), true))
	{
		m_dynWorldStatePreconditions.SetWSProp(WSK_WeaponArmed, 0, WST_Int, 1);


		if (TAIWeaponTools::HasRangedWeapon(pAI, true))
			m_dynWorldStatePreconditions.SetWSProp(WSK_WeaponLoaded, 0, WST_Int, 1);
	}
}








void TAIActionSearch::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067f210
{
	Parent::ActivateAction(pAI, worldState);



	pAI->SetState(STATE_Goto);
	TAIStateGoto* pGoto = static_cast<TAIStateGoto*>(pAI->GetActiveState(STATE_Goto));

	if (pGoto)
	{
		pGoto->SetDistanceThreshold(24.0f);



		TAIWMFact factTaskQuery;
		factTaskQuery.SetFactType(FACT_Task, 1.0f);
		factTaskQuery.SetTaskType(TASK_Search, 1.0f);
		TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factTaskQuery);
		if (pFact && pFact->IsSet(TAIWMFact::FACTMASK_Position))
		{
			pGoto->SetDestPosition(pFact->GetPos(), TVector::ZERO, false);

			if (pAI->GetBrain()->Get_TargetVisibleFromEye())
			{
				pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_None);
			}

			if (pFact->IsSet(TAIWMFact::FACTMASK_Index))
			{
				pAI->GetBrain()->Set_MovementUrgency((EAIMoveUrgency)pFact->GetIndex());
			}
		}
		else
		{


			pGoto->SetDestPosition(pAI->GetBrain()->Get_TargetPosition(), TVector::ZERO, false);

			if (pAI->GetBrain()->Get_Awareness() >= AWARE_Alert)
			{
				pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Run);
			}
		}

		pAI->GetBrain()->Set_HeadTrackTarget(true);

		SetSearchTarget(pAI, pAI->GetBrain()->Get_TargetObject());
	}

}









bool TAIActionSearch::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067f460
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}





	TAIWMFact factTaskQuery;
	factTaskQuery.SetFactType(FACT_Task, 1.0f);
	factTaskQuery.SetTaskType(TASK_Search, 1.0f);
	TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factTaskQuery);
	TVector vDestPos;

	if (pFact && pFact->IsSet(TAIWMFact::FACTMASK_Position))
	{
		vDestPos = pFact->GetPos();
	}
	else
	{
		vDestPos = pAI->GetBrain()->Get_TargetPosition();
	}



	if (TAITools::DistanceWithinThreshold(pAI, vDestPos, pAI->GetPosition(), 24.0f))
	{

		if (pFact)
			ClearSearchTask(pAI, pFact);
		return false;
	}



	if (!pFact && pAI->GetBrain()->Get_AggressionLevelName() == PASSIVE_ID && pAI->GetCurrentHint(true))
	{
		return false;
	}



	if (TAITools::CanMoveTo(pAI, vDestPos, 6.0f) && TAIMgr::GetPathFinder()->HasPath(pAI, vDestPos, PATHTYPE_INVALID))
	{
		return true;
	}
	if (pFact)
	{




		ClearSearchTask(pAI, pFact);
	}
	return false;
}









bool TAIActionSearch::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067f7e0
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Failed)
	{
		return false;
	}



	return true;
}









bool TAIActionSearch::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067f830
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;







}









void TAIActionSearch::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067f870 // MATCH-PENDING: R17, empty then-branch: the retail code branches around an empty block; its source is not recorded
{
	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
	}
	else
	{
		pAI->GetBrain()->Set_HeadTrackTarget(false);
		pAI->ClearState(STATE_Goto);

		SetSearchTarget(pAI, 0);
	}
}








void TAIActionSearch::ClearSearchTask(TAI* pAI, TAIWMFact* pFact) // FUNCTION: SHH 0x1067f8c0
{
	if (pFact)
	{
		pAI->GetWorkingMemory()->ClearWMFact(pFact);
	}
	else
	{
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Task, 1.0f);
		factQuery.SetTaskType(TASK_Search, 1.0f);
		pAI->GetWorkingMemory()->ClearWMFact(factQuery);
	}
}









void TAIActionSearch::SetSearchTarget(TAI* pAI, unsigned int hTarget) // FUNCTION: SHH 0x1067f980
{

	TAISensorSeeCharacter* pSensor = static_cast<TAISensorSeeCharacter*>(pAI->GetSensorMgr()->FindSensor(SENSORTYPE_SeeCharacter));

	if (pSensor)
	{
		pSensor->SetForceNoCacheObject(hTarget);
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067fbe0 ??_ETAIActionSearch@@UAEPAXI@Z
