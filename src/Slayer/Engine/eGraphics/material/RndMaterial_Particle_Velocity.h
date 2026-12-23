#ifndef RNDMATERIAL_PARTICLE_VELOCITY_H
#define RNDMATERIAL_PARTICLE_VELOCITY_H

#include "RndMaterial_Particle.h"
// Material for particles that are stretched along their direction of travel.
struct TRndMaterial_Particle_Velocity : public TRndMaterial_Particle
{
	TRndMaterial_Particle_Velocity();
	virtual ~TRndMaterial_Particle_Velocity();
	virtual unsigned int GetVersion();
};






// Returns 1, the version number of this material class.
inline unsigned int TRndMaterial_Particle_Velocity::GetVersion() { return 1; } // FUNCTION: SHH 0x110c8160

#endif
