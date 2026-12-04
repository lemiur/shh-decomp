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


#include "StdMathTrig.h"






template <class T, class U, class V>
inline T MathRange(const T tMin, const U uValue, const V vMax)
{
	return MathMin(MathMax(tMin, uValue), vMax);
}

#endif
