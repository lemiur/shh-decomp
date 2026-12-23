#include "RenderAPI.h"
#include "RndMaterial_Particle_RainSplash.h"











// Sets the material type to rain splashes, which selects the M_PART_RSPLSH shaders.
TRndMaterial_Particle_RainSplash::TRndMaterial_Particle_RainSplash() // FUNCTION: SHH 0x110c7db0
{
	m_type = RND_MATERIAL_PARTICLE_RAINSPLASH;
	m_name = EnumToString(m_type);
	m_shaderMode = RND_PARTICLE_SHADER_NORMAL;
}


// Nothing to release beyond what the base class frees.
TRndMaterial_Particle_RainSplash::~TRndMaterial_Particle_RainSplash() // FUNCTION: SHH 0x110c7e60
{
}




































// FUNCTION: SHH 0x110c7ed0 ??_ETRndMaterial_Particle_RainSplash@@UAEPAXI@Z
