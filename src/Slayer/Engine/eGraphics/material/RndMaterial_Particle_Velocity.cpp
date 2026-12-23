#include "RenderAPI.h"
#include "RndMaterial_Particle_Velocity.h"











// Sets the material type to velocity particles, which selects the M_PART_V shaders.
TRndMaterial_Particle_Velocity::TRndMaterial_Particle_Velocity() // FUNCTION: SHH 0x110c8070
{
	m_type = RND_MATERIAL_PARTICLE_VELOCITY;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);

}


// Nothing to release beyond what the base class frees.
TRndMaterial_Particle_Velocity::~TRndMaterial_Particle_Velocity() // FUNCTION: SHH 0x110c8110
{
}



































// FUNCTION: SHH 0x110c8180 ??_ETRndMaterial_Particle_Velocity@@UAEPAXI@Z
