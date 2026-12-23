// flags: /O2 /Ob2 /Z7
#include "StdMathQuat.h"
#include "./PC/StdMathMatrix_pc.hpp"
#include "StdMathTrig.h"
#include "StdAssert.h"
static float s_quat_epsilon = 0.000001f, s_quat_one = 1.0f, s_quat_table_acos = 2046.0f, s_quat_pidiv2 = 1.57079632679489661923f, s_quat_sinscale = 254.0f / 3.14159265358979323846f, s_quat_half = 0.5f, s_quat_zero = 0.0f;
// GLOBAL: SHH 0x118e20e0
const TIdentityQuat identQuat;
static const float kTwoPi = 6.28318530717958647692f;
// VC8 folds the float literals into double constants even in the unoptimized scalar path.
#define QUAT_HALF_PI 1.57079632679489661923f
#define QUAT_PI 3.14159265358979323846f
#define QUAT_EPSILON 0.000001f
enum
{
	TABLE_LEN_ACOS = 2048,
	TABLE_LEN_SIN = 256
};
extern const int quat_nxt[3] = { 1, 2, 0 }; // GLOBAL: SHH 0x115ecaf4
float MSin(float x);
// Subtracts component by component; this is not the difference between two rotations.
inline TQuat TQuat::operator-(const TQuat& q) const
{
	return TQuat(x - q.x, y - q.y, z - q.z, w - q.w);
}


























// Scales the quaternion to length 1. A quaternion of all zeros becomes the identity.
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
















// Sets the rotation from an axis of length 1 and an angle in radians. A negative angle turns the other way, and
// whole extra turns are dropped.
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
	float s = sinf(omega);

	*this = TQuat(s * axis.x, s * axis.y, s * axis.z, cosf(omega));
}






















// Builds the rotation matrix of this quaternion, with no translation. The quaternion need not have length 1,
// but w = 1 always gives the identity, whatever x, y and z are. Vectors transformed by this matrix turn the
// opposite way from MQuatRotate() with the same quaternion.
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














// Splits the rotation into an axis of length 1 and an angle in radians, from 0 to 2 pi. The quaternion must
// have length 1. Without any rotation the axis is zero.
void TQuat::MakeAxisAngle(TAxisAngle& axisAng) const // FUNCTION: SHH 0x10087300
{
	TVector axis(x, y, z);
	axis.Normalize();
	float angle = 2.0f * MACos(w);
	axisAng.SetAxis(axis);
	axisAng.SetAngle(angle);
}







// Combines two rotations. With MQuatRotate(), the result applies q first and then this one. As a matrix from
// MakeMatrix(), it applies this one first and then q.
TQuat TQuat::operator*(const TQuat& q) const // FUNCTION: SHH 0x10087450
{
	TQuat out;
	out.w = w * q.w - x * q.x - y * q.y - z * q.z;
	out.x = q.x * w + x * q.w + q.z * y - z * q.y;
	out.y = q.y * w + y * q.w + z * q.x - q.z * x;
	out.z = q.z * w + z * q.w + q.y * x - y * q.x;
	return out; }





// Returns the inverse of q multiplied by this quaternion: the rotation that is left over between q and this
// one, so that q * (p / q) gives p again.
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



// Sets the rotation from the axes of a matrix, which must not contain scale. The translation is ignored.
void TQuat::Set(const TMatrix4& mat) // FUNCTION: SHH 0x100878c0
{
	Set(*mat.Get_Matrix3());
}



// Sets the rotation from a matrix, which must not contain scale. It is the reverse of MakeMatrix().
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









// Returns the opposite rotation, also for a quaternion whose length is not 1. All zeros stay all zeros.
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











// Returns the quaternion with its axis reversed. For a quaternion of length 1 this is the opposite rotation,
// and cheaper than MQuatInverse().
TQuat MQuatConjugate(const TQuat& q) // FUNCTION: SHH 0x10087a10
{
	TQuat conjugate;
	conjugate.x = -q.x;
	conjugate.y = -q.y;
	conjugate.z = -q.z;
	conjugate.w = q.w;
	return conjugate;
}







// Meant to return the logarithm of a quaternion of length 1: the rotation axis times half the angle in radians.
// The arguments of MATan() are swapped, so for turns of up to 180 degrees the length of the result is pi/2
// minus half the angle instead.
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





// Looks up an arc cosine in the table and interpolates between two entries. The input must be from 0 to 1: a
// negative input gives pi/2 - acos(-input), where pi - acos(-input) would be right.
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
		value = QUAT_HALF_PI - value;
	return value;
}












// Looks up a sine in the table and interpolates between two entries. The table only covers angles from 0 to pi.
inline float Tbl_Sin(const float* tbl, float input) // FUNCTION: SHH 0x10086610
{
	const float samplesPerRadian = (TABLE_LEN_SIN - 2) / QUAT_PI;
	input *= (double)samplesPerRadian;
	int lookup = (int)input;
	float fraction = input - lookup;
	lookup &= TABLE_LEN_SIN - 1;
	return (1.0 - fraction) * tbl[lookup] + fraction * tbl[lookup + 1];
}



































































































































































// The aligned frame copies the return address into [esp+4] for stack walking.
// VC8 emits that prologue with debug information (/Z7 or /Zi).
// FUNCTION: SHH 0x10087d00 // ORIGINAL-ASM: original PC inline __asm SSE/x87 slerp inside disabled if(false) (no #pragma optimize; checked C/intrinsics: __asm jump to C labels disables /O2 across the function and emits dead push ebx/ecx, rcpss, x87 fld/fsqrt/fdivrp/fstp under /arch:SSE2, and original xmm3 overwrite bug; X360 skips straight to scalar path at lines 599-605); needs owner ruling on counting ORIGINAL-ASM functions
// Blends two rotations along the shorter arc, whatever bMakeClosest says. t: 0 gives quat_p, 1 gives quat_q.
TQuat MQuatSlerp(const TQuat& quat_p, const TQuat& quat_q, float t, bool bMakeClosest)
{
	static float* pvec_neg1;
	static float tbl_acos[TABLE_LEN_ACOS];
	static float tbl_sin[TABLE_LEN_SIN];
	static bool initTables;
	if (!initTables)
	{
		static float flt_neg1[7] = { -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f }; // Four aligned lanes fit at any float alignment.
		pvec_neg1 = flt_neg1;
		while (reinterpret_cast<unsigned int>(pvec_neg1) & 15)
			++pvec_neg1;
		for (int i = 0; i < TABLE_LEN_ACOS - 1; ++i)
		{
			float f = (float)i / (TABLE_LEN_ACOS - 2);
			tbl_acos[i] = MACos(f);
		}
		tbl_acos[TABLE_LEN_ACOS - 1] = tbl_acos[TABLE_LEN_ACOS - 2];

		for (int i = 0; i < TABLE_LEN_SIN - 1; ++i)
		{
			float f = (float)i * QUAT_PI / (TABLE_LEN_SIN - 2);
			tbl_sin[i] = MSin(f);
		}
		tbl_sin[TABLE_LEN_SIN - 1] = tbl_sin[TABLE_LEN_SIN - 2];
		initTables = true;
	}

	TQuat qt;
	if (false) // R36: PC disables the SSE path with a constant test.
	{







		bool negate = false;
		float norm;

		// ORIGINAL-ASM: the SSE path saves EBX and ECX itself and normalizes with x87.
		__asm
		{
			mov eax, quat_p
			mov edx, quat_q
			movups xmm0, [eax]
			movups xmm1, [edx]

			// Equal bit patterns can be copied directly.
			push ebx
			push ecx
			mov ebx, [eax]
			sub ebx, [edx]
			mov ecx, [eax + 4]
			sub ecx, [edx + 4]
			or ebx, ecx
			mov ecx, [eax + 8]
			sub ecx, [edx + 8]
			or ebx, ecx
			mov ecx, [eax + 12]
			sub ecx, [edx + 12]
			or ebx, ecx
			jne calcDot
			pop ecx
			pop ebx
			movups qt, xmm0
			jmp done

		calcDot:
			pop ecx
			pop ebx
			movaps xmm2, xmm0
			mulps xmm2, xmm1
			movaps xmm3, xmm2
			movaps xmm4, xmm2
			movaps xmm5, xmm2
			shufps xmm2, xmm2, 0x00
			shufps xmm3, xmm3, 0x55
			shufps xmm4, xmm4, 0xaa
			shufps xmm5, xmm5, 0xff
			addps xmm2, xmm3
			addps xmm4, xmm5
			addps xmm2, xmm4
			movss xmm3, s_quat_zero
			comiss xmm2, xmm3
			jae closest
			mov eax, pvec_neg1
			movaps xmm3, [eax]
			mulps xmm1, xmm3
			mulps xmm2, xmm3

		closest:
			movss xmm4, s_quat_one
			movss xmm3, s_quat_epsilon
			movaps xmm5, xmm4
			addss xmm4, xmm2
			subss xmm5, xmm2
			comiss xmm4, xmm3
			jbe opposite
			comiss xmm5, xmm3
			jbe linear

			// Interpolate the two neighboring acos samples.
			movaps xmm3, xmm2
			movss xmm4, s_quat_zero
			comiss xmm3, xmm4
			jae lookupACos
			subss xmm4, xmm3
			movss xmm3, xmm4
			mov negate, 1
		lookupACos:
			mulss xmm3, s_quat_table_acos
			movss xmm7, s_quat_half
			subss xmm3, xmm7
			cvtss2si eax, xmm3
			cvtsi2ss xmm4, eax
			addss xmm3, xmm7
			subss xmm3, xmm4
			movss xmm4, s_quat_one
			subss xmm4, xmm3
			movss xmm5, tbl_acos[eax*4 + 4]
			mulss xmm3, xmm5
			movss xmm5, tbl_acos[eax*4]
			mulss xmm4, xmm5
			addss xmm3, xmm4
			test negate, 1
			je angleReady
			movss xmm4, s_quat_pidiv2
			subss xmm4, xmm3
			movss xmm3, xmm4

		angleReady:
			movss xmm2, xmm3
			// 1 / sin(omega)
			movss xmm4, s_quat_sinscale
			mulss xmm4, xmm3
			movss xmm7, s_quat_half
			subss xmm4, xmm7
			cvtss2si eax, xmm4
			cvtsi2ss xmm5, eax
			addss xmm4, xmm7
			subss xmm4, xmm5
			movss xmm5, s_quat_one
			subss xmm5, xmm4
			movss xmm6, tbl_sin[eax*4 + 4]
			mulss xmm4, xmm6
			movss xmm6, tbl_sin[eax*4]
			mulss xmm5, xmm6
			addss xmm4, xmm5
			rcpss xmm7, xmm4

			// sin((1 - t) * omega)
			movss xmm3, s_quat_one
			movss xmm4, t
			subss xmm3, xmm4
			mulss xmm3, xmm2
			movss xmm4, t
			mulss xmm2, xmm4
			movss xmm4, s_quat_sinscale
			mulss xmm4, xmm3
			movss xmm6, s_quat_half
			subss xmm4, xmm6
			cvtss2si eax, xmm4
			cvtsi2ss xmm5, eax
			addss xmm4, xmm6
			subss xmm4, xmm5
			movss xmm5, s_quat_one
			subss xmm5, xmm4
			movss xmm6, tbl_sin[eax*4 + 4]
			mulss xmm4, xmm6
			movss xmm6, tbl_sin[eax*4]
			mulss xmm5, xmm6
			addss xmm4, xmm5
			// sin(t * omega)
			movss xmm3, xmm2
			movss xmm2, xmm4
			movss xmm4, s_quat_sinscale
			mulss xmm4, xmm3
			movss xmm6, s_quat_half
			subss xmm4, xmm6
			cvtss2si eax, xmm4
			cvtsi2ss xmm5, eax
			addss xmm4, xmm6
			subss xmm4, xmm5
			movss xmm5, s_quat_one
			subss xmm5, xmm4
			movss xmm6, tbl_sin[eax*4 + 4]
			mulss xmm4, xmm6
			movss xmm6, tbl_sin[eax*4]
			mulss xmm5, xmm6
			addss xmm4, xmm5
			// R36: The second weight uses the angle in xmm3, overwriting the sine.
			movss xmm4, xmm3
			mulss xmm4, xmm7
			movss xmm3, xmm2
			mulss xmm3, xmm7
			jmp blend
		linear:
			movss xmm3, s_quat_one
			subss xmm3, t
			movss xmm4, t
		blend:
			shufps xmm3, xmm3, 0
			shufps xmm4, xmm4, 0
			mulps xmm0, xmm3
			mulps xmm1, xmm4
			addps xmm0, xmm1

			movaps xmm1, xmm0
			mulps xmm1, xmm1
			movaps xmm2, xmm1
			movaps xmm3, xmm1
			movaps xmm4, xmm1
			shufps xmm1, xmm1, 0x00
			shufps xmm2, xmm2, 0x55
			shufps xmm3, xmm3, 0xaa
			shufps xmm4, xmm4, 0xff
			addps xmm1, xmm2
			addps xmm1, xmm3
			addps xmm1, xmm4
			movss norm, xmm1
			mov eax, norm
			or eax, eax
			je done
			fld norm
			fsqrt
			fld1
			fdivrp st(1), st(0)
			fstp norm
			movss xmm1, norm
			shufps xmm1, xmm1, 0
			mulps xmm0, xmm1
			movups qt, xmm0
			jmp done
		}

	opposite:
		{
			qt.x = -quat_p.y;
			qt.y = quat_p.x;
			qt.z = -quat_p.w;
			qt.w = quat_p.z;
			float sclp = MSin((1.0 - t) * QUAT_HALF_PI);
			float sclq = MSin(t * QUAT_HALF_PI);
			for (int i = 0; i < 4; ++i)
				(&qt.x)[i] = sclp * (&quat_p.x)[i] + sclq * (&qt.x)[i];
		}
	done:;
	}
	else
	{
		float omega, cosom, sinom, sclp, sclq;
		int i;
		TQuat q(quat_q);
		q.MakeClosest(quat_p); // R36: The scalar path ignores bMakeClosest.
		cosom = quat_p.x * q.x + quat_p.y * q.y + quat_p.z * q.z + quat_p.w * q.w;
		if (1.0 + cosom > QUAT_EPSILON)
		{
			if (1.0 - cosom > QUAT_EPSILON)
			{
				omega = Tbl_ACos(tbl_acos, cosom);
				sinom = Tbl_Sin(tbl_sin, omega);
				float rcp = 1.0 / sinom;
				sclp = Tbl_Sin(tbl_sin, (1.0 - t) * omega) * rcp;
				sclq = Tbl_Sin(tbl_sin, t * omega) * rcp;
			}
			else
			{
				sclp = 1.0 - t;
				sclq = t;
			}
			for (i = 0; i < 4; ++i)
				qt[i] = sclp * quat_p[i] + sclq * q[i];
		}
		else
		{
			qt.x = -quat_p.y; qt.y = quat_p.x;
			qt.z = -quat_p.w; qt.w = quat_p.z;
			sclp = MSin((1.0 - t) * QUAT_HALF_PI);
			sclq = MSin(t * QUAT_HALF_PI);
			for (i = 0; i < 4; ++i)
				qt[i] = sclp * quat_p[i] + sclq * qt[i];
		}
	}
	return qt;
}




































































































































































































































































// Returns MQuatLogN() of the rotation that leads from p to q.
TQuat MQuatLnDif(const TQuat& p, const TQuat& q) // FUNCTION: SHH 0x10088730
{
	TQuat r;
	r = q / p;
	return MQuatLogN(r);
}



// Calculates the inner control point at key q for MQuatSquad(), from the keys before and after it. The wrong
// angles from MQuatLogN() go into the result.
TQuat MQuatCompA(const TQuat& qprev, const TQuat& q, const TQuat& qnext) // FUNCTION: SHH 0x10088a20
{
	TQuat qm, qp, r;

	qm = MQuatLnDif(q, qprev);
	qp = MQuatLnDif(q, qnext);

	r = TQuat(qm.x + qp.x, qm.y + qp.y, qm.z + qp.z, qm.w + qp.w) * -0.25f;
	return q * MQuatExp(r);
}


// Blends from p to q along a smooth curve (spherical cubic). a and b are the inner control points of p and q,
// as MQuatCompA() returns them; t runs from 0 to 1.
TQuat MQuatSquad(const TQuat& p, const TQuat& a, const TQuat& b, const TQuat& q, float t) // FUNCTION: SHH 0x10088d40
{
	return MQuatSlerp(MQuatSlerp(p, q, t, true), MQuatSlerp(a, b, t, true), 2.0 * (1.0 - t) * t, true);
}



// Returns p combined with a half turn about the axis, which must have length 1. MQuatSquadrev() uses it as an
// extra key for long turns.
TQuat MQuatOrthog(const TQuat& p, const TVector& axis) // FUNCTION: SHH 0x10088df0
{
	return p * TQuat(axis.x, axis.y, axis.z, 0.0f);
}
// Spline blend from p to q for a turn of more than 360 degrees about the axis; otherwise plain MQuatSquad().
TQuat MQuatSquadrev(float angle, const TVector& axis, const TQuat& p, const TQuat& a, const TQuat& b, const TQuat& q, float t) // FUNCTION: SHH 0x10088f90
{
	float omega = angle * 0.5f;
	float nrevs = 0.0f;
	TQuat r, pp, qq;
	float s, v;

	if (omega < QUAT_PI - 0.0001f)
	{
		r = MQuatSquad(p, a, b, q, t);
		return r;
	}

	while (omega > QUAT_PI - 0.0001f) { omega -= QUAT_PI; nrevs += 1.0f; }
	if (omega < 0.0f) omega = 0.0f;
	s = t * angle / QUAT_PI;

	if (s < 1.0f)
	{
		pp = MQuatOrthog(p, axis);
		r = MQuatSquad(p, a, pp, pp, s);
	}
	else
	{
		v = s + 1.0f - 2.0f * (nrevs + omega / QUAT_PI);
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
// Converts an axis of length 1 and an angle in radians to a quaternion.
TQuat MQuatFromAxisAng(const TAxisAngle& aa) // FUNCTION: SHH 0x10086700
{
	float halfAngle = aa.w * 0.5f;
	float scale = sinf(halfAngle);
	return TQuat(aa.x * scale, aa.y * scale, aa.z * scale, cosf(halfAngle));
}




// Converts a quaternion to a rotation axis and an angle in radians, from 0 to 2 pi. The input is normalized
// first. If there is no visible rotation, the axis is zero.
TAxisAngle MAxisAngFromQuat(const TQuat& q) // FUNCTION: SHH 0x100896d0
{
	TQuat qn(q);
	TAxisAngle axisAngle;

	qn.Normalize();

	if (qn[3] <= -1.0f) qn[3] = -1.0f;
	if (qn[3] >= 1.0f) qn[3] = 1.0f;

	float omega = MACos(qn[3]);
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



// Returns the axis and angle of the rotation that is left over between p and q.
TAxisAngle MAxisAngFromQuatToQuat(const TQuat& p, const TQuat& q) // FUNCTION: SHH 0x10089980
{
	return MAxisAngFromQuat(q / p);
}

// Returns the rotation of a matrix that contains no scale.
TQuat MQuatFromMatrix(const TMatrix4& mat) // FUNCTION: SHH 0x10089c60
{
	TQuat q;
	q.Set(mat);
	return q;
}



// Returns the rotation matrix of a quaternion, without translation.
TMatrix4 MMatrixFromQuat(const TQuat& q) // FUNCTION: SHH 0x10089c80
{
	TMatrix4 mat;
	q.MakeMatrix(mat);
	return mat;
}
// Returns the rotation of a 3x3 matrix that contains no scale.
TQuat MQuatFromMatrix3(const TMatrix3& mat) // FUNCTION: SHH 0x10089ca0
{
	TMatrix4 mat4;
	mat4.rx = mat.rx;
	mat4.ry = mat.ry;
	mat4.rz = mat.rz;
	// RULE-EXCEPTION: R36, retail leaves translation unset because quaternion conversion reads the basis only.
	return MQuatFromMatrix(TMatrix4(mat4));
}
// Returns the matrix of the opposite rotation. The quaternion need not have length 1.
TMatrix4 MMatrixFromQuatConjugate(const TQuat& q) // FUNCTION: SHH 0x10089dd0
{
	return MMatrixFromQuat(TQuat(-q.x, -q.y, -q.z, q.w));
}
// Returns the 3x3 rotation matrix of a quaternion.
TMatrix3 MMatrix3FromQuat(const TQuat& q) // FUNCTION: SHH 0x10086780
{
	TMatrix4 tmp;
	q.MakeMatrix(tmp);
	TMatrix3 res;
	res.rx = tmp.rx;
	res.ry = tmp.ry;
	res.rz = tmp.rz;
	return res;
}









// Returns the matrix of a rotation about an axis of length 1, by an angle in radians, without translation.
TMatrix4 MMatrixFromAxisAng(float ang, const TVector& axis) // FUNCTION: SHH 0x10089e40
{
	TQuat q = MQuatFromAxisAng(ang, axis);
	return MMatrixFromQuat(q);
}
// Builds the matrix that rotates by q and then moves by r.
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

// Puts a rotation and a translation in front of the transform in out: the result rotates by q, moves by r, and
// then applies the old value of out.
void MMatrixFromRotTransMultiply(TMatrix4& out, const TQuat& q, const TVector& r) // FUNCTION: SHH 0x10089e90
{
	TMatrix4 in(out), tmp;
	MMatrixFromRotTrans(tmp, q, r);
	Matrix4Mul(&out, &tmp, &in);
}

// Meant to scale the angle of q, but unless scale is 1 the result is wrong: x, y, z use 1 - cos, not sin.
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


















// Returns true if no component is infinite or not a number.
bool MQuatValid(TQuat& q) // FUNCTION: SHH 0x10086d70
{
	if (!MValidFloat(q.x) || !MValidFloat(q.y) || !MValidFloat(q.z) || !MValidFloat(q.w))
		return false;
	return true;
}

// Returns the largest difference between matching components. q and -q count as different, although they are
// the same rotation.
float MQuatError(TQuat& q1, TQuat& q2) // FUNCTION: SHH 0x10089f80
{
	float worstError = 0.0f;
	TVector4 diff(q1.x - q2.x, q1.y - q2.y, q1.z - q2.z, q1.w - q2.w);
	diff = diff.Abs();
	if (diff.x > worstError)
		worstError = diff.x;
	if (diff.y > worstError)
		worstError = diff.y;
	if (diff.z > worstError)
		worstError = diff.z;
	if (diff.w > worstError)
		worstError = diff.w;
	return worstError;
}
void MVectMAXToSlayer(TVector& Vect) // FUNCTION: SHH 0x1008a0e0
{
	TMatrix4 MaxToSlayerTM(TVector(-1.0f, 0.0f, 0.0f), TVector(0.0f, 0.0f, -1.0f),
		TVector(0.0f, 1.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f));
	Vect = MaxToSlayerTM * Vect;
}
// Converts a rotation from the axes of 3ds Max, where Z points up, to those of the engine, where Y does.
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
