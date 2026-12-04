#include "AIActionRushEnemy.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"
#include "AIStateGoto.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "AITools.h"
#include "GObjects/ICharacter.h"






























TAIActionRushEnemy::TAIActionRushEnemy() : m_eApproachType(APPROACH_Target) // FUNCTION: SHH 0x1067e5d0
{
	m_vPositionToUse.Set(0.0f, 0.0f, 0.0f);
}

TAIActionRushEnemy::~TAIActionRushEnemy() // FUNCTION: SHH 0x1067e640
{

}










void TAIActionRushEnemy::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067e660
{
	Parent::InitAction(pActionRecord);





	m_worldStatePreconditions.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 0);










	m_worldStateEffects.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 1);

}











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









bool TAIActionRushEnemy::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x1067e880
{


	// Recover the condition checks and early returns.

	return false;



























































































}









bool TAIActionRushEnemy::TargetInMeleeRange(TAI* pAI) // FUNCTION: SHH 0x1067ecd0
{

	float fRange = pAI->GetBrain()->Get_CanAttackMelee() ? pAI->GetAttributes()->Get_OuterAttackZoneRadius() : pAI->GetAttributes()->Get_OuterWaitRadius();

	if (pAI->GetBrain()->Get_DistanceToEnemy() > fRange)
	{
		return false;
	}

	return true;
}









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









bool TAIActionRushEnemy::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067ee00
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;









}









void TAIActionRushEnemy::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067ee40
{
	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
		return;
	}

	pAI->UpdateStalkTarget(0);

}

void TAIActionRushEnemy::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x1067ee70
{
	Parent::DebugText(debugText, pAI);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x1067f0c0 ??_GTAIActionRushEnemy@@UAEPAXI@Z
