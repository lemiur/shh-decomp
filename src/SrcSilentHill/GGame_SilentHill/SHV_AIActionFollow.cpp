#include "SHV_AIActionFollow.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIStateGoto.h"
#include "../../SrcCore/GCore/AITools.h"
#include "AIMgr.h"
#include "../../SrcCore/GCore/AIPathFinder.h"
#include "SHV_CharClassNames.h"





















TAIActionFollow::TAIActionFollow() // FUNCTION: SHH 0x10e01a30
{

}

TAIActionFollow::~TAIActionFollow() // FUNCTION: SHH 0x10e01a50
{

}










void TAIActionFollow::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e01a70
{
	Parent::InitAction(pActionRecord);
	m_worldStateEffects.SetWSProp(WSK_AtObjectPos, 0, WST_Variable, WSK_AtObjectPos);











}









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









void TAIActionFollow::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10e01b10
{
	Parent::DeactivateAction(pAI);

	pAI->GetBrain()->Set_DestIsDynamic(false);
}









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









bool TAIActionFollow::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e01c10
{
	if (!Parent::ValidateAction(pAI))
		return false;
	if (StateFailed(pAI, STATE_Goto))
		return false;
	return true;








}










bool TAIActionFollow::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e01c50
{
	if (StateComplete(pAI, STATE_Goto))
		return true;
	return false;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e01d10 ??_ETAIActionFollow@@UAEPAXI@Z
