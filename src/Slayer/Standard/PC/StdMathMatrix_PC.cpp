#include "StdMathMatrix.h"
#include "StdMathPlane.h"
#include "StdAssert.h"
#include "Standard.h"
#include "StdTypes.h"
// path: Slayer\Standard\pc\StdMathMatrix_PC.cpp
#include <exception>








// Turns this matrix into a reflection across the plane. The normal of the plane must have a length of 1.
void TMatrix4::GenerateReflectionMatrix(const TPlane& plane) // FUNCTION: SHH 0x10c8bca0
{
	typedef float* TVecArray[4];
	TVecArray vd = { &rx.x, &ry.x, &rz.x, &rl.x };
	const float* pPlane = &plane.n.x;
	int i;
	for (i = 0; i < 3; ++i)
	{
		int j = i + 1;
		int k = i + 2;
		if (j >= 3) j -= 3;
		if (k >= 3) k -= 3;
		vd[i][i] = 1.0f - 2.0f * pPlane[i] * pPlane[i];
		vd[j][i] = -2.0f * pPlane[i] * pPlane[j];
		vd[k][i] = -2.0f * pPlane[i] * pPlane[k];
		vd[3][i] = 2.0f * pPlane[i] * plane.d;
	}
}

// Sets pDst to p1 * p2, which applies the rotation p1 first and then p2. pDst must be a different matrix from
// p1 and p2.
void Matrix3Mul(TMatrix3* pDst, const TMatrix3* p1, const TMatrix3* p2) // FUNCTION: SHH 0x10c8be00
{
	float* vd[3] = { &pDst->rx.x, &pDst->ry.x, &pDst->rz.x };
	const float* v1[3] = { &p1->rx.x, &p1->ry.x, &p1->rz.x };
	const float* v2[3] = { &p2->rx.x, &p2->ry.x, &p2->rz.x };
	for (int i = 0; i < 3; ++i)
		for (int j = 0; j < 3; ++j)
			vd[i][j] = (double)v1[i][0] * v2[0][j] + (double)v1[i][1] * v2[1][j] + (double)v1[i][2] * v2[2][j];

}









// ORIGINAL-ASM: the SSE path is a hand-written __asm block (esi, edi and ebx loaded from the arguments; movaps, shufps, mulps,
// addps); the C fallback beside it is compiled
void Matrix4Mul(TMatrix4* pDst, const TMatrix4* p1, const TMatrix4* p2) // FUNCTION: SHH 0x10c8bf00 // ORIGINAL-ASM: original PC inline __asm SSE matmul (checked <xmmintrin.h> under /Od /Ob1: forces and esp,-16 and stack spills; retail keeps unaligned frame, esi/edi/ebx, xmm0-xmm2/xmm4-xmm7 live; X360 uses scalar StdMathMatrix_X360.cpp:55-67); needs owner ruling on counting ORIGINAL-ASM functions
{
	if (g_bUseSSE)
	{
		ASSERTMSG(((Ulong)(pDst) & 0xF) == 0, TErrorString("Address 0x%08X not 16-byte aligned!", pDst));
		ASSERTMSG(((Ulong)(p1) & 0xF) == 0, TErrorString("Address 0x%08X not 16-byte aligned!", p1));
		ASSERTMSG(((Ulong)(p2) & 0xF) == 0, TErrorString("Address 0x%08X not 16-byte aligned!", p2));
		__asm
		{
			mov esi, p1
			mov edi, p2
			mov ebx, pDst
			movaps xmm4, [edi]
			movaps xmm5, [edi + 0x10]
			movaps xmm6, [edi + 0x20]
			movaps xmm7, [edi + 0x30]
			movaps xmm0, [esi]
			movaps xmm1, xmm0
			movaps xmm2, xmm0
			shufps xmm0, xmm0, 0x00
			shufps xmm1, xmm1, 0x55
			shufps xmm2, xmm2, 0xaa
			mulps xmm0, xmm4
			mulps xmm1, xmm5
			mulps xmm2, xmm6
			addps xmm0, xmm1
			addps xmm0, xmm2
			movaps [ebx], xmm0
			movaps xmm0, [esi + 0x10]
			movaps xmm1, xmm0
			movaps xmm2, xmm0
			shufps xmm0, xmm0, 0x00
			shufps xmm1, xmm1, 0x55
			shufps xmm2, xmm2, 0xaa
			mulps xmm0, xmm4
			mulps xmm1, xmm5
			mulps xmm2, xmm6
			addps xmm0, xmm1
			addps xmm0, xmm2
			movaps [ebx + 0x10], xmm0
			movaps xmm0, [esi + 0x20]
			movaps xmm1, xmm0
			movaps xmm2, xmm0
			shufps xmm0, xmm0, 0x00
			shufps xmm1, xmm1, 0x55
			shufps xmm2, xmm2, 0xaa
			mulps xmm0, xmm4
			mulps xmm1, xmm5
			mulps xmm2, xmm6
			addps xmm0, xmm1
			addps xmm0, xmm2
			movaps [ebx + 0x20], xmm0
			movaps xmm0, [esi + 0x30]
			movaps xmm1, xmm0
			movaps xmm2, xmm0
			shufps xmm0, xmm0, 0x00
			shufps xmm1, xmm1, 0x55
			shufps xmm2, xmm2, 0xaa
			mulps xmm0, xmm4
			mulps xmm1, xmm5
			mulps xmm2, xmm6
			addps xmm0, xmm1
			addps xmm0, xmm2
			addps xmm0, xmm7
			movaps [ebx + 0x30], xmm0
		}
	}
	else
	{
		float* vd[4] = { &pDst->rx.x, &pDst->ry.x, &pDst->rz.x, &pDst->rl.x };
		const float* v1[4] = { &p1->rx.x, &p1->ry.x, &p1->rz.x, &p1->rl.x };
		const float* v2[4] = { &p2->rx.x, &p2->ry.x, &p2->rz.x, &p2->rl.x };
		for (int i = 0; i < 3; ++i)
			for (int j = 0; j < 3; ++j)
				vd[i][j] = (double)v1[i][0] * v2[0][j] + (double)v1[i][1] * v2[1][j] + (double)v1[i][2] * v2[2][j];
		vd[3][0] = (double)v1[3][0] * v2[0][0] + (double)v1[3][1] * v2[1][0] + (double)v1[3][2] * v2[2][0] + v2[3][0];
		vd[3][1] = (double)v1[3][0] * v2[0][1] + (double)v1[3][1] * v2[1][1] + (double)v1[3][2] * v2[2][1] + v2[3][1];
		vd[3][2] = (double)v1[3][0] * v2[0][2] + (double)v1[3][1] * v2[1][2] + (double)v1[3][2] * v2[2][2] + v2[3][2];
	}
}
















// ORIGINAL-ASM: the SSE path is a hand-written __asm block (esi, edi and ebx loaded from the arguments; movaps, shufps, mulps,
// addps); the C fallback beside it is compiled
void Matrix4Mul(TMatrix4* pDst, const TMatrix4* p1, const TMatrix3* p2) // FUNCTION: SHH 0x10c8c350 // ORIGINAL-ASM: original PC inline __asm SSE matmul (checked <xmmintrin.h> under /Od /Ob1: forces and esp,-16 and stack spills; retail keeps unaligned frame, esi/edi/ebx, xmm0-xmm2/xmm4-xmm6 live; X360 uses scalar StdMathMatrix_X360.cpp:73-90); needs owner ruling on counting ORIGINAL-ASM functions
{
	ASSERTMSG(((Ulong)(pDst) & 0xF) == 0, TErrorString("Address 0x%08X not 16-byte aligned!", pDst));
	ASSERTMSG(((Ulong)(p1) & 0xF) == 0, TErrorString("Address 0x%08X not 16-byte aligned!", p1));
	ASSERTMSG(((Ulong)(p2) & 0xF) == 0, TErrorString("Address 0x%08X not 16-byte aligned!", p2));
	if (g_bUseSSE)
	{
		__asm
		{
			mov esi, p1
			mov edi, p2
			mov ebx, pDst
			movaps xmm4, [edi]
			movaps xmm5, [edi + 0x10]
			movaps xmm6, [edi + 0x20]
			movaps xmm0, [esi]
			movaps xmm1, xmm0
			movaps xmm2, xmm0
			shufps xmm0, xmm0, 0x00
			shufps xmm1, xmm1, 0x55
			shufps xmm2, xmm2, 0xaa
			mulps xmm0, xmm4
			mulps xmm1, xmm5
			mulps xmm2, xmm6
			addps xmm0, xmm1
			addps xmm0, xmm2
			movaps [ebx], xmm0
			movaps xmm0, [esi + 0x10]
			movaps xmm1, xmm0
			movaps xmm2, xmm0
			shufps xmm0, xmm0, 0x00
			shufps xmm1, xmm1, 0x55
			shufps xmm2, xmm2, 0xaa
			mulps xmm0, xmm4
			mulps xmm1, xmm5
			mulps xmm2, xmm6
			addps xmm0, xmm1
			addps xmm0, xmm2
			movaps [ebx + 0x10], xmm0
			movaps xmm0, [esi + 0x20]
			movaps xmm1, xmm0
			movaps xmm2, xmm0
			shufps xmm0, xmm0, 0x00
			shufps xmm1, xmm1, 0x55
			shufps xmm2, xmm2, 0xaa
			mulps xmm0, xmm4
			mulps xmm1, xmm5
			mulps xmm2, xmm6
			addps xmm0, xmm1
			addps xmm0, xmm2
			movaps [ebx + 0x20], xmm0
			movaps xmm0, [esi + 0x30]
			movaps [ebx + 0x30], xmm0
		}
	}
	else
	{
		float* vd[4] = { &pDst->rx.x, &pDst->ry.x, &pDst->rz.x, NULL };
		const float* v1[4] = { &p1->rx.x, &p1->ry.x, &p1->rz.x, NULL };
		const float* v2[4] = { &p2->rx.x, &p2->ry.x, &p2->rz.x, NULL };
		for (int i = 0; i < 3; ++i)
			for (int j = 0; j < 3; ++j)
				vd[i][j] = (double)v1[i][0] * v2[0][j] + (double)v1[i][1] * v2[1][j] + (double)v1[i][2] * v2[2][j];
		pDst->rl = p1->rl;
	}
}

// Inverts a rotation by swapping rows and columns. The result is wrong for a matrix that also scales. pDst must
// be a different matrix from pSrc.
void Matrix3Inverse(TMatrix3* pDst, const TMatrix3* pSrc) // FUNCTION: SHH 0x10c8c690
{
	pDst->rx.x = pSrc->rx.x;
	pDst->rx.y = pSrc->ry.x;
	pDst->rx.z = pSrc->rz.x;
	pDst->ry.x = pSrc->rx.y;
	pDst->ry.y = pSrc->ry.y;
	pDst->ry.z = pSrc->rz.y;
	pDst->rz.x = pSrc->rx.z;
	pDst->rz.y = pSrc->ry.z;
	pDst->rz.z = pSrc->rz.z;


}

// Inverts a matrix that only rotates and moves, but does not scale. pDst must not be pSrc.
void Matrix4Inverse(TMatrix4* pDst, const TMatrix4* pSrc) // FUNCTION: SHH 0x10c8c700
{
	pDst->rx.x = pSrc->rx.x;
	pDst->rx.y = pSrc->ry.x;
	pDst->rx.z = pSrc->rz.x;
	pDst->ry.x = pSrc->rx.y;
	pDst->ry.y = pSrc->ry.y;
	pDst->ry.z = pSrc->rz.y;
	pDst->rz.x = pSrc->rx.z;
	pDst->rz.y = pSrc->ry.z;
	pDst->rz.z = pSrc->rz.z;
	pDst->rl.x = -((double)pDst->rx.x * pSrc->rl.x + (double)pDst->ry.x * pSrc->rl.y + (double)pDst->rz.x * pSrc->rl.z);
	pDst->rl.y = -((double)pDst->rx.y * pSrc->rl.x + (double)pDst->ry.y * pSrc->rl.y + (double)pDst->rz.y * pSrc->rl.z);
	pDst->rl.z = -((double)pDst->rx.z * pSrc->rl.x + (double)pDst->ry.z * pSrc->rl.y + (double)pDst->rz.z * pSrc->rl.z);














}
