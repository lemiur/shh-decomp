#include "RenderAPI.h"
#include "RndMaterial_Particle_Rain.h"











// Sets the material type to falling rain, which selects the M_PART_RAIN shaders.
TRndMaterial_Particle_Rain::TRndMaterial_Particle_Rain() // FUNCTION: SHH 0x110c7c60
{
	m_type = RND_MATERIAL_PARTICLE_RAIN;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);

}


// Nothing to release beyond what the base class frees.
TRndMaterial_Particle_Rain::~TRndMaterial_Particle_Rain() // FUNCTION: SHH 0x110c7d00
{
}



































// FUNCTION: SHH 0x110c7d70 ??_GTRndMaterial_Particle_Rain@@UAEPAXI@Z
