#ifndef STDMATHPLANE_H
#define STDMATHPLANE_H

#include "StdMathVector.h"
// A plane: the points p with n * p = d. The functions below assume that the normal n has length 1.
__declspec(align(16)) struct TPlane
{
	TVectorP n;
	float d;

	TPlane() {}
	TPlane(const TPlane& pSrc) { n = pSrc.n; d = pSrc.d; } // FUNCTION: SHH 0x10c8d230
	TPlane(const TVector& pN, float pD) { Set(pN, pD); } // FUNCTION: SHH 0x10c91950
	TPlane(const TVector& pNormal, const TVector& pPoint) { n = pNormal; d = pNormal ^ pPoint; } TPlane(const TVector& pA, const TVector& pB, const TVector& pC) { Compute(pA, pB, pC, 0.0f); } TVector* Get_Vector3() { return reinterpret_cast<TVector*>(this); } const TVector* Get_Vector3() const { return reinterpret_cast<const TVector*>(this); }
	void Set(const TVector& pN, float pD);
	void Set(const TVector& pNormal, const TVector& pPoint);
	TPlane operator-() const // FUNCTION: SHH 0x110e2c70
	{
		return TPlane(TVector(TVectorP(-n.x, -n.y, -n.z)), -d);
	}
	float operator*(const TVector& pVec) const;
	void Invert() { n *= -1.0f; d *= -1.0; } // stdmathplane.h:54
	float DistanceToPlane(const TVector& Point) const { return Dot(n, Point) - d; } // stdmathplane.h:56
	void PointOnPlane(TVector& pResult, const TVector& pPoint) const;
	void ProjectVector(TVector& Projected, const TVector& Vector) const // FUNCTION: SHH 0x103d8920
	{
		Projected = Vector - TVector(n * (Vector ^ TVector(n)));
	}
	bool IsPointInside(const TVector& v, float fEpsilon) const;
	void ProjectPoint(TVector& vPoint) const;
	void Compute(const TVector& pA, const TVector& pB, const TVector& pC, float fOffset);
	bool IntersectLineSegment(TVector* pIntersect, const TVector& pA, const TVector& pB);
	void IntersectLine(TVector& pResult, const TVector& pDir, const TVector& pOrigin);
};
// Sets the plane from its normal and any point on it.
inline void TPlane::Set(const TVector& pNormal, const TVector& pPoint)
{
	n = TVectorP(pNormal);
	d = pNormal ^ pPoint;
}
// Sets the plane from its normal and its distance from the origin along that normal.
inline void TPlane::Set(const TVector& pN, float pD) // FUNCTION: SHH 0x10c8b260
{
	n = pN;
	d = pD;
}
// Fits the plane through three points. With an epsilon, points nearly on one line give an all-zero plane.
inline void TPlane::Compute(const TVector& v1, const TVector& v2, const TVector& v3, float epsilon) // FUNCTION: SHH 0x10509440
{
	TVector d1 = v2 - v1;
	TVector d2 = v2 - v3;
	n = Cross(d1, d2);

	if (epsilon != 0.0)
	{
		if (n.LengthSquared() < epsilon * epsilon)
		{
			n.Zero();
			d = 0.0f;
		}
		else
		{
			n.Normalize();
			d = TVector(n) ^ v1;
		}
	}
	else
	{
		n.Normalize();
		d = TVector(n.x, n.y, n.z) ^ v1;
	}
}
// Returns the distance of a point from the plane; it is negative behind the plane.
inline float TPlane::operator*(const TVector& pVec) const // FUNCTION: SHH 0x10509390
{
	TVector normal(n);
	float dot = normal ^ pVec;
	return dot - d;
}
inline bool TPlane::IsPointInside(const TVector& v, float fEpsilon) const // FUNCTION: SHH 0x10c8b2c0
{
	TVector normal(n.x, n.y, n.z);
	float dot = v.x * normal.x + v.y * normal.y + v.z * normal.z;
	return dot < d + fEpsilon;
}
// Moves a point to the nearest position on the plane.
inline void TPlane::ProjectPoint(TVector& vPoint) const // FUNCTION: SHH 0x105092d0
{
	vPoint -= TVector(n * (*this * vPoint));
}
// Stores the position on the plane that is nearest to pPoint in pResult.
inline void TPlane::PointOnPlane(TVector& pResult, const TVector& pPoint) const // FUNCTION: SHH 0x103324b0
{
	pResult = pPoint - n * DistanceToPlane(pPoint);
}
// Finds where the segment crosses the plane. Returns false if it misses, is parallel or starts on the plane.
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
// Finds where an endless line crosses the plane. A line parallel to the plane divides by zero.
inline void TPlane::IntersectLine(TVector& pResult, const TVector& pDir, const TVector& pOrigin)
{
	float t = -((-d + (pOrigin ^ TVector(n))) / (pDir ^ TVector(n)));
	pResult = pOrigin + pDir * t;
}

struct TMatrix4;
void Matrix4Transform(TVector* pDst, const TMatrix4* pMtx, const TVector* pSrc);
// Transforms a plane by moving three of its points and fitting a new plane through them.
inline void Matrix4Transform(TPlane* pDst, const TMatrix4* pMatrix, const TPlane* pSrc) // FUNCTION: SHH 0x10508950
{
	TVectorP absNormal(pSrc->n);
	if (absNormal.x < 0.0)
		absNormal.x = -absNormal.x;
	if (absNormal.y < 0.0)
		absNormal.y = -absNormal.y;
	if (absNormal.z < 0.0)
		absNormal.z = -absNormal.z;

	TVector v1(pSrc->n * pSrc->d);
	TVector v2(pSrc->n * pSrc->d);
	TVector v3(pSrc->n * pSrc->d);
	if (absNormal.x > absNormal.y && absNormal.x > absNormal.z)
	{
		v1 += TVector(0.0f, 1.0f, 0.0f);
		if (pSrc->n.x > 0.0)
			v3 += TVector(0.0f, 0.0f, 1.0f);
		else
			v3 -= TVector(0.0f, 0.0f, 1.0f);
	}
	else if (absNormal.y > absNormal.z)
	{
		v1 += TVector(1.0f, 0.0f, 0.0f);
		if (pSrc->n.y > 0.0)
			v3 += TVector(0.0f, 0.0f, 1.0f);
		else
			v3 -= TVector(0.0f, 0.0f, 1.0f);
	}
	else
	{
		v1 += TVector(1.0f, 0.0f, 0.0f);
		if (pSrc->n.z > 0.0)
			v3 += TVector(0.0f, 1.0f, 0.0f);
		else
			v3 -= TVector(0.0f, 1.0f, 0.0f);
	}

	TPlane temp(v1, v2, v3);
	if ((TVector(temp.n) ^ TVector(pSrc->n)) < 0.0f)
	{
		TVector tempV(v1);
		v1 = v3;
		v3 = tempV;
	}

	pSrc->ProjectPoint(v1);
	pSrc->ProjectPoint(v2);
	pSrc->ProjectPoint(v3);

	TVector w1;
	TVector w2;
	TVector w3;
	Matrix4Transform(&w1, pMatrix, &v1);
	Matrix4Transform(&w2, pMatrix, &v2);
	Matrix4Transform(&w3, pMatrix, &v3);
	pDst->Compute(w1, w2, w3, 0.0f);
}
// Passes the normal and the distance through the archive.
inline TArchive& operator<<(TArchive& archive, TPlane& plane) // FUNCTION: SHH 0x110fd120
{
	archive.LabelBegin("TPlane");
	archive << plane.n << plane.d;
	archive.LabelEnd();
	return archive;
}

#endif
