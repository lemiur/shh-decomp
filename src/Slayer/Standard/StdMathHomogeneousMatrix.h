#ifndef STDMATHHOMOGENEOUSMATRIX_H
#define STDMATHHOMOGENEOUSMATRIX_H

#include "StdMathVector.h"

struct TArchive;
struct TMatrix4;
// A full 4x4 matrix, which can also hold a projection. It treats vectors as rows; rl is the translation.
struct TMatrix4x4
{
	TVector4 rx;
	TVector4 ry;
	TVector4 rz;
	TVector4 rl;

	TMatrix4x4() {}
	TMatrix4x4(bool bInit) { if (bInit) Identity(); }
	TMatrix4x4(const TMatrix4& pMat) { Set(pMat); } // FUNCTION: SHH 0x11145b30
	TMatrix4x4(const TMatrix4x4& src) { Set(src); } // FUNCTION: SHH 0x10c8db40
	void Set(const TMatrix4& src);
	void Set(const TMatrix4x4& src);
	void Identity();
	TMatrix4x4 operator*(const TMatrix4x4& mtx) const;
	TVector operator*(const TVector& vec) const;
	TVector4 operator*(const TVector4& vec) const;
	TMatrix4x4& operator*=(const TMatrix4x4& mtx);
	void Multiply(const TMatrix4x4& pMat1, const TMatrix4x4& pMat2);
	static const TMatrix4x4 IDENTITY;
	void InsertScale(const TVector& vSrc);
	void SetToRotation(const TVector& _axis, float rad);
	void SetToOrthoProjection(const TVector& leftBottomNear, const TVector& rightTopFar);
	TArchive& Serialize(TArchive& archive);
};
// Holds the function that inverts a TMatrix4x4.
struct TMatrix4x4Methods
{
	static bool BuildInverse(const TMatrix4x4& in, TMatrix4x4& tmInverse);
};
// Copies all 16 values of another matrix.
inline void TMatrix4x4::Set(const TMatrix4x4& pMat)
{
	rx = pMat.rx;
	ry = pMat.ry;
	rz = pMat.rz;
	rl = pMat.rl;
}
// Makes this the identity matrix, which leaves every vector unchanged.
inline void TMatrix4x4::Identity() // FUNCTION: SHH 0x1007b7b0
{
	rx.Set(1.0f, 0.0f, 0.0f, 0.0f);
	ry.Set(0.0f, 1.0f, 0.0f, 0.0f);
	rz.Set(0.0f, 0.0f, 1.0f, 0.0f);
	rl.Set(0.0f, 0.0f, 0.0f, 1.0f);
}

void Matrix4x4Mul(TMatrix4x4* dst, const TMatrix4x4* lhs, const TMatrix4x4* rhs);
inline void TMatrix4x4::Multiply(const TMatrix4x4& pMat1, const TMatrix4x4& pMat2) // FUNCTION: SHH 0x10c8db60
{
	Matrix4x4Mul(this, &pMat1, &pMat2);
}
// Returns the product of two matrices, which applies this matrix first and then mtx.
inline TMatrix4x4 TMatrix4x4::operator*(const TMatrix4x4& mtx) const // FUNCTION: SHH 0x10c8db80
{
	TMatrix4x4 result;
	result.Multiply(*this, mtx);
	return result;
}
// Returns the vector transformed by this matrix; there is no division by w.
inline TVector4 TMatrix4x4::operator*(const TVector4& vec) const // FUNCTION: SHH 0x110e2de0
{
	return TVector4(
		rx.x * vec.x + ry.x * vec.y + rz.x * vec.z + rl.x * vec.w,
		rx.y * vec.x + ry.y * vec.y + rz.y * vec.z + rl.y * vec.w,
		rx.z * vec.x + ry.z * vec.y + rz.z * vec.z + rl.z * vec.w,
		rx.w * vec.x + ry.w * vec.y + rz.w * vec.z + rl.w * vec.w);
}
// Writes src with rows and columns exchanged to dst; the two must be different matrices.
inline void Matrix4x4Transpose(TMatrix4x4* dst, const TMatrix4x4* src) // FUNCTION: SHH 0x110e2b70
{
	dst->rx.x = src->rx.x; dst->ry.x = src->rx.y; dst->rz.x = src->rx.z; dst->rl.x = src->rx.w;
	dst->rx.y = src->ry.x; dst->ry.y = src->ry.y; dst->rz.y = src->ry.z; dst->rl.y = src->ry.w;
	dst->rx.z = src->rz.x; dst->ry.z = src->rz.y; dst->rz.z = src->rz.z; dst->rl.z = src->rz.w;
	dst->rx.w = src->rl.x; dst->ry.w = src->rl.y; dst->rz.w = src->rl.z; dst->rl.w = src->rl.w;
}
TArchive& operator<<(TArchive& archive, TMatrix4x4& matrix);
#include "./PC/StdMathHomogeneousMatrix_pc.hpp"

#endif
