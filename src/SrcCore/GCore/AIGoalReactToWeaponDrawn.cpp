#include "AIGoalReactToWeaponDrawn.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "GObjects/AI.h"
#include "AIWorkingMemory.h"
#include "AIStimulusMgr.h"





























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
void TAIGoalReactToWeaponDrawn::DeactivateGoal() // FUNCTION: SHH 0x10689ad0
{


	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Danger, 1.0f);
	factQuery.SetDangerType(DANGERTYPE_TargetWeaponDrawn, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10689c30 ??_GTAIGoalReactToWeaponDrawn@@UAEPAXI@Z
