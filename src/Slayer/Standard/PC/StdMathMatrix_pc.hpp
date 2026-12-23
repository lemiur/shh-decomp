#ifndef STDMATHMATRIX_PC_HPP
#define STDMATHMATRIX_PC_HPP
#include <exception>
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
	reinterpret_cast<TMatrix3*>(this)->ExtractScale(pDst);
}










// ORIGINAL-ASM: the SSE path is a hand-written __asm block (esi loaded from pMat; movups, shufps, mulps, addps through the
// function-static g_rgf1); the C fallback beside it is compiled
inline void Matrix3Transform(TVector* pDst, const TMatrix3* pMat, const TVector* pVector) // FUNCTION: SHH 0x1007f570 // ORIGINAL-ASM: original PC inline __asm SSE transform (checked <xmmintrin.h> under /O2 /Ob2: forces ebp + and esp,-16, CSEs g_rgf1 load, uses xmm0-xmm3; retail has no ebp/alignment, reloads g_rgf1 3x into xmm3, uses xmm4-xmm6; X360 uses scalar stdmathmatrix_x360.hpp:95-101); needs owner ruling on counting ORIGINAL-ASM functions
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

// ORIGINAL-ASM: the SSE path is a hand-written __asm block (esi loaded from pMat; movups, shufps, mulps, addps through two
// aligned local arrays); the C fallback beside it is compiled
inline void Matrix4Transform(TVector* pDst, const TMatrix4* pMat, const TVector* pVector) // FUNCTION: SHH 0x1007fa20 // ORIGINAL-ASM: original PC inline __asm SSE transform (checked <xmmintrin.h> under /O2 /Ob2: loads rgf1 once, uses xmm0-xmm3, no esi save, frame 0x20; retail reloads rgf1 3x into xmm3, uses xmm4-xmm7, saves/reloads esi, frame 0x2c; X360 uses scalar stdmathmatrix_x360.hpp:205-215); needs owner ruling on counting ORIGINAL-ASM functions
{
	if (g_bUseSSE)
	{
		__declspec(align(16)) float rgf1[4];
		__declspec(align(16)) float rgf2[4];
		rgf2[0] = pMat->rl.x;
		rgf2[1] = pMat->rl.y;
		rgf2[2] = pMat->rl.z;
		rgf1[0] = pVector->x;
		rgf1[1] = pVector->y;
		rgf1[2] = pVector->z;
		__asm
		{
			mov esi, pMat
			movups xmm4, [esi]
			movups xmm5, [esi + 16]
			movups xmm6, [esi + 32]
			movups xmm7, rgf2
			movaps xmm3, rgf1
			shufps xmm3, xmm3, 0x00
			mulps xmm4, xmm3
			movaps xmm3, rgf1
			shufps xmm3, xmm3, 0x55
			mulps xmm5, xmm3
			movaps xmm3, rgf1
			shufps xmm3, xmm3, 0xaa
			mulps xmm6, xmm3
			addps xmm4, xmm5
			addps xmm6, xmm7
			addps xmm4, xmm6
			movaps rgf1, xmm4
		}
		pDst->x = rgf1[0];
		pDst->y = rgf1[1];
		pDst->z = rgf1[2];
	}
	else
	{
		float x = pVector->x;
		float y = pVector->y;
		float z = pVector->z;
		pDst->x = (pMat->rx.x * x) + (pMat->ry.x * y) + (pMat->rz.x * z) + pMat->rl.x;
		pDst->y = (pMat->rx.y * x) + (pMat->ry.y * y) + (pMat->rz.y * z) + pMat->rl.y;
		pDst->z = (pMat->rx.z * x) + (pMat->ry.z * y) + (pMat->rz.z * z) + pMat->rl.z;
	}
}

inline void Matrix3Transform(TVector* pDst, const TMatrix3* pMat, const TVector* pSrc, int pCount, int srcPitch)
{
	Matrix3TransformList(pDst, pMat, pSrc, pCount, srcPitch);
}
inline void Matrix4Transform(TVector* pDst, const TMatrix4* pMat, const TVector* pVector, int pCount, int srcPitch) { Matrix4TransformList(pDst, pMat, pVector, pCount, srcPitch); }
#endif
