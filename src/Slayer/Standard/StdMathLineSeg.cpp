
#include "StdMathLineSeg.h"
#include "StdMathBound.h"
#include <math.h>

// Returns the nearest point on the endless line through vStart and vEnd, so it can lie beyond either end.
TVector ClosestPointOnLineToPosition(const TVector& vStart, const TVector& vEnd, const TVector& vPos) // FUNCTION: SHH 0x1007d940
{
	float fLineLengthSq = (vEnd - vStart).LengthSquared();
	float fU = ((vPos.x - vStart.x) * (vEnd.x - vStart.x)
	               + (vPos.y - vStart.y) * (vEnd.y - vStart.y)
	               + (vPos.z - vStart.z) * (vEnd.z - vStart.z)) / fLineLengthSq;










	TVector intersectPos;
	intersectPos.x = vStart.x + fU * (vEnd.x - vStart.x);
	intersectPos.y = vStart.y + fU * (vEnd.y - vStart.y);
	intersectPos.z = vStart.z + fU * (vEnd.z - vStart.z);
	return intersectPos;
}



// Copies the position and direction, but not the stored squared length, which stays unset. The distance
// functions need that value, so they do not work on the copy.
TLineSegment::TLineSegment(const TLineSegment& other) // FUNCTION: SHH 0x1007dad0
	: m_vEnd(other.m_vEnd), m_vDir(other.m_vDir)
{
	// RULE-EXCEPTION: R36, retail leaves the cached squared length untouched.
}

// Copies the position and direction, but keeps the old squared length. The distance functions are then wrong
// unless both segments have the same length.
TLineSegment& TLineSegment::operator=(const TLineSegment& other) // FUNCTION: SHH 0x1007db40
{

	if (this == &other)
	{
		return *this;
	}
	m_vEnd = other.m_vEnd;
	m_vDir = other.m_vDir; // RULE-EXCEPTION: R36, retail leaves the cached squared length untouched.



	return *this;

}

// Returns true when the closest points are inside both segments and at most otherseg's length apart.
bool TLineSegment::Intersect(TLineSegment& otherseg, TVector& vIntersectPos) // FUNCTION: SHH 0x1007dba0
{


	TVector point1, point2;
	ClosestPoints(otherseg, point1, point2);





	float time1, time2;
	float length1 = m_fDirSq;
	if (DistanceSquared(point1, time1) <= length1 && time1 > 0.0f && time1 < 1.0f)
	{

		float length2 = otherseg.m_fDirSq;
		if (otherseg.DistanceSquared(point1, time2) <= length2 && time2 > 0.0f && time2 < 1.0f)
		{

			vIntersectPos.x = point1.x;
			vIntersectPos.y = point1.y;
			vIntersectPos.z = point1.z;
			return true;
		}
	}
	return false;

}

// Returns the squared distance between two segments. fOriginDist and fEndDist receive where the closest points
// are on this and on the other segment, from 0 (start) to 1 (end).
float TLineSegment::DistanceSquared(const TLineSegment& otherseg, float& fOriginDist, float& fEndDist) // FUNCTION: SHH 0x1007dca0
{
	TVector w0 = m_vEnd - otherseg.m_vEnd;
	float b = m_vDir ^ otherseg.m_vDir;
	float fOtherSegLenSq = otherseg.m_fDirSq;
	float d = m_vDir ^ w0;
	float e = otherseg.m_vDir ^ w0;
	float denom = m_fDirSq * fOtherSegLenSq - b * b;
	float sn, sd;
	float tn, td;
	if (fabsf(denom) < 0.000001f)
	{
		sd = td = fOtherSegLenSq;
		sn = 0.0f;
		tn = e;
	}
	else
	{
		sd = td = denom;
		sn = b * e - fOtherSegLenSq * d;
		tn = m_fDirSq * e - b * d;
		if (sn < 0.0f)
		{
			sn = 0.0f;
			tn = e;
			td = fOtherSegLenSq;
		}
		else if (sn > sd)
		{
			sn = sd;
			tn = e + b;
			td = fOtherSegLenSq;
		}
	}
	if (tn < 0.0f)
	{
		fEndDist = 0.0f;
		if (-d < 0.0f)
			fOriginDist = 0.0f;
		else if (-d > m_fDirSq)
			fOriginDist = 1.0f;
		else
			fOriginDist = -d / m_fDirSq;
	}
	else if (tn > td)
	{
		fEndDist = 1.0f;
		if (-d + b < 0.0f)
			fOriginDist = 0.0f;
		else if (-d + b > m_fDirSq)
			fOriginDist = 1.0f;
		else
			fOriginDist = (-d + b) / m_fDirSq;
	}
	else
	{
		fEndDist = tn / td;
		fOriginDist = sn / sd;
	}


































	TVector wc = w0 + m_vDir * fOriginDist - otherseg.m_vDir * fEndDist;
	return wc ^ wc;
}

// Returns the squared distance to a point; SegmentRatio tells where on the segment, from 0 to 1, it is nearest.
float TLineSegment::DistanceSquared(const TVector& point, float& SegmentRatio) // FUNCTION: SHH 0x1007e0e0
{
	TVector vOffset = point - m_vEnd;
	float fDot = vOffset ^ m_vDir;
	if (fDot <= 0.0f)
	{
		SegmentRatio = 0.0f;
		return vOffset ^ vOffset;
	}
	else if (fDot >= m_fDirSq)
	{
		SegmentRatio = 1.0f;
		return (vOffset ^ vOffset) - 2.0f * fDot + m_fDirSq;
	}
	else
	{
		SegmentRatio = fDot / m_fDirSq;
		return (vOffset ^ vOffset) - SegmentRatio * fDot;
	}






}

// Returns the point of the segment that is nearest to vPos; it never lies beyond the ends.
TVector TLineSegment::ClosestPoint(TVector& vPos) // FUNCTION: SHH 0x1007e1f0
{
	TVector vOffset = vPos - m_vEnd;
	float fDot = vOffset ^ m_vDir;
	if (fDot < 0.0f)
	{
		return m_vEnd;
	}
	else if (fDot >= m_fDirSq)
	{
		return GetEnd();
	}
	else
	{
		return m_vEnd + m_vDir * (fDot / m_fDirSq);
	}






}

// Finds the point on this segment and the one on the other segment that are closest to each other.
void TLineSegment::ClosestPoints(TLineSegment& otherseg, TVector& point1, TVector& point2) // FUNCTION: SHH 0x1007e2e0
{
	float fOriginDist, fEndDist;
	TVector w0 = m_vEnd - otherseg.m_vEnd;
	float b = m_vDir ^ otherseg.m_vDir;
	float fOtherSegLenSq = otherseg.m_fDirSq;
	float d = m_vDir ^ w0;
	float e = otherseg.m_vDir ^ w0;
	float denom = m_fDirSq * fOtherSegLenSq - b * b;
	float sn, sd;
	float tn, td;
	if (fabsf(denom) < 0.000001f)
	{
		sd = td = fOtherSegLenSq;
		sn = 0.0f;
		tn = e;
	}
	else
	{
		sd = td = denom;
		sn = b * e - fOtherSegLenSq * d;
		tn = m_fDirSq * e - b * d;
		if (sn < 0.0f)
		{
			sn = 0.0f;
			tn = e;
			td = fOtherSegLenSq;
		}
		else if (sn > sd)
		{
			sn = sd;
			tn = e + b;
			td = fOtherSegLenSq;
		}
	}
	if (tn < 0.0f)
	{
		fEndDist = 0.0f;
		if (-d < 0.0f)
			fOriginDist = 0.0f;
		else if (-d > m_fDirSq)
			fOriginDist = 1.0f;
		else
			fOriginDist = -d / m_fDirSq;
	}
	else if (tn > td)
	{
		fEndDist = 1.0f;
		if (-d + b < 0.0f)
			fOriginDist = 0.0f;
		else if (-d + b > m_fDirSq)
			fOriginDist = 1.0f;
		else
			fOriginDist = (-d + b) / m_fDirSq;
	}
	else
	{
		fEndDist = tn / td;
		fOriginDist = sn / sd;
	}

































	point1 = m_vEnd + m_vDir * fOriginDist;
	point2 = otherseg.m_vEnd + otherseg.m_vDir * fEndDist;
}

// Sets the box to the smallest one that contains the segment.
void TLineSegment::GetAABB(TBoundBox& bBoundBox) // FUNCTION: SHH 0x1007e740
{
	bBoundBox.Reset();
	bBoundBox.AddPoint(m_vEnd);
	bBoundBox.AddPoint(m_vEnd + m_vDir);
}



