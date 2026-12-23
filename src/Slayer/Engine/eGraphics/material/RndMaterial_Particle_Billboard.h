#ifndef RNDMATERIAL_PARTICLE_BILLBOARD_H
#define RNDMATERIAL_PARTICLE_BILLBOARD_H

#include "RndMaterial_Particle.h"
// Material for particles drawn as flat quads that always face the camera.
struct TRndMaterial_Particle_Billboard : public TRndMaterial_Particle
{
	TRndMaterial_Particle_Billboard();
	virtual ~TRndMaterial_Particle_Billboard();
	virtual unsigned int GetVersion();
};






// Returns 1, the version number of this material class.
inline unsigned int TRndMaterial_Particle_Billboard::GetVersion() { return 1; } // FUNCTION: SHH 0x110c6c80

#endif
