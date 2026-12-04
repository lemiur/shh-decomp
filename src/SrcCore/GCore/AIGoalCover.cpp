#include "AIGoalCover.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"
#include "AIWorkingMemory.h"
























void TAIGoalCover::CalculateGoalRelevance() // STUB: SHH 0x106864a0
{


	// Recover the relevance checks and thresholds.






























































































}









void TAIGoalCover::UpdateTaskStatus() // FUNCTION: SHH 0x10686980
{


	if (IsWSSatisfied(*m_pAI->GetWorldState()))
	{
		ClearCoverDesire();
	}


}

void TAIGoalCover::ClearCoverDesire() // FUNCTION: SHH 0x106869c0
{
	TAIWMFact factDesire;
	factDesire.SetFactType(FACT_Desire, 1.0f);
	factDesire.SetDesireType(DESIRE_Cover, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFacts(factDesire);
}

unsigned int TAIGoalCover::FindValidCoverHint() // FUNCTION: SHH 0x10686a70
{


	TAIWMFact* pFact = m_pAI->GetWorkingMemory()->FindFactHintMax(m_pAI, HINTTYPE_CoverPoint, 0, TACTICS_Strict, 0);
	if (!pFact)
	{


		pFact = m_pAI->GetWorkingMemory()->FindFactHintMax(m_pAI, HINTTYPE_CoverRegion, 0, TACTICS_Strict, 0);
	}

	if (pFact)
	{
		return pFact->GetTargetObject();
	}


	return 0;
}
