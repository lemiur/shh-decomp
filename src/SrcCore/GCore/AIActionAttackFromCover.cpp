#include "AIActionAttackFromCover.h"
#include "AI.h"
#include "AIStateBase.h"
#include "AIGoalBase.h"
#include "AIWeaponTools.h"
#include "VariableOperationNames.h"
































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









bool TAIActionAttackFromCover::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x106777f0
{
	bool bIsAmbush = false;
	TAIWorldStateProperty* pProp = worldStateGoal.GetWSProp(WSK_AmbushedEnemy);
	if (pProp && pProp->m_bWSValue)
	{
		bIsAmbush = true;
	}

	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	if (!pAI->GetBrain()->Get_TargetObject())
		return false;

	if (!bIsAmbush && !pAI->GetBrain()->Get_TargetVisibleFromEye())
		return false;

	if (!TAIWeaponTools::CanShoot(pAI))
		return false;

	if (pAI->GetBrain()->Get_HintUsageInfo().m_coverFlags == 0)
		return false;

	if (!bIsAmbush && !AtValidCoverHint(pAI, 0, true, TACTICS_Standard))
		return false;

	return true;















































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
