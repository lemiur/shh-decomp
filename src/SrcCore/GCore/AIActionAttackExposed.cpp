#include "AIActionAttackExposed.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"





























TAIActionAttackExposed::TAIActionAttackExposed() // FUNCTION: SHH 0x10677250
{

}

TAIActionAttackExposed::~TAIActionAttackExposed() // FUNCTION: SHH 0x10677270
{

}










void TAIActionAttackExposed::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10677290
{
	Parent::InitAction(pActionRecord);







	m_worldStatePreconditions.SetWSProp(WSK_WeaponLoaded, 0, WST_Int, 1);
	m_worldStatePreconditions.SetWSProp(WSK_WeaponArmed, 0, WST_Int, 1);







	m_worldStateEffects.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 1);
	m_worldStateEffects.SetWSProp(WSK_TargetIsSuppressed, 0, WST_Int, 1);

}










void TAIActionAttackExposed::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x10677300
{
	// Recover the activation and state-machine calls.













}









bool TAIActionAttackExposed::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x10677370
{


	// Recover the condition checks and early returns.

	return false;








































}









bool TAIActionAttackExposed::ValidateAction(TAI* pAI) // STUB: SHH 0x10677460
{
	// Recover the condition checks and early returns.

	return false;









































}









bool TAIActionAttackExposed::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10677540
{
	if (!Parent::IsActionComplete(pAI))
	{
		return false;
	}

	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (!pState || pState->GetStatus() == STATESTATUS_Complete)
	{
		return true;
	}

	return false;
}

void TAIActionAttackExposed::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10677590
{
	Parent::DebugText(debugText, pAI);
}

bool TAIActionAttackExposed::TooCloseToDestination(TAI* pAI) // FUNCTION: SHH 0x106775b0
{

















	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10677690 ??_GTAIActionAttackExposed@@UAEPAXI@Z
