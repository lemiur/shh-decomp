#include "XMLHeader.h"
#include "AIGoalPatrol.h"
#include "AIWorldState.h"
#include "AI.h"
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




















// Starts at the first node of a patrol, without a path.
TAIGoalPatrol::TAIGoalPatrol() // FUNCTION: SHH 0x10688340
{
	m_iPatrolNode = 0; m_bReverse = false; m_pCurrentPath = 0;
}
// Nothing to release beyond the members.
TAIGoalPatrol::~TAIGoalPatrol() // FUNCTION: SHH 0x10688380
{

}






// Relevant while the AI has a patrol path that nobody else is walking and can claim a node on it. A patrol
// order comes before the path stored in the brain. At the end of the path, the path decides whether the patrol
// ends, starts over or turns back.
void TAIGoalPatrol::CalculateGoalRelevance() // FUNCTION: SHH 0x106883a0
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




































































// Never asks for a new plan by itself.
bool TAIGoalPatrol::ReplanRequired() // FUNCTION: SHH 0x10688950
{
	return false;
}








// Marks the path as being walked by this character, starting at the chosen node.
void TAIGoalPatrol::ActivateGoal() // FUNCTION: SHH 0x10688960
{
	Parent::ActivateGoal();

	if (m_pAI->GetBrain()->m_pPatrolPath)

		m_pAI->GetBrain()->m_pPatrolPath->NotifyStartPatrol(m_pAI->m_pCharacter, m_iPatrolNode);

}







// Marks the path as free for another character. This fails if the patrol was canceled or ended for good at the
// last node: the AI has no path any more by then, so that path stays taken by this character.
void TAIGoalPatrol::DeactivateGoal() // FUNCTION: SHH 0x106889e0
{
	Parent::DeactivateGoal();

	if (m_pAI->GetBrain()->m_pPatrolPath)

		m_pAI->GetBrain()->m_pPatrolPath->NotifyEndPatrol(m_pAI->m_pCharacter);

}








// Gives up on the patrol for now and releases the node that the AI could not get to.
void TAIGoalPatrol::HandleBuildPlanFailure() // FUNCTION: SHH 0x10688a60
{
	Parent::HandleBuildPlanFailure();



	ReleaseNode(m_pAI->GetBrain()->m_pPatrolPath, m_iPatrolNode);
}










// Returns true once the AI has finished using the current patrol node, and then also moves the patrol on to the
// next node it can claim.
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








// Makes the AI forget its patrol orders. A scripted order is only dropped if bForceClear is set.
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









// Claims a node of the path for this AI. Returns false if there is no such node or this character may not use
// it.
bool TAIGoalPatrol::ClaimNode(IPatrolPath* pPath, int iNode) // FUNCTION: SHH 0x10688d20
{

	if (!pPath || iNode < 0 || iNode >= pPath->GetNumNodes())

		return false;


	return pPath->GetNodeAtIndex(iNode)->ClaimHint(m_pAI);
}








// Gives up the claim on a node of the path. If the node has a waiting time, the AI avoids it for that long. A
// node that does not exist is ignored.
void TAIGoalPatrol::ReleaseNode(IPatrolPath* pPath, int iNode) // FUNCTION: SHH 0x10688d90
{

	if (!pPath || iNode < 0 || iNode >= pPath->GetNumNodes())
		return;



	pPath->GetNodeAtIndex(iNode)->HandleDeparture(m_pAI);
}



// FUNCTION: SHH 0x106890b0 ??_GTAIGoalPatrol@@UAEPAXI@Z

struct IPatrolNode;

// FUNCTION: SHH 0x106890f0 ?At@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@QAEAAU?$IInstancePtr@UIPatrolNode@@@@H@Z

