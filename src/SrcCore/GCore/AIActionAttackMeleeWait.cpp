#include "AIActionAttackMeleeWait.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"
#include "AITools.h"






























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










void TAIActionAttackMeleeWait::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x106781a0
{
	// Recover the activation and state-machine calls.


















}









bool TAIActionAttackMeleeWait::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x10678250
{


	// Recover the condition checks and early returns.

	return false;














































}









bool TAIActionAttackMeleeWait::ValidateAction(TAI* pAI) // STUB: SHH 0x10678380
{
	// Recover the condition checks and early returns.

	return false;


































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

void TAIActionAttackMeleeWait::DebugText(TArray<TString>& debugText, TAI* pAI) const // STUB: SHH 0x10678520
{
	// Recover the debug formatting and output calls.


}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10678700 ??_ETAIActionAttackMeleeWait@@UAEPAXI@Z
