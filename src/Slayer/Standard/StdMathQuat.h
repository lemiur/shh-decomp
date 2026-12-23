#ifndef STDMATHQUAT_H
#define STDMATHQUAT_H

#include "StdMathVector.h"

struct TMatrix3;
struct TMatrix4;
struct TQuat;
struct TQuatU;
// A rotation as an axis in x, y, z and an angle in radians in w.
struct TAxisAngle : public TVector4
{
	TAxisAngle() {}
	TAxisAngle(const TVector& axis, float angle) { w = angle; x = axis.x; y = axis.y; z = axis.z; }
	TAxisAngle(const TQuat& q);
	TAxisAngle(const TAxisAngle& aa) { Set(aa); }
	TAxisAngle operator+(const TAxisAngle&) const;
	float GetNumRevs();
	void AddNumRevs(float);
	void SetAngle(float angle) { w = angle; }
	void SetAxis(const TVector& axis) { x = axis.x; y = axis.y; z = axis.z; }
};
// A rotation stored as a quaternion: the vector part in x, y, z and the scalar part in w.
struct TQuat : public TVector4
{
	TQuat(bool identity = false) { if (identity) Identity(); }
	TQuat(float _x, float _y, float _z, float _w) { x = _x; y = _y; z = _z; w = _w; }
	TQuat(float* p);
	TQuat(const TMatrix4& mat) { Set(mat); }
	TQuat(const TMatrix3& mat) { Set(mat); }
	TQuat(const TAxisAngle& aa) { Set(aa); }
	TQuat(const TQuat& copy) { x = copy.x; y = copy.y; z = copy.z; w = copy.w; }
	TQuat(const TQuatU&);
	void Set(float _x, float _y, float _z, float _w) { TVector4::Set(_x, _y, _z, _w); }
	void Set(const TMatrix4& mat);
	void Set(const TMatrix3& mat);
	void Set(const TAxisAngle& aa);
	void Identity() { x = y = z = 0.0f; w = 1.0f; }
	bool IsIdentity() const;
	void Normalize();
	float* ToFloatPtr() { return &x; }
	float& operator[](int i) { return (&x)[i]; }
	const float& operator[](int i) const { return (&x)[i]; }
	TQuat operator~() const;
	TQuat operator-() const { return TQuat(-x, -y, -z, -w); }
	TQuat operator-(const TQuat& q) const;
	TQuat operator*(float s) const;
	TQuat operator*(const TVector& v) const;
	TQuat operator*(const TQuat& q) const;
	TQuat operator/(float s) const;
	TQuat operator/(const TQuat& q) const;
	TQuat operator+(const TQuat& q) const;
	TQuat& operator*=(float s);
	TQuat& operator*=(const TQuat& q);
	TQuat& operator/=(float s);
	TQuat& operator-=(const TQuat& q);
	TQuat& operator+=(const TQuat& q);
	bool operator==(const TQuat& q) const;
	void MakeMatrix(TMatrix4& mat) const;
	void MakeAxisAngle(TAxisAngle& axisAng) const;
	TQuat& MakeClosest(const TQuat& qto);
};
// A quaternion that starts as the identity; the type of the constant identQuat.
struct TIdentityQuat : public TQuat
{
	TIdentityQuat() : TQuat(true) {}
};

extern const TIdentityQuat identQuat;

TQuat MQuatInverse(const TQuat& q);
TQuat MQuatMultiply(const TQuat& q, const TVector& v);
TVector MQuatRotate(const TQuat& q, const TVector& v);
TQuat MQuatConjugate(const TQuat& q);
TQuat MQuatLogN(const TQuat& q);
TQuat MQuatExp(const TQuat& q);
TQuat MQuatSlerp(const TQuat& quat_p, const TQuat& quat_q, float t, bool bMakeClosest);
TQuat MQuatLnDif(const TQuat& p, const TQuat& q);
TQuat MQuatCompA(const TQuat& qprev, const TQuat& q, const TQuat& qnext);
TQuat MQuatSquad(const TQuat& p, const TQuat& a, const TQuat& b, const TQuat& q, float t);
TQuat MQuatOrthog(const TQuat& p, const TVector& axis);
TQuat MQuatSquadrev(float angle, const TVector& axis, const TQuat& p, const TQuat& a, const TQuat& b, const TQuat& q, float t);
TQuat MQuatFromAxisAng(float ang, const TVector& axis);
TQuat MQuatFromAxisAng(const TAxisAngle& aa);
TAxisAngle MAxisAngFromQuat(const TQuat& q);
TAxisAngle MAxisAngFromQuatToQuat(const TQuat& p, const TQuat& q);
TQuat MQuatFromMatrix(const TMatrix4& mat);
TMatrix4 MMatrixFromQuat(const TQuat& q);
TQuat MQuatFromMatrix3(const TMatrix3& mat);
TMatrix4 MMatrixFromQuatConjugate(const TQuat& q);
TMatrix3 MMatrix3FromQuat(const TQuat& q);
TMatrix4 MMatrixFromAxisAng(float ang, const TVector& axis);
void MMatrixFromRotTrans(TMatrix4& mat, const TQuat& q, const TVector& r);
void MMatrixFromRotTransMultiply(TMatrix4& out, const TQuat& q, const TVector& r);
void MQuatScale(TQuat& out, const TQuat& q, float scale);
float MQuatError(TQuat& q1, TQuat& q2);
bool MQuatValid(TQuat& q);
void MVectMAXToSlayer(TVector& Vect);
void MQuatMAXToSlayer(TQuat& Quat);
// Passes the four components through the archive.
inline TArchive& operator<<(TArchive& archive, TQuat& quat) { archive.LabelBegin("TQuat"); archive << quat.x << quat.y << quat.z << quat.w; archive.LabelEnd(); return archive; } // FUNCTION: SHH 0x10134ff0

#include "StdMathQuat.hpp"

#endif
