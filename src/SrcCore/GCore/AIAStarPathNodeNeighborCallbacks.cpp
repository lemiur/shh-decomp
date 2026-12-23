#include "AIAStarPathNodeNeighborCallbacks.h"
#include "AIAStarNavMesh.h"
#include <StdAssert.h>
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_pathnode.h"



























// Not implemented: asserts and returns -1 (no neighbor).
unsigned int TPathNode_PathFind_Standard::GetNeighbor(TAI* pAI, TAIAStarNodeBase* pNode, int iNeighbor) // FUNCTION: SHH 0x105e39a0
{
	ASSERT(0); // The retail callback asserts before returning its failure value.
	return -1;
}


// Returns every connected path node as a neighbor, whether or not it is blocked, so that a flood fill can
// spread to it.
unsigned int TPathNode_FloodFill_AcceptAllNodes::GetNeighbor(TAI* pAI, TAIAStarNodeBase* pNode, int iNeighbor) // FUNCTION: SHH 0x105e39e0
{



	TAIAStarNodeNavMesh* pNavMeshNode = static_cast<TAIAStarNodeNavMesh*>(pNode);
	TNM_PathNode* pPathNode = pNavMeshNode->m_pPathNode;
	return pPathNode->m_dConnections[iNeighbor];
}
// Not implemented: asserts and returns a distance of 1.
float TPathNode_PathFind_Standard::GetHeuristicDistance(TAIAStarNodeBase* pNode) // FUNCTION: SHH 0x105e3a10
{
	ASSERT(0); // The retail callback asserts before returning its fallback distance.
	return 1.0f;
}
// Not implemented: asserts and returns true, which ends the search.
bool TPathNode_PathFind_Standard::IsSearchFinished(TAIAStarNodeBase* pNode) // FUNCTION: SHH 0x105e3a50
{
	ASSERT(0); // The retail callback asserts before returning its fallback result.
	return true;
}
