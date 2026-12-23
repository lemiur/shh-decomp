// include: c:\slayer\PC
#include "AIActionRushEnemy.h"
#include "SrcCore\GCore\GObjects\AI.h"
#include "AIStateBase.h"
#include "AIStateGoto.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "AITools.h"
#include "ICharacter.h"
#include "AIMgr.h"
#include "AITriggers.h"
#include "AIEvents.h"
#include "AIPathFinder.h"
#include "../../SrcSilentHill/GGame_SilentHill/SHV_AIEnumValues.h"























// Creates the action that runs at the enemy; its planner conditions are set in InitAction().
TAIActionRushEnemy::TAIActionRushEnemy() : m_eApproachType(APPROACH_Target) // FUNCTION: SHH 0x1067e5d0
{
	m_vPositionToUse.Set(0.0f, 0.0f, 0.0f);
}
// Nothing to release beyond the members.
TAIActionRushEnemy::~TAIActionRushEnemy() // FUNCTION: SHH 0x1067e640
{

}








// Offers this action to the planner as a step towards killing a target that is still alive, although it only
// closes the distance.
void TAIActionRushEnemy::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067e660
{
	Parent::InitAction(pActionRecord);





	m_worldStatePreconditions.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 0);










	m_worldStateEffects.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 1);

}








// Runs at the target until it is well inside the AI's attack distance, or inside the waiting distance if the AI
// has no melee permission. If the target itself cannot be reached, it runs to the spot that
// ValidateContextPreconditions() found. Also offers a "BAT" dialog line.
void TAIActionRushEnemy::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067e6a0
{
	pAI->UpdateStalkTarget(pAI->GetBrain()->Get_TargetObject());



	pAI->SetState(STATE_Goto);
	TAIStateGoto* pGoto = static_cast<TAIStateGoto*>(pAI->GetActiveState(STATE_Goto));

	if (pGoto)
	{


		pGoto->SetDynamicRepathThreshold(pAI->GetCharacter()->GetPrimaryBoundRadius());

		if (m_eApproachType == APPROACH_Target)
		{
			pGoto->SetDestObject(pAI->GetBrain()->Get_TargetObject(), TVector::ZERO);

			if (pAI->GetBrain()->Get_CanAttackMelee())
			{
				pGoto->SetDistanceThreshold(pAI->GetAttributes()->Get_OuterAttackZoneRadius() * 0.9f);
			}
			else
			{
				pGoto->SetDistanceThreshold(pAI->GetAttributes()->Get_OuterWaitRadius() * 0.9f);
			}



		}
		else
		{
			pGoto->SetDestPosition(m_vPositionToUse, TVector::ZERO, false);
			pGoto->SetDistanceThreshold(pAI->GetCharacter()->GetPrimaryBoundRadius() * 2.0f);
		}



		pAI->GetBrain()->Set_DestIsDynamic(true);
		pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Run);
	}


	TAITools::OfferDialog(pAI, "BAT");

	Parent::ActivateAction(pAI, worldState);


}





// Allows the rush if the AI has a visible target that it may move to and that is not in range yet. If no path
// leads to the target, a spot at the inner or outer attack distance on the near side is tried; if that fails
// too, an event reports it. Lurkers may rush even without a path. The chosen spot is kept for ActivateAction().
// Never allowed in a cutscene that forbids combat.
bool TAIActionRushEnemy::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067e880
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!TAITools::CanAttackMelee(pAI))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject())
	{
		return false;
	}



	if (pAI->GetBrain()->Get_TargetType() == TARGET_None)
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetVisibleFromEye())
	{
		return false;
	}



	if (!TAITools::CanMoveToTarget(pAI))
	{
		return false;
	}




	m_eApproachType = APPROACH_Target;
	m_vPositionToUse = pAI->GetBrain()->Get_TargetPosition();
	if (!TAIMgr::GetPathFinder()->HasPath(pAI, m_vPositionToUse, PATHTYPE_INVALID))
	{




		if (pAI->GetAttributes()->Get_CharClass() != CHARCLASS_Lurker)
		{



			TVector vDirToEnemy = (pAI->GetBrain()->Get_TargetPosition() - pAI->GetPosition()).Normal();
			float fInnerRadius = pAI->GetAttributes()->Get_InnerAttackZoneRadius();
			float fOuterRadius = pAI->GetAttributes()->Get_OuterAttackZoneRadius();
			float fMaxRadius = pAI->GetBrain()->Get_DistanceToEnemy() - pAI->GetCharacter()->GetPrimaryBoundRadius() * 4.0;


			m_eApproachType = APPROACH_InnerRadius;
			m_vPositionToUse -= vDirToEnemy * fInnerRadius;
			if (fMaxRadius < fInnerRadius || !TAIMgr::GetPathFinder()->HasPath(pAI, m_vPositionToUse, PATHTYPE_INVALID))
			{


				m_eApproachType = APPROACH_OuterRadius;
				m_vPositionToUse -= vDirToEnemy * (fOuterRadius - fInnerRadius);
				if (fMaxRadius < fOuterRadius || !TAIMgr::GetPathFinder()->HasPath(pAI, m_vPositionToUse, PATHTYPE_INVALID))
				{


					pAI->GetEvents()->HandleEvent(AIEVENT_CantPathToEnemy, 0);
					m_vPositionToUse = TVector::ZERO;

					return false;
				}

			}

		}
	}



	else if (TargetInMeleeRange(pAI))
	{
		return false;
	}


	return true;
}







// Returns true if the target is within the AI's outer attack distance, or within its outer waiting distance
// while the AI has no permission to attack in melee.
bool TAIActionRushEnemy::TargetInMeleeRange(TAI* pAI) // FUNCTION: SHH 0x1067ecd0
{

	float fRange = pAI->GetBrain()->Get_CanAttackMelee() ? pAI->GetAttributes()->Get_OuterAttackZoneRadius() : pAI->GetAttributes()->Get_OuterWaitRadius();

	if (pAI->GetBrain()->Get_DistanceToEnemy() > fRange)
	{
		return false;
	}

	return true;
}








// Keeps the rush going until the movement fails or the target is lost.
bool TAIActionRushEnemy::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067ed90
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



	if (!pAI->GetBrain()->Get_TargetObject())
	{
		return false;
	}


	return true;

}








// Returns true once the AI has arrived at its destination.
bool TAIActionRushEnemy::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067ee00
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;









}








// Announces that this AI is no longer stalking anyone.
void TAIActionRushEnemy::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067ee40
{
	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
		return;
	}

	pAI->UpdateStalkTarget(0);

}
// Adds nothing to the standard debug text of name and running time.
void TAIActionRushEnemy::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x1067ee70
{
	Parent::DebugText(debugText, pAI);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x1067f0c0 ??_GTAIActionRushEnemy@@UAEPAXI@Z
