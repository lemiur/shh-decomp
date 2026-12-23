#include "RenderAPI.h"
#include "RndMaterial_Particle_Normal.h"










// Sets the material type to normal-oriented particles, which selects the M_PART_N shaders.
TRndMaterial_Particle_Normal::TRndMaterial_Particle_Normal() // FUNCTION: SHH 0x110c6ce0
{
	m_type = RND_MATERIAL_PARTICLE_NORMAL;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);

}

// Nothing to release beyond what the base class frees.
TRndMaterial_Particle_Normal::~TRndMaterial_Particle_Normal() // FUNCTION: SHH 0x110c6d80
{
}





































// FUNCTION: SHH 0x110c6df0 ??_GTRndMaterial_Particle_Normal@@UAEPAXI@Z
