#include "AIAStarPathNodeNeighborCallbacks.h"
#include "AIAStarNavMesh.h"
#include <StdAssert.h>
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_pathnode.h"




























unsigned int TPathNode_PathFind_Standard::GetNeighbor(TAI* pAI, TAIAStarNodeBase* pNode, int iNeighbor) // FUNCTION: SHH 0x105e39a0
{
	ASSERT(0); // The retail callback asserts before returning its failure value.
	return -1;
}




unsigned int TPathNode_FloodFill_AcceptAllNodes::GetNeighbor(TAI* pAI, TAIAStarNodeBase* pNode, int iNeighbor) // FUNCTION: SHH 0x105e39e0
{



	TAIAStarNodeNavMesh* pNavMeshNode = static_cast<TAIAStarNodeNavMesh*>(pNode);
	TNM_PathNode* pPathNode = pNavMeshNode->m_pPathNode;
	return pPathNode->m_dConnections[iNeighbor];
}

float TPathNode_PathFind_Standard::GetHeuristicDistance(TAIAStarNodeBase* pNode) // FUNCTION: SHH 0x105e3a10
{
	ASSERT(0); // The retail callback asserts before returning its fallback distance.
	return 1.0f;
}

bool TPathNode_PathFind_Standard::IsSearchFinished(TAIAStarNodeBase* pNode) // FUNCTION: SHH 0x105e3a50
{
	ASSERT(0); // The retail callback asserts before returning its fallback result.
	return true;
}
