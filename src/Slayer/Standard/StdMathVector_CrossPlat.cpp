// StdMathVector_CrossPlat.cpp -- integer vector length and normalization.

#include "StdMathVector.h"
#include <exception>














// Returns a normalized copy. See Normalize() for how little survives in whole numbers.
TVector2Int TVector2Int::Normal() const // FUNCTION: SHH 0x10c91710
{
	TVector2Int v(*this);
	v.Normalize();
	return v;
}
// Returns the old length and normalizes in whole numbers: each part becomes -1, 0 or 1, mostly 0.
float TVector2Int::Normalize() // FUNCTION: SHH 0x10c91750
{
	float length = sqrtf(static_cast<float>(x) * x + static_cast<float>(y) * y);
	if (length == 0.0f)
	{
		return 0.0f;
	}

	float inverseLength = 1.0f / length;
	x = static_cast<int>(static_cast<float>(x) * inverseLength);
	y = static_cast<int>(static_cast<float>(y) * inverseLength);
	return length;
}
// Returns the length of the vector as a float.
float TVector2Int::Length() const // FUNCTION: SHH 0x10c91830
{
	return sqrt(static_cast<float>(x) * x + static_cast<float>(y) * y);
}
// Returns a normalized copy of the vector, in whole numbers; see TVector2Int::Normalize().
TVector2Int Normal(const TVector2Int& source) // FUNCTION: SHH 0x10c91890
{
	TVector2Int v(source);
	v.Normalize();
	return v;
}
