#include "AIActionRushEnemy.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"



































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











void TAIActionRushEnemy::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x1067e6a0
{
	// Recover the activation and state-machine calls.














































}









bool TAIActionRushEnemy::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x1067e880
{


	// Recover the condition checks and early returns.

	return false;



























































































}









bool TAIActionRushEnemy::TargetInMeleeRange(TAI* pAI) // STUB: SHH 0x1067ecd0
{

	// Recover the retail control flow and call sites.

	return false;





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
