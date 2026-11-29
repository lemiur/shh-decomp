#ifndef RNDPARTICLEINSTATTR_H
#define RNDPARTICLEINSTATTR_H

#include "../../../Standard/StdColor.h"
#include "../../../Standard/StdMathVector.h"

struct TRndParticleInstanceAttributes
{
	TRGB m_skyAmbientColor;
	TRGB m_floorAmbientColor;
	TRGB m_overallAmbientColor;
	bool m_bOverrideLocalSunlight;
	TVector m_localLightDirection;
	TRGB m_localLightColor;
	unsigned int m_sortingGroup;
	float m_sortBias;

	TRndParticleInstanceAttributes();
};

#endif
