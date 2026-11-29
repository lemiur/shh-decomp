#ifndef RNDMATERIAL_PARTICLE_RAINSPLASH_H
#define RNDMATERIAL_PARTICLE_RAINSPLASH_H

#include "RndMaterial_Particle_PointSprite.h"

struct TRndMaterial_Particle_RainSplash : public TRndMaterial_Particle_PointSprite
{
	TRndMaterial_Particle_RainSplash();
	virtual ~TRndMaterial_Particle_RainSplash();
	virtual unsigned int GetVersion();
};





inline unsigned int TRndMaterial_Particle_RainSplash::GetVersion() { return 1; } // FUNCTION: SHH 0x110c7eb0

#endif
