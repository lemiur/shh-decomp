#ifndef STDMATHMATRIX_H
#define STDMATHMATRIX_H

#include "StdMathVector.h"
#include "StdArchive.h"

struct TMatrix3;
struct TMatrix4x4;
struct TPlane;

// Partial: the data members only (X360: standard\xbox360\stdmathmatrix_x360.hpp, stdmathmatrix.h).
struct TMatrix4 {
	TVector rx; /* +0x000 */
	TVector ry; /* +0x010 */
	TVector rz; /* +0x020 */
	TVector rl; /* +0x030 */
	TMatrix4() {}
	TMatrix4(bool bIdentity) { if (bIdentity) Identity(); }
	TMatrix4(const TVector& pX, const TVector& pY, const TVector& pZ, const TVector& pL)
	{
		rx = pX;
		ry = pY;
		rz = pZ;
		rl = pL;
	}
	TMatrix4(const TMatrix3& pMat, const TVector& pLoc);
	TMatrix4(const TMatrix4& src) : rx(src.rx), ry(src.ry), rz(src.rz), rl(src.rl) {}
	TMatrix4(const TMatrix4x4& src); TMatrix4& operator=(const TMatrix4x4& src);
	bool operator==(const TMatrix4& src) const; // stdmathmatrix_x360.hpp:126
	bool operator!=(const TMatrix4& src) const; // stdmathmatrix_x360.hpp:140
	TVector& GetTranslation() { return rl; }
	const TVector& GetRY() const { return ry; } const TVector& GetRZ() const { return rz; } const TVector& GetTranslation() const { return rl; }
	void SetTranslation(const TVector& v)
	{
		rl = v;
	}
	void Set(const TVector& p1, const TVector& p2, const TVector& p3, const TVector& p4);
	void Set(const TMatrix3& pMat, const TVector& pLoc);
	void Set(const TMatrix4& pMat) { rx = pMat.rx; ry = pMat.ry; rz = pMat.rz; rl = pMat.rl; }
	TMatrix3* Get_Matrix3() { return reinterpret_cast<TMatrix3*>(this); }
	const TMatrix3* Get_Matrix3() const { return reinterpret_cast<const TMatrix3*>(this); }


	void Identity();
	TMatrix4 operator*(const TMatrix4& mat) const;
	TVector operator*(const TVector& vec) const;
	TMatrix4& operator*=(const TMatrix4& p);
	void GenerateReflectionMatrix(const TPlane& plane);
	bool ValidNumbers() const { return rx.ValidNumbers() && ry.ValidNumbers() && rz.ValidNumbers() && rl.ValidNumbers(); } // FUNCTION: SHH 0x1021bc10
	void ExtractScale(TVector* pDst);
	void InsertScale(const TVector& vSrc); void Normalize();
	bool IsEqualTo(const TMatrix4& other, float threshold);
	static const TMatrix4 IDENTITY;
	void WriteToLog(const char* prefix);
	TArchive& Serialize(TArchive& archive);
}; // sizeof 0x40
void Matrix4Transform(TVector* pDst, const TMatrix4* pMtx, const TVector* pSrc);
void Matrix4Mul(TMatrix4* pResult, const TMatrix4* pLeft, const TMatrix4* pRight);
void Matrix4Inverse(TMatrix4* pResult, const TMatrix4* pMatrix);
// Combines two transforms: the result applies this one first and then mat.
inline TMatrix4 TMatrix4::operator*(const TMatrix4& mat) const
{
	TMatrix4 result;
	Matrix4Mul(&result, this, &mat);
	return result;
}
// Appends another transform: the result applies the old value first and then p.
__forceinline TMatrix4& TMatrix4::operator*=(const TMatrix4& p)
{
	TMatrix4 tmp(*this);
	Matrix4Mul(this, &tmp, &p);
	return *this;
}
// Transforms a point, including the translation.
inline TVector TMatrix4::operator*(const TVector& vec) const
{
	TVector result;
	Matrix4Transform(&result, this, &vec);
	return result;
}
void Matrix3Mul(TMatrix3* pDst, const TMatrix3* pMat1, const TMatrix3* pMat2);
struct TMatrix3
{
	void RetrieveScale(TVector* scale) const;
	TVector rx;
	TVector ry;
	TVector rz;
	void Identity();
	TMatrix3() {} TMatrix3(bool bIdentity) { if (bIdentity) Identity(); }
	TMatrix3(const TVector& p1, const TVector& p2, const TVector& p3) { rx = p1; ry = p2; rz = p3; } void Set(const TVector& p1, const TVector& p2, const TVector& p3) { rx = p1; ry = p2; rz = p3; }
	TMatrix3(const TMatrix3& pMat) { rx = pMat.rx; ry = pMat.ry; rz = pMat.rz; }
	void Multiply(const TMatrix3& pMat1, const TMatrix3& pMat2);
	TMatrix3& operator*=(const TMatrix3& p);
	TMatrix3 operator*(const TMatrix3& p) const { TMatrix3 result; Matrix3Mul(&result, this, &p); return result; } // FUNCTION: SHH 0x102e8890
	TVector operator*(const TVector& p) const;
	void ExtractScale(TVector* pDst);
	void InsertScale(const TVector& vSrc);
	static const TMatrix3 IDENTITY;
};
inline TMatrix4::TMatrix4(const TMatrix3& pMat, const TVector& pLoc) // FUNCTION: SHH 0x102e8940
{
	rx = pMat.rx;
	ry = pMat.ry;
	rz = pMat.rz;
	rl = pLoc;
}
inline void TMatrix4::Set(const TMatrix3& pMat, const TVector& pLoc)
{
	rx = pMat.rx;
	ry = pMat.ry;
	rz = pMat.rz;
	rl = pLoc;
}
// Resets the matrix to no rotation, no scale and no translation.
inline void TMatrix4::Identity()
{
	rx.Set(1.0f, 0.0f, 0.0f);
	ry.Set(0.0f, 1.0f, 0.0f);
	rz.Set(0.0f, 0.0f, 1.0f);
	rl.Set(0.0f, 0.0f, 0.0f);
}
// Resets the matrix to no rotation and no scale.
inline void TMatrix3::Identity() // FUNCTION: SHH 0x1021bed0
{
	rx.Set(1.0f, 0.0f, 0.0f);
	ry.Set(0.0f, 1.0f, 0.0f);
	rz.Set(0.0f, 0.0f, 1.0f);
}
// Makes the axes perpendicular and of length 1 again. X keeps its direction; the translation is unchanged.
inline void TMatrix4::Normalize()
{
	rx.Normalize();
	TVector zAxis = rx % ry;
	rz = zAxis;
	rz.Normalize();
	TVector yAxis = rz % rx;
	ry = yAxis;
}
// Passes the three axis vectors through the archive.
inline TArchive& operator<<(TArchive& archive, TMatrix3& matrix) // FUNCTION: SHH 0x110201f0
{
	archive.LabelBegin("TMatrix3");
	archive << matrix.rx << matrix.ry << matrix.rz;
	archive.LabelEnd();
	return archive;
}
// General inverse and equation solver for 3x3 matrices that are not pure rotations.
struct TMatrix3Methods
{
	static bool BuildInverse(const TMatrix3& in, TMatrix3& tmInverse);
	static TVector SolveLinearEquation(const TVector& v1, const TMatrix3& tm1, const TMatrix3& tm2);
};

extern TMatrix4 m4Identity;

void Matrix3Mul(TMatrix3* pDst, const TMatrix3* pMat1, const TMatrix3* pMat2);
void Matrix3Transform(TVector* pDst, const TMatrix3* pMat, const TVector* pVector);
void Matrix3Inverse(TMatrix3* pDst, const TMatrix3* pSrc);
void Matrix3TransformList(TVector* pDst, const TMatrix3* pMat, const TVector* pVector, int pCount, int srcPitch);
void Matrix4TransformList(TVector* pDst, const TMatrix4* pMat, const TVector* pVector, int pCount, int srcPitch);
void Matrix3Copy(TMatrix3* pDst, const TMatrix3* pSrc);
void Matrix4Copy(TMatrix4* pDst, const TMatrix4* pSrc);
bool Matrix3Equals(const TMatrix3& mat1, const TMatrix3& mat2);
bool Matrix4Equals(const TMatrix4& mat1, const TMatrix4& mat2);
bool Matrix4Compare(const TMatrix4& mat1, const TMatrix4& mat2, float fEpsilon);
void Matrix3InverseAffineScale(TMatrix3* pDst, const TMatrix3* pSrc);
void Matrix4InverseAffineScale(TMatrix4* pDst, const TMatrix4* pSrc);
bool Matrix4Interpolate(TMatrix4& dst, const TMatrix4& from, const TMatrix4& to, float t);
bool Matrix4InterpolateScaled(TMatrix4& dst, const TMatrix4& from, const TMatrix4& to, float t);
void Matrix4LookAt(TMatrix4& mOut, const TVector& vEyeLoc, const TVector& vAtLoc, const TVector& vUp);
void Matrix3Construct(TMatrix3& dst, float xRot, float yRot, float zRot);
void Matrix4Construct(TMatrix4& dst, float xRot, float yRot, float zRot, const TVector& translation);
// Passes the three axis vectors and the translation through the archive.
inline TArchive& TMatrix4::Serialize(TArchive& archive) // FUNCTION: SHH 0x100d0dd0
{
	archive.LabelBegin("TMatrix4");
	archive << rx;
	archive << ry;
	archive << rz;
	archive << rl;
	archive.LabelEnd();
	return archive;
}
// Lets a matrix be used with the archive's << operator; see Serialize().
inline TArchive& operator<<(TArchive& archive, TMatrix4& matrix) // FUNCTION: SHH 0x100d0ed0
{
	return matrix.Serialize(archive);
}

namespace opt
{
	template <> struct IsPOD<TMatrix4> : public detail::IsPODTrue {};
}
// Returns true only if all elements are exactly equal. Unlike Matrix4Equals(), it ignores the padding.
inline bool TMatrix4::operator==(const TMatrix4& src) const
{
	if (rx != src.rx)
		return false;
	if (ry != src.ry)
		return false;
	if (rz != src.rz)
		return false;
	if (rl != src.rl)
		return false;
	return true;
}
// Multiplies the length of each axis by the matching component of vSrc.
inline void TMatrix3::InsertScale(const TVector& vSrc) // FUNCTION: SHH 0x107af350
{
	rx *= vSrc.x;
	ry *= vSrc.y;
	rz *= vSrc.z;
}
// Multiplies the length of each axis by the matching component of vSrc. The translation is not scaled.
inline void TMatrix4::InsertScale(const TVector& vSrc)
{
	Get_Matrix3()->InsertScale(vSrc);
}
inline bool TMatrix4::operator!=(const TMatrix4& src) const { if (rx != src.rx) return true; if (ry != src.ry) return true; if (rz != src.rz) return true; if (rl != src.rl) return true; return false; } // FUNCTION: SHH 0x102e0f70
inline TVector TMatrix3::operator*(const TVector& p) const
{
	TVector result;
	Matrix3Transform(&result, this, &p);
	return result;
}

#endif
