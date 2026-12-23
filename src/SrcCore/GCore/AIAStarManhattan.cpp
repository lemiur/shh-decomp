#include "AIAStarManhattan.h"
#include "StdDynArray.hpp"
#include "StdMap.h"
#include "StdMathVector.h"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include <math.h>
#include <exception>



















// Starts without a map and without a destination. Initialize() and SetDestNode() must be called before a
// search.
TAIAStarGoalManhattan::TAIAStarGoalManhattan() // FUNCTION: SHH 0x105d78e0
{
	m_pMap = 0;
	m_destNodeID = (unsigned int)(-1);
}

// Nothing to release; the goal does not own the map.
TAIAStarGoalManhattan::~TAIAStarGoalManhattan() // FUNCTION: SHH 0x105d7910
{
}

// Sets the node that the search has to reach.
void TAIAStarGoalManhattan::SetDestNode(unsigned int destNodeID) // FUNCTION: SHH 0x105d7920
{
	m_destNodeID = destNodeID;
}

// Estimates the way that is left: the Manhattan distance from a node to the destination.
float TAIAStarGoalManhattan::GetHeuristicDistance(TAIAStarNode2D* pNode) // FUNCTION: SHH 0x105d7940
{
	TAIAStarNode2D* pDest = m_pMap->GetNodeByID(m_destNodeID);
	TAIAStarNode2D* pCur = m_pMap->GetNodeByID(pNode->m_AStarNodeID);
	float fCost = fabsf(pDest->X - pCur->X) + fabsf(pDest->Y - pCur->Y);
	return fCost;
}





// Returns the cost of a step to a neighbor: half the straight distance plus the neighbor's own cost.
float TAIAStarGoalManhattan::GetActualCost(TAI* pAI, TAIAStarNode2D* pNode, TAIAStarNode2D* pNeighbor) // FUNCTION: SHH 0x105d7a00
{
	TAIAStarNode2D* pCur = m_pMap->GetNodeByID(pNode->m_AStarNodeID);
	TAIAStarNode2D* pDest = m_pMap->GetNodeByID(pNeighbor->m_AStarNodeID);
	float fCost = fabsf((TVector2(pCur->X, pCur->Y) - TVector2(pDest->X, pDest->Y)).Length());
	return (float)((fCost / 2.0) + pDest->cost);
}



// Returns true when the search has reached the destination, or when pNode is 0.
bool TAIAStarGoalManhattan::IsSearchFinished(TAIAStarNode2D* pNode) // FUNCTION: SHH 0x105d7b10
{
	if (!pNode)
	{
		return true;
	}
	if (pNode->m_AStarNodeID == m_destNodeID)
	{
		return true;
	}
	return false;
}







// Starts without nodes; AddNode() fills the map.
TAIAStarMap2D::TAIAStarMap2D() // FUNCTION: SHH 0x105d7b40
{
}

// Deletes all nodes along with the map.
TAIAStarMap2D::~TAIAStarMap2D() // FUNCTION: SHH 0x105d7b90
{
	ClearNodes();
}

// Returns how many neighbors a node has, or 0 when the map does not contain it.
int TAIAStarMap2D::GetNumAStarNeighbors(TAI* pAI, TAIAStarNode2D* pNode) // FUNCTION: SHH 0x105d7bf0
{
	TAIAStarNode2D* pMapNode = GetNodeByID(pNode->m_AStarNodeID);
	if (pMapNode)
	{
		return pMapNode->m_dNeighbors.Length();
	}
	return 0;
}

// Returns the ID of one of a node's neighbors, or -1 when there are not that many.
unsigned int TAIAStarMap2D::GetAStarNeighbor(TAI* pAI, TAIAStarNode2D* pNode, int iNeighbor, TAIAStarStorageManhattan* pStorage) // FUNCTION: SHH 0x105d7c30
{
	TAIAStarNode2D* pMapNode = GetNodeByID(pNode->m_AStarNodeID);
	if (iNeighbor >= 0 && iNeighbor < pMapNode->m_dNeighbors.Length())
	{
		return pMapNode->m_dNeighbors[iNeighbor];
	}
	return (unsigned int)(-1);
}

// Clears the flags in dwMask and then sets those in dwFlags. Ignores a node that is not in the map.
void TAIAStarMap2D::SetAStarFlags(unsigned int nodeID, unsigned int dwFlags, unsigned int dwMask) // FUNCTION: SHH 0x105d7c80
{
	TAIAStarNode2D* pMapNode = GetNodeByID(nodeID);
	if (pMapNode)
	{
		pMapNode->m_Flags &= ~dwMask;
		pMapNode->m_Flags |= dwFlags;
	}
}

// Returns the search flags of a node, or 0 when it is not in the map.
unsigned int TAIAStarMap2D::GetAStarFlags(unsigned int nodeID) // FUNCTION: SHH 0x105d7cd0
{
	if (nodeID != (unsigned int)(-1))
	{
		TAIAStarNode2D* pMapNode = GetNodeByID(nodeID);
		if (pMapNode)
		{
			return pMapNode->m_Flags;
		}
	}
	return 0;
}



// Returns the node with this ID, or 0 when it is not in the map.
TAIAStarNode2D* TAIAStarMap2D::GetNodeByID(unsigned int nodeID) // FUNCTION: SHH 0x105d7d10
{
	TNode* pNodeDescriptor;
	if (m_dNodes.Get(nodeID, pNodeDescriptor))
	{
		return pNodeDescriptor->pNode;
	}
	return 0;
}



// Adds a node with its position, its cost and the IDs of its neighbors. The name is not used.
void TAIAStarMap2D::AddNode(unsigned int nodeID, float fX, float fY, float fCost, char* nodeName, TArray<unsigned int>& neighbors) // FUNCTION: SHH 0x105d7d40
{
	Mem_PushCategory("AI_AI_MEMCAT_ASTAR", MEMORYGROUP_PROGRAMMING);
	TAIAStarNode2D* pNewNode = new TAIAStarNode2D();
	pNewNode->X = fX;
	pNewNode->Y = fY;
	pNewNode->cost = fCost;
	pNewNode->m_AStarNodeID = nodeID;

	TNode* pNodeDescriptor = new TNode;
	pNodeDescriptor->nodeID = nodeID;
	pNodeDescriptor->pNode = pNewNode;

	m_dNodes.Add(nodeID, pNodeDescriptor);
	pNewNode->m_dNeighbors = neighbors;
	Mem_PopCategory("AI_AI_MEMCAT_ASTAR");
}


// Deletes all nodes, which leaves the map empty.
void TAIAStarMap2D::ClearNodes() // FUNCTION: SHH 0x105d7e60
{
	TArray<TNode*> dNodes = m_dNodes.EnumerateData();
	for (int i = 0; i < dNodes.Length(); ++i)
	{
		TNode* pNode = dNodes[i];
		delete pNode->pNode;
		delete pNode;
	}
	m_dNodes.Clear();
}

// FUNCTION: SHH 0x105d80e0 ??1?$TMap@IPAUTNode@TAIAStarMap2D@@@@QAE@XZ
// FUNCTION: SHH 0x105d8290 ??_GTAIObjectBase@@UAEPAXI@Z
// FUNCTION: SHH 0x105d8320 ??_GTAIAStarNodeBase@@UAEPAXI@Z
// FUNCTION: SHH 0x105d8370 ??_ETAIAStarNode2D@@UAEPAXI@Z

// FUNCTION: SHH 0x105d8830 ?Get@?$TMap@IPAUTNode@TAIAStarMap2D@@@@QBE_NABIAAPAUTNode@TAIAStarMap2D@@@Z


// FUNCTION: SHH 0x105d8410 ??4?$TArray@I@@QAEAAU0@ABU0@@Z


// FUNCTION: SHH 0x105d84f0 ??0?$TArray@PAUTNode@TAIAStarMap2D@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x105d85c0 ??0?$TArray@PAUTNode@TAIAStarMap2D@@@@QAE@XZ

// FUNCTION: SHH 0x105d8640 ??1?$TArray@PAUTNode@TAIAStarMap2D@@@@UAE@XZ

// FUNCTION: SHH 0x105d8730 ?OnHeapSwitch@?$TArray@PAUTNode@TAIAStarMap2D@@@@UAEXXZ

// FUNCTION: SHH 0x105d8770 ?OnHeapReset@?$TArray@PAUTNode@TAIAStarMap2D@@@@UAEXXZ

// FUNCTION: SHH 0x105d8900 ?Clear@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEXXZ

// FUNCTION: SHH 0x105d8980 ?At@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEAAPAUTNode@TAIAStarMap2D@@H@Z

// FUNCTION: SHH 0x105d8a70 ?Add@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x105d8b00 ?Add@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEHABQAUTNode@TAIAStarMap2D@@@Z

// FUNCTION: SHH 0x105d8c60 ?At@?$TArray@PAUTNode@TAIAStarMap2D@@@@QBEABQAUTNode@TAIAStarMap2D@@H@Z

// FUNCTION: SHH 0x105d8d50 ?Expand@?$TArray@PAUTNode@TAIAStarMap2D@@@@AAEXH@Z

// FUNCTION: SHH 0x105d8df0 ?MoveToNewBuffer@?$TArray@PAUTNode@TAIAStarMap2D@@@@AAEXXZ

// FUNCTION: SHH 0x105d8ea0 ??$Add@PBQAUTNode@TAIAStarMap2D@@@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEXPBQAUTNode@TAIAStarMap2D@@0@Z

// FUNCTION: SHH 0x105d8ee0 ?SetAllocLength@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEXH@Z

// FUNCTION: SHH 0x105d9090 ?Allocate@?$TArray@PAUTNode@TAIAStarMap2D@@@@CAPAPAUTNode@TAIAStarMap2D@@H@Z

// FUNCTION: SHH 0x105d90e0 ?Erase@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEXPAPAUTNode@TAIAStarMap2D@@0@Z

// FUNCTION: SHH 0x105d88c0 ??_E?$TArray@PAUTNode@TAIAStarMap2D@@@@UAEPAXI@Z
