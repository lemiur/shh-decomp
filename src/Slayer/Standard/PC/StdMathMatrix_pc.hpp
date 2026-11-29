#ifndef STDMATHMATRIX_PC_HPP
#define STDMATHMATRIX_PC_HPP

#include "../StdMathMatrix.h"
#include "../StdMathTrig.h"
#include "../StdAssert.h"
#include "../Standard.h"
#include <xmmintrin.h>

inline TMatrix3::TMatrix3()
{
}

inline TMatrix3::TMatrix3(const TVector& p1, const TVector& p2, const TVector& p3)
{
	rx = p1;
	ry = p2;
	rz = p3;
}

inline TMatrix3::TMatrix3(const TMatrix3& pMat)
{
	rx = pMat.rx;
	ry = pMat.ry;
	rz = pMat.rz;
}

inline void TMatrix3::Multiply(const TMatrix3& pMat1, const TMatrix3& pMat2)
{
	Matrix3Mul(this, &pMat1, &pMat2);
}

inline TMatrix3& TMatrix3::operator*=(const TMatrix3& p)
{
	TMatrix3 tmp(*this);
	Multiply(tmp, p);
	return *this;
}

inline TVector TMatrix3::operator*(const TVector& p) const
{
	TVector result;
	Matrix3Transform(&result, this, &p);
	return result;
}

inline void TMatrix4::Set(const TVector& p1, const TVector& p2, const TVector& p3, const TVector& p4)
{
	rx = p1;
	ry = p2;
	rz = p3;
	rl = p4;
}

inline TMatrix4::TMatrix4(const TMatrix4& src) : rx(src.rx), ry(src.ry), rz(src.rz), rl(src.rl)
{
}

inline void TMatrix4::Identity()
{
	rx.Set(1.0f, 0.0f, 0.0f);
	ry.Set(0.0f, 1.0f, 0.0f);
	rz.Set(0.0f, 0.0f, 1.0f);
	rl.Zero();
}

inline TVector& TVector::operator*=(float pMul)
{
	x *= pMul;
	y *= pMul;
	z *= pMul;
	return *this;
}

inline bool TVector::Compare(const TVector& v, float fEpsilon) const
{
	return MathIsEqual(x, v.x, fEpsilon) && MathIsEqual(y, v.y, fEpsilon) && MathIsEqual(z, v.z, fEpsilon);
}

inline void TMatrix3::ExtractScale(TVector* pDst)
{
	pDst->x = rx.Normalize();
	pDst->y = ry.Normalize();
	pDst->z = rz.Normalize();
}

inline void TMatrix4::ExtractScale(TVector* pDst)
{
	pDst->x = rx.Normalize();
	pDst->y = ry.Normalize();
	pDst->z = rz.Normalize();
}

inline void Matrix3Transform(TVector* pDst, const TMatrix3* pMat, const TVector* pVector)
{
	ASSERT(pDst != pVector);
	if (g_bUseSSE)
	{
		__m128 x = _mm_mul_ps(_mm_loadu_ps(&pMat->rx.x), _mm_set1_ps(pVector->x));
		__m128 y = _mm_mul_ps(_mm_loadu_ps(&pMat->ry.x), _mm_set1_ps(pVector->y));
		__m128 z = _mm_mul_ps(_mm_loadu_ps(&pMat->rz.x), _mm_set1_ps(pVector->z));
		TVector result;
		_mm_store_ps(&result.x, _mm_add_ps(_mm_add_ps(x, y), z));
		pDst->Set(result.x, result.y, result.z);
	}
	else
	{
		pDst->x = pMat->rx.x * pVector->x + pMat->ry.x * pVector->y + pMat->rz.x * pVector->z;
		pDst->y = pMat->rx.y * pVector->x + pMat->ry.y * pVector->y + pMat->rz.y * pVector->z;
		pDst->z = pMat->rx.z * pVector->x + pMat->ry.z * pVector->y + pMat->rz.z * pVector->z;
	}
}

inline void Matrix4Transform(TVector* pDst, const TMatrix4* pMat, const TVector* pVector)
{
	TVector result;
	if (g_bUseSSE)
	{
		__m128 x = _mm_mul_ps(_mm_loadu_ps(&pMat->rx.x), _mm_set1_ps(pVector->x));
		__m128 y = _mm_mul_ps(_mm_loadu_ps(&pMat->ry.x), _mm_set1_ps(pVector->y));
		__m128 z = _mm_mul_ps(_mm_loadu_ps(&pMat->rz.x), _mm_set1_ps(pVector->z));
		__m128 translation = _mm_loadu_ps(&pMat->rl.x);
		_mm_store_ps(&result.x, _mm_add_ps(_mm_add_ps(x, y), _mm_add_ps(z, translation)));
	}
	else
	{
		result.x = pMat->rx.x * pVector->x + pMat->ry.x * pVector->y + pMat->rz.x * pVector->z + pMat->rl.x;
		result.y = pMat->rx.y * pVector->x + pMat->ry.y * pVector->y + pMat->rz.y * pVector->z + pMat->rl.y;
		result.z = pMat->rx.z * pVector->x + pMat->ry.z * pVector->y + pMat->rz.z * pVector->z + pMat->rl.z;
	}
	pDst->Set(result.x, result.y, result.z);
}

#endif
