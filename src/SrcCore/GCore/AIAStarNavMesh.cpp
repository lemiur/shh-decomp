// include: c:\slayer\PC
#include "AIAStarNavMesh.h"
#include "AIFaceValidators.h"
#include "AIAttributes.h"
#include "AI.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "StdAssert.h"
#include "StdMathTrig.h"
#include "Slayer\standard\StdBitField.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_pathnode.h"


























// Clears the node's search costs, list links, ID and flags. The link to its path node is kept.
void TAIAStarNodeNavMesh::Reset() // FUNCTION: SHH 0x105d91c0
{
	TAIAStarNodeBase::Reset();
	m_bActive = false;

	m_Flags = 0;
}
// Returns the authored cost of the nav mesh edge plus its current heat penalty.
float TAIAStarNodeNavMesh::GetCost() // FUNCTION: SHH 0x105d91f0
{
	ASSERT(m_pPathNode);


	return m_pPathNode->m_fCost + m_pPathNode->m_fHeat;
}






// Starts without a map and without a destination.
TAIAStarGoalNavMesh::TAIAStarGoalNavMesh() // FUNCTION: SHH 0x105d9250
{
	m_pMap = 0;
	m_destNodeID = (unsigned int)-1;
}
// Nothing to release: the goal does not own its map.
TAIAStarGoalNavMesh::~TAIAStarGoalNavMesh() // FUNCTION: SHH 0x105d9280
{
}


// Sets the path node that the search must reach.
void TAIAStarGoalNavMesh::SetDestNode(unsigned int destNodeID) // FUNCTION: SHH 0x105d92a0
{
	m_destNodeID = destNodeID;
}


// Asks the map's neighbor callback for the estimated distance to the goal. Returns 0 if there is no callback.
float TAIAStarGoalNavMesh::GetHeuristicDistance(TAIAStarNodeNavMesh* pNode) // FUNCTION: SHH 0x105d92c0
{


	float fDist = 0.0f;
	TAIAStarMapNavMesh* pMap = (TAIAStarMapNavMesh*)m_pMap;
	if (pMap->GetNeighborCallback())
	{
		return pMap->GetNeighborCallback()->GetHeuristicDistance(pNode);
	}
	return fDist;
}

// Returns the cost of a step between two nodes: the cost of the node being left plus the distance, scaled by
// 1/12 (inches to feet). With PATHTYPE_PenalizeUnsafe, a step that passes within 10 feet of the target
// character costs 100 times as much, unless the AI is that close already.
float TAIAStarGoalNavMesh::GetActualCost(TAI* pAI, TAIAStarNodeNavMesh* pNode, TAIAStarNodeNavMesh* pNeighbor) // FUNCTION: SHH 0x105d9320
{


	TAIAStarMapNavMesh* pMap = (TAIAStarMapNavMesh*)m_pMap;
	TAIAStarNodeNavMesh* pFrom = pMap->GetNodeByID(pNode->m_AStarNodeID);
	TAIAStarNodeNavMesh* pTo = pMap->GetNodeByID(pNeighbor->m_AStarNodeID);



	const TVector& vFrom = pFrom->m_pPathNode->m_vLocation;
	const TVector& vTo = pTo->m_pPathNode->m_vLocation;








	float fDist = (vTo - vFrom).Length();
	float fCost = pFrom->GetCost() + (fDist * (1.0f / 12.0f));

	if (pMap->GetPathType() == PATHTYPE_PenalizeUnsafe)
	{
		float fPenaltyMultiplier = 1.0f;


		if (!TAIFaceValidator_Safe::Validate(pAI, pNode->m_pPathNode->m_vLocation, pNeighbor->m_pPathNode->m_vLocation, fPenaltyMultiplier))
		{
			fCost *= fPenaltyMultiplier;
		}
	}

	return fCost;
}

// Lets the neighbor callback decide whether the search is over; without one, it ends at the destination node.
// It also ends when there are no open nodes left (null pNode).
bool TAIAStarGoalNavMesh::IsSearchFinished(TAIAStarNodeNavMesh* pNode) // FUNCTION: SHH 0x105d9420
{


	if (!pNode)
		return true;

	TAIAStarMapNavMesh* pMap = (TAIAStarMapNavMesh*)m_pMap;


	if (pMap->GetNeighborCallback())
	{
		return pMap->GetNeighborCallback()->IsSearchFinished(pNode);
	}

	if (m_destNodeID == pNode->m_AStarNodeID)
		return true;

	return false;
}


















// Starts without nodes, callbacks or start node. The nodes are created by UpdatePathData().
TAIAStarMapNavMesh::TAIAStarMapNavMesh() // FUNCTION: SHH 0x105d9490
	: m_pNeighborCallback(0), m_pCallbackData(0), m_pCallbackFn(0), m_ePathType(PATHTYPE_Standard), m_startNodeID((unsigned int)-1)
{
}

// Frees the search nodes.
TAIAStarMapNavMesh::~TAIAStarMapNavMesh() // FUNCTION: SHH 0x105d94f0
{
	Reset();


}
// Frees the search nodes, so that the next UpdatePathData() builds them again.
void TAIAStarMapNavMesh::Reset() // FUNCTION: SHH 0x105d9550
{
	m_dNodes.Reset();


}


// Creates one search node for every nav mesh path node, if that has not been done yet. With bResetAll, the
// global path node list is thrown away and generated again first.
void TAIAStarMapNavMesh::UpdatePathData(bool bResetAll) // FUNCTION: SHH 0x105d9570
{
	if (bResetAll)
	{
		TNMPathNodeManager::CleanupList();
		Reset();
	}



	if (!TNMPathNodeManager::AlreadyGeneratedList())
	{
		TNMPathNodeManager::GeneratePathNodeList();
	}



	if (m_dNodes.Length() == 0)
	{


		TArray<TNM_PathNode>& dPathNodes = TNMPathNodeManager::GetPathNodeList();






		m_dNodes.SetLength(dPathNodes.Length(), TAIAStarNodeNavMesh());

		for (unsigned int i = 0; i < (unsigned int)dPathNodes.Length(); ++i)
		{
			TAIAStarNodeNavMesh& node = m_dNodes[i];
			node.m_pPathNode = &dPathNodes[i];
			node.m_AStarNodeID = i;
		}
	}
}


// Returns how many other path nodes this one connects to, at most 4.
int TAIAStarMapNavMesh::GetNumAStarNeighbors(TAI* pAI, TAIAStarNodeNavMesh* pNode) // FUNCTION: SHH 0x105d9680
{


	TNM_PathNode* unk1 = pNode->m_pPathNode;
	return unk1->m_nNumConnections;
}

// Returns the ID of a neighbor as chosen by the neighbor callback, or -1 if it is refused or there is no
// callback.
unsigned int TAIAStarMapNavMesh::GetAStarNeighbor(TAI* pAI, TAIAStarNodeNavMesh* pNode, int iNeighbor, TAIAStarStorageNavMesh* pStorage) // FUNCTION: SHH 0x105d96a0
{
	if (m_pNeighborCallback)
	{
		return m_pNeighborCallback->GetNeighbor(pAI, pNode, iNeighbor);
	}
	return (unsigned int)-1;
}


// Clears the flags in dwMask on a node, then sets those in dwFlags. The search uses 1 for the open list and 2
// for the closed list.
void TAIAStarMapNavMesh::SetAStarFlags(unsigned int nodeID, unsigned int dwFlags, unsigned int dwMask) // FUNCTION: SHH 0x105d96e0
{


	TAIAStarNodeNavMesh* pNode = GetNodeByID(nodeID);
	if (pNode)
	{
		pNode->m_Flags &= ~dwMask;
		pNode->m_Flags |= dwFlags;
	}
}


// Returns the open (1) and closed (2) list flags of a node, or 0 for the invalid ID -1.
unsigned int TAIAStarMapNavMesh::GetAStarFlags(unsigned int nodeID) // FUNCTION: SHH 0x105d9730
{


	if (nodeID != (unsigned int)-1)
	{
		TAIAStarNodeNavMesh* pNode = GetNodeByID(nodeID);
		if (pNode)
		{
			return pNode->m_Flags;
		}
	}

	return 0;
}


// Returns the world position of a path node, which is the middle of its nav mesh edge.
const TVector& TAIAStarMapNavMesh::GetNodePosition(unsigned int nodeID) const // FUNCTION: SHH 0x105d9770
{



	TNM_PathNode* pPathNode = m_dNodes[nodeID].m_pPathNode;
	return pPathNode->m_vLocation;
}


// Returns the search node with this ID. The ID is an index into the path node list and must be valid.
TAIAStarNodeNavMesh* TAIAStarMapNavMesh::GetNodeByID(unsigned int nodeID) // FUNCTION: SHH 0x105d97a0
{
	return &m_dNodes[nodeID];

}


// Reports a neighbor that was just opened, or reached again by a cheaper path, to the node callback if one is
// set.
void TAIAStarMapNavMesh::FinalizeNeighbor(TAIAStarNodeNavMesh* pAStarNodeChild) // FUNCTION: SHH 0x105d97c0
{
	if (m_pCallbackFn) m_pCallbackFn(pAStarNodeChild, m_pCallbackData);
}

// Counts the nodes touched by the current search; the path finder gives up above a limit.
void TAIAStarMapNavMesh::VisitedNode(TAIAStarNodeNavMesh* pAStarNode) // FUNCTION: SHH 0x105d97f0
{




	++m_nNodesVisited;
}


// Remembers the search that this storage works for.
void TAIAStarStorageNavMesh::InitAStarStoragePlanner(TAIAStarNavMesh* pAStarNM) // FUNCTION: SHH 0x105d9810
{
	m_pAIAStarNM = pAStarNM;
}










// Returns the map's node for this ID, cleared for use in the current search. Nothing is allocated.
TAIAStarNodeNavMesh* TAIAStarStorageNavMesh::CreateAStarNode(unsigned int AStarNodeID) // FUNCTION: SHH 0x105d9830
{




	TAIAStarNodeNavMesh* pNode = m_pMap->GetNodeByID(AStarNodeID);
	pNode->Reset();


	pNode->m_AStarNodeID = AStarNodeID;
	return pNode;
}









// Clears the node. The map owns it, so it is not freed.
void TAIAStarStorageNavMesh::DestroyAStarNode(TAIAStarNodeNavMesh* pAStarNode) // FUNCTION: SHH 0x105d9870
{


	pAStarNode->Reset();
}







// Removes the open and closed marks from every node on the two search lists, without taking the nodes off the
// lists.
void TAIAStarStorageNavMesh::ClearVisitedNodeFlags() // FUNCTION: SHH 0x105d9890
{
	TAIAStarNodeNavMesh* pNode = m_pClosedListHead;
	while (pNode)
	{
		pNode->m_Flags = 0;
		pNode = (TAIAStarNodeNavMesh*)pNode->m_pNext;
	}
	pNode = m_pOpenListHead;
	while (pNode)
	{
		pNode->m_Flags = 0;
		pNode = (TAIAStarNodeNavMesh*)pNode->m_pNext;
	}
}





// Returns the ID of the neighbor if this AI can walk there, otherwise -1. Refused are border edges of the nav
// mesh, edges that may not be climbed in that direction, faces closed to this character and faces blocked by an
// object. PATHTYPE_DenyUnsafe also refuses steps close to the target, unless the AI is close to it already.
// Once more than 800 nodes are visited, every neighbor is refused.
unsigned int TAIAStarMapNavMeshPathFind::GetAStarNeighbor(TAI* pAI, TAIAStarNodeNavMesh* pNode, int iNeighbor, TAIAStarStorageNavMesh* pStorage) // FUNCTION: SHH 0x105d98f0
{


	TAIAStarNavMeshPathFind* pAStar = (TAIAStarNavMeshPathFind*)m_pAStar;
	if (pAStar)
	{




		if (pAStar->GetAStarMap()->GetNumVisited() > 800)
		{

			return (unsigned int)-1;
		}
	}




	TArray<TNM_PathNode>& dPathNodes = TNMPathNodeManager::GetPathNodeList();
	TAIAStarNodeNavMesh* pNavMeshNode = pNode;

	TNM_PathNode* pPathNode = pNavMeshNode->m_pPathNode;
	unsigned int iNeighborID = pPathNode->m_dConnections[iNeighbor];
	TNM_PathNode* pNeighbor = &dPathNodes[iNeighborID];



	if (pNeighbor->m_flags & 2)
	{
		return (unsigned int)-1;
	}



	bool bPotentiallyBlocked = (pNeighbor->m_flags & 1) > 0;



	if (pAStar->GetAStarMap()->GetPathType() == PATHTYPE_DenyUnsafe)
	{
		float fPenaltyMultiplier = 1.0f;
		if (!TAIFaceValidator_Safe::Validate(pAI, pPathNode->m_vLocation, pNeighbor->m_vLocation, fPenaltyMultiplier))
		{
			return (unsigned int)-1;
		}
	}




	TNavMesh* pNavMesh = TNavMesh::GetInstance();



	bool bIgnoreDisabled = false;
	TNMFace* pCurrentFace = pNavMesh->GetFace(pAI->GetBrain()->Get_NavMeshFace());
	if (pCurrentFace && !pCurrentFace->IsEnabled())
	{
		bIgnoreDisabled = true;
	}

	TNMEdge* pEdgeA = pNavMesh->GetEdge(pPathNode->m_data);
	TNMEdgeAtr* pEdgeAtrA = pNavMesh->GetEdgeAttribute(pPathNode->m_data);

	TNMEdge* pEdgeB = pNavMesh->GetEdge(pNeighbor->m_data);
	TNMEdgeAtr* pEdgeAtrB = pNavMesh->GetEdgeAttribute(pNeighbor->m_data);





	if (pEdgeAtrB->m_Flags.IsSet(0) || pEdgeAtrB->m_Flags.IsSet(1))
	{
		TVector vAToB = (pNeighbor->m_vLocation - pPathNode->m_vLocation).Normal();


		if (pEdgeAtrB->m_Flags.IsSet(0) && (vAToB ^ TVector(pAI->GetOrientationPlane().n)) > 0.7f)
		{
			return (unsigned int)-1;
		}
		else
		if (pEdgeAtrB->m_Flags.IsSet(1) && (vAToB ^ TVector(pAI->GetOrientationPlane().n)) < -0.7f)
		{
			return (unsigned int)-1;
		}
	}



	TNMFaceLocater EdgeAFace1 = pEdgeA->GetAreaFace1();
	TNMFaceLocater EdgeAFace2 = pEdgeA->GetAreaFace2();
	TNMFaceLocater EdgeBFace1 = pEdgeB->GetAreaFace1();
	TNMFaceLocater EdgeBFace2 = pEdgeB->GetAreaFace2();
	TNMFaceLocater SharedFace;
	if (EdgeAFace1 == EdgeBFace1 && EdgeAFace1.IsValid() && EdgeBFace1.IsValid())
		SharedFace = EdgeAFace1;
	else if (EdgeAFace1 == EdgeBFace2 && EdgeAFace1.IsValid() && EdgeBFace2.IsValid())
		SharedFace = EdgeAFace1;
	else if (EdgeAFace2 == EdgeBFace1 && EdgeAFace2.IsValid() && EdgeBFace1.IsValid())
		SharedFace = EdgeAFace2;
	else if (EdgeAFace2 == EdgeBFace2 && EdgeAFace2.IsValid() && EdgeBFace2.IsValid())
		SharedFace = EdgeAFace2;



	bool bFaceBlocked = false;
	if (SharedFace.IsValid())
	{


		if (!TAIFaceValidator_ValidForPathing::Validate(pAI, SharedFace, bIgnoreDisabled))
		{
			return (unsigned int)-1;
		}



		if (pAI)
		{
			TVector vFrom = pPathNode->m_vLocation;
			TVector vTo = pNeighbor->m_vLocation;

			bool bNoCollision = TAIFaceValidator_NotBlocked::ValidateWithCollision(pAI, vFrom, vTo, SharedFace, 12.0f, pAI->GetAttributes()->Get_MinBlockerWeight(), true);
			if (!bNoCollision)
			{
				bFaceBlocked = true;
			}
		}
	}



	bool bEdgesBlocked = false;

	if (pNavMesh->IsEdgeBlocked(pPathNode->m_data) || pNavMesh->IsEdgeBlocked(pNeighbor->m_data))
		bEdgesBlocked = true;





	if (!bFaceBlocked && !bEdgesBlocked)
	{
		return pPathNode->m_dConnections[iNeighbor];
	}

	return (unsigned int)-1;










}







// Returns the distance to the destination node measured along the three axes and added up, scaled by 1/12
// (inches to feet).
float TAIAStarGoalNavMeshPathFind::GetHeuristicDistance(TAIAStarNodeNavMesh* pNode) // FUNCTION: SHH 0x105da160
{




	float fDist = FLT_MAX;
	TAIAStarMapNavMeshPathFind* pMap = (TAIAStarMapNavMeshPathFind*)m_pMap;



	TAIAStarNavMeshPathFind* pAStar = (TAIAStarNavMeshPathFind*)pMap->GetAStar();
	TAIAStarNodeNavMesh* pCurNode = pAStar->GetAStarMap()->GetNodeByID(pNode->m_AStarNodeID);

	const TVector& vCurPos = pAStar->GetAStarMap()->GetNodePosition(pCurNode->m_AStarNodeID);
	const TVector& vGoalPos = pAStar->GetAStarMap()->GetNodePosition(pAStar->GetAStarGoal()->GetDestNode());
	TVector vDiff = vGoalPos - vCurPos;
	fDist = MAbs(vDiff.x) + MAbs(vDiff.y) + MAbs(vDiff.z);
	fDist *= (1.0f / 12.0f);

	return fDist;
}







// Ends the search at the destination node, or as soon as it reaches any edge of the face that contains the
// goal. Also ends when there are no open nodes left (null pNode).
bool TAIAStarGoalNavMeshPathFind::IsSearchFinished(TAIAStarNodeNavMesh* pNode) // FUNCTION: SHH 0x105da300
{


	if (!pNode)
		return true;

	TAIAStarMapNavMeshPathFind* pMap = (TAIAStarMapNavMeshPathFind*)m_pMap;




	TAIAStarNavMeshPathFind* pAStar = (TAIAStarNavMeshPathFind*)pMap->GetAStar();

	if (pAStar->GetAStarGoal()->GetDestNode() == pNode->m_AStarNodeID)
		return true;

	TAIAStarNodeNavMesh* pAStarNode = pMap->GetNodeByID(pNode->m_AStarNodeID);







	if (pAStarNode)
	{
		TNavMesh* pNavMesh = TNavMesh::GetInstance();
		TNMEdge* pEdge = pNavMesh->GetEdge(pAStarNode->m_pPathNode->m_data);
		if (pEdge)
		{
			const TNMFaceLocater& goalFace = pAStar->GetAStarGoal()->GetCachedGoalFace();
			if (pEdge->GetAreaFace1() == goalFace || pEdge->GetAreaFace2() == goalFace)
			{
				return true;
			}
		}
	}

	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x105da900 ??_ETAIAStarGoalNavMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x105da940 ??_GTAIAStarMapNavMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x105daa80 ??_ETAIAStarNodeNavMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x105db130 ??0TAIAStarNodeBase@@QAE@ABU0@@Z
// FUNCTION: SHH 0x105db5a0 ??4TAIAStarNodeBase@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x105dab50 ?IsSet@?$TBitField@$0EA@@@QBE_NI@Z


// FUNCTION: SHH 0x105dabd0 ??0?$TArray@UTAIAStarNodeNavMesh@@@@QAE@XZ

// FUNCTION: SHH 0x105dac50 ??1?$TArray@UTAIAStarNodeNavMesh@@@@UAE@XZ

// FUNCTION: SHH 0x105dad80 ?Reset@?$TArray@UTAIAStarNodeNavMesh@@@@QAEXXZ

// FUNCTION: SHH 0x105dae70 ?OnHeapSwitch@?$TArray@UTAIAStarNodeNavMesh@@@@UAEXXZ

// FUNCTION: SHH 0x105daeb0 ?OnHeapReset@?$TArray@UTAIAStarNodeNavMesh@@@@UAEXXZ

// FUNCTION: SHH 0x105dafb0 ?SetLength@?$TArray@UTAIAStarNodeNavMesh@@@@QAEXHABUTAIAStarNodeNavMesh@@@Z

// FUNCTION: SHH 0x105db1d0 ?At@?$TArray@UTAIAStarNodeNavMesh@@@@QAEAAUTAIAStarNodeNavMesh@@H@Z

// FUNCTION: SHH 0x105db2c0 ?At@?$TArray@UTAIAStarNodeNavMesh@@@@QBEABUTAIAStarNodeNavMesh@@H@Z

// FUNCTION: SHH 0x105db3b0 ?Erase@?$TArray@UTAIAStarNodeNavMesh@@@@QAEXPAUTAIAStarNodeNavMesh@@0@Z

// FUNCTION: SHH 0x105db500 ?Expand@?$TArray@UTAIAStarNodeNavMesh@@@@AAEXH@Z

// FUNCTION: SHH 0x105db620 ?SetAllocLength@?$TArray@UTAIAStarNodeNavMesh@@@@QAEXH@Z

// FUNCTION: SHH 0x105db7c0 ?Allocate@?$TArray@UTAIAStarNodeNavMesh@@@@CAPAUTAIAStarNodeNavMesh@@H@Z

// FUNCTION: SHH 0x105db810 ??$Move@PAUTAIAStarNodeNavMesh@@PAU1@@opt@@YAXPAUTAIAStarNodeNavMesh@@00@Z

// FUNCTION: SHH 0x105db890 ??$placement_new@UTAIAStarNodeNavMesh@@U1@@@YAPAUTAIAStarNodeNavMesh@@PAXABU0@@Z

// FUNCTION: SHH 0x105db0f0 ??_E?$TArray@UTAIAStarNodeNavMesh@@@@UAEPAXI@Z
