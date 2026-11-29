#ifndef NM_AREA_H
#define NM_AREA_H

#include "nm_edge.h"
#include "nm_face.h"
#include "../../../Standard/StdDynArray.h"

#include "../../../../SrcCore/GScriptCore/Scripting.h"
#include "../../../Standard/StdString.h"

struct TNMFaceSector
{
	TArray<unsigned short> m_FaceList;
};

struct IObject;
struct TLineSegment;
struct TSurfaceOptions;
struct TEdgeOptions;

struct TNMFaceAtr
{
	TNMFaceAtr(TSurfaceOptions& surfaceopt);

	float m_vertspace;
	TBitField<64> m_Flags;
	TBitField<64> m_DisallowCharFlags;
	TVector m_windforce;
	TVector m_surfaceforce;
	IObject* m_pAdvNavObj;
};

struct TNMEdgeAtr
{
	TNMEdgeAtr(TEdgeOptions& edgeopt);

	TBitField<64> m_Flags;
	float m_Cost;
	TString m_Link1;
};

bool operator==(const TNMFaceAtr& fa1, const TNMFaceAtr& fa2);
bool operator==(const TNMEdgeAtr& ea1, const TNMEdgeAtr& ea2);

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
		return edgeidx == TNMEdge::INVALID_INDEX ? 0 : &m_EdgeList.At(edgeidx);
	}
	TNMFace* GetFace(unsigned short faceidx)
	{
		return faceidx == TNMEdge::INVALID_INDEX ? 0 : &m_FaceList.At(faceidx);
	}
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
	TNMEdgeAtr* GetEdgeAttribute(unsigned short edgeidx);
	TNMEdgeAtr* CreateEdgeAttribute(unsigned short edgeidx);
	unsigned short FindOrAddFaceAttribute(TSurfaceOptions& faceopt);
	unsigned short FindOrAddEdgeAttribute(TEdgeOptions& edgeopt);
	unsigned int FindOrAddVertIndex(const TVector& v);
	unsigned short FindOrAddEdgeIndex(const TNMEdge& e);
	void BuildArea(const unsigned char areaIdx, const TArray<TVector>& inVerts, TArray<TSurfaceOptions>& faceopts, TArray<TEdgeOptions>& edgeopts);
};

#endif
