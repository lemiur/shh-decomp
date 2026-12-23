#ifndef RNDMATERIAL_PARTICLE_NORMAL_H
#define RNDMATERIAL_PARTICLE_NORMAL_H

#include "RndMaterial_Particle.h"
// Material for flat particles that face along their own normal instead of towards the camera.
struct TRndMaterial_Particle_Normal : public TRndMaterial_Particle
{
	TRndMaterial_Particle_Normal();
	virtual ~TRndMaterial_Particle_Normal();
	virtual unsigned int GetVersion();
};






// Returns 1, the version number of this material class.
inline unsigned int TRndMaterial_Particle_Normal::GetVersion() { return 1; } // FUNCTION: SHH 0x110c6dd0

#endif
