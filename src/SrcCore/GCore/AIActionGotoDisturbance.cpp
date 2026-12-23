#include "AIActionGotoDisturbance.h"
#include "AI.h"
#include "AIBrain.h"
#include "AITools.h"
#include "AIWeaponTools.h"
#include "ICharacter.h"
#include "AIStateGoto.h"
#include "AIWorkingMemory.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
#include "IAIHint.h"
#include "VariableOperationNames.h"























// Creates the action that walks to a disturbance; its effect is set in InitAction().
TAIActionGotoDisturbance::TAIActionGotoDisturbance() // FUNCTION: SHH 0x1067b410
{

}
// Nothing to release beyond the members.
TAIActionGotoDisturbance::~TAIActionGotoDisturbance() // FUNCTION: SHH 0x1067b430
{

}








// Offers this action to the planner as a way to survey the area.
void TAIActionGotoDisturbance::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067b450
{
	Parent::InitAction(pActionRecord);











	m_worldStateEffects.SetWSProp(WSK_SurveyedArea, 0, WST_Int, 1);

}








// Asks for a loaded weapon first if the AI has a ranged weapon in hand and the target is one to attack.
void TAIActionGotoDisturbance::SetDynPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x1067b480
{
	Parent::SetDynPlanWSPreconditions(pAI, worldStateGoal);


	if (TAIWeaponTools::HasRangedWeaponDrawn(pAI, false) && TAITools::ShouldAttack(pAI, pAI->GetBrain()->Get_TargetObject(), true))
	{
		m_dynWorldStatePreconditions.SetWSProp(WSK_WeaponLoaded, 0, WST_Int, 1);
	}
}








// Returns how close the AI must get to a disturbance: four times its bounding radius, but at least 48 units.
float GetDisturbanceDistanceThreshold(TAI* pAI) // FUNCTION: SHH 0x1067b500
{
	float fThreshold = (MMax((float)(pAI->m_pCharacter->GetPrimaryBoundRadius() * 4.0), 48.0f));
	return fThreshold;

}
// Jogs to the remembered position of the disturbance, or else to its source. Runs the standard start twice.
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
// Stops the movement, even if the AI has not arrived yet.
void TAIActionGotoDisturbance::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067b720
{


	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState)
	{
		pAI->ClearState(STATE_Goto);
	}

	Parent::DeactivateAction(pAI);
}







// Allows the action if the AI's target is a disturbance that is not close by yet and can be reached inside any
// containment region. An AI that waits at an ambush point stays there.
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








// Stops the action if the movement fails or the AI's target is no longer a disturbance.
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







// Returns true once the AI has arrived or is no longer moving there. The disturbance is then forgotten, so that
// it is not investigated again.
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
