#ifndef STDMATHVECTOR_PC_HPP
#define STDMATHVECTOR_PC_HPP

#include "../StdMathVector.h"

// Emitted out of line at 0x1007f0b0 (StdMathMatrix.obj). Only the Standard math units see this body; the game
// code sees the declaration and calls it.
inline float TVector::Length() const
{
	return (float)sqrt(LengthSquared());
}

#endif
