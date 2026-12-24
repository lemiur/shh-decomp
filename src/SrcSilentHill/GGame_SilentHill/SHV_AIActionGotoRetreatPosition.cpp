#include "SHV_AIActionGotoRetreatPosition.h"
#include "AI.h"
#include "SHV_AIEnumValues.h"
#include "SHV_AIBrainSHV.h"
#include "../../SrcCore/GCore/AIStateGoto.h"
#include "../../SrcCore/GCore/AITools.h"
#include "AIMgr.h"
#include "../../SrcCore/GCore/AIPathFinder.h"
#include "StdDynArray.hpp"




















// Sets nothing up beyond the base action. InitAction() adds the "at retreat position" effect.
TAIActionGotoRetreatPosition::TAIActionGotoRetreatPosition() // FUNCTION: SHH 0x10e02310
{

}
// Has nothing to release beyond the base action.
TAIActionGotoRetreatPosition::~TAIActionGotoRetreatPosition() // FUNCTION: SHH 0x10e02330
{

}








// Declares that the action brings the AI to its retreat position.
void TAIActionGotoRetreatPosition::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e02350
{
	Parent::InitAction(pActionRecord);
	m_worldStateEffects.SetWSProp(static_cast<EAIWorldStatePropKey>(WSK_AtRetreatPosition), 0, WST_Bool, 1);











}







// Returns true if the AI has a retreat position that it is allowed to go to and can reach without passing close
// to its target.
bool TAIActionGotoRetreatPosition::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10e02380
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	TAIBrainSHV* pBrain = (TAIBrainSHV*)pAI->GetBrain();
	if (pBrain->Get_IsRetreatPositionValid())
	{
		if (!TAITools::CanMoveTo(pAI, pBrain->Get_RetreatPosition(), 6.0f))
			return false;
		if (TAIMgr::GetPathFinder()->HasSafePath(pAI, pBrain->Get_RetreatPosition()))
			return true;
	}
	return false;















}








// Ends all running states and starts the move to the retreat position stored in the AI's brain.
void TAIActionGotoRetreatPosition::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10e02480
{
	TAIBrainSHV* pBrain = (TAIBrainSHV*)pAI->GetBrain();
	pAI->SetState(STATE_Goto);
	TAIStateGoto* pStateGoto = (TAIStateGoto*)pAI->GetActiveState(STATE_Goto);
	if (pStateGoto)
	{
		pStateGoto->SetDestPosition(pBrain->Get_RetreatPosition(), TVector::ZERO, false);
	}
	Parent::ActivateAction(pAI, worldState);

}









// Returns false once the move to the retreat position has failed or is no longer active.
bool TAIActionGotoRetreatPosition::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e024e0
{
	if (!Parent::ValidateAction(pAI))
		return false;
	if (StateFailed(pAI, STATE_Goto))
		return false;
	return true;







}








// Returns true once the AI has arrived at the retreat position, or if no move is active.
bool TAIActionGotoRetreatPosition::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e02520
{
	if (StateComplete(pAI, STATE_Goto))
		return true;
	return false;



}








// Adds a line with the coordinates of the retreat position to the AI's debug text.
void TAIActionGotoRetreatPosition::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10e02550
{
	Parent::DebugText(debugText, pAI);

	TAIBrainSHV* pBrain = (TAIBrainSHV*)pAI->GetBrain();
	const TVector& vPos = pBrain->Get_RetreatPosition();
	debugText.Add(TString("Retreating to %.2f,%.2f,%.2f", vPos.x, vPos.y, vPos.z));
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e026d0 ??_ETAIActionGotoRetreatPosition@@UAEPAXI@Z
