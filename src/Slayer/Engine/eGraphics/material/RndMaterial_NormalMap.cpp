#include "RndMaterial_NormalMap.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
#include "../Geometry/RndRenderable.h"
// STUB: SHH 0x110bbc50 ?ProcessVisualHints@TRndMaterial_NormalMap@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // DX9 visual-hint payloads and their state setters need typed reconstruction.













TRndMaterial_NormalMap::TRndMaterial_NormalMap() // FUNCTION: SHH 0x110b9fd0
{
	m_type = RND_MATERIAL_NORMALMAP;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_parallaxScale = 1.0f;


}



TRndMaterial_NormalMap::~TRndMaterial_NormalMap() // FUNCTION: SHH 0x110ba130
{

}



void TRndMaterial_NormalMap::LoadShaders() // FUNCTION: SHH 0x110ba150
{
	LoadMaterialShaders("M_NM");
}




void TRndMaterial_NormalMap::UnloadShaders() // FUNCTION: SHH 0x110bad00
{
	UnloadMaterialShaders();
}



void TRndMaterial_NormalMap::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110baf00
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






// STUB: SHH 0x110bb0a0 ?Enable@TRndMaterial_NormalMap@@UAEXXZ // Needs the DX9 shader-constant and texture-state helpers.




















































void TRndMaterial_NormalMap::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110bb450
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_NormalMap::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110bb470
{

}










void TRndMaterial_NormalMap::Render(TRndRenderable* pRenderable) // STUB: SHH 0x110bb480 // Unrecovered locals in the PC render frame.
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

















// FUNCTION: SHH 0x110bbc10 ??_GTRndMaterial_NormalMap@@UAEPAXI@Z

// FUNCTION: SHH 0x110ba170 static LoadMaterialShaders
// FUNCTION: SHH 0x110bad10 static UnloadMaterialShaders
// FUNCTION: SHH 0x110bb590 static SetMaterialShaders
