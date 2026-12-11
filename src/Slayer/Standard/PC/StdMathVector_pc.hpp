#ifndef STDMATHVECTOR_PC_HPP
#define STDMATHVECTOR_PC_HPP

#include "../StdMathVector.h"

// Emitted out of line at 0x1007f0b0 (StdMathMatrix.obj). Every unit sees this body through StdMathVector.h; it is
// over /Ob1's size cap for a no-argument member, so /Od callers call it and reserve its frame, as retail does.
inline float TVector::Length() const
{
	return sqrtf(x * x + y * y + z * z);
}

inline TVector& TVector::operator*=(float pMul)
{
	x *= pMul;
	y *= pMul;
	z *= pMul;
	return *this;
}

#endif
