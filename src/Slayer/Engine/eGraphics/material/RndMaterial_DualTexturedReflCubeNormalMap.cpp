#include "RndMaterial_DualTexturedReflCubeNormalMap.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"


















TRndMaterial_DualTexturedReflCubeNormalMap::TRndMaterial_DualTexturedReflCubeNormalMap() // FUNCTION: SHH 0x11092600
{
	m_type = RND_MATERIAL_DUALTEXTUREDREFLCUBENORMALMAP;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_parallaxScale = 1.0f;
	m_bUseDynamicCubemaps = false;
}





TRndMaterial_DualTexturedReflCubeNormalMap::~TRndMaterial_DualTexturedReflCubeNormalMap() // FUNCTION: SHH 0x11092770
{
}




void TRndMaterial_DualTexturedReflCubeNormalMap::LoadShaders() // FUNCTION: SHH 0x11092790
{
	LoadMaterialShaders("M_DTRCNM");
}




void TRndMaterial_DualTexturedReflCubeNormalMap::UnloadShaders() // FUNCTION: SHH 0x11093340
{
	UnloadMaterialShaders();
}



void TRndMaterial_DualTexturedReflCubeNormalMap::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x11093540
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	void* pParameterBlock = LoadParameterBlockFromArchive(archive);
	const float* pData = static_cast<const float*>(pParameterBlock);

	m_diffuseMultiplier = TRndColorConvert(pData);
	m_diffuseMultiplier.a = 1.0f;
	pData += 4;
	m_specularMultiplier = TRndColorConvert(pData);
	m_specularMultiplier.a = 1.0f;
	pData += 4;
	m_cubeMultiplier = *reinterpret_cast<const TRndColor*>(pData);
	pData += 4;
	m_normalMapScale = *pData++;
	m_parallaxScale = *pData++;
	m_specularPower = *pData++;

	if (m_classVersion > 1)
		m_bUseDynamicCubemaps = *reinterpret_cast<const bool*>(pData);

	delete[] static_cast<char*>(pParameterBlock);
}





































































void TRndMaterial_DualTexturedReflCubeNormalMap::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11093bb0
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_DualTexturedReflCubeNormalMap::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11093bd0
{
}

// STUB: SHH 0x11093730 ?Enable@TRndMaterial_DualTexturedReflCubeNormalMap@@UAEXXZ // EnableCommon and the inline state setters need their retail public declarations.
// STUB: SHH 0x11093be0 ?Render@TRndMaterial_DualTexturedReflCubeNormalMap@@UAEXPAUTRndRenderable@@@Z // Cubemap binding needs the retail public declarations and inline resource getter.
// FUNCTION: SHH 0x11094490 ??_GTRndMaterial_DualTexturedReflCubeNormalMap@@UAEPAXI@Z
// STUB: SHH 0x110944d0 ?SetTextureCube@TRndMaterial@@SAXIPAUTRndTexture@@W4TRndUVAddressType@@11@Z // RndMaterial.h needs the retail public declaration and typed cube sampler state.
// STUB: SHH 0x11094700 ?SetTextureDynamicCubemap@TRndMaterial@@SAXIPAUTRndRenderable@@@Z // RndMaterial.h needs the retail public declaration and typed reflection-plane access.
// STUB: SHH 0x110948e0 ?ProcessVisualHints@TRndMaterial_DualTexturedReflCubeNormalMap@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // The shared DX9 dispatch needs typed light, tint, and texture hint payloads and state setters.
// FUNCTION: SHH 0x110927b0 static LoadMaterialShaders
// FUNCTION: SHH 0x11093350 static UnloadMaterialShaders
// STUB: SHH 0x11093da0 static SetMaterialShaders // Cubemap binding needs the retail public declarations and inline resource getter.
