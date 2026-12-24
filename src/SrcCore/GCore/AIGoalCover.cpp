#include "XMLHeader.h"
#include "AIGoalCover.h"
#include "AIWorldState.h"
#include "AI.h"
#include "AIWorkingMemory.h"
#include "IAIHint.h"
#include "AITools.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "AIDatabase.h"
#include "GObjects/GO.h"













// Relevant if the AI wants cover, for instance because it is under fire, and knows a suitable cover hint. It
// never is while the AI is at a combat hint, has an order, is too aggressive for cover or is heading for
// another hint.
void TAIGoalCover::CalculateGoalRelevance() // FUNCTION: SHH 0x106864a0
{


	IAIHint* pCurrentHint = m_pAI->GetCurrentHint(false);
	if (pCurrentHint && pCurrentHint->IsCombatHint())
	{
		ClearGoalRelevance();
		return;
	}




	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	if (m_pAI->GetWorkingMemory()->FindWMFact(factQuery))
	{
		ClearGoalRelevance();
		return;
	}



	if (!TAITools::AllowCover(m_pAI))
	{
		ClearGoalRelevance();
		return;
	}





	if (m_pTaskHint && m_pAI->GetBrain()->Get_DestinationHint() == m_pTaskHint && m_pAI->GetCurrentHint(true) != m_pTaskHint)
	{
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_pGoalRecord->eGoalType);
		return;
	}



	if (m_pAI->GetBrain()->Get_DestinationHint())
	{
		ClearGoalRelevance();
		return;
	}



	TAIWMFact factDesireQuery;
	factDesireQuery.SetFactType(FACT_Desire, 1.0f);
	factDesireQuery.SetDesireType(DESIRE_Cover, 1.0f);
	TAIWMFact* pDesireFact = m_pAI->GetWorkingMemory()->FindWMFact(factDesireQuery);
	if (pDesireFact)
	{
		unsigned int hCoverHint = 0;
		if (pDesireFact->IsSet(TAIWMFact::FACTMASK_TargetObject))
		{
			hCoverHint = pDesireFact->GetTargetObject();
		}
		else
		{
			hCoverHint = FindValidCoverHint();
			if (!hCoverHint)
			{
				ClearCoverDesire();
			}
		}

		if (hCoverHint)
		{
			IAIHint* pHint = static_cast<IAIHint*>(TGO::GetObject(hCoverHint, false));
			IAIHint* pDelegate = pHint->SelectDelegateHint(m_pAI, 0, 0, false);
			if (pDelegate)
			{
				pHint = pDelegate;
			}

			m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_pGoalRecord->eGoalType);
			m_pTaskHint = pHint;
			m_bScripted = false;
			return;
		}
	}

	ClearGoalRelevance();
}








// Forgets the wish for cover once the AI has taken cover at the hint.
void TAIGoalCover::UpdateTaskStatus() // FUNCTION: SHH 0x10686980
{


	if (IsWSSatisfied(*m_pAI->GetWorldState()))
	{
		ClearCoverDesire();
	}


}
// Makes the AI forget its wish for cover.
void TAIGoalCover::ClearCoverDesire() // FUNCTION: SHH 0x106869c0
{
	TAIWMFact factDesire;
	factDesire.SetFactType(FACT_Desire, 1.0f);
	factDesire.SetDesireType(DESIRE_Cover, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFacts(factDesire);
}
// Returns the ID of the best cover point the AI knows, else of the best cover region, or 0 if there is none.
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
