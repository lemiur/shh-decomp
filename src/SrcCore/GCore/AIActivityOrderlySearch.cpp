#include "AIActivityOrderlySearch.h"
#include "AI.h"
#include "AIBrain.h"
#include "StdDynArray.hpp"
#include "AIWorkingMemory.h"
#include "AIWeaponTools.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
#include "AITools.h"
#include "GObjects/GO.h"
#include "StdAssert.h"
#include <float.h>



























// Collects the possible participants and forgets the old search, but always returns false. The squad ignores
// the result.
bool TAIActivityOrderlySearch::InitializeSquad() // FUNCTION: SHH 0x106e0740
{
	if (!Parent::InitializeSquad())
		return false;

	m_hSearchTarget = 0;
	m_pPointAI = 0;
	m_bWaitingForRegroup = false;
	m_pNullTask = 0;
	m_vSearchDest.Zero();
	return false;



}








// Collects armed squad members to search together for one target, and picks the one nearest to it as the point
// man. The place to search is where he last saw the target. Returns false if fewer than two can take part, if
// nobody can reach that place, or if someone has a character target in sight of his weapon.
bool TAIActivityOrderlySearch::FindActivityParticipants() // FUNCTION: SHH 0x106e07d0
{
	TAI* pAI = 0;
	TAI* pPointAI = 0;
	float fBestDistSq = FLT_MAX;
	m_dSearchingAI.Clear();

	for (unsigned int i = 0; i < (unsigned int)m_dPotentialParticipants.Length(); ++i)
	{
		pAI = m_dPotentialParticipants.At(i);
		if (!pAI)
			continue;

		unsigned int hTarget = pAI->GetBrain()->Get_TargetObject();
		if (!hTarget)
			continue;

		EAITargetType eTargetType = pAI->GetBrain()->Get_TargetType();
		if (m_hSearchTarget != 0 && hTarget != m_hSearchTarget && eTargetType == TARGET_Character)
			continue;

		m_hSearchTarget = hTarget;
		IObject* pTarget = TGO::GetObject(hTarget, false);

		if (!TAIWeaponTools::CanShoot(pAI))
			continue;

		if (pAI->GetBrain()->Get_TargetVisibleFromWeapon() && pAI->GetBrain()->Get_TargetType() == TARGET_Character)
			return false;

		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Task, 1.0f);
		factQuery.SetFactFlags(1, 1.0f);
		TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
		if (pFact)
			continue;

		if (!pAI->GetBrain()->Get_TargetVisibleFromWeapon())
		{
			const TVector& vAIPos = pAI->GetPosition();
			const TVector& vTargetPos = pTarget->Mtx_GetPosition();
			float fDistSq = (vTargetPos - vAIPos).LengthSquared();
			if (fDistSq < fBestDistSq)
			{
				if (TAIMgr::GetPathFinder()->HasPath(pAI, pAI->GetBrain()->Get_TargetLastVisiblePosition(), (EAIPathType)-1))
				{
					fBestDistSq = fDistSq;
					pPointAI = pAI;
					m_vSearchDest = pAI->GetBrain()->Get_TargetLastVisiblePosition();
				}
			}
		}

		if (m_vSearchDest.IsNonZero() && !TAITools::CanMoveTo(pAI, m_vSearchDest, 6.0f))
			continue;

		m_dSearchingAI.Add(pAI);
	}

	if (!pPointAI || m_dSearchingAI.Length() < 2)
		return false;

	m_pPointAI = pPointAI;
	return m_dSearchingAI.Length() > 0;
}








// Starts the search. Fails if no searcher is left or one of them can already hit the target.
bool TAIActivityOrderlySearch::Activate() // FUNCTION: SHH 0x106e0d40
{
	if (!Parent::Activate())
		return false;

	if (!ValidParticipantsRemain())
		return false;

	m_eStatus = ACTIVITYSTATUS_Ready;
	return true;











}








// Ends the search, forgets its target and removes the search tasks of all possible participants.
void TAIActivityOrderlySearch::Deactivate() // FUNCTION: SHH 0x106e0d80
{
	Parent::Deactivate();




	m_hSearchTarget = 0;
	m_pPointAI = 0;
	m_bWaitingForRegroup = false;
	m_pNullTask = 0;
	m_vSearchDest.Set(0.0f, 0.0f, 0.0f);
	for (unsigned int iAI = 0; iAI < m_dPotentialParticipants.Length(); iAI++)
		ClearSearchTasks(m_dPotentialParticipants[iAI]);
}






// Gathers the searchers around the point man first, and sends them to the search place once none of them has a
// move order left. Returns false, which ends the activity, when every searcher has found or lost the target or
// when any of them can hit it.
bool TAIActivityOrderlySearch::Update() // FUNCTION: SHH 0x106e0e40
{
	unsigned int nOrders = 0;

	if (!Parent::Update())
		return false;

	if (!ValidParticipantsRemain())
		return false;

	switch (m_eStatus)
	{
	case ACTIVITYSTATUS_Ready:
		{
			if (!m_pNullTask)
			{
				m_pNullTask = m_pPointAI->GetWorkingMemory()->CreateWMFact(FACT_Task);
				m_pNullTask->SetIndex(-1, 1.0f);
			}

			m_eStatus = ACTIVITYSTATUS_Advancing;
			nOrders = SendRegroupOrders();
			if (nOrders == 0)
			{
				m_eStatus = ACTIVITYSTATUS_Failed;
			}
			m_bWaitingForRegroup = true;
		}
		break;

	case ACTIVITYSTATUS_Advancing:
		{
			if (m_bWaitingForRegroup && AllCharactersReachedPoint())
			{
				m_bWaitingForRegroup = false;
				if (m_pNullTask)
				{
					m_pPointAI->GetWorkingMemory()->ClearWMFact(m_pNullTask);
					m_pNullTask = 0;
				}

				nOrders = SendSearchOrders();
				if (nOrders == 0)
				{
					m_eStatus = ACTIVITYSTATUS_Failed;
				}
			}

			if (!m_bWaitingForRegroup)
			{
				if (ClearCompleted() == 0)
				{
					m_eStatus = ACTIVITYSTATUS_Complete;





























































					AI_DEBUG_MSG(4, 0, "Activity", TString("Activity: OrderlySearch", "Target lost or acquired."));
					return false;
				}
			}
		}
		break;
	}

	return true;
}









// Drops the searchers that can see a target from their weapon or have none any more. Returns how many are left.
unsigned int TAIActivityOrderlySearch::ClearCompleted() // FUNCTION: SHH 0x106e1030
{
	for (TArray<TAI*>::iterator it = m_dSearchingAI.Begin(); it != m_dSearchingAI.End(); ++it)
	{
		TAI* pAI = *it;
		if (pAI->GetBrain()->Get_TargetVisibleFromWeapon() || !pAI->GetBrain()->Get_TargetObject())
		{
			ClearSearchTasks(pAI);
			m_dSearchingAI.Erase(it--);

		}
	}
	return m_dSearchingAI.Length();
}







// Puts all searchers on alert and orders them to run to the point man. Returns the number of new orders; AIs
// that still have a move order get none.
unsigned int TAIActivityOrderlySearch::SendRegroupOrders() // FUNCTION: SHH 0x106e1100
{
	SetAllMembersAlert();

	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Desire, 1.0f);
	factQuery.SetDesireType(DESIRE_Move, 1.0f);

	unsigned int nOrders = 0;
	for (TArray<TAI*>::iterator it = m_dSearchingAI.Begin(); it != m_dSearchingAI.End(); ++it)
	{
		TAI* pAI = *it;
		TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
		if (!pFact)
		{
			pFact = pAI->GetWorkingMemory()->CreateWMFact(FACT_Desire);
			pFact->SetDesireType(DESIRE_Move, 1.0f);
			pFact->SetPos(m_pPointAI->GetPosition(), 1.0f);
			pFact->SetIndex(4, 1.0f);
			pAI->GetBrain()->Set_SelectAction(true);
			nOrders++;
		}
	}

	return nOrders;
}







// Gives all searchers the task to search the place where the target was last seen. Returns the number of new
// orders; AIs that have a search task already get none.
unsigned int TAIActivityOrderlySearch::SendSearchOrders() // FUNCTION: SHH 0x106e12a0
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	factQuery.SetTaskType(TASK_Search, 1.0f);

	unsigned int nOrders = 0;
	for (TArray<TAI*>::iterator it = m_dSearchingAI.Begin(); it != m_dSearchingAI.End(); ++it)
	{
		TAI* pAI = *it;
		TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
		if (!pFact)
		{
			pFact = pAI->GetWorkingMemory()->CreateWMFact(FACT_Task);
			pFact->SetTaskType(TASK_Search, 1.0f);
			pFact->SetPos(m_vSearchDest, 1.0f);
			pFact->SetIndex(1, 1.0f);
			pAI->GetBrain()->Set_SelectAction(true);
			nOrders++;
		}
	}

	return nOrders;










}









// Returns true once no searcher has a move order left, or if nobody can search any more. A move order is
// forgotten when the AI stops obeying it, so not everybody has to be there.
bool TAIActivityOrderlySearch::AllCharactersReachedPoint() // FUNCTION: SHH 0x106e1430
{
	if (!m_pPointAI)
	{
		ASSERT(0);
		return true;
	}

	if (!ValidParticipantsRemain())
		return true;

	for (TArray<TAI*>::iterator it = m_dSearchingAI.Begin(); it != m_dSearchingAI.End(); ++it)
	{
		TAI* pAI = *it;
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Desire, 1.0f);
		factQuery.SetDesireType(DESIRE_Move, 1.0f);
		if (pAI->GetWorkingMemory()->FindWMFact(factQuery))
		{
			return false;
		}
	}

	return true;

























}









// Takes a squad member out of the search. If he was the point man, the first remaining searcher takes over.
void TAIActivityOrderlySearch::IgnoreMember(TAI* pAI) // FUNCTION: SHH 0x106e15d0
{
	Parent::IgnoreMember(pAI);



	int iAt = -1;
	if (m_dSearchingAI.FindItem(pAI, iAt))
	{
		m_dSearchingAI.Erase(m_dSearchingAI.Begin() + iAt);
	}



	if (pAI == m_pPointAI)
	{
		m_pPointAI = 0;
		if (m_dSearchingAI.Length() > 0)
		{
			m_pPointAI = m_dSearchingAI.At(0);
		}
	}
}









// Returns true while there are searchers and none of them can hit the search target from where he is.
bool TAIActivityOrderlySearch::ValidParticipantsRemain() // FUNCTION: SHH 0x106e1680
{
	for (TArray<TAI*>::iterator it = m_dSearchingAI.Begin(); it != m_dSearchingAI.End(); ++it)
	{
		TAI* pAI = *it;
		if (pAI->GetBrain()->Get_TargetVisibleFromWeapon() && pAI->GetBrain()->Get_TargetObject() == m_hSearchTarget)
		{
			return false;
		}
	}

	return m_dSearchingAI.Length() > 0;












}








// Tells all searchers which hint a script wants them to use. In spite of the name, their target stays the same.
void TAIActivityOrderlySearch::SetScriptedTarget(unsigned int hTarget) // FUNCTION: SHH 0x106e1730
{

	for (TAI** iter = m_dSearchingAI.Begin(); iter != m_dSearchingAI.End(); ++iter)
	{
		TAI* pAI = *iter;
		pAI->GetBrain()->Set_ScriptedHint(hTarget);
	}
}








// Clears the scripted hint of all searchers.
void TAIActivityOrderlySearch::ClearScriptedTarget() // FUNCTION: SHH 0x106e17a0
{
	SetScriptedTarget(0);
}








// Puts all searchers on alert.
void TAIActivityOrderlySearch::SetAllMembersAlert() // FUNCTION: SHH 0x106e17c0
{

	for (TAI** iter = m_dSearchingAI.Begin(); iter != m_dSearchingAI.End(); ++iter)
	{
		TAI* pAI = *iter;
		pAI->GetBrain()->Set_Awareness(AWARE_Alert);
	}
}








// Makes the AI forget all its search tasks.
void TAIActivityOrderlySearch::ClearSearchTasks(TAI* pAI) // FUNCTION: SHH 0x106e1830
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	factQuery.SetTaskType(TASK_Search, 1.0f);

	pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
}
