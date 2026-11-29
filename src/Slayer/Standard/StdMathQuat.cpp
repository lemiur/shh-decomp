// flags: /O2 /Ob2
#include "StdMathQuat.h"
#include "./PC/StdMathMatrix_pc.hpp"
#include "StdMathTrig.h"
#include "StdAssert.h"

// GLOBAL: SHH 0x118e20e0
const TIdentityQuat identQuat;
static const float kTwoPi = 6.28318530717958647692f;

static const float kHalfPi = 1.57079632679489661923f;
static const float kPi = 3.14159265358979323846f;
static const float kQuatEpsilon = 0.000001f;
enum
{
	TABLE_LENGTH_ACOS = 2048,
	TABLE_LENGTH_SIN = 256
};

float MSin(float x);

inline TQuat TQuat::operator-(const TQuat& q) const
{
	return TQuat(x - q.x, y - q.y, z - q.z, w - q.w);
}

inline float MClamp(float value, float min, float max)
{
	return MMin(MMax(value, min), max);
}

inline float MACos(float value)
{
	return acosf(MClamp(value, -1.0f, 1.0f));
}

inline float MATan(float x, float y)
{
	float angle = atan2f(y, x);
	if (angle < 0.0f)
		return angle + (double)kTwoPi;
	return angle;
}









void TQuat::Normalize() // FUNCTION: SHH 0x10085cf0
{
	float length = x * x + y * y + z * z + w * w;
	if (length == 0.0f)
	{
		x = 0.0f;
		y = z = 0.0f;
		w = 1.0f;
	}
	else if (length != 1.0f)
	{
		float scale = 1.0 / sqrtf(length);
		x *= scale;
		y *= scale;
		z *= scale;
		w *= scale;
	}
}




















void TQuat::Set(const TAxisAngle& aa) // STUB: SHH 0x100870a0 // Angle wrapping and the inlined axis-angle conversion stage different temporaries.
{
	TVector4 axis(aa);
	float angle = aa.w;
	if (angle < 0.0f)
	{
		angle = -angle;
		axis = -axis;
	}
	while (angle > (double)kTwoPi)
		angle -= (double)kTwoPi;
	if (fabsf(angle) > (double)kTwoPi)
		angle -= (double)kTwoPi;
	if (angle < 0.0f)
	{
		angle = -angle;
		axis = -axis;
	}
	*this = MQuatFromAxisAng(angle, TVector(axis.x, axis.y, axis.z));
}



























void TQuat::MakeMatrix(TMatrix4& mat) const // STUB: SHH 0x10085e30 // The quaternion normalization and matrix component calculations round at different points.
{
	if (w == 1.0f)
	{
		mat.Identity();
		return;
	}

	float length = x * x + y * y + z * z + w * w;
	float s = length == 0.0f ? 0.0f : 2.0 / length;
	float xs = x * s, ys = y * s, zs = z * s;
	float wx = w * xs, wy = w * ys, wz = w * zs;
	float xx = x * xs, xy = x * ys, xz = x * zs;
	float yy = y * ys, yz = y * zs, zz = z * zs;

	mat.rx.Set(1.0 - (yy + zz), xy - wz, xz + wy);
	mat.ry.Set(xy + wz, 1.0 - (xx + zz), yz - wx);
	mat.rz.Set(xz - wy, yz + wx, 1.0 - (xx + yy));
	mat.rl.Zero();
}
















void TQuat::MakeAxisAngle(TAxisAngle& axisAng) const // STUB: SHH 0x10087300 // The axis normalization and inverse-cosine clamp use different inline expansions.
{
	TVector axis(x, y, z);
	axis.Normalize();
	axisAng.SetAxis(axis);
	axisAng.SetAngle(2.0f * MACos(w));
}









TQuat TQuat::operator*(const TQuat& q) const // FUNCTION: SHH 0x10087450
{
	TQuat out;
	out.w = w * q.w - x * q.x - y * q.y - z * q.z;
	out.x = q.x * w + x * q.w + q.z * y - z * q.y;
	out.y = q.y * w + y * q.w + z * q.x - q.z * x;
	out.z = q.z * w + z * q.w + q.y * x - y * q.x;
	return out; }







TQuat TQuat::operator/(const TQuat& q) const // STUB: SHH 0x10087600 // The inverse expansion and quaternion product use a different floating-point register schedule.
{
	return MQuatInverse(q) * *this;
}















void TQuat::Set(const TMatrix4& mat) // FUNCTION: SHH 0x100878c0
{
	Set(*mat.Get_Matrix3());
}




void TQuat::Set(const TMatrix3& mat) // STUB: SHH 0x100861a0 // The trace branches and largest-diagonal conversion use different temporary lifetimes.
{
	float e[3][3] = {
		{ mat.rx.x, mat.rx.y, mat.rx.z },
		{ mat.ry.x, mat.ry.y, mat.ry.z },
		{ mat.rz.x, mat.rz.y, mat.rz.z }
	};
	float trace = e[0][0] + e[1][1] + e[2][2];
	if (trace > 0.0f)
	{
		float s = sqrtf(trace + 1.0f);
		w = s * 0.5f;
		s = 0.5f / s;
		x = (e[1][2] - e[2][1]) * s;
		y = (e[2][0] - e[0][2]) * s;
		z = (e[0][1] - e[1][0]) * s;
	}
	else
	{
		static const int next[3] = { 1, 2, 0 };
		int i = 0;
		if (e[1][1] > e[0][0])
			i = 1;
		if (e[2][2] > e[i][i])
			i = 2;
		int j = next[i], k = next[j];
		float s = sqrtf(e[i][i] - (e[j][j] + e[k][k]) + 1.0f);
		(*this)[i] = s * 0.5f;
		if (s != 0.0f)
			s = 0.5f / s;
		(*this)[j] = (e[i][j] + e[j][i]) * s;
		(*this)[k] = (e[i][k] + e[k][i]) * s;
		w = (e[j][k] - e[k][j]) * s;
	}
}













TQuat MQuatInverse(const TQuat& q) // FUNCTION: SHH 0x100878d0
{
	float len = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
	if (len == 0.0f)
		len = 1.0f;
	float scale = 1.0 / len;
	TQuat inverse;
	inverse.x = -q.x * scale;
	inverse.y = -q.y * scale;
	inverse.z = -q.z * scale;
	inverse.w = q.w * scale;
	return inverse;
}













TQuat MQuatConjugate(const TQuat& q) // STUB: SHH 0x10087a10 // The conjugate has the same extent, with a different component and return-buffer schedule.
{
	TQuat conjugate(q);
	conjugate.x = -conjugate.x;
	conjugate.y = -conjugate.y;
	conjugate.z = -conjugate.z;
	return conjugate;
}











TQuat MQuatLogN(const TQuat& q) // STUB: SHH 0x10087a60 // The angle and vector length are materialized in a different order.
{
	TQuat out;
	float scale = sqrtf(q.x * q.x + q.y * q.y + q.z * q.z);
	float angle = MATan(q.w, scale);
	if (scale > 0.0f)
		scale = angle / scale;
	out.x = q.x * scale;
	out.y = q.y * scale;
	out.z = q.z * scale;
	out.w = 0.0f;
	return out;
}













TQuat MQuatExp(const TQuat& q) // STUB: SHH 0x10087bc0 // The near-zero branch and trigonometric temporaries use a different frame.
{
	float length = sqrtf(q.x * q.x + q.y * q.y + q.z * q.z);
	float cosine = cosf(length);
	if (length > (double)0.0001f)
	{
		float scale = sinf(length) / length;
		TQuat out;
		out.w = cosine;
		out.x = q.x * scale;
		out.y = q.y * scale;
		out.z = q.z * scale;
		return out;
	}
	TQuat out = q;
	out.w = cosine;
	return out;
}









inline float Tbl_ACos(const float* tbl, float input) // STUB: SHH 0x100864e0 // The negative-input path and the interpolation temporaries differ.
{
	bool bNegative = input < 0.0f;
	if (bNegative)
		input = -input;
	input *= (double)(TABLE_LENGTH_ACOS - 2);
	int lookup = (int)input;




	ASSERT(lookup >= 0 && lookup < TABLE_LENGTH_ACOS);
	float fraction = input - lookup;
	float angle = (1.0 - fraction) * tbl[lookup] + fraction * tbl[lookup + 1];
	if (bNegative)
		angle = (double)kHalfPi - angle;
	return angle;
}


inline float Tbl_Sin(const float* tbl, float input) // FUNCTION: SHH 0x10086610
{
	const float samplesPerRadian = (TABLE_LENGTH_SIN - 2) / kPi;
	input *= (double)samplesPerRadian;
	int lookup = (int)input;
	float fraction = input - lookup;
	lookup &= TABLE_LENGTH_SIN - 1;
	return (1.0 - fraction) * tbl[lookup] + fraction * tbl[lookup + 1];
}



































































































































































// The PC function has an unoptimized scalar path following a disabled SIMD branch.

TQuat MQuatSlerp(const TQuat& quat_p, const TQuat& quat_q, float t, bool bMakeClosest) // STUB: SHH 0x10087d00 // The scalar path is recovered. The disabled SIMD branch and table alignment setup remain open.
{
	static bool bTablesReady;
	static float acosTable[TABLE_LENGTH_ACOS + 1];
	static float sinTable[TABLE_LENGTH_SIN + 1];
	if (!bTablesReady)
	{
		for (int i = 0; i < TABLE_LENGTH_ACOS - 1; ++i)
			acosTable[i] = MACos(i / (double)(TABLE_LENGTH_ACOS - 2));
		acosTable[TABLE_LENGTH_ACOS - 1] = acosTable[TABLE_LENGTH_ACOS - 2];
		for (int i = 0; i < TABLE_LENGTH_SIN - 1; ++i)
			sinTable[i] = MSin(i * (double)kPi / (TABLE_LENGTH_SIN - 2));
		sinTable[TABLE_LENGTH_SIN - 1] = sinTable[TABLE_LENGTH_SIN - 2];
		bTablesReady = true;
	}

	TQuat result;
	TQuat q(quat_q);
	// The retail scalar path always chooses the closest representation.
	q.MakeClosest(quat_p);
	float cosOmega = quat_p.x * q.x + quat_p.y * q.y + quat_p.z * q.z + quat_p.w * q.w;
	float scaleP, scaleQ;
	if (1.0 + cosOmega > (double)kQuatEpsilon)
	{
		if (1.0 - cosOmega > (double)kQuatEpsilon)
		{
			float omega = Tbl_ACos(acosTable, cosOmega);
			float sinOmega = Tbl_Sin(sinTable, omega);
			float invSin = 1.0 / sinOmega;
			scaleP = Tbl_Sin(sinTable, (1.0 - t) * omega) * invSin;
			scaleQ = Tbl_Sin(sinTable, t * omega) * invSin;
		}
		else
		{
			scaleP = 1.0 - t;
			scaleQ = t;
		}
		for (int i = 0; i < 4; ++i)
			result[i] = scaleP * quat_p[i] + scaleQ * q[i];
	}
	else
	{
		result.Set(-quat_p.y, quat_p.x, -quat_p.w, quat_p.z);
		scaleP = MSin((1.0 - t) * (double)kHalfPi);
		scaleQ = MSin(t * (double)kHalfPi);
		for (int i = 0; i < 4; ++i)
			result[i] = scaleP * quat_p[i] + scaleQ * result[i];
	}
	return result;
}




















































































































































































































































































































































































































































































































TQuat MQuatLnDif(const TQuat& p, const TQuat& q) // STUB: SHH 0x10088730 // The expanded relative product and quaternion logarithm still differ.
{
	return MQuatLogN(MQuatInverse(p) * q);
}







TQuat MQuatCompA(const TQuat& qprev, const TQuat& q, const TQuat& qnext) // STUB: SHH 0x10088a20 // The spline control-point intermediates and inline products use different lifetimes.
{
	TQuat a = MQuatLnDif(q, qprev);
	TQuat b = MQuatLnDif(q, qnext);
	return q * MQuatExp((a + b) * -0.25f);
}








TQuat MQuatSquad(const TQuat& p, const TQuat& a, const TQuat& b, const TQuat& q, float t) // FUNCTION: SHH 0x10088d40
{
	return MQuatSlerp(MQuatSlerp(p, q, t, true), MQuatSlerp(a, b, t, true), 2.0 * (1.0 - t) * t, true);
}





TQuat MQuatOrthog(const TQuat& p, const TVector& axis) // FUNCTION: SHH 0x10088df0
{
	return p * axis;
}

TQuat MQuatSquadrev(float angle, const TVector& axis, const TQuat& p, const TQuat& a, const TQuat& b, const TQuat& q, float t) // STUB: SHH 0x10088f90 // The branches for full revolutions use different interpolation and temporary schedules.
{
	float omega = 0.5 * angle;
	if (omega < (double)kPi - kQuatEpsilon)
		return MQuatSquad(p, a, b, q, t);

	int revolutions = 0;
	while (omega > (double)kPi)
	{
		omega -= (double)kPi;
		++revolutions;
	}

	float s = t * angle / (double)kPi;
	if (s < 1.0f)
	{
		TQuat pp = MQuatOrthog(p, axis);
		return MQuatSquad(p, a, pp, pp, s);
	}

	float remaining = s + 1.0f - 2.0f * (revolutions + omega / kPi);
	if (remaining <= 0.0f)
	{
		while (s >= 2.0f)
			s -= 2.0f;
		TQuat pp = MQuatOrthog(p, axis);
		return MQuatSlerp(p, pp, s, false);
	}

	TQuat qq = -MQuatOrthog(q, axis);
	return MQuatSquad(qq, qq, b, q, remaining);
}

TQuat MQuatFromAxisAng(float ang, const TVector& axis) // STUB: SHH 0x10086680 // The sine and cosine calls stage different x87 and aggregate-return temporaries.
{
	ang *= 0.5f;
	float scale = sinf(ang);
	TQuat out; out.x = axis.x * scale; out.y = axis.y * scale; out.z = axis.z * scale;
	out.w = cosf(ang);
	return out; }
TQuat MQuatFromAxisAng(const TAxisAngle& aa) // STUB: SHH 0x10086700 // The axis-angle argument and trigonometric calls use different x87 temporaries.
{
	float halfAngle = aa.w * 0.5f;
	float scale = sinf(halfAngle);
	TQuat out; out.x = aa.x * scale; out.y = aa.y * scale; out.z = aa.z * scale;
	out.w = cosf(halfAngle);
	return out;
}




TAxisAngle MAxisAngFromQuat(const TQuat& q) // STUB: SHH 0x100896d0 // The near-zero axis and angle fallback still has a different control-flow and normalization sequence.
{
	TQuat normalized(q);
	normalized.Normalize();
	float halfAngle = MACos(normalized.w);
	float length = sinf(halfAngle);
	TAxisAngle aa;
	if (length != 0.0f)
		aa.SetAxis(TVector(normalized.x / length, normalized.y / length, normalized.z / length));
	else
		aa.SetAxis(TVector(1.0f, 0.0f, 0.0f));
	aa.SetAngle(2.0f * halfAngle);
	return aa;
}

















TAxisAngle MAxisAngFromQuatToQuat(const TQuat& p, const TQuat& q) // STUB: SHH 0x10089980 // The relative quaternion product differs inside the axis-angle conversion.
{
	return MAxisAngFromQuat(q / p);
}


TQuat MQuatFromMatrix(const TMatrix4& mat) // FUNCTION: SHH 0x10089c60
{
	TQuat q;
	q.Set(mat);
	return q;
}




TMatrix4 MMatrixFromQuat(const TQuat& q) // FUNCTION: SHH 0x10089c80
{
	TMatrix4 mat;
	q.MakeMatrix(mat);
	return mat;
}

TQuat MQuatFromMatrix3(const TMatrix3& mat) // STUB: SHH 0x10089ca0 // The PC conversion stages two aligned matrix copies before calling Set.
{
	return TQuat(TMatrix4(mat.rx, mat.ry, mat.rz, TVector(0.0f, 0.0f, 0.0f)));
}






TMatrix4 MMatrixFromQuatConjugate(const TQuat& q) // FUNCTION: SHH 0x10089dd0
{
	return MMatrixFromQuat(~q);
}

TMatrix3 MMatrix3FromQuat(const TQuat& q) // FUNCTION: SHH 0x10086780
{
	TMatrix4 mat;
	q.MakeMatrix(mat);
	TMatrix3 result;
	result = *mat.Get_Matrix3();
	return result;
}







TMatrix4 MMatrixFromAxisAng(float ang, const TVector& axis) // FUNCTION: SHH 0x10089e40
{
	TQuat q = MQuatFromAxisAng(ang, axis);
	return MMatrixFromQuat(q);
}


void MMatrixFromRotTrans(TMatrix4& mat, const TQuat& q, const TVector& r) // STUB: SHH 0x10086800 // The retail routine expands the rotation calculation. The reconstruction calls MakeMatrix.
{
	if (q.IsIdentity())
		mat.Identity();
	else
		q.MakeMatrix(mat);
	mat.rl.Set(r);
}






























void MMatrixFromRotTransMultiply(TMatrix4& out, const TQuat& q, const TVector& r) // STUB: SHH 0x10089e90 // The PC stages a copy of the original transform and a separate aligned result.
{
	TMatrix4 mat;
	MMatrixFromRotTrans(mat, q, r);
	out = mat * out;
}

void MQuatScale(TQuat& out, const TQuat& q, float scale) // FUNCTION: SHH 0x10086b90
{
	if (scale == 1.0f)
	{
		out = q;
		return;
	}
	float lengthSquared = q.x * q.x + q.y * q.y + q.z * q.z;
	if (lengthSquared == 0.0f)
	{
		out.Identity();
		return;
	}
	float angle = MACos(q.w) * scale;
	float cosine = cosf(angle);
	float delta = 1.0 - cosine;
	float squaredDelta = delta * delta;
	float factor = sqrtf(squaredDelta / lengthSquared);
	out.x = q.x * factor;
	out.y = q.y * factor;
	out.z = q.z * factor;
	out.w = cosine;
}

inline bool MValidFloat(float value) // FUNCTION: SHH 0x100858f0
{
	union
	{
		float value;
		unsigned int bits;
	} representation;
	representation.value = value;
	const unsigned int bits = representation.bits;
	const unsigned int indefiniteMask = 0x7fff0000;
	if ((bits & indefiniteMask) == indefiniteMask)
		return false;
	switch (bits)
	{
	case 0x7f800000: // Positive infinity.
	case 0xff800000: // Negative infinity.
	case 0x7fc00000: // Positive quiet NaN.
	case 0xffc00000: // Negative quiet NaN.
		return false;
	}
	if (value != value)
		return false;
	return true;
}

bool MQuatValid(TQuat& q) // STUB: SHH 0x10086d70 // The PC inlines the first two checks and calls the shared predicate for the other two.
{
	if (!MValidFloat(q.x) || !MValidFloat(q.y))
		return false;
	if (!MValidFloat(q.z))
		return false;
	return MValidFloat(q.w);
}

float MQuatError(TQuat& q1, TQuat& q2) // STUB: SHH 0x10089f80 // The component absolute values and maximum accumulation use different floating-point schedules.
{
	TVector4 error = (q1 - q2).Abs();
	float maxError = 0.0f;
	if (error.x > maxError)
		maxError = error.x;
	if (error.y > maxError)
		maxError = error.y;
	if (error.z > maxError)
		maxError = error.z;
	if (error.w > maxError)
		maxError = error.w;
	return maxError;
}

void MVectMAXToSlayer(TVector& Vect) // FUNCTION: SHH 0x1008a0e0
{
	TMatrix4 MaxToSlayerTM(TVector(-1.0f, 0.0f, 0.0f), TVector(0.0f, 0.0f, -1.0f),
		TVector(0.0f, 1.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f));
	Vect = MaxToSlayerTM * Vect;
}

void MQuatMAXToSlayer(TQuat& Quat) // STUB: SHH 0x1008a1e0 // The basis matrices and two multiplication results use different aligned temporaries.
{
	TMatrix4 Rot;
	TMatrix4 MaxToSlayerTM(TVector(-1.0f, 0.0f, 0.0f), TVector(0.0f, 0.0f, -1.0f),
		TVector(0.0f, 1.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f));
	TMatrix4 MaxToSlayerTMInv(TVector(-1.0f, 0.0f, 0.0f), TVector(0.0f, 0.0f, 1.0f),
		TVector(0.0f, -1.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f));
	MMatrixFromRotTrans(Rot, Quat, TVector(0.0f, 0.0f, 0.0f));
	Quat.Set(MaxToSlayerTMInv * Rot * MaxToSlayerTM);
}

// FUNCTION: SHH 0x100857f0 _acosf
// FUNCTION: SHH 0x10085810 _atan2f
// STUB: SHH 0x10085830 ?MMin@@YAMMM@Z // The existing shared float MMin emits a different out-of-line body under the quaternion unit's flags.
// STUB: SHH 0x10085860 ?MMax@@YAMMM@Z // The existing shared float MMax emits a different out-of-line body under the quaternion unit's flags.
// FUNCTION: SHH 0x10085890 ?MClamp@@YAMMMM@Z
// FUNCTION: SHH 0x10085960 ?MACos@@YAMM@Z
// FUNCTION: SHH 0x100859f0 ?MATan@@YAMMM@Z
// FUNCTION: SHH 0x10085a30 ?Set@TVector4@@QAEXABU1@@Z
// FUNCTION: SHH 0x10085a60 ?Set@TVector4@@QAEXMMMM@Z
// FUNCTION: SHH 0x10085aa0 ??0TMatrix4@@QAE@ABUTVector@@000@Z
// FUNCTION: SHH 0x10085b20 ?Get_Matrix3@TMatrix4@@QBEPBUTMatrix3@@XZ
// FUNCTION: SHH 0x10085b30 ??0TAxisAngle@@QAE@XZ
// FUNCTION: SHH 0x10085b40 ?SetAngle@TAxisAngle@@QAEXM@Z
// FUNCTION: SHH 0x10085b60 ?SetAxis@TAxisAngle@@QAEXABUTVector@@@Z
// FUNCTION: SHH 0x10085b80 ??0TQuat@@QAE@MMMM@Z
// FUNCTION: SHH 0x10085bc0 ??0TQuat@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10085bf0 ??ATQuat@@QAEAAMH@Z
// FUNCTION: SHH 0x10085c00 ??ATQuat@@QBEABMH@Z
// FUNCTION: SHH 0x10085c10 ??GTQuat@@QBE?AU0@XZ
// FUNCTION: SHH 0x10085c60 ??DTQuat@@QBE?AU0@M@Z
// STUB: SHH 0x10086e80 ??0TVector4@@QAE@MMMM@Z // A user-defined TVector4 constructor would prevent the existing renderer aggregate initializers from compiling.
// STUB: SHH 0x10086ec0 ??0TVector4@@QAE@ABU0@@Z // A user-defined TVector4 copy constructor would prevent the existing renderer aggregate initializers from compiling.
// STUB: SHH 0x10086ef0 ??GTVector4@@QBE?AU0@XZ // The aggregate implementation reserves an aligned frame. The retail constructor return is frameless.
// STUB: SHH 0x10086f40 ?Abs@TVector4@@QBE?AU1@XZ // The aggregate implementation reserves an aligned frame. The retail constructor return is frameless.
// FUNCTION: SHH 0x10086fe0 ??DTMatrix4@@QBE?AU0@ABU0@@Z
// FUNCTION: SHH 0x10087010 ??DTMatrix4@@QBE?AUTVector@@ABU1@@Z
// FUNCTION: SHH 0x10087040 ??0TIdentityQuat@@QAE@XZ
// FUNCTION: SHH 0x10087070 ??0TAxisAngle@@QAE@ABU0@@Z
