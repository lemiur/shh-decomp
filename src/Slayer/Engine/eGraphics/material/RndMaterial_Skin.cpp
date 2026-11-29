#include "RndMaterial_Skin.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"

#include "../Geometry/RndRenderable.h"
// STUB: SHH 0x110d3270 ?ProcessVisualHints@TRndMaterial_Skin@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // DX9 visual-hint payloads and their state setters need typed reconstruction.













TRndMaterial_Skin::TRndMaterial_Skin() // FUNCTION: SHH 0x110d1320
{
	m_type = RND_MATERIAL_SKIN;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_parallaxScale = 1.0f;


}



TRndMaterial_Skin::~TRndMaterial_Skin() // FUNCTION: SHH 0x110d1480
{

}



void TRndMaterial_Skin::LoadShaders() // FUNCTION: SHH 0x110d14a0
{
	LoadMaterialShaders("M_SKIN");
}




void TRndMaterial_Skin::UnloadShaders() // FUNCTION: SHH 0x110d2050
{
	UnloadMaterialShaders();
}



void TRndMaterial_Skin::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110d2250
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
	m_specularPower = *pData++;
	m_rimLightingWidth = *pData++;
	m_rimLightingWraparound = *pData++;
	m_rimLightingMultiplier = TRndColorConvert(pData);
	m_rimLightingMultiplier.a = 1.0f;
	pData += 4;
	m_subsurfaceLightingWidth = *pData++;
	m_subsurfaceLightingMultiplier = TRndColorConvert(pData);
	m_subsurfaceLightingMultiplier.a = 1.0f;

	delete[] static_cast<char*>(pParameterBlock);
}










// STUB: SHH 0x110d2540 ?Enable@TRndMaterial_Skin@@UAEXXZ // Needs the DX9 shader-constant and texture-state helpers.





































































void TRndMaterial_Skin::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110d29e0
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_Skin::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110d2a00
{

}










void TRndMaterial_Skin::Render(TRndRenderable* pRenderable) // STUB: SHH 0x110d2a10 // Unrecovered locals in the PC render frame.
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

















// FUNCTION: SHH 0x110d3230 ??_ETRndMaterial_Skin@@UAEPAXI@Z

// FUNCTION: SHH 0x110d14c0 static LoadMaterialShaders
// FUNCTION: SHH 0x110d2060 static UnloadMaterialShaders
// FUNCTION: SHH 0x110d2b20 static SetMaterialShaders
