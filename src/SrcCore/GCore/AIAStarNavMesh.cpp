// include: c:\slayer\PC
#include "AIAStarNavMesh.h"
#include "AIFaceValidators.h"
#include "AIAttributes.h"
#include "GObjects/AI.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "StdAssert.h"
#include "StdMathTrig.h"
#include "Slayer/standard/StdBitField.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_pathnode.h"



























void TAIAStarNodeNavMesh::Reset() // FUNCTION: SHH 0x105d91c0
{
	TAIAStarNodeBase::Reset();
	m_bActive = false;

	m_Flags = 0;
}

float TAIAStarNodeNavMesh::GetCost() // FUNCTION: SHH 0x105d91f0
{
	ASSERT(m_pPathNode);


	return m_pPathNode->m_fCost + m_pPathNode->m_fHeat;
}







TAIAStarGoalNavMesh::TAIAStarGoalNavMesh() // FUNCTION: SHH 0x105d9250
{
	m_pMap = 0;
	m_destNodeID = (unsigned int)-1;
}

TAIAStarGoalNavMesh::~TAIAStarGoalNavMesh() // FUNCTION: SHH 0x105d9280
{
}



void TAIAStarGoalNavMesh::SetDestNode(unsigned int destNodeID) // FUNCTION: SHH 0x105d92a0
{
	m_destNodeID = destNodeID;
}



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



















TAIAStarMapNavMesh::TAIAStarMapNavMesh() // FUNCTION: SHH 0x105d9490
	: m_pNeighborCallback(0), m_pCallbackData(0), m_pCallbackFn(0), m_ePathType(PATHTYPE_Standard), m_startNodeID((unsigned int)-1)
{
}


TAIAStarMapNavMesh::~TAIAStarMapNavMesh() // FUNCTION: SHH 0x105d94f0
{
	Reset();


}

void TAIAStarMapNavMesh::Reset() // FUNCTION: SHH 0x105d9550
{
	m_dNodes.Reset();


}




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



int TAIAStarMapNavMesh::GetNumAStarNeighbors(TAI* pAI, TAIAStarNodeNavMesh* pNode) // FUNCTION: SHH 0x105d9680
{


	TNM_PathNode* unk1 = pNode->m_pPathNode;
	return unk1->m_nNumConnections;
}



unsigned int TAIAStarMapNavMesh::GetAStarNeighbor(TAI* pAI, TAIAStarNodeNavMesh* pNode, int iNeighbor, TAIAStarStorageNavMesh* pStorage) // FUNCTION: SHH 0x105d96a0
{
	if (m_pNeighborCallback)
	{
		return m_pNeighborCallback->GetNeighbor(pAI, pNode, iNeighbor);
	}
	return (unsigned int)-1;
}




void TAIAStarMapNavMesh::SetAStarFlags(unsigned int nodeID, unsigned int dwFlags, unsigned int dwMask) // FUNCTION: SHH 0x105d96e0
{


	TAIAStarNodeNavMesh* pNode = GetNodeByID(nodeID);
	if (pNode)
	{
		pNode->m_Flags &= ~dwMask;
		pNode->m_Flags |= dwFlags;
	}
}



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



const TVector& TAIAStarMapNavMesh::GetNodePosition(unsigned int nodeID) const // FUNCTION: SHH 0x105d9770
{



	TNM_PathNode* pPathNode = m_dNodes[nodeID].m_pPathNode;
	return pPathNode->m_vLocation;
}



TAIAStarNodeNavMesh* TAIAStarMapNavMesh::GetNodeByID(unsigned int nodeID) // FUNCTION: SHH 0x105d97a0
{
	return &m_dNodes[nodeID];

}




void TAIAStarMapNavMesh::FinalizeNeighbor(TAIAStarNodeNavMesh* pAStarNodeChild) // FUNCTION: SHH 0x105d97c0
{
	if (m_pCallbackFn) m_pCallbackFn(pAStarNodeChild, m_pCallbackData);
}


void TAIAStarMapNavMesh::VisitedNode(TAIAStarNodeNavMesh* pAStarNode) // FUNCTION: SHH 0x105d97f0
{




	++m_nNodesVisited;
}



void TAIAStarStorageNavMesh::InitAStarStoragePlanner(TAIAStarNavMesh* pAStarNM) // FUNCTION: SHH 0x105d9810
{
	m_pAIAStarNM = pAStarNM;
}











TAIAStarNodeNavMesh* TAIAStarStorageNavMesh::CreateAStarNode(unsigned int AStarNodeID) // FUNCTION: SHH 0x105d9830
{




	TAIAStarNodeNavMesh* pNode = m_pMap->GetNodeByID(AStarNodeID);
	pNode->Reset();


	pNode->m_AStarNodeID = AStarNodeID;
	return pNode;
}










void TAIAStarStorageNavMesh::DestroyAStarNode(TAIAStarNodeNavMesh* pAStarNode) // FUNCTION: SHH 0x105d9870
{


	pAStarNode->Reset();
}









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









unsigned int TAIAStarMapNavMeshPathFind::GetAStarNeighbor(TAI* pAI, TAIAStarNodeNavMesh* pNode, int iNeighbor, TAIAStarStorageNavMesh* pStorage) // FUNCTION: SHH 0x105d98f0
{


	TAIAStarNavMeshPathFind* pAStar = (TAIAStarNavMeshPathFind*)m_pAStar;
	if (pAStar && pAStar->GetAStarMap()->GetNumVisited() > 800)
	{




		return (unsigned int)-1;
	}

	TArray<TNM_PathNode>& dPathNodes = TNMPathNodeManager::GetPathNodeList();











	TAIAStarNodeNavMesh* pCurNode = pNode;
	TNM_PathNode* pCurPathNode = pCurNode->m_pPathNode;



	unsigned int neighborID = pCurPathNode->m_dConnections[iNeighbor];

	TNM_PathNode* pNeighborPathNode = &dPathNodes[neighborID];







	if (pNeighborPathNode->m_flags & 2)
		return (unsigned int)-1;

	bool bNeighborFlag1 = (pNeighborPathNode->m_flags & 1) > 0;

	if (pAStar->GetAStarMap()->GetPathType() == PATHTYPE_DenyUnsafe)
	{
		float fPenaltyMultiplier = 1.0f;
		if (!TAIFaceValidator_Safe::Validate(pAI, pCurPathNode->m_vLocation, pNeighborPathNode->m_vLocation, fPenaltyMultiplier))
			return (unsigned int)-1;
	}







	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	bool bIgnoreDisabled = false;

	TNMFace* pCurFace = pNavMesh->GetFace(pAI->GetBrain()->Get_NavMeshFace());


	if (pCurFace && !pCurFace->IsEnabled())
		bIgnoreDisabled = true;

	TNMEdge* pEdgeA = pNavMesh->GetEdge(pCurPathNode->m_data);
	TNMEdgeAtr* pEdgeAtrA = pNavMesh->GetEdgeAttribute(pCurPathNode->m_data);
	TNMEdge* pEdgeB = pNavMesh->GetEdge(pNeighborPathNode->m_data);
	TNMEdgeAtr* pEdgeAtrB = pNavMesh->GetEdgeAttribute(pNeighborPathNode->m_data);




	if (pEdgeAtrB->m_Flags.IsSet(0) || pEdgeAtrB->m_Flags.IsSet(1))
	{
		TVector vDir = (pNeighborPathNode->m_vLocation - pCurPathNode->m_vLocation).Normal();


		if (pEdgeAtrB->m_Flags.IsSet(0) && (vDir ^ TVector(pAI->GetOrientationPlane().n)) > 0.7f)
			return (unsigned int)-1;
		else if (pEdgeAtrB->m_Flags.IsSet(1) && (vDir ^ TVector(pAI->GetOrientationPlane().n)) < -0.7f)
			return (unsigned int)-1;






	}








	TNMFaceLocater EdgeAFace1 = pEdgeA->GetAreaFace1();
	TNMFaceLocater EdgeAFace2 = pEdgeA->GetAreaFace2();
	TNMFaceLocater EdgeBFace1 = pEdgeB->GetAreaFace1();
	TNMFaceLocater EdgeBFace2 = pEdgeB->GetAreaFace2();
	TNMFaceLocater SharedFace;
	if (EdgeAFace1 == EdgeBFace1 && EdgeAFace1.IsValid() && EdgeBFace1.IsValid()) SharedFace = EdgeAFace1;
	else if (EdgeAFace1 == EdgeBFace2 && EdgeAFace1.IsValid() && EdgeBFace2.IsValid()) SharedFace = EdgeAFace1;
	else if (EdgeAFace2 == EdgeBFace1 && EdgeAFace2.IsValid() && EdgeBFace1.IsValid()) SharedFace = EdgeAFace2;
	else if (EdgeAFace2 == EdgeBFace2 && EdgeAFace2.IsValid() && EdgeBFace2.IsValid()) SharedFace = EdgeAFace2;




	bool bBlocked = false;



	if (SharedFace.IsValid())
	{
		if (!TAIFaceValidator_ValidForPathing::Validate(pAI, SharedFace, bIgnoreDisabled))
			return (unsigned int)-1;









		if (pAI)
		{
			TVector vFrom = pCurPathNode->m_vLocation;
			TVector vTo = pNeighborPathNode->m_vLocation;
			bool bValidFace = TAIFaceValidator_NotBlocked::ValidateWithCollision(pAI, vFrom, vTo, SharedFace, 12.0f, pAI->GetAttributes()->Get_MinBlockerWeight(), true);
			if (!bValidFace)
			{
				bBlocked = true;
			}
		}
	}





	bool bEdgeBlocked = false;
	if (pNavMesh->IsEdgeBlocked(pCurPathNode->m_data) || pNavMesh->IsEdgeBlocked(pNeighborPathNode->m_data))
		bEdgeBlocked = true;





	if (!bBlocked && !bEdgeBlocked)
	{
		return pCurPathNode->m_dConnections[iNeighbor];
	}

	return (unsigned int)-1;
}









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
template bool TBitField<64>::IsSet(unsigned int) const;

// FUNCTION: SHH 0x105dabd0 ??0?$TArray@UTAIAStarNodeNavMesh@@@@QAE@XZ
template TArray<TAIAStarNodeNavMesh>::TArray();
// FUNCTION: SHH 0x105dac50 ??1?$TArray@UTAIAStarNodeNavMesh@@@@UAE@XZ
template TArray<TAIAStarNodeNavMesh>::~TArray();
// FUNCTION: SHH 0x105dad80 ?Reset@?$TArray@UTAIAStarNodeNavMesh@@@@QAEXXZ
template void TArray<TAIAStarNodeNavMesh>::Reset();
// FUNCTION: SHH 0x105dae70 ?OnHeapSwitch@?$TArray@UTAIAStarNodeNavMesh@@@@UAEXXZ
template void TArray<TAIAStarNodeNavMesh>::OnHeapSwitch();
// FUNCTION: SHH 0x105daeb0 ?OnHeapReset@?$TArray@UTAIAStarNodeNavMesh@@@@UAEXXZ
template void TArray<TAIAStarNodeNavMesh>::OnHeapReset();
// FUNCTION: SHH 0x105dafb0 ?SetLength@?$TArray@UTAIAStarNodeNavMesh@@@@QAEXHABUTAIAStarNodeNavMesh@@@Z
template void TArray<TAIAStarNodeNavMesh>::SetLength(int, TAIAStarNodeNavMesh const&);
// FUNCTION: SHH 0x105db1d0 ?At@?$TArray@UTAIAStarNodeNavMesh@@@@QAEAAUTAIAStarNodeNavMesh@@H@Z
template TAIAStarNodeNavMesh& TArray<TAIAStarNodeNavMesh>::At(int);
// FUNCTION: SHH 0x105db2c0 ?At@?$TArray@UTAIAStarNodeNavMesh@@@@QBEABUTAIAStarNodeNavMesh@@H@Z
template TAIAStarNodeNavMesh const& TArray<TAIAStarNodeNavMesh>::At(int)const ;
// FUNCTION: SHH 0x105db3b0 ?Erase@?$TArray@UTAIAStarNodeNavMesh@@@@QAEXPAUTAIAStarNodeNavMesh@@0@Z
template void TArray<TAIAStarNodeNavMesh>::Erase(TAIAStarNodeNavMesh*, TAIAStarNodeNavMesh*);
// FUNCTION: SHH 0x105db500 ?Expand@?$TArray@UTAIAStarNodeNavMesh@@@@AAEXH@Z
template void TArray<TAIAStarNodeNavMesh>::Expand(int);
// FUNCTION: SHH 0x105db620 ?SetAllocLength@?$TArray@UTAIAStarNodeNavMesh@@@@QAEXH@Z
template void TArray<TAIAStarNodeNavMesh>::SetAllocLength(int);
// FUNCTION: SHH 0x105db7c0 ?Allocate@?$TArray@UTAIAStarNodeNavMesh@@@@CAPAUTAIAStarNodeNavMesh@@H@Z
template TAIAStarNodeNavMesh* TArray<TAIAStarNodeNavMesh>::Allocate(int);
// FUNCTION: SHH 0x105db810 ??$Move@PAUTAIAStarNodeNavMesh@@PAU1@@opt@@YAXPAUTAIAStarNodeNavMesh@@00@Z
template void opt::Move<TAIAStarNodeNavMesh*, TAIAStarNodeNavMesh*>(TAIAStarNodeNavMesh*, TAIAStarNodeNavMesh*, TAIAStarNodeNavMesh*);
// FUNCTION: SHH 0x105db890 ??$placement_new@UTAIAStarNodeNavMesh@@U1@@@YAPAUTAIAStarNodeNavMesh@@PAXABU0@@Z
template TAIAStarNodeNavMesh* placement_new<TAIAStarNodeNavMesh, TAIAStarNodeNavMesh>(void*, TAIAStarNodeNavMesh const&);
// FUNCTION: SHH 0x105db0f0 ??_E?$TArray@UTAIAStarNodeNavMesh@@@@UAEPAXI@Z
