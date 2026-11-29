#include "nm_area.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../../../Standard/StdMathLineSeg.h"
#include "../../../Standard/StdMathPlane.h"
#include "../SurfaceOptions.h"
#include "../EdgeOptions.h"
#include "../../../Standard/StdSimple.h"
#include <float.h>

void TNMArea::FixEdgeListAreaIndexes() // STUB: SHH 0x1089ca00 // The shared GetEdge helper emits the null branch in a different orientation.
{
	for (unsigned short edgeidx = 0; edgeidx < m_EdgeList.Length(); ++edgeidx)
	{
		TNMEdge* edge = GetEdge(edgeidx);
		if (edge->m_areaface[0].IsValid())
			edge->m_areaface[0].SetAreaIndex(m_areaidx);
		if (edge->m_areaface[1].IsValid())
			edge->m_areaface[1].SetAreaIndex(m_areaidx);
	}
}

void TNMArea::CacheFaceCenters() // FUNCTION: SHH 0x1089cb10
{

	TVector tempcenter;

	for (unsigned short faceidx = 0; faceidx < m_FaceList.Length(); ++faceidx)
		GetFaceCenter(faceidx, tempcenter);
}


void TNMArea::CacheVertEdgeRelationships() // STUB: SHH 0x1089cb70 // The edge incidence reserve path and branch layout differ.
{


	m_VertEdgeList.Reserve(m_VertList.Length());
	m_VertEdgeList.Clear();
	for (unsigned int vertidx = 0; vertidx < m_VertList.Length(); ++vertidx)
	{
		m_VertEdgeList.Add(TArray<unsigned short>());
		m_VertEdgeList.At(vertidx).Reserve(6);


		for (unsigned short edgeidx = 0; edgeidx < m_EdgeList.Length(); ++edgeidx)
		{
			if (m_EdgeList[edgeidx].m_nV[0] == vertidx || m_EdgeList[edgeidx].m_nV[1] == vertidx)
			{
				if (!m_VertEdgeList.At(vertidx).Contains(edgeidx))
					m_VertEdgeList.At(vertidx).Add(edgeidx);
			}
		}
	}
}


bool TNMArea::ExpandSectorBelowThisOne(unsigned short sectoridx) // FUNCTION: SHH 0x1089cd80
{
	unsigned short below = FindNeighboringSector(sectoridx, -TVector::UNITY);
	if (below != TNMEdge::INVALID_INDEX)
	{


		m_AreaSectors.At(below).m_vMax.y = m_AreaSectors[sectoridx].m_vMax.y;
		return true;
	}

	return false;
}

bool TNMArea::CompressSectorAboveThisOne(unsigned short sectoridx) // STUB: SHH 0x1089ce60 // The failure return clears the result register with a different instruction.
{


	bool result = false;
	unsigned short above = FindNeighboringSector(sectoridx, TVector::UNITY);
	if (above != TNMEdge::INVALID_INDEX)
	{
		m_AreaSectors.At(above).m_vMin.y = m_AreaSectors[sectoridx].m_vMax.y;
		return true;
	}

	return result;
}



// STUB: SHH 0x1089ced0 // The sector split, overlap and merge paths remain unresolved.






























































































unsigned short TNMArea::FindSector(const TVector& pos) // FUNCTION: SHH 0x1089da10
{
	for (unsigned short sectoridx = 0; sectoridx < m_AreaSectors.Length(); ++sectoridx)
	{
		if (m_AreaSectors[sectoridx].Contains(pos, 0.0f))
			return sectoridx;
	}
	return TNMEdge::INVALID_INDEX;
}




void TNMArea::GetFaceBoundBox(unsigned short faceidx, TBoundBox& boundbox) // FUNCTION: SHH 0x1089da80
{
	TNMFace& face = m_FaceList.At(faceidx);

	if (face.GetBound() == TBoundBox())
		face.CalcBoundBox(m_areaidx);


	boundbox = face.GetBound();
}




void TNMArea::GetFaceCenter(unsigned short faceidx, TVector& center) // FUNCTION: SHH 0x1089db50
{
	TNMFace& face = m_FaceList.At(faceidx);

	if (face.GetCenter() == TVector(FLT_MIN, FLT_MIN, FLT_MIN))
		center = face.GetCenter();

	// Retail recomputes the centroid after reading the cached value.
	center.Zero();
	unsigned int vertidxs[TNMFace::EDGE_COUNT];
	GetUniqueFaceVerts(faceidx, vertidxs);

	for (unsigned int i = 0; i < TNMFace::EDGE_COUNT; ++i)
		center += m_VertList[vertidxs[i]];
	center /= 3.0f;

	face.SetCenter(center);
}









void TNMArea::DistToFace(const TVector& point, unsigned short faceidx, float& dist) // FUNCTION: SHH 0x1089dcf0
{

	unsigned int vertidxs[TNMFace::EDGE_COUNT];
	GetUniqueFaceVerts(faceidx, vertidxs);

	TVector verts[TNMFace::EDGE_COUNT];
	verts[0] = m_VertList[vertidxs[0]];
	verts[1] = m_VertList[vertidxs[1]];
	verts[2] = m_VertList[vertidxs[2]];

	TPlane faceplane;
	faceplane.Compute(verts[0], verts[1], verts[2], 0.0f);
	dist = faceplane.DistanceToPlane(point);
}



bool TNMArea::PointInFace(const TVector& point, unsigned short faceidx, float& dist) // STUB: SHH 0x1089de40 // The cross product, dot product and plane temporary use different helper boundaries.
{

	TBoundBox facebound;
	GetFaceBoundBox(faceidx, facebound);

	if (facebound.Contains2D_XZ(point, 0.0f))
	{
		unsigned int vertidxs[TNMFace::EDGE_COUNT];
		GetUniqueFaceVerts(faceidx, vertidxs);

		TVector verts[TNMFace::EDGE_COUNT];
		verts[0] = m_VertList[vertidxs[0]];
		verts[1] = m_VertList[vertidxs[1]];
		verts[2] = m_VertList[vertidxs[2]];

		TPlane faceplane;
		faceplane.Compute(verts[0], verts[1], verts[2], 0.0f);
		for (unsigned char i = 0; i < TNMFace::EDGE_COUNT; ++i)
		{
			TVector vStart;
			TVector vEnd;
			vStart.Set(verts[i]);
			vEnd.Set(verts[i + 1 == TNMFace::EDGE_COUNT ? 0 : i + 1]);

			TPlane edgePlane;
			edgePlane.n = TVectorP(TVector(faceplane.n) % (vEnd - vStart));
			edgePlane.n.Normalize();
			edgePlane.d = vStart ^ TVector(edgePlane.n);
			float fEdgeDist = (TVector(edgePlane.n) ^ point) - edgePlane.d;

			if (fEdgeDist > 0.1f)
			{
				dist = (m_FaceList[faceidx].GetCenter() - point).LengthSquared();
				return false;
			}
		}

		dist = faceplane.DistanceToPlane(point);
		return true;
	}

	dist = (m_FaceList[faceidx].GetCenter() - point).LengthSquared();
	return false;
}











void TNMArea::GetNearestFaces(const TVector& location, TArray<unsigned short>& dFaceIdxList, unsigned short& nearestface, float& fNearestDist, const TVector& vUpVector, bool bStrict) // FUNCTION: SHH 0x1089e320
{

	fNearestDist = FLT_MAX;
	nearestface = TNMEdge::INVALID_INDEX;
	float fNearestDistOutside = FLT_MAX;
	unsigned short nearestFaceOutside = TNMEdge::INVALID_INDEX;

	unsigned short nSector = FindSector(location);
	unsigned short nAbove = FindNeighboringSector(nSector, vUpVector);
	unsigned short nBelow = FindNeighboringSector(nSector, -vUpVector);

	GetNearestFaceInSector(nSector, location, nearestface, nearestFaceOutside, fNearestDist, fNearestDistOutside, dFaceIdxList);
	GetNearestFaceInSector(nAbove, location, nearestface, nearestFaceOutside, fNearestDist, fNearestDistOutside, dFaceIdxList);
	GetNearestFaceInSector(nBelow, location, nearestface, nearestFaceOutside, fNearestDist, fNearestDistOutside, dFaceIdxList);

	if (nearestface == TNMEdge::INVALID_INDEX)
	{
		while (true)
		{
			nBelow = FindNeighboringSector(nBelow, -vUpVector);
			if (nBelow == TNMEdge::INVALID_INDEX)
				break;
			GetNearestFaceInSector(nBelow, location, nearestface, nearestFaceOutside, fNearestDist, fNearestDistOutside, dFaceIdxList);
		}
	}

	if (!bStrict && nearestface == TNMEdge::INVALID_INDEX && nearestFaceOutside != TNMEdge::INVALID_INDEX)
	{
		nearestface = nearestFaceOutside;
		fNearestDist = fNearestDistOutside;
	}
}












unsigned short TNMArea::FindNeighboringSector(unsigned short nThisSector, const TVector& vDir) // STUB: SHH 0x1089e5a0 // The neighboring-sector search emits different vector helper calls.
{
	if (nThisSector == TNMEdge::INVALID_INDEX)
		return TNMEdge::INVALID_INDEX;

	TVector vCenter = m_AreaSectors.At(nThisSector).GetCenter();
	unsigned short nNearestSector = TNMEdge::INVALID_INDEX;
	float fNearestDist = FLT_MAX;
	for (unsigned short i = 0; i < m_AreaSectors.Length(); ++i)
	{
		const TBoundBox& bounds = m_AreaSectors.At(i);
		TVector vOffset = TVector((bounds.m_vMax + bounds.m_vMin) * 0.5f) - vCenter;
		if ((vOffset.Normal() ^ vDir) > 0.95f)
		{
			float fDist = vOffset.LengthSquared();
			if (fDist < fNearestDist)
			{
				nNearestSector = i;
				fNearestDist = fDist;
			}
		}
	}
	return nNearestSector;
}











void TNMArea::GetNearestFaceInSector(unsigned short nSector, const TVector& vLocation, unsigned short& nearestFace, unsigned short& nearestFaceOutside, float& fNearestDist, float& fNearestDistOutside, TArray<unsigned short>& dFaceIdxList) // FUNCTION: SHH 0x1089e710
{
	if (nSector == TNMEdge::INVALID_INDEX)
		return;

	for (int i = 0; i < m_SectorList[nSector].m_FaceList.Length(); ++i)
	{
		unsigned short faceidx = m_SectorList[nSector].m_FaceList.At(i);
		float fDistToFace = FLT_MAX;
		if (PointInFace(vLocation, faceidx, fDistToFace))
		{
			dFaceIdxList.Add(faceidx);
			if (MAbs(fDistToFace) < fNearestDist)
			{
				nearestFace = faceidx;
				fNearestDist = MAbs(fDistToFace);
			}
		}
		else
		{
			if (MAbs(fDistToFace) < fNearestDistOutside)
			{
				nearestFaceOutside = faceidx;
				fNearestDistOutside = fDistToFace;
			}
		}
	}
}







void TNMArea::GetFaceEdges(unsigned short faceidx, TLineSegment* pEdges, unsigned short* pEdgeIdxs) // STUB: SHH 0x1089e8c0 // Edge index clamping and temporary spills differ.
{
	TNMFace* face = GetFace(faceidx);
	for (unsigned int i = 0; i < TNMFace::EDGE_COUNT; ++i)
	{
		unsigned short edgeidx = face->GetEdgeIdx(i);
		if (pEdgeIdxs)
			pEdgeIdxs[i] = edgeidx;

		TNMEdge* edge = GetEdge(edgeidx);
		unsigned int vert1 = edge->m_nV[0];
		unsigned int vert2 = edge->m_nV[1];
		if (pEdges)
			pEdges[i].SetWithEndPoints(m_VertList.At(vert1), m_VertList.At(vert2));
	}
}





void TNMArea::GetNearestEdge(const TVector& location, unsigned short& nearestedge, float& fNearestDist) const // STUB: SHH 0x1089ea00 // The edge distance calculation expands vector helpers differently.
{

	fNearestDist = FLT_MAX;
	nearestedge = TNMEdge::INVALID_INDEX;

	for (unsigned short edgeidx = 0; edgeidx < m_EdgeList.Length(); ++edgeidx)
	{
		unsigned int v1 = m_EdgeList.At(edgeidx).m_nV[0];
		unsigned int v2 = m_EdgeList.At(edgeidx).m_nV[1];
		TVector vEdge = m_VertList.At(v2) - m_VertList.At(v1);
		float fLength = vEdge.Length();
		TVector vToPoint = location - m_VertList.At(v1);
		TVector vDir = vEdge.Normal();
		float fAlong = vToPoint ^ vDir;
		if (fAlong < 0.0f || fAlong > fLength)
			continue;

		float fDist = (vToPoint - vDir * fAlong).LengthSquared();
		if (fDist < fNearestDist)
		{
			fNearestDist = fDist;
			nearestedge = edgeidx;
		}
	}
}








void TNMArea::GetConnectedEdgesAtVert(unsigned int vertidx, TArray<unsigned short>& EdgeList) const // FUNCTION: SHH 0x1089ec00
{
	if (vertidx < 0 || vertidx >= static_cast<unsigned int>(m_VertEdgeList.Length()))
		return;

	EdgeList.Add(m_VertEdgeList.At(vertidx));
}




TNMEdgeAtr* TNMArea::CreateEdgeAttribute(unsigned short edgeidx) // STUB: SHH 0x1089ec50 // The edge attribute temporary uses different stack slots.
{
	TNMEdgeAtr* pAtr = GetEdgeAttribute(edgeidx);
	TNMEdge* pEdge = GetEdge(edgeidx);

	if (pAtr && pEdge)
	{
		pEdge->SetAtrIdx(m_EdgeAtrList.Add(*pAtr));
		return GetEdgeAttribute(edgeidx);
	}

	return 0;
}




unsigned short TNMArea::FindOrAddFaceAttribute(TSurfaceOptions& faceopt) // FUNCTION: SHH 0x1089ece0
{
	TNMFaceAtr attrib(faceopt);

	for (unsigned short atridx = 0; atridx < m_FaceAtrList.Length(); ++atridx)
	{
		if (attrib == m_FaceAtrList[atridx])
			return atridx;
	}

	return m_FaceAtrList.Add(attrib);
}




unsigned short TNMArea::FindOrAddEdgeAttribute(TEdgeOptions& edgeopt) // STUB: SHH 0x1089ed80 // The edge option temporary uses a different exception frame offset.
{
	TNMEdgeAtr attrib(edgeopt);

	for (unsigned short atridx = 0; atridx < m_EdgeAtrList.Length(); ++atridx)
	{
		if (attrib == m_EdgeAtrList[atridx])
			return atridx;
	}

	return m_EdgeAtrList.Add(attrib);
}



unsigned int TNMArea::FindOrAddVertIndex(const TVector& v) // FUNCTION: SHH 0x1089ee60
{


	for (unsigned int vertidx = 0; vertidx < static_cast<unsigned int>(m_VertList.Length()); ++vertidx)
	{
		if (v.x == m_VertList[vertidx].x && v.y == m_VertList[vertidx].y && v.z == m_VertList[vertidx].z)
			return vertidx;
	}

	unsigned int vertidx = m_VertList.Add(v);
	return vertidx;
}


unsigned short TNMArea::FindOrAddEdgeIndex(const TNMEdge& e) // STUB: SHH 0x1089ef50 // The retail diagnostic store and edge fallback have different control flow.
{
	for (unsigned short edgeidx = 0; edgeidx < m_EdgeList.Length(); ++edgeidx)
	{
		if (e == m_EdgeList[edgeidx])
		{
			if (m_EdgeList[edgeidx].AddAreaFace(e.GetAreaFace1()))
				return edgeidx;

			Warning(WARNING_LevelDesign, "BAD NAV MESH: More than two nav mesh faces are sharing the same edge!!!");
		}
	}

	unsigned short edgeidx = m_EdgeList.Add(e);
	return edgeidx;
}















void TNMArea::BuildArea(const unsigned char areaIdx, const TArray<TVector>& inVerts, TArray<TSurfaceOptions>& faceopts, TArray<TEdgeOptions>& edgeopts) // STUB: SHH 0x1089f120 // Face constructor expansion and edge index staging differ.
{
	TArray<TNMFace>& areaFaces = m_FaceList;
	areaFaces.Clear();

	int faceidx = 0;
	unsigned int vertidx = 0;
	for (unsigned int i = 0; i < static_cast<unsigned int>(inVerts.Length() / TNMFace::EDGE_COUNT); ++i)
	{
		if (!faceopts.At(faceidx).IsNavMesh())
		{
			++faceidx;
			vertidx += TNMFace::EDGE_COUNT;
			continue;
		}

		TNMFace face;
		unsigned short thisFace = areaFaces.Add(face);
		areaFaces.At(thisFace).SetAtrIdx(FindOrAddFaceAttribute(faceopts[faceidx]));
		++faceidx;

		unsigned int v1 = FindOrAddVertIndex(inVerts[i * TNMFace::EDGE_COUNT]);
		unsigned int v2 = FindOrAddVertIndex(inVerts[i * TNMFace::EDGE_COUNT + 1]);
		unsigned int v3 = FindOrAddVertIndex(inVerts[i * TNMFace::EDGE_COUNT + 2]);

		unsigned short attr1 = FindOrAddEdgeAttribute(edgeopts[vertidx]); ++vertidx;
		unsigned short attr2 = FindOrAddEdgeAttribute(edgeopts[vertidx]); ++vertidx;
		unsigned short attr3 = FindOrAddEdgeAttribute(edgeopts[vertidx]); ++vertidx;

		TNMEdge edge1(v1, v2, thisFace, TNMEdge::INVALID_INDEX, areaIdx, static_cast<unsigned char>(-1), attr1);
		TNMEdge edge2(v2, v3, thisFace, TNMEdge::INVALID_INDEX, areaIdx, static_cast<unsigned char>(-1), attr2);
		TNMEdge edge3(v3, v1, thisFace, TNMEdge::INVALID_INDEX, areaIdx, static_cast<unsigned char>(-1), attr3);

		unsigned short edgeidx1 = FindOrAddEdgeIndex(edge1);
		unsigned short edgeidx2 = FindOrAddEdgeIndex(edge2);
		unsigned short edgeidx3 = FindOrAddEdgeIndex(edge3);
		areaFaces.At(thisFace).SetEdgeIdxs(edgeidx1, edgeidx2, edgeidx3);
	}
}












// Compiler-generated in this object:
// STUB: SHH 0x108a1090 ??1TNMFaceSector@@QAE@XZ // The destructor calls the shared member cleanup with different code.
// FUNCTION: SHH 0x108a1840 ??1TNMEdgeAtr@@QAE@XZ
// STUB: SHH 0x108a2f00 ??_E?$TArray@UTBoundBox@@@@UAEPAXI@Z // The deleting destructor differs in its cleanup sequence.
// FUNCTION: SHH 0x108a2f40 ??0TNMFace@@QAE@ABU0@@Z
// STUB: SHH 0x108a3070 ??0TNMFaceAtr@@QAE@ABU0@@Z // The face attribute copy expands its vector and string members differently.
// STUB: SHH 0x108a31b0 ??0TNMEdgeAtr@@QAE@ABU0@@Z // The compiler does not emit this out-of-line edge attribute copy constructor.
// STUB: SHH 0x108a5fe0 ??4TNMFaceAtr@@QAEAAU0@ABU0@@Z // The compiler does not emit this out-of-line face attribute assignment.
// STUB: SHH 0x108a60f0 ??4TNMEdgeAtr@@QAEAAU0@ABU0@@Z // The compiler does not emit this out-of-line edge attribute assignment.

TNMEdgeAtr* TNMArea::GetEdgeAttribute(unsigned short edgeidx) // FUNCTION: SHH 0x108a1180
{
	return edgeidx != TNMEdge::INVALID_INDEX && m_EdgeList.At(edgeidx).GetAtrIdx() != TNMEdge::INVALID_INDEX
		? &m_EdgeAtrList.At(m_EdgeList.At(edgeidx).GetAtrIdx()) : 0;
}

// Header-owned functions emitted by this object.
// FUNCTION: SHH 0x108a01b0 ?Add@TBoundBox@@QAEXABU1@@Z
// FUNCTION: SHH 0x108a02c0 ?Inflate@TBoundBox@@QAEXABUTVector@@@Z
// STUB: SHH 0x108a0360 ?SplitOct@TBoundBox@@QBEXPAU1@@Z // The octant corner ordering and bound construction remain unresolved.
// FUNCTION: SHH 0x108a10b0 ?Contains2D_XZ@TBoundBox@@QBE_NABUTVector@@M@Z
// FUNCTION: SHH 0x108a1230 ??0TNMFaceAtr@@QAE@AAUTSurfaceOptions@@@Z
// FUNCTION: SHH 0x108a1360 ??8@YA_NABUTNMFaceAtr@@0@Z
// FUNCTION: SHH 0x108a1610 ??0TNMEdgeAtr@@QAE@AAUTEdgeOptions@@@Z
// FUNCTION: SHH 0x108a1710 ??8@YA_NABUTNMEdgeAtr@@0@Z
// FUNCTION: SHH 0x108a1860 ??8@YA_NABUTNMEdge@@0@Z
// FUNCTION: SHH 0x108a1980 ??0TNMFace@@QAE@XZ
// FUNCTION: SHH 0x108a1af0 ??1TNMFace@@QAE@XZ
// FUNCTION: SHH 0x108a1b10 ?Contains@?$TArray@G@@QBE_NABG@Z
// STUB: SHH 0x108a1b70 ??1?$TArray@UTBoundBox@@@@UAE@XZ // The shared array emits different heap cleanup or unwind referents.
// STUB: SHH 0x108a1c60 ?Reset@?$TArray@UTBoundBox@@@@QAEXXZ // The shared array emits different heap cleanup or unwind referents.
// FUNCTION: SHH 0x108a1d10 ?OnHeapSwitch@?$TArray@UTBoundBox@@@@UAEXXZ
// STUB: SHH 0x108a1d50 ?OnHeapReset@?$TArray@UTBoundBox@@@@UAEXXZ // The shared array emits different heap cleanup or unwind referents.
// FUNCTION: SHH 0x108a1e10 ?SetLength@?$TArray@UTBoundBox@@@@QAEXHABUTBoundBox@@@Z
// STUB: SHH 0x108a1f50 ?Add@?$TArray@UTBoundBox@@@@QAEHABUTBoundBox@@@Z // The shared array emits different element construction and insertion code.
// STUB: SHH 0x108a2150 ?Remove@?$TArray@UTBoundBox@@@@QAE_NH@Z // The shared array emits different element removal and move code.
// STUB: SHH 0x108a21c0 ?Add@?$TArray@UTNMFaceSector@@@@QAEHABUTNMFaceSector@@@Z // The shared array emits different element construction and insertion code.
// STUB: SHH 0x108a2390 ?Remove@?$TArray@UTNMFaceSector@@@@QAE_NH@Z // The shared array emits different element removal and move code.
// STUB: SHH 0x108a2400 ?Add@?$TArray@UTNMEdge@@@@QAEHABUTNMEdge@@@Z // The shared array emits different element construction and insertion code.
// FUNCTION: SHH 0x108a25a0 ?Clear@?$TArray@UTNMFace@@@@QAEXXZ
// STUB: SHH 0x108a2630 ?Add@?$TArray@UTNMFace@@@@QAEHABUTNMFace@@@Z // The shared array emits different element construction and insertion code.
// STUB: SHH 0x108a2880 ?Add@?$TArray@UTNMFaceAtr@@@@QAEHABUTNMFaceAtr@@@Z // The shared array emits different element construction and insertion code.
// STUB: SHH 0x108a2ac0 ?Add@?$TArray@UTNMEdgeAtr@@@@QAEHABUTNMEdgeAtr@@@Z // The shared array emits different element construction and insertion code.
// FUNCTION: SHH 0x108a2c80 ?Clear@?$TArray@U?$TArray@G@@@@QAEXXZ
// STUB: SHH 0x108a2d40 ?Add@?$TArray@U?$TArray@G@@@@QAEHABU?$TArray@G@@@Z // The shared array emits different element construction and insertion code.
// STUB: SHH 0x108a3230 ??0?$TArray@G@@QAE@ABU0@@Z // The compiler does not emit this out-of-line array copy constructor.
// FUNCTION: SHH 0x108a3300 ?At@?$TArray@UTBoundBox@@@@QAEAAUTBoundBox@@H@Z
// STUB: SHH 0x108a33f0 ?Erase@?$TArray@UTBoundBox@@@@QAEXPAUTBoundBox@@0@Z // The shared array emits different element removal and move code.
// FUNCTION: SHH 0x108a34f0 ?Expand@?$TArray@UTBoundBox@@@@AAEXH@Z
// STUB: SHH 0x108a3590 ?MoveToNewBuffer@?$TArray@UTBoundBox@@@@AAEXXZ // The shared array buffer migration emits different copy and release code.
// FUNCTION: SHH 0x108a3660 ?At@?$TArray@UTNMFaceSector@@@@QAEAAUTNMFaceSector@@H@Z
// STUB: SHH 0x108a3750 ?Erase@?$TArray@UTNMFaceSector@@@@QAEXPAUTNMFaceSector@@0@Z // The shared array emits different element removal and move code.
// FUNCTION: SHH 0x108a3830 ?Expand@?$TArray@UTNMFaceSector@@@@AAEXH@Z
// FUNCTION: SHH 0x108a38d0 ?MoveToNewBuffer@?$TArray@UTNMFaceSector@@@@AAEXXZ
// STUB: SHH 0x108a3950 ??$Destroy@PAUTNMFaceSector@@@opt@@YAXPAUTNMFaceSector@@0@Z // The destruction loop differs in its element helper call and iteration.
// FUNCTION: SHH 0x108a39b0 ?At@?$TArray@UTVector@@@@QBEABUTVector@@H@Z
// FUNCTION: SHH 0x108a3aa0 ?At@?$TArray@UTNMEdge@@@@QBEABUTNMEdge@@H@Z
// FUNCTION: SHH 0x108a3b90 ?Expand@?$TArray@UTNMEdge@@@@AAEXH@Z
// FUNCTION: SHH 0x108a3c30 ?MoveToNewBuffer@?$TArray@UTNMEdge@@@@AAEXXZ
// FUNCTION: SHH 0x108a3d20 ?Expand@?$TArray@UTNMFace@@@@AAEXH@Z
// FUNCTION: SHH 0x108a3dc0 ?MoveToNewBuffer@?$TArray@UTNMFace@@@@AAEXXZ
// STUB: SHH 0x108a3e40 ??$Destroy@PAUTNMFace@@@opt@@YAXPAUTNMFace@@0@Z // The destruction loop differs in its element helper call and iteration.
// FUNCTION: SHH 0x108a3eb0 ?At@?$TArray@UTNMFaceAtr@@@@QAEAAUTNMFaceAtr@@H@Z
// FUNCTION: SHH 0x108a3fa0 ?Expand@?$TArray@UTNMFaceAtr@@@@AAEXH@Z
// STUB: SHH 0x108a4040 ?MoveToNewBuffer@?$TArray@UTNMFaceAtr@@@@AAEXXZ // The shared array buffer migration emits different copy and release code.
// FUNCTION: SHH 0x108a40c0 ?Expand@?$TArray@UTNMEdgeAtr@@@@AAEXH@Z
// STUB: SHH 0x108a4160 ?MoveToNewBuffer@?$TArray@UTNMEdgeAtr@@@@AAEXXZ // The shared array buffer migration emits different copy and release code.
// FUNCTION: SHH 0x108a41e0 ?At@?$TArray@U?$TArray@G@@@@QAEAAU?$TArray@G@@H@Z
// FUNCTION: SHH 0x108a42d0 ?At@?$TArray@U?$TArray@G@@@@QBEABU?$TArray@G@@H@Z
// STUB: SHH 0x108a43c0 ?SetAllocLength@?$TArray@U?$TArray@G@@@@QAEXH@Z // The shared array emits different growth and cleanup branches.
// FUNCTION: SHH 0x108a4520 ?Expand@?$TArray@U?$TArray@G@@@@AAEXH@Z
// FUNCTION: SHH 0x108a45c0 ?MoveToNewBuffer@?$TArray@U?$TArray@G@@@@AAEXXZ
// FUNCTION: SHH 0x108a4640 ?At@?$TArray@UTSurfaceOptions@@@@QAEAAUTSurfaceOptions@@H@Z
// FUNCTION: SHH 0x108a4740 ?At@?$TArray@UTEdgeOptions@@@@QAEAAUTEdgeOptions@@H@Z
// STUB: SHH 0x108a4830 ??4?$TArray@G@@QAEAAU0@ABU0@@Z // The shared array assignment emits different element copy or cleanup code.
// STUB: SHH 0x108a4910 ?SetAllocLength@?$TArray@UTBoundBox@@@@QAEXH@Z // The shared array emits different growth and cleanup branches.
// STUB: SHH 0x108a4b00 ?Allocate@?$TArray@UTBoundBox@@@@CAPAUTBoundBox@@H@Z // The shared array allocation uses a different branch and size calculation.
// STUB: SHH 0x108a4b50 ?SetAllocLength@?$TArray@UTNMFaceSector@@@@QAEXH@Z // The shared array emits different growth and cleanup branches.
// STUB: SHH 0x108a4cc0 ?Allocate@?$TArray@UTNMFaceSector@@@@CAPAUTNMFaceSector@@H@Z // The shared array allocation uses a different branch and size calculation.
// FUNCTION: SHH 0x108a4d10 ??$UninitializedCopy@PAUTNMFaceSector@@PAU1@@opt@@YAXPAUTNMFaceSector@@00@Z
// STUB: SHH 0x108a4dd0 ?SetAllocLength@?$TArray@UTNMEdge@@@@QAEXH@Z // The shared array emits different growth and cleanup branches.
// FUNCTION: SHH 0x108a5030 ?Erase@?$TArray@UTNMEdge@@@@QAEXPAUTNMEdge@@0@Z
// STUB: SHH 0x108a5150 ?Allocate@?$TArray@UTNMEdge@@@@CAPAUTNMEdge@@H@Z // The shared array allocation uses a different branch and size calculation.
// STUB: SHH 0x108a51a0 ?SetAllocLength@?$TArray@UTNMFace@@@@QAEXH@Z // The shared array emits different growth and cleanup branches.
// FUNCTION: SHH 0x108a5310 ?Erase@?$TArray@UTNMFace@@@@QAEXPAUTNMFace@@0@Z
// STUB: SHH 0x108a5400 ?Allocate@?$TArray@UTNMFace@@@@CAPAUTNMFace@@H@Z // The shared array allocation uses a different branch and size calculation.
// FUNCTION: SHH 0x108a5450 ??$UninitializedCopy@PAUTNMFace@@PAU1@@opt@@YAXPAUTNMFace@@00@Z
// STUB: SHH 0x108a5510 ?SetAllocLength@?$TArray@UTNMFaceAtr@@@@QAEXH@Z // The shared array emits different growth and cleanup branches.
// STUB: SHH 0x108a56c0 ?Erase@?$TArray@UTNMFaceAtr@@@@QAEXPAUTNMFaceAtr@@0@Z // The shared array emits different element removal and move code.
// STUB: SHH 0x108a57c0 ?Allocate@?$TArray@UTNMFaceAtr@@@@CAPAUTNMFaceAtr@@H@Z // The shared array allocation uses a different branch and size calculation.
// STUB: SHH 0x108a5810 ??$UninitializedCopy@PAUTNMFaceAtr@@PAU1@@opt@@YAXPAUTNMFaceAtr@@00@Z // The shared helper emits different element copy or construction code.
// STUB: SHH 0x108a58d0 ?SetAllocLength@?$TArray@UTNMEdgeAtr@@@@QAEXH@Z // The shared array emits different growth and cleanup branches.
// STUB: SHH 0x108a5a80 ?Erase@?$TArray@UTNMEdgeAtr@@@@QAEXPAUTNMEdgeAtr@@0@Z // The shared array emits different element removal and move code.
// FUNCTION: SHH 0x108a5b60 ??$Destroy@PAUTNMEdgeAtr@@@opt@@YAXPAUTNMEdgeAtr@@0@Z
// STUB: SHH 0x108a5bd0 ?Allocate@?$TArray@UTNMEdgeAtr@@@@CAPAUTNMEdgeAtr@@H@Z // The shared array allocation uses a different branch and size calculation.
// STUB: SHH 0x108a5c20 ??$UninitializedCopy@PAUTNMEdgeAtr@@PAU1@@opt@@YAXPAUTNMEdgeAtr@@00@Z // The shared helper emits different element copy or construction code.
// FUNCTION: SHH 0x108a5ce0 ?Erase@?$TArray@U?$TArray@G@@@@QAEXPAU?$TArray@G@@0@Z
// STUB: SHH 0x108a5e00 ?Allocate@?$TArray@U?$TArray@G@@@@CAPAU?$TArray@G@@H@Z // The shared array allocation uses a different branch and size calculation.
// FUNCTION: SHH 0x108a5e50 ??$UninitializedCopy@PAU?$TArray@G@@PAU1@@opt@@YAXPAU?$TArray@G@@00@Z
// FUNCTION: SHH 0x108a5f10 ??$Move@PAU?$TArray@G@@PAU1@@opt@@YAXPAU?$TArray@G@@00@Z
// STUB: SHH 0x108a6170 ?Reset@?$TArray@G@@QAEXXZ // The shared array emits different heap cleanup or unwind referents.
// STUB: SHH 0x108a6220 ??$Move@PAUTNMFaceAtr@@PAU1@@opt@@YAXPAUTNMFaceAtr@@00@Z // The shared helper emits different element copy or construction code.
// STUB: SHH 0x108a62e0 ??$MoveOpt@PAUTNMFaceSector@@PAU1@@detail@opt@@YAXPAUTNMFaceSector@@00U?$IsPODTag@$0A@@01@@Z // The shared helper emits different element copy or construction code.
// STUB: SHH 0x108a63b0 ??$MoveOpt@PAUTNMFace@@PAU1@@detail@opt@@YAXPAUTNMFace@@00U?$IsPODTag@$0A@@01@@Z // The shared helper emits different element copy or construction code.
// STUB: SHH 0x108a6480 ??$MoveOpt@PAUTNMEdgeAtr@@PAU1@@detail@opt@@YAXPAUTNMEdgeAtr@@00U?$IsPODTag@$0A@@01@@Z // The shared helper emits different element copy or construction code.
// STUB: SHH 0x108a6550 ??$placement_new@UTNMEdgeAtr@@U1@@@YAPAUTNMEdgeAtr@@PAXABU0@@Z // The shared helper emits different element copy or construction code.

template TArray<TBoundBox>::~TArray();
template void TArray<TBoundBox>::Reset();
template void TArray<TBoundBox>::OnHeapSwitch();
template void TArray<TBoundBox>::OnHeapReset();
template void TArray<TBoundBox>::SetLength(int nElement, const TBoundBox& value);
template int TArray<TBoundBox>::Add(const TBoundBox& value);
template bool TArray<TBoundBox>::Remove(int i);
template int TArray<TNMFaceSector>::Add(const TNMFaceSector& value);
template bool TArray<TNMFaceSector>::Remove(int i);
template int TArray<TNMEdge>::Add(const TNMEdge& value);
template void TArray<TNMFace>::Clear();
template int TArray<TNMFace>::Add(const TNMFace& value);
template int TArray<TNMFaceAtr>::Add(const TNMFaceAtr& value);
template TArray<unsigned short>::TArray(const TArray<unsigned short>& srcArray);
template void TArray<TBoundBox>::Erase(TBoundBox* first, TBoundBox* last);
template void TArray<TBoundBox>::Expand(int newCount);
template void TArray<TBoundBox>::MoveToNewBuffer();
template TNMFaceSector& TArray<TNMFaceSector>::At(int _idx);
template void TArray<TNMFaceSector>::Erase(TNMFaceSector* first, TNMFaceSector* last);
template void TArray<TNMFaceSector>::Expand(int newCount);
template void TArray<TNMFaceSector>::MoveToNewBuffer();
template void opt::Destroy<TNMFaceSector *>(TNMFaceSector* first, TNMFaceSector* last);
template const TVector& TArray<TVector>::At(int _idx) const;
template const TNMEdge& TArray<TNMEdge>::At(int _idx) const;
template void TArray<TNMEdge>::Expand(int newCount);
template void TArray<TNMEdge>::MoveToNewBuffer();
template void TArray<TNMFace>::Expand(int newCount);
template void TArray<TNMFace>::MoveToNewBuffer();
template void opt::Destroy<TNMFace *>(TNMFace* first, TNMFace* last);
template TNMFaceAtr& TArray<TNMFaceAtr>::At(int _idx);
template void TArray<TNMFaceAtr>::Expand(int newCount);
template void TArray<TNMFaceAtr>::MoveToNewBuffer();
template void TArray<TBoundBox>::SetAllocLength(int nElement);
template TBoundBox* TArray<TBoundBox>::Allocate(int numElements);
template void TArray<TNMFaceSector>::SetAllocLength(int nElement);
template TNMFaceSector* TArray<TNMFaceSector>::Allocate(int numElements);
template void opt::UninitializedCopy<TNMFaceSector *,TNMFaceSector *>(TNMFaceSector* first, TNMFaceSector* last, TNMFaceSector* where);
template void TArray<TNMEdge>::SetAllocLength(int nElement);
template void TArray<TNMEdge>::Erase(TNMEdge* first, TNMEdge* last);
template TNMEdge* TArray<TNMEdge>::Allocate(int numElements);
template void TArray<TNMFace>::SetAllocLength(int nElement);
template void TArray<TNMFace>::Erase(TNMFace* first, TNMFace* last);
template TNMFace* TArray<TNMFace>::Allocate(int numElements);
template void opt::UninitializedCopy<TNMFace *,TNMFace *>(TNMFace* first, TNMFace* last, TNMFace* where);
template void TArray<TNMFaceAtr>::SetAllocLength(int nElement);
template void TArray<TNMFaceAtr>::Erase(TNMFaceAtr* first, TNMFaceAtr* last);
template TNMFaceAtr* TArray<TNMFaceAtr>::Allocate(int numElements);
template void opt::UninitializedCopy<TNMFaceAtr *,TNMFaceAtr *>(TNMFaceAtr* first, TNMFaceAtr* last, TNMFaceAtr* where);
template void opt::Move<TNMFaceAtr *,TNMFaceAtr *>(TNMFaceAtr* first, TNMFaceAtr* last, TNMFaceAtr* where);
template void opt::detail::MoveOpt<TNMFaceSector *,TNMFaceSector *>(TNMFaceSector* first, TNMFaceSector* last, TNMFaceSector* where, opt::detail::IsPODTag<0>);
template void opt::detail::MoveOpt<TNMFace *,TNMFace *>(TNMFace* first, TNMFace* last, TNMFace* where, opt::detail::IsPODTag<0>);
template TNMEdgeAtr* placement_new<TNMEdgeAtr,TNMEdgeAtr>(void* where, const TNMEdgeAtr& a1);

TNMFaceAtr::TNMFaceAtr(TSurfaceOptions& surfaceopt)
{
	for (int i = 0; i < surfaceopt.m_NavFaceFlags.Length(); ++i)
	{
		if (surfaceopt.m_NavFaceFlags[i])
			m_Flags.Set(i);
	}
	for (int i = 0; i < surfaceopt.m_dCharacterDisallowFlags.Length(); ++i)
	{
		if (surfaceopt.m_dCharacterDisallowFlags[i])
			m_DisallowCharFlags.Set(i);
	}
}

TNMEdgeAtr::TNMEdgeAtr(TEdgeOptions& edgeopt)
{
	for (int i = 0; i < edgeopt.m_NavEdgeFlags.Length(); ++i)
	{
		if (edgeopt.m_NavEdgeFlags[i])
			m_Flags.Set(i);
	}

	m_Cost = edgeopt.m_fCost;
	m_Link1 = edgeopt.m_link1;
}

bool operator==(const TNMEdge& e1, const TNMEdge& e2)
{
	bool bEqual = false;
	if (((e1.m_nV[0] == e2.m_nV[0] && e1.m_nV[1] == e2.m_nV[1])
			|| (e1.m_nV[0] == e2.m_nV[1] && e1.m_nV[1] == e2.m_nV[0]))
		&& ((e1.m_areaface[0].GetAreaIndex() == e2.m_areaface[0].GetAreaIndex()
				&& e1.m_areaface[1].GetAreaIndex() == e2.m_areaface[1].GetAreaIndex())
			|| (e1.m_areaface[0].GetAreaIndex() == e2.m_areaface[1].GetAreaIndex()
				&& e1.m_areaface[1].GetAreaIndex() == e2.m_areaface[0].GetAreaIndex()))
		&& e1.m_nEdgeAtrIdx == e2.m_nEdgeAtrIdx)
		bEqual = true;
	return bEqual;
}

TNMFace::TNMFace()
	: m_nFaceAtrIdx(TNMEdge::INVALID_INDEX), m_center(FLT_MIN, FLT_MIN, FLT_MIN),
	  m_faceFlags(0), m_fBlockerStatusChangeTime(0.0f)
{
	m_edgeindex[0] = TNMEdge::INVALID_INDEX;
	m_edgeindex[1] = TNMEdge::INVALID_INDEX;
	m_edgeindex[2] = TNMEdge::INVALID_INDEX;
	m_walledges[0] = EdgeCoplanar;
	m_walledges[1] = EdgeCoplanar;
	m_walledges[2] = EdgeCoplanar;
}

TNMFace::~TNMFace()
{
}

void TBoundBox::Add(const TBoundBox& bb)
{
	AddPoint(TVector(bb.m_vMin));
	AddPoint(TVector(bb.m_vMax));
}

void TBoundBox::Inflate(const TVector& vInflate)
{
	m_vMin -= TVectorP(vInflate);
	m_vMax += TVectorP(vInflate);
}

bool TBoundBox::Contains2D_XZ(const TVector& vPoint, float fExtend) const
{
	return vPoint.x >= m_vMin.x - fExtend && vPoint.x <= m_vMax.x + fExtend
		&& vPoint.z >= m_vMin.z - fExtend && vPoint.z <= m_vMax.z + fExtend;
}

template TSurfaceOptions& TArray<TSurfaceOptions>::At(int _idx);
template TEdgeOptions& TArray<TEdgeOptions>::At(int _idx);


bool operator==(const TNMFaceAtr& fa1, const TNMFaceAtr& fa2)
{
	bool bEqual = false;
	bEqual = (fa1.m_vertspace == fa2.m_vertspace);
	bEqual &= (fa1.m_Flags == fa2.m_Flags);
	bEqual &= (fa1.m_DisallowCharFlags == fa2.m_DisallowCharFlags);
	bEqual &= (fa1.m_windforce == fa2.m_windforce);
	bEqual &= (fa1.m_surfaceforce == fa2.m_surfaceforce);
	bEqual &= (fa1.m_pAdvNavObj == fa2.m_pAdvNavObj);
	return bEqual;
}

bool operator==(const TNMEdgeAtr& ea1, const TNMEdgeAtr& ea2)
{
	bool bEqual = false;
	bEqual = (ea1.m_Flags == ea2.m_Flags);
	bEqual &= (ea1.m_Cost == ea2.m_Cost);
	bEqual &= (ea1.m_Link1 == ea2.m_Link1);
	return bEqual;
}
