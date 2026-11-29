#ifndef RNDWEATHERMGR_H
#define RNDWEATHERMGR_H

#include "../../../Standard/StdMathVector.h"
#include <stdlib.h>

// The weather manager's random helpers do not depend on its instance state.
struct TRndWeatherManager
{
	static float RandInRange(float min, float max);
	static TVector2 RandInUnitCircle();
};

inline TVector2 TRndWeatherManager::RandInUnitCircle() // FUNCTION: SHH 0x1118ba00
{
	TVector2 ret;
	for (;;)
	{
		const float verticalNoise = float(rand() & RAND_MAX) * double(2.0f / RAND_MAX) - 1.0;
		{
			const float x = float(float(rand() & RAND_MAX) * double(2.0f / RAND_MAX) - 1.0) * 2.0 - 1.0;
			ret.x = x;
		}
		ret.y = verticalNoise * 2.0 - 1.0;
		if (ret.LengthSquared() <= 1.0)
			return ret;
	}
}

#endif
