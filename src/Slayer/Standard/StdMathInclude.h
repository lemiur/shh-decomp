#ifndef STDMATHINCLUDE_H
#define STDMATHINCLUDE_H







































template <class T, class U>
inline T MathMin(const T t1, const U u2)
{
	if (t1 < u2) return t1;
	else return (T)u2;
}





template <class T, class U>
inline T MathMax(const T t1, const U u2)
{
	if (t1 > u2) return t1;
	else return (T)u2;
}
// The float forms forward to MMin/MMax (StdMathTrig.h); X360 stdmathinclude.h:59-61 holds MathMax<float, float>.
inline float MMin(float x, float y);
inline float MMax(float x, float y);
template <> inline float MathMin<float, float>(const float t1, const float u2) { return MMin(t1, u2); }
template <> inline float MathMax<float, float>(const float t1, const float u2) { return MMax(t1, u2); }
#include "StdMathTrig.h"






template <class T, class U, class V>
inline T MathRange(const T tMin, const U uValue, const V vMax)
{
	return MathMin(MathMax(tMin, uValue), vMax);
}

#endif
