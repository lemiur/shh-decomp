#ifndef STDMATHHOMOGENEOUSMATRIX_H
#define STDMATHHOMOGENEOUSMATRIX_H

#include "StdMathVector.h"

struct TMatrix4x4
{
	TVector4 rx;
	TVector4 ry;
	TVector4 rz;
	TVector4 rl;

	TMatrix4x4() {}
	TMatrix4x4(bool bInit) { if (bInit) Identity(); }
	void Identity();
	static const TMatrix4x4 IDENTITY;
	TVector4 operator*(const TVector4& vec) const;
	void SetToRotation(const TVector& _axis, float rad);
	void SetToOrthoProjection(const TVector& leftBottomNear, const TVector& rightTopFar);
};

struct TMatrix4x4Methods
{
	static bool BuildInverse(const TMatrix4x4& in, TMatrix4x4& tmInverse);
};

inline void TMatrix4x4::Identity() // FUNCTION: SHH 0x1007b7b0
{
	rx.Set(1.0f, 0.0f, 0.0f, 0.0f);
	ry.Set(0.0f, 1.0f, 0.0f, 0.0f);
	rz.Set(0.0f, 0.0f, 1.0f, 0.0f);
	rl.Set(0.0f, 0.0f, 0.0f, 1.0f);
}

#endif
