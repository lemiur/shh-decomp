#include "StdMathMatrix.h"
#include "StdMathPlane.h"














// STUB: SHH 0x10c8bca0 ?GenerateReflectionMatrix@TMatrix4@@QAEXABUTPlane@@@Z // Needs the PC matrix reflection declaration and implementation.


void Matrix3Mul(TMatrix3* pDst, const TMatrix3* p1, const TMatrix3* p2) // STUB: SHH 0x10c8be00 // Needs the original PC math body and reference ordering.
{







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


void Matrix4Inverse(TMatrix4* pDst, const TMatrix4* pSrc) // STUB: SHH 0x10c8c700 // Needs the original PC math body and reference ordering.
{















}
