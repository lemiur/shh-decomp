#include "StdMathTransform.h"
#include "./PC/StdMathMatrix_pc.hpp"
#include "StdMathTrig.h"

// flags: /O2 /Ob2

static const float MIN_TRANSFORM_SCALE = 0.001f;
static const float DEGREES_TO_RADIANS = 3.1415927f / 180.0f;
static const float RADIANS_TO_DEGREES = static_cast<float>(180.0 / 3.14159265358979323846);
void ApplyRotationToMatrix(TMatrix4x4& applyTo, const TVector& vAxis, float fAlpha);
void ApplyRotationAnglesToMatrix(TMatrix4x4& applyTo, const TVector& vAngle);





// Starts as a transform that changes nothing.
TTransform::TTransform() // FUNCTION: SHH 0x10c8dfa0
{
	m_eAppliedFlags = appliedNone;

	Identity();
	ResetLocalRotation();
	ResetLocalScale();
}


// Starts as a complete copy of the other transform; see Set().
TTransform::TTransform(const TTransform& tt) // FUNCTION: SHH 0x10c8e0f0
{
	Set(tt);
}
// Starts from the given matrix, with no local rotation and a local scale of 1.
TTransform::TTransform(const TMatrix4x4& in) // FUNCTION: SHH 0x10c8fd60
{
	m_eAppliedFlags = appliedNone;

	Identity();
	ResetLocalRotation();
	ResetLocalScale();

	ApplyMatrix(in);
}


// Nothing to release: all data is stored in the object itself.
TTransform::~TTransform() // FUNCTION: SHH 0x10c8d300
{
}
// Resets the matrix part. The local rotation and scale stay as they are.
void TTransform::Identity() // FUNCTION: SHH 0x10c8d310
{
	m_tm.Identity();
	m_tmInverse.Identity();
	m_eAppliedFlags &= ~appliedMatrix;
	m_eDirtyFlags = dirtyAllFull;
}
// Resets the matrix part except for its translation. The local rotation and scale stay as they are.
void TTransform::ResetMatrix() // FUNCTION: SHH 0x10c8fed0
{
	TVector translation = GetTranslation();
	Identity();
	ApplyTranslation(translation);
}

// Copies the other transform completely, including its cached matrices and flags.
void TTransform::Set(const TTransform& tt) // FUNCTION: SHH 0x10c8d400
{
	m_tm = tt.m_tm;
	m_tmInverse = tt.m_tmInverse;
	m_tmFull = tt.m_tmFull;
	m_tmFullInverse = tt.m_tmFullInverse;

	m_vRotation = tt.m_vRotation;
	m_vScale = tt.m_vScale;

	m_eDirtyFlags = tt.m_eDirtyFlags;
	m_eAppliedFlags = tt.m_eAppliedFlags;
}
// Sets the local rotation to zero.
void TTransform::ResetLocalRotation() // FUNCTION: SHH 0x10c8d4d0
{
	m_vRotation.Zero();

	m_eAppliedFlags &= ~appliedLocalRotation;
	m_eDirtyFlags = dirtyAllFull;
}
// Sets the local rotation, in degrees about X, Y and Z. It takes effect before the matrix part.
void TTransform::SetLocalRotation(const TVector& vRotation) // FUNCTION: SHH 0x10c8d510
{
	m_vRotation = vRotation;

	m_eAppliedFlags |= appliedLocalRotation;
	m_eDirtyFlags = dirtyAllFull;
}
// Adds to the local rotation angles, in degrees.
void TTransform::ApplyLocalRotation(const TVector& vRotation) // FUNCTION: SHH 0x10c8d550
{
	m_vRotation.x = vRotation.x + m_vRotation.x;
	m_vRotation.y = vRotation.y + m_vRotation.y;
	m_vRotation.z = vRotation.z + m_vRotation.z;

	m_eAppliedFlags |= appliedLocalRotation;
	m_eDirtyFlags = dirtyAllFull;
}


// Returns the local rotation in degrees about X, Y and Z.
TVector TTransform::GetLocalRotation() // FUNCTION: SHH 0x10c8e110
{
	return m_vRotation;
}
// Sets the local scale to 1 on every axis.
void TTransform::ResetLocalScale() // FUNCTION: SHH 0x10c8d5f0
{
	m_vScale.Set(1.0f, 1.0f, 1.0f);

	m_eAppliedFlags &= ~appliedLocalScale;
	m_eDirtyFlags = dirtyAllFull;
}
// Sets the local scale. It takes effect before the local rotation and the matrix part.
void TTransform::SetLocalScale(const TVector& vScale) // FUNCTION: SHH 0x10c8d630
{
	m_vScale = vScale;

	m_eAppliedFlags |= appliedLocalScale;
	m_eDirtyFlags = dirtyAllFull;
}
// Multiplies the local scale. The result is never less than 0.001 on any axis.
void TTransform::ApplyLocalScale(const TVector& vScale) // FUNCTION: SHH 0x10c8d670
{
	m_vScale.x = MMax(MIN_TRANSFORM_SCALE, m_vScale.x * vScale.x);
	m_vScale.y = MMax(MIN_TRANSFORM_SCALE, m_vScale.y * vScale.y);
	m_vScale.z = MMax(MIN_TRANSFORM_SCALE, m_vScale.z * vScale.z);

	m_eAppliedFlags |= appliedLocalScale;
	m_eDirtyFlags = dirtyAllFull;
}
// Returns the local scale of each axis.
TVector TTransform::GetLocalScale() // FUNCTION: SHH 0x10c8e140
{
	return m_vScale;
}
// Replaces the matrix part. The local rotation and scale stay as they are.
void TTransform::SetMatrix(const TMatrix4x4& in) // FUNCTION: SHH 0x10c8d760
{
	m_tm = in;

	m_eAppliedFlags |= appliedMatrix;
	m_eDirtyFlags = dirtyAll;
}
// Appends a matrix to the matrix part, so that it takes effect after the transform so far.
void TTransform::ApplyMatrix(const TMatrix4x4& in) // FUNCTION: SHH 0x10c8e170
{
	m_tm *= in;

	m_eAppliedFlags |= appliedMatrix;
	m_eDirtyFlags = dirtyAll;
}















// Appends a rotation to the matrix part. The axis must have length 1, and fAlpha is in radians. The translation
// so far is rotated too, because the turn is about the origin.
void TTransform::ApplyRotation(const TVector& vAxis, float fAlpha) // FUNCTION: SHH 0x10c8e380
{
	TMatrix4x4 rotation(true);
	ApplyRotationToMatrix(rotation, vAxis, fAlpha);
	m_tm *= rotation;
	m_eAppliedFlags |= appliedRotation;
	m_eDirtyFlags = dirtyAll;
}


// Appends a scale to the matrix part. The translation so far is scaled too.
void TTransform::ApplyScale(const TVector& vScale) // FUNCTION: SHH 0x10c8e460
{
	TMatrix4x4 scale(true);
	scale.InsertScale(vScale);
	m_tm *= scale;
	m_eAppliedFlags |= appliedScale;
	m_eDirtyFlags = dirtyAll;
}


// Appends a translation to the matrix part, so the offset is not rotated or scaled by the transform so far.
void TTransform::ApplyTranslation(const TVector& vOffset) // FUNCTION: SHH 0x10c8e570
{
	TMatrix4x4 translation(true);
	translation.rl.Set(vOffset.x, vOffset.y, vOffset.z, 1.0f);
	m_tm *= translation;
	m_eAppliedFlags |= appliedTranslation;
	m_eDirtyFlags = dirtyAll;
}



// Appends a rotation that makes surfaces parallel to tpOrig parallel to tpNew. Only the directions of the
// planes count, not their distances.
void TTransform::ApplyRotateParallelToPlane(const TPlane& tpOrig, const TPlane& tpNew) // FUNCTION: SHH 0x10c91670
{
	ApplyRotateParallelToPlane(TVector(tpOrig.n), TVector(tpNew.n));
}
// Appends a rotation from direction vOrig to vNew, as separate pitch and yaw steps to avoid any roll.
void TTransform::ApplyRotateParallelToPlane(const TVector& vOrig, const TVector& vNew) // FUNCTION: SHH 0x10c908e0
{
	if (!vOrig.Compare(vNew, 0.00005f))
	{
		if (!MathIsEqual(vOrig.z, 1.0f, 0.00005f))
		{
			if (MathIsEqual(MAbs(vOrig.y), 1.0f, 0.00005f))
			{
				ApplyRotateNormal(vOrig, TVector(0.0f, 0.0f, 1.0f));
			}
			else
			{
				TVector vN(vOrig);
				vN.y = 0.0f;
				vN.Normalize();
				ApplyRotateNormal(vOrig, vN);
				ApplyRotateNormal(vN, TVector(0.0f, 0.0f, 1.0f));
			}
		}

		if (!MathIsEqual(vNew.z, 1.0f, 0.00005f))
		{
			if (MathIsEqual(MAbs(vNew.y), 1.0f, 0.00005f))
			{
				ApplyRotateNormal(TVector(0.0f, 0.0f, 1.0f), vNew);
			}
			else
			{
				TVector vN(vNew);
				vN.y = 0.0f;
				vN.Normalize();
				ApplyRotateNormal(TVector(0.0f, 0.0f, 1.0f), vN);
				ApplyRotateNormal(vN, vNew);
			}
		}
	}
}


// Appends the shortest rotation about the origin that turns direction vOrig into vNew. Both must have length 1.
// For opposite directions it picks an axis itself.
void TTransform::ApplyRotateNormal(const TVector& vOrig, const TVector& vNew) // FUNCTION: SHH 0x10c90000
{
	if (!vOrig.Compare(vNew, 0.00005f))
	{
		TVector vAxis = Cross(vNew, vOrig);
		if (vAxis.LengthSquared() < 0.00005f)
		{
			vAxis = Cross(vNew, TVector(-vOrig.z, vOrig.x, vOrig.y));
		}

		vAxis.Normalize();
		ApplyRotationToMatrix(m_tm, vAxis, MACos(vOrig ^ vNew));

		m_eAppliedFlags |= appliedRotation;
		m_eDirtyFlags = dirtyAll;
	}
}


// Returns the translation of the matrix part.
TVector TTransform::GetTranslation() // FUNCTION: SHH 0x10c8e650
{
	return TVector(m_tm.rl.x, m_tm.rl.y, m_tm.rl.z);
}
// Returns the translation of the inverse of the matrix part.
TVector TTransform::GetInverseTranslation() // FUNCTION: SHH 0x10c8e670
{
	const TMatrix4x4& inverse = GetInversePrim();
	return TVector(inverse.rl.x, inverse.rl.y, inverse.rl.z);
}

// Returns the matrix part's inverse. It can be outdated if a local rotation or scale was set after the matrix.
TMatrix4x4& TTransform::GetInversePrim() // FUNCTION: SHH 0x10c8d790
{
	if (m_eDirtyFlags & dirtyInverse)
	{
		if (TMatrix4x4Methods::BuildInverse(m_tm, m_tmInverse))
		{
			m_eDirtyFlags &= ~dirtyInverse;
		}
	}

	return m_tmInverse;
}
// Returns the inverse of the matrix part, without the local rotation and scale.
TMatrix4x4 TTransform::GetInverse() // FUNCTION: SHH 0x10c8e6c0
{
	return GetInversePrim();
}
// Copies the inverse of the matrix part, without the local rotation and scale, to out.
void TTransform::GetInverse(TMatrix4x4& out) // FUNCTION: SHH 0x10c8d7d0
{
	out = GetInversePrim();
}
// Returns the cached inverse of the complete transform, updated if needed.
TMatrix4x4& TTransform::GetFullInversePrim() // FUNCTION: SHH 0x10c90420
{
	if (m_eDirtyFlags & dirtyFullInverse)
	{
		if (TMatrix4x4Methods::BuildInverse(GetFullPrim(), m_tmFullInverse))
		{
			m_eDirtyFlags &= ~dirtyFullInverse;
		}
	}

	return m_tmFullInverse;
}
// Returns the inverse of the complete transform, including the local rotation and scale.
TMatrix4x4 TTransform::GetFullInverseMatrix() // FUNCTION: SHH 0x10c90470
{
	return GetFullInversePrim();
}
// Copies the inverse of the complete transform to out.
void TTransform::GetFullInverseMatrix(TMatrix4x4& out) // FUNCTION: SHH 0x10c904d0
{
	out = GetFullInversePrim();
}
// Returns the matrix part, without the local rotation and scale.
TMatrix4x4 TTransform::GetMatrix() // FUNCTION: SHH 0x10c8e710
{
	return m_tm;
}
// Copies the matrix part, without the local rotation and scale, to out.
void TTransform::GetMatrix(TMatrix4x4& out) // FUNCTION: SHH 0x10c8d820
{
	out = m_tm;
}
// Returns the complete matrix, updated if needed: local scale, then local rotation, then the matrix part.
TMatrix4x4& TTransform::GetFullPrim() // FUNCTION: SHH 0x10c8e730
{
	if (m_eDirtyFlags & dirtyFull)
	{
		TMatrix4x4 local(true);
		local.InsertScale(m_vScale);
		ApplyRotationAnglesToMatrix(local, m_vRotation);

		m_tmFull = local * m_tm;
		m_eDirtyFlags &= ~dirtyFull;
	}

	return m_tmFull;
}

// Returns the complete matrix, including the local rotation and scale.
TMatrix4x4 TTransform::GetFullMatrix() // FUNCTION: SHH 0x10c8e890
{
	return GetFullPrim();
}
// Copies the complete matrix, including the local rotation and scale, to out.
void TTransform::GetFullMatrix(TMatrix4x4& out) // FUNCTION: SHH 0x10c8e8b0
{
	out = GetFullPrim();
}
// Transforms nCount points by the complete transform.
void TTransform::Transform(TVector* pvDst, const TVector* pvSrc, int nCount) // FUNCTION: SHH 0x10c8e8d0
{
	const TMatrix4& temp = GetFullPrim();
	Matrix4Transform(pvDst, &temp, pvSrc, nCount, sizeof(TVector));
}
// Transforms one point by the complete transform and stores it in vDst.
void TTransform::Transform(TVector& vDst, const TVector& vSrc) // FUNCTION: SHH 0x10c8e9b0
{
	const TMatrix4 matrix(GetFullPrim());
	Matrix4Transform(&vDst, &matrix, &vSrc);
}

// Returns a point transformed by the complete transform.
TVector TTransform::Transform(const TVector& vSrc) // FUNCTION: SHH 0x10c8ea90
{
	TVector vDst;
	Transform(vDst, vSrc);
	return vDst;
}
// Returns the axis along which the vector is longest, in either direction: 0 for X, 1 for Y, 2 for Z.
int TTransform::Mapping_GetMajorAxis(const TVector& vNormal) // FUNCTION: SHH 0x10c8eb70
{
	TVector vAbs = vNormal.Abs();

	if (vAbs.x > vAbs.y && vAbs.x > vAbs.z)
	{
		return 0;
	}

	if (vAbs.y > vAbs.z)
	{
		return 1;
	}
	return 2;
}


// Returns a plane transformed by the complete transform.
TPlane TTransform::Transform(const TPlane& tp) // FUNCTION: SHH 0x10c916f0
{
	return TransformPrim(tp, false);
}
// Transforms a plane, or reverses that if bInverse is set, by moving three of its points.
TPlane TTransform::TransformPrim(const TPlane& tp, bool bInverse) // FUNCTION: SHH 0x10c90da0
{
	TPlane tpReturn;
	TVector v1(tp.n);
	TVector v2(tp.n);
	TVector v3(tp.n);

	switch (Mapping_GetMajorAxis(TVector(tp.n)))
	{
	case 0:
		v1 += TVector(0.0f, 1.0f, 0.0f);
		if (tp.n.x > 0.0f)
			v3 += TVector(0.0f, 0.0f, 1.0f);
		else
			v3 -= TVector(0.0f, 0.0f, 1.0f);
		break;

	case 1:
		v1 += TVector(1.0f, 0.0f, 0.0f);
		if (tp.n.y < 0.0f)
			v3 += TVector(0.0f, 0.0f, 1.0f);
		else
			v3 -= TVector(0.0f, 0.0f, 1.0f);
		break;

	case 2:
		v1 += TVector(1.0f, 0.0f, 0.0f);
		if (tp.n.z > 0.0f)
			v3 += TVector(0.0f, 1.0f, 0.0f);
		else
			v3 -= TVector(0.0f, 1.0f, 0.0f);
		break;
	}

	tp.ProjectPoint(v1);
	tp.ProjectPoint(v2);
	tp.ProjectPoint(v3);

	if (bInverse)
	{
		v1 = InverseTransform(v1);
		v2 = InverseTransform(v2);
		v3 = InverseTransform(v3);
	}
	else
	{
		v1 = Transform(v1);
		v2 = Transform(v2);
		v3 = Transform(v3);
	}

	tpReturn.Compute(v1, v2, v3, 0.0f);

	return tpReturn;
}























// Takes nCount points back through the complete transform, for example from world space to local space.
void TTransform::InverseTransform(TVector* pvDst, const TVector* pvSrc, int nCount) // FUNCTION: SHH 0x10c90530
{
	const TMatrix4 matrix(GetFullInversePrim());
	Matrix4Transform(pvDst, &matrix, pvSrc, nCount, sizeof(TVector));
}
// Takes one point back through the complete transform and stores it in vDst.
void TTransform::InverseTransform(TVector& vDst, const TVector& vSrc) // FUNCTION: SHH 0x10c90670
{
	const TMatrix4& temp = GetFullInversePrim();
	Matrix4Transform(&vDst, &temp, &vSrc);
}

// Returns a point taken back through the complete transform.
TVector TTransform::InverseTransform(const TVector& vSrc) // FUNCTION: SHH 0x10c907b0
{
	TVector vDst;

	InverseTransform(vDst, vSrc);

	return vDst;
}
// Returns a plane taken back through the complete transform.
TPlane TTransform::InverseTransform(const TPlane& tp) // FUNCTION: SHH 0x10c91650
{
	return TransformPrim(tp, true);
}












// Passes the matrix, the local rotation and the local scale through the archive. Older versions lack the
// rotation or the scale, and some contain the inverse matrix. After reading, all cached matrices are
// recalculated on demand.
TArchive& operator<<(TArchive& aArchive, TTransform& tt) // FUNCTION: SHH 0x10c8d840
{
	aArchive << tt.m_tm;

	if (aArchive.version <= 0x4200e && aArchive.version >= 0x20003)
	{
		aArchive << tt.m_tmInverse;
	}

	if (aArchive.version >= 0x4100f)
	{
		aArchive << tt.m_vRotation;


	}

	if (aArchive.version >= 3)
	{
		aArchive << tt.m_vScale;


	}

	if (aArchive.IsReading())
	{
		tt.m_eDirtyFlags = TTransform::dirtyAll;
	}

	return aArchive;
}

// Combines two rotations: as a matrix, the result applies the old value first and then other.
TRotation& TRotation::operator*=(const TRotation& other) // FUNCTION: SHH 0x10c8efb0
{
	TQuat q = ToQuat();
	q = q * other.ToQuat();
	Set(q);
	return *this;
}

// Adds two rotations as vectors (axis times angle). For different axes this differs from combining them.
TRotation& TRotation::operator+=(const TRotation& other) // FUNCTION: SHH 0x10c8f120
{
	TVector vThis = axis.Normal();
	vThis *= angle * DEGREES_TO_RADIANS;

	TVector vOther = other.axis.Normal();
	vOther *= other.angle * DEGREES_TO_RADIANS;

	TVector vResult = vOther + vThis;
	axis = vResult.Normal();
	angle = vResult.Length() * RADIANS_TO_DEGREES;

	return *this;
}

// Combines two rotations: as a matrix, the result applies this one first and then other.
TRotation TRotation::operator*(const TRotation& other) const // FUNCTION: SHH 0x10c8f4c0
{
	TQuat q = ToQuat(); // R36: Retail converts this rotation once more before composing it.
	return TRotation(ToQuat() * other.ToQuat());
}






// Appends this rotation to a 3x3 matrix, so that it takes effect after the matrix.
void TRotation::Post(TMatrix3& matrix) const // FUNCTION: SHH 0x10c8f670
{
	matrix *= ToMatrix();
}


// Appends this rotation to the axes of the matrix. Its translation is not rotated.
void TRotation::Post(TMatrix4& matrix) const // FUNCTION: SHH 0x10c8f710
{
	*matrix.Get_Matrix3() *= ToMatrix();
}







// Returns the rotation as a quaternion. The axis must have length 1; the angle is stored in degrees.
TQuat TRotation::ToQuat() const // FUNCTION: SHH 0x10c8d920
{
	TAxisAngle aa; aa.SetAxis(axis); aa.SetAngle(angle * DEGREES_TO_RADIANS);
	return MQuatFromAxisAng(aa);
}





// Returns the rotation as a 3x3 matrix.
TMatrix3 TRotation::ToMatrix() const // FUNCTION: SHH 0x10c8d9a0
{
	return MMatrix3FromQuat(ToQuat());
}

// FUNCTION: SHH 0x10c8cd30 ?Get_Matrix3@TMatrix4@@QAEPAUTMatrix3@@XZ
// FUNCTION: SHH 0x10c8cd50 ??0TMatrix4x4@@QAE@XZ
// FUNCTION: SHH 0x10c8dac0 ??0TMatrix4x4@@QAE@_N@Z
// FUNCTION: SHH 0x10c8d260 ?GetAppliedFlags@TTransform@@QBEIXZ
// Returns the vector with every component made positive.
inline TVector TVector::Abs() const // FUNCTION: SHH 0x10c8da30
{
	return TVector(x < 0.0f ? -x : x, y < 0.0f ? -y : y, z < 0.0f ? -z : z);
}
// Returns true if no component of the two vectors differs by more than fEpsilon.
inline bool TVector4::Compare(const TVector4& v, float fEpsilon) const // FUNCTION: SHH 0x10c8cba0
{
	return MathIsEqual(x, v.x, fEpsilon) && MathIsEqual(y, v.y, fEpsilon) &&
		MathIsEqual(z, v.z, fEpsilon) && MathIsEqual(w, v.w, fEpsilon);
}
// Passes the four components through the archive.
inline TArchive& operator<<(TArchive& archive, TVector4& vector) // FUNCTION: SHH 0x10c8cce0
{
	archive << vector.x;
	archive << vector.y;
	archive << vector.z;
	archive << vector.w;
	return archive;
}

// FUNCTION: SHH 0x10c8cd40 ?Matrix4Transform@@YAXPAUTVector@@PBUTMatrix4@@PBU1@HH@Z



// Lets a matrix be used with the archive's << operator; see Serialize().
inline TArchive& operator<<(TArchive& archive, TMatrix4x4& matrix) // FUNCTION: SHH 0x10c8cfd0
{
	return matrix.Serialize(archive);
}
// Multiplies each of the three axis rows by the matching component of vSrc.
inline void TMatrix4x4::InsertScale(const TVector& vSrc) // FUNCTION: SHH 0x10c8cff0
{
	rx *= vSrc.x;
	ry *= vSrc.y;
	rz *= vSrc.z;
}
// Takes over the axes and the translation. The fourth column is dropped.
inline TMatrix4::TMatrix4(const TMatrix4x4& src) // FUNCTION: SHH 0x10c8d170
{
	rx.x = src.rx.x; rx.y = src.rx.y; rx.z = src.rx.z;
	ry.x = src.ry.x; ry.y = src.ry.y; ry.z = src.ry.z;
	rz.x = src.rz.x; rz.y = src.rz.y; rz.z = src.rz.z;
	rl.x = src.rl.x; rl.y = src.rl.y; rl.z = src.rl.z;
}












// Appends a matrix, so that it takes effect after the old value.
inline TMatrix4x4& TMatrix4x4::operator*=(const TMatrix4x4& mtx) // FUNCTION: SHH 0x10c8dbb0
{
	TMatrix4x4 tmp;
	tmp.rx = rx;
	tmp.ry = ry;
	tmp.rz = rz;
	tmp.rl = rl;
	Multiply(tmp, mtx);
	return *this;
}
// Appends a rotation about an axis of length 1 to the matrix. fAlpha is in radians.
inline void ApplyRotationToMatrix(TMatrix4x4& applyTo, const TVector& vAxis, float fAlpha) // FUNCTION: SHH 0x10c8dc50
{
	TMatrix4x4 tmRotation;
	float S = sinf(fAlpha), C = cosf(fAlpha);
	tmRotation.rx.x = vAxis.x * vAxis.x * (1.0f - C) + C;
	tmRotation.rx.y = vAxis.x * vAxis.y * (1.0f - C) - vAxis.z * S;
	tmRotation.rx.z = vAxis.x * vAxis.z * (1.0f - C) + vAxis.y * S;
	tmRotation.rx.w = 0.0f;
	tmRotation.ry.x = vAxis.x * vAxis.y * (1.0f - C) + vAxis.z * S;
	tmRotation.ry.y = vAxis.y * vAxis.y * (1.0f - C) + C;
	tmRotation.ry.z = vAxis.y * vAxis.z * (1.0f - C) - vAxis.x * S;
	tmRotation.ry.w = 0.0f;
	tmRotation.rz.x = vAxis.x * vAxis.z * (1.0f - C) - vAxis.y * S;
	tmRotation.rz.y = vAxis.y * vAxis.z * (1.0f - C) + vAxis.x * S;
	tmRotation.rz.z = vAxis.z * vAxis.z * (1.0f - C) + C;
	tmRotation.rz.w = 0.0f;
	tmRotation.rl.Set(0.0f, 0.0f, 0.0f, 1.0f);
	applyTo *= tmRotation;
}


// Appends rotations about X, then Y, then Z to the matrix. The angles are in degrees.
inline void ApplyRotationAnglesToMatrix(TMatrix4x4& applyTo, const TVector& vAngle) // FUNCTION: SHH 0x10c8de80
{
	ApplyRotationToMatrix(applyTo, TVector(1.0f, 0.0f, 0.0f), vAngle.x * DEGREES_TO_RADIANS);
	ApplyRotationToMatrix(applyTo, TVector(0.0f, 1.0f, 0.0f), vAngle.y * DEGREES_TO_RADIANS);
	ApplyRotationToMatrix(applyTo, TVector(0.0f, 0.0f, 1.0f), vAngle.z * DEGREES_TO_RADIANS);
}
// Sets pitch and yaw, in radians, so that the Z axis points along v. The roll becomes 0.
inline void TRotator::Set(const TVector& v) // FUNCTION: SHH 0x10c8d270
{
	m_pitch = -atan2f(v.y, sqrtf(v.z * v.z + v.x * v.x));
	m_yaw = atan2f(v.x, v.z);
	m_roll = 0.0f;
}
// Multiplies by q in place. MQuatRotate() then applies q first; a matrix applies the old value first.
TQuat& TQuat::operator*=(const TQuat& q) // FUNCTION: SHH 0x10c8d1e0
{
	*this = *this * q;
	return *this;
}

// Appends the matrix part of another transform. Its local rotation is added to this local rotation, and its
// local scale is multiplied in; so the result can differ from applying both transforms in turn.
void TTransform::ApplyTransform(const TTransform& tt) // FUNCTION: SHH 0x10c8e1a0
{
	m_tm *= tt.m_tm;

	if (tt.GetAppliedFlags() & appliedLocalRotation)
	{
		ApplyLocalRotation(tt.m_vRotation);
	}

	if (tt.GetAppliedFlags() & appliedLocalScale)
	{
		ApplyLocalScale(tt.m_vScale);
	}

	m_eDirtyFlags = dirtyAll;
	m_eAppliedFlags |= tt.m_eAppliedFlags;
}
// Reads pitch, yaw and roll from the rotation of a matrix that contains no scale.
TRotator::TRotator(const TMatrix4& matrix) // FUNCTION: SHH 0x10c908a0
{
	*this = TRotator(*matrix.Get_Matrix3());
}
// Returns the rotation as a matrix without translation. See ToMatrix3() for the order arguments.
TMatrix4 TRotator::ToMatrix4(int pitchOrder, int yawOrder, int rollOrder) const // FUNCTION: SHH 0x10c8fb40
{
	TMatrix4 ret(true);
	*ret.Get_Matrix3() = ToMatrix3(pitchOrder, yawOrder, rollOrder);
	return ret;
}
// Returns the direction in which the rotated Z axis points. See ToMatrix3() for the order arguments.
TVector TRotator::ToVector(int pitchOrder, int yawOrder, int rollOrder) const // FUNCTION: SHH 0x10c8fc20
{
	return ToMatrix3(pitchOrder, yawOrder, rollOrder).rz;
}
// Returns the rotation as a quaternion, with pitch applied first, then yaw, then roll.
TQuat TRotator::ToQuat() const // FUNCTION: SHH 0x10c8fc70
{
	return MQuatFromMatrix3(ToMatrix3(1, 2, 3));
}
// Passes the matrix through the archive, in one of two older layouts if the version is before 0x20030.
inline TArchive& TMatrix4x4::Serialize(TArchive& archive) // FUNCTION: SHH 0x10c8cd60
{
	archive.LabelBegin("TMatrix4x4");
	if (archive.version < 0x20030)
	{
		archive << rx.x << rx.y << rx.z;
		archive << ry.x << ry.y << ry.z;
		archive << rz.x << rz.y << rz.z;
		archive << rl.x << rl.y << rl.z;
		if (archive.version >= 0x20003)
			archive << rx.w << ry.w << rz.w << rl.w;
	}
	else
	{
		archive << rx;
		archive << ry;
		archive << rz;
		archive << rl;
	}
	archive.LabelEnd();
	return archive;
}








// Returns true if the cached inverse really undoes the matrix part, to within 0.03 for every element.
bool TTransform::IsInverseValid() // FUNCTION: SHH 0x10c8ec20
{
	bool bValid = false;
	TMatrix4x4 tmIdentity = m_tm * GetInversePrim();
	const float tolerance = 0.03f;
	if (tmIdentity.rx.Compare(TVector4(1.0f, 0.0f, 0.0f, 0.0f), tolerance) &&
		tmIdentity.ry.Compare(TVector4(0.0f, 1.0f, 0.0f, 0.0f), tolerance) &&
		tmIdentity.rz.Compare(TVector4(0.0f, 0.0f, 1.0f, 0.0f), tolerance) &&
		tmIdentity.rl.Compare(TVector4(0.0f, 0.0f, 0.0f, 1.0f), tolerance))
		bValid = true;
	return bValid;
}
// Reads pitch, yaw and roll from a rotation matrix, so that ToMatrix3(2, 3, 1) gives the matrix back.
TRotator::TRotator(const TMatrix3& matrix) // FUNCTION: SHH 0x10c907e0
{
	Set(matrix.rz);
	TMatrix3 tm = ToMatrix3(1, 2, 3);
	m_roll = atan2f(tm.rx ^ matrix.ry, tm.rx ^ matrix.rx);
}

// Returns the rotation as a matrix. The arguments 1 to 3 say in which order pitch (about X), yaw (about Y) and
// roll (about Z) are applied; an axis with any other number is left out.
TMatrix3 TRotator::ToMatrix3(int pitchOrder, int yawOrder, int rollOrder) const // FUNCTION: SHH 0x10c8f7b0
{
	float sin, cos;
	TMatrix3 m;

	sin = sinf(-m_pitch);
	cos = cosf(m_pitch);
	TMatrix3 mx(TVector(1.0f, 0.0f, 0.0f), TVector(0.0f, cos, -sin), TVector(0.0f, sin, cos));
	sin = sinf(-m_yaw);
	cos = cosf(m_yaw);
	TMatrix3 my(TVector(cos, 0.0f, sin), TVector(0.0f, 1.0f, 0.0f), TVector(-sin, 0.0f, cos));
	sin = sinf(m_roll);
	cos = cosf(m_roll);
	TMatrix3 mz(TVector(cos, -sin, 0.0f), TVector(sin, cos, 0.0f), TVector(0.0f, 0.0f, 1.0f));

	m.Identity();
	for (int i = 1; i < 4; i++)
	{
		if (i == pitchOrder)
			m = m * mx;
		else if (i == yawOrder)
			m = m * my;
		else if (i == rollOrder)
			m = m * mz;
	}
	return m;
}


