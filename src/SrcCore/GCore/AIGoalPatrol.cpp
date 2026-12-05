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




























TAIGoalPatrol::TAIGoalPatrol() // FUNCTION: SHH 0x10688340
{
	m_iPatrolNode = 0; m_bReverse = false; m_pCurrentPath = 0;
}

TAIGoalPatrol::~TAIGoalPatrol() // FUNCTION: SHH 0x10688380
{

}









// STUB: SHH 0x106883a0 ?CalculateGoalRelevance@TAIGoalPatrol@@UAEXXZ // Not written: the patrol-path selection switch reads an uninitialised copy before the path type; needs its inline accessor.




































































































































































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
