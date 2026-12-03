#ifndef AIASTARBASE_HPP
#define AIASTARBASE_HPP

#include "AIAStarBase.h"
#include "StdAssert.h"
#include "StdString.h"


































template <class TMap, class TGoal, class TStorage, class TNode>
TAStarBase<TMap, TGoal, TStorage, TNode>::TAStarBase()
	: m_pAStarStorage(0), m_pAStarGoal(0), m_pAStarMap(0), m_pAStarNodeCur(0),
	  m_AStarNodeSourceID((unsigned int)-1), m_AStarNodeDestID((unsigned int)-1)
{
	TAIDebugMgr::RegisterDebugTextObject(this);
}







template <class TMap, class TGoal, class TStorage, class TNode>
TAStarBase<TMap, TGoal, TStorage, TNode>::~TAStarBase()
{
	TAIDebugMgr::UnregisterDebugTextObject(this);
}














template <class TMap, class TGoal, class TStorage, class TNode>
void TAStarBase<TMap, TGoal, TStorage, TNode>::InitAStar(TMap* pMap, TGoal* pGoal, TStorage* pStorage)
{

	ASSERTMSG(pMap, "No valid map component was provided for AStar.");
	ASSERTMSG(pGoal, "No valid goal component was provided for AStar.");
	ASSERTMSG(pStorage, "No valid storage component was provided for AStar.");

	m_pAStarStorage = pStorage;
	m_pAStarMap = pMap;
	m_pAStarGoal = pGoal;
}












template <class TMap, class TGoal, class TStorage, class TNode>
void TAStarBase<TMap, TGoal, TStorage, TNode>::SetAStarSource(unsigned int nodeID)
{
	m_pAStarStorage->ResetAStarStorage();
	m_AStarNodeSourceID = nodeID;
}

template <class TMap, class TGoal, class TStorage, class TNode>
void TAStarBase<TMap, TGoal, TStorage, TNode>::SetAStarDest(unsigned int nodeID)
{
	m_pAStarGoal->SetDestNode(nodeID);
	m_AStarNodeDestID = nodeID;
}




















template <class TMap, class TGoal, class TStorage, class TNode>
void TAStarBase<TMap, TGoal, TStorage, TNode>::RunAStar(TAI* pAI)
{
	m_pAStarNodeCur = m_pAStarStorage->CreateAStarNode(m_AStarNodeSourceID);
	if (!m_pAStarNodeCur)
		return;

	m_pAStarMap->VisitedNode(m_pAStarNodeCur);
	m_pAStarStorage->AddToOpenList(m_pAStarNodeCur, m_pAStarMap);

	float h = m_pAStarGoal->GetHeuristicDistance(m_pAStarNodeCur);
	float f;
	int nodeFlags;
	TNode* pNodeNeighbor;
	int nNeighbor;
	float g;
	int neighborNodeID;
	int numNeighbors;

	m_pAStarNodeCur->m_Goal = 0.0f;
	m_pAStarNodeCur->m_Heuristic = h;
	m_pAStarNodeCur->m_Fitness = h;

	while (1)
	{
		m_pAStarNodeCur = m_pAStarStorage->RemoveCheapestOpenNode();
		if (m_pAStarNodeCur)
		{
			m_pAStarStorage->AddToClosedList(m_pAStarNodeCur, m_pAStarMap);
		}

		if (m_pAStarGoal->IsSearchFinished(m_pAStarNodeCur))
		{
			return;
		}




















		AI_DEBUG_MSG(0x40, pAI, "AStar", TString("Opening node %d", m_pAStarNodeCur->m_AStarNodeID));



		numNeighbors = m_pAStarMap->GetNumAStarNeighbors(pAI, m_pAStarNodeCur);

		AI_DEBUG_MSG(0x40, 0, "AStar", TString("-> Found %d neighbors", numNeighbors));









		for (nNeighbor = 0; nNeighbor < numNeighbors; ++nNeighbor)
		{
			neighborNodeID = m_pAStarMap->GetAStarNeighbor(pAI, m_pAStarNodeCur, nNeighbor, m_pAStarStorage);
			if (neighborNodeID == -1)
				continue;

			nodeFlags = m_pAStarMap->GetAStarFlags(neighborNodeID);
			if (nodeFlags & 1)
			{
				pNodeNeighbor = m_pAStarStorage->FindInOpenList(neighborNodeID);
			}
			else if (nodeFlags & 2)
			{
				pNodeNeighbor = m_pAStarStorage->FindInClosedList(neighborNodeID);
			}
			else if (m_pAStarGoal->IsAStarNodePassable(neighborNodeID))
			{
				pNodeNeighbor = m_pAStarStorage->CreateAStarNode(neighborNodeID);
				if (pNodeNeighbor)
					m_pAStarMap->VisitedNode(pNodeNeighbor);
			}
			else
			{
				continue;
			}

			if (m_pAStarNodeCur->m_pAStarParent == pNodeNeighbor)
				continue;

			m_pAStarMap->SetupPotentialNeighbor(m_pAStarNodeCur, pNodeNeighbor);

			g = m_pAStarNodeCur->m_Goal;
			g += m_pAStarGoal->GetActualCost(pAI, m_pAStarNodeCur, pNodeNeighbor);
			h = m_pAStarGoal->GetHeuristicDistance(pNodeNeighbor);
			f = g + h;























			AI_DEBUG_MSG(0x40, 0, "AStar", TString("-> Neighbor %d: h=%2.2f, g=%2.2f, f=%2.2f, goal=%2.2f", neighborNodeID, h, g - m_pAStarNodeCur->m_Goal, f, m_pAStarNodeCur->m_Goal));








			if (f >= pNodeNeighbor->m_Fitness)
				continue;

			pNodeNeighbor->m_Goal = g;
			pNodeNeighbor->m_Heuristic = h;
			pNodeNeighbor->m_Fitness = g + h;

			if (nodeFlags & 2)
			{
				m_pAStarStorage->RemoveFromClosedList(pNodeNeighbor);
			}
			m_pAStarStorage->AddToOpenList(pNodeNeighbor, m_pAStarMap);
			pNodeNeighbor->m_pAStarParent = m_pAStarNodeCur;









			AI_DEBUG_MSG(0x40, 0, "AStar", TString("-> Opened neighbor %d", neighborNodeID));







			m_pAStarMap->FinalizeNeighbor(pNodeNeighbor);
		}
	}
}

#endif
