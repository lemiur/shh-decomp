#include "RndMaterial_LerpNormalMapWithBRDF.h"
#include "../../../Standard/StdMem_Track.h"
#include "../Geometry/RndRenderable.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
// STUB: SHH 0x110b57f0 ?ProcessVisualHints@TRndMaterial_LerpNormalMapWithBRDF@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // DX9 visual-hint payloads and their state setters need typed reconstruction.













TRndMaterial_LerpNormalMapWithBRDF::TRndMaterial_LerpNormalMapWithBRDF() // FUNCTION: SHH 0x110b3820
{
	m_type = RND_MATERIAL_LERPNORMALMAPWITHBRDF;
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



TRndMaterial_LerpNormalMapWithBRDF::~TRndMaterial_LerpNormalMapWithBRDF() // FUNCTION: SHH 0x110b3a00
{

}



void TRndMaterial_LerpNormalMapWithBRDF::LoadShaders() // FUNCTION: SHH 0x110b3a20
{
	LoadMaterialShaders("M_LNMWBRDF");
}




void TRndMaterial_LerpNormalMapWithBRDF::UnloadShaders() // FUNCTION: SHH 0x110b45d0
{
	UnloadMaterialShaders();
}



void TRndMaterial_LerpNormalMapWithBRDF::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110b47d0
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
	}

	delete[] static_cast<char*>(pParameterBlock);
}







// STUB: SHH 0x110b49b0 ?Enable@TRndMaterial_LerpNormalMapWithBRDF@@UAEXXZ // Needs the DX9 shader-constant and texture-state helpers.







































































void TRndMaterial_LerpNormalMapWithBRDF::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b4f30
{
	AttachCommonToRenderable(pRenderable);

	pRenderable->DisableZPrePass();
}



void TRndMaterial_LerpNormalMapWithBRDF::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b4f70
{

}

















void TRndMaterial_LerpNormalMapWithBRDF::Render(TRndRenderable* pRenderable) // STUB: SHH 0x110b4f80 // Unrecovered locals in the PC render frame.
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


















// FUNCTION: SHH 0x110b57b0 ??_GTRndMaterial_LerpNormalMapWithBRDF@@UAEPAXI@Z

// FUNCTION: SHH 0x110b3a40 static LoadMaterialShaders
// FUNCTION: SHH 0x110b45e0 static UnloadMaterialShaders
// FUNCTION: SHH 0x110b5090 static SetMaterialShaders
