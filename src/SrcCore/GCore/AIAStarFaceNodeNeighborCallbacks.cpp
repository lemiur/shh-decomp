#include "StdDynArray.hpp"
#include "AIAStarFaceNodeNeighborCallbacks.h"
#include "AINavMeshFloodFiller.h"
#include "AIAStarNavMeshFace.h"
#include "AIFaceValidators.h"
#include "IAIHintRegion.h"
#include "GObjects/IObject.h"
#include "../../Slayer/Standard/StdMathLineSeg.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/TNavMesh.h"











unsigned int TFaceNode_FloodFill_ObjectCenterToFaceCenter_GoalDistance::GetNeighbor(TAI* pAI, TAIAStarNodeBase* pNode, int iNeighbor) // FUNCTION: SHH 0x105e2b90
{
	TAINavMeshFaceFloodFiller* pFloodFiller = (TAINavMeshFaceFloodFiller*)m_pAStarBase;
	TAIAStarNavMeshFace* pAStarFace = pFloodFiller->GetAStar();
	TNavMesh* pNavMesh = TNavMesh::GetSingleton();
	TAIAStarNodeNavMeshFace* pFaceNode = (TAIAStarNodeNavMeshFace*)pNode;

	TNMFaceLocater FaceNode = pFaceNode->m_FaceNode;
	TNMFaceLocater NeighborFaceNode;

	pNavMesh->GetConnectedFace(FaceNode, (unsigned char)iNeighbor, NeighborFaceNode);






	if (!NeighborFaceNode.IsValid())
	{
		if (iNeighbor + 1 < 3)
			pNavMesh->GetConnectedFace(FaceNode, (unsigned char)(iNeighbor + 1), NeighborFaceNode);

		if (!NeighborFaceNode.IsValid())
			return (unsigned int)-1;
	}




	if (!TAIFaceValidator_NotDisabled::Validate(pAI, NeighborFaceNode, false))
	{
		return (unsigned int)-1;
	}

	IObject* pObject = pAStarFace->GetAStarMap()->GetObj();
	if (!pObject)
		return (unsigned int)-1;

	TVector ObjPos = pObject->Mtx_GetPosition();

	TVector FaceCenter;
	pNavMesh->GetFaceCenter(NeighborFaceNode, FaceCenter);

	float fDistSq = (ObjPos - FaceCenter).LengthSquared();
	if (fDistSq > pAStarFace->GetAStarGoal()->GetFloodDistanceSq())
		return (unsigned int)-1;

	return pAStarFace->GetAStarMap()->FaceLocaterToNodeID(NeighborFaceNode);
}








unsigned int TFaceNode_FloodFill_FaceAABBToObjectAABB_Overlap::GetNeighbor(TAI* pAI, TAIAStarNodeBase* pNode, int iNeighbor) // FUNCTION: SHH 0x105e2d90
{
	TAINavMeshFaceFloodFiller* pFloodFiller = (TAINavMeshFaceFloodFiller*)m_pAStarBase;
	TAIAStarNavMeshFace* pAStarFace = pFloodFiller->GetAStar();
	TNavMesh* pNavMesh = TNavMesh::GetSingleton();
	TAIAStarNodeNavMeshFace* pFaceNode = (TAIAStarNodeNavMeshFace*)pNode;

	TNMFaceLocater FaceNode = pFaceNode->m_FaceNode;
	TNMFaceLocater NeighborFaceNode;

	pNavMesh->GetConnectedFace(FaceNode, (unsigned char)iNeighbor, NeighborFaceNode);






	if (!NeighborFaceNode.IsValid())
	{
		if (iNeighbor + 1 < 3)
			pNavMesh->GetConnectedFace(FaceNode, (unsigned char)(iNeighbor + 1), NeighborFaceNode);

		if (!NeighborFaceNode.IsValid())
			return (unsigned int)-1;
	}

	IObject* pObject = pAStarFace->GetAStarMap()->GetObj();
	if (!pObject)
	{
		return (unsigned int)-1;
	}

	return TestFace(pAStarFace, pNavMesh, NeighborFaceNode);
}

unsigned int TFaceNode_FloodFill_FaceAABBToObjectAABB_Overlap::TestFace(TAIAStarNavMeshFace* pAStar, TNavMesh* pNavMesh, TNMFaceLocater& face) // FUNCTION: SHH 0x105e2ea0
{
	TBoundBox facebound;

	pNavMesh->GetFaceBoundBox(face, facebound);

	if (m_ObjBound.CollidesWith2D_XZ(facebound, 0.0f))
		return pAStar->GetAStarMap()->FaceLocaterToNodeID(face);

	if (facebound.CollidesWith2D_XZ(m_ObjBound, 0.0f))
		return pAStar->GetAStarMap()->FaceLocaterToNodeID(face);

	if (m_ObjBound.Contains2D_XZ(facebound, 0.0f))
		return pAStar->GetAStarMap()->FaceLocaterToNodeID(face);

	if (facebound.Contains2D_XZ(m_ObjBound, 0.0f))
		return pAStar->GetAStarMap()->FaceLocaterToNodeID(face);

	return (unsigned int)-1;
}






unsigned int TFaceNode_FloodFill_FaceBlockedByObject::GetNeighbor(TAI* pAI, TAIAStarNodeBase* pNode, int iNeighbor) // FUNCTION: SHH 0x105e2fa0
{
	TAINavMeshFaceFloodFiller* pFloodFiller = (TAINavMeshFaceFloodFiller*)m_pAStarBase;
	TAIAStarNavMeshFace* pAStarFace = pFloodFiller->GetAStar();
	TNavMesh* pNavMesh = TNavMesh::GetSingleton();
	TAIAStarNodeNavMeshFace* pFaceNode = (TAIAStarNodeNavMeshFace*)pNode;

	TNMFaceLocater FaceNode = pFaceNode->m_FaceNode;
	TNMFaceLocater NeighborFaceNode;

	pNavMesh->GetConnectedFace(FaceNode, (unsigned char)iNeighbor, NeighborFaceNode);






	if (!NeighborFaceNode.IsValid())
	{
		if (iNeighbor + 1 < 3)
		{
			pNavMesh->GetConnectedFace(FaceNode, (unsigned char)(iNeighbor + 1), NeighborFaceNode);
		}

		if (!NeighborFaceNode.IsValid())
		{
			return (unsigned int)-1;
		}
	}


	if (pNavMesh->IsFaceBlocked(NeighborFaceNode))
	{
		return pAStarFace->GetAStarMap()->FaceLocaterToNodeID(NeighborFaceNode);
	}


	return (unsigned int)-1;
}






unsigned int TFaceNode_FloodFill_AcceptEveryNeighbor::GetNeighbor(TAI* pAI, TAIAStarNodeBase* pNode, int iNeighbor) // FUNCTION: SHH 0x105e30b0
{
	TAINavMeshFaceFloodFiller* pFloodFiller = (TAINavMeshFaceFloodFiller*)m_pAStarBase;
	TAIAStarNavMeshFace* pAStarFace = pFloodFiller->GetAStar();
	TNavMesh* pNavMesh = TNavMesh::GetSingleton();
	TAIAStarNodeNavMeshFace* pFaceNode = (TAIAStarNodeNavMeshFace*)pNode;

	TNMFaceLocater FaceNode = pFaceNode->m_FaceNode;
	TNMFaceLocater NeighborFaceNode;

	pNavMesh->GetConnectedFace(FaceNode, (unsigned char)iNeighbor, NeighborFaceNode);






	if (!NeighborFaceNode.IsValid())
	{
		if (iNeighbor + 1 < 3)
		{
			pNavMesh->GetConnectedFace(FaceNode, (unsigned char)(iNeighbor + 1), NeighborFaceNode);
		}

		if (!NeighborFaceNode.IsValid())
		{
			return (unsigned int)-1;
		}
	}


	return pAStarFace->GetAStarMap()->FaceLocaterToNodeID(NeighborFaceNode);
}








unsigned int TFaceNode_FloodFill_FaceInAIRegion::GetNeighbor(TAI* pAI, TAIAStarNodeBase* pNode, int iNeighbor) // FUNCTION: SHH 0x105e31b0
{
	if (!m_pRegion)
	{
		return (unsigned int)-1;
	}

	TAINavMeshFaceFloodFiller* pFloodFiller = (TAINavMeshFaceFloodFiller*)m_pAStarBase;
	TAIAStarNavMeshFace* pAStarFace = pFloodFiller->GetAStar();
	TNavMesh* pNavMesh = TNavMesh::GetSingleton();
	TAIAStarNodeNavMeshFace* pFaceNode = (TAIAStarNodeNavMeshFace*)pNode;

	TNMFaceLocater FaceNode = pFaceNode->m_FaceNode;
	TNMFaceLocater NeighborFaceNode;

	pNavMesh->GetConnectedFace(FaceNode, (unsigned char)iNeighbor, NeighborFaceNode);






	if (!NeighborFaceNode.IsValid())
	{
		if (iNeighbor + 1 < 3)
			pNavMesh->GetConnectedFace(FaceNode, (unsigned char)(iNeighbor + 1), NeighborFaceNode);

		if (!NeighborFaceNode.IsValid())
		{
			return (unsigned int)-1;
		}
	}


	TBoundBox regionBound;
	m_pRegion->GetAABB(regionBound);

	return TestFace(pAStarFace, pNavMesh, regionBound, NeighborFaceNode);
}

unsigned int TFaceNode_FloodFill_FaceInAIRegion::TestFace(TAIAStarNavMeshFace* pAStar, TNavMesh* pNavMesh, const TBoundBox& regionBound, const TNMFaceLocater& face) // FUNCTION: SHH 0x105e32d0
{
	TBoundBox faceBound;
	pNavMesh->GetFaceBoundBox(face, faceBound);



	if (faceBound.Contains2D_XZ(regionBound, 0.0f))
	{
		return pAStar->GetAStarMap()->FaceLocaterToNodeID(face);
	}



	TLineSegment aEdges[3];
	unsigned short aEdgeIdxs[3];
	pNavMesh->GetFaceEdgesAndConnectedFaces(face, aEdges, aEdgeIdxs, 0);
	TVector vRegionPos = m_pRegion->Mtx_GetPosition();
	for (unsigned int iEdge = 0; iEdge < 3; ++iEdge)
	{
		TVector vClosestPoint = aEdges[iEdge].ClosestPoint(vRegionPos);
		if (m_pRegion->PointInRegion(vClosestPoint, 0.0f))
		{
			return pAStar->GetAStarMap()->FaceLocaterToNodeID(face);
		}
	}



	static TArray<TVector> dVerts;
	dVerts.Clear();
	pNavMesh->GetFaceVerts(face, dVerts);

	for (unsigned int iVert = 0; iVert < (unsigned int)dVerts.Length(); ++iVert)
	{
		if (m_pRegion->PointInRegion(dVerts[iVert], 0.0f))
		{
			return pAStar->GetAStarMap()->FaceLocaterToNodeID(face);
		}
	}

	return (unsigned int)-1;
}
