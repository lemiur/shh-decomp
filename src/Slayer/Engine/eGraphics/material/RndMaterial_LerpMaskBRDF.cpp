#include "RndMaterial_LerpMaskBRDF.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"

#include "../Geometry/RndRenderable.h"
// STUB: SHH 0x110a2380 ?ProcessVisualHints@TRndMaterial_LerpMaskBRDF@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // DX9 visual-hint payloads and their state setters need typed reconstruction.




















TRndMaterial_LerpMaskBRDF::TRndMaterial_LerpMaskBRDF() // FUNCTION: SHH 0x1109fdc0
{
	m_type = RND_MATERIAL_LERPMASKBRDF;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	for (unsigned int i = 0; i < 2; ++i)
		m_diffuseMultiplier[i].r = m_diffuseMultiplier[i].g = m_diffuseMultiplier[i].b = m_diffuseMultiplier[i].a = 1.0f;
	for (unsigned int i = 0; i < 2; ++i)
		m_specularMultiplier[i].r = m_specularMultiplier[i].g = m_specularMultiplier[i].b = m_specularMultiplier[i].a = 1.0f;
	for (unsigned int i = 0; i < 2; ++i)
		m_parallaxScale[i] = 1.0f;
	m_textureReadMask.r = m_textureReadMask.g = m_textureReadMask.b = 0.0f;
	m_textureReadMask.a = 1.0f;
	m_textureReadMaskWasHinted = false;








}



TRndMaterial_LerpMaskBRDF::~TRndMaterial_LerpMaskBRDF() // FUNCTION: SHH 0x1109fff0
{

}



void TRndMaterial_LerpMaskBRDF::LoadShaders() // FUNCTION: SHH 0x110a0010
{
	LOAD_MASK_MATERIAL_SHADERS("M_LMASKBRDF", "M_LMASKBRDF_S", "M_LMASKBRDF_ZPP");
}








void TRndMaterial_LerpMaskBRDF::UnloadShaders() // FUNCTION: SHH 0x110a0e40
{
	UnloadMaterialShaders();
}



void TRndMaterial_LerpMaskBRDF::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110a1040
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
		m_parallaxScale[i] = *pData++;
	}

	if (m_classVersion > 1)
	{
		m_textureReadMask = *reinterpret_cast<const TRndColor*>(pData);
		pData += 4;
	}

	delete[] static_cast<char*>(pParameterBlock);
}







// STUB: SHH 0x110a1230 ?Enable@TRndMaterial_LerpMaskBRDF@@UAEXXZ // Needs the DX9 shader-constant and texture-state helpers.




























































































void TRndMaterial_LerpMaskBRDF::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110a19a0
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_LerpMaskBRDF::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110a19c0
{

}










void TRndMaterial_LerpMaskBRDF::Render(TRndRenderable* pRenderable) // STUB: SHH 0x110a19d0 // Unrecovered locals in the PC render frame.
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
	m_textureReadMaskWasHinted = false;
}


















// FUNCTION: SHH 0x110a2340 ??_GTRndMaterial_LerpMaskBRDF@@UAEPAXI@Z

// FUNCTION: SHH 0x110a0e50 static UnloadMaterialShaders
// FUNCTION: SHH 0x110a02b0 static LoadMaterialShaders
// FUNCTION: SHH 0x110a1af0 static SetMaterialShaders
