#ifndef RNDMATERIAL_PARTICLE_RAIN_H
#define RNDMATERIAL_PARTICLE_RAIN_H

#include "RndMaterial_Particle.h"

struct TRndMaterial_Particle_Rain : public TRndMaterial_Particle
{
	TRndMaterial_Particle_Rain();
	virtual ~TRndMaterial_Particle_Rain();
	virtual unsigned int GetVersion();
};







inline unsigned int TRndMaterial_Particle_Rain::GetVersion() { return 1; } // FUNCTION: SHH 0x110c7d50

#endif
