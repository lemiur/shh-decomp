#ifndef RNDMATERIAL_PARTICLE_VELOCITY_H
#define RNDMATERIAL_PARTICLE_VELOCITY_H

#include "RndMaterial_Particle.h"

struct TRndMaterial_Particle_Velocity : public TRndMaterial_Particle
{
	TRndMaterial_Particle_Velocity();
	virtual ~TRndMaterial_Particle_Velocity();
	virtual unsigned int GetVersion();
};







inline unsigned int TRndMaterial_Particle_Velocity::GetVersion() { return 1; } // FUNCTION: SHH 0x110c8160

#endif
