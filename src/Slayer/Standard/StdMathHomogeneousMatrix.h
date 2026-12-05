#ifndef STDMATHHOMOGENEOUSMATRIX_H
#define STDMATHHOMOGENEOUSMATRIX_H

#include "StdMathVector.h"

struct TArchive;
struct TMatrix4;

struct TMatrix4x4
{
	TVector4 rx;
	TVector4 ry;
	TVector4 rz;
	TVector4 rl;

	TMatrix4x4() {}
	TMatrix4x4(bool bInit) { if (bInit) Identity(); }
	TMatrix4x4(const TMatrix4x4& src) { Set(src); } // FUNCTION: SHH 0x10c8db40
	void Set(const TMatrix4x4& src);
	void Set(const TMatrix4& src);
	void Multiply(const TMatrix4x4& pMat1, const TMatrix4x4& pMat2);
	TMatrix4x4 operator*(const TMatrix4x4& mtx) const;
	TMatrix4x4& operator*=(const TMatrix4x4& mtx);
	void InsertScale(const TVector& vSrc);
	TArchive& Serialize(TArchive& archive);
	void Identity();
	static const TMatrix4x4 IDENTITY;
	TVector4 operator*(const TVector4& vec) const;
	TVector operator*(const TVector& vec) const;
	void SetToRotation(const TVector& _axis, float rad);
	void SetToOrthoProjection(const TVector& leftBottomNear, const TVector& rightTopFar);
};

struct TMatrix4x4Methods
{
	static bool BuildInverse(const TMatrix4x4& in, TMatrix4x4& tmInverse);
};

inline void TMatrix4x4::Set(const TMatrix4x4& pMat)
{
	rx = pMat.rx;
	ry = pMat.ry;
	rz = pMat.rz;
	rl = pMat.rl;
}

inline void TMatrix4x4::Identity() // FUNCTION: SHH 0x1007b7b0
{
	rx.Set(1.0f, 0.0f, 0.0f, 0.0f);
	ry.Set(0.0f, 1.0f, 0.0f, 0.0f);
	rz.Set(0.0f, 0.0f, 1.0f, 0.0f);
	rl.Set(0.0f, 0.0f, 0.0f, 1.0f);
}

void Matrix4x4Mul(TMatrix4x4* dst, const TMatrix4x4* lhs, const TMatrix4x4* rhs);
TArchive& operator<<(TArchive& archive, TMatrix4x4& matrix);

#endif
