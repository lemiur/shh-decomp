#include "AIActionGotoHint.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"
































TAIActionGotoHint::TAIActionGotoHint() // FUNCTION: SHH 0x1067bdc0
{

}

TAIActionGotoHint::~TAIActionGotoHint() // FUNCTION: SHH 0x1067bde0
{

}










void TAIActionGotoHint::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067be00
{
	Parent::InitAction(pActionRecord);













	m_worldStateEffects.SetWSProp(WSK_AtNode, 0, WST_Variable, WSK_AtNode);
	m_worldStateEffects.SetWSProp(WSK_AtNodeType, 0, WST_EnumNodeType, NODETYPE_Hint);

}









void TAIActionGotoHint::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x1067be40
{

	// Recover the activation and state-machine calls.














































}









void TAIActionGotoHint::ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // FUNCTION: SHH 0x1067c050
{

}









bool TAIActionGotoHint::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x1067c060
{


	// Recover the condition checks and early returns.

	return false;





















































}











bool TAIActionGotoHint::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067c210
{

	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}

	if (StateFailed(pAI, STATE_Goto))
	{
		return false;
	}



	return true;
}









bool TAIActionGotoHint::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067c250
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;








}









void TAIActionGotoHint::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067c290 // MATCH-PENDING: R17, empty then-branch: the retail code branches around an empty block; its source is not recorded
{
	Parent::DeactivateAction(pAI);

	if (!pAI)
	{







	}
	else
	{
		pAI->GetBrain()->Set_SlideToFinalDest(false);
	}
}

IAIHint* TAIActionGotoHint::GetWorldStateHint(TAIWorldState& worldStateGoal) // STUB: SHH 0x1067c2d0
{

	// Recover the retail control flow and call sites.
	return 0;
























}

void TAIActionGotoHint::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x1067c360
{
	Parent::DebugText(debugText, pAI);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x1067c4f0 ??_GTAIActionGotoHint@@UAEPAXI@Z
