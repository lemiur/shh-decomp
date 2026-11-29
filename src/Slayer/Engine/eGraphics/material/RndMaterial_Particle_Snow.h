#ifndef RNDMATERIAL_PARTICLE_SNOW_H
#define RNDMATERIAL_PARTICLE_SNOW_H

#include "RndMaterial_Particle_PointSprite.h"

struct TRndMaterial_Particle_Snow : public TRndMaterial_Particle_PointSprite
{
	TRndMaterial_Particle_Snow();
	virtual ~TRndMaterial_Particle_Snow();
	virtual unsigned int GetVersion();
};





inline unsigned int TRndMaterial_Particle_Snow::GetVersion() { return 1; } // FUNCTION: SHH 0x110c8010

#endif
