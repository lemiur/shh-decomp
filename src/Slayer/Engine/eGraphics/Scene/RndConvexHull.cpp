#include "RndConvexHull.h"
#include "../../../Standard/StdMathPlane.h"
#include "../../../Standard/StdMathMatrix.h"
#include "../../../Standard/StdArchive.h"
#include <math.h>
#include "RndPortal.h"
#include "../system/RndMemory.h"

// Name inferred from the bounding-sphere dispatch.
enum { HULL_IS_SPHERE = 0x4 };
















ePlaneClipTest TRndConvexHull::TestSphere(const TVector& centre, const float radius, unsigned char& coherencyTest) const // FUNCTION: SHH 0x110e7910
{
	ePlaneClipTest visibility = VISIBILITY_FULL;
	if (!(m_planeFlags & HULL_IS_SPHERE))
	{
		TPlane* pPlane = m_pPlanes;
		unsigned int numPlanes = m_numPlanes;
		unsigned int previousPlane = coherencyTest;
		if (coherencyTest < numPlanes)
		{
			float distance = pPlane[previousPlane].DistanceToPlane(centre);
			if (distance > radius)
				return VISIBILITY_INVISIBLE;
			else if (distance >= -radius)
				visibility = VISIBILITY_PARTIAL;
		}
		for (unsigned int plane = 0; plane < numPlanes; ++plane)
		{
			if (plane != previousPlane)
			{
				float distance = pPlane->DistanceToPlane(centre);
				if (distance > radius)
				{
					coherencyTest = static_cast<unsigned char>(plane);
					return VISIBILITY_INVISIBLE;
				}
				else if (distance >= -radius)
					visibility = VISIBILITY_PARTIAL;
			}
			++pPlane;
		}
	}
	else
	{
		TVector delta = centre - TVector(m_bound.m_center);
		float sumRadius = radius + m_bound.GetRadius();
		float distSq = delta ^ delta;
		if (sumRadius * sumRadius > distSq)
			return VISIBILITY_FULL;
		visibility = VISIBILITY_INVISIBLE;
	}
	coherencyTest = RND_PLANECACHE_UNKNOWN_PLANE;
	return visibility;
}





















inline ePlaneClipTest TRndConvexHull::TestPointsWithPlane(const TVector* pCorner, const int numPoints, TPlane& plane) const
{
	int outsideCount = 0;
	int remaining = numPoints;
	while (remaining--)
	{
		if (plane.DistanceToPlane(*pCorner) > 0.0f)
			++outsideCount;
		++pCorner;
	}
	if (outsideCount == numPoints)
		return VISIBILITY_INVISIBLE;
	else if (outsideCount)
		return VISIBILITY_PARTIAL;
	return VISIBILITY_FULL;
}





ePlaneClipTest TRndConvexHull::TestPoints(const TVector* pPoints, const int numPoints, unsigned char& coherencyTest) const // FUNCTION: SHH 0x110e4dc0
{
	ePlaneClipTest result = VISIBILITY_FULL;
	TPlane* pPlane = m_pPlanes;
	unsigned int numPlanes = m_numPlanes;
	unsigned int cachedPlane = coherencyTest;
	ePlaneClipTest planeVisibility;

	if (coherencyTest < numPlanes)
	{
		planeVisibility = TestPointsWithPlane(pPoints, numPoints, pPlane[cachedPlane]);
		if (planeVisibility == VISIBILITY_INVISIBLE)
			return VISIBILITY_INVISIBLE;
		else if (planeVisibility == VISIBILITY_PARTIAL)
			result = VISIBILITY_PARTIAL;
	}
	for (unsigned int plane = 0; plane < numPlanes; ++plane)
	{
		if (plane != cachedPlane)
		{
			planeVisibility = TestPointsWithPlane(pPoints, numPoints, pPlane[plane]);
			if (planeVisibility == VISIBILITY_INVISIBLE)
			{
				coherencyTest = static_cast<unsigned char>(plane);
				return VISIBILITY_INVISIBLE;
			}
			else if (planeVisibility == VISIBILITY_PARTIAL)
				result = VISIBILITY_PARTIAL;
		}
	}
	coherencyTest = RND_PLANECACHE_UNKNOWN_PLANE;
	return result;
}










ePlaneClipTest TRndConvexHull::TestBox(TVector* pTestBox, unsigned char& coherencyTest) const // FUNCTION: SHH 0x110e4f80
{
	ePlaneClipTest result = VISIBILITY_FULL;
	TPlane* pPlane = m_pPlanes;
	unsigned int numPlanes = m_numPlanes;
	unsigned int cachedPlane = coherencyTest;
	ePlaneClipTest planeVisibility;

	if (coherencyTest < numPlanes)
	{
		planeVisibility = TestPointsWithPlane(pTestBox, 8, pPlane[cachedPlane]);
		if (planeVisibility == VISIBILITY_INVISIBLE)
			return VISIBILITY_INVISIBLE;
		else if (planeVisibility == VISIBILITY_PARTIAL)
			result = VISIBILITY_PARTIAL;
	}
	for (unsigned int plane = 0; plane < numPlanes; ++plane)
	{
		if (plane != cachedPlane)
		{
			planeVisibility = TestPointsWithPlane(pTestBox, 8, pPlane[plane]);
			if (planeVisibility == VISIBILITY_INVISIBLE)
			{
				coherencyTest = static_cast<unsigned char>(plane);
				return VISIBILITY_INVISIBLE;
			}
			else if (planeVisibility == VISIBILITY_PARTIAL)
				result = VISIBILITY_PARTIAL;
		}
	}
	coherencyTest = RND_PLANECACHE_UNKNOWN_PLANE;
	return result;
}










ePlaneClipTest TRndConvexHull::TestBox(const TBoundBox& box, unsigned char& coherencyTest) const // FUNCTION: SHH 0x110e5140
{
	if (m_planeFlags & HULL_IS_SPHERE)
	{
		TVector centre((box.m_vMin + box.m_vMax) * 0.5f);
		TVector corner(box.m_vMax - TVectorP(centre));
		float radius = static_cast<float>(sqrt(corner ^ corner));
		if (TestSphere(TBoundSphere(centre, radius), coherencyTest) == VISIBILITY_INVISIBLE)
			return VISIBILITY_INVISIBLE;
	}

	TVector testBox[8];
	const float minx = box.m_vMin.x;
	const float miny = box.m_vMin.y;
	const float minz = box.m_vMin.z;
	const float maxx = box.m_vMax.x;
	const float maxy = box.m_vMax.y;
	const float maxz = box.m_vMax.z;

	testBox[0] = TVector(minx, miny, minz);
	testBox[1] = TVector(minx, miny, maxz);
	testBox[2] = TVector(minx, maxy, minz);
	testBox[3] = TVector(minx, maxy, maxz);
	testBox[4] = TVector(maxx, miny, minz);
	testBox[5] = TVector(maxx, miny, maxz);
	testBox[6] = TVector(maxx, maxy, minz);
	testBox[7] = TVector(maxx, maxy, maxz);

	return TestBox(testBox, coherencyTest);
}


































ePlaneClipTest TRndConvexHull::TestLocalBox(const TMatrix4& worldMatrix, const TBoundBox& box, unsigned char& coherencyTest) const // STUB: SHH 0x110e5710 // 2013/2013 (99.3%): 5 calls to TVector copy ctor vs TVector::Set (TVector copy ctor in StdMathVector.h).
{
	if (m_planeFlags & HULL_IS_SPHERE)
	{
		TVector centre((box.m_vMin + box.m_vMax) * 0.5f);
		TVector corner(box.m_vMax - TVectorP(centre));
		float radius = static_cast<float>(sqrt(corner ^ corner));
		if (TestSphere(TBoundSphere(centre + worldMatrix.rl, radius), coherencyTest) == VISIBILITY_INVISIBLE)
			return VISIBILITY_INVISIBLE;
	}

	TVector testBox[8];
	const float minx = box.m_vMin.x;
	const float miny = box.m_vMin.y;
	const float minz = box.m_vMin.z;
	const float maxx = box.m_vMax.x;
	const float maxy = box.m_vMax.y;
	const float maxz = box.m_vMax.z;

	testBox[0] = worldMatrix * TVector(minx, miny, minz);
	testBox[1] = worldMatrix * TVector(minx, miny, maxz);
	testBox[2] = worldMatrix * TVector(minx, maxy, minz);
	testBox[3] = worldMatrix * TVector(minx, maxy, maxz);
	testBox[4] = worldMatrix * TVector(maxx, miny, minz);
	testBox[5] = worldMatrix * TVector(maxx, miny, maxz);
	testBox[6] = worldMatrix * TVector(maxx, maxy, minz);
	testBox[7] = worldMatrix * TVector(maxx, maxy, maxz);

	return TestBox(testBox, coherencyTest);
}


































ePlaneClipTest TRndConvexHull::TestSphere(const TBoundSphere& sphere, unsigned char& coherencyTest) const // FUNCTION: SHH 0x110e5ef0
{
	return TestSphere(TVector(sphere.m_center), sphere.m_radius, coherencyTest);
}


ePlaneClipTest TRndConvexHull::TestLocalSphere(const TMatrix4& worldMatrix, const TBoundSphere& sphere, unsigned char& coherencyTest) const // FUNCTION: SHH 0x110e5f70
{
	TVector worldCenter;
	Matrix4Transform(&worldCenter, &worldMatrix, &TVector(sphere.m_center));
	return TestSphere(TVector(worldCenter), sphere.m_radius, coherencyTest);
}


ePlaneClipTest TRndConvexHull::TestPoint(const TVector& worldPoint) const // FUNCTION: SHH 0x110e6030
{
	TPlane* pPlane = m_pPlanes;
	unsigned int numPlanes = m_numPlanes;
	while (numPlanes--)
	{
		if (pPlane->DistanceToPlane(worldPoint) > 0.0f)
			return VISIBILITY_INVISIBLE;
		++pPlane;
	}
	return VISIBILITY_FULL;
}





static int ClipLinesToPlane(TVector* pInPoints, const int numInPoints, TPlane& plane, TVector* pOutPoints) // FUNCTION: SHH 0x110e6380 static ClipLinesToPlane
{
	int numClipped = 0; // NOTE: original initializes this counter and never reads it.
	int numPoints = numInPoints - 1;
	TVector point1 = *pInPoints++;
	TVector firstPoint = point1;
	bool bOutside1 = false;
	int numOutPoints = 0;





	float distance1 = plane.DistanceToPlane(point1);
	if (distance1 > 0.0)
		bOutside1 = true;
	else
	{
		*pOutPoints++ = point1;
		++numOutPoints;
	}

	const bool bFirstOutside = bOutside1;
	const float firstDistance = distance1;

	while (numPoints--)
	{
		TVector point2 = *pInPoints++;
		float distance2 = plane.DistanceToPlane(point2);
		bool bOutside2 = distance2 > 0.0;
		if (bOutside1 != bOutside2)
		{
			TVector lerpPoint = point2 - point1;
			float t = distance1 / (distance1 - distance2);
			TVector newPoint = point1 + lerpPoint * t;
			*pOutPoints++ = newPoint;
			++numOutPoints;
		}

		if (!bOutside2)
		{
			*pOutPoints++ = point2;
			++numOutPoints;
		}

		distance1 = distance2;
		point1 = point2;
		bOutside1 = bOutside2;
	}

	if (bFirstOutside != bOutside1)
	{
		TVector lerpPoint = firstPoint - point1;
		float t = distance1 / (distance1 - firstDistance);
		TVector newPoint = point1 + lerpPoint * t;
		*pOutPoints++ = newPoint;
		++numOutPoints;
	}










	return numOutPoints;
}




int TRndConvexHull::TestCoplanarPolygonAndClip(TVector* pInPoints, const int numInPoints, TVector* pOutPoints, TRndPortal* pPortal, int numTestPlanes) const // STUB: SHH 0x110e6090 // blocked by TPlane(const TPlane&) initializer list in StdMathPlane.h
{
	TPlane* pPlane = m_pPlanes;
	unsigned int numPlanes = (numTestPlanes < 0) ? m_numPlanes : numTestPlanes;
	if (m_planeFlags & HULL_IS_SPHERE)
	{
		TVector center(m_bound.m_center);
		float radius = m_bound.m_radius;
		TPlane portalPlane = pPortal->m_plane;
		TVector normal(portalPlane.n);
		portalPlane.n *= -1.0f;
		portalPlane.d = static_cast<float>(portalPlane.d * -1.0);
		float distance = portalPlane.DistanceToPlane(center);
		if (distance >= radius)
			return 0;
	}

	TVector* pSrc = pInPoints;
	int numPoints = numInPoints;
	int toggle = 0;
	unsigned int planeMask = (1 << numPlanes) - 1;
	TVector* pClipVectors[2];
	pClipVectors[0] = static_cast<TVector*>(TRndStackPool::Push(numInPoints * sizeof(TVector) * 3, RND_MEM_ALIGN_16));
	pClipVectors[1] = static_cast<TVector*>(TRndStackPool::Push(numInPoints * sizeof(TVector) * 3, RND_MEM_ALIGN_16));

	for (unsigned int i = 0; i < numPlanes; ++i)
	{
		unsigned int nextMask = planeMask >> 1;
		toggle = (toggle + 1) & 1;
		TVector* pDst = pClipVectors[toggle];
		if (nextMask == 0)
			pDst = pOutPoints;
		numPoints = ClipLinesToPlane(pSrc, numPoints, *pPlane, pDst);
		if (numPoints == 0)
		{
			TRndStackPool::Pop();
			TRndStackPool::Pop();
			return 0;
		}
		pSrc = pClipVectors[toggle];
		planeMask = nextMask;
		++pPlane;
	}

	TRndStackPool::Pop();
	TRndStackPool::Pop();
	return numPoints;
}

























bool TRndConvexHull::TestCoplanarPolygonWithPlaneAndClip(const int planeNum, TVector* pInPoints, const int numInPoints, TVector* pOutPoints, int& numOutPoints) const // FUNCTION: SHH 0x110e67d0
{
	if (planeNum < m_numPlanes)
	{
		numOutPoints = ClipLinesToPlane(pInPoints, numInPoints, m_pPlanes[planeNum], pOutPoints);
		return true;
	}
	numOutPoints = 0;
	return false;
}




void TRndConvexHull::LoadFromArchive(TArchive& archive) // FUNCTION: SHH 0x110e6820
{
	if (archive.version > 0xb0001)
	{
		unsigned int nameLen;
		archive << nameLen;
		TTrivialMemoryPool::PushMemoryPool(0);
		char* pName = new char[nameLen];
		archive.Serialize(pName, nameLen);
		TTrivialMemoryPool::PopMemoryPool();
		m_name = TIDString(pName);
		delete[] pName;
	}

	archive << m_numPlanes;
	InitPlanes(m_numPlanes, 0);
	for (unsigned int i = 0; i < m_numPlanes; ++i)
	{
		archive << m_pPlanes[i].n.x;
		archive << m_pPlanes[i].n.y;
		archive << m_pPlanes[i].n.z;
		archive << m_pPlanes[i].d;
	}

	if (archive.version > 0xb0000)
	{
		archive << m_numVertices;
		if (m_numVertices)
		{
			float minx = 1e9f;
			float miny = 1e9f;
			float minz = 1e9f;
			float maxx = -1e9f;
			float maxy = -1e9f;
			float maxz = -1e9f;

			InitVertices(m_numVertices, 0);
			for (unsigned int i = 0; i < m_numVertices; ++i)
			{
				archive << m_pVertices[i].x;
				archive << m_pVertices[i].y;
				archive << m_pVertices[i].z;

				if (m_pVertices[i].x > maxx)
					maxx = m_pVertices[i].x;
				else if (m_pVertices[i].x < minx)
					minx = m_pVertices[i].x;

				if (m_pVertices[i].y > maxy)
					maxy = m_pVertices[i].y;
				else if (m_pVertices[i].y < miny)
					miny = m_pVertices[i].y;

				if (m_pVertices[i].z > maxz)
					maxz = m_pVertices[i].z;
				else if (m_pVertices[i].z < minz)
					minz = m_pVertices[i].z;
			}

			TVector maxcorner(maxx, maxy, maxz);
			TVector mincorner(minx, miny, minz);
			TVector centre = (maxcorner + mincorner) * 0.5f;
			TVector corner = maxcorner - centre;
			float radius = static_cast<float>(sqrt(corner ^ corner));
			m_bound.m_center = TVectorP(centre);
			m_bound.m_radius = radius;
		}
	}
}








































































// FUNCTION: SHH 0x110e7bd0 ??$array_pool_new@UTPlane@@@@YAPAUTPlane@@I@Z
// FUNCTION: SHH 0x110e7c90 ??$array_pool_new@UTVector@@@@YAPAUTVector@@I@Z
