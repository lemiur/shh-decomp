#ifndef STDRANDOM_H
#define STDRANDOM_H
#include <exception>
struct TVector;
struct TVector2;

struct TRandom
{
	static void Seed(unsigned int seed);
	static float Rand(float max);
	static float RandUnit();
	static int RandInt(int max);
	static float RandInRange(float min, float max);
	static TVector RandInRange(const TVector& min, const TVector& max);
	static float RandPlusMinus(float baseline, float percent);
	static TVector2 RandNormal2();
	static TVector RandNormal();
	static TVector2 RandInUnitCircle();
	static TVector RandInUnitSphere();
};

#endif
