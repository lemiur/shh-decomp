#ifndef STDMATHVECTOR_PC_HPP
#define STDMATHVECTOR_PC_HPP

#include "../StdMathVector.h"

// Emitted out of line at 0x1007f0b0 (StdMathMatrix.obj). Every unit sees this body through StdMathVector.h; it is
// over /Ob1's size cap for a no-argument member, so /Od callers call it and reserve its frame, as retail does.
inline float TVector::Length() const
{
	return (MSqrt(x * x + y * y + z * z)); // the parentheses reach VC8's IL: /O2 callers (Matrix3InverseAffineScale) allocate registers differently without them
}

inline TVector& TVector::operator*=(float pMul)
{
	x *= pMul;
	y *= pMul;
	z *= pMul;
	return *this;
}

inline bool TVector::Compare(const TVector& v, float fEpsilon) const
{
	return MathIsEqual(x, v.x, fEpsilon) && MathIsEqual(y, v.y, fEpsilon) && MathIsEqual(z, v.z, fEpsilon);
}

#endif
