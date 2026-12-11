#ifndef STDMATHMATRIX_PC_HPP
#define STDMATHMATRIX_PC_HPP

#include "../StdMathMatrix.h"
#include "../StdMathTrig.h"
#include "../StdAssert.h"
#include "../Standard.h"
#include <xmmintrin.h>



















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








inline void TMatrix4::Set(const TVector& p1, const TVector& p2, const TVector& p3, const TVector& p4)
{
	rx = p1;
	ry = p2;
	rz = p3;
	rl = p4;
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








// ORIGINAL-ASM: the SSE path is a hand-written __asm block (esi loaded from pMat; movups, shufps, mulps, addps through the
// function-static g_rgf1); the C fallback beside it is compiled
inline void Matrix3Transform(TVector* pDst, const TMatrix3* pMat, const TVector* pVector) // FUNCTION: SHH 0x1007f570
{
	ASSERT(pDst != pVector);
	if (g_bUseSSE)
	{
		static __declspec(align(16)) float g_rgf1[4];
		g_rgf1[0] = pVector->x;
		g_rgf1[1] = pVector->y;
		g_rgf1[2] = pVector->z;
		__asm
		{
			mov esi, pMat
			movups xmm4, [esi]
			movups xmm5, [esi + 16]
			movups xmm6, [esi + 32]
			movaps xmm3, g_rgf1
			shufps xmm3, xmm3, 0x00
			mulps xmm4, xmm3
			movaps xmm3, g_rgf1
			shufps xmm3, xmm3, 0x55
			mulps xmm5, xmm3
			movaps xmm3, g_rgf1
			shufps xmm3, xmm3, 0xaa
			mulps xmm6, xmm3
			addps xmm4, xmm5
			addps xmm4, xmm6
			movaps g_rgf1, xmm4
		}
		pDst->x = g_rgf1[0];
		pDst->y = g_rgf1[1];
		pDst->z = g_rgf1[2];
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

inline void Matrix3Transform(TVector* pDst, const TMatrix3* pMat, const TVector* pSrc, int pCount, int srcPitch)
{
	Matrix3TransformList(pDst, pMat, pSrc, pCount, srcPitch);
}

#endif
