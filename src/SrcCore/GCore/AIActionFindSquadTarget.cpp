#include "AIActionFindSquadTarget.h"
#include "AI.h"
#include "AIStateBase.h"
#include "AIBrain.h"
#include "AITools.h"
#include "AIWeaponTools.h"
#include "AIStateGoto.h"
#include "AISensorMgr.h"
#include "AISensorSeeCharacter.h"
#include "ICharacter.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
#include "AISquad.h"
#include "VariableOperationNames.h"




























TAIActionFindSquadTarget::TAIActionFindSquadTarget() : m_hCachedPartner(0) // FUNCTION: SHH 0x1067ad50
{

}

TAIActionFindSquadTarget::~TAIActionFindSquadTarget() // FUNCTION: SHH 0x1067ad80
{

}









void TAIActionFindSquadTarget::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067ada0
{
	Parent::InitAction(pActionRecord);







	m_worldStateEffects.SetWSProp(WSK_TargetFound, 0, WST_Int, 1);

}









void TAIActionFindSquadTarget::SetDynPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x1067add0
{
	Parent::SetDynPlanWSPreconditions(pAI, worldStateGoal);


	if (TAIWeaponTools::HasRangedWeapon(pAI, false) && TAITools::ShouldAttack(pAI, pAI->GetBrain()->Get_TargetObject(), true))
	{
		m_dynWorldStatePreconditions.SetWSProp(WSK_WeaponArmed, 0, WST_Int, 1);
		m_dynWorldStatePreconditions.SetWSProp(WSK_WeaponLoaded, 0, WST_Int, 1);
	}
}









void TAIActionFindSquadTarget::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067ae60
{
	Parent::ActivateAction(pAI, worldState);



	pAI->SetState(STATE_Goto);
	TAIStateGoto* pGoto = static_cast<TAIStateGoto*>(pAI->GetActiveState(STATE_Goto));

	if (m_hCachedPartner && pGoto)
	{
		pGoto->SetDestObject(m_hCachedPartner, TVector::ZERO);

		pGoto->SetDistanceThreshold(80.0f);
		pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Run);

		pAI->GetBrain()->Set_HeadTrackTarget(true);
		TAISensorSeeCharacter* pSensor = static_cast<TAISensorSeeCharacter*>(pAI->GetSensorMgr()->FindSensor(SENSORTYPE_SeeCharacter));


		if (pSensor)
		{
			ICharacter* pPartner = TAITools::GetCharacterObject(m_hCachedPartner);

			pSensor->SetForceNoCacheObject(pPartner->GetAI()->GetBrain()->Get_TargetObject());
		}
	}









	else if (pGoto)
	{
		pGoto->ForceFail();
	}
}









bool TAIActionFindSquadTarget::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067af70
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (pAI->GetBrain()->Get_TargetVisibleFromEye())
	{
		return false;
	}



	if (pAI->GetBrain()->Get_TargetVisibleRecently())
	{
		return false;
	}



	IAIHint* pHint = pAI->GetCurrentHint(false);
	pHint && pHint->IsCombatHint(); // Retail evaluates this test and discards the result.






	TAISquad* pSquad = pAI->GetCurrentSquad();
	if (pSquad && pSquad->SquadCanSeeTarget(TARGET_Character, pAI->GetBrain()->Get_TargetObject()))
	{


		const TArray<TAI*>& dMembers = pSquad->GetSquadMembers();
		for (TAI* const* it = dMembers.Begin(); it != dMembers.End(); ++it)
		{
			TAI* pMember = *it;
			if (pMember->GetBrain()->Get_TargetVisibleFromEye())
			{


				if ((pMember->GetPosition() - pAI->GetPosition()).Length() < 6400.0)
					continue;





				if (!TAIMgr::GetPathFinder()->HasPath(pAI, pMember->GetPosition(), pMember->GetBrain()->Get_NavMeshFace(), PATHTYPE_INVALID))
				{
					return false;
				}



				m_hCachedPartner = TAITools::GetAIObjectID(pMember);
				return true;
			}
		}
	}

	return false;
}









bool TAIActionFindSquadTarget::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067b170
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



	if (pAI->GetBrain()->Get_TargetVisibleFromEye())
	{
		return false;
	}

	return true;


}









bool TAIActionFindSquadTarget::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067b1e0
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;







}









void TAIActionFindSquadTarget::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067b220
{
	Parent::DeactivateAction(pAI);

	if (!pAI) return;




	pAI->GetBrain()->Set_HeadTrackTarget(false);


	TAISensorSeeCharacter* pSensor = static_cast<TAISensorSeeCharacter*>(pAI->GetSensorMgr()->FindSensor(SENSORTYPE_SeeCharacter));

	if (pSensor)
	{
		pSensor->SetForceNoCacheObject(0);
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067b3d0 ??_GTAIActionFindSquadTarget@@UAEPAXI@Z
