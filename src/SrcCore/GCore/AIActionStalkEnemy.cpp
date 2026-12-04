#include "AIActionStalkEnemy.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"
#include "AIStateStalk.h"
#include "AIBrain.h"
#include "AIAttributes.h"

































TAIActionStalkEnemy::TAIActionStalkEnemy() // FUNCTION: SHH 0x10680200
{

}

TAIActionStalkEnemy::~TAIActionStalkEnemy() // FUNCTION: SHH 0x10680220
{

}










void TAIActionStalkEnemy::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10680240
{

	Parent::InitAction(pActionRecord);





	m_worldStatePreconditions.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 0);







}










void TAIActionStalkEnemy::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10680270
{


	pAI->UpdateStalkTarget(pAI->GetBrain()->Get_TargetObject());



	pAI->SetState(STATE_Stalk);
	TAIStateStalk* pStalk = static_cast<TAIStateStalk*>(pAI->GetActiveState(STATE_Stalk));

	if (pStalk)
	{
		if (pAI->GetBrain()->Get_CanAttackMelee())
		{
			pStalk->SetInnerRadius(pAI->GetAttributes()->Get_InnerAttackZoneRadius());
			pStalk->SetOuterRadius(pAI->GetAttributes()->Get_OuterAttackZoneRadius());
		}
		else
		{
			pStalk->SetInnerRadius(pAI->GetAttributes()->Get_InnerWaitRadius());
			pStalk->SetOuterRadius(pAI->GetAttributes()->Get_OuterWaitRadius());
		}

		pStalk->SetApproachAggression(1.0f);
	}

	Parent::ActivateAction(pAI, worldState);

}









bool TAIActionStalkEnemy::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x106803a0
{


	// Recover the condition checks and early returns.

	return false;





























































}










bool TAIActionStalkEnemy::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10680580
{

	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject())
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetVisibleRecently())
	{
		return false;
	}

	if (!TargetInMeleeRange(pAI))
	{
		return false;
	}




	return true;

}









bool TAIActionStalkEnemy::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10680600
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Stalk);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;







}









void TAIActionStalkEnemy::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10680640
{

	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
		return;
	}

	pAI->UpdateStalkTarget(0);
	pAI->ClearState(STATE_Stalk);
}

void TAIActionStalkEnemy::DebugText(TArray<TString>& debugText, TAI* pAI) const // STUB: SHH 0x10680680
{
	// Recover the debug formatting and output calls.






















}

bool TAIActionStalkEnemy::TargetInMeleeRange(TAI* pAI) // FUNCTION: SHH 0x10680ab0
{


	if (pAI->GetBrain()->Get_DistanceToEnemy() > pAI->GetAttributes()->Get_OuterWaitRadius())
	{
		return false;
	}

	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10680d50 ??_ETAIActionStalkEnemy@@UAEPAXI@Z
