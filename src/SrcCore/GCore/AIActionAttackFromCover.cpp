#include "AIActionAttackFromCover.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"
#include "AIGoalBase.h"


































TAIActionAttackFromCover::TAIActionAttackFromCover() // FUNCTION: SHH 0x106776d0
{

}

TAIActionAttackFromCover::~TAIActionAttackFromCover() // FUNCTION: SHH 0x106776f0
{

}










void TAIActionAttackFromCover::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10677710
{
	Parent::InitAction(pActionRecord);







	m_worldStatePreconditions.SetWSProp(WSK_WeaponLoaded, 0, WST_Int, 1);
	m_worldStatePreconditions.SetWSProp(WSK_WeaponArmed, 0, WST_Int, 1);







	m_worldStateEffects.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 1);




	m_worldStateEffects.SetWSProp(WSK_AmbushedEnemy, 0, WST_Int, 1);
}










void TAIActionAttackFromCover::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10677780
{


	RefreshHintFlags(pAI);



	TAITools::HandleAIInCombat(pAI);
	pAI->GetBrain()->Set_LastAttackTimeRanged(TAITools::GetElapsedTime());



	pAI->SetState(STATE_Sequence);

	Parent::ActivateAction(pAI, worldState);
}









bool TAIActionAttackFromCover::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x106777f0
{





	// Recover the condition checks and early returns.
	return false;















































}









bool TAIActionAttackFromCover::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x106778f0
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}





	if (pAI->GetBrain()->Get_CurrentGoal()->GetGoalType() != GOALTYPE_Ambush && !pAI->GetBrain()->Get_TargetVisibleFromEye())
	{
		return false;
	}



	if (!AtValidCoverHint(pAI, pAI->GetBrain()->Get_HintUsageInfo().m_coverFlags, true, TACTICS_Standard))
	{
		return false;
	}



	return true;
}









bool TAIActionAttackFromCover::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10677990
{
	if (!Parent::IsActionComplete(pAI))
	{
		return false;
	}



	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
	{


		return true;
	}

	return false;

}









void TAIActionAttackFromCover::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x106779e0
{
	Parent::DeactivateAction(pAI);
}






void TAIActionAttackFromCover::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10677a00
{
	Parent::DebugText(debugText, pAI);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10677af0 ??_ETAIActionAttackFromCover@@UAEPAXI@Z
