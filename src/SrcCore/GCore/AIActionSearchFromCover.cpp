#include "AIActionSearchFromCover.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"

































TAIActionSearchFromCover::TAIActionSearchFromCover() // FUNCTION: SHH 0x1067fc20
{

}

TAIActionSearchFromCover::~TAIActionSearchFromCover() // FUNCTION: SHH 0x1067fc40
{

}









void TAIActionSearchFromCover::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067fc60
{
	Parent::InitAction(pActionRecord);









	m_worldStateEffects.SetWSProp(WSK_TargetFound, 0, WST_Int, 1);

}










bool TAIActionSearchFromCover::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x1067fc90
{


	// Recover the condition checks and early returns.

	return false;
























}

bool TAIActionSearchFromCover::ValidateAction(TAI* pAI) // STUB: SHH 0x1067fe10
{


	// Recover the condition checks and early returns.

	return false;























}

bool TAIActionSearchFromCover::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067ff80
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;





}

void TAIActionSearchFromCover::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x1067ffc0
{


	// Recover the activation and state-machine calls.








}










void TAIActionSearchFromCover::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10680020 // MATCH-PENDING: R17, empty then-branch: the retail code branches around an empty block; its source is not recorded
{
	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
	}
	else
	{
		pAI->GetBrain()->Set_HeadTrackTarget(false);
		SetSearchTarget(pAI, 0);
	}
}








void TAIActionSearchFromCover::SetSearchTarget(TAI* pAI, unsigned int hTarget) // STUB: SHH 0x10680070
{

	// Recover the retail control flow and call sites.





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106801c0 ??_ETAIActionSearchFromCover@@UAEPAXI@Z
