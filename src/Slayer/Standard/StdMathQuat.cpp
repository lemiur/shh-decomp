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
	TABLE_LEN_ACOS = 2048,
	TABLE_LEN_SIN = 256
};

float MSin(float x);

inline TQuat TQuat::operator-(const TQuat& q) const
{
	return TQuat(x - q.x, y - q.y, z - q.z, w - q.w);
}



























void TQuat::Normalize() // FUNCTION: SHH 0x10085cf0
{
	float l = x * x + y * y + z * z + w * w;
	if (l == 0.0f)
	{
		w = 1.0f;
		x = 0.0f;
		y = z = 0.0f;
	}
	else if (l == 1.0f)
		return;
	else
	{
		float c = 1.0f / sqrtf(l);
		x *= c;
		y *= c;
		z *= c;
		w *= c;
	}
}


















void TQuat::Set(const TAxisAngle& aa) // FUNCTION: SHH 0x100870a0
{
	float angle = aa.w;
	TVector4 axis(aa);
	if (angle < 0.0f)
	{
		angle = -angle;
		axis = -axis;
	}
	while (angle > kTwoPi) angle -= kTwoPi;
	if (MAbs(angle) > kTwoPi) angle -= kTwoPi;
	if (angle < 0.0f)
	{
		angle = -angle;
		axis = -axis;
	}

	float omega = angle * 0.5;
	float s = sin(omega);

	*this = TQuat(s * axis.x, s * axis.y, s * axis.z, cos(omega));
}

























void TQuat::MakeMatrix(TMatrix4& mat) const // FUNCTION: SHH 0x10085e30
{
	if (w == 1.0f)
	{
		mat.Identity();
		return;
	}

	float length = x * x + y * y + z * z + w * w;
	float s = 1.0f;
	if (length != 0.0f)
		s = 2.0 / length;
	float xs = x * s, ys = y * s, zs = z * s;
	float wx = w * xs, wy = w * ys, wz = w * zs;
	float xx = x * xs, xy = x * ys, xz = x * zs;
	float yy = y * ys, yz = y * zs, zz = z * zs;

	mat.rx.Set(1.0 - (yy + zz), xy - wz, xz + wy);
	mat.ry.Set(xy + wz, 1.0 - (zz + xx), yz - wx);
	mat.rz.Set(xz - wy, yz + wx, 1.0 - (yy + xx));
	mat.rl.Zero();
}
















void TQuat::MakeAxisAngle(TAxisAngle& axisAng) const // STUB: SHH 0x10087300 // X360 Slayer_d body (axis, angle; X360 _d 144 expands the same normalize: l, sqrt, c = 1/l, x/y/z *= c); the inlined TVector::Normalize keeps the multiply operands in the other register order (/O2 residue, as MAxisAngFromQuat). Permuter (8v): statement, literal, temporary and retparen changes over the StdMath headers, and Set/Normal() spellings of the axis, leave the x and z multiplies' destination registers as they are.
{
	TVector axis(x, y, z);
	axis.Normalize();
	float angle = 2.0f * MACos(w);
	axisAng.SetAxis(axis);
	axisAng.SetAngle(angle);
}









TQuat TQuat::operator*(const TQuat& q) const // FUNCTION: SHH 0x10087450
{
	TQuat out;
	out.w = w * q.w - x * q.x - y * q.y - z * q.z;
	out.x = q.x * w + x * q.w + q.z * y - z * q.y;
	out.y = q.y * w + y * q.w + z * q.x - q.z * x;
	out.z = q.z * w + z * q.w + q.y * x - y * q.x;
	return out; }







TQuat TQuat::operator/(const TQuat& q) const // FUNCTION: SHH 0x10087600
{

	TQuat qq;

	float l = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
	if (l == 0.0f) l = 1.0f;
	float norminv = 1.0f / l;
	qq.x = -q.x * norminv;
	qq.y = -q.y * norminv;
	qq.z = -q.z * norminv;
	qq.w = q.w * norminv;

	return qq * *this;
}




void TQuat::Set(const TMatrix4& mat) // FUNCTION: SHH 0x100878c0
{
	Set(*mat.Get_Matrix3());
}




void TQuat::Set(const TMatrix3& mat) // FUNCTION: SHH 0x100861a0
{
	float tr, s;
	int i, j, k;
	static const int next[3] = { 1, 2, 0 };
	float e[3][3] = {
		{ mat.rx.x, mat.rx.y, mat.rx.z },
		{ mat.ry.x, mat.ry.y, mat.ry.z },
		{ mat.rz.x, mat.rz.y, mat.rz.z }
	};

	tr = mat.rx.x + mat.ry.y + mat.rz.z;

	if (tr > 0.0f)
	{
		s = sqrtf(tr + 1.0f);
		w = s * 0.5f;
		s = 0.5f / s;
		x = (mat.rz.y - mat.ry.z) * s;
		y = (mat.rx.z - mat.rz.x) * s;
		z = (mat.ry.x - mat.rx.y) * s;
	}
	else
	{
		i = 0;
		if (mat.ry.y > mat.rx.x) i = 1;
		if (mat.rz.z > e[i][i]) i = 2;
		j = next[i];
		k = next[j];

		s = sqrtf((e[i][i] - (e[j][j] + e[k][k])) + 1.0f);
		(*this)[i] = s * 0.5f;
		if (s != 0.0f) s = 0.5f / s;
		w = (e[k][j] - e[j][k]) * s;
		(*this)[j] = (e[j][i] + e[i][j]) * s;
		(*this)[k] = (e[k][i] + e[i][k]) * s;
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













TQuat MQuatConjugate(const TQuat& q) // FUNCTION: SHH 0x10087a10
{
	TQuat conjugate;
	conjugate.x = -q.x;
	conjugate.y = -q.y;
	conjugate.z = -q.z;
	conjugate.w = q.w;
	return conjugate;
}










TQuat MQuatLogN(const TQuat& q) // FUNCTION: SHH 0x10087a60
{
	TQuat qq;
	float scale = MSqrt(q.x * q.x + q.y * q.y + q.z * q.z);
	float theta = MATan(scale, q.w);
	if (scale > 0.0f) scale = theta / scale;

	qq.x = scale * q.x;
	qq.y = scale * q.y;
	qq.z = scale * q.z;
	qq.w = 0.0f;
	return qq;
}
TQuat MQuatExp(const TQuat& q) // FUNCTION: SHH 0x10087bc0
{
	float theta = sqrtf(q.x * q.x + q.y * q.y + q.z * q.z);
	float sinAng = sinf(theta);
	float cosAng = cosf(theta);
	TQuat qq;
	if (theta > (double)0.0001f)
	{
		float scale = sinAng / theta;
		qq.x = scale * q.x;
		qq.y = scale * q.y;
		qq.z = scale * q.z;
	}
	else
	{
		qq = q;
	}
	qq.w = cosAng;
	return qq;
}







inline float Tbl_ACos(const float* tbl, float input) // FUNCTION: SHH 0x100864e0
{
	bool negate = false;
	if (input < 0.0f)
	{
		negate = true;
		input = -input;
	}

	float scale = input * (TABLE_LEN_ACOS - 2);
	int lookup = (int)scale;
	ASSERT(lookup >= 0 && lookup < TABLE_LEN_ACOS);

	float t = scale - lookup;
	float value = (1.0f - t) * tbl[lookup] + t * tbl[lookup + 1];
	if (negate)
		value = kHalfPi - value;
	return value;
}













inline float Tbl_Sin(const float* tbl, float input) // FUNCTION: SHH 0x10086610
{
	const float samplesPerRadian = (TABLE_LEN_SIN - 2) / kPi;
	input *= (double)samplesPerRadian;
	int lookup = (int)input;
	float fraction = input - lookup;
	lookup &= TABLE_LEN_SIN - 1;
	return (1.0 - fraction) * tbl[lookup] + fraction * tbl[lookup + 1];
}



































































































































































// The PC function has an unoptimized scalar path following a disabled SIMD branch.

TQuat MQuatSlerp(const TQuat& quat_p, const TQuat& quat_q, float t, bool bMakeClosest) // STUB: SHH 0x10087d00 // The scalar path is recovered. The disabled SIMD branch and table alignment setup remain open.
{
	static bool bTablesReady;
	static float acosTable[TABLE_LEN_ACOS + 1];
	static float sinTable[TABLE_LEN_SIN + 1];
	if (!bTablesReady)
	{
		for (int i = 0; i < TABLE_LEN_ACOS - 1; ++i)
			acosTable[i] = MACos(i / (double)(TABLE_LEN_ACOS - 2));
		acosTable[TABLE_LEN_ACOS - 1] = acosTable[TABLE_LEN_ACOS - 2];
		for (int i = 0; i < TABLE_LEN_SIN - 1; ++i)
			sinTable[i] = MSin(i * (double)kPi / (TABLE_LEN_SIN - 2));
		sinTable[TABLE_LEN_SIN - 1] = sinTable[TABLE_LEN_SIN - 2];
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




















































































































































































































































































































































































































































































































TQuat MQuatLnDif(const TQuat& p, const TQuat& q) // FUNCTION: SHH 0x10088730
{
	TQuat r;
	r = q / p;
	return MQuatLogN(r);
}





TQuat MQuatCompA(const TQuat& qprev, const TQuat& q, const TQuat& qnext) // FUNCTION: SHH 0x10088a20
{
	TQuat qm, qp, r;

	qm = MQuatLnDif(q, qprev);
	qp = MQuatLnDif(q, qnext);

	r = (qm + qp) * -0.25f;
	return q * MQuatExp(r);
}




TQuat MQuatSquad(const TQuat& p, const TQuat& a, const TQuat& b, const TQuat& q, float t) // FUNCTION: SHH 0x10088d40
{
	return MQuatSlerp(MQuatSlerp(p, q, t, true), MQuatSlerp(a, b, t, true), 2.0 * (1.0 - t) * t, true);
}





TQuat MQuatOrthog(const TQuat& p, const TVector& axis) // FUNCTION: SHH 0x10088df0
{
	return p * axis;
}

TQuat MQuatSquadrev(float angle, const TVector& axis, const TQuat& p, const TQuat& a, const TQuat& b, const TQuat& q, float t) // STUB: SHH 0x10088f90 // X360 Slayer_d body; retail keeps r in its own slot so all three MQuatSquad calls tail-merge into it, ours forwards r into per-path temporaries (frame 0x30 vs 0x40). Permuter (8v): no closer state; `return MQuatSquad(p, a, b, q, t);` in the first branch turns NRVO off and gives r its own slot (frame 0x3c vs 0x40), but X360 _d keeps `r = ...; return r;` (1167-1168).
{
	float omega = angle * 0.5f;
	float nrevs = 0.0f;
	TQuat r, pp, qq;
	float s, v;

	if (omega < kPi - 0.0001f)
	{
		r = MQuatSquad(p, a, b, q, t);
		return r;
	}

	while (omega > kPi - 0.0001f) { omega -= kPi; nrevs += 1.0f; }
	if (omega < 0.0f) omega = 0.0f;
	s = t * angle / kPi;

	if (s < 1.0f)
	{
		pp = MQuatOrthog(p, axis);
		r = MQuatSquad(p, a, pp, pp, s);
	}
	else
	{
		v = s + 1.0f - 2.0f * (nrevs + omega / kPi);
		if (v <= 0.0f)
		{
			while (s >= 2.0f) s -= 2.0f;
			pp = MQuatOrthog(p, axis);
			r = MQuatSlerp(p, pp, s, false);
		}
		else
		{
			qq = -MQuatOrthog(q, axis);
			r = MQuatSquad(qq, qq, b, q, v);
		}
	}

	return r;
}
TQuat MQuatFromAxisAng(float ang, const TVector& axis) // FUNCTION: SHH 0x10086680
{
	ang *= 0.5f;
	float scale = sinf(ang);
	return TQuat(axis.x * scale, axis.y * scale, axis.z * scale, cosf(ang));
}

TQuat MQuatFromAxisAng(const TAxisAngle& aa) // FUNCTION: SHH 0x10086700
{
	float halfAngle = aa.w * 0.5f;
	float scale = sinf(halfAngle);
	return TQuat(aa.x * scale, aa.y * scale, aa.z * scale, cosf(halfAngle));
}






TAxisAngle MAxisAngFromQuat(const TQuat& q) // STUB: SHH 0x100896d0 // X360 Slayer_d body (TQuat::Normalize in its X360 form, TVector4::Set with the angle); only the inlined Normalize's last `w *= c` multiplies into the other register (the /O2 residue of the TVector::operator*= sites). Permuter (8v): /O2 canonicalises the operand order (w = c * w, w = w * c, w *= c compile alike); no TQuat::Normalize spelling keeps its own claim and moves it; caller and unit context do not change it.
{
	TQuat qn(q);
	TAxisAngle axisAngle;

	qn.Normalize();

	if (qn.w <= -1.0f) qn.w = -1.0f;
	if (qn.w >= 1.0f) qn.w = 1.0f;

	float omega = MACos(qn.w);
	float s = sinf(omega);

	if (MAbs(s) > 1.0e-6f)
	{
		float invs = 1.0f / s;
		axisAngle.Set(qn.x * invs, qn.y * invs, qn.z * invs, omega * 2.0f);

	}
	else
	{
		axisAngle.Set(0.0f, 0.0f, 0.0f, omega * 2.0f);
	}

	return axisAngle;
}




TAxisAngle MAxisAngFromQuatToQuat(const TQuat& p, const TQuat& q) // FUNCTION: SHH 0x10089980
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

TQuat MQuatFromMatrix3(const TMatrix3& mat) // FUNCTION: SHH 0x10089ca0
{
	TMatrix4 mat4;
	mat4.rx = mat.rx;
	mat4.ry = mat.ry;
	mat4.rz = mat.rz;
	// RULE-EXCEPTION: R36, retail leaves translation unset because quaternion conversion reads the basis only.
	return TQuat(TMatrix4(mat4));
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

void MMatrixFromRotTrans(TMatrix4& mat, const TQuat& q, const TVector& r) // FUNCTION: SHH 0x10086800
{

	if (q.w == 1.0f && q.x == 0.0f && q.y == 0.0f && q.z == 0.0f)
	{
		mat.Identity();
	}
	else
	{

		float length = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
		float s = 1.0f;
		if (length != 0.0f)
			s = 2.0 / length;
		float xs = q.x * s;
		float ys = q.y * s;
		float zs = q.z * s;
		float wx = q.w * xs;
		float wy = q.w * ys;
		float wz = q.w * zs;
		float xx = q.x * xs;
		float xy = q.x * ys;
		float xz = q.x * zs;
		float yy = q.y * ys;
		float yz = q.y * zs;
		float zz = q.z * zs;


		mat.rx.Set(1.0 - (yy + zz), xy - wz, xz + wy);
		mat.ry.Set(xy + wz, 1.0 - (zz + xx), yz - wx);
		mat.rz.Set(xz - wy, yz + wx, 1.0 - (yy + xx));
	}

	mat.rl.Set(r);
}



void MMatrixFromRotTransMultiply(TMatrix4& out, const TQuat& q, const TVector& r) // FUNCTION: SHH 0x10089e90
{
	TMatrix4 in(out), tmp;
	MMatrixFromRotTrans(tmp, q, r);
	Matrix4Mul(&out, &tmp, &in);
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



















bool MQuatValid(TQuat& q) // FUNCTION: SHH 0x10086d70
{
	if (!MValidFloat(q.x) || !MValidFloat(q.y) || !MValidFloat(q.z) || !MValidFloat(q.w))
		return false;
	return true;
}



float MQuatError(TQuat& q1, TQuat& q2) // FUNCTION: SHH 0x10089f80
{
	float maxError = 0.0f;
	TVector4 error = (q1 - q2).Abs();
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

void MQuatMAXToSlayer(TQuat& Quat) // FUNCTION: SHH 0x1008a1e0
{
	TMatrix4 Rot;
	TMatrix4 MaxToSlayerTM(TVector(-1.0f, 0.0f, 0.0f), TVector(0.0f, 0.0f, -1.0f),
		TVector(0.0f, 1.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f));
	TMatrix4 MaxToSlayerTMInv(TVector(-1.0f, 0.0f, 0.0f), TVector(0.0f, 0.0f, 1.0f),
		TVector(0.0f, -1.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f));
	MMatrixFromRotTrans(Rot, Quat, TVector(0.0f, 0.0f, 0.0f));
	Rot = MaxToSlayerTMInv * Rot * MaxToSlayerTM;
	Quat = MQuatFromMatrix(Rot);
}
// FUNCTION: SHH 0x100857f0 _acosf
// FUNCTION: SHH 0x10085810 _atan2f
// FUNCTION: SHH 0x10085830 ?MMin@@YAMMM@Z // No reconstructed caller emits this float overload as an out-of-line COMDAT.
// FUNCTION: SHH 0x10085860 ?MMax@@YAMMM@Z // No reconstructed caller emits this float overload as an out-of-line COMDAT.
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
// FUNCTION: SHH 0x10086e80 ??0TVector4@@QAE@MMMM@Z
// FUNCTION: SHH 0x10086ec0 ??0TVector4@@QAE@ABU0@@Z // A user-defined TVector4 copy constructor would prevent the existing renderer aggregate initializers from compiling.
// FUNCTION: SHH 0x10086ef0 ??GTVector4@@QBE?AU0@XZ
// FUNCTION: SHH 0x10086f40 ?Abs@TVector4@@QBE?AU1@XZ
// FUNCTION: SHH 0x10086fe0 ??DTMatrix4@@QBE?AU0@ABU0@@Z
// FUNCTION: SHH 0x10087010 ??DTMatrix4@@QBE?AUTVector@@ABU1@@Z
// FUNCTION: SHH 0x10087040 ??0TIdentityQuat@@QAE@XZ
// FUNCTION: SHH 0x10087070 ??0TAxisAngle@@QAE@ABU0@@Z
