#include "StdMathMatrix.h"
#include "StdMathPlane.h"














void TMatrix4::GenerateReflectionMatrix(const TPlane& plane) // STUB: SHH 0x10c8bca0 // Retail loads the destination row before the final cvtsd2ss of each product; ours converts first.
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
		vd[i][i] = 1.0 - 2.0 * pPlane[i] * pPlane[i];
		vd[j][i] = -2.0 * pPlane[i] * pPlane[j];
		vd[k][i] = -2.0 * pPlane[i] * pPlane[k];
		vd[3][i] = 2.0 * pPlane[i] * pPlane[3];
	}
}



void Matrix3Mul(TMatrix3* pDst, const TMatrix3* p1, const TMatrix3* p2) // FUNCTION: SHH 0x10c8be00
{
	float* vd[3] = { &pDst->rx.x, &pDst->ry.x, &pDst->rz.x };
	const float* v1[3] = { &p1->rx.x, &p1->ry.x, &p1->rz.x };
	const float* v2[3] = { &p2->rx.x, &p2->ry.x, &p2->rz.x };
	for (int i = 0; i < 3; ++i)
		for (int j = 0; j < 3; ++j)
			vd[i][j] = (double)v1[i][0] * v2[0][j] + (double)v1[i][1] * v2[1][j] + (double)v1[i][2] * v2[2][j];

}


void Matrix4Mul(TMatrix4* pDst, const TMatrix4* p1, const TMatrix4* p2) // STUB: SHH 0x10c8bf00 // Needs the original PC math body and reference ordering.
{











}




void Matrix4Mul(TMatrix4* pDst, const TMatrix4* p1, const TMatrix3* p2) // STUB: SHH 0x10c8c350 // Needs the original PC math body and reference ordering.
{
















}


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
