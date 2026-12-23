#ifndef RNDMATERIAL_PARTICLE_RAINSPLASH_H
#define RNDMATERIAL_PARTICLE_RAINSPLASH_H

#include "RndMaterial_Particle_PointSprite.h"
// Material for the splashes of rain drops; the shader places each splash on the ground below it.
struct TRndMaterial_Particle_RainSplash : public TRndMaterial_Particle_PointSprite
{
	TRndMaterial_Particle_RainSplash();
	virtual ~TRndMaterial_Particle_RainSplash();
	virtual unsigned int GetVersion();
};




// Returns 1, the version number of this material class.
inline unsigned int TRndMaterial_Particle_RainSplash::GetVersion() { return 1; } // FUNCTION: SHH 0x110c7eb0

#endif
