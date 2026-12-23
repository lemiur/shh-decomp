#ifndef STDMATHLINESEG_H
#define STDMATHLINESEG_H
#include <exception>
#include "StdMathVector.h"

struct TBoundBox;

struct TLineSegment
{
private:
	TVector m_vEnd;
	TVector m_vDir;
	float m_fDirSq;

public:
	TLineSegment() : m_vEnd(0.0f, 0.0f, 0.0f) { m_vDir.Zero(); } // FUNCTION: SHH 0x10882ed0
	TLineSegment(const TVector& vEndpnt1, const TVector& vEndpnt2) // FUNCTION: SHH 0x103328b0
		: m_vEnd(vEndpnt1), m_vDir(vEndpnt2 - vEndpnt1), m_fDirSq(m_vDir ^ m_vDir) {}
	TLineSegment(const TLineSegment& other);
	void SetWithEndPoints(TVector& vStart, TVector& vEnd) // FUNCTION: SHH 0x10882f70
	{
		m_vEnd.Set(vStart);
		m_vDir.Set(vEnd - vStart);
		m_fDirSq = m_vDir ^ m_vDir;
	}
	void SetWithPointAndOffset(TVector&, TVector&);
	const TVector& GetStart() { return m_vEnd; }
	TVector GetEnd() { return m_vEnd + m_vDir; }
	const TVector& GetDir() { return m_vDir; }
	TLineSegment& operator=(const TLineSegment& other);
	float GetLengthSquared() { return m_fDirSq; }
	float GetLength() { return sqrtf(m_fDirSq); }
	bool Intersect(TLineSegment& otherseg, TVector& vIntersectPos);
	float DistanceSquared(const TLineSegment& otherseg, float& fOriginDist, float& fEndDist);
	float DistanceSquared(const TVector& point, float& SegmentRatio);
	float Distance(const TLineSegment&, float&, float&);
	float Distance(const TVector&, float&);
	TVector ClosestPoint(TVector& vPos);
	void ClosestPoints(TLineSegment& otherseg, TVector& point1, TVector& point2);
	void GetAABB(TBoundBox& bBoundBox);
};

TVector ClosestPointOnLineToPosition(const TVector& vStart, const TVector& vEnd, const TVector& vPos);

#endif
