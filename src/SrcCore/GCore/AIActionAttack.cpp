#include "AIActionAttack.h"
#include "GObjects/AI.h"
































TAIActionAttack::TAIActionAttack() // FUNCTION: SHH 0x10676990
{

}

TAIActionAttack::~TAIActionAttack() // FUNCTION: SHH 0x106769b0
{

}










void TAIActionAttack::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x106769d0
{
	Parent::InitAction(pActionRecord);







	m_worldStatePreconditions.SetWSProp(WSK_WeaponArmed, 0, WST_Int, 1);
	m_worldStatePreconditions.SetWSProp(WSK_WeaponLoaded, 0, WST_Int, 1);







	m_worldStateEffects.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 1);

}










void TAIActionAttack::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10676a30
{
	Parent::ActivateAction(pAI, worldState);
}












bool TAIActionAttack::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10676a50
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject())
	{
		return false;
	}

	return true;
}









bool TAIActionAttack::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10676aa0
{
	if (!Parent::ValidateAction(pAI))
		return false;
	return true;











}









bool TAIActionAttack::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10676ad0
{


	return true;

}









void TAIActionAttack::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10676ae0
{
	Parent::DeactivateAction(pAI);
}






void TAIActionAttack::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10676b00
{
	Parent::DebugText(debugText, pAI);
}


bool TAIActionAttack::SafeToAttack(TAI* pAI, const TVector* pvAltFromPos) // STUB: SHH 0x10676b20
{





	// Recover the retail control flow and call sites.
	return false;


















































}

bool TAIActionAttack::PartnerInWay(TAI* pAI, TAI* pSquadPartner, const TVector& vMyPos, const TVector& vToTarget, float fDistToTargetSq) // STUB: SHH 0x10676d10
{
	// Recover the retail control flow and call sites.

	return false;


















































}

void TAIActionAttack::CreateDesireToMove(TAI* pAI) // STUB: SHH 0x10676f70
{


	// Recover the retail control flow and call sites.










}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10677210 ??_GTAIActionAttack@@UAEPAXI@Z
