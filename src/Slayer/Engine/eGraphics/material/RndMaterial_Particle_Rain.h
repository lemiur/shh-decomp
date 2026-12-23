#ifndef RNDMATERIAL_PARTICLE_RAIN_H
#define RNDMATERIAL_PARTICLE_RAIN_H

#include "RndMaterial_Particle.h"
// Material for rain streaks; drops that are under cover are hidden by the shader.
struct TRndMaterial_Particle_Rain : public TRndMaterial_Particle
{
	TRndMaterial_Particle_Rain();
	virtual ~TRndMaterial_Particle_Rain();
	virtual unsigned int GetVersion();
};






// Returns 1, the version number of this material class.
inline unsigned int TRndMaterial_Particle_Rain::GetVersion() { return 1; } // FUNCTION: SHH 0x110c7d50

#endif
