#ifndef STDMATHINCLUDE_H
#define STDMATHINCLUDE_H







































template <class T, class U>
inline T MathMin(const T t1, const U u2)
{
	if (t1 < u2) return t1;
	else return (T)u2;
}













#include "StdMathTrig.h"






#endif
