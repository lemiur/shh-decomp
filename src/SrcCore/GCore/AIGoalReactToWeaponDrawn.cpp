#include "AIGoalReactToWeaponDrawn.h"
#include "AIWorldState.h"
#include "AITools.h"
































TAIGoalReactToWeaponDrawn::TAIGoalReactToWeaponDrawn() // FUNCTION: SHH 0x10689890
{

}

TAIGoalReactToWeaponDrawn::~TAIGoalReactToWeaponDrawn() // FUNCTION: SHH 0x106898b0
{

}









void TAIGoalReactToWeaponDrawn::CalculateGoalRelevance() // STUB: SHH 0x106898d0
{



	// Recover the relevance checks and thresholds.





























}










void TAIGoalReactToWeaponDrawn::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10689a90
{
	TAI* pAI = m_pAI;
	worldState.SetWSProp(WSK_ReactedToWorldStateEvent, TAITools::GetAIObjectID(pAI), WST_WorldStateEvent, WSE_TargetWeaponDrawn);
}
void TAIGoalReactToWeaponDrawn::DeactivateGoal() // STUB: SHH 0x10689ad0
{


	// Recover the activation and state-machine calls.



}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10689c30 ??_GTAIGoalReactToWeaponDrawn@@UAEPAXI@Z
