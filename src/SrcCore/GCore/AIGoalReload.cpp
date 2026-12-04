#include "AIGoalReload.h"
#include "AIWorldState.h"
#include "AITools.h"






























TAIGoalReload::TAIGoalReload() // FUNCTION: SHH 0x10689c70
{

}

TAIGoalReload::~TAIGoalReload() // FUNCTION: SHH 0x10689c90
{

}









void TAIGoalReload::CalculateGoalRelevance() // STUB: SHH 0x10689cb0
{





	// Recover the relevance checks and thresholds.























}










void TAIGoalReload::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10689d80
{
	TAI* pAI = m_pAI;
	worldState.SetWSProp(WSK_WeaponLoaded, TAITools::GetAIObjectID(pAI), WST_Int, 1);
}








bool TAIGoalReload::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x10689dc0
{
	TAIWorldStateProperty* pProp = worldState.GetWSProp(WSK_WeaponLoaded, TAITools::GetAIObjectID(m_pAI));
	if (pProp && pProp->m_nWSValue > 0)
		return true;
	return false;






}

void TAIGoalReload::ActivateGoal() // FUNCTION: SHH 0x10689e10
{
	Parent::ActivateGoal();
}

void TAIGoalReload::DeactivateGoal() // FUNCTION: SHH 0x10689e30
{
	Parent::DeactivateGoal();
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10689ec0 ??_ETAIGoalReload@@UAEPAXI@Z
