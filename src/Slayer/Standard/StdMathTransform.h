#ifndef STDMATHTRANSFORM_H
#define STDMATHTRANSFORM_H

#include "StdMathHomogeneousMatrix.h"
#include "StdMathMatrix.h"
#include "StdMathPlane.h"
#include "StdMathQuat.h"

struct TPlane;
struct TTransform {
	enum EAppliedFlags {
		appliedNone = 0,
		appliedLocalScale = 1,
		appliedLocalRotation = 2,
		appliedTranslation = 4,
		appliedScale = 8,
		appliedRotation = 16,
		appliedMatrix = 28,
		appliedAllScale = 9,
		appliedAll = -1,
	}; // sizeof 0x4
	enum EDirtyFlags {
		dirtyNone = 0,
		dirtyInverse = 1,
		dirtyFull = 2,
		dirtyFullInverse = 4,
		dirtyAllFull = 6,
		dirtyAll = -1,
	}; // sizeof 0x4
	TTransform();
	TTransform(const TTransform& tt);
	TTransform(const TMatrix4x4& in);
	~TTransform();
	void Identity();
	void ResetMatrix();
	void ApplyMatrix(const TMatrix4x4& in);
	void Set(const TTransform& tt);
	void ApplyTransform(const TTransform& tt);
	void ResetLocalRotation();
	void SetLocalRotation(const TVector& vRotation);
	void ApplyLocalRotation(const TVector& vRotation);
	TVector GetLocalRotation();
	void ResetLocalScale();
	void SetLocalScale(const TVector& vScale);
	void ApplyLocalScale(const TVector& vScale);
	TVector GetLocalScale();
	void ApplyRotation(const TVector& vAxis, float fAlpha);
	void ApplyScale(const TVector& vScale);
	void ApplyTranslation(const TVector& vOffset);
	void ApplyRotateParallelToPlane(const TPlane& tpOrig, const TPlane& tpNew);
	void ApplyRotateParallelToPlane(const TVector& vOrig, const TVector& vNew);
	void ApplyRotateNormal(const TVector& vOrig, const TVector& vNew);
	void SetMatrix(const TMatrix4x4& in);
	TVector GetTranslation();
	TVector GetInverseTranslation();
	TMatrix4x4 GetInverse();
	void GetInverse(TMatrix4x4& out);
	TMatrix4x4 GetFullInverseMatrix();
	void GetFullInverseMatrix(TMatrix4x4& out);
	TMatrix4x4 GetMatrix();
	void GetMatrix(TMatrix4x4& out);
	TMatrix4x4 GetFullMatrix();
	void GetFullMatrix(TMatrix4x4& out);
	void Transform(TVector* pvDst, const TVector* pvSrc, int nCount);
	void Transform(TVector& vDst, const TVector& vSrc);
	TVector Transform(const TVector& vSrc);
	TPlane Transform(const TPlane& tp);
	void InverseTransform(TVector* pvDst, const TVector* pvSrc, int nCount);
	void InverseTransform(TVector& vDst, const TVector& vSrc);
	TVector InverseTransform(const TVector& vSrc);
	TPlane InverseTransform(const TPlane& tp);
	bool IsInverseValid();
	unsigned int GetAppliedFlags() const { return m_eAppliedFlags; }
	static int Mapping_GetMajorAxis(const TVector& vNormal);
	friend TArchive& operator<<(TArchive& aArchive, TTransform& tt);
protected:
	TMatrix4x4& GetInversePrim();
	TMatrix4x4& GetFullInversePrim();
	TMatrix4x4& GetFullPrim();
	TPlane TransformPrim(const TPlane& tp, bool bInverse);
	TMatrix4x4 m_tm;
	TMatrix4x4 m_tmInverse;
	TMatrix4x4 m_tmFull;
	TMatrix4x4 m_tmFullInverse;
	TVector m_vRotation;
	TVector m_vScale;
	unsigned int m_eAppliedFlags; /* +0x120 */
	unsigned int m_eDirtyFlags; /* +0x124 */
}; // sizeof 0x130

struct TRotation {
	TVector axis;
	float angle; /* +0x010 */
	TRotation() : axis(0.0f, 1.0f, 0.0f), angle(0.0f) {} // stdmathtransform.h:206
	TRotation(bool identity);
	TRotation(const TVector& _axis, float _angle) { axis = _axis; angle = _angle; } // stdmathtransform.h:208
	TRotation(const TRotation& other) { axis = other.axis; angle = other.angle; }
	TRotation(const TQuat& quat) { TAxisAngle aa = MAxisAngFromQuat(quat); axis.Set(aa.x, aa.y, aa.z); angle = aa.w * (float)(180.0 / 3.14159265358979323846); }
	TRotation(const TMatrix3& matrix) { TQuat q = MQuatFromMatrix3(matrix); TAxisAngle aa = MAxisAngFromQuat(q); axis.Set(aa.x, aa.y, aa.z); angle = aa.w * (float)(180.0 / 3.14159265358979323846); } // stdmathtransform.h:211 // FUNCTION: SHH 0x1021bfb0
	void Identity();
	void Normalize();
	bool operator==(const TRotation&) const;
	bool operator!=(const TRotation&) const;
	TRotation& operator*=(const TRotation& other);
	TRotation operator*(const TRotation& other) const;
	TRotation& operator+=(const TRotation& other);
	void Post(TMatrix3& matrix) const;
	void Post(TMatrix4& matrix) const;
	TQuat ToQuat() const;
	TMatrix3 ToMatrix() const;
	void Set(const TAxisAngle& other) // FUNCTION: SHH 0x106ee2c0
	{
		axis.Set(other.x, other.y, other.z);
		angle = other.w * (float)(180.0 / 3.14159265358979323846);
	}
	void Set(const TVector& _axis, float _angle) { axis = _axis; angle = _angle; } // stdmathtransform.h:231
	void Set(const TRotation&);
	void Set(const TQuat& quat) { TAxisAngle aa = MAxisAngFromQuat(quat); axis.Set(aa.x, aa.y, aa.z); angle = aa.w * (float)(180.0 / 3.14159265358979323846); } // FUNCTION: SHH 0x10583b60
	void Set(const TMatrix3& matrix) { TQuat q = MQuatFromMatrix3(matrix); TAxisAngle aa = MAxisAngFromQuat(q); axis.Set(aa.x, aa.y, aa.z); angle = aa.w * (float)(180.0 / 3.14159265358979323846); } // stdmathtransform.h:234 // FUNCTION: SHH 0x1021bb40
}; // sizeof 0x20

struct TRotator {
	float m_pitch; /* +0x000 */
	float m_yaw; /* +0x004 */
	float m_roll; /* +0x008 */
	TRotator() {}
	TRotator(bool);
	TRotator(float pitch, float yaw, float roll) { m_pitch = pitch; m_yaw = yaw; m_roll = roll; }
	TRotator(const TVector&);
	TRotator(const TVector* v);
	TRotator(const TMatrix3& matrix);
	TRotator(const TMatrix4& matrix);
	void Identity();
	void Set(float, float, float);
	void Set(const TVector& v);
	void Set(const TVector* v);
	void Set(const TMatrix4&);
	bool operator==(const TRotator&) const;
	bool operator!=(const TRotator&) const;
	bool IsZero() const;
	TRotator operator+(const TRotator&) const;
	TRotator operator-(const TRotator&) const;
	TRotator operator*(float) const;
	TRotator& operator+=(const TRotator&);
	TRotator& operator-=(const TRotator&);
	TRotator& operator*=(float);
	TRotator Interpolate(TRotator& to, float t) const { return TRotator(m_pitch + (to.m_pitch - m_pitch) * t, m_yaw + (to.m_yaw - m_yaw) * t, m_roll + (to.m_roll - m_roll) * t); } // FUNCTION: SHH 0x10e0baa0
	TQuat ToQuat() const;
	TVector ToVector(int pitchOrder, int yawOrder, int rollOrder) const;
	TMatrix3 ToMatrix3(int pitchOrder, int yawOrder, int rollOrder) const;
	TMatrix4 ToMatrix4(int pitchOrder, int yawOrder, int rollOrder) const;
}; // sizeof 0xC

TArchive& operator<<(TArchive& aArchive, TTransform& tt);
inline void ApplyRotationToMatrix(TMatrix4& applyTo, const TVector& vAxis, float fAlpha)
{
	float fSin = sinf(fAlpha);
	float fCos = cosf(fAlpha);
	TMatrix4 tmRotation;
	tmRotation.rx.x = vAxis.x * vAxis.x * (1.0f - fCos) + fCos;
	tmRotation.rx.y = vAxis.x * vAxis.y * (1.0f - fCos) - vAxis.z * fSin;
	tmRotation.rx.z = vAxis.x * vAxis.z * (1.0f - fCos) + vAxis.y * fSin;
	tmRotation.ry.x = vAxis.x * vAxis.y * (1.0f - fCos) + vAxis.z * fSin;
	tmRotation.ry.y = vAxis.y * vAxis.y * (1.0f - fCos) + fCos;
	tmRotation.ry.z = vAxis.y * vAxis.z * (1.0f - fCos) - vAxis.x * fSin;
	tmRotation.rz.x = vAxis.x * vAxis.z * (1.0f - fCos) - vAxis.y * fSin;
	tmRotation.rz.y = vAxis.y * vAxis.z * (1.0f - fCos) + vAxis.x * fSin;
	tmRotation.rz.z = vAxis.z * vAxis.z * (1.0f - fCos) + fCos;
	tmRotation.rl.x = 0.0f;
	tmRotation.rl.y = 0.0f;
	tmRotation.rl.z = 0.0f;
	applyTo *= tmRotation;
}

inline void ApplyRotationAnglesToMatrix(TMatrix4& applyTo, const TVector& vAngle)
{
	ApplyRotationToMatrix(applyTo, TVector(1.0f, 0.0f, 0.0f), vAngle.x * 0.017453292f);
	ApplyRotationToMatrix(applyTo, TVector(0.0f, 1.0f, 0.0f), vAngle.y * 0.017453292f);
	ApplyRotationToMatrix(applyTo, TVector(0.0f, 0.0f, 1.0f), vAngle.z * 0.017453292f);
}

inline void TRotator::Set(const TVector* v)
{
	m_pitch = -atan2f(v->y, v->LengthHoriz());
	m_yaw = atan2f(v->x, v->z);
	m_roll = 0.0f;
}

#endif
