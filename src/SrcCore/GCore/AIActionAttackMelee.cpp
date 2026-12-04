#include "AIActionAttackMelee.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"
#include "AIStateStalk.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "AITools.h"



























TAIActionAttackMelee::TAIActionAttackMelee() // FUNCTION: SHH 0x10677b30
{

}

TAIActionAttackMelee::~TAIActionAttackMelee() // FUNCTION: SHH 0x10677b50
{

}










void TAIActionAttackMelee::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10677b70
{
	Parent::InitAction(pActionRecord);





	m_worldStatePreconditions.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 0);





	m_worldStateEffects.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 1);

}










void TAIActionAttackMelee::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10677bb0
{
	TAITools::HandleAIInCombat(pAI);


	pAI->UpdateStalkTarget(pAI->GetBrain()->Get_TargetObject());

	TAITools::OfferDialog(pAI, "MTN");

	pAI->SetState(STATE_Stalk);
	TAIStateStalk* pStalk = static_cast<TAIStateStalk*>(pAI->GetActiveState(STATE_Stalk));

	if (pStalk)
	{
		pStalk->SetInnerRadius(pAI->GetAttributes()->Get_InnerAttackZoneRadius());
		pStalk->SetOuterRadius(pAI->GetAttributes()->Get_OuterAttackZoneRadius());
		pStalk->SetApproachAggression(pAI->GetAttributes()->Get_EncroachmentAggression());
	}

	Parent::ActivateAction(pAI, worldState);

}









bool TAIActionAttackMelee::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10677ca0
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!TAITools::CanAttackMelee(pAI))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject() || !pAI->GetBrain()->Get_TargetVisibleFromEye())
	{
		return false;
	}



	if (pAI->GetBrain()->Get_TargetType() != TARGET_Character)
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_CanAttackMelee())
	{
		return false;
	}




	if (pAI->GetAttributes()->Get_AttacksRequireWalkable() && !pAI->GetBrain()->Get_TargetIsWalkable())
	{
		return false;
	}

	if (pAI->GetBrain()->Get_DistanceToEnemy() > pAI->GetAttributes()->Get_OuterAttackZoneRadius())
		return false;



	return true;

}









bool TAIActionAttackMelee::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10677e00
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject() || !pAI->GetBrain()->Get_TargetVisibleFromEye())
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_CanAttackMelee())
	{
		return false;
	}



	if (pAI->GetBrain()->Get_DistanceToEnemy() > pAI->GetAttributes()->Get_OuterAttackZoneRadius())
	{
		return false;
	}




	if (pAI->GetAttributes()->Get_AttacksRequireWalkable() && !pAI->GetBrain()->Get_TargetIsWalkable())
	{
		return false;
	}



	return true;

}









bool TAIActionAttackMelee::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10677f20
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Stalk);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;





}









void TAIActionAttackMelee::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10677f60
{
	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
		return;
	}

	pAI->UpdateStalkTarget(0);
	pAI->ClearState(STATE_Stalk);
}

void TAIActionAttackMelee::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10677fa0
{
	Parent::DebugText(debugText, pAI);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x106780e0 ??_GTAIActionAttackMelee@@UAEPAXI@Z
