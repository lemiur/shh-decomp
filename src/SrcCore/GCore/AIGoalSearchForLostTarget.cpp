#include "XMLHeader.h"
#include "AIGoalSearchForLostTarget.h"
#include "AIWorldState.h"
#include "AI.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "AIWorkingMemory.h"
#include "IAIHint.h"
#include "AITools.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
#include <float.h>
#include "HintBoundTypeNames.h"






















// Starts without a search point.
TAIGoalSearchForLostTarget::TAIGoalSearchForLostTarget() // FUNCTION: SHH 0x1068a2a0
{

}
// Nothing to release beyond the members.
TAIGoalSearchForLostTarget::~TAIGoalSearchForLostTarget() // FUNCTION: SHH 0x1068a300
{

}







// Relevant if the AI's weapon cannot see its target, the AI has no order, and there is a search hint to go to.
// A search hint that the AI is already heading for is kept.
void TAIGoalSearchForLostTarget::CalculateGoalRelevance() // FUNCTION: SHH 0x1068a360
{



	if (!m_pAI->GetBrain()->Get_TargetObject() || m_pAI->GetBrain()->Get_TargetType() == TARGET_Disturbance)
	{
		ClearGoalRelevance();
		return;
	}




	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	TAIWMFact* pFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (pFact)
	{
		ClearGoalRelevance();
		return;
	}



	if (m_pAI->GetBrain()->Get_TargetVisibleFromWeapon())
	{
		ClearGoalRelevance();
		return;
	}





	if (m_pTaskHint && m_pAI->GetBrain()->Get_DestinationHint() == m_pTaskHint && m_pAI->GetCurrentHint(true) != m_pTaskHint)
	{
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_eGoalType);
		return;
	}



	IAIHint* pHint = FindBestSearchHint();
	if (pHint)
	{
		m_pTaskHint = pHint;
		m_bScripted = false;

		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_eGoalType);
		return;
	}

	ClearGoalRelevance();
}








// Starts the goal without any setup beyond that of a hint goal.
void TAIGoalSearchForLostTarget::ActivateGoal() // FUNCTION: SHH 0x1068a6d0
{
	Parent::ActivateGoal();
}








// Ends the goal without any cleanup beyond that of a hint goal.
void TAIGoalSearchForLostTarget::DeactivateGoal() // FUNCTION: SHH 0x1068a6f0
{
	Parent::DeactivateGoal();
}







// Returns the search hint closest to the target's known position that the AI can reach and may use, or NULL.
// The hint used last is skipped.
IAIHint* TAIGoalSearchForLostTarget::FindBestSearchHint() // FUNCTION: SHH 0x1068a710
{






	const TVector& vTargetPos = m_pAI->GetBrain()->Get_TargetPosition();
	float fMaxDist = m_pAI->GetAttributes()->Get_HintSenseDistance_Other();

	m_dHints.Reserve(16);
	m_dHints.Clear();





	TAITools::FindHints(m_pAI, HINTTYPE_Search, m_dHints, 0, 0.0f);

	float fBestDistSqr = FLT_MAX;
	IAIHint* pBestHint = 0;



	for (IInstancePtr<IAIHint>* it = m_dHints.Begin(); it != m_dHints.End(); ++it)
	{
		IAIHint* pHint = *it;
		if (pHint)
		{
			if (!pHint->IsTacticallyValid(m_pAI, 0, 0, TACTICS_Standard))
			{
				continue;
			}

			const TVector& vHintPos = pHint->GetHintUsePosition(m_pAI);
			if (!TAIMgr::GetPathFinder()->HasPath(m_pAI, vHintPos, PATHTYPE_INVALID))
			{
				continue;
			}

			if (m_pTaskHint == pHint)
			{
				continue;
			}

			TVector vDiff = vHintPos - m_pAI->GetBrain()->Get_TargetPosition();
			float fDistSqr = vDiff.LengthSquared();
			if (fDistSqr < fBestDistSqr)
			{
				fBestDistSqr = fDistSqr;
				pBestHint = pHint;
			}
		}
	}

	return pBestHint;
}








// Asks for a new plan as soon as the AI's weapon can see the target.
bool TAIGoalSearchForLostTarget::ReplanRequired() // FUNCTION: SHH 0x1068a930
{
	if (m_pAI->GetBrain()->Get_TargetVisibleFromWeapon())
	{
		return true;
	}

	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068ab20 ??_GTAIGoalSearchForLostTarget@@UAEPAXI@Z
