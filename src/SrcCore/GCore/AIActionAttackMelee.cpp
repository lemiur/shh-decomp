#include "AIActionAttackMelee.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"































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










void TAIActionAttackMelee::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x10677bb0
{
	// Recover the activation and state-machine calls.


















}









bool TAIActionAttackMelee::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x10677ca0
{


	// Recover the condition checks and early returns.

	return false;













































}









bool TAIActionAttackMelee::ValidateAction(TAI* pAI) // STUB: SHH 0x10677e00
{
	// Recover the condition checks and early returns.

	return false;



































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
