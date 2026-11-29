#include "RndMaterial_NormalMapWithBRDF.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"

#include "../Geometry/RndRenderable.h"
// STUB: SHH 0x110bec90 ?ProcessVisualHints@TRndMaterial_NormalMapWithBRDF@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // DX9 visual-hint payloads and their state setters need typed reconstruction.













TRndMaterial_NormalMapWithBRDF::TRndMaterial_NormalMapWithBRDF() // FUNCTION: SHH 0x110bcfc0
{
	m_type = RND_MATERIAL_NORMALMAPWITHBRDF;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_parallaxScale = 1.0f;



}



TRndMaterial_NormalMapWithBRDF::~TRndMaterial_NormalMapWithBRDF() // FUNCTION: SHH 0x110bd120
{

}



void TRndMaterial_NormalMapWithBRDF::LoadShaders() // FUNCTION: SHH 0x110bd140
{
	LoadMaterialShaders("M_NMWBRDF");
}




void TRndMaterial_NormalMapWithBRDF::UnloadShaders() // FUNCTION: SHH 0x110bdcf0
{
	UnloadMaterialShaders();
}



void TRndMaterial_NormalMapWithBRDF::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110bdef0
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
	m_parallaxScale = *pData;

	delete[] static_cast<char*>(pParameterBlock);
}





// STUB: SHH 0x110be070 ?Enable@TRndMaterial_NormalMapWithBRDF@@UAEXXZ // Needs the DX9 shader-constant and texture-state helpers.






















































void TRndMaterial_NormalMapWithBRDF::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110be480
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_NormalMapWithBRDF::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110be4a0
{

}










void TRndMaterial_NormalMapWithBRDF::Render(TRndRenderable* pRenderable) // STUB: SHH 0x110be4b0 // Unrecovered locals in the PC render frame.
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

















// FUNCTION: SHH 0x110bec50 ??_ETRndMaterial_NormalMapWithBRDF@@UAEPAXI@Z

// FUNCTION: SHH 0x110bd160 static LoadMaterialShaders
// FUNCTION: SHH 0x110bdd00 static UnloadMaterialShaders
// FUNCTION: SHH 0x110be5c0 static SetMaterialShaders
