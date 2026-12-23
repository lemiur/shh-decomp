#include "AIGoalFlee.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "IAIHint.h"
#include "AI.h"
#include "AIWorkingMemory.h"
#include "AIBrain.h"
#include "AIDatabase.h"
#include "VariableOperationNames.h"



















TAIGoalFlee::TAIGoalFlee() : m_pFleeHint(0) // FUNCTION: SHH 0x10687140
{

}

TAIGoalFlee::~TAIGoalFlee() // FUNCTION: SHH 0x10687170
{

}

void TAIGoalFlee::CalculateGoalRelevance() // FUNCTION: SHH 0x10687190
{




	bool bFleeDesire = false;
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Desire, 1.0f);
	factQuery.SetDesireType(DESIRE_Flee, 1.0f);
	TAIWMFact* pFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (pFact)
		bFleeDesire = true;




	if (bFleeDesire)
	{
		IAIHint* pHint = FindValidFleeHint();
		if (!pHint)
		{

			ClearGoalRelevance();
			return;
		}


		m_pFleeHint = pHint;
		m_fGoalRelevance = m_pGoalRecord->fIntrinsicRelevance;
		return;
	}



	ClearGoalRelevance();
}

void TAIGoalFlee::ActivateGoal() // FUNCTION: SHH 0x106872f0
{
	Parent::ActivateGoal();

	if (m_pFleeHint)
	{
		m_pAI->GetBrain()->Set_MovementUrgency(m_pFleeHint->GetMoveUrgency());
		m_pAI->GetBrain()->Set_PathType(PATHTYPE_PenalizeUnsafe);
	}
}

void TAIGoalFlee::DeactivateGoal() // FUNCTION: SHH 0x10687350
{
	Parent::DeactivateGoal();
}

void TAIGoalFlee::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10687370
{
	TAI* pAI = m_pAI;
	unsigned int subjectID = TAITools::GetAIObjectID(pAI);
	worldState.SetWSProp(WSK_UsingNode, subjectID, WST_HObject, m_pFleeHint->id);
}
bool TAIGoalFlee::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x106873c0
{
	TAIWorldStateProperty* pProp = worldState.GetWSProp(WSK_UsingNode);
	if (m_pFleeHint && pProp && pProp->m_nWSValue == m_pFleeHint->id)
		return true;
	return false;






}

IAIHint* TAIGoalFlee::FindValidFleeHint() // FUNCTION: SHH 0x10687410
{
	TAIWMFact* pHintFact = m_pAI->GetWorkingMemory()->FindFactHintMax(m_pAI, HINTTYPE_FleeToRegion, 0, TACTICS_Standard, 0);
	if (pHintFact)
	{
		IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(pHintFact->GetTargetObject()));
		return pHint;
	}
	return 0;

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10687550 ??_GTAIGoalFlee@@UAEPAXI@Z
