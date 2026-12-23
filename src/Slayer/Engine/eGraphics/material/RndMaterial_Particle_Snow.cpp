#include "RenderAPI.h"
#include "RndMaterial_Particle_Snow.h"











// Sets the material type to snow, which selects the M_PART_SNOW shaders.
TRndMaterial_Particle_Snow::TRndMaterial_Particle_Snow() // FUNCTION: SHH 0x110c7f10
{
	m_type = RND_MATERIAL_PARTICLE_SNOW;
	m_name = EnumToString(m_type);
	m_shaderMode = RND_PARTICLE_SHADER_NORMAL;
}


// Nothing to release beyond what the base class frees.
TRndMaterial_Particle_Snow::~TRndMaterial_Particle_Snow() // FUNCTION: SHH 0x110c7fc0
{
}




































// FUNCTION: SHH 0x110c8030 ??_GTRndMaterial_Particle_Snow@@UAEPAXI@Z
