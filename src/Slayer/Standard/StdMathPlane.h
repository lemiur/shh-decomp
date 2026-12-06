#ifndef STDMATHPLANE_H
#define STDMATHPLANE_H

#include "StdMathVector.h"

__declspec(align(16)) struct TPlane
{
	TVectorP n;
	float d;

	TPlane() {} TPlane(const TVector& pA, const TVector& pB, const TVector& pC) { Compute(pA, pB, pC, 0.0f); }
	TPlane(const TPlane& pSrc) : n(pSrc.n), d(pSrc.d) {} // STUB: SHH 0x10c8d230 // The inline definition is present, but VC8 does not emit it from this unit yet.
	TPlane(const TVector& pNormal, const TVector& pPoint) { n = TVectorP(pNormal); d = pNormal ^ pPoint; }
	TPlane(const TVector& pN, float pD) { Set(pN, pD); } // FUNCTION: SHH 0x10c91950
	void Set(const TVector& pNormal, const TVector& pPoint);
	void Set(const TVector& pN, float pD);
	void Compute(const TVector& pA, const TVector& pB, const TVector& pC, float fOffset);
	float DistanceToPlane(const TVector& point) const { float distance = (point ^ TVector(n)) - d; return distance; } // stdmathplane.h:56
	float operator*(const TVector& pVec) const;
	bool IsPointInside(const TVector& v, float fEpsilon) const;
	void ProjectPoint(TVector& vPoint) const;
	void PointOnPlane(TVector& pResult, const TVector& pPoint) const;
	bool IntersectLineSegment(TVector* pIntersect, const TVector& pA, const TVector& pB);
	void ProjectVector(TVector& Projected, const TVector& Vector) const
	{
		Projected = Vector - TVector(n * (Vector ^ TVector(n)));
	}
	void IntersectLine(TVector& pResult, const TVector& pDir, const TVector& pOrigin);
	TPlane operator-() const // FUNCTION: SHH 0x110e2c70
	{
		return TPlane(TVector(TVectorP(-n.x, -n.y, -n.z)), -d);
	}
};

inline void TPlane::Set(const TVector& pNormal, const TVector& pPoint)
{
	n = TVectorP(pNormal);
	d = pNormal ^ pPoint;
}

inline void TPlane::Set(const TVector& pN, float pD) // FUNCTION: SHH 0x10c8b260
{
	n = TVectorP(pN);
	d = pD;
}

inline float TPlane::operator*(const TVector& pVec) const
{
	return n.x * pVec.x + n.y * pVec.y + n.z * pVec.z;
}

inline bool TPlane::IsPointInside(const TVector& v, float fEpsilon) const // FUNCTION: SHH 0x10c8b2c0
{
	TVector normal(n.x, n.y, n.z);
	float dot = v.x * normal.x + v.y * normal.y + v.z * normal.z;
	return dot < d + fEpsilon;
}

inline void TPlane::ProjectPoint(TVector& vPoint) const
{
	float distance = *this * vPoint - d;
	vPoint -= TVector(n.x * distance, n.y * distance, n.z * distance);
}

inline void TPlane::PointOnPlane(TVector& pResult, const TVector& pPoint) const // FUNCTION: SHH 0x103324b0
{
	pResult = pPoint - TVector(n * DistanceToPlane(pPoint));
}

inline bool TPlane::IntersectLineSegment(TVector* pIntersect, const TVector& pA, const TVector& pB) // FUNCTION: SHH 0x10332590
{
	TVector dir = pB - pA;
	float num = -(n ^ TVectorP(pA)) + d;
	float denom = dir ^ TVector(n);
	if (num == 0.0f)
		return false;
	if (denom == 0.0f)
		return false;
	float t = num / denom;
	if (t > 1.0f || t < 0.0f)
		return false;
	*pIntersect = pA + dir * (num / denom);
	return true;
}

inline void TPlane::IntersectLine(TVector& pResult, const TVector& pDir, const TVector& pOrigin)
{
	float t = -((-d + (pOrigin ^ TVector(n))) / (pDir ^ TVector(n)));
	pResult = pOrigin + pDir * t;
}

#endif
