#include "RndConvexHull.h"
#include "../../../Standard/StdMathPlane.h"
#include "../../../Standard/StdMathMatrix.h"

// Name inferred from the bounding-sphere dispatch.
enum { HULL_IS_SPHERE = 0x4 };


















ePlaneClipTest TRndConvexHull::TestSphere(const TVector& centre, const float radius, unsigned char& coherencyTest) const // STUB: SHH 0x110e7910 // The two rejection paths still differ in local allocation.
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
		float sumRadius = radius + m_bound.m_radius;
		if (sumRadius * sumRadius > (delta ^ delta))
			return VISIBILITY_FULL;
		visibility = VISIBILITY_INVISIBLE;
	}
	coherencyTest = RND_PLANECACHE_UNKNOWN_PLANE;
	return visibility;
}





















inline ePlaneClipTest TRndConvexHull::TestPointsWithPlane(const TVector* pCorner, const int numPoints, TPlane& plane) const
{
	int numOutside = 0;
	int remaining = numPoints;
	while (remaining--)
	{
		if (plane.DistanceToPlane(*pCorner) > 0.0f)
			++numOutside;
		++pCorner;
	}
	if (numOutside == numPoints)
		return VISIBILITY_INVISIBLE;
	else if (numOutside)
		return VISIBILITY_PARTIAL;
	return VISIBILITY_FULL;
}





ePlaneClipTest TRndConvexHull::TestPoints(const TVector* pPoints, const int numPoints, unsigned char& coherencyTest) const // STUB: SHH 0x110e4dc0 // Inlined plane-test argument and temporary layout differs.
{
	ePlaneClipTest visibility = VISIBILITY_FULL;
	TPlane* pPlane = m_pPlanes;
	unsigned int numPlanes = m_numPlanes;
	unsigned int previousPlane = coherencyTest;
	ePlaneClipTest planeVisibility;

	if (coherencyTest < numPlanes)
	{
		planeVisibility = TestPointsWithPlane(pPoints, numPoints, pPlane[previousPlane]);
		if (planeVisibility == VISIBILITY_INVISIBLE)
			return VISIBILITY_INVISIBLE;
		else if (planeVisibility == VISIBILITY_PARTIAL)
			visibility = VISIBILITY_PARTIAL;
	}
	for (unsigned int plane = 0; plane < numPlanes; ++plane)
	{
		if (plane != previousPlane)
		{
			planeVisibility = TestPointsWithPlane(pPoints, numPoints, pPlane[plane]);
			if (planeVisibility == VISIBILITY_INVISIBLE)
			{
				coherencyTest = static_cast<unsigned char>(plane);
				return VISIBILITY_INVISIBLE;
			}
			else if (planeVisibility == VISIBILITY_PARTIAL)
				visibility = VISIBILITY_PARTIAL;
		}
	}
	coherencyTest = RND_PLANECACHE_UNKNOWN_PLANE;
	return visibility;
}










ePlaneClipTest TRndConvexHull::TestBox(TVector* pTestBox, unsigned char& coherencyTest) const // STUB: SHH 0x110e4f80 // Inlined plane-test argument and temporary layout differs.
{
	ePlaneClipTest visibility = VISIBILITY_FULL;
	TPlane* pPlane = m_pPlanes;
	unsigned int numPlanes = m_numPlanes;
	unsigned int previousPlane = coherencyTest;
	ePlaneClipTest planeVisibility;

	if (coherencyTest < numPlanes)
	{
		planeVisibility = TestPointsWithPlane(pTestBox, 8, pPlane[previousPlane]);
		if (planeVisibility == VISIBILITY_INVISIBLE)
			return VISIBILITY_INVISIBLE;
		else if (planeVisibility == VISIBILITY_PARTIAL)
			visibility = VISIBILITY_PARTIAL;
	}
	for (unsigned int plane = 0; plane < numPlanes; ++plane)
	{
		if (plane != previousPlane)
		{
			planeVisibility = TestPointsWithPlane(pTestBox, 8, pPlane[plane]);
			if (planeVisibility == VISIBILITY_INVISIBLE)
			{
				coherencyTest = static_cast<unsigned char>(plane);
				return VISIBILITY_INVISIBLE;
			}
			else if (planeVisibility == VISIBILITY_PARTIAL)
				visibility = VISIBILITY_PARTIAL;
		}
	}
	coherencyTest = RND_PLANECACHE_UNKNOWN_PLANE;
	return visibility;
}










ePlaneClipTest TRndConvexHull::TestBox(const TBoundBox& box, unsigned char& coherencyTest) const // STUB: SHH 0x110e5140 // Box corner generation and spherical-hull path need reconstruction.
{
	return VISIBILITY_UNKNOWN;
}


































ePlaneClipTest TRndConvexHull::TestLocalBox(const TMatrix4& worldMatrix, const TBoundBox& box, unsigned char& coherencyTest) const // STUB: SHH 0x110e5710 // Transformed box corners and spherical-hull path need reconstruction.
{
	return VISIBILITY_UNKNOWN;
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


ePlaneClipTest TRndConvexHull::TestPoint(const TVector& worldPoint) const // STUB: SHH 0x110e6030 // The distance loop compares correctly but the retail frame reserves additional space.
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





static int ClipLinesToPlane(TVector* pInPoints, const int numInPoints, TPlane& plane, TVector* pOutPoints) // STUB: SHH 0x110e6380 static ClipLinesToPlane // The interpolated vector temporaries and aligned stack layout still differ.
{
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
			*pOutPoints++ = point1 + lerpPoint * t;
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
		*pOutPoints++ = point1 + lerpPoint * t;
		++numOutPoints;
	}












	return numOutPoints;
}




int TRndConvexHull::TestCoplanarPolygonAndClip(TVector* pInPoints, const int numInPoints, TVector* pOutPoints, TRndPortal* pPortal, int numTestPlanes) const // STUB: SHH 0x110e6090 // Portal clipping sequence and scratch-buffer ownership need reconstruction.
{
	return 0;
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




void TRndConvexHull::LoadFromArchive(TArchive& archive) // STUB: SHH 0x110e6820 // Archive field order and pool allocation need reconstruction.
{
}








































































// STUB: SHH 0x110e7bd0 ??$array_pool_new@UTPlane@@@@YAPAUTPlane@@I@Z // The allocation template belongs to the engine-tools lane's StdTrivialMemoryPool.h.
// STUB: SHH 0x110e7c90 ??$array_pool_new@UTVector@@@@YAPAUTVector@@I@Z // The allocation template belongs to the engine-tools lane's StdTrivialMemoryPool.h.
