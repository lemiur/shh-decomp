#ifndef STDMATHTRIG_H
#define STDMATHTRIG_H

#include <math.h>
#include "StdMathInclude.h"






// Returns the smaller of two integers.
inline int MMin(const int x, const int y) // FUNCTION: SHH 0x100f6d90
{
	if (x < y) return x;
	else return y;
}
// Returns the larger of two integers.
inline int MMax(const int x, const int y) // FUNCTION: SHH 0x100f6db0
{
	if (x > y) return x;
	else return y;
}
// Limits an integer to the range from min to max.
inline int MClamp(const int value, const int min, const int max) // FUNCTION: SHH 0x100f6dd0
{
	return MMin(MMax(value, min), max);
}

// X360 stdmathtrig.h:106-150 (MMin/MMax/MClamp of unsigned char, emitted in AIAStarNavMeshFace.obj there).
inline unsigned char MMin(const unsigned char x, const unsigned char y)
{
	if (x < y) return x;
	else return y;
}
// Returns the larger of two bytes.
inline unsigned char MMax(const unsigned char x, const unsigned char y)
{
	if (x > y) return x;
	else return y;
}
// Limits a byte to the range from min to max.
inline unsigned char MClamp(const unsigned char value, const unsigned char min, const unsigned char max)
{
	return MMin(MMax(value, min), max);
}
// Returns the smaller of two floats.
inline float MMin(float x, float y)
{
	if (x < y) return x;
	else return y;
}
inline float MMax(float x, float y)
{
	if (x > y) return x;
	else return y;
}
// Limits a float to the range from min to max.
inline float MClamp(const float value, const float min, const float max)
{
	return MMin(MMax(value, min), max);
}
// Returns the value without its sign.
inline float MAbs(float value) { return value < 0.0f ? -value : value; }
inline double MAbs(double value) { return value < 0.0 ? -value : value; }
inline int MAbs(const int value)
{
	int valNegated = -value;
	int negMask = -static_cast<int>((value & 0x80000000) >> 31);
	return (valNegated & negMask) | (~negMask & value);
}
inline short MAbs(const short value)
{
	short valNegated = -value;
	short negMask = -(short)((value & 0x8000) >> 15);
	return (valNegated & negMask) | (value & ~negMask);
}
inline float MSqrt(float value) { return sqrtf(value); }
inline float MSqr(float value) { return value * value; }
inline float MSin(float radAngle) { return sinf(radAngle); }
inline float MCos(float radAngle) { return cosf(radAngle); }
inline void MSinCos(const float radAngle, float* pSin, float* pCos)
{
	*pSin = MSin(radAngle);
	*pCos = MCos(radAngle);
}
// Returns true if the two values differ by at most e3.
inline bool MathIsEqual(float t1, float u2, float e3)
{
	return MAbs(t1 - u2) <= e3;
}
// Returns the value without its sign, for any numeric type.
template <class T>
inline T MathAbs(const T t1)
{
	return t1 < 0 ? -t1 : t1;
}

bool MValidFloat(float value);
// Returns the arc cosine in radians. Input just outside -1..1 is limited to that range first.
inline float MACos(const float value)
{
	return acosf(MClamp(value, -1.0f, 1.0f));
}
inline float MASin(const float value)
{
	return asinf(MClamp(value, -1.0f, 1.0f));
}
inline float MATan(const float pX, const float pY)
{
	float angle = atan2f(pY, pX);
	if (angle < 0.0f)
		return angle + (double)6.28318530717958647692f;
	else
		return angle;
}
inline int MathWrap(int nValue, int nTotal) { return nValue % nTotal + (nValue < 0 ? nTotal : 0); }
inline float MathWrapFloat(float fValue, float fTotal) { return fmodf(fValue, fTotal) + (fValue < 0.0f ? fTotal : 0.0f); } // FUNCTION: SHH 0x10261180
// Wraps a value into the range from fBegin to fEnd, as for an angle that has passed a full turn.
inline float MathWrapRangeFloat(float fValue, float fBegin, float fEnd)
{
	return MathWrapFloat(fValue - fBegin, fEnd - fBegin) + fBegin;
}
// Rounds down to an integer, also for negative values.
inline int Floor(const float value)
{
	int r = (int)value;
	if (r > value)
		return r - 1;
	return r;
}
// Rounds up to an integer, also for negative values.
inline int Ceil(const float value)
{
	int r = (int)value;
	if (r < value)
		return r + 1;
	return r;
}













































































// Returns false if the value is infinite or not a number.
inline bool MValidFloat(const float value) // FUNCTION: SHH 0x100858f0
{




	bool isValid = true;



	typedef union { float f; unsigned int i; } TFloatInt;
	TFloatInt fi;
	fi.f = value;

	if ((fi.i & 0x7fff0000) == 0x7fff0000)

		isValid = false;

	else

	switch (fi.i)
	{
	case 0x7f800000: // Positive infinity.
	case 0xff800000: // Negative infinity.
	case 0x7fc00000: // Positive quiet NaN.
	case 0xffc00000: // Negative quiet NaN.
		isValid = false;
		break;
	default:




		if (value != value) isValid = false;
	}



	if (isValid)
		return true;

	unsigned int sign = fi.i >> 31;
	unsigned int exponent = (fi.i >> 23) & 0xff;
	unsigned int mantissa = fi.i & 0x7fffff;
	// The X360 debug build reports an invalid float with these; the PC build has no report.

	return false;
}
// Rounds down to an integer; the same as Floor().
inline int MFloor(float f)
{
	return Floor(f);
}
// Rounds up to an integer; the same as Ceil().
inline int MCeiling(float f)
{
	return Ceil(f);
}

#endif
