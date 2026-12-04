#include "AIGoalReactToWeaponDrawn.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "GObjects/AI.h"
#include "AIWorkingMemory.h"
#include "AIStimulusMgr.h"
#include "AIBrain.h"
#include "AIDatabase.h"



























TAIGoalReactToWeaponDrawn::TAIGoalReactToWeaponDrawn() // FUNCTION: SHH 0x10689890
{

}

TAIGoalReactToWeaponDrawn::~TAIGoalReactToWeaponDrawn() // FUNCTION: SHH 0x106898b0
{

}









void TAIGoalReactToWeaponDrawn::CalculateGoalRelevance() // FUNCTION: SHH 0x106898d0
{



	if (!m_pAI->GetBrain()->Get_TargetVisibleFromWeapon())
	{
		ClearGoalRelevance();
		return;
	}



	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Danger, 1.0f);
	factQuery.SetDangerType(DANGERTYPE_TargetWeaponDrawn, 1.0f);
	factQuery.SetTargetObject(m_pAI->GetBrain()->Get_TargetObject(), 1.0f);
	TAIWMFact* pFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (!pFact)
	{

		ClearGoalRelevance();
		return;
	}


	float fFactTime = (float)pFact->GetTime();
	if (TAITools::GetElapsedTime() - 0.5 > fFactTime)
	{

		ClearGoalRelevance();
		return;
	}

	m_fGoalRelevance = m_pGoalRecord->fIntrinsicRelevance;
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
