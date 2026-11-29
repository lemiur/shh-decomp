// flags: /Oi
#include <stdlib.h>
#include "StdAssert.h"
#include "StdRandom.h"
#include "StdMathVector.h"
#include "StdMathTrig.h"
void TRandom::Seed(unsigned int seed) // FUNCTION: SHH 0x10c967e0
{
	srand(seed);
}
float TRandom::Rand(float max) // FUNCTION: SHH 0x10c96800
{
	return (rand() & RAND_MAX) * max * (1.0f / RAND_MAX);
}
float TRandom::RandUnit() // FUNCTION: SHH 0x10c96830
{
	return (rand() & RAND_MAX) * (2.0f / RAND_MAX) - 1.0f;
}
int TRandom::RandInt(int max) // FUNCTION: SHH 0x10c96860
{
	if (max <= 0)
		return 0;
	return rand() % max;
}
float TRandom::RandInRange(float min, float max) // FUNCTION: SHH 0x10c96880
{
	if (min == max)
		return min;
	if (min > max)
	{
		float temp = min;
		min = max;
		max = temp;
	}
	return (rand() & RAND_MAX) * (1.0f / RAND_MAX) * (max - min) + min;
}
float TRandom::RandPlusMinus(float baseline, float percent) // FUNCTION: SHH 0x10c96900
{
	ASSERT(percent >=0 || percent <= 1.f);
	// RULE-EXCEPTION: R36, retail uses || and accepts every finite percentage.
	return ((float)((rand() & RAND_MAX) * (2.0f / RAND_MAX) - 1.0f)) * percent * baseline + baseline;
}

TVector TRandom::RandInRange(const TVector& min, const TVector& max) // FUNCTION: SHH 0x10c96990
{
	return TVector(RandInRange(min.x, max.x), RandInRange(min.y, max.y), RandInRange(min.z, max.z));
}

TVector2 TRandom::RandNormal2() // FUNCTION: SHH 0x10c96a20
{
	for (;;)
	{
		TVector2 value(Rand(1.0f) * 2.0f - 1.0f, Rand(1.0f) * 2.0f - 1.0f);
		float valueLengthSquared = value.LengthSquared();
		if (valueLengthSquared <= 1.0f && valueLengthSquared != 0.0f)
		{
			return Normal(value);
		}
	}
}

TVector TRandom::RandNormal() // FUNCTION: SHH 0x10c96ae0
{
	for (;;)
	{
		TVector value(Rand(1.0f) * 2.0f - 1.0f, Rand(1.0f) * 2.0f - 1.0f, Rand(1.0f) * 2.0f - 1.0f);
		float valueLengthSquared = value.LengthSquared();
		if (valueLengthSquared <= 1.0f && valueLengthSquared != 0.0f)
		{
			return value.Normal();
		}
	}
}

TVector2 TRandom::RandInUnitCircle() // FUNCTION: SHH 0x10c96bb0
{
	for (;;)
	{
		TVector2 value(Rand(1.0f) * 2.0f - 1.0f, Rand(1.0f) * 2.0f - 1.0f);
		if (value.LengthSquared() <= 1.0f)
		{
			return value;
		}
	}
}

TVector TRandom::RandInUnitSphere() // FUNCTION: SHH 0x10c96c60
{
	static TVector vOut;
	static float theta, z, r, _sinT, _cosT;

	theta = Rand(6.283185307179586f);
	z = RandUnit();

	r = sqrtf(1.0f - z * z);
	MSinCos(theta, &_sinT, &_cosT);
	vOut.Set(r * _cosT, r * _sinT, z);
	return vOut;
}
