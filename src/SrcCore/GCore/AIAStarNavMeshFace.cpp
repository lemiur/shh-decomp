// include: c:\slayer\PC
#include "AIAStarNavMeshFace.h"
#include "AIFaceValidators.h"
#include "AIAttributes.h"
#include "AIBrain.h"
#include "GObjects/AI.h"
#include "GObjects/ICharacter.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "StdAssert.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include <limits.h>
#include <math.h>




















void TAIAStarNodeNavMeshFace::Reset() // FUNCTION: SHH 0x105db910
{
	TAIAStarNodeBase::Reset();

	m_bActive = false;
	m_Flags = 0;
}







TAIAStarGoalNavMeshFace::TAIAStarGoalNavMeshFace() // FUNCTION: SHH 0x105db940
{
	m_pMap = 0; m_destNodeID = (unsigned int)-1;
}


TAIAStarGoalNavMeshFace::~TAIAStarGoalNavMeshFace() // FUNCTION: SHH 0x105db980
{
}

void TAIAStarGoalNavMeshFace::Reset() // FUNCTION: SHH 0x105db9a0
{
	m_destNodeID = (unsigned int)-1;
	m_pMap = 0;
}



void TAIAStarGoalNavMeshFace::SetDestNode(unsigned int destNodeID) // FUNCTION: SHH 0x105db9c0
{
	m_destNodeID = destNodeID;
}



float TAIAStarGoalNavMeshFace::GetHeuristicDistance(TAIAStarNodeNavMeshFace* pNode) // FUNCTION: SHH 0x105db9e0
{


	float fDist = 0.0f;

	if (m_pMap->m_pNeighborCallback)
	{
		return m_pMap->m_pNeighborCallback->GetHeuristicDistance(pNode);
	}



	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	TAIAStarNodeNavMeshFace* pCurNode = m_pMap->GetNodeByID(pNode->m_AStarNodeID);

	TVector vNodePos;
	TVector vDestPos;
	pNavMesh->GetFaceCenter(pCurNode->m_FaceNode, vNodePos);
	m_pMap->GetNodePosition(m_destNodeID, vDestPos);



	fDist = (float)sqrt((vDestPos - vNodePos).LengthSquared());



	return fDist;
}



float TAIAStarGoalNavMeshFace::GetActualCost(TAI* pAI, TAIAStarNodeNavMeshFace* pNode, TAIAStarNodeNavMeshFace* pNeighbor) // FUNCTION: SHH 0x105dbac0
{


	TAIAStarNodeNavMeshFace* pNodeA = m_pMap->GetNodeByID(pNode->m_AStarNodeID);
	TAIAStarNodeNavMeshFace* pNodeB = m_pMap->GetNodeByID(pNeighbor->m_AStarNodeID);

	TNavMesh* pNavMesh = TNavMesh::GetInstance();




	TVector vNodeAPos;
	TVector vNodeBPos;
	pNavMesh->GetFaceCenter(pNodeA->m_FaceNode, vNodeAPos);
	pNavMesh->GetFaceCenter(pNodeB->m_FaceNode, vNodeBPos);



	float fCost = (vNodeBPos - vNodeAPos).Length();
	return fCost;


}



bool TAIAStarGoalNavMeshFace::IsSearchFinished(TAIAStarNodeNavMeshFace* pNode) // FUNCTION: SHH 0x105dbb60
{


	if (!pNode)
		return true;

	if (m_pMap->m_pNeighborCallback)
		return m_pMap->m_pNeighborCallback->IsSearchFinished(pNode);

	if (m_destNodeID == pNode->m_AStarNodeID)
		return true;

	return false;
}


















TAIAStarMapNavMeshFace::TAIAStarMapNavMeshFace() // FUNCTION: SHH 0x105dbbc0
	: m_pNeighborCallback(0), m_pCallbackData(0), m_pCallbackFn(0), m_ePathType(PATHTYPE_Standard), m_pObject(0)
{
}


TAIAStarMapNavMeshFace::~TAIAStarMapNavMeshFace() // FUNCTION: SHH 0x105dbc20
{
	Reset();
}


void TAIAStarMapNavMeshFace::Reset() // FUNCTION: SHH 0x105dbc80
{
	m_dNodes.Reset();
	m_pObject = 0;
}

void TAIAStarMapNavMeshFace::SetStartNode(unsigned int nodeID) // FUNCTION: SHH 0x105dbcb0
{
	if (m_pNeighborCallback)
	{
		if (!m_pNeighborCallback->ValidateStartNode(GetNodeByID(nodeID)))
		{
			m_startNodeID = (unsigned int)-1;
			return;
		}
	}

	m_startNodeID = nodeID;
}



void TAIAStarMapNavMeshFace::UpdatePathData(bool bResetAll) // FUNCTION: SHH 0x105dbd10
{
	TNavMesh* pNavMesh = TNavMesh::GetInstance();

	if (!pNavMesh)
		return;

	if (bResetAll)
		Reset();

	if (m_dNodes.Length() == 0)
	{
		m_dNodes.SetLength(pNavMesh->GetTotalFaces(), TAIAStarNodeNavMeshFace());

		unsigned int iCurNode = 0;
		for (unsigned char iArea = 0; iArea < pNavMesh->m_AreaList.Length(); ++iArea)
		{
			TNMArea* pArea = pNavMesh->GetArea(iArea);
			for (unsigned short iFace = 0; iFace < pArea->m_FaceList.Length(); ++iFace)
			{
				TAIAStarNodeNavMeshFace& node = m_dNodes.At(iCurNode);
				node.m_FaceNode.m_area = iArea;
				node.m_FaceNode.m_face = iFace;
				node.m_AStarNodeID = iCurNode;
				++iCurNode;
			}
		}
	}
}



int TAIAStarMapNavMeshFace::GetNumAStarNeighbors(TAI* pAI, TAIAStarNodeNavMeshFace* pNode) // FUNCTION: SHH 0x105dbe60
{


	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	return pNavMesh->GetNumConnectedFaces(pNode->m_FaceNode);
}





unsigned int TAIAStarMapNavMeshFace::GetAStarNeighbor(TAI* pAI, TAIAStarNodeNavMeshFace* pNode, int iNeighbor, TAIAStarStorageNavMeshFace* pStorage) // FUNCTION: SHH 0x105dbe90
{
	if (m_pNeighborCallback)
	{
		return m_pNeighborCallback->GetNeighbor(pAI, pNode, iNeighbor);
	}
	return (unsigned int)-1;
}





void TAIAStarMapNavMeshFace::SetAStarFlags(unsigned int nodeID, unsigned int dwFlags, unsigned int dwMask) // FUNCTION: SHH 0x105dbed0
{


	TAIAStarNodeNavMeshFace* pNode = GetNodeByID(nodeID);
	if (pNode)
	{
		pNode->m_Flags &= ~dwMask;
		pNode->m_Flags |= dwFlags;
	}
}



unsigned int TAIAStarMapNavMeshFace::GetAStarFlags(unsigned int nodeID) // FUNCTION: SHH 0x105dbf20
{


	if (nodeID != (unsigned int)-1)
	{
		TAIAStarNodeNavMeshFace* pNode = GetNodeByID(nodeID);
		if (pNode)
		{
			return pNode->m_Flags;
		}
	}

	return 0;
}



void TAIAStarMapNavMeshFace::GetNodePosition(unsigned int nodeID, TVector& pos) const // FUNCTION: SHH 0x105dbf60
{


	TNavMesh* pNavMesh = TNavMesh::GetInstance();

	pNavMesh->GetFaceCenter(m_dNodes[nodeID].m_FaceNode, pos);
}



TAIAStarNodeNavMeshFace* TAIAStarMapNavMeshFace::GetNodeByID(unsigned int nodeID) // FUNCTION: SHH 0x105dbfa0
{
	return &m_dNodes[nodeID];
}




unsigned int TAIAStarMapNavMeshFace::FaceLocaterToNodeID(const TNMFaceLocater& areaface) // FUNCTION: SHH 0x105dbfc0
{


	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	unsigned int iNode = 0;

	if (!areaface.IsValid())
	{
		return (unsigned int)-1;
	}

	for (unsigned char iArea = 0; iArea < pNavMesh->m_AreaList.Length() && iArea < areaface.GetAreaIndex(); ++iArea)
	{
		TNMArea* pArea = pNavMesh->GetArea(iArea);
		iNode += pArea->m_FaceList.Length();
	}

	iNode += areaface.GetFaceIndex();
	return iNode;
}



void TAIAStarMapNavMeshFace::FinalizeNeighbor(TAIAStarNodeNavMeshFace* pAStarNodeChild) // FUNCTION: SHH 0x105dc090
{
}



void TAIAStarStorageNavMeshFace::InitAStarStoragePlanner(TAIAStarNavMeshFace* pAStarNM) // FUNCTION: SHH 0x105dc0a0
{
	m_pAIAStarNM = pAStarNM;
}



void TAIAStarMapNavMeshFace::VisitedNode(TAIAStarNodeNavMeshFace* pAStarNode) // FUNCTION: SHH 0x105dc0c0
{
	if (m_pCallbackFn)
		m_pCallbackFn(pAStarNode, m_pCallbackData);
}










void TAIAStarStorageNavMeshFace::ReserveCache(unsigned int nAddRecords) // FUNCTION: SHH 0x105dc0f0
{
	m_dNodeCache.SetLength(nAddRecords, TAIAStarNodeNavMeshFace());
}



TAIAStarNodeNavMeshFace* TAIAStarStorageNavMeshFace::CreateAStarNode(unsigned int AStarNodeID) // FUNCTION: SHH 0x105dc170
{




	TAIAStarNodeNavMeshFace* pNode = m_pMap->GetNodeByID(AStarNodeID);
	pNode->Reset();

	pNode->m_AStarNodeID = AStarNodeID;
	return pNode;
}










void TAIAStarStorageNavMeshFace::DestroyAStarNode(TAIAStarNodeNavMeshFace* pAStarNode) // FUNCTION: SHH 0x105dc1b0
{


	pAStarNode->Reset();
}









void TAIAStarStorageNavMeshFace::ClearVisitedNodeFlags() // FUNCTION: SHH 0x105dc1d0
{
	TAIAStarNodeNavMeshFace* pNode = m_pClosedListHead;
	while (pNode)
	{
		pNode->m_Flags = 0;
		pNode = (TAIAStarNodeNavMeshFace*)pNode->m_pNext;
	}
	pNode = m_pOpenListHead;
	while (pNode)
	{
		pNode->m_Flags = 0;
		pNode = (TAIAStarNodeNavMeshFace*)pNode->m_pNext;
	}
}















unsigned int TAIAStarMapNavMeshFaceStraightPath::GetAStarNeighbor(TAI* pAI, TAIAStarNodeNavMeshFace* pNode, int iNeighbor, TAIAStarStorageNavMeshFace* pStorage) // STUB: SHH 0x105dc230 // Code-exact with TVector::Normal as `TVector v(*this);` (dEdgesAtVert ctor then declined as in retail); stack slots still differ: retail reserves 4 bytes after GetEdgeIdx at each GetEdge(GetEdgeIdx()) site.
{
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	TNMFace* pFace = pNavMesh->GetFace(pNode->m_FaceNode);
	TNMArea* pArea = pNavMesh->GetArea(pNode->m_FaceNode);



	bool bIgnoreDisabled = false;
	TNMFace* pCurFace = pNavMesh->GetFace(pAI->GetBrain()->Get_NavMeshFace());
	if (pCurFace && !pCurFace->IsEnabled())
	{
		bIgnoreDisabled = true;
	}



	const TVector& vStart = ((TAIAStarGoalNavMeshFaceStraightPath*)m_pGoal)->GetStraightPathStart();
	const TVector& vEnd = ((TAIAStarGoalNavMeshFaceStraightPath*)m_pGoal)->GetStraightPathEnd();




	TVector vPathDir = vEnd - vStart;



	if (pFace)
	{
		if (pFace && !bIgnoreDisabled && !pFace->IsEnabled())
		{
			return (unsigned int)-1;
		}












		unsigned int iEdge = INT_MAX;
		int iFound = 0;

		for (unsigned int i = 0; i < TNMFace::EDGE_COUNT; ++i)
		{
			TNMEdge* pEdge = pArea->GetEdge(pFace->GetEdgeIdx((unsigned char)i));
			if (pEdge && pEdge->GetAreaFace1().IsValid() && pEdge->GetAreaFace2().IsValid())
			{
				if (iFound == iNeighbor)
				{
					iEdge = i;
					break;
				}
				++iFound;
			}
		}

		ASSERT(iEdge < 3);

		TNMEdge* pEdge = pArea->GetEdge(pFace->GetEdgeIdx((unsigned char)iEdge));
		if (pEdge)
		{
			TNMFaceLocater prevFace;
			TNMFaceLocater nextFace;



			if (pEdge->GetAreaFace1() == pNode->m_FaceNode)
			{
				prevFace = pEdge->GetAreaFace1();
				nextFace = pEdge->GetAreaFace2();
			}
			else
			{
				prevFace = pEdge->GetAreaFace2();
				nextFace = pEdge->GetAreaFace1();
			}



			if (!TAIFaceValidator_ValidForStraightPathing::Validate(pAI, nextFace, vStart, vEnd))
			{
				return (unsigned int)-1;
			}




			TNMFace* pNextFace = pNavMesh->GetFace(nextFace);
			TNMFace* pPrevFace = pNavMesh->GetFace(prevFace);
			if (pNextFace && pPrevFace)
			{
				TNMEdge* pNextEdge0 = pArea->GetEdge(pNextFace->GetEdgeIdx(0));
				TNMEdge* pNextEdge1 = pArea->GetEdge(pNextFace->GetEdgeIdx(1));

				TVector vNextEdge0 = (pArea->m_VertList[pNextEdge0->m_nV[1]] - pArea->m_VertList[pNextEdge0->m_nV[0]]).Normal();
				TVector vNextEdge1 = (pArea->m_VertList[pNextEdge1->m_nV[1]] - pArea->m_VertList[pNextEdge1->m_nV[0]]).Normal();

				TVector vNextNormal = vNextEdge0 % vNextEdge1;
				vNextNormal.Normalize();

				TNMEdge* pPrevEdge0 = pArea->GetEdge(pPrevFace->GetEdgeIdx(0));
				TNMEdge* pPrevEdge1 = pArea->GetEdge(pPrevFace->GetEdgeIdx(1));

				TVector vPrevEdge0 = (pArea->m_VertList[pPrevEdge0->m_nV[1]] - pArea->m_VertList[pPrevEdge0->m_nV[0]]).Normal();
				TVector vPrevEdge1 = (pArea->m_VertList[pPrevEdge1->m_nV[1]] - pArea->m_VertList[pPrevEdge1->m_nV[0]]).Normal();

				TVector vPrevNormal = vPrevEdge0 % vPrevEdge1;
				vPrevNormal.Normalize();

				float fDot = vPrevNormal ^ vNextNormal;
				if (fDot <= 0.2f && fDot >= -0.2f)
				{


					return (unsigned int)-1;
				}
			}





			unsigned int nV0 = pEdge->m_nV[0];
			unsigned int nV1 = pEdge->m_nV[1];
			TVector v1 = pArea->m_VertList[nV0];
			TVector v2 = pArea->m_VertList[nV1];
			TVector vEdgeDir = (v2 - v1).Normal();





			static TArray<unsigned short> dEdgesAtVert;

			float fRadius = pAI->m_pCharacter->GetPrimaryBoundRadius() * 0.8f;



			for (unsigned int iVert = 0; iVert < 2; ++iVert)
			{
				dEdgesAtVert.Clear();
				pArea->GetConnectedEdgesAtVert(pEdge->m_nV[iVert], dEdgesAtVert);




				TVector& vVert = pArea->m_VertList[pEdge->m_nV[iVert]];
				TVector vToVert = vVert - pAI->GetPosition();
				if ((vToVert.Normal() ^ vPathDir.Normal()) > 0.0f)
				{
					for (unsigned int j = 0; j < (unsigned int)dEdgesAtVert.Length(); ++j)
					{
						TNMEdge* pVertEdge = pArea->GetEdge(dEdgesAtVert[j]);
						if (pVertEdge && (!pVertEdge->GetAreaFace1().IsValid() || !pVertEdge->GetAreaFace2().IsValid()))
						{
							switch (iVert)
							{
							case 0:
								v1 = v1 + vEdgeDir * fRadius;
								break;
							case 1:
								v2 = v2 + vEdgeDir * (-fRadius);
								break;
							}
							break;
						}
					}
				}
			}













			TVector vTo1 = v1 - vStart;
			TVector vTo2 = v2 - vStart;

			float fCross1 = vTo1.x * vPathDir.z - vTo1.z * vPathDir.x;
			float fCross2 = vTo2.x * vPathDir.z - vTo2.z * vPathDir.x;

			if ((fCross1 < 0.0f && fCross2 > 0.0f) || (fCross1 > 0.0f && fCross2 < 0.0f))
			{


				if (nextFace.IsValid())
				{



					if (TAIFaceValidator_NotBlocked::ValidateWithCollision(pAI, vStart, vEnd, nextFace, pAI->GetCharacter()->GetPrimaryBoundRadius(), pAI->GetAttributes()->Get_MinBlockerWeight(), false))
					{
						return FaceLocaterToNodeID(nextFace);
					}
					else
					{
						return (unsigned int)-1;
					}
				}
			}
		}
	}







	return (unsigned int)-1;
}

void TAIAStarNavMeshFace::Reset() // FUNCTION: SHH 0x105ddab0
{

}

void TAIAStarNavMeshFaceStraightPath::Reset() // FUNCTION: SHH 0x105ddac0
{

}

// FUNCTION: SHH 0x105de520 ??0?$TArray@G@@QAE@XZ
// FUNCTION: SHH 0x105de5a0 ??1?$TArray@G@@UAE@XZ
// FUNCTION: SHH 0x105de690 ?Clear@?$TArray@G@@QAEXXZ
// FUNCTION: SHH 0x105de710 ?OnHeapSwitch@?$TArray@G@@UAEXXZ
// FUNCTION: SHH 0x105de750 ?OnHeapReset@?$TArray@G@@UAEXXZ
// FUNCTION: SHH 0x105ded30 ??_E?$TArray@G@@UAEPAXI@Z
// FUNCTION: SHH 0x105dedb0 ?At@?$TArray@G@@QAEAAGH@Z

template TArray<unsigned short>::TArray();
template TArray<unsigned short>::~TArray();
template void TArray<unsigned short>::Clear();
template void TArray<unsigned short>::OnHeapSwitch();
template void TArray<unsigned short>::OnHeapReset();
template unsigned short& TArray<unsigned short>::At(int);

// FUNCTION: SHH 0x105de810 ??0?$TArray@UTAIAStarNodeNavMeshFace@@@@QAE@XZ
template TArray<TAIAStarNodeNavMeshFace>::TArray();
// FUNCTION: SHH 0x105de890 ??1?$TArray@UTAIAStarNodeNavMeshFace@@@@UAE@XZ
template TArray<TAIAStarNodeNavMeshFace>::~TArray();
// FUNCTION: SHH 0x105de9c0 ?Reset@?$TArray@UTAIAStarNodeNavMeshFace@@@@QAEXXZ
template void TArray<TAIAStarNodeNavMeshFace>::Reset();
// FUNCTION: SHH 0x105deab0 ?OnHeapSwitch@?$TArray@UTAIAStarNodeNavMeshFace@@@@UAEXXZ
template void TArray<TAIAStarNodeNavMeshFace>::OnHeapSwitch();
// FUNCTION: SHH 0x105deaf0 ?OnHeapReset@?$TArray@UTAIAStarNodeNavMeshFace@@@@UAEXXZ
template void TArray<TAIAStarNodeNavMeshFace>::OnHeapReset();
// FUNCTION: SHH 0x105debf0 ?SetLength@?$TArray@UTAIAStarNodeNavMeshFace@@@@QAEXHABUTAIAStarNodeNavMeshFace@@@Z
template void TArray<TAIAStarNodeNavMeshFace>::SetLength(int, TAIAStarNodeNavMeshFace const&);
// FUNCTION: SHH 0x105deea0 ?At@?$TArray@UTAIAStarNodeNavMeshFace@@@@QAEAAUTAIAStarNodeNavMeshFace@@H@Z
template TAIAStarNodeNavMeshFace& TArray<TAIAStarNodeNavMeshFace>::At(int);
// FUNCTION: SHH 0x105def90 ?At@?$TArray@UTAIAStarNodeNavMeshFace@@@@QBEABUTAIAStarNodeNavMeshFace@@H@Z
template TAIAStarNodeNavMeshFace const& TArray<TAIAStarNodeNavMeshFace>::At(int) const;
// FUNCTION: SHH 0x105df080 ?Erase@?$TArray@UTAIAStarNodeNavMeshFace@@@@QAEXPAUTAIAStarNodeNavMeshFace@@0@Z
template void TArray<TAIAStarNodeNavMeshFace>::Erase(TAIAStarNodeNavMeshFace*, TAIAStarNodeNavMeshFace*);
// FUNCTION: SHH 0x105df1d0 ?Expand@?$TArray@UTAIAStarNodeNavMeshFace@@@@AAEXH@Z
template void TArray<TAIAStarNodeNavMeshFace>::Expand(int);
// FUNCTION: SHH 0x105df270 ?SetAllocLength@?$TArray@UTAIAStarNodeNavMeshFace@@@@QAEXH@Z
template void TArray<TAIAStarNodeNavMeshFace>::SetAllocLength(int);
// FUNCTION: SHH 0x105df410 ?Allocate@?$TArray@UTAIAStarNodeNavMeshFace@@@@CAPAUTAIAStarNodeNavMeshFace@@H@Z
template TAIAStarNodeNavMeshFace* TArray<TAIAStarNodeNavMeshFace>::Allocate(int);
// FUNCTION: SHH 0x105ded70 ??_G?$TArray@UTAIAStarNodeNavMeshFace@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105de340 ??_ETAIAStarGoalNavMeshFace@@UAEPAXI@Z
// FUNCTION: SHH 0x105de380 ??_GTAIAStarMapNavMeshFace@@UAEPAXI@Z
// FUNCTION: SHH 0x105de4d0 ??_ETAIAStarNodeNavMeshFace@@UAEPAXI@Z
// FUNCTION: SHH 0x105df460 ??$Move@PAUTAIAStarNodeNavMeshFace@@PAU1@@opt@@YAXPAUTAIAStarNodeNavMeshFace@@00@Z
// FUNCTION: SHH 0x105df4e0 ??$placement_new@UTAIAStarNodeNavMeshFace@@U1@@@YAPAUTAIAStarNodeNavMeshFace@@PAXABU0@@Z
