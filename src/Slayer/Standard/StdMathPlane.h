#ifndef STDMATHPLANE_H
#define STDMATHPLANE_H

#include "StdMathVector.h"

__declspec(align(16)) struct TPlane
{
	TVectorP n;
	float d;

	TPlane() {} TPlane(const TVector& pA, const TVector& pB, const TVector& pC) { Compute(pA, pB, pC, 0.0f); }
	TPlane(const TPlane& pSrc) { n = pSrc.n; d = pSrc.d; } // STUB: SHH 0x10c8d230 // The inline definition is present, but VC8 does not emit it from this unit yet.
	TPlane(const TVector& pNormal, const TVector& pPoint) { n = pNormal; d = pNormal ^ pPoint; } const TVector* Get_Vector3() const { return reinterpret_cast<const TVector*>(this); } TVector* Get_Vector3() { return reinterpret_cast<TVector*>(this); }
	TPlane(const TVector& pN, float pD) { Set(pN, pD); } // FUNCTION: SHH 0x10c91950
	void Set(const TVector& pNormal, const TVector& pPoint);
	void Set(const TVector& pN, float pD);
	void Compute(const TVector& pA, const TVector& pB, const TVector& pC, float fOffset);
	void Invert() { n *= -1.0f; d *= -1.0; } // stdmathplane.h:54
	float DistanceToPlane(const TVector& Point) const { TVector normal(n); float distance = normal ^ Point; return distance - d; } // stdmathplane.h:56
	float operator*(const TVector& pVec) const;
	bool IsPointInside(const TVector& v, float fEpsilon) const;
	void ProjectPoint(TVector& vPoint) const;
	void PointOnPlane(TVector& pResult, const TVector& pPoint) const;
	bool IntersectLineSegment(TVector* pIntersect, const TVector& pA, const TVector& pB);
	void ProjectVector(TVector& Projected, const TVector& Vector) const // FUNCTION: SHH 0x103d8920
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
	n = pN;
	d = pD;
}

inline void TPlane::Compute(const TVector& v1, const TVector& v2, const TVector& v3, float epsilon) // FUNCTION: SHH 0x10509440
{
	TVector side1 = v2 - v1;
	TVector side2 = v2 - v3;
	TVector normal = side1 % side2;
	n = normal;
	if (epsilon != 0.0)
	{
		if (n.LengthSquared() < epsilon * epsilon)
		{
			n.Set(0.0f, 0.0f, 0.0f);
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
		d = TVector(n) ^ v1;
	}
}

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

inline void TPlane::ProjectPoint(TVector& vPoint) const // FUNCTION: SHH 0x105092d0
{
	vPoint -= TVector(n * (*this * vPoint));
}

inline void TPlane::PointOnPlane(TVector& pResult, const TVector& pPoint) const // FUNCTION: SHH 0x103324b0
{
	pResult = pPoint - n * DistanceToPlane(pPoint);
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

struct TMatrix4;
void Matrix4Transform(TVector* pDst, const TMatrix4* pMtx, const TVector* pSrc);

inline void Matrix4Transform(TPlane* pDst, const TMatrix4* pMatrix, const TPlane* pSrc) // STUB: SHH 0x10508950 // retail calls the nested TVector::Set of the tempV copy (budget), ours expands it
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

inline TArchive& operator<<(TArchive& archive, TPlane& plane) // FUNCTION: SHH 0x110fd120
{
	archive.LabelBegin("TPlane");
	archive << plane.n << plane.d;
	archive.LabelEnd();
	return archive;
}

#endif
