#include "AIAStarManhattan.h"
#include "StdDynArray.hpp"
#include "StdMap.h"
#include "StdMathVector.h"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include <math.h>






















TAIAStarGoalManhattan::TAIAStarGoalManhattan() // FUNCTION: SHH 0x105d78e0
{
	m_pMap = 0;
	m_destNodeID = (unsigned int)(-1);
}


TAIAStarGoalManhattan::~TAIAStarGoalManhattan() // FUNCTION: SHH 0x105d7910
{
}


void TAIAStarGoalManhattan::SetDestNode(unsigned int destNodeID) // FUNCTION: SHH 0x105d7920
{
	m_destNodeID = destNodeID;
}


float TAIAStarGoalManhattan::GetHeuristicDistance(TAIAStarNode2D* pNode) // STUB: SHH 0x105d7940
{
	TAIAStarNode2D* pDest = m_pMap->GetNodeByID(m_destNodeID);
	TAIAStarNode2D* pCur = m_pMap->GetNodeByID(pNode->m_AStarNodeID);
	float fDist = (float)fabs((double)(float)(pDest->X - pCur->X)) + (float)fabs((double)(float)(pDest->Y - pCur->Y));
	return fDist;
}






float TAIAStarGoalManhattan::GetActualCost(TAI* pAI, TAIAStarNode2D* pNode, TAIAStarNode2D* pNeighbor) // STUB: SHH 0x105d7a00
{
	TAIAStarNode2D* pFrom = m_pMap->GetNodeByID(pNode->m_AStarNodeID);
	TAIAStarNode2D* pTo = m_pMap->GetNodeByID(pNeighbor->m_AStarNodeID);
	TVector2 vTo(pTo->X, pTo->Y);
	TVector2 vFrom(pFrom->X, pFrom->Y);
	TVector2 vDiff = vFrom - vTo;
	float fDist = (float)fabs((double)vDiff.Length());
	return (float)((fDist / 2.0) + pTo->cost);
}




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








TAIAStarMap2D::TAIAStarMap2D() // FUNCTION: SHH 0x105d7b40
{
}


TAIAStarMap2D::~TAIAStarMap2D() // FUNCTION: SHH 0x105d7b90
{
	ClearNodes();
}


int TAIAStarMap2D::GetNumAStarNeighbors(TAI* pAI, TAIAStarNode2D* pNode) // FUNCTION: SHH 0x105d7bf0
{
	TAIAStarNode2D* pMapNode = GetNodeByID(pNode->m_AStarNodeID);
	if (pMapNode)
	{
		return pMapNode->m_dNeighbors.Length();
	}
	return 0;
}


unsigned int TAIAStarMap2D::GetAStarNeighbor(TAI* pAI, TAIAStarNode2D* pNode, int iNeighbor, TAIAStarStorageManhattan* pStorage) // FUNCTION: SHH 0x105d7c30
{
	TAIAStarNode2D* pMapNode = GetNodeByID(pNode->m_AStarNodeID);
	if (iNeighbor >= 0 && iNeighbor < pMapNode->m_dNeighbors.Length())
	{
		return pMapNode->m_dNeighbors[iNeighbor];
	}
	return (unsigned int)(-1);
}


void TAIAStarMap2D::SetAStarFlags(unsigned int nodeID, unsigned int dwFlags, unsigned int dwMask) // FUNCTION: SHH 0x105d7c80
{
	TAIAStarNode2D* pMapNode = GetNodeByID(nodeID);
	if (pMapNode)
	{
		pMapNode->m_Flags &= ~dwMask;
		pMapNode->m_Flags |= dwFlags;
	}
}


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




TAIAStarNode2D* TAIAStarMap2D::GetNodeByID(unsigned int nodeID) // STUB: SHH 0x105d7d10
{
	TNode* pNodeDescriptor;
	if (m_dNodes.Get(nodeID, pNodeDescriptor))
	{
		return pNodeDescriptor->pNode;
	}
	return 0;
}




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
template bool TMap<unsigned int, TAIAStarMap2D::TNode*>::Get(unsigned int const&, TAIAStarMap2D::TNode*&) const;

// FUNCTION: SHH 0x105d8410 ??4?$TArray@I@@QAEAAU0@ABU0@@Z
template TArray<unsigned int>& TArray<unsigned int>::operator=(TArray<unsigned int> const&);

// FUNCTION: SHH 0x105d84f0 ??0?$TArray@PAUTNode@TAIAStarMap2D@@@@QAE@ABU0@@Z
template TArray<TAIAStarMap2D::TNode*>::TArray(TArray<TAIAStarMap2D::TNode*> const&);
// FUNCTION: SHH 0x105d85c0 ??0?$TArray@PAUTNode@TAIAStarMap2D@@@@QAE@XZ
template TArray<TAIAStarMap2D::TNode*>::TArray();
// FUNCTION: SHH 0x105d8640 ??1?$TArray@PAUTNode@TAIAStarMap2D@@@@UAE@XZ
template TArray<TAIAStarMap2D::TNode*>::~TArray();
// FUNCTION: SHH 0x105d8730 ?OnHeapSwitch@?$TArray@PAUTNode@TAIAStarMap2D@@@@UAEXXZ
template void TArray<TAIAStarMap2D::TNode*>::OnHeapSwitch();
// FUNCTION: SHH 0x105d8770 ?OnHeapReset@?$TArray@PAUTNode@TAIAStarMap2D@@@@UAEXXZ
template void TArray<TAIAStarMap2D::TNode*>::OnHeapReset();
// FUNCTION: SHH 0x105d8900 ?Clear@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEXXZ
template void TArray<TAIAStarMap2D::TNode*>::Clear();
// FUNCTION: SHH 0x105d8980 ?At@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEAAPAUTNode@TAIAStarMap2D@@H@Z
template TAIAStarMap2D::TNode*& TArray<TAIAStarMap2D::TNode*>::At(int);
// FUNCTION: SHH 0x105d8a70 ?Add@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEXABU1@@Z
template void TArray<TAIAStarMap2D::TNode*>::Add(TArray<TAIAStarMap2D::TNode*> const&);
// FUNCTION: SHH 0x105d8b00 ?Add@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEHABQAUTNode@TAIAStarMap2D@@@Z
template int TArray<TAIAStarMap2D::TNode*>::Add(TAIAStarMap2D::TNode* const&);
// FUNCTION: SHH 0x105d8c60 ?At@?$TArray@PAUTNode@TAIAStarMap2D@@@@QBEABQAUTNode@TAIAStarMap2D@@H@Z
template TAIAStarMap2D::TNode* const& TArray<TAIAStarMap2D::TNode*>::At(int) const;
// FUNCTION: SHH 0x105d8d50 ?Expand@?$TArray@PAUTNode@TAIAStarMap2D@@@@AAEXH@Z
template void TArray<TAIAStarMap2D::TNode*>::Expand(int);
// FUNCTION: SHH 0x105d8df0 ?MoveToNewBuffer@?$TArray@PAUTNode@TAIAStarMap2D@@@@AAEXXZ
template void TArray<TAIAStarMap2D::TNode*>::MoveToNewBuffer();
// FUNCTION: SHH 0x105d8ea0 ??$Add@PBQAUTNode@TAIAStarMap2D@@@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEXPBQAUTNode@TAIAStarMap2D@@0@Z
template void TArray<TAIAStarMap2D::TNode*>::Add<TAIAStarMap2D::TNode* const*>(TAIAStarMap2D::TNode* const*, TAIAStarMap2D::TNode* const*);
// FUNCTION: SHH 0x105d8ee0 ?SetAllocLength@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEXH@Z
template void TArray<TAIAStarMap2D::TNode*>::SetAllocLength(int);
// FUNCTION: SHH 0x105d9090 ?Allocate@?$TArray@PAUTNode@TAIAStarMap2D@@@@CAPAPAUTNode@TAIAStarMap2D@@H@Z
template TAIAStarMap2D::TNode** TArray<TAIAStarMap2D::TNode*>::Allocate(int);
// FUNCTION: SHH 0x105d90e0 ?Erase@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEXPAPAUTNode@TAIAStarMap2D@@0@Z
template void TArray<TAIAStarMap2D::TNode*>::Erase(TAIAStarMap2D::TNode**, TAIAStarMap2D::TNode**);
// FUNCTION: SHH 0x105d88c0 ??_E?$TArray@PAUTNode@TAIAStarMap2D@@@@UAEPAXI@Z
