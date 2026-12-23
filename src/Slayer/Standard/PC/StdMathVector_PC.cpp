// StdMathVector_PC.cpp -- PC vector length, normalization and interpolation.
// path: Slayer\Standard\pc\StdMathVector_PC.cpp

#include "../StdMathVector.h"
#include "../StdAssert.h"
#include <exception>
typedef unsigned long Ulong;

const TVector g_vX(1.0f, 0.0f, 0.0f);
const TVector g_vY(0.0f, 1.0f, 0.0f);
const TVector g_vZ(0.0f, 0.0f, 1.0f);
const TVector g_vZero(0.0f, 0.0f, 0.0f);
const TVector TVector::UNITX(1.0f, 0.0f, 0.0f);
const TVector TVector::UNITY(0.0f, 1.0f, 0.0f);
const TVector TVector::UNITZ(0.0f, 0.0f, 1.0f);
const TVector TVector::NEG_UNITX(-1.0f, 0.0f, 0.0f);
const TVector TVector::NEG_UNITY(0.0f, -1.0f, 0.0f);
const TVector TVector::NEG_UNITZ(0.0f, 0.0f, -1.0f);
const TVector TVector::ZERO(0.0f, 0.0f, 0.0f);





TVector2 TVector2::Normal() const { TVector2 v(*this); v.Normalize(); return v; } // FUNCTION: SHH 0x10091db0
float TVector2::Normalize() { float length = sqrtf(x * x + y * y); if (length == 0.0f) return 0.0f; float inverseLength = 1.0f / length; x *= inverseLength; y *= inverseLength; return length; } // FUNCTION: SHH 0x10091e00
float TVector2::Length() const { return sqrt(x * x + y * y); } // FUNCTION: SHH 0x10091ec0
















TVectorP TVectorP::Normal() const // FUNCTION: SHH 0x10091f10
{

	TVectorP v(*this);
	v.Normalize(); return v;
}


float TVectorP::Normalize() // FUNCTION: SHH 0x10091f80
{

	float length = x * x + y * y + z * z;
	if (length == 0.0f)
	{
		return 0.0f;
	}
	length = sqrtf(length);
	float inverseLength = 1.0f / length;
	x *= inverseLength; y *= inverseLength; z *= inverseLength; return length;
}


float TVectorP::Length() const // FUNCTION: SHH 0x10092080
{
	return sqrt(x * x + y * y + z * z);
}


void TVectorP::FastNormalize() // FUNCTION: SHH 0x100920f0
{

	ASSERTMSG(((Ulong)(this) & 0xF) == 0, TErrorString("Address 0x%08X not 16-byte aligned!", this));
	Normalize();
}









TVector4P TVector4P::Normal() const // FUNCTION: SHH 0x10092190
{

	TVector4P v(*this);
	v.Normalize(); return v;
}


float TVector4P::Normalize() // FUNCTION: SHH 0x10092220
{

	float length = sqrtf(x * x + y * y + z * z + w * w);
	if (length == 0.0f)
		return 0.0f;
	float inverseLength = 1.0f / length;
	x *= inverseLength;
	y *= inverseLength;
	z *= inverseLength;
	w *= inverseLength; return length;
}


float TVector4P::Length() const // FUNCTION: SHH 0x10092350
{
	return sqrt(x * x + y * y + z * z + w * w);
}




void MVectorLerp(TVector& outvec, const TVector& a, const TVector& b, float t) // FUNCTION: SHH 0x100923d0
{
	float s = 1.0f - t;
	outvec.x = a.x * s + b.x * t;
	outvec.y = a.y * s + b.y * t;
	outvec.z = a.z * s + b.z * t;
}











void TVector::RotateAroundVector(const TVector& u, float angleInRadians) // FUNCTION: SHH 0x10092490
{








	TVector u_temp; u_temp = u;
	TVector v_temp; v_temp = *this;
	float length = Length();
	u_temp.Normalize();
	v_temp.Normalize();
	TVector uv_cross; uv_cross = u_temp % v_temp;
	float dot = u_temp ^ v_temp;
	float sine = sin(angleInRadians);
	float cosine = cos(angleInRadians);
	u_temp *= (1.0 - cosine) * dot;
	v_temp *= cosine;
	uv_cross *= sine;
	v_temp += u_temp; v_temp += uv_cross;
	v_temp.Normalize(); v_temp *= length; *this = v_temp;
}


TVector2 Normal(const TVector2& source) // FUNCTION: SHH 0x10092620
{

	TVector2 v(source);
	v.Normalize(); return v;
}
