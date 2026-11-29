#include "StdMathTransform.h"
#include "PC/StdMathMatrix_pc.hpp"
#include "StdMathTrig.h"

// flags: /O2 /Ob2

static const float MIN_TRANSFORM_SCALE = 0.001f;
static const float DEGREES_TO_RADIANS = 3.1415927f / 180.0f;

void ApplyRotationToMatrix(TMatrix4x4& applyTo, const TVector& vAxis, float fAlpha);
void ApplyRotationAnglesToMatrix(TMatrix4x4& applyTo, const TVector& vAngle);






TTransform::TTransform() // FUNCTION: SHH 0x10c8dfa0
{
	m_eAppliedFlags = appliedNone;

	Identity();
	ResetLocalRotation();
	ResetLocalScale();
}



TTransform::TTransform(const TTransform& tt) // FUNCTION: SHH 0x10c8e0f0
{
	Set(tt);
}

TTransform::TTransform(const TMatrix4x4& in) // FUNCTION: SHH 0x10c8fd60
{
	m_eAppliedFlags = appliedNone;

	Identity();
	ResetLocalRotation();
	ResetLocalScale();

	ApplyMatrix(in);
}



TTransform::~TTransform() // FUNCTION: SHH 0x10c8d300
{
}

void TTransform::Identity() // FUNCTION: SHH 0x10c8d310
{
	m_tm.Identity();
	m_tmInverse.Identity();
	m_eAppliedFlags &= ~appliedMatrix;
	m_eDirtyFlags = dirtyAllFull;
}

void TTransform::ResetMatrix() // FUNCTION: SHH 0x10c8fed0
{
	TVector translation = GetTranslation();
	Identity();
	ApplyTranslation(translation);
}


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

void TTransform::ResetLocalRotation() // FUNCTION: SHH 0x10c8d4d0
{
	m_vRotation.Zero();

	m_eAppliedFlags &= ~appliedLocalRotation;
	m_eDirtyFlags = dirtyAllFull;
}

void TTransform::SetLocalRotation(const TVector& vRotation) // FUNCTION: SHH 0x10c8d510
{
	m_vRotation = vRotation;

	m_eAppliedFlags |= appliedLocalRotation;
	m_eDirtyFlags = dirtyAllFull;
}

void TTransform::ApplyLocalRotation(const TVector& vRotation) // FUNCTION: SHH 0x10c8d550
{
	m_vRotation.x = vRotation.x + m_vRotation.x;
	m_vRotation.y = vRotation.y + m_vRotation.y;
	m_vRotation.z = vRotation.z + m_vRotation.z;

	m_eAppliedFlags |= appliedLocalRotation;
	m_eDirtyFlags = dirtyAllFull;
}



TVector TTransform::GetLocalRotation() // FUNCTION: SHH 0x10c8e110
{
	return m_vRotation;
}

void TTransform::ResetLocalScale() // FUNCTION: SHH 0x10c8d5f0
{
	m_vScale.Set(1.0f, 1.0f, 1.0f);

	m_eAppliedFlags &= ~appliedLocalScale;
	m_eDirtyFlags = dirtyAllFull;
}

void TTransform::SetLocalScale(const TVector& vScale) // FUNCTION: SHH 0x10c8d630
{
	m_vScale = vScale;

	m_eAppliedFlags |= appliedLocalScale;
	m_eDirtyFlags = dirtyAllFull;
}

void TTransform::ApplyLocalScale(const TVector& vScale) // FUNCTION: SHH 0x10c8d670
{
	m_vScale.x = MMax(MIN_TRANSFORM_SCALE, m_vScale.x * vScale.x);
	m_vScale.y = MMax(MIN_TRANSFORM_SCALE, m_vScale.y * vScale.y);
	m_vScale.z = MMax(MIN_TRANSFORM_SCALE, m_vScale.z * vScale.z);

	m_eAppliedFlags |= appliedLocalScale;
	m_eDirtyFlags = dirtyAllFull;
}

TVector TTransform::GetLocalScale() // FUNCTION: SHH 0x10c8e140
{
	return m_vScale;
}

void TTransform::SetMatrix(const TMatrix4x4& in) // FUNCTION: SHH 0x10c8d760
{
	m_tm = in;

	m_eAppliedFlags |= appliedMatrix;
	m_eDirtyFlags = dirtyAll;
}

void TTransform::ApplyMatrix(const TMatrix4x4& in) // FUNCTION: SHH 0x10c8e170
{
	m_tm *= in;

	m_eAppliedFlags |= appliedMatrix;
	m_eDirtyFlags = dirtyAll;
}

















void TTransform::ApplyRotation(const TVector& vAxis, float fAlpha) // FUNCTION: SHH 0x10c8e380
{
	TMatrix4x4 rotation(true);
	ApplyRotationToMatrix(rotation, vAxis, fAlpha);
	m_tm *= rotation;
	m_eAppliedFlags |= appliedRotation;
	m_eDirtyFlags = dirtyAll;
}



void TTransform::ApplyScale(const TVector& vScale) // FUNCTION: SHH 0x10c8e460
{
	TMatrix4x4 scale(true);
	scale.InsertScale(vScale);
	m_tm *= scale;
	m_eAppliedFlags |= appliedScale;
	m_eDirtyFlags = dirtyAll;
}



void TTransform::ApplyTranslation(const TVector& vOffset) // FUNCTION: SHH 0x10c8e570
{
	TMatrix4x4 translation(true);
	translation.rl.Set(vOffset.x, vOffset.y, vOffset.z, 1.0f);
	m_tm *= translation;
	m_eAppliedFlags |= appliedTranslation;
	m_eDirtyFlags = dirtyAll;
}





void TTransform::ApplyRotateParallelToPlane(const TPlane& tpOrig, const TPlane& tpNew) // FUNCTION: SHH 0x10c91670
{
	ApplyRotateParallelToPlane(TVector(tpOrig.n), TVector(tpNew.n));
}






























































TVector TTransform::GetTranslation() // FUNCTION: SHH 0x10c8e650
{
	return TVector(m_tm.rl.x, m_tm.rl.y, m_tm.rl.z);
}

TVector TTransform::GetInverseTranslation() // FUNCTION: SHH 0x10c8e670
{
	const TMatrix4x4& inverse = GetInversePrim();
	return TVector(inverse.rl.x, inverse.rl.y, inverse.rl.z);
}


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

TMatrix4x4 TTransform::GetInverse() // FUNCTION: SHH 0x10c8e6c0
{
	return GetInversePrim();
}

void TTransform::GetInverse(TMatrix4x4& out) // FUNCTION: SHH 0x10c8d7d0
{
	out = GetInversePrim();
}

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

TMatrix4x4 TTransform::GetFullInverseMatrix() // FUNCTION: SHH 0x10c90470
{
	return GetFullInversePrim();
}

void TTransform::GetFullInverseMatrix(TMatrix4x4& out) // FUNCTION: SHH 0x10c904d0
{
	out = GetFullInversePrim();
}

TMatrix4x4 TTransform::GetMatrix() // FUNCTION: SHH 0x10c8e710
{
	return m_tm;
}

void TTransform::GetMatrix(TMatrix4x4& out) // FUNCTION: SHH 0x10c8d820
{
	out = m_tm;
}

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


TMatrix4x4 TTransform::GetFullMatrix() // FUNCTION: SHH 0x10c8e890
{
	return GetFullPrim();
}

void TTransform::GetFullMatrix(TMatrix4x4& out) // FUNCTION: SHH 0x10c8e8b0
{
	out = GetFullPrim();
}

void TTransform::Transform(TVector* pvDst, const TVector* pvSrc, int nCount) // STUB: SHH 0x10c8e8d0 // The batch loop schedules the packed vector copy differently from retail.
{
	const TMatrix4& temp = GetFullPrim();
	Matrix4TransformList(pvDst, &temp, pvSrc, nCount, sizeof(TVector));
}

void TTransform::Transform(TVector& vDst, const TVector& vSrc) // FUNCTION: SHH 0x10c8e9b0
{
	const TMatrix4 matrix(GetFullPrim());
	Matrix4Transform(&vDst, &matrix, &vSrc);
}


TVector TTransform::Transform(const TVector& vSrc) // FUNCTION: SHH 0x10c8ea90
{
	TVector vDst;
	Transform(vDst, vSrc);
	return vDst;
}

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



TPlane TTransform::Transform(const TPlane& tp) // FUNCTION: SHH 0x10c916f0
{
	return TransformPrim(tp, false);
}











































































TVector Cross(const TVector& v1, const TVector& v2) // FUNCTION: SHH 0x10c8fcb0
{
	return v1 % v2;
}
void TTransform::InverseTransform(TVector* pvDst, const TVector* pvSrc, int nCount) // FUNCTION: SHH 0x10c90530
{
	const TMatrix4 matrix(GetFullInversePrim());
	Matrix4TransformList(pvDst, &matrix, pvSrc, nCount, sizeof(TVector));
}

void TTransform::InverseTransform(TVector& vDst, const TVector& vSrc) // FUNCTION: SHH 0x10c90670
{
	const TMatrix4& temp = GetFullInversePrim();
	Matrix4Transform(&vDst, &temp, &vSrc);
}


TVector TTransform::InverseTransform(const TVector& vSrc) // FUNCTION: SHH 0x10c907b0
{
	TVector vDst;

	InverseTransform(vDst, vSrc);

	return vDst;
}

TPlane TTransform::InverseTransform(const TPlane& tp) // FUNCTION: SHH 0x10c91650
{
	return TransformPrim(tp, true);
}















TArchive& operator<<(TArchive& aArchive, TTransform& tt) // STUB: SHH 0x10c8d840 // The archive load branch and matrix reset sequence differ from retail.
{
	aArchive << tt.m_tm;

	if (aArchive.version <= 0x4200e && aArchive.version >= 0x20003)
	{
		aArchive << tt.m_tmInverse;
	}

	if (aArchive.version >= 0x4100f)
	{
		aArchive << tt.m_vRotation.x;
		aArchive << tt.m_vRotation.y;
		aArchive << tt.m_vRotation.z;
	}

	if (aArchive.version >= 3)
	{
		aArchive << tt.m_vScale.x;
		aArchive << tt.m_vScale.y;
		aArchive << tt.m_vScale.z;
	}

	if (aArchive.IsReading())
	{
		tt.m_eDirtyFlags = TTransform::dirtyAll;
	}

	return aArchive;
}


TRotation& TRotation::operator*=(const TRotation& other) // FUNCTION: SHH 0x10c8efb0
{
	TQuat q = ToQuat();
	q = q * other.ToQuat();
	Set(q);
	return *this;
}


TRotation& TRotation::operator+=(const TRotation& other) // STUB: SHH 0x10c8f120 // Vector normalization and scalar expression code generation differ.
{
	TVector vThis = axis.Normal();
	vThis = vThis * (angle * DEGREES_TO_RADIANS);

	TVector vOther = other.axis.Normal();
	vOther = vOther * (other.angle * DEGREES_TO_RADIANS);

	TVector vResult = vOther + vThis;
	axis = vResult.Normal();
	angle = vResult.Length() * (180.0f / 3.1415927f);

	return *this;
}


TRotation TRotation::operator*(const TRotation& other) const // FUNCTION: SHH 0x10c8f4c0
{
	TQuat q = ToQuat(); // R36: Retail converts this rotation once more before composing it.
	return TRotation(ToQuat() * other.ToQuat());
}







void TRotation::Post(TMatrix3& matrix) const // FUNCTION: SHH 0x10c8f670
{
	matrix *= ToMatrix();
}



void TRotation::Post(TMatrix4& matrix) const // FUNCTION: SHH 0x10c8f710
{
	*matrix.Get_Matrix3() *= ToMatrix();
}








TQuat TRotation::ToQuat() const // FUNCTION: SHH 0x10c8d920
{
	TAxisAngle axisAngle(axis, angle * DEGREES_TO_RADIANS);
	return MQuatFromAxisAng(axisAngle);
}






TMatrix3 TRotation::ToMatrix() const // FUNCTION: SHH 0x10c8d9a0
{
	return MMatrix3FromQuat(ToQuat());
}

// FUNCTION: SHH 0x10c8cd30 ?Get_Matrix3@TMatrix4@@QAEPAUTMatrix3@@XZ
// FUNCTION: SHH 0x10c8cd50 ??0TMatrix4x4@@QAE@XZ
// FUNCTION: SHH 0x10c8dac0 ??0TMatrix4x4@@QAE@_N@Z
// STUB: SHH 0x10c8d260 ?GetAppliedFlags@TTransform@@QBEIXZ // The inline accessor isn't emitted here yet.

inline TVector TVector::Abs() const // FUNCTION: SHH 0x10c8da30
{
	return TVector(x < 0.0f ? -x : x, y < 0.0f ? -y : y, z < 0.0f ? -z : z);
}

bool TVector4::Compare(const TVector4& v, float fEpsilon) const // FUNCTION: SHH 0x10c8cba0
{
	return MathIsEqual(x, v.x, fEpsilon) && MathIsEqual(y, v.y, fEpsilon) &&
		MathIsEqual(z, v.z, fEpsilon) && MathIsEqual(w, v.w, fEpsilon);
}

TArchive& operator<<(TArchive& archive, TVector4& vector) // FUNCTION: SHH 0x10c8cce0
{
	archive << vector.x;
	archive << vector.y;
	archive << vector.z;
	archive << vector.w;
	return archive;
}

void Matrix4Transform(TVector* pDst, const TMatrix4* pMat, const TVector* pVector, int pCount, int srcPitch) // FUNCTION: SHH 0x10c8cd40
{
	Matrix4TransformList(pDst, pMat, pVector, pCount, srcPitch);
}

TArchive& operator<<(TArchive& archive, TMatrix4x4& matrix) // FUNCTION: SHH 0x10c8cfd0
{
	return matrix.Serialize(archive);
}

void TMatrix4x4::InsertScale(const TVector& vSrc) // FUNCTION: SHH 0x10c8cff0
{
	rx *= vSrc.x;
	ry *= vSrc.y;
	rz *= vSrc.z;
}

TMatrix4::TMatrix4(const TMatrix4x4& src) // STUB: SHH 0x10c8d170 // The 4x4-to-affine copy uses SSE where retail uses ordered x87 loads and stores.
{
	rx.Set(src.rx.x, src.rx.y, src.rx.z);
	ry.Set(src.ry.x, src.ry.y, src.ry.z);
	rz.Set(src.rz.x, src.rz.y, src.rz.z);
	rl.Set(src.rl.x, src.rl.y, src.rl.z);
}

void TMatrix4x4::Multiply(const TMatrix4x4& pMat1, const TMatrix4x4& pMat2) // FUNCTION: SHH 0x10c8db60
{
	Matrix4x4Mul(this, &pMat1, &pMat2);
}

TMatrix4x4 TMatrix4x4::operator*(const TMatrix4x4& mtx) const // FUNCTION: SHH 0x10c8db80
{
	TMatrix4x4 result;
	result.Multiply(*this, mtx);
	return result;
}

TMatrix4x4& TMatrix4x4::operator*=(const TMatrix4x4& mtx) // FUNCTION: SHH 0x10c8dbb0
{
	TMatrix4x4 tmp;
	tmp.rx = rx;
	tmp.ry = ry;
	tmp.rz = rz;
	tmp.rl = rl;
	Multiply(tmp, mtx);
	return *this;
}

void ApplyRotationToMatrix(TMatrix4x4& applyTo, const TVector& vAxis, float fAlpha) // STUB: SHH 0x10c8dc50 // Axis-angle expression order needs verification.
{
	float S = sinf(fAlpha);
	float C = cosf(fAlpha);

	TMatrix4x4 tmRotation;
	tmRotation.rx.x = vAxis.x * vAxis.x * (1.0 - C) + C;
	tmRotation.ry.x = vAxis.y * vAxis.x * (1.0 - C) + vAxis.z * S;
	tmRotation.ry.y = vAxis.y * vAxis.y * (1.0 - C) + C;
	tmRotation.rx.y = vAxis.x * vAxis.y * (1.0 - C) - vAxis.z * S;
	tmRotation.rx.z = vAxis.x * vAxis.z * (1.0 - C) + vAxis.y * S;
	tmRotation.rz.x = vAxis.z * vAxis.x * (1.0 - C) - vAxis.y * S;
	tmRotation.rx.w = 0.0f;
	tmRotation.ry.z = vAxis.y * vAxis.z * (1.0 - C) - vAxis.x * S;
	tmRotation.ry.w = 0.0f;
	tmRotation.rz.y = vAxis.z * vAxis.y * (1.0 - C) + vAxis.x * S;
	tmRotation.rz.z = vAxis.z * vAxis.z * (1.0 - C) + C;
	tmRotation.rz.w = 0.0f;
	tmRotation.rl.Set(0.0f, 0.0f, 0.0f, 1.0f);
	applyTo *= tmRotation;
}

void ApplyRotationAnglesToMatrix(TMatrix4x4& applyTo, const TVector& vAngle) // FUNCTION: SHH 0x10c8de80
{
	ApplyRotationToMatrix(applyTo, TVector(1.0f, 0.0f, 0.0f), vAngle.x * DEGREES_TO_RADIANS);
	ApplyRotationToMatrix(applyTo, TVector(0.0f, 1.0f, 0.0f), vAngle.y * DEGREES_TO_RADIANS);
	ApplyRotationToMatrix(applyTo, TVector(0.0f, 0.0f, 1.0f), vAngle.z * DEGREES_TO_RADIANS);
}

void TRotator::Set(const TVector& v) // FUNCTION: SHH 0x10c8d270
{
	m_pitch = -(float)atan2(v.y, sqrtf(v.z * v.z + v.x * v.x));
	m_yaw = (float)atan2(v.x, v.z);
	m_roll = 0.0f;
}

TQuat& TQuat::operator*=(const TQuat& q) // FUNCTION: SHH 0x10c8d1e0
{
	*this = *this * q;
	return *this;
}



void TTransform::ApplyTransform(const TTransform& tt) // STUB: SHH 0x10c8e1a0 // Two SSE register operands differ in the first local-rotation addition.
{
	m_tm *= tt.m_tm;

	if (tt.m_eAppliedFlags & appliedLocalRotation)
	{
		ApplyLocalRotation(tt.m_vRotation);
	}

	if (tt.m_eAppliedFlags & appliedLocalScale)
	{
		ApplyLocalScale(tt.m_vScale);
	}

	m_eDirtyFlags = dirtyAll;
	m_eAppliedFlags |= tt.m_eAppliedFlags;
}

TRotator::TRotator(const TMatrix4& matrix) // FUNCTION: SHH 0x10c908a0
{
	*this = TRotator(*matrix.Get_Matrix3());
}

TMatrix4 TRotator::ToMatrix4(int pitchOrder, int yawOrder, int rollOrder) const // FUNCTION: SHH 0x10c8fb40
{
	TMatrix4 ret(true);
	*ret.Get_Matrix3() = ToMatrix3(pitchOrder, yawOrder, rollOrder);
	return ret;
}

TVector TRotator::ToVector(int pitchOrder, int yawOrder, int rollOrder) const // FUNCTION: SHH 0x10c8fc20
{
	return ToMatrix3(pitchOrder, yawOrder, rollOrder).rz;
}

TQuat TRotator::ToQuat() const // FUNCTION: SHH 0x10c8fc70
{
	return MQuatFromMatrix3(ToMatrix3(1, 2, 3));
}

TArchive& TMatrix4x4::Serialize(TArchive& archive) // FUNCTION: SHH 0x10c8cd60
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



// STUB: SHH 0x10c90000 ?ApplyRotateNormal@TTransform@@QAEXABUTVector@@0@Z // The normal-to-normal rotation and antiparallel case still need recovery.
// STUB: SHH 0x10c908e0 ?ApplyRotateParallelToPlane@TTransform@@QAEXABUTVector@@0@Z // The projected normal rotation and fallback axis still need recovery.
// STUB: SHH 0x10c90da0 ?TransformPrim@TTransform@@IAE?AUTPlane@@ABU2@_N@Z // The plane transformation and inverse path still need recovery.



bool TTransform::IsInverseValid() // STUB: SHH 0x10c8ec20 // The inverse check still differs in cache branching and temporary matrix storage.
{
	const float tolerance = 0.03f;
	const TMatrix4x4 product = m_tm * GetInversePrim();
	const TMatrix4x4 identity(true);
	return product.rx.Compare(identity.rx, tolerance) &&
		product.ry.Compare(identity.ry, tolerance) &&
		product.rz.Compare(identity.rz, tolerance) &&
		product.rl.Compare(identity.rl, tolerance);
}

TRotator::TRotator(const TMatrix3& matrix) // FUNCTION: SHH 0x10c907e0
{
	Set(matrix.rz);
	TMatrix3 tm = ToMatrix3(1, 2, 3);
	m_roll = (float)atan2(tm.rx ^ matrix.ry, tm.rx ^ matrix.rx);
}



TMatrix3 TRotator::ToMatrix3(int pitchOrder, int yawOrder, int rollOrder) const // STUB: SHH 0x10c8f7b0 // The compiler must reproduce the temporary matrix construction and combined multiply tail.
{
	float sin = sinf(-m_pitch);
	float cos = cosf(m_pitch);
	TMatrix3 mx = TMatrix3(TVector(1.0f, 0.0f, 0.0f),
		TVector(0.0f, cos, -sin), TVector(0.0f, sin, cos));

	sin = sinf(-m_yaw);
	cos = cosf(m_yaw);
	TMatrix3 my = TMatrix3(TVector(cos, 0.0f, sin),
		TVector(0.0f, 1.0f, 0.0f), TVector(-sin, 0.0f, cos));

	sin = sinf(m_roll);
	cos = cosf(m_roll);
	TMatrix3 mz = TMatrix3(TVector(cos, -sin, 0.0f),
		TVector(sin, cos, 0.0f), TVector(0.0f, 0.0f, 1.0f));

	TMatrix3 m(TVector(1.0f, 0.0f, 0.0f), TVector(0.0f, 1.0f, 0.0f), TVector(0.0f, 0.0f, 1.0f));
	for (int i = 1; i <= 3; ++i)
	{
		if (i == pitchOrder)
			m *= mx;
		else if (i == yawOrder)
			m *= my;
		else if (i == rollOrder)
			m *= mz;
	}
	return m;
}
