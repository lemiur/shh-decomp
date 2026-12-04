#ifndef STDMATHTRIG_H
#define STDMATHTRIG_H

#include <math.h>

inline void MSinCos(const float radAngle, float* pSin, float* pCos)
{
	*pSin = sinf(radAngle);
	*pCos = cosf(radAngle);
}

inline int MMin(const int x, const int y) // FUNCTION: SHH 0x100f6d90
{
	if (x < y) return x;
	else return y;
}

inline int MMax(const int x, const int y) // FUNCTION: SHH 0x100f6db0
{
	return x > y ? x : y;
}

inline int MClamp(const int value, const int min, const int max) // FUNCTION: SHH 0x100f6dd0
{
	return MMin(MMax(value, min), max);
}

inline float MMin(float x, float y)
{
	return x < y ? x : y;
}

inline float MMax(float x, float y)
{
	return x > y ? x : y;
}

inline float MClamp(const float value, const float min, const float max)
{
	float v = value;
	return MMin(MMax(v, min), max);
}

template <class T, class U>
inline T MathMax(const T t1, const U u2)
{
	if (t1 > u2) return t1;
	else return (T)u2;
}

inline float MAbs(float value) { return value < 0.0f ? -value : value; }
inline double MAbs(double value) { return value < 0.0 ? -value : value; }
inline int MAbs(const int value)
{
	int neg = -value;
	int mask = -static_cast<int>((value & 0x80000000) >> 31);
	return (neg & mask) | (~mask & value);
}
inline float MSqrt(float value) { return sqrtf(value); }
inline float MSin(float radAngle) { return sinf(radAngle); }
inline float MCos(float radAngle) { return cosf(radAngle); }

inline bool MathIsEqual(float t1, float u2, float e3)
{
	return MAbs(t1 - u2) <= e3;
}

template <class T>
inline T MathAbs(const T t1)
{
	return t1 < 0 ? -t1 : t1;
}

bool MValidFloat(float value);

float MACos(const float value);
float MASin(const float value);
inline float MATan(const float pX, const float pY)
{
	float angle = atan2f(pY, pX);
	if (angle < 0.0f)
		return angle + (double)6.28318530717958647692f;
	else
		return angle;
}

float MathWrapFloat(float fValue, float fTotal);

inline float MathWrapRangeFloat(float fValue, float fBegin, float fEnd)
{
	return MathWrapFloat(fValue - fBegin, fEnd - fBegin) + fBegin;
}

#endif
