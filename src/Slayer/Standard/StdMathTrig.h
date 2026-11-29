#ifndef STDMATHTRIG_H
#define STDMATHTRIG_H

#include <math.h>

inline void MSinCos(const float radAngle, float* pSin, float* pCos)
{
	*pSin = sinf(radAngle);
	*pCos = cosf(radAngle);
}

#endif
