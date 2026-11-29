#include "RndMaterial_LerpNormalMap.h"
#include "../../../Standard/StdMem_Track.h"
#include "../Geometry/RndRenderable.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
// STUB: SHH 0x110b23e0 ?ProcessVisualHints@TRndMaterial_LerpNormalMap@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // DX9 visual-hint payloads and their state setters need typed reconstruction.












TRndMaterial_LerpNormalMap::TRndMaterial_LerpNormalMap() // FUNCTION: SHH 0x110b02a0
{
	m_type = RND_MATERIAL_LERPNORMALMAP;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	for (unsigned int i = 0; i < 2; ++i)
	{
		m_diffuseMultiplier[i].r = m_diffuseMultiplier[i].g = m_diffuseMultiplier[i].b = m_diffuseMultiplier[i].a = 1.0f;
		m_specularMultiplier[i].r = m_specularMultiplier[i].g = m_specularMultiplier[i].b = m_specularMultiplier[i].a = 1.0f;
		m_normalMapScale[i] = 1.0f;
		m_parallaxScale[i] = 1.0f;
	}
	m_initialLerp = 0.0f;




}



TRndMaterial_LerpNormalMap::~TRndMaterial_LerpNormalMap() // FUNCTION: SHH 0x110b0480
{

}



void TRndMaterial_LerpNormalMap::LoadShaders() // FUNCTION: SHH 0x110b04a0
{
	LoadMaterialShaders("M_LNM");
}




void TRndMaterial_LerpNormalMap::UnloadShaders() // FUNCTION: SHH 0x110b1050
{
	UnloadMaterialShaders();
}



void TRndMaterial_LerpNormalMap::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110b1250
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	void* pParameterBlock = LoadParameterBlockFromArchive(archive);
	const float* pData = static_cast<const float*>(pParameterBlock);

	for (unsigned int i = 0; i < 2; ++i)
	{
		m_diffuseMultiplier[i] = TRndColorConvert(pData);
		m_diffuseMultiplier[i].a = 1.0f;
		pData += 4;
		m_specularMultiplier[i] = TRndColorConvert(pData);
		m_specularMultiplier[i].a = 1.0f;
		pData += 4;
		m_normalMapScale[i] = *pData++;
		m_parallaxScale[i] = *pData++;
		m_specularPower[i] = *pData++;
	}

	delete[] static_cast<char*>(pParameterBlock);
}








// STUB: SHH 0x110b1450 ?Enable@TRndMaterial_LerpNormalMap@@UAEXXZ // Needs the DX9 shader-constant and texture-state helpers.







































































void TRndMaterial_LerpNormalMap::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b1ad0
{
	AttachCommonToRenderable(pRenderable);

	pRenderable->DisableZPrePass();
}



void TRndMaterial_LerpNormalMap::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b1b10
{

}


















void TRndMaterial_LerpNormalMap::Render(TRndRenderable* pRenderable) // STUB: SHH 0x110b1b20 // Unrecovered locals in the PC render frame.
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

















// FUNCTION: SHH 0x110b23a0 ??_ETRndMaterial_LerpNormalMap@@UAEPAXI@Z

// FUNCTION: SHH 0x110b04c0 static LoadMaterialShaders
// FUNCTION: SHH 0x110b1060 static UnloadMaterialShaders
// FUNCTION: SHH 0x110b1c30 static SetMaterialShaders
