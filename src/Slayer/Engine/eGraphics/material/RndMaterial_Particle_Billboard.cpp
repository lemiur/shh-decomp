#include "RenderAPI.h"
#include "RndMaterial_Particle_Billboard.h"











// Sets the material type to billboard particles, which selects the M_PART_B shaders.
TRndMaterial_Particle_Billboard::TRndMaterial_Particle_Billboard() // FUNCTION: SHH 0x110c6b90
{
	m_type = RND_MATERIAL_PARTICLE_BILLBOARD;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);

}


// Nothing to release beyond what the base class frees.
TRndMaterial_Particle_Billboard::~TRndMaterial_Particle_Billboard() // FUNCTION: SHH 0x110c6c30
{
}



































// FUNCTION: SHH 0x110c6ca0 ??_ETRndMaterial_Particle_Billboard@@UAEPAXI@Z
