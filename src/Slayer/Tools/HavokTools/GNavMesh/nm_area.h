#ifndef NM_AREA_H
#define NM_AREA_H
#include "XMLHeader.h"
#include "nm_edge.h"
#include "../../../Standard/StdArchive.h"
#include "nm_face.h"
#include "../../../Standard/StdDynArray.h"

#include "../../../../SrcCore/GScriptCore/Scripting.h"
#include "../../../Standard/StdString.h"
// The indexes of the faces that reach into one sector of an area.
struct TNMFaceSector
{
	TArray<unsigned short> m_FaceList;
};

struct IObject;
struct TLineSegment;
struct TSurfaceOptions;
struct TEdgeOptions;
// Settings that faces can share: flags, the character types that may not use them, and forces.
struct TNMFaceAtr
{
	TNMFaceAtr() : m_vertspace(0.0f), m_windforce(0.0f, 0.0f, 0.0f), m_surfaceforce(0.0f, 0.0f, 0.0f), m_pAdvNavObj(0) {}
	TNMFaceAtr(TSurfaceOptions& surfaceopt);

	float m_vertspace;
	TBitField<64> m_Flags;
	TBitField<64> m_DisallowCharFlags;
	TVector m_windforce;
	TVector m_surfaceforce;
	IObject* m_pAdvNavObj;
	void Binary_Serialize(TArchive& archive);
};
// Settings that edges can share: flags, a path cost (100 by default) and a link name.
struct TNMEdgeAtr
{
	TNMEdgeAtr() : m_Cost(100.0f) {}
	TNMEdgeAtr(TEdgeOptions& edgeopt);

	TBitField<64> m_Flags;
	float m_Cost;
	TString m_Link1;
	void Binary_Serialize(TArchive& archive);
};

bool operator==(const TNMFaceAtr& fa1, const TNMFaceAtr& fa2);
inline bool operator==(const TNMEdgeAtr& ea1, const TNMEdgeAtr& ea2)
{
	bool bEqual = false;
	bEqual = (ea1.m_Flags == ea2.m_Flags);
	bEqual &= (ea1.m_Cost == ea2.m_Cost);
	bEqual &= (ea1.m_Link1 == ea2.m_Link1);
	return bEqual;
}
// One piece of the nav mesh, with its own vertices, edges and triangles, and sectors to search it quickly.
struct TNMArea
{
private:
	unsigned char m_areaidx;
	TBoundBox m_AreaBound;
	TArray<TBoundBox> m_AreaSectors;
	TArray<TBoundBox> m_SectorFaceBounds;
	TArray<TNMFaceSector> m_SectorList;
	float m_fSmallestFaceArea;
	bool ExpandSectorBelowThisOne(unsigned short sectoridx);
	bool CompressSectorAboveThisOne(unsigned short sectoridx);

public:
	TArray<TVector> m_VertList;
	TArray<TNMEdge> m_EdgeList;
	TArray<TNMFace> m_FaceList;
	TArray<TNMFaceAtr> m_FaceAtrList;
	TArray<TNMEdgeAtr> m_EdgeAtrList;
	TArray<TArray<unsigned short> > m_VertEdgeList;

	TNMEdge* GetEdge(unsigned short edgeidx)
	{
		return edgeidx != TNMEdge::INVALID_INDEX ? &m_EdgeList.At(edgeidx) : 0;
	}
	const TArray<TBoundBox>& GetSectorBounds() { return m_AreaSectors; }
	const TArray<TNMFaceSector>& GetSectors() { return m_SectorList; }
	TNMFace* GetFace(unsigned short faceidx)
	{
		return faceidx != TNMEdge::INVALID_INDEX ? &m_FaceList.At(faceidx) : 0;
	}
	void Binary_Serialize(TArchive& archive);
	void SetAreaIdx(unsigned char areaidx) { m_areaidx = areaidx; }
	void FixEdgeListAreaIndexes();
	void CacheFaceCenters();
	void CacheVertEdgeRelationships();
	void CacheFaceBounds();
	unsigned short FindSector(const TVector& pos);
	void GetFaceBoundBox(unsigned short faceidx, TBoundBox& boundbox);
	void GetFaceCenter(unsigned short faceidx, TVector& center);
	void GetUniqueFaceVerts(unsigned short faceidx, unsigned int* pVerts);
	void DistToFace(const TVector& point, unsigned short faceidx, float& dist);
	bool PointInFace(const TVector& point, unsigned short faceidx, float& dist);
	void GetNearestFaces(const TVector& location, TArray<unsigned short>& dFaceIdxList, unsigned short& nearestface, float& fNearestDist, const TVector& vUpVector, bool bStrict);
	unsigned short FindNeighboringSector(unsigned short nThisSector, const TVector& vDir);
	void GetNearestFaceInSector(unsigned short nSector, const TVector& vLocation, unsigned short& nearestFace, unsigned short& nearestFaceOutside, float& fNearestDist, float& fNearestDistOutside, TArray<unsigned short>& dFaceIdxList);
	void GetFaceEdges(unsigned short faceidx, TLineSegment* pEdges, unsigned short* pEdgeIdxs);
	void GetNearestEdge(const TVector& location, unsigned short& nearestedge, float& fNearestDist) const;
	void GetConnectedEdgesAtVert(unsigned int vertidx, TArray<unsigned short>& EdgeList) const;
	TNMFaceAtr* GetFaceAttribute(unsigned short faceidx);
	TNMEdgeAtr* GetEdgeAttribute(unsigned short edgeidx);
	TNMEdgeAtr* CreateEdgeAttribute(unsigned short edgeidx);
	unsigned short FindOrAddFaceAttribute(TSurfaceOptions& faceopt);
	unsigned short FindOrAddEdgeAttribute(TEdgeOptions& edgeopt);
	unsigned int FindOrAddVertIndex(const TVector& v);
	unsigned short FindOrAddEdgeIndex(const TNMEdge& e);
	void BuildArea(const unsigned char areaIdx, const TArray<TVector>& inVerts, TArray<TSurfaceOptions>& faceopts, TArray<TEdgeOptions>& edgeopts);
};
// Returns the settings of a face, or 0 for INVALID_INDEX or a face without any.
inline TNMFaceAtr* TNMArea::GetFaceAttribute(unsigned short faceidx)
{
	return faceidx != TNMEdge::INVALID_INDEX && m_FaceList.At(faceidx).GetAtrIdx() != TNMEdge::INVALID_INDEX
		? &m_FaceAtrList.At(m_FaceList.At(faceidx).GetAtrIdx()) : 0;
}
// Returns the settings of an edge, or 0 for INVALID_INDEX or an edge without any.
inline TNMEdgeAtr* TNMArea::GetEdgeAttribute(unsigned short edgeidx)
{
	return edgeidx != TNMEdge::INVALID_INDEX && m_EdgeList[edgeidx].GetAtrIdx() != TNMEdge::INVALID_INDEX
		? &m_EdgeAtrList[m_EdgeList[edgeidx].GetAtrIdx()] : 0;
}
// Works out the vertex indexes of a face's three corners from its first two edges.
inline void TNMArea::GetUniqueFaceVerts(unsigned short faceidx, unsigned int* pVerts) // FUNCTION: SHH 0x1069ae90
{
	TNMFace* pFace = GetFace(faceidx);
	TNMEdge* pEdge[2];
	for (unsigned int i = 0; i < 2; ++i)
		pEdge[i] = GetEdge(pFace->GetEdgeIdx(i));
	pVerts[0] = pEdge[0]->m_nV[0];
	pVerts[1] = pEdge[0]->m_nV[1];
	if (pEdge[0]->m_nV[1] != pEdge[1]->m_nV[0] && pEdge[0]->m_nV[0] != pEdge[1]->m_nV[0])
		pVerts[2] = pEdge[1]->m_nV[0];
	else
		pVerts[2] = pEdge[1]->m_nV[1];
}
// Reads or writes the face settings. Only newer versions have the character disallow flags.
inline void TNMFaceAtr::Binary_Serialize(TArchive& archive)
{
	archive << m_vertspace;
	m_Flags.Binary_Serialize(archive);
	archive << m_windforce;
	archive << m_surfaceforce;
	if (archive.version >= 0x000b001f)
		m_DisallowCharFlags.Binary_Serialize(archive);
}
// Reads or writes the edge settings. Only newer versions have the path cost and the link name.
inline void TNMEdgeAtr::Binary_Serialize(TArchive& archive)
{
	m_Flags.Binary_Serialize(archive);
	if (archive.version >= 0x000b0006)
	{
		archive << m_Cost;
		archive << m_Link1;
	}
}
// Reads or writes the area. After reading, it works out the face centers and the edges at each vertex.
inline void TNMArea::Binary_Serialize(TArchive& archive)
{
	archive << m_VertList;
	archive << m_EdgeList;
	archive << m_FaceList;
	archive << m_FaceAtrList;
	archive << m_EdgeAtrList;
	if (archive.IsReading())
	{
		CacheFaceCenters();
		CacheVertEdgeRelationships();
	}
}
// Lets an archive read or write an area with the << operator.
inline TArchive& operator<<(TArchive& archive, TNMArea& value)
{
	value.Binary_Serialize(archive);
	return archive;
}
// Lets an archive read or write face settings with the << operator.
inline TArchive& operator<<(TArchive& archive, TNMFaceAtr& value)
{
	value.Binary_Serialize(archive);
	return archive;
}
// Lets an archive read or write edge settings with the << operator.
inline TArchive& operator<<(TArchive& archive, TNMEdgeAtr& value)
{
	value.Binary_Serialize(archive);
	return archive;
}

#endif
