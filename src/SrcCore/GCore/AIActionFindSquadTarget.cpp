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



























// Creates the action that runs to a squad member who sees the enemy. No squad member is chosen yet.
TAIActionFindSquadTarget::TAIActionFindSquadTarget() : m_hCachedPartner(0) // FUNCTION: SHH 0x1067ad50
{

}
// Nothing to release beyond the members.
TAIActionFindSquadTarget::~TAIActionFindSquadTarget() // FUNCTION: SHH 0x1067ad80
{

}








// Offers this action to the planner as a way to find the target again.
void TAIActionFindSquadTarget::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067ada0
{
	Parent::InitAction(pActionRecord);







	m_worldStateEffects.SetWSProp(WSK_TargetFound, 0, WST_Int, 1);

}








// Asks for a drawn and loaded weapon first if the AI owns a ranged weapon and its target is one to attack.
void TAIActionFindSquadTarget::SetDynPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x1067add0
{
	Parent::SetDynPlanWSPreconditions(pAI, worldStateGoal);


	if (TAIWeaponTools::HasRangedWeapon(pAI, false) && TAITools::ShouldAttack(pAI, pAI->GetBrain()->Get_TargetObject(), true))
	{
		m_dynWorldStatePreconditions.SetWSProp(WSK_WeaponArmed, 0, WST_Int, 1);
		m_dynWorldStatePreconditions.SetWSProp(WSK_WeaponLoaded, 0, WST_Int, 1);
	}
}






// Runs to the squad member that ValidateContextPreconditions() chose, up to 80 units away from him. The
// visibility of his target is no longer taken from the cache, so it is noticed at once. Also sets the head
// tracking flag, which nothing reads. Without a squad member, the movement fails immediately.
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





// Allows the action if the AI has lost sight of its target while a squad member still sees it, and remembers
// that member as the destination. Members nearer than 6400 units are skipped: the plain distance is compared,
// although the limit looks like the square of 80. The first other member that sees a target must be reachable,
// or the action is refused.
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








// Stops the action once the AI sees the target itself, or if the movement fails.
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








// Returns true once the AI has reached the squad member.
bool TAIActionFindSquadTarget::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067b1e0
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;







}








// Lets the sight sensor use cached visibility again, and clears the head tracking flag that nothing reads.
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
