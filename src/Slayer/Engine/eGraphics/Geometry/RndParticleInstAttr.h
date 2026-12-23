#ifndef RNDPARTICLEINSTATTR_H
#define RNDPARTICLEINSTATTR_H

#include "../../../Standard/StdColor.h"
#include "../../../Standard/StdMathVector.h"
// Lighting and sorting overrides that apply to a whole particle instance.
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
// Starts with black ambient and sunlight, light along the (-1,-1,-1) diagonal, and default sorting (group 26).
inline TRndParticleInstanceAttributes::TRndParticleInstanceAttributes() // FUNCTION: SHH 0x107400b0
	: m_skyAmbientColor(0.0f, 0.0f, 0.0f),
	  m_floorAmbientColor(0.0f, 0.0f, 0.0f),
	  m_overallAmbientColor(0.0f, 0.0f, 0.0f),
	  m_bOverrideLocalSunlight(false),
	  m_localLightDirection(-0.57735f, -0.57735f, -0.57735f),
	  m_localLightColor(0.0f, 0.0f, 0.0f),
	  m_sortingGroup(26),
	  m_sortBias(0.0f)
{
}

#endif
