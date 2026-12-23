#include "AIGoalReload.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "AI.h"
#include "AIBrain.h"
#include "AIDatabase.h"
#include "AIWeaponTools.h"

























// Starts with the plain goal defaults.
TAIGoalReload::TAIGoalReload() // FUNCTION: SHH 0x10689c70
{

}
// Nothing to release beyond the members.
TAIGoalReload::~TAIGoalReload() // FUNCTION: SHH 0x10689c90
{

}








// Relevant if the AI has a target other than a disturbance and holds a ranged weapon that is not loaded.
void TAIGoalReload::CalculateGoalRelevance() // FUNCTION: SHH 0x10689cb0
{





	if (!m_pAI->GetBrain()->Get_TargetObject() || m_pAI->GetBrain()->Get_TargetType() == TARGET_Disturbance)
	{
		ClearGoalRelevance();
		return;
	}

	TAIWorldStateProperty* pProp = m_pAI->GetWorldState()->GetWSProp(WSK_WeaponLoaded);

	if (pProp && pProp->m_nWSValue > 0)
	{

		ClearGoalRelevance();
		return;
	}


	if (!TAIWeaponTools::HasRangedWeaponDrawn(m_pAI, false))
	{

		ClearGoalRelevance();
		return;
	}
	m_fGoalRelevance = m_pGoalRecord->fIntrinsicRelevance;

}









// The goal is reached when the weapon is loaded.
void TAIGoalReload::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10689d80
{
	TAI* pAI = m_pAI;
	worldState.SetWSProp(WSK_WeaponLoaded, TAITools::GetAIObjectID(pAI), WST_Int, 1);
}







// Returns true if the AI knows that its weapon is loaded.
bool TAIGoalReload::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x10689dc0
{
	TAIWorldStateProperty* pProp = worldState.GetWSProp(WSK_WeaponLoaded, TAITools::GetAIObjectID(m_pAI));
	if (pProp && pProp->m_nWSValue > 0)
		return true;
	return false;






}
// Starts the goal without any extra setup.
void TAIGoalReload::ActivateGoal() // FUNCTION: SHH 0x10689e10
{
	Parent::ActivateGoal();
}
// Ends the goal without any extra cleanup.
void TAIGoalReload::DeactivateGoal() // FUNCTION: SHH 0x10689e30
{
	Parent::DeactivateGoal();
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10689ec0 ??_ETAIGoalReload@@UAEPAXI@Z
