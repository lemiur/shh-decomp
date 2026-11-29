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
	return x < y ? x : y;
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

#endif
