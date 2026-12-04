#include "AIActionAttackMeleeWait.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"
#include "AITools.h"
#include "AIStateStalk.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "StdString.h"


























TAIActionAttackMeleeWait::TAIActionAttackMeleeWait() // FUNCTION: SHH 0x10678120
{

}

TAIActionAttackMeleeWait::~TAIActionAttackMeleeWait() // FUNCTION: SHH 0x10678140
{

}










void TAIActionAttackMeleeWait::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10678160
{
	Parent::InitAction(pActionRecord);





	m_worldStatePreconditions.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 0);





	m_worldStateEffects.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 1);

}










void TAIActionAttackMeleeWait::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x106781a0
{
	TAITools::HandleAIInCombat(pAI);


	pAI->UpdateStalkTarget(0);



	pAI->SetState(STATE_Stalk);
	TAIStateStalk* pStalk = static_cast<TAIStateStalk*>(pAI->GetActiveState(STATE_Stalk));

	if (pStalk)
	{
		pStalk->SetInnerRadius(pAI->GetAttributes()->Get_InnerWaitRadius());
		pStalk->SetOuterRadius(pAI->GetAttributes()->Get_OuterWaitRadius());
		pStalk->SetApproachAggression(1.0f);
	}

	Parent::ActivateAction(pAI, worldState);

}









bool TAIActionAttackMeleeWait::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10678250
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!TAITools::CanAttackMelee(pAI))
	{
		return false;
	}



	if (pAI->GetBrain()->Get_CanAttackMelee())
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject())
	{
		return false;
	}



	if (pAI->GetBrain()->Get_TargetType() != TARGET_Character)
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetIsWalkable())
	{
		return false;
	}



	if (pAI->GetBrain()->Get_DistanceToEnemy() > pAI->GetAttributes()->Get_OuterWaitRadius() * 1.2f)
	{
		return false;
	}

	return true;

}









bool TAIActionAttackMeleeWait::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10678380
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject())
	{
		return false;
	}



	if (pAI->GetBrain()->Get_CanAttackMelee())
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetIsWalkable())
	{
		return false;
	}



	if (pAI->GetBrain()->Get_DistanceToEnemy() > pAI->GetAttributes()->Get_OuterWaitRadius() * 1.2f)
	{
		return false;
	}



	return true;

}









bool TAIActionAttackMeleeWait::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10678460
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Stalk);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;





}









void TAIActionAttackMeleeWait::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x106784a0
{
	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
		return;
	}

	pAI->UpdateStalkTarget(0);
	pAI->ClearState(STATE_Stalk);

}









bool TAIActionAttackMeleeWait::UpdateAction(TAI* pAI, float fElapsed) // FUNCTION: SHH 0x106784e0
{
	Parent::UpdateAction(pAI, fElapsed);
	TAITools::OfferDialog(pAI, "TNT");
	return true;
}

void TAIActionAttackMeleeWait::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10678520
{
	Parent::DebugText(debugText, pAI);

	debugText.Add(TString("Quadrant= %s", TAITools::QuadrantTypeFromEnum(TAITools::GetOccupiedQuadrant(TAITools::GetAIObjectID(pAI), pAI->GetBrain()->Get_TargetObject()))));
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10678700 ??_ETAIActionAttackMeleeWait@@UAEPAXI@Z
