#include "AIActionGotoDisturbance.h"
#include "GObjects/AI.h"
#include "AIBrain.h"
#include "AITools.h"
#include "AIWeaponTools.h"































TAIActionGotoDisturbance::TAIActionGotoDisturbance() // FUNCTION: SHH 0x1067b410
{

}

TAIActionGotoDisturbance::~TAIActionGotoDisturbance() // FUNCTION: SHH 0x1067b430
{

}









void TAIActionGotoDisturbance::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067b450
{
	Parent::InitAction(pActionRecord);











	m_worldStateEffects.SetWSProp(WSK_SurveyedArea, 0, WST_Int, 1);

}









void TAIActionGotoDisturbance::SetDynPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x1067b480
{
	Parent::SetDynPlanWSPreconditions(pAI, worldStateGoal);


	if (TAIWeaponTools::HasRangedWeaponDrawn(pAI, false) && TAITools::ShouldAttack(pAI, pAI->GetBrain()->Get_TargetObject(), true))
	{
		m_dynWorldStatePreconditions.SetWSProp(WSK_WeaponLoaded, 0, WST_Int, 1);
	}
}









float GetDisturbanceDistanceThreshold(TAI* pAI) // STUB: SHH 0x1067b500
{
	// Recover the movement-distance threshold from the character state.
	return 0.0f;
}

void TAIActionGotoDisturbance::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x1067b570
{
	// Recover the activation and state-machine calls.




























}

void TAIActionGotoDisturbance::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067b720
{


	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState)
	{
		pAI->ClearState(STATE_Goto);
	}

	Parent::DeactivateAction(pAI);
}









bool TAIActionGotoDisturbance::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x1067b760
{


	// Recover the condition checks and early returns.

	return false;






















































}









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









bool TAIActionGotoDisturbance::IsActionComplete(TAI* pAI) // STUB: SHH 0x1067ba90
{
	// Recover the completion conditions.
	return false;




}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067bd80 ??_ETAIActionGotoDisturbance@@UAEPAXI@Z
