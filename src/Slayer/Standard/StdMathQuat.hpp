#ifndef STDMATHQUAT_HPP
#define STDMATHQUAT_HPP

#include "StdMathVector.h"

struct TMatrix4;

struct TQuat : public TVector4
{
};

TQuat MQuatFromMatrix(const TMatrix4& mat);
TQuat MQuatSlerp(const TQuat& quat_p, const TQuat& quat_q, float t, bool bMakeClosest);
TMatrix4 MMatrixFromQuat(const TQuat& q);

#endif
