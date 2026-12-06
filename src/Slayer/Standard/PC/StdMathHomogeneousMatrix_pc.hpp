#ifndef STDMATHHOMOGENEOUSMATRIX_PC_HPP
#define STDMATHHOMOGENEOUSMATRIX_PC_HPP

#include "../StdMathHomogeneousMatrix.h"
#include "../StdMathMatrix.h"

// The PC counterpart of the X360 stdmathhomogeneousmatrix_x360.hpp: a 4x3 matrix widened to 4x4.
inline void TMatrix4x4::Set(const TMatrix4& pMat)
{
	rx.Set(pMat.rx.x, pMat.rx.y, pMat.rx.z, 0.0f);
	ry.Set(pMat.ry.x, pMat.ry.y, pMat.ry.z, 0.0f);
	rz.Set(pMat.rz.x, pMat.rz.y, pMat.rz.z, 0.0f);
	rl.Set(pMat.rl.x, pMat.rl.y, pMat.rl.z, 1.0f);
}

#endif
