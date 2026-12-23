#include "AIActionAttackFromCover.h"
#include "AI.h"
#include "AIStateBase.h"
#include "AIGoalBase.h"
#include "AIWeaponTools.h"
#include "VariableOperationNames.h"































// Creates the action that shoots from a cover point; its planner conditions are set in InitAction().
TAIActionAttackFromCover::TAIActionAttackFromCover() // FUNCTION: SHH 0x106776d0
{

}
// Nothing to release beyond the members.
TAIActionAttackFromCover::~TAIActionAttackFromCover() // FUNCTION: SHH 0x106776f0
{

}








// Offers shooting from cover to the planner as a way to kill the target or to carry out an ambush. It needs a
// weapon that is drawn and loaded.
void TAIActionAttackFromCover::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10677710
{
	Parent::InitAction(pActionRecord);







	m_worldStatePreconditions.SetWSProp(WSK_WeaponLoaded, 0, WST_Int, 1);
	m_worldStatePreconditions.SetWSProp(WSK_WeaponArmed, 0, WST_Int, 1);







	m_worldStateEffects.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 1);




	m_worldStateEffects.SetWSProp(WSK_AmbushedEnemy, 0, WST_Int, 1);
}








// Works out how the current cover point can be used against the target, then starts the attack sequence. It
// also records the time of the attack and informs the AI's containment region.
void TAIActionAttackFromCover::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10677780
{


	RefreshHintFlags(pAI);



	TAITools::HandleAIInCombat(pAI);
	pAI->GetBrain()->Set_LastAttackTimeRanged(TAITools::GetElapsedTime());



	pAI->SetState(STATE_Sequence);

	Parent::ActivateAction(pAI, worldState);
}







// Allows the attack if the AI has a target, is able to shoot and knows how to use its cover point. Unless this
// is an ambush, it must also see the target and be using a cover point that is still tactically valid.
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







// Keeps the attack going while the cover point in use stays valid and the target is visible. During an ambush
// goal the target need not be visible.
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








// Returns true once the attack sequence is complete.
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








// Only does the standard end of an action.
void TAIActionAttackFromCover::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x106779e0
{
	Parent::DeactivateAction(pAI);
}





// Adds nothing to the standard debug text of name and running time.
void TAIActionAttackFromCover::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10677a00
{
	Parent::DebugText(debugText, pAI);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10677af0 ??_ETAIActionAttackFromCover@@UAEPAXI@Z
