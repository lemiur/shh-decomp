#include "SHV_AIActionFollow.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIStateGoto.h"
#include "../../SrcCore/GCore/AITools.h"
#include "AIMgr.h"
#include "../../SrcCore/GCore/AIPathFinder.h"
#include "SHV_CharClassNames.h"




















// Sets nothing up beyond the base action. InitAction() adds the "at object" effect.
TAIActionFollow::TAIActionFollow() // FUNCTION: SHH 0x10e01a30
{

}
// Has nothing to release beyond the base action.
TAIActionFollow::~TAIActionFollow() // FUNCTION: SHH 0x10e01a50
{

}









// Declares that the action brings the AI to whichever object the goal asks it to be at.
void TAIActionFollow::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e01a70
{
	Parent::InitAction(pActionRecord);
	m_worldStateEffects.SetWSProp(WSK_AtObjectPos, 0, WST_Variable, WSK_AtObjectPos);











}








// Starts walking to the partner named in the world state. The destination follows the partner as it moves.
void TAIActionFollow::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10e01aa0
{
	Parent::ActivateAction(pAI, worldState);

	unsigned int hPartner = worldState.GetWSProp(WSK_AtObjectPos)->m_hWSValue;
	pAI->SetState(STATE_Goto);
	TAIStateGoto* pStateGoto = (TAIStateGoto*)pAI->GetActiveState(STATE_Goto);
	if (pStateGoto)
	{
		pStateGoto->SetDestObject(hPartner, TVector::ZERO);
		pAI->GetBrain()->Set_DestIsDynamic(true);
	}

}








// Stops the destination from following the partner.
void TAIActionFollow::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10e01b10
{
	Parent::DeactivateAction(pAI);

	pAI->GetBrain()->Set_DestIsDynamic(false);
}







// Returns true if the partner exists and there is a path to it. The containment region is checked with the
// position of the AI's target, not with that of the partner.
bool TAIActionFollow::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10e01b40
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	unsigned int hPartner = worldStateGoal.GetWSProp(WSK_AtObjectPos)->m_hWSValue;
	TVector vPartnerPos;
	if (TAITools::GetObjectPosition(hPartner, vPartnerPos))
	{
		if (!TAITools::CanMoveTo(pAI, pAI->GetBrain()->Get_TargetPosition(), 6.0f))
			return false;
		if (!TAIMgr::GetPathFinder()->HasPath(pAI, vPartnerPos, PATHTYPE_INVALID))
			return false;
	}
	else
	{
		return false;
	}
	return true;











}








// Returns false once the move to the partner has failed or is no longer active.
bool TAIActionFollow::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e01c10
{
	if (!Parent::ValidateAction(pAI))
		return false;
	if (StateFailed(pAI, STATE_Goto))
		return false;
	return true;








}









// Returns true once the AI has reached the partner, or if no move is active.
bool TAIActionFollow::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e01c50
{
	if (StateComplete(pAI, STATE_Goto))
		return true;
	return false;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e01d10 ??_ETAIActionFollow@@UAEPAXI@Z
