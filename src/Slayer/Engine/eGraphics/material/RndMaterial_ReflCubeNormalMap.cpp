#include "RndMaterial_ReflCubeNormalMap.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"




















TRndMaterial_ReflCubeNormalMap::TRndMaterial_ReflCubeNormalMap() // FUNCTION: SHH 0x110c81c0
{
	m_type = RND_MATERIAL_REFLCUBENORMALMAP;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_parallaxScale = 1.0f;
	m_bUseDynamicCubemaps = false;
}






TRndMaterial_ReflCubeNormalMap::~TRndMaterial_ReflCubeNormalMap() // FUNCTION: SHH 0x110c8330
{
}




void TRndMaterial_ReflCubeNormalMap::LoadShaders() // FUNCTION: SHH 0x110c8350
{
	LoadMaterialShaders("M_RCNM");
}




void TRndMaterial_ReflCubeNormalMap::UnloadShaders() // FUNCTION: SHH 0x110c8f00
{
	UnloadMaterialShaders();
}



void TRndMaterial_ReflCubeNormalMap::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110c9100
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
	m_cubeMultiplier = TRndColorConvert(pData);
	pData += 4;
	m_normalMapScale = *pData++;
	m_parallaxScale = *pData++;
	m_specularPower = *pData++;

	if (m_classVersion > 1)
		m_bUseDynamicCubemaps = *reinterpret_cast<const bool*>(pData);

	delete[] static_cast<char*>(pParameterBlock);
}

































































void TRndMaterial_ReflCubeNormalMap::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110c9740
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_ReflCubeNormalMap::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110c9760
{
}

// STUB: SHH 0x110c9330 ?Enable@TRndMaterial_ReflCubeNormalMap@@UAEXXZ // EnableCommon and the inline state setters need their retail public declarations.
// STUB: SHH 0x110c9770 ?Render@TRndMaterial_ReflCubeNormalMap@@UAEXPAUTRndRenderable@@@Z // Cubemap binding needs the retail public declarations and inline resource getter.
// FUNCTION: SHH 0x110ca010 ??_GTRndMaterial_ReflCubeNormalMap@@UAEPAXI@Z
// STUB: SHH 0x110ca050 ?ProcessVisualHints@TRndMaterial_ReflCubeNormalMap@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // The shared DX9 dispatch needs typed light, tint, and texture hint payloads and state setters.
// FUNCTION: SHH 0x110c8370 static LoadMaterialShaders
// FUNCTION: SHH 0x110c8f10 static UnloadMaterialShaders
// STUB: SHH 0x110c9930 static SetMaterialShaders // Cubemap binding needs the retail public declarations and inline resource getter.
