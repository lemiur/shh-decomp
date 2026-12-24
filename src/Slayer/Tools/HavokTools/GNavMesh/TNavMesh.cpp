#include "tnavmesh.h"
#include "nm_pathnode.h"
#include "../SurfaceOptions.h"
#include "../EdgeOptions.h"
#include "StdDynArray.hpp"
#include "StdFile.h"
#include "StdSimple.h"
#include "StdMathLineSeg.h"
#include "./PC/StdMathMatrix_pc.hpp"
#include <float.h>

// GLOBAL: SHH 0x11aa5050
TNavMesh* TNavMesh::s_navmesh;
// Returns the area with this index, or 0 when there is none.
TNMArea* TNavMesh::GetArea(unsigned char areaidx) // FUNCTION: SHH 0x108a65d0
{
	return areaidx < m_AreaList.Length() && areaidx != static_cast<unsigned char>(-1) ? &m_AreaList.At(areaidx) : 0;
}
// Returns the area that a face belongs to, or 0 when there is none.
TNMArea* TNavMesh::GetArea(const TNMFaceLocater& areaface) // FUNCTION: SHH 0x108a6620
{
	return GetArea(areaface.GetAreaIndex());
}


// Returns the area that an edge belongs to, or 0 when there is none.
TNMArea* TNavMesh::GetArea(const TNMEdgeLocater& areaedge) // FUNCTION: SHH 0x108a6650
{
	return GetArea(areaedge.GetAreaIndex());
}


// Returns the face that a locater refers to, or 0 when the locater is invalid or its area does not exist.
TNMFace* TNavMesh::GetFace(const TNMFaceLocater& areaface) // FUNCTION: SHH 0x108a6680
{
	if (!areaface.IsValid())
		return 0;
	TNMArea* pArea = GetArea(areaface);
	if (pArea)
		return pArea->GetFace(areaface.GetFaceIndex());
	return 0;
}

// Returns the settings of a face, such as its flags, or 0 when it has none or the locater is invalid.
TNMFaceAtr* TNavMesh::GetFaceAttribute(const TNMFaceLocater& areaface) // FUNCTION: SHH 0x108a6720
{
	if (!areaface.IsValid())
		return 0;
	TNMArea* pArea = GetArea(areaface);
	return pArea->GetFaceAttribute(areaface.GetFaceIndex());
}

// Appends both ends of each of the face's edges: six positions, so every corner comes up twice.
void TNavMesh::GetFaceVerts(const TNMFaceLocater& areaface, TArray<TVector>& dVerts) // FUNCTION: SHH 0x108a6790
{
	if (!areaface.IsValid())
		return;
	TNMEdge* pEdge[TNMFace::EDGE_COUNT];
	TNMFace* pFace = GetFace(areaface);
	TNMArea* pArea = GetArea(areaface);
	pEdge[0] = pArea->GetEdge(pFace->GetEdgeIdx(0));
	pEdge[1] = pArea->GetEdge(pFace->GetEdgeIdx(1));
	pEdge[2] = pArea->GetEdge(pFace->GetEdgeIdx(2));
	for (unsigned int i = 0; i < TNMFace::EDGE_COUNT; ++i)
	{
		dVerts.Add(pArea->m_VertList[pEdge[i]->m_nV[0]]);
		dVerts.Add(pArea->m_VertList[pEdge[i]->m_nV[1]]);
	}
}

// Appends the positions of the face's three corners. The locater must be valid.
void TNavMesh::GetUniqueFaceVerts(const TNMFaceLocater& areaface, TArray<TVector>& dVerts) // FUNCTION: SHH 0x108a69d0
{
	unsigned int vertidxs[TNMFace::EDGE_COUNT];
	GetUniqueFaceVerts(areaface, vertidxs);
	TNMArea* pArea = GetArea(areaface);
	dVerts.Add(pArea->m_VertList[vertidxs[0]]);
	dVerts.Add(pArea->m_VertList[vertidxs[1]]);
	dVerts.Add(pArea->m_VertList[vertidxs[2]]);
}



// Returns the vertex indexes of the face's three corners in pVerts, which stays unchanged for an invalid
// locater.
void TNavMesh::GetUniqueFaceVerts(const TNMFaceLocater& areaface, unsigned int* pVerts) // FUNCTION: SHH 0x108a6a70
{
	if (!areaface.IsValid())
		return;
	TNMFace* pFace = GetFace(areaface); // NOTE: The retail function retrieves the face without using it.
	TNMArea* pArea = GetArea(areaface);
	pArea->GetUniqueFaceVerts(areaface.GetFaceIndex(), pVerts);
}


// Returns true when any object blocks the face. An invalid locater counts as blocked.
bool TNavMesh::IsFaceBlocked(const TNMFaceLocater& areaface) // FUNCTION: SHH 0x108a6af0
{
	if (!areaface.IsValid())
		return true;
	TNMFaceBlockerList* pBlockerList = GetFace(areaface)->GetBlockerList();
	if (pBlockerList)
		return pBlockerList->IsBlocked();
	return false;
}


// Returns true when this particular object blocks the face, and also when the locater is invalid.
bool TNavMesh::IsBlocker(const TNMFaceLocater& areaface, unsigned int objid) // FUNCTION: SHH 0x108a6b60
{
	if (!areaface.IsValid())
		return true;
	TNMFaceBlockerList* pBlockerList = GetFace(areaface)->GetBlockerList();
	if (pBlockerList)
		return pBlockerList->IsBlocker(objid);
	return false;
}


// Returns the i-th object that blocks the face, or 0 when there are fewer.
IObject* TNavMesh::GetBlocker(const TNMFaceLocater& areaface, unsigned char i) // FUNCTION: SHH 0x108a6be0
{
	if (!areaface.IsValid())
		return 0;
	TNMFaceBlockerList* pBlockerList = GetFace(areaface)->GetBlockerList();
	if (pBlockerList)
		return s_BlockerMgr.GetIObject(pBlockerList->GetBlocker(i));
	return 0;
}


// Marks the face as blocked by an object, which lasts until UnBlockFace() is called with the same ID.
void TNavMesh::BlockFace(const TNMFaceLocater& areaface, unsigned int objid) // FUNCTION: SHH 0x108a6c60
{
	if (!areaface.IsValid())
		return;
	TNMFaceBlockerList* pBlockerList = GetFace(areaface)->GetBlockerList();
	if (pBlockerList)
		pBlockerList->AddBlocker(objid);
}


// Ends the blocking of a face by one object. The face stays blocked while other objects block it.
void TNavMesh::UnBlockFace(const TNMFaceLocater& areaface, unsigned int objid) // FUNCTION: SHH 0x108a6cd0
{
	if (!areaface.IsValid())
		return;
	TNMFaceBlockerList* pBlockerList = GetFace(areaface)->GetBlockerList();
	if (pBlockerList)
		pBlockerList->ClearBlocker(objid);
}



// Returns the bounding box of a face. boundbox stays unchanged for an invalid locater.
void TNavMesh::GetFaceBoundBox(const TNMFaceLocater& areaface, TBoundBox& boundbox) // FUNCTION: SHH 0x108a6d40
{
	if (!areaface.IsValid())
		return;
	TNMArea* pArea = GetArea(areaface);
	pArea->GetFaceBoundBox(areaface.GetFaceIndex(), boundbox);
}

// Returns the middle of a face. center stays unchanged for an invalid locater.
void TNavMesh::GetFaceCenter(const TNMFaceLocater& areaface, TVector& center) // FUNCTION: SHH 0x108a6db0
{
	if (!areaface.IsValid())
		return;
	TNMArea* pArea = GetArea(areaface);
	pArea->GetFaceCenter(areaface.GetFaceIndex(), center);
}

// Returns how many neighbors a face has across its three edges. The locater must be valid.
unsigned char TNavMesh::GetNumConnectedFaces(const TNMFaceLocater& areaface) // FUNCTION: SHH 0x108a6e20
{
	unsigned char numConnectedFaces;
	TNMFace* pFace = GetFace(areaface);
	TNMArea* pArea = GetArea(areaface);
	numConnectedFaces = 0;
	for (unsigned char i = 0; i < TNMFace::EDGE_COUNT; ++i)
	{
		unsigned short edgeidx = pFace->GetEdgeIdx(i);
		TNMEdge* pEdge = pArea->GetEdge(edgeidx);
		TNMFaceLocater areafacecnx = pEdge->GetAreaFace1();
		if (areafacecnx.IsValid() && areafacecnx != areaface)
			++numConnectedFaces;
		areafacecnx = pEdge->GetAreaFace2();
		if (areafacecnx.IsValid() && areafacecnx != areaface)
			++numConnectedFaces;
	}
	return numConnectedFaces;
}





// Appends the neighbors of a face across its three edges. The locater must be valid.
void TNavMesh::GetConnectedFaces(const TNMFaceLocater& areaface, TArray<TNMFaceLocater>& dFaceList) // FUNCTION: SHH 0x108a6fc0
{
	TNMFace* pFace = GetFace(areaface);
	TNMArea* pArea = GetArea(areaface);
	for (unsigned char i = 0; i < TNMFace::EDGE_COUNT; ++i)
	{
		unsigned short edgeidx = pFace->GetEdgeIdx(i);
		TNMEdge* pEdge = pArea->GetEdge(edgeidx);
		TNMFaceLocater areafacecnx = pEdge->GetAreaFace1();
		if (areafacecnx.IsValid() && areafacecnx != areaface)
			dFaceList.Add(areafacecnx);
		areafacecnx = pEdge->GetAreaFace2();
		if (areafacecnx.IsValid() && areafacecnx != areaface)
			dFaceList.Add(areafacecnx);
	}
}





// Finds the neighbor of a face across one of its edges (0 to 2). The result stays unchanged when there is no
// neighbor.
void TNavMesh::GetConnectedFace(const TNMFaceLocater& areaface, unsigned char iFaceEdge, TNMFaceLocater& face) // FUNCTION: SHH 0x108a7160
{
	TNMFace* pFace = GetFace(areaface);
	TNMArea* pArea = GetArea(areaface);
	if (iFaceEdge < TNMFace::EDGE_COUNT)
	{
		unsigned short edgeidx = pFace->GetEdgeIdx(iFaceEdge);
		TNMEdge* pEdge = pArea->GetEdge(edgeidx);
		TNMFaceLocater areafacecnx = pEdge->GetAreaFace1();
		if (areafacecnx.IsValid() && areafacecnx != areaface)
			face = areafacecnx;
		areafacecnx = pEdge->GetAreaFace2();
		if (areafacecnx.IsValid() && areafacecnx != areaface)
			face = areafacecnx;
	}
}





// Returns true when the point lies above or below the face; TNMArea::PointInFace() explains dist. For an
// invalid locater it returns false and leaves dist unchanged.
bool TNavMesh::PointInFace(const TNMFaceLocater& areaface, const TVector& point, float& dist) // FUNCTION: SHH 0x108a72e0
{
	if (!areaface.IsValid())
		return false;
	TNMArea* pArea = GetArea(areaface);
	return pArea->PointInFace(point, areaface.GetFaceIndex(), dist);
}

// Returns the edge that a locater refers to, or 0 when the locater is invalid or its area does not exist.
TNMEdge* TNavMesh::GetEdge(const TNMEdgeLocater& areaedge) // FUNCTION: SHH 0x108a7360
{
	if (!areaedge.IsValid())
		return 0;
	TNMArea* pArea = GetArea(areaedge);
	if (pArea)
		return pArea->GetEdge(areaedge.GetEdgeIndex());
	return 0;
}

// Returns the settings of an edge, such as its path cost, or 0 when it has none.
TNMEdgeAtr* TNavMesh::GetEdgeAttribute(const TNMEdgeLocater& areaedge) // FUNCTION: SHH 0x108a7400
{
	if (!areaedge.IsValid())
		return 0;
	TNMArea* pArea = GetArea(areaedge);
	if (pArea != 0)
		return pArea->GetEdgeAttribute(areaedge.GetEdgeIndex());
	return 0;
}

// Always returns false: edges can't be blocked, only faces.
bool TNavMesh::IsEdgeBlocked(const TNMEdgeLocater& areaedge) // FUNCTION: SHH 0x108a7480
{
	return false;
}



// Loads a nav mesh into the one shared instance and generates its path nodes. If the instance already exists,
// the loaded areas are added to it.
void* TNavMesh::Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x108a7490
{
	Mem_PushCategory("NavMesh", MEMORYGROUP_LEVEL_DESIGN);
	if (!s_navmesh)
		s_navmesh = new TNavMesh;
	m_PathNodeMgr.CleanupList();
	LoadFromArchive(archive);
	if (!m_PathNodeMgr.AlreadyGeneratedList())
		m_PathNodeMgr.GeneratePathNodeList();
	Mem_PopCategory("NavMesh");
	return s_navmesh;
}











// Does nothing. After Resource_Load(), the caller still has to run CacheBounds() and LinkNavAreas().
void TNavMesh::Resource_Init(void* pData) // FUNCTION: SHH 0x108a7560
{
	TNavMesh* pNavMesh = GetInstance(); // NOTE: Resource initialization only reads the singleton in retail.
}


// Deletes the given nav mesh and forgets the shared instance.
void TNavMesh::Resource_Unload(void* pData) // FUNCTION: SHH 0x108a7570
{
	TNavMesh* pNavMesh = static_cast<TNavMesh*>(pData);
	if (pNavMesh)
		delete pNavMesh;
	s_navmesh = 0;
}






// Creates an empty nav mesh as the shared instance. An older one is not deleted.
TNavMesh* TNavMesh::New() // FUNCTION: SHH 0x108a75e0
{
	s_navmesh = new TNavMesh;
	return s_navmesh;
}


// Deletes the shared nav mesh, if there is one.
void TNavMesh::Delete() // FUNCTION: SHH 0x108a7660
{
	if (s_navmesh)
		delete s_navmesh;
	s_navmesh = 0;
}

namespace
{
#define edgeTolerance 0.010000001f
	const unsigned int NAVM_FLAG_NAMES_VERSION = 0x000b0007;
}
bool TNavMesh::EdgesMatch(TVector& Va1, TVector& Va2, TVector& Vb1, TVector& Vb2) // FUNCTION: SHH 0x108a76c0
{
	if ((Va1.Compare(Vb1, edgeTolerance) && Va2.Compare(Vb2, edgeTolerance))
		|| (Va1.Compare(Vb2, edgeTolerance) && Va2.Compare(Vb1, edgeTolerance)))
		return true;
	return false;
}





// Connects the areas to each other. Where border edges of two areas lie in the same place, within about 0.01
// units, each edge gets the face on the other side as its second face.
void TNavMesh::LinkNavAreas() // FUNCTION: SHH 0x108a7750
{
	for (unsigned char AreaA = 0; AreaA < m_AreaList.Length(); ++AreaA)
	{
		for (unsigned short EdgeA = 0; EdgeA < m_AreaList[AreaA].m_EdgeList.Length(); ++EdgeA)
		{
			if (m_AreaList[AreaA].m_EdgeList[EdgeA].m_areaface[1].GetFaceIndex() != TNMEdge::INVALID_INDEX)
				continue;
			for (unsigned char AreaB = AreaA + 1; AreaB < m_AreaList.Length(); ++AreaB)
			{
				for (unsigned short EdgeB = 0; EdgeB < m_AreaList[AreaB].m_EdgeList.Length(); ++EdgeB)
				{
					if (m_AreaList[AreaB].m_EdgeList[EdgeB].m_areaface[1].GetFaceIndex() != TNMEdge::INVALID_INDEX)
						continue;
					unsigned int VertIdxA1 = m_AreaList[AreaA].m_EdgeList[EdgeA].m_nV[0];
					unsigned int VertIdxA2 = m_AreaList[AreaA].m_EdgeList[EdgeA].m_nV[1];
					unsigned int VertIdxB1 = m_AreaList[AreaB].m_EdgeList[EdgeB].m_nV[0];
					unsigned int VertIdxB2 = m_AreaList[AreaB].m_EdgeList[EdgeB].m_nV[1];
					TVector& Va1 = m_AreaList[AreaA].m_VertList[VertIdxA1];
					TVector& Va2 = m_AreaList[AreaA].m_VertList[VertIdxA2];
					TVector& Vb1 = m_AreaList[AreaB].m_VertList[VertIdxB1];
					TVector& Vb2 = m_AreaList[AreaB].m_VertList[VertIdxB2];
					if (EdgesMatch(Va1, Va2, Vb1, Vb2))
					{
						m_AreaList[AreaA].m_EdgeList[EdgeA].m_areaface[1].SetAreaIndex(AreaB);
						m_AreaList[AreaA].m_EdgeList[EdgeA].m_areaface[1].SetFaceIndex(m_AreaList[AreaB].m_EdgeList[EdgeB].m_areaface[0].GetFaceIndex());
						m_AreaList[AreaB].m_EdgeList[EdgeB].m_areaface[1].SetAreaIndex(AreaA);
						m_AreaList[AreaB].m_EdgeList[EdgeB].m_areaface[1].SetFaceIndex(m_AreaList[AreaA].m_EdgeList[EdgeA].m_areaface[0].GetFaceIndex());
					}
				}
			}
		}
	}
}












// Merges equal face and edge attributes in every area.
void TNavMesh::CondenseAttributes() // FUNCTION: SHH 0x108a7c10
{
	CondenseFaceAttributes();
	CondenseEdgeAttributes();
}


// Lets faces with equal attributes share one entry. Areas that do not have exactly one attribute for each face
// are left alone.
void TNavMesh::CondenseFaceAttributes() // FUNCTION: SHH 0x108a7c30
{
	for (unsigned char areaidx = 0; areaidx < m_AreaList.Length(); ++areaidx)
	{
		if (m_AreaList[areaidx].m_FaceAtrList.Length() != m_AreaList[areaidx].m_FaceList.Length())
			continue;
		TArray<TNMFaceAtr> uniqueFaceAtrList;
		TArray<unsigned short> uniqueFaceAtrMap;
		for (unsigned short i = 0; i < m_AreaList[areaidx].m_FaceAtrList.Length(); ++i)
		{
			TNMFaceAtr atr = m_AreaList[areaidx].m_FaceAtrList[i];
			unsigned short index = TNMEdge::INVALID_INDEX;
			for (unsigned short j = 0; j < uniqueFaceAtrList.Length(); ++j)
			{
				if (uniqueFaceAtrList[j] == atr)
				{
					index = j;
					break;
				}
			}
			// Retail compares the promoted unsigned index against signed -1.
			if (index == -1)
				uniqueFaceAtrMap.Add(static_cast<unsigned short>(uniqueFaceAtrList.Add(atr)));
			else
				uniqueFaceAtrMap.Add(index);
		}
		for (unsigned short i = 0; i < m_AreaList[areaidx].m_FaceList.Length(); ++i)
			m_AreaList[areaidx].m_FaceList[i].SetAtrIdx(uniqueFaceAtrMap[i]);
		m_AreaList[areaidx].m_FaceAtrList.Clear();
		m_AreaList[areaidx].m_FaceAtrList = uniqueFaceAtrList;
	}
}








// Lets edges with equal attributes share one entry. Areas that do not have exactly one attribute for each edge
// are left alone.
void TNavMesh::CondenseEdgeAttributes() // FUNCTION: SHH 0x108a8050
{
	for (unsigned char areaidx = 0; areaidx < m_AreaList.Length(); ++areaidx)
	{
		if (m_AreaList[areaidx].m_EdgeAtrList.Length() != m_AreaList[areaidx].m_EdgeList.Length())
			continue;
		TArray<TNMEdgeAtr> uniqueEdgeAtrList;
		TArray<unsigned short> uniqueEdgeAtrMap;
		for (unsigned short i = 0; i < m_AreaList[areaidx].m_EdgeAtrList.Length(); ++i)
		{
			TNMEdgeAtr atr = m_AreaList[areaidx].m_EdgeAtrList[i];
			unsigned short index = TNMEdge::INVALID_INDEX;
			for (unsigned short j = 0; j < uniqueEdgeAtrList.Length(); ++j)
			{
				if (uniqueEdgeAtrList[j] == atr)
				{
					index = j;
					break;
				}
			}
			// Retail compares the promoted unsigned index against signed -1.
			if (index == -1)
				uniqueEdgeAtrMap.Add(static_cast<unsigned short>(uniqueEdgeAtrList.Add(atr)));
			else
				uniqueEdgeAtrMap.Add(index);
		}
		for (unsigned short e = 0; e < m_AreaList[areaidx].m_EdgeList.Length(); ++e)
			m_AreaList[areaidx].m_EdgeList[e].SetAtrIdx(uniqueEdgeAtrMap[e]);
		m_AreaList[areaidx].m_EdgeAtrList.Clear();
		m_AreaList[areaidx].m_EdgeAtrList = uniqueEdgeAtrList;
	}
}








// Works out the face bounds and the sectors of every area. The searches for the nearest face depend on them.
void TNavMesh::CacheBounds() // FUNCTION: SHH 0x108a83e0
{
	for (unsigned char i = 0; i < m_AreaList.Length(); ++i)
		m_AreaList.At(i).CacheFaceBounds();
}

// Loads a nav mesh file into the shared instance, which must exist. The extension of the name is replaced with
// .nvm, and a file that can't be opened is not noticed.
void TNavMesh::LoadFromFile(const char* name) // FUNCTION: SHH 0x108a8430
{
	TString strPath(name);
	{
		const TString extension(".nvm");
		strPath.Path_ReplaceExtension(extension);
	}
	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, strPath.GetBufPtr(), false);
	TArchiveReadFile tArchive(fileHandle, false);
	Mem_PushCategory("NavMesh", MEMORYGROUP_LEVEL_DESIGN);
	LoadFromArchive(tArchive);
	Mem_PopCategory("NavMesh");
	StdFile::Close(fileHandle);
}



// Reads the NAVM chunk of a nav mesh file into the shared instance.
void TNavMesh::LoadFromArchive(TArchive& archive) // FUNCTION: SHH 0x108a8540
{
	archive.BeginEIFFMode();
	archive.ChunkBegin("NAVM", -1, 0xff, false);
	LoadFromArchiveLatestVersion(archive);
	archive.ChunkEnd("NAVM");
	archive.EndEIFFMode();
}




// Adds every loaded area that has faces to the shared nav mesh, under its new index. The names of the edge and
// face flags follow, if the file version has them.
void TNavMesh::LoadFromArchiveLatestVersion(TArchive& archive) // FUNCTION: SHH 0x108a85a0
{
	TArray<TNMArea> dAreaList;
	archive << dAreaList;
	for (unsigned int i = 0; i < static_cast<unsigned int>(dAreaList.Length()); ++i)
	{
		TNMArea& area = dAreaList[i];
		if (area.m_FaceList.Length() > 0)
		{
			unsigned char areaidx = static_cast<unsigned char>(s_navmesh->m_AreaList.Add(area));
			s_navmesh->m_AreaList[areaidx].SetAreaIdx(areaidx);
			s_navmesh->m_AreaList[areaidx].FixEdgeListAreaIndexes();
		}
	}
	if (archive.version >= NAVM_FLAG_NAMES_VERSION)
	{
		s_navmesh->m_edgeFlagNames.Binary_Serialize(archive);
		s_navmesh->m_faceFlagNames.Binary_Serialize(archive);
	}
}









// Returns the edges of a face and the neighbor across each edge, which is invalid at the border of the mesh.
// For an invalid face only the neighbors are set, all to invalid.
void TNavMesh::GetFaceEdgesAndConnectedFaces(const TNMFaceLocater& areaface, TLineSegment* pEdges, unsigned short* pEdgeIdxs, TNMFaceLocater* pFacesIdxs) // FUNCTION: SHH 0x108a86e0
{
	ASSERT(pEdges);
	ASSERT(pEdgeIdxs);
	if (!areaface.IsValid())
	{
		pFacesIdxs[0].Set(static_cast<unsigned char>(-1), TNMEdge::INVALID_INDEX);
		pFacesIdxs[1].Set(static_cast<unsigned char>(-1), TNMEdge::INVALID_INDEX);
		pFacesIdxs[2].Set(static_cast<unsigned char>(-1), TNMEdge::INVALID_INDEX);
		return;
	}
	TNMArea* pArea = GetArea(areaface);
	pArea->GetFaceEdges(areaface.GetFaceIndex(), pEdges, pEdgeIdxs);
	for (unsigned int i = 0; i < TNMFace::EDGE_COUNT; ++i)
	{
		TNMEdge* pEdge = pArea->GetEdge(pEdgeIdxs[i]);
		TNMFaceLocater face1 = pEdge->GetAreaFace1();
		TNMFaceLocater face2 = pEdge->GetAreaFace2();
		if (pFacesIdxs)
		{
			if (face1 == areaface)
				pFacesIdxs[i] = face2;
			else
				pFacesIdxs[i] = face1;
		}
	}
}





// Walks from the given face across the edges that lead towards the location, and returns the face it reaches.
// After more than one step, fnearestdist is only the squared distance to the center of the first neighbor. An
// invalid start face means a search of the whole mesh. When no edge leads on, nearestface stays as it was,
// although fnearestdist then comes from a search of the whole mesh.
void TNavMesh::FindNearestFace(const TVector& location, TNMFaceLocater& nearestface, float& fnearestdist) // FUNCTION: SHH 0x108a88a0
{
	fnearestdist = FLT_MAX;
	if (!nearestface.IsValid())
	{
		GetNearestFace(location, nearestface, fnearestdist, TVector::UNITY, false);
		return;
	}
	TNMFaceLocater startingface = nearestface;
	TNMArea* pArea = GetArea(startingface.GetAreaIndex()); // NOTE: The retail function collects the area before walking adjacent faces.
	unsigned short edgeidxs[TNMFace::EDGE_COUNT];
	TVector facecenter;
	TLineSegment edges[TNMFace::EDGE_COUNT];
	TNMFaceLocater faceidxs[TNMFace::EDGE_COUNT];
	GetFaceEdgesAndConnectedFaces(startingface, edges, edgeidxs, faceidxs);
	GetFaceCenter(startingface, facecenter);
	TLineSegment FaceCenterToNewLocation(facecenter, location);
	for (unsigned int i = 0; i < TNMFace::EDGE_COUNT; ++i)
	{
		TVector intersectpos;
		if (edges[i].Intersect(FaceCenterToNewLocation, intersectpos) && faceidxs[i].IsValid())
		{
			TNMFaceLocater newface = faceidxs[i];
			float disttoface;
			if (PointInFace(newface, location, disttoface))
			{
				fnearestdist = disttoface;
				nearestface = newface;
				return;
			}
			FindNearestFace(location, newface, fnearestdist);
			if (newface.IsValid() && newface != startingface)
			{
				fnearestdist = disttoface;
				nearestface = newface;
				return;
			}
		}
	}
	GetNearestFace(location, startingface, fnearestdist, TVector::UNITY, false); // BUG: Passes the local copy startingface instead of output nearestface.
}








// Searches all areas for the face nearest to a location, looking along vUpVector. With bStrict, only faces
// above or below the location count; without it, fnearestdist can be a squared distance to a face center.
// nearestface is invalid when nothing is found.
void TNavMesh::GetNearestFace(const TVector& location, TNMFaceLocater& nearestface, float& fnearestdist, const TVector& vUpVector, bool bStrict) // FUNCTION: SHH 0x108a8c70
{
	fnearestdist = FLT_MAX;
	nearestface.SetAreaIndex(static_cast<unsigned char>(-1));
	nearestface.SetFaceIndex(TNMEdge::INVALID_INDEX);
	static TArray<unsigned short> dFaceIdxList;
	dFaceIdxList.Clear();
	for (unsigned char i = 0; i < m_AreaList.Length(); ++i)
	{
		dFaceIdxList.Clear();
		TNMArea* pArea = GetArea(i);
		if (!pArea)
			continue;
		unsigned short nearestFaceInArea;
		float fDistToNearestInArea;
		pArea->GetNearestFaces(location, dFaceIdxList, nearestFaceInArea, fDistToNearestInArea, vUpVector, bStrict);
		if (MAbs(fDistToNearestInArea) < fnearestdist)
		{
			fnearestdist = MAbs(fDistToNearestInArea);
			nearestface.Set(i, nearestFaceInArea);
		}
	}
}

// Searches all areas for the edge nearest to a location. fnearestdist is the squared distance; nearestedge is
// invalid when nothing is found.
void TNavMesh::GetNearestEdge(const TVector& location, TNMEdgeLocater& nearestedge, float& fnearestdist) // FUNCTION: SHH 0x108a8e10
{
	fnearestdist = FLT_MAX;
	nearestedge.Set(static_cast<unsigned char>(-1), TNMEdge::INVALID_INDEX);
	for (unsigned char i = 0; i < m_AreaList.Length(); ++i)
	{
		TNMArea* pArea = GetArea(i);
		if (!pArea)
			continue;
		unsigned short nearestEdgeInArea;
		float fDistToNearestInArea;
		pArea->GetNearestEdge(location, nearestEdgeInArea, fDistToNearestInArea);
		if (MAbs(fDistToNearestInArea) < fnearestdist)
		{
			fnearestdist = MAbs(fDistToNearestInArea);
			nearestedge.Set(i, nearestEdgeInArea);
		}
	}
}

// Finds the first area with a sector that contains the position. The sector itself is not returned: the output
// is always INVALID_INDEX.
bool TNavMesh::FindAreaAndSector(TVector& pos, unsigned char& areaidx, unsigned short& sector) // FUNCTION: SHH 0x108a8f30 // RULE-EXCEPTION: R17, retail assigns the shadowing local sector to itself (the original's bug, kept as the bytes show it)
{
	areaidx = static_cast<unsigned char>(-1);
	sector = TNMEdge::INVALID_INDEX;
	for (unsigned char i = 0; i < m_AreaList.Length(); ++i)
	{
		unsigned short sector = m_AreaList[i].FindSector(pos);
		if (sector != TNMEdge::INVALID_INDEX)
		{
			areaidx = i;
			sector = sector; // BUG: The local shadows the output sector.
			return true;
		}
	}
	return false;
}



// Returns the number of faces in all areas together.
unsigned int TNavMesh::GetTotalFaces() // FUNCTION: SHH 0x108a8fc0
{
	unsigned int total = 0;
	for (unsigned char i = 0; i < m_AreaList.Length(); ++i)
		total += GetArea(i)->m_FaceList.Length();
	return total;
}



// Returns the number of edges in all areas together. An edge between two areas counts once for each.
unsigned int TNavMesh::GetTotalEdges() // FUNCTION: SHH 0x108a9020
{
	unsigned int total = 0;
	for (unsigned char i = 0; i < m_AreaList.Length(); ++i)
		total += GetArea(i)->m_EdgeList.Length();
	return total;
}
// Stores the names of the face and edge flags, as given by the first entry of each list.
void TNavMesh::SetFlagNames(TArray<TSurfaceOptions>& surfaceOptions, TArray<TEdgeOptions>& edgeOptions) // FUNCTION: SHH 0x108a9080
{
	TSurfaceOptions* pSurface = &surfaceOptions.At(0);
	TEdgeOptions* pEdge = &edgeOptions.At(0);

	pSurface->GetNavMeshSurfaceFlagNames(m_faceFlagNames.m_dFlagName);
	pEdge->GetNavMeshEdgeFlagNames(m_edgeFlagNames.m_dFlagName);
}
// Adds a new area made from the triangles and options of one scene sector.
void TNavMesh::AddSceneSectorForExport(const TArray<TVector>& vertices, TArray<TSurfaceOptions>& surfaceOptions, TArray<TEdgeOptions>& edgeOptions) // FUNCTION: SHH 0x108a90d0
{
	TNMArea area;
	unsigned char areaIdx = static_cast<unsigned char>(m_AreaList.Add(area));
	m_AreaList.At(areaIdx).BuildArea(areaIdx, vertices, surfaceOptions, edgeOptions);
}
// Returns true when at least one area has faces.
bool TNavMesh::HasValidData() // FUNCTION: SHH 0x108a9170
{
	for (int i = 0, nAreas = m_AreaList.Length(); i < nAreas; ++i)
	{
		if (m_AreaList[i].m_FaceList.Length() > 0)
			return true;
	}
	return false;
}
// Writes the nav mesh to a .nvm file. Returns false when it has no faces or the file can't be created.
bool TNavMesh::SaveToFile(const char* name) // FUNCTION: SHH 0x108a91d0
{
	if (!HasValidData())
	{
		Log(TString("No navmesh data to export."));
		return false;
	}
	TString filename(name);
	filename.Path_ReplaceExtension(".nvm");
	if (const TStdFileHandle* pFile = StdFile::Open(CreateAccess, filename.GetBufPtr(), false))
	{
		Log(TString("Exporting nav mesh file: %s", filename.GetBufPtr()));
		TArchiveWriteFile tArchive(pFile, false);
		SaveToArchive(tArchive);
		StdFile::Close(pFile);
		return true;
	}
	return false;
}
// Writes the nav mesh as the NAVM chunk that LoadFromArchive() reads.
void TNavMesh::SaveToArchive(TArchive& archive) // FUNCTION: SHH 0x108a9470
{
	archive.BeginEIFFMode();
	archive.ChunkBegin("NAVM", -1, 0xff, false);
	SaveToArchiveLatestVersion(archive);
	archive.ChunkEnd("NAVM");
	archive.EndEIFFMode();
}
// Writes all areas and, if the file version has them, the names of the edge and face flags.
void TNavMesh::SaveToArchiveLatestVersion(TArchive& archive) // FUNCTION: SHH 0x108a94d0
{
	archive << m_AreaList;
	if (archive.version >= NAVM_FLAG_NAMES_VERSION)
	{
		s_navmesh->m_edgeFlagNames.Binary_Serialize(archive);
		s_navmesh->m_faceFlagNames.Binary_Serialize(archive);
	}
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x108aa1c0 ??0TNavMesh@@QAE@XZ
// FUNCTION: SHH 0x108aa270 ??1TNMBlockerObjectMgr@@QAE@XZ
// FUNCTION: SHH 0x108aa290 ??1TNavFlags@@QAE@XZ
// FUNCTION: SHH 0x108aa2b0 ??1TNavMesh@@QAE@XZ
// FUNCTION: SHH 0x108aa350 ??0TNMArea@@QAE@XZ
// FUNCTION: SHH 0x108aa4e0 ??1TNMArea@@QAE@XZ
// FUNCTION: SHH 0x108acbd0 ??_E?$TArray@UTNMFaceSector@@@@UAEPAXI@Z // The deleting destructor differs in its cleanup sequence.
// FUNCTION: SHH 0x108acc10 ??_G?$TArray@UTNMEdge@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108acc50 ??_E?$TArray@UTNMFace@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108acc90 ??_G?$TArray@UTNMFaceAtr@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108accd0 ??_G?$TArray@UTNMEdgeAtr@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108acd10 ??_G?$TArray@U?$TArray@G@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108acd50 ??_E?$TArray@UTNMArea@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108acd90 ??0TNMArea@@QAE@ABU0@@Z
// FUNCTION: SHH 0x108aeaa0 ??4TNMArea@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x108aa110 ?GetFaceAttribute@TNMArea@@QAEPAUTNMFaceAtr@@G@Z
// FUNCTION: SHH 0x108aa610 ??0?$TBitField@$0EA@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x108aa660 ??0?$TArray@UTBoundBox@@@@QAE@XZ
// FUNCTION: SHH 0x108aa6e0 ??0?$TArray@UTNMFaceSector@@@@QAE@XZ
// FUNCTION: SHH 0x108aa760 ??1?$TArray@UTNMFaceSector@@@@UAE@XZ // The generated destructor differs in cleanup or unwind code.
// FUNCTION: SHH 0x108aa860 ?OnHeapSwitch@?$TArray@UTNMFaceSector@@@@UAEXXZ
// FUNCTION: SHH 0x108aa8a0 ?OnHeapReset@?$TArray@UTNMFaceSector@@@@UAEXXZ // The shared heap reset differs in destruction and restoration code.
// FUNCTION: SHH 0x108aa970 ??0?$TArray@UTNMEdge@@@@QAE@XZ
// FUNCTION: SHH 0x108aa9f0 ??1?$TArray@UTNMEdge@@@@UAE@XZ
// FUNCTION: SHH 0x108aab00 ?OnHeapSwitch@?$TArray@UTNMEdge@@@@UAEXXZ
// FUNCTION: SHH 0x108aab40 ?OnHeapReset@?$TArray@UTNMEdge@@@@UAEXXZ
// FUNCTION: SHH 0x108aac20 ??0?$TArray@UTNMFace@@@@QAE@XZ
// FUNCTION: SHH 0x108aaca0 ??1?$TArray@UTNMFace@@@@UAE@XZ
// FUNCTION: SHH 0x108aada0 ?OnHeapSwitch@?$TArray@UTNMFace@@@@UAEXXZ
// FUNCTION: SHH 0x108aade0 ?OnHeapReset@?$TArray@UTNMFace@@@@UAEXXZ
// FUNCTION: SHH 0x108aaeb0 ??0?$TArray@UTNMFaceAtr@@@@QAE@XZ
// FUNCTION: SHH 0x108aaf30 ??1?$TArray@UTNMFaceAtr@@@@UAE@XZ
// FUNCTION: SHH 0x108ab040 ??4?$TArray@UTNMFaceAtr@@@@QAEAAU0@ABU0@@Z // The assignment differs in its array copy and temporary expansion.
// FUNCTION: SHH 0x108ab120 ?Clear@?$TArray@UTNMFaceAtr@@@@QAEXXZ
// FUNCTION: SHH 0x108ab1c0 ?OnHeapSwitch@?$TArray@UTNMFaceAtr@@@@UAEXXZ
// FUNCTION: SHH 0x108ab200 ?OnHeapReset@?$TArray@UTNMFaceAtr@@@@UAEXXZ
// FUNCTION: SHH 0x108ab2e0 ??0?$TArray@UTNMEdgeAtr@@@@QAE@XZ
// FUNCTION: SHH 0x108ab360 ??1?$TArray@UTNMEdgeAtr@@@@UAE@XZ
// FUNCTION: SHH 0x108ab460 ??4?$TArray@UTNMEdgeAtr@@@@QAEAAU0@ABU0@@Z // The assignment differs in its array copy and temporary expansion.
// FUNCTION: SHH 0x108ab540 ?Clear@?$TArray@UTNMEdgeAtr@@@@QAEXXZ
// FUNCTION: SHH 0x108ab5d0 ?OnHeapSwitch@?$TArray@UTNMEdgeAtr@@@@UAEXXZ
// FUNCTION: SHH 0x108ab610 ?OnHeapReset@?$TArray@UTNMEdgeAtr@@@@UAEXXZ
// FUNCTION: SHH 0x108ab6e0 ??0?$TArray@U?$TArray@G@@@@QAE@XZ
// FUNCTION: SHH 0x108ab760 ??1?$TArray@U?$TArray@G@@@@UAE@XZ
// FUNCTION: SHH 0x108ab890 ?OnHeapSwitch@?$TArray@U?$TArray@G@@@@UAEXXZ
// FUNCTION: SHH 0x108ab8d0 ?OnHeapReset@?$TArray@U?$TArray@G@@@@UAEXXZ
// FUNCTION: SHH 0x108ab9d0 ??0?$TArray@UTNMArea@@@@QAE@XZ
// FUNCTION: SHH 0x108aba50 ??1?$TArray@UTNMArea@@@@UAE@XZ
// FUNCTION: SHH 0x108abb50 ?OnHeapSwitch@?$TArray@UTNMArea@@@@UAEXXZ
// FUNCTION: SHH 0x108abb90 ?OnHeapReset@?$TArray@UTNMArea@@@@UAEXXZ
// FUNCTION: SHH 0x108abc60 ?Add@?$TArray@UTNMArea@@@@QAEHABUTNMArea@@@Z
// FUNCTION: SHH 0x108abed0 ??$?6UTNMArea@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTNMArea@@@@@Z
// FUNCTION: SHH 0x108ac090 ?Binary_Serialize@TNMArea@@QAEXAAUTArchive@@@Z
// FUNCTION: SHH 0x108ac160 ??$?6UTNMEdge@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTNMEdge@@@@@Z
// FUNCTION: SHH 0x108ac290 ??0TNMEdge@@QAE@XZ
// FUNCTION: SHH 0x108ac310 ?Binary_Serialize@TNMEdge@@QAEXAAUTArchive@@@Z
// FUNCTION: SHH 0x108ac3e0 ??$?6UTNMFace@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTNMFace@@@@@Z
// FUNCTION: SHH 0x108ac590 ?Binary_Serialize@TNMFace@@QAEXAAUTArchive@@@Z
// FUNCTION: SHH 0x108ac670 ??$?6UTNMFaceAtr@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTNMFaceAtr@@@@@Z
// FUNCTION: SHH 0x108ac7b0 ??0TNMFaceAtr@@QAE@XZ
// FUNCTION: SHH 0x108ac8b0 ?Binary_Serialize@TNMFaceAtr@@QAEXAAUTArchive@@@Z
// FUNCTION: SHH 0x108ac9a0 ??$?6UTNMEdgeAtr@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTNMEdgeAtr@@@@@Z
// FUNCTION: SHH 0x108acb40 ?Binary_Serialize@TNMEdgeAtr@@QAEXAAUTArchive@@@Z
// FUNCTION: SHH 0x108acf70 ??0?$TArray@UTBoundBox@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x108ad040 ??0?$TArray@UTNMFaceSector@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x108ad110 ??0?$TArray@UTNMEdge@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x108ad1e0 ?SetLength@?$TArray@UTNMEdge@@@@QAEXHABUTNMEdge@@@Z
// FUNCTION: SHH 0x108ad310 ??0?$TArray@UTNMFace@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x108ad3e0 ?SetLength@?$TArray@UTNMFace@@@@QAEXHABUTNMFace@@@Z
// FUNCTION: SHH 0x108ad520 ??0?$TArray@UTNMFaceAtr@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x108ad5f0 ?Reset@?$TArray@UTNMFaceAtr@@@@QAEXXZ
// FUNCTION: SHH 0x108ad6c0 ?SetLength@?$TArray@UTNMFaceAtr@@@@QAEXHABUTNMFaceAtr@@@Z
// FUNCTION: SHH 0x108ad800 ?Add@?$TArray@UTNMFaceAtr@@@@QAEXABU1@@Z // The shared insertion differs in its copy and expansion path.
// FUNCTION: SHH 0x108ad890 ??0?$TArray@UTNMEdgeAtr@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x108ad960 ?Reset@?$TArray@UTNMEdgeAtr@@@@QAEXXZ
// FUNCTION: SHH 0x108ada20 ?SetLength@?$TArray@UTNMEdgeAtr@@@@QAEXHABUTNMEdgeAtr@@@Z
// FUNCTION: SHH 0x108adb60 ?Add@?$TArray@UTNMEdgeAtr@@@@QAEXABU1@@Z // The shared insertion differs in its copy and expansion path.
// FUNCTION: SHH 0x108adbf0 ??0?$TArray@U?$TArray@G@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x108adcc0 ??$WriteArrayHeader@UTNMEdge@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTNMEdge@@@@@Z
// FUNCTION: SHH 0x108add80 ??$WriteArrayHeader@UTNMFace@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTNMFace@@@@@Z
// FUNCTION: SHH 0x108ade40 ??$WriteArrayHeader@UTNMFaceAtr@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTNMFaceAtr@@@@@Z
// FUNCTION: SHH 0x108adf00 ??$WriteArrayHeader@UTNMEdgeAtr@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTNMEdgeAtr@@@@@Z
// FUNCTION: SHH 0x108adfc0 ?SetLength@?$TArray@UTNMArea@@@@QAEXHABUTNMArea@@@Z
// FUNCTION: SHH 0x108ae110 ?Expand@?$TArray@UTNMArea@@@@AAEXH@Z
// FUNCTION: SHH 0x108ae1b0 ?MoveToNewBuffer@?$TArray@UTNMArea@@@@AAEXXZ
// FUNCTION: SHH 0x108ae230 ??$Destroy@PAUTNMArea@@@opt@@YAXPAUTNMArea@@0@Z
// FUNCTION: SHH 0x108ae2b0 ??$WriteArrayHeader@UTNMArea@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTNMArea@@@@@Z
// FUNCTION: SHH 0x108ae370 ?Add@?$TArray@UTBoundBox@@@@QAEXABU1@@Z // The shared insertion differs in its copy and expansion path.
// FUNCTION: SHH 0x108ae400 ?Add@?$TArray@UTNMFaceSector@@@@QAEXABU1@@Z // The shared insertion differs in its copy and expansion path.
// FUNCTION: SHH 0x108ae490 ?Add@?$TArray@UTNMEdge@@@@QAEXABU1@@Z // The shared insertion differs in its copy and expansion path.
// FUNCTION: SHH 0x108ae520 ?Add@?$TArray@UTNMFace@@@@QAEXABU1@@Z // The shared insertion differs in its copy and expansion path.
// FUNCTION: SHH 0x108ae5b0 ??$Add@PBUTNMFaceAtr@@@?$TArray@UTNMFaceAtr@@@@QAEXPBUTNMFaceAtr@@0@Z
// FUNCTION: SHH 0x108ae5f0 ??$Add@PBUTNMEdgeAtr@@@?$TArray@UTNMEdgeAtr@@@@QAEXPBUTNMEdgeAtr@@0@Z
// FUNCTION: SHH 0x108ae630 ?Add@?$TArray@U?$TArray@G@@@@QAEXABU1@@Z // The shared insertion differs in its copy and expansion path.
// FUNCTION: SHH 0x108ae6c0 ?Erase@?$TArray@UTNMArea@@@@QAEXPAUTNMArea@@0@Z
// FUNCTION: SHH 0x108ae7c0 ?SetAllocLength@?$TArray@UTNMArea@@@@QAEXH@Z
// FUNCTION: SHH 0x108ae980 ?Allocate@?$TArray@UTNMArea@@@@CAPAUTNMArea@@H@Z
// FUNCTION: SHH 0x108ae9d0 ??$UninitializedCopy@PAUTNMArea@@PAU1@@opt@@YAXPAUTNMArea@@00@Z
// FUNCTION: SHH 0x108aec00 ??4?$TArray@UTBoundBox@@@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x108aece0 ??$Add@PBUTBoundBox@@@?$TArray@UTBoundBox@@@@QAEXPBUTBoundBox@@0@Z
// FUNCTION: SHH 0x108aed20 ??4?$TArray@UTNMFaceSector@@@@QAEAAU0@ABU0@@Z // The assignment differs in its array copy and temporary expansion.
// FUNCTION: SHH 0x108aee00 ??$Add@PBUTNMFaceSector@@@?$TArray@UTNMFaceSector@@@@QAEXPBUTNMFaceSector@@0@Z
// FUNCTION: SHH 0x108aee40 ??4?$TArray@UTNMEdge@@@@QAEAAU0@ABU0@@Z // The assignment differs in its array copy and temporary expansion.
// FUNCTION: SHH 0x108aef20 ??$Add@PBUTNMEdge@@@?$TArray@UTNMEdge@@@@QAEXPBUTNMEdge@@0@Z
// FUNCTION: SHH 0x108aef60 ??4?$TArray@UTNMFace@@@@QAEAAU0@ABU0@@Z // The assignment differs in its array copy and temporary expansion.
// FUNCTION: SHH 0x108af040 ??$Add@PBUTNMFace@@@?$TArray@UTNMFace@@@@QAEXPBUTNMFace@@0@Z
// FUNCTION: SHH 0x108af080 ??4?$TArray@U?$TArray@G@@@@QAEAAU0@ABU0@@Z // The assignment differs in its array copy and temporary expansion.
// FUNCTION: SHH 0x108af160 ??$Add@PBU?$TArray@G@@@?$TArray@U?$TArray@G@@@@QAEXPBU?$TArray@G@@0@Z
// FUNCTION: SHH 0x108af1a0 ?Reset@?$TArray@UTNMFaceSector@@@@QAEXXZ // The shared reset differs in its destroy and free sequence.
// FUNCTION: SHH 0x108af260 ?Reset@?$TArray@UTNMEdge@@@@QAEXXZ
// FUNCTION: SHH 0x108af330 ?Reset@?$TArray@UTNMFace@@@@QAEXXZ
// FUNCTION: SHH 0x108af3f0 ?Reset@?$TArray@U?$TArray@G@@@@QAEXXZ
// FUNCTION: SHH 0x108af4e0 ??$MoveOpt@PAUTNMArea@@PAU1@@detail@opt@@YAXPAUTNMArea@@00U?$IsPODTag@$0A@@01@@Z
