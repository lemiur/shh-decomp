// include: c:\slayer\PC
#include "XMLHeader.h"
#include "TNavMeshOccupier.h"
#include "StdDynArray.hpp"
#include "IObject.h"
#include "ICharacter.h"
#include "IInteractiveMesh.h"
#include "GO.h"
#include "StdRtti.h"
#include "StdTimer.h"
#include "SrcCore\GCore\AIDatabase.h"
#include "../AITools.h"
#include "AIBrain.h"
#include "../AIAStarNavMeshFace.h"
#include "AI.h"
#include "../../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "../../../Slayer/Tools/HavokTools/GNavMesh/nm_pathnode.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "../../GMesh/GMAttachment.h"
#include "StdMathLineSeg.h"
static int sUnblocktickbase = 0;
static int sRetesttickbase = 0;
struct TObjectOverlapCallbackData // FUNCTION: SHH 0x10332320 ??0TObjectOverlapCallbackData@@QAE@XZ
{
	IObject* pObj;
	TNavMeshOccupier* pOccupier;
	TVector ObjLoc;
	TBoundBox ObjBound;
	TVector corner[4];
	TPlane planes[4];
	float sideLenSq[4];
	TVector corner2[4];
	TVector AABEdge[4];
	TNMFaceLocater objOnFace;
	// Prepares the object's box for the overlap tests: its bottom corners, side planes and edge lengths.
	void Set(IObject* pObject, TNavMeshOccupier* pOccupier) // FUNCTION: SHH 0x103318c0
	{
		pObj = pObject;
		this->pOccupier = pOccupier;
		ObjLoc.Set(pObj->Mtx_GetPosition());
		pObj->Phys_GetAABB(ObjBound);
		corner[0] = TVector(ObjBound.m_vMin.x, ObjBound.m_vMin.y, ObjBound.m_vMin.z);
		corner[1] = TVector(ObjBound.m_vMin.x, ObjBound.m_vMin.y, ObjBound.m_vMax.z);
		corner[2] = TVector(ObjBound.m_vMax.x, ObjBound.m_vMin.y, ObjBound.m_vMax.z);
		corner[3] = TVector(ObjBound.m_vMax.x, ObjBound.m_vMin.y, ObjBound.m_vMin.z);
		planes[0] = TPlane(corner[1] - corner[0], corner[0]);
		planes[1] = TPlane(corner[2] - corner[1], corner[1]);
		planes[2] = TPlane(corner[3] - corner[2], corner[2]);
		planes[3] = TPlane(corner[0] - corner[3], corner[3]);
		for (unsigned int nPlane = 0; nPlane < 4; ++nPlane)
		{
			unsigned int nCorner1 = nPlane;
			unsigned int nCorner2 = (nPlane == 0) ? 3 : nPlane - 1;
			const TVector& corner1 = corner[nCorner1];
			corner2[nPlane].Set(corner[nCorner2]);
			AABEdge[nPlane].Set(corner1 - corner2[nPlane]);
			sideLenSq[nPlane] = AABEdge[nPlane].Length();
			sideLenSq[nPlane] *= sideLenSq[nPlane];
		}
		objOnFace.Set(0xff, 0xffff);
	}
};
// Flood fill callback that remembers the face the object's position lies on.
static void NavObjectOnFaceCallback(TAIAStarNodeNavMeshFace* pFaceNode, void* pData) // FUNCTION: SHH 0x1032d1e0 static NavObjectOnFaceCallback
{
	TObjectOverlapCallbackData* pCallbackdata = static_cast<TObjectOverlapCallbackData*>(pData);
	IObject* pObj = pCallbackdata->pObj;
	if (!pObj)
		return;
	TNavMesh* pNavmesh = TNavMesh::GetInstance();
	TNMArea* pArea = pNavmesh->GetArea(pFaceNode->m_FaceNode);
	float dist;
	if (pNavmesh->PointInFace(pFaceNode->m_FaceNode, pCallbackdata->ObjLoc, dist))
	{
		pCallbackdata->objOnFace = pFaceNode->m_FaceNode;
	}
}
// Flood fill callback that blocks a face for the object if its box covers part of it at a similar height.
static void NavFaceObjOverlapCallback(TAIAStarNodeNavMeshFace* pFaceNode, void* pData) // FUNCTION: SHH 0x1032d460 static NavFaceObjOverlapCallback
{
	TObjectOverlapCallbackData* pCallbackdata = static_cast<TObjectOverlapCallbackData*>(pData);
	IObject* pObj = pCallbackdata->pObj;
	if (!pObj)
		return;

	TNavMesh* pNavmesh = TNavMesh::GetInstance();
	TBoundBox ObjBound(pCallbackdata->ObjBound);
	TBoundBox FaceBound;
	pNavmesh->GetFaceBoundBox(pFaceNode->m_FaceNode, FaceBound);

	TNMFace* pFace = pNavmesh->GetFace(pFaceNode->m_FaceNode);
	TNMArea* pArea = pNavmesh->GetArea(pFaceNode->m_FaceNode);
	if (!pFace || !pArea)
		return;

	TVector vFaceCenter = FaceBound.GetCenter();
	float fObjectHeight = ObjBound.GetYLength();

	bool bIntersected = false;
	if (ObjBound.Contains2D_XZ(FaceBound, 0.0f))
	{
		bIntersected = true;
	}

	if (!bIntersected)
	{
		float sideLenSq[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
		static TArray<TVector> faceverts;
		faceverts.Reserve(3);
		faceverts.Clear();
		pNavmesh->GetUniqueFaceVerts(pFaceNode->m_FaceNode, faceverts);

		const TVector& vert1 = faceverts[0];
		const TVector& vert2 = faceverts[1];
		const TVector& vert3 = faceverts[2];
		TVector triedge1 = vert3 - vert2;
		TVector triedge2 = vert1 - vert2;
		TVector vSaveDir = triedge2 % triedge1;
		TPlane FacePlane;
		FacePlane.Set(vSaveDir.Normal(), vert1);

		TVector Corners[4];
		FacePlane.PointOnPlane(Corners[0], pCallbackdata->corner[0]);
		FacePlane.PointOnPlane(Corners[1], pCallbackdata->corner[1]);
		FacePlane.PointOnPlane(Corners[2], pCallbackdata->corner[2]);
		FacePlane.PointOnPlane(Corners[3], pCallbackdata->corner[3]);

		bool bSameSign = false;
		bool bCornerResults[4] = { true, true, true, true };
		for (unsigned int nVert = 0; nVert < 3; ++nVert)
		{
			const TVector& vert1 = faceverts[nVert];
			const TVector& vert2 = faceverts[nVert == 2 ? 0 : nVert + 1];
			TVector triedge = vert2 - vert1;
			for (unsigned int nCorner = 0; nCorner < 4; ++nCorner)
			{
				if (!bCornerResults[nCorner])
					continue;
				TVector toBoxPoint = Corners[nCorner] - vert1;
				TVector cross = toBoxPoint % triedge;
				if ((cross ^ vSaveDir) < 0.0f)
				{
					bCornerResults[nCorner] &= false;
				}
			}
			if (!bCornerResults[0] && !bCornerResults[1] && !bCornerResults[2] && !bCornerResults[3])
				break;
		}
		if (bCornerResults[0] || bCornerResults[1] || bCornerResults[2] || bCornerResults[3])
			bIntersected = true;

		if (!bIntersected)
		{
			for (unsigned int nVert = 0; nVert < 3; ++nVert)
			{
				const TVector& vert1 = faceverts[nVert];
				const TVector& vert2 = faceverts[nVert == 2 ? 0 : nVert + 1];
				for (unsigned int nPlane = 0; nPlane < 4; ++nPlane)
				{
					TVector edgeintersect;
					if (pCallbackdata->planes[nPlane].IntersectLineSegment(&edgeintersect, vert1, vert2))
					{
						TVector tointersect = edgeintersect - pCallbackdata->corner2[nPlane];
						float edgeIntersectDot = tointersect ^ pCallbackdata->AABEdge[nPlane];
						if (edgeIntersectDot >= 0.0f && edgeIntersectDot <= pCallbackdata->sideLenSq[nPlane])
						{
							bIntersected = true;
							break;
						}
					}
					else continue;
				}
				if (bIntersected)
					break;
			}
		}
	}

	if (bIntersected)
	{
		if ((pCallbackdata->ObjBound.m_vMin.y - vFaceCenter.y) > 96.0f || (vFaceCenter.y - pCallbackdata->ObjBound.m_vMax.y) > 12.0f)
		{
			bIntersected = false;
		}
	}

	if (bIntersected)
	{
		pNavmesh->BlockFace(pFaceNode->m_FaceNode, pObj->m_pNavMeshBlocker->GetBlockerID());
		pCallbackdata->pOccupier->m_BlockedFaces.Add(pFaceNode->m_FaceNode);
	}
}






















































































// Starts without a face or a blocker ID and with updates off. m_TickTimerUnBlock starts at a different value
// from object to object, but nothing reads that timer.
TNavMeshOccupier::TNavMeshOccupier() : // FUNCTION: SHH 0x1032ca40
	m_bNMUpdateOnce(false),
	m_bNMUpdateEveryTick(false),
	m_bManagedTick(false),
	m_bFloodFillBlocking(true),
	m_NM_NearestFace(),
	m_NM_NearestEdge(),
	m_NavFaceSearch(),
	m_AStarCallback_FaceBlocked(&m_NavFaceSearch),
	m_AStarCallback_AABBOverlap(&m_NavFaceSearch),
	m_TickTimerUnBlock(sUnblocktickbase == 30 ? (sUnblocktickbase = 0) : ++sUnblocktickbase),
	m_TickTimerReTest(-1),
	m_bDoUnBlocking(false),
	m_bForceUpdateIfMoving(false),
	m_bUseRigidBodyVel(true),
	m_fNodeShiftEdgeBuffer(20.0f),
	m_blockerID(-1),
	m_BlockedFaces()
{
}
// Drops the list of blocked faces without unblocking them on the navmesh.
TNavMeshOccupier::~TNavMeshOccupier() // FUNCTION: SHH 0x1032cc20
{
	m_BlockedFaces.Reset();
}
// Forgets the nearest face, the nearest edge and the blocked faces without unblocking them.
void TNavMeshOccupier::Reset() // FUNCTION: SHH 0x1032cc80
{
	m_NM_NearestFace = TNMFaceLocater();
	m_NM_NearestEdge = TNMEdgeLocater();
	m_BlockedFaces.Clear();
}
// Gets a blocker ID for the object from the navmesh and the node shift distance from the AI database.
void TNavMeshOccupier::RegisterObject(IObject* pObj) // FUNCTION: SHH 0x1032ccc0
{
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	if (pNavMesh)
	{
		m_blockerID = pNavMesh->RegisterBlocker(pObj);
	}

	TAIDB_ConstantsRecord* pRecord = TAIDatabaseMgr::GetInstance()->GetConstantsRecord();
	if (pRecord)
	{
		m_fNodeShiftEdgeBuffer = pRecord->fDynBlocking_NodeShiftBuffer;
	}
}
// Gives the blocker ID back to the navmesh, if there is one.
void TNavMeshOccupier::UnregisterBlocker() // FUNCTION: SHH 0x1032cd20
{
	if (m_blockerID == -1)
		return;

	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	if (pNavMesh)
	{
		pNavMesh->UnregisterBlocker(GetBlockerID());
	}

	m_blockerID = -1;
}
// Searches from the last nearest face for the one the object is on now; makes it invalid if none is found.
void TNavMeshOccupier::FindNearestFace(IObject* pObj) // FUNCTION: SHH 0x1032cd70
{
	if (!m_NM_NearestFace.IsValid())
		return;

	TObjectOverlapCallbackData callbackdata;
	callbackdata.Set(pObj, this);
	TNavMesh* pNavmesh = TNavMesh::GetInstance();
	static TArray<TVector> faceverts;
	faceverts.Clear();
	pNavmesh->GetFaceVerts(m_NM_NearestFace, faceverts);

	TVector edge1 = faceverts[0] - faceverts[1];
	TVector edge2 = faceverts[3] - faceverts[2];
	TVector facenorm = edge1 % edge2;
	facenorm.Normalize();
	edge2 = facenorm % edge1;

	TVector width = edge1.Normal();
	TVector depth = edge2.Normal();
	TBoundBox ExpandedObjBound(callbackdata.ObjBound);
	width *= 5.0f;
	depth *= 5.0f;
	TVector scale;
	scale = width + depth + facenorm;
	ExpandedObjBound.Scale(scale);

	m_AStarCallback_AABBOverlap.SetObjBound(ExpandedObjBound);
	m_NavFaceSearch.MapSetObject(pObj);
	m_NavFaceSearch.MapSetNeighborCallback(&m_AStarCallback_AABBOverlap);
	m_NavFaceSearch.MapSetCallback(NavObjectOnFaceCallback, &callbackdata);
	m_NavFaceSearch.FloodFill(m_NM_NearestFace, 0.0f);

	if (callbackdata.objOnFace.IsValid())
	{
		m_NM_NearestFace = callbackdata.objOnFace;
	}
	else
	{
		m_NM_NearestFace.Set(0xff, 0xffff);
	}
}
// Blocks the faces under the object's box, or only the nearest one without flood fill, if blocking is allowed.
void TNavMeshOccupier::BlockNavMesh(IObject* pObj) // FUNCTION: SHH 0x1032d250
{
	if (!m_NM_NearestFace.IsValid())
		return;
	if (pObj->m_bDisallowBlocking)
		return;

	TNavMesh* pNavmesh = TNavMesh::GetInstance();



	TTimerManager::PushTimer(__FILE__, __LINE__, "__Blocknavmesh");
	if (m_bFloodFillBlocking)
	{
		TObjectOverlapCallbackData callbackdata;
		callbackdata.Set(pObj, this);
		ResetBlockedFaces(pObj);
		m_AStarCallback_AABBOverlap.SetObjBound(callbackdata.ObjBound);
		m_NavFaceSearch.MapSetNeighborCallback(&m_AStarCallback_AABBOverlap);
		m_NavFaceSearch.MapSetCallback(NavFaceObjOverlapCallback, &callbackdata);
		m_NavFaceSearch.MapSetObject(pObj);
		m_NavFaceSearch.FloodFill(m_NM_NearestFace, 0.0f);
	}
	else
	{
		pNavmesh->BlockFace(m_NM_NearestFace, pObj->m_pNavMeshBlocker->GetBlockerID());
		ResetBlockedFaces(pObj);
		m_BlockedFaces.Add(m_NM_NearestFace);
	}
	ProcessBlockedNodes(pObj);




	TTimerManager::PopTimer(__FILE__, __LINE__);
}

// Marks the blocked faces and adjusts the path nodes on their edges, so that paths can still pass the object. A
// node that collides moves toward an end of its edge, or is closed if there is no room; two closed nodes close
// the face. If the object is an open door, nodes move into the opening and are never closed.
void TNavMeshOccupier::ProcessBlockedNodes(IObject* pObj) // FUNCTION: SHH 0x1032ddc0
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "ProcessBlockedNodes");
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	TCollision coll;
	bool bFoundValid = false;
	static TArray<unsigned int> dFacePathNodes;
	TArray<TNM_PathNode>& dPathNodes = TNMPathNodeManager::GetPathNodeList();
	static TArray<TNMEdge*> dUniqueEdges;
	dUniqueEdges.Clear();
	for (TNMFaceLocater* pFaceLoc = m_BlockedFaces.Begin(); pFaceLoc != m_BlockedFaces.End(); ++pFaceLoc)
	{
		TNMFaceLocater& faceLoc = *pFaceLoc;
		if (faceLoc.IsValid())
		{
		TNMArea* pArea = pNavMesh->GetArea(faceLoc);
		if (pArea)
		{
		unsigned short pEdgeIndices[3];
		pArea->GetFaceEdges(faceLoc.m_face, 0, pEdgeIndices);
		TNMFace* pFace = pArea->GetFace(faceLoc.m_face);
		dFacePathNodes.Clear();
		TNMPathNodeManager::GetPathNodeIdx(faceLoc, dFacePathNodes);
		unsigned int flags = pFace->GetFaceFlags();
		flags &= ~2;
		flags |= 1;
		pFace->SetBlockerStatusChangeTime(TAITools::GetElapsedTime());
		pFace->SetFaceFlags(flags);
		for (unsigned int iEdge = 0; iEdge < 3; ++iEdge)
		{
			unsigned short nEdgeIdx = pEdgeIndices[iEdge];
			TNMEdge& edge = pArea->m_EdgeList.At(nEdgeIdx);
			if (dUniqueEdges.Contains(&edge))
				continue;
			dUniqueEdges.Add(&edge);
			TNM_PathNode* pNode = 0;
			for (unsigned int iNode = 0; iNode < 3; ++iNode)
			{
				TNM_PathNode& node = dPathNodes[dFacePathNodes[iNode]];
				if (node.m_data.m_area == faceLoc.m_area && node.m_data.m_edge == nEdgeIdx)
				{
					pNode = &node;
					break;
				}
			}
			pNode->m_flags &= ~1;
			unsigned int nV1 = edge.m_nV[0];
			TVector& v1 = pArea->m_VertList.At(nV1);
			unsigned int nV2 = edge.m_nV[1];
			TVector& v2 = pArea->m_VertList.At(nV2);
			TVector vMidPoint;
			TVector vEdgeDir;
			vMidPoint = v1 + (v2 - v1) * 0.5f;
			bool bOpenDoor = false;
			IInteractiveMesh* pIMS = 0;
			if (pObj->managerFlags & 0x4000)
			{
				static TIDString idsStateOpenLeft = TIDStringLiteral("OpenLeft");
				static TIDString idsStateOpenRight = TIDStringLiteral("OpenRight");
				pIMS = rtti_cast<IInteractiveMesh>(pObj);
				if (pIMS && pIMS->m_pMeshAttachment)
				{
					if (pIMS->m_idsState == idsStateOpenLeft || pIMS->m_idsState == idsStateOpenRight)
					{
						bOpenDoor = true;
					}
				}
			}
			bool bCanBlock = true;
			IObject* pHitObj = 0;
			unsigned int collFlags = 0x18;
			if (bOpenDoor || TGO::TestCollision_LineTrace(coll, vMidPoint, vMidPoint + TVector(0.0f, 36.0f, 0.0f), m_fNodeShiftEdgeBuffer, collFlags, &pHitObj, 0))
			{
				bFoundValid = false;
				vEdgeDir = (v2 - v1).Normal();
				TVector vPoint1 = v1 + vEdgeDir * m_fNodeShiftEdgeBuffer;
				TVector vPoint2 = v2 + (-vEdgeDir) * m_fNodeShiftEdgeBuffer;
				TVector vPointAux = TVector::ZERO;
				if (bOpenDoor)
				{
					bCanBlock = false;
					TMatrix4 mIMSWorld = pIMS->m_pMeshAttachment->GetWorld();
					TVector vEdge1 = v1;
					TVector vEdge2 = v2;
					vEdge1.y = vEdge2.y = 0.0f;
					TVector vIMS1 = mIMSWorld.rl - mIMSWorld.rx * 500.0f;
					TVector vIMS2 = mIMSWorld.rl + mIMSWorld.rx * 500.0f;
					vIMS1.y = vIMS2.y = 0.0f;
					TLineSegment segEdge(vEdge1, vEdge2);
					TLineSegment segIMS(vIMS1, vIMS2);
					TVector vIntersectPos;
					if (segEdge.Intersect(segIMS, vIntersectPos))
					{
						vIntersectPos.y = v1.y;
						vPointAux = vIntersectPos;
					}
				}
				TVector vValidPos;
				if (vPointAux.IsNonZero() && !TGO::TestCollision_LineTrace(coll, vPointAux, vPointAux + TVector(0.0f, 36.0f, 0.0f), m_fNodeShiftEdgeBuffer * 0.5f, collFlags, &pHitObj, 0))
				{
					bFoundValid = true;
					vValidPos = vPointAux;
				}
				else if (!TGO::TestCollision_LineTrace(coll, vPoint1, vPoint1 + TVector(0.0f, 36.0f, 0.0f), m_fNodeShiftEdgeBuffer, collFlags, &pHitObj, 0))
				{
					bFoundValid = true;
					vValidPos = vPoint1;
				}
				else if (!TGO::TestCollision_LineTrace(coll, vPoint2, vPoint2 + TVector(0.0f, 36.0f, 0.0f), m_fNodeShiftEdgeBuffer, collFlags, &pHitObj, 0))
				{
					bFoundValid = true;
					vValidPos = vPoint2;
				}
				if (bFoundValid)
				{
					pNode->m_vLocation = vValidPos;
					pNode->m_flags |= 4;
				}
				else if (bCanBlock)
				{
					pNode->m_flags |= 1;
				}
			}
		}
		unsigned int nBlockedCount = 0;
		for (unsigned int iNode = 0; iNode < 3; ++iNode)
		{
			TNM_PathNode& node = dPathNodes[dFacePathNodes[iNode]];
			if (node.m_flags & 1)
				++nBlockedCount;
		}
		if (nBlockedCount >= 2)
		{
			flags = pFace->GetFaceFlags();
			flags |= 2;
			pFace->SetFaceFlags(flags);
		}
		}
		}
	}







































































	TTimerManager::PopTimer(__FILE__, __LINE__);
}

// Clears the blocked marks of the faces in m_BlockedFaces, reopens their path nodes and moves shifted nodes
// back to the middle of their edge. Empties the list, but leaves the object registered as a blocker of those
// faces.
void TNavMeshOccupier::ResetBlockedFaces(IObject* pObj) // FUNCTION: SHH 0x1032f4c0
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "ResetBlockedFaces");
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	TNMArea* pArea = 0;
	static TArray<unsigned int> dNodes;
	TArray<TNM_PathNode>& dPathNodes = TNMPathNodeManager::GetPathNodeList();
	for (TNMFaceLocater* pFaceLoc = m_BlockedFaces.Begin(); pFaceLoc != m_BlockedFaces.End(); ++pFaceLoc)
	{
		TNMFaceLocater& faceLoc = *pFaceLoc;
		pArea = pNavMesh->GetArea(faceLoc);
		TNMFace* pFace = pArea->GetFace(faceLoc.m_face);
		unsigned int flags = pFace->GetFaceFlags();
		flags &= ~1;
		flags &= ~2;
		pFace->SetBlockerStatusChangeTime(TAITools::GetElapsedTime());
		pFace->SetFaceFlags(flags);
		dNodes.Clear();
		TNMPathNodeManager::GetPathNodeIdx(faceLoc, dNodes);
		unsigned short pEdgeIndices[3];
		pArea->GetFaceEdges(faceLoc.m_face, 0, pEdgeIndices);
		for (unsigned int iEdge = 0; iEdge < 3; ++iEdge)
		{
			unsigned short nEdgeIdx = pEdgeIndices[iEdge];
			TNMEdge& edge = pArea->m_EdgeList.At(nEdgeIdx);
			unsigned int nV1 = edge.m_nV[0];
			TVector& v1 = pArea->m_VertList.At(nV1);
			unsigned int nV2 = edge.m_nV[1];
			TVector& v2 = pArea->m_VertList.At(nV2);
			for (unsigned int iNode = 0; iNode < 3; ++iNode)
			{
				TNM_PathNode& node = dPathNodes[dNodes[iNode]];
				node.m_flags &= ~1;
				if ((node.m_flags & 4) > 0 && node.m_data.m_area == faceLoc.m_area && node.m_data.m_edge == nEdgeIdx)
				{
					node.m_vLocation = v1 + (v2 - v1) * 0.5f;
					node.m_flags &= ~4;
					break;
				}
			}
		}
	}
	m_BlockedFaces.Clear();















	TTimerManager::PopTimer(__FILE__, __LINE__);
}

// Ends the object's blocking of its faces and restores their path nodes. Does nothing without a nearest face.
void TNavMeshOccupier::UnBlockNavMesh(IObject* pObj) // FUNCTION: SHH 0x1032fa90
{
	if (!m_NM_NearestFace.IsValid())
		return;

	TTimerManager::PushTimer(__FILE__, __LINE__, "__UnBlocknavmesh");
	TNavMesh* pNavMesh = TNavMesh::GetInstance();

	for (unsigned int i = 0; i < (unsigned int)m_BlockedFaces.Length(); ++i)
	{
		pNavMesh->UnBlockFace(m_BlockedFaces.At(i), pObj->m_pNavMeshBlocker->GetBlockerID());
	}

	ResetBlockedFaces(pObj);


	TTimerManager::PopTimer(__FILE__, __LINE__);
}
// Looks up the navmesh face nearest to the object, without changing what it blocks.
void TNavMeshOccupier::UpdateCurrentFace(IObject* pObj) // FUNCTION: SHH 0x1032fb70
{
	m_NM_NearestFace.Set(-1, -1);
	TNavMesh* pNavMesh = TNavMesh::GetInstance();

	TVector vPos;
	GetObjectPosition(pObj, vPos);
	vPos += pObj->Mtx_GetWorld().ry * 1.0f;

	float dist;

	TTimerManager::PushTimer(__FILE__, __LINE__, "_Blocker_NearestFace3");
	pNavMesh->GetNearestFace(vPos, m_NM_NearestFace, dist, TVector::UNITY, false);
	TTimerManager::PopTimer(__FILE__, __LINE__);
}

// Gets the object's position; for non-characters with physics, the middle of the box at the object's height.
void TNavMeshOccupier::GetObjectPosition(IObject* pObj, TVector& vPos) // FUNCTION: SHH 0x1032fc30
{
	TBoundBox ObjBound;
	if (!(pObj->managerFlags & MANAGERFLAG_UNK100) && pObj->Phys_GetAABB(ObjBound))
	{
		vPos = ObjBound.GetCenter();
		vPos.y = pObj->Mtx_GetPosition().y;
	}
	else
	{
		vPos = pObj->Mtx_GetPosition();
	}
}

// Keeps the blocked faces in step with the object. They are renewed when the object leaves its face, when its
// AI drops its path, and every few ticks while it moves. A ghosted object blocks nothing, nor does one more
// than 80 units above or below its nearest face or, if it is beside the navmesh, over about 9 from the center
// of that face. Updates stop for an object that finds no face, except for characters.
void TNavMeshOccupier::UpdateNavmesh(IObject* pObj) // FUNCTION: SHH 0x1032fcd0
{
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	if (!pNavMesh)
		return;
	TTimerManager::PushTimer(__FILE__, __LINE__, "__TIckInternal");
	float dist = 0.0f;
	TVector pos;
	GetObjectPosition(pObj, pos);
	bool bDoBlock = false;
	if (!m_NM_NearestFace.IsValid())
	{
		TNMFaceLocater newFace;





		TTimerManager::PushTimer(__FILE__, __LINE__, "_Blocker_NearestFace1");
		pNavMesh->GetNearestFace(pos, newFace, dist, TVector::UNITY, false);
		TTimerManager::PopTimer(__FILE__, __LINE__);
		if (newFace.IsValid() && MAbs(dist) > 80.0)
		{
			m_NM_NearestFace = newFace;
			if (MAbs(dist) <= 80.0)
				bDoBlock = true;
		}
		else if (newFace.IsValid())
		{
			m_NM_NearestFace = newFace;
			bDoBlock = true;
		}
		else
		{
			if (TGO::GetPlayer()->GetID() != pObj->GetID())
			{
				if ((pObj->managerFlags & MANAGERFLAG_UNK100) > 0)
				{









					TTimerManager::PopTimer(__FILE__, __LINE__);
					return;
				}
				m_bNMUpdateEveryTick = false;
				m_bNMUpdateOnce = false;
			}
		}
	}
	else
	{
		TNMArea* pArea = pNavMesh->GetArea(m_NM_NearestFace);
		if (pArea)
		{
			bool bForceUpdate = false;
			if (IsMoving(pObj))
			{
				if (m_TickTimerReTest < 0)
				{
					m_TickTimerReTest = (sRetesttickbase == 4 ? (sRetesttickbase = 0) : ++sRetesttickbase);
				}
				m_TickTimerUnBlock = 30;
			}
			if (m_TickTimerReTest == 0)
			{
				bForceUpdate = true;
				m_TickTimerReTest = -1;
			}
			if (m_TickTimerReTest >= 0)
			{
				--m_TickTimerReTest;
			}
			if (pObj->managerFlags & MANAGERFLAG_UNK100)
			{
				ICharacter* pChar = static_cast<ICharacter*>(pObj);
				if (pChar->IsAIControlled() && pChar->GetAI()->GetBrain()->Get_InvalidatePath())
				{
					bForceUpdate = true;
				}
			}
			if (bForceUpdate || !pArea->PointInFace(pos, m_NM_NearestFace.GetFaceIndex(), dist))
			{
				UnBlockNavMesh(pObj);
				m_TickTimerUnBlock = 30;


				TTimerManager::PushTimer(__FILE__, __LINE__, "_Blocker_NearestFace2");
				pNavMesh->GetNearestFace(pos, m_NM_NearestFace, dist, TVector::UNITY, false);
				TTimerManager::PopTimer(__FILE__, __LINE__);
				if (m_NM_NearestFace.IsValid() && MAbs(dist) <= 80.0)
				{
					bDoBlock = true;
				}
			}
		}
	}
	if (bDoBlock && !pObj->Ghosted())
	{
		BlockNavMesh(pObj);
	}
	--m_TickTimerUnBlock;








	TTimerManager::PopTimer(__FILE__, __LINE__);
}

// Updates the blocking each tick, unless the owner calls ManagedTick() itself or there is no navmesh.
void TNavMeshOccupier::Tick(IObject* pObj) // FUNCTION: SHH 0x10330210
{
	if (m_bManagedTick)
		return;
	if (!TNavMesh::GetInstance())
		return;

	ManagedTick(pObj);
}
// Updates the blocking if a single update was requested, updates are on, or the object is ghosted.
void TNavMeshOccupier::ManagedTick(IObject* pObj) // FUNCTION: SHH 0x10330250
{
	if (m_bNMUpdateOnce)
	{
		m_bNMUpdateOnce = false;
		UpdateNavmesh(pObj);
	}
	else if (m_bNMUpdateEveryTick || pObj->Ghosted())
	{
		UpdateNavmesh(pObj);
	}
}

// Returns the total mass of the object's rigid bodies. Returns FLT_MAX for objects that count as immovable:
// those without physics or mass, interactive meshes and pickups.
float TNavMeshOccupier::GetObjectMass(IObject* pObj) // FUNCTION: SHH 0x103302b0
{
	ASSERT(pObj);
	if (!pObj || !pObj->m_physicsRep)
		return FLT_MAX;

	if ((pObj->managerFlags & 0x4000) > 0)
		return FLT_MAX;

	float fMass = 0.0f;
	const TArray<physics::TRigidBody*>& dBodies = pObj->m_physicsRep->GetRigidBodies();
	for (unsigned int i = 0; i < (unsigned int)dBodies.Length(); ++i)
	{
		physics::TRigidBody* pBody = dBodies.At(i);
		if (pBody && pBody->GetRigidBody())
		{
			fMass += MMax(pBody->GetMass(), pBody->GetProps().m_data.m_mass);
		}
	}

	if (fMass == 0.0f)
		return FLT_MAX;

	return fMass;
}












// Returns true if the object moves or, when rigid body velocities are used, if one of its bodies moves or
// turns. Without physics such an object counts as standing still.
bool TNavMeshOccupier::IsMoving(IObject* pObj) // FUNCTION: SHH 0x10330410
{
	ASSERT(pObj);
	if (!m_bUseRigidBodyVel)
	{
		return pObj->GetVelocity().LengthSquared() > 0.1f;
	}

	if (!pObj || !pObj->m_physicsRep)
		return false;

	const TArray<physics::TRigidBody*>& dBodies = pObj->m_physicsRep->GetRigidBodies();
	for (unsigned int i = 0; i < (unsigned int)dBodies.Length(); ++i)
	{
		physics::TRigidBody* pBody = dBodies.At(i);
		if (pBody)
		{
			if (pBody->GetLinearVelocity().LengthSquared() > 0.1f || pBody->GetAngularVelocity().LengthSquared() > 0.1f)
				return true;
		}
	}
	return false;
}














// FUNCTION: SHH 0x10331420 ?ValidateStartNode@TAIAStarGetNeighborCallback@@UAE_NPAUTAIAStarNodeBase@@@Z
// FUNCTION: SHH 0x10331440 ?GetHeuristicDistance@TFaceNode_FloodFill_FaceAABBToObjectAABB_Overlap@@UAEMPAUTAIAStarNodeBase@@@Z
// FUNCTION: SHH 0x10331460 ?IsSearchFinished@TFaceNode_FloodFill_FaceAABBToObjectAABB_Overlap@@UAE_NPAUTAIAStarNodeBase@@@Z
// FUNCTION: SHH 0x10331480 ?GetHeuristicDistance@TFaceNode_FloodFill_FaceBlockedByObject@@UAEMPAUTAIAStarNodeBase@@@Z
// FUNCTION: SHH 0x103314a0 ?IsSearchFinished@TFaceNode_FloodFill_FaceBlockedByObject@@UAE_NPAUTAIAStarNodeBase@@@Z

struct TNMEdge;

// FUNCTION: SHH 0x10332930 ??0?$TArray@UTNMFaceLocater@@@@QAE@XZ
// FUNCTION: SHH 0x103329b0 ??1?$TArray@UTNMFaceLocater@@@@UAE@XZ
// FUNCTION: SHH 0x10332ac0 ?Clear@?$TArray@UTNMFaceLocater@@@@QAEXXZ
// FUNCTION: SHH 0x10332b60 ?Reset@?$TArray@UTNMFaceLocater@@@@QAEXXZ
// FUNCTION: SHH 0x10332c30 ?OnHeapSwitch@?$TArray@UTNMFaceLocater@@@@UAEXXZ
// FUNCTION: SHH 0x10332c70 ?OnHeapReset@?$TArray@UTNMFaceLocater@@@@UAEXXZ
// FUNCTION: SHH 0x10332d50 ?Add@?$TArray@UTNMFaceLocater@@@@QAEHABUTNMFaceLocater@@@Z
// FUNCTION: SHH 0x10332ea0 ??1?$TArray@PAUTNMEdge@@@@UAE@XZ
// FUNCTION: SHH 0x10332f90 ?Clear@?$TArray@PAUTNMEdge@@@@QAEXXZ
// FUNCTION: SHH 0x10333010 ?OnHeapSwitch@?$TArray@PAUTNMEdge@@@@UAEXXZ
// FUNCTION: SHH 0x10333050 ?OnHeapReset@?$TArray@PAUTNMEdge@@@@UAEXXZ
// FUNCTION: SHH 0x10333110 ?Add@?$TArray@PAUTNMEdge@@@@QAEHABQAUTNMEdge@@@Z
// FUNCTION: SHH 0x10333270 ?Contains@?$TArray@PAUTNMEdge@@@@QBE_NABQAUTNMEdge@@@Z
// FUNCTION: SHH 0x10333340 ??_E?$TArray@UTNMFaceLocater@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10333380 ??_E?$TArray@PAUTNMEdge@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103333c0 ?At@?$TArray@UTNMFaceLocater@@@@QAEAAUTNMFaceLocater@@H@Z
// FUNCTION: SHH 0x103334b0 ?Expand@?$TArray@UTNMFaceLocater@@@@AAEXH@Z
// FUNCTION: SHH 0x10333550 ?MoveToNewBuffer@?$TArray@UTNMFaceLocater@@@@AAEXXZ
// FUNCTION: SHH 0x10333620 ?Expand@?$TArray@PAUTNMEdge@@@@AAEXH@Z
// FUNCTION: SHH 0x103336c0 ?MoveToNewBuffer@?$TArray@PAUTNMEdge@@@@AAEXXZ
// FUNCTION: SHH 0x10333770 ?SetAllocLength@?$TArray@UTNMFaceLocater@@@@QAEXH@Z
// FUNCTION: SHH 0x10333990 ?Allocate@?$TArray@UTNMFaceLocater@@@@CAPAUTNMFaceLocater@@H@Z
// FUNCTION: SHH 0x103339e0 ?SetAllocLength@?$TArray@PAUTNMEdge@@@@QAEXH@Z
// FUNCTION: SHH 0x10333b90 ?Allocate@?$TArray@PAUTNMEdge@@@@CAPAPAUTNMEdge@@H@Z
// FUNCTION: SHH 0x10333be0 ?Erase@?$TArray@UTNMFaceLocater@@@@QAEXPAUTNMFaceLocater@@0@Z
// FUNCTION: SHH 0x10333ce0 ?Erase@?$TArray@PAUTNMEdge@@@@QAEXPAPAUTNMEdge@@0@Z


























// FUNCTION: SHH 0x103332d0 ??$rtti_cast@UIInteractiveMesh@@@@YAPAUIInteractiveMesh@@PAUTRTTI@@@Z










