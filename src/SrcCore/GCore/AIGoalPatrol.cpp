#include "AIGoalPatrol.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"
#include "AIBrain.h"
#include "AIWorkingMemory.h"
#include "AIStateBase.h"
#include "IPatrolPath.h"
#include "IPatrolNode.h"
#include "IInstancePtr.hpp"
#include "StdDynArray.hpp"
#include "GO.h"
#include "AIAttributes.h"
#include "AIDatabase.h"

inline void TAIBrain::Set_PatrolPath(IPatrolPath* pPath) { m_pPatrolPath = pPath; }





















TAIGoalPatrol::TAIGoalPatrol() // FUNCTION: SHH 0x10688340
{
	m_iPatrolNode = 0; m_bReverse = false; m_pCurrentPath = 0;
}

TAIGoalPatrol::~TAIGoalPatrol() // FUNCTION: SHH 0x10688380
{

}









void TAIGoalPatrol::CalculateGoalRelevance() // STUB: SHH 0x106883a0 // m_pTaskHint = <IPatrolNode*> goes through X360 IInstancePtr<IAIHint>::operator=<IPatrolNode>(U*) (iinstanceptr.hpp:95-124): a template operator=(U* rhs) with `m_data = rhs ? rhs->GetID() : -1;` in IInstancePtr.hpp matches this, but TObjectPoint::InitObjects 0x10479110 (also operator=<ICharacter> on X360) then loses retail's pointer copy
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	factQuery.SetTaskType(TASK_Patrol, 1.0f);
	TAIWMFact* pPatrolTask = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
	IPatrolPath* pPath;
	if (pPatrolTask)
	{
		pPath = static_cast<IPatrolPath*>(TGO::GetObject(pPatrolTask->GetTargetObject(), false));
		m_bScripted = (pPatrolTask->GetFactFlags() & 1);
	}
	else
	{
		pPath = m_pAI->GetBrain()->m_pPatrolPath;
		m_bScripted = false;
	}

	if (m_pCurrentPath != pPath)
	{
		m_pCurrentPath = pPath;
		m_iPatrolNode = 0;
	}

	if (pPath)
	{
		if (pPath->GetCurrentPatroller() && pPath->GetCurrentPatroller() != m_pAI->m_pCharacter)
		{
			m_fGoalRelevance = 0.0f;
			return;
		}
		if (pPath->GetNumNodes() == 0)
		{
			m_fGoalRelevance = 0.0f;
			return;
		}
		int iNode = m_iPatrolNode;
		if (iNode < 0 || iNode >= pPath->GetNumNodes())
		{
			switch (pPath->GetOnCompleteAction())
			{
			case IPatrolPath::EndPatrol:
				pPath->CancelPatrol(m_pAI->m_pCharacter);
				pPath->NotifyPatrolComplete();
				m_pCurrentPath = 0;
				break;
			case IPatrolPath::Loop:
				iNode = 0;
				m_bReverse = false;
				pPath->NotifyPatrolComplete();
				break;
			case IPatrolPath::Reverse:
				pPath->NotifyPatrolComplete();
				m_bReverse = !m_bReverse;
				if (pPath->GetNumNodes() > 1)
				{
					if (m_bReverse)
						iNode = pPath->GetNumNodes() - 2;
					else
						iNode = 1;
				}
				else
				{
					iNode = 0;
				}
				break;
			}
			if (m_pAI->GetBrain()->m_pPatrolPath.GetPtr() != m_pCurrentPath)
			{
				m_bReverse = false;
				m_fGoalRelevance = 0.0f;
				return;
			}
		}
		if (m_bReverse)
		{
			while (iNode > 0 && !ClaimNode(pPath, iNode))
				--iNode;
		}
		else
		{
			while (iNode < pPath->GetNumNodes() - 1 && !ClaimNode(pPath, iNode))
				++iNode;
		}
		if (!ClaimNode(pPath, iNode))
		{
			m_fGoalRelevance = 0.0f;
			return;
		}
		m_iPatrolNode = iNode;
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_pGoalRecord->eGoalType);
		m_pTaskHint = pPath->GetNodeAtIndex(iNode);
		m_pAI->GetBrain()->Set_PatrolPath(pPath);
		return;
	}

	m_fGoalRelevance = 0.0f;
}





































































bool TAIGoalPatrol::ReplanRequired() // FUNCTION: SHH 0x10688950
{
	return false;
}









void TAIGoalPatrol::ActivateGoal() // FUNCTION: SHH 0x10688960
{
	Parent::ActivateGoal();

	if (m_pAI->GetBrain()->m_pPatrolPath)

		m_pAI->GetBrain()->m_pPatrolPath->NotifyStartPatrol(m_pAI->m_pCharacter, m_iPatrolNode);

}









void TAIGoalPatrol::DeactivateGoal() // FUNCTION: SHH 0x106889e0
{
	Parent::DeactivateGoal();

	if (m_pAI->GetBrain()->m_pPatrolPath)

		m_pAI->GetBrain()->m_pPatrolPath->NotifyEndPatrol(m_pAI->m_pCharacter);

}









void TAIGoalPatrol::HandleBuildPlanFailure() // FUNCTION: SHH 0x10688a60
{
	Parent::HandleBuildPlanFailure();



	ReleaseNode(m_pAI->GetBrain()->m_pPatrolPath, m_iPatrolNode);
}












bool TAIGoalPatrol::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x10688ab0
{
	TAIStateBase* pState = m_pAI->GetActiveState(STATE_UseHint);
	bool bComplete = (!pState || pState->GetStatus() == STATESTATUS_Complete);

	if (bComplete)
	{
		IPatrolPath* pPath = m_pAI->GetBrain()->m_pPatrolPath;
		if (pPath && pPath->GetNumNodes() > m_iPatrolNode)
		{



			TAIWorldStateProperty* pProp = worldState.GetWSProp(WSK_AtNode);

			if (pProp && pProp->m_hWSValue == pPath->GetNodeAtIndex(m_iPatrolNode)->GetID())
			{







				int iRecentNode = pPath->GetRecentNode();

				if (m_bReverse)
				{
					m_iPatrolNode = iRecentNode - 1;

					while (m_iPatrolNode > 0 && !ClaimNode(pPath, m_iPatrolNode))
						m_iPatrolNode--;
				}
				else
				{
					m_iPatrolNode = iRecentNode + 1;

					while (m_iPatrolNode < pPath->GetNumNodes() - 1 && !ClaimNode(pPath, m_iPatrolNode))
						m_iPatrolNode++;
				}



				return true;
			}
		}
	}

	return false;
}









void TAIGoalPatrol::ClearPatrolTasks(bool bForceClear) // FUNCTION: SHH 0x10688c60
{


	if (bForceClear || !m_bScripted)
	{
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Task, 1.0f);
		factQuery.SetTaskType(TASK_Patrol, 1.0f);
		m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
	}
}











bool TAIGoalPatrol::ClaimNode(IPatrolPath* pPath, int iNode) // FUNCTION: SHH 0x10688d20
{

	if (!pPath || iNode < 0 || iNode >= pPath->GetNumNodes())

		return false;


	return pPath->GetNodeAtIndex(iNode)->ClaimHint(m_pAI);
}










void TAIGoalPatrol::ReleaseNode(IPatrolPath* pPath, int iNode) // FUNCTION: SHH 0x10688d90
{

	if (!pPath || iNode < 0 || iNode >= pPath->GetNumNodes())
		return;



	pPath->GetNodeAtIndex(iNode)->HandleDeparture(m_pAI);
}



// FUNCTION: SHH 0x106890b0 ??_GTAIGoalPatrol@@UAEPAXI@Z

struct IPatrolNode;

// FUNCTION: SHH 0x106890f0 ?At@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@QAEAAU?$IInstancePtr@UIPatrolNode@@@@H@Z
template IInstancePtr<IPatrolNode>& TArray<IInstancePtr<IPatrolNode> >::At(int);
