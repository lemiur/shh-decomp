#ifndef STDMATHHOMOGENEOUSMATRIX_PC_HPP
#define STDMATHHOMOGENEOUSMATRIX_PC_HPP

#include "../StdMathHomogeneousMatrix.h"
#include "../StdMathMatrix.h"
#include "../StdAssert.h"
#include "../Standard.h"
#include "../StdTypes.h"

// The PC counterpart of the X360 stdmathhomogeneousmatrix_x360.hpp: a 4x3 matrix widened to 4x4.
inline void TMatrix4x4::Set(const TMatrix4& pMat) // FUNCTION: SHH 0x103463e0
{
	rx.Set(pMat.rx.x, pMat.rx.y, pMat.rx.z, 0.0f);
	ry.Set(pMat.ry.x, pMat.ry.y, pMat.ry.z, 0.0f);
	rz.Set(pMat.rz.x, pMat.rz.y, pMat.rz.z, 0.0f);
	rl.Set(pMat.rl.x, pMat.rl.y, pMat.rl.z, 1.0f);
}










































































































// Copies the rotation and position and drops the fourth column. The result is only equal if that column is 0,
// 0, 0, 1.
inline TMatrix4& TMatrix4::operator=(const TMatrix4x4& src) // FUNCTION: SHH 0x103466b0
{
	rx.x = src.rx.x; rx.y = src.rx.y; rx.z = src.rx.z;
	ry.x = src.ry.x; ry.y = src.ry.y; ry.z = src.ry.z;
	rz.x = src.rz.x; rz.y = src.rz.y; rz.z = src.rz.z;
	rl.x = src.rl.x; rl.y = src.rl.y; rl.z = src.rl.z;
	return *this;
}
// ORIGINAL-ASM: the SSE path is a hand-written __asm block (esi, edi and edx loaded from the arguments; movups, shufps, mulps, addps); the C fallback beside it is compiled
inline void Matrix4x4Mul(TMatrix4x4* pDst, const TMatrix4x4* p1, const TMatrix4x4* p2) // FUNCTION: SHH 0x10346780 // ORIGINAL-ASM: original PC inline __asm SSE matmul (checked <xmmintrin.h> under /Od /Ob1: forces and esp,-16 and stack spills; retail keeps unaligned frame, esi/edi/edx, xmm0-xmm7 live, shufps xmm0,xmm2,0; X360 uses scalar stdmathhomogeneousmatrix_x360.hpp:136-155); needs owner ruling on counting ORIGINAL-ASM functions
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
			mov edx, pDst
			movups xmm4, [edi]
			movups xmm5, [edi + 0x10]
			movups xmm6, [edi + 0x20]
			movups xmm7, [edi + 0x30]
			movups xmm0, [esi]
			movaps xmm1, xmm0
			movaps xmm2, xmm0
			movaps xmm3, xmm0
			shufps xmm0, xmm2, 0x00
			shufps xmm1, xmm2, 0x55
			shufps xmm2, xmm2, 0xAA
			shufps xmm3, xmm3, 0xFF
			mulps xmm0, xmm4
			mulps xmm1, xmm5
			mulps xmm2, xmm6
			mulps xmm3, xmm7
			addps xmm0, xmm1
			addps xmm0, xmm2
			addps xmm0, xmm3
			movups [edx], xmm0
			movups xmm0, [esi + 0x10]
			movaps xmm1, xmm0
			movaps xmm2, xmm0
			movaps xmm3, xmm0
			shufps xmm0, xmm2, 0x00
			shufps xmm1, xmm2, 0x55
			shufps xmm2, xmm2, 0xAA
			shufps xmm3, xmm3, 0xFF
			mulps xmm0, xmm4
			mulps xmm1, xmm5
			mulps xmm2, xmm6
			mulps xmm3, xmm7
			addps xmm0, xmm1
			addps xmm0, xmm2
			addps xmm0, xmm3
			movups [edx + 0x10], xmm0
			movups xmm0, [esi + 0x20]
			movaps xmm1, xmm0
			movaps xmm2, xmm0
			movaps xmm3, xmm0
			shufps xmm0, xmm2, 0x00
			shufps xmm1, xmm2, 0x55
			shufps xmm2, xmm2, 0xAA
			shufps xmm3, xmm3, 0xFF
			mulps xmm0, xmm4
			mulps xmm1, xmm5
			mulps xmm2, xmm6
			mulps xmm3, xmm7
			addps xmm0, xmm1
			addps xmm0, xmm2
			addps xmm0, xmm3
			movups [edx + 0x20], xmm0
			movups xmm0, [esi + 0x30]
			movaps xmm1, xmm0
			movaps xmm2, xmm0
			movaps xmm3, xmm0
			shufps xmm0, xmm2, 0x00
			shufps xmm1, xmm2, 0x55
			shufps xmm2, xmm2, 0xAA
			shufps xmm3, xmm3, 0xFF
			mulps xmm0, xmm4
			mulps xmm1, xmm5
			mulps xmm2, xmm6
			mulps xmm3, xmm7
			addps xmm0, xmm1
			addps xmm0, xmm2
			addps xmm0, xmm3
			movups [edx + 0x30], xmm0
		}
	}
	else
	{
		float* vd[4] = { &pDst->rx.x, &pDst->ry.x, &pDst->rz.x, &pDst->rl.x };
		const float* v1[4] = { &p1->rx.x, &p1->ry.x, &p1->rz.x, &p1->rl.x };
		const float* v2[4] = { &p2->rx.x, &p2->ry.x, &p2->rz.x, &p2->rl.x };
		for (int i = 0; i < 4; i++)
		{
			for (int j = 0; j < 4; j++)
			{
				float sum = 0.0f;
				for (int k = 0; k < 4; k++)
					sum += v1[i][k] * v2[k][j];
				vd[i][j] = sum;
			}
		}
	}
}

#endif
