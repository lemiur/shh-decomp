#include "AIGoalReactToWeaponDrawn.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "AI.h"
#include "AIWorkingMemory.h"
#include "AIStimulusMgr.h"
#include "AIBrain.h"
#include "AIDatabase.h"


























// Starts with the plain goal defaults.
TAIGoalReactToWeaponDrawn::TAIGoalReactToWeaponDrawn() // FUNCTION: SHH 0x10689890
{

}
// Nothing to release beyond the members.
TAIGoalReactToWeaponDrawn::~TAIGoalReactToWeaponDrawn() // FUNCTION: SHH 0x106898b0
{

}






// Relevant for half a second after each time the AI's sensor finds that its target has a ranged weapon drawn,
// as long as the AI's own weapon has a clear view of the target. The sensor renews this at every update while
// the weapon is out.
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









// The goal is reached when the AI has reacted to the drawn weapon.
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
