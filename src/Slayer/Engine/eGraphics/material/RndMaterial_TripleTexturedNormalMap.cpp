#include "RndMaterial_TripleTexturedNormalMap.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "RndMaterial.hpp"















TRndMaterial_TripleTexturedNormalMap::TRndMaterial_TripleTexturedNormalMap() // FUNCTION: SHH 0x110d7540
{
	m_type = RND_MATERIAL_TRIPLETEXTUREDNORMALMAP;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_parallaxScale = 1.0f;
}





TRndMaterial_TripleTexturedNormalMap::~TRndMaterial_TripleTexturedNormalMap() // FUNCTION: SHH 0x110d76a0
{
}




void TRndMaterial_TripleTexturedNormalMap::LoadShaders() // FUNCTION: SHH 0x110d76c0
{
	LoadMaterialShaders("M_TTNM");
}




void TRndMaterial_TripleTexturedNormalMap::UnloadShaders() // FUNCTION: SHH 0x110d8270
{
	UnloadMaterialShaders();
}



void TRndMaterial_TripleTexturedNormalMap::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110d8470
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
	m_normalMapScale = *pData++;
	m_parallaxScale = *pData++;
	m_specularPower = *pData;

	delete[] static_cast<char*>(pParameterBlock);
}































































void TRndMaterial_TripleTexturedNormalMap::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110d8a90
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_TripleTexturedNormalMap::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110d8ab0
{
}











void TRndMaterial_TripleTexturedNormalMap::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110d8ac0
{
	const TRndRenderableType renderableType = pRenderable->GetRenderableType();
	const TRndMode mode = TRndDriver::GetRenderMode();

	bool bUseSunlight = false;
	unsigned int numProjectors = 0;
	unsigned int numPerPixels = 0;
	bool bUseLightmaps = false;
	bool bLightAsStatic = false;

	if (mode == RND_MODE_NORMAL)
	{
		ProcessVisualHints(pRenderable, bUseSunlight, numProjectors, numPerPixels, bUseLightmaps, bLightAsStatic);
		PrepareForLightmapping(pRenderable, renderableType, bUseLightmaps);
	}

	bool bDisableLighting = false;
	if (ApplyDebugHints(pRenderable, bDisableLighting))
	{
		ApplyDebugLighting(bDisableLighting, MATERIAL_PS_AMBIENT_TINT_AND_LERP, MATERIAL_PS_AMBIENT_ADD,
			bUseSunlight, numProjectors, numPerPixels);

		const TRndMaterialGeomHint geomMode = ObjectMode(pRenderable);
		SetMaterialShaders(mode, geomMode, bUseSunlight, numProjectors, numPerPixels, bUseLightmaps, bLightAsStatic);

		CommonRender(pRenderable, MATERIAL_VS_WORLD_VIEW_PROJ, MATERIAL_VS_WORLD,
			MATERIAL_VS_SKINNING, MATERIAL_VS_FOG);
		pRenderable->Render();
	}

	ResetDebugHints(pRenderable);
}

// STUB: SHH 0x110d8610 ?Enable@TRndMaterial_TripleTexturedNormalMap@@UAEXXZ // EnableCommon and the inline state setters need their retail public declarations.
// FUNCTION: SHH 0x110d9280 ??_ETRndMaterial_TripleTexturedNormalMap@@UAEPAXI@Z
// STUB: SHH 0x110d92c0 ?ProcessVisualHints@TRndMaterial_TripleTexturedNormalMap@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // The shared DX9 dispatch needs typed light, tint, and texture hint payloads and state setters.
// FUNCTION: SHH 0x110d76e0 static LoadMaterialShaders
// FUNCTION: SHH 0x110d8280 static UnloadMaterialShaders
// FUNCTION: SHH 0x110d8bd0 static SetMaterialShaders
