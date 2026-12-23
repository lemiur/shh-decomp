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























TAIGoalSearchForLostTarget::TAIGoalSearchForLostTarget() // FUNCTION: SHH 0x1068a2a0
{

}

TAIGoalSearchForLostTarget::~TAIGoalSearchForLostTarget() // FUNCTION: SHH 0x1068a300
{

}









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









void TAIGoalSearchForLostTarget::ActivateGoal() // FUNCTION: SHH 0x1068a6d0
{
	Parent::ActivateGoal();
}









void TAIGoalSearchForLostTarget::DeactivateGoal() // FUNCTION: SHH 0x1068a6f0
{
	Parent::DeactivateGoal();
}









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
