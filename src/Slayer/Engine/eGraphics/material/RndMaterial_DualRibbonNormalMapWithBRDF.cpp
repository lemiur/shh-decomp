#include "RndMaterial_DualRibbonNormalMapWithBRDF.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "RndMaterial.hpp"















TRndMaterial_DualRibbonNormalMapWithBRDF::TRndMaterial_DualRibbonNormalMapWithBRDF() // FUNCTION: SHH 0x11088f70
{
	m_type = RND_MATERIAL_DUALRIBBONNORMALMAPWITHBRDF;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	for (unsigned int i = 0; i < 2; ++i)
	{
		m_diffuseMultiplier[i].r = m_diffuseMultiplier[i].g = m_diffuseMultiplier[i].b = m_diffuseMultiplier[i].a = 1.0f;
		if (i != 1)
			m_specularMultiplier[i].r = m_specularMultiplier[i].g = m_specularMultiplier[i].b = m_specularMultiplier[i].a = 1.0f;
		m_normalMapScale[i] = 1.0f;
		if (i != 1)
		{
			m_parallaxScale[i] = 1.0f;
			m_texLerpScales[i] = 1.0f;
		}
	}
}






TRndMaterial_DualRibbonNormalMapWithBRDF::~TRndMaterial_DualRibbonNormalMapWithBRDF() // FUNCTION: SHH 0x11089160
{
}



void TRndMaterial_DualRibbonNormalMapWithBRDF::LoadShaders() // FUNCTION: SHH 0x11089180
{
	LoadMaterialShaders("M_DRNMWBRDF");
}




void TRndMaterial_DualRibbonNormalMapWithBRDF::UnloadShaders() // FUNCTION: SHH 0x11089d30
{
	UnloadMaterialShaders();
}



void TRndMaterial_DualRibbonNormalMapWithBRDF::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x11089f30
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	void* pParameterBlock = LoadParameterBlockFromArchive(archive);
	const float* pData = static_cast<const float*>(pParameterBlock);

	for (unsigned int i = 0; i < 2; ++i)
	{
		m_diffuseMultiplier[i] = TRndColorConvert(pData);
		m_diffuseMultiplier[i].a = 1.0f;
		pData += 4;
		if (i != 1)
		{
			m_specularMultiplier[i] = TRndColorConvert(pData);
			m_specularMultiplier[i].a = 1.0f;
			pData += 4;
		}
		m_normalMapScale[i] = *pData++;
		if (i != 1)
		{
			m_parallaxScale[i] = *pData++;
			m_texLerpScales[i] = *pData++;
		}
	}

	delete[] static_cast<char*>(pParameterBlock);
}






















































































void TRndMaterial_DualRibbonNormalMapWithBRDF::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1108a820
{
	AttachCommonToRenderable(pRenderable);
	pRenderable->DisableZPrePass();
}




void TRndMaterial_DualRibbonNormalMapWithBRDF::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1108a860
{
}











void TRndMaterial_DualRibbonNormalMapWithBRDF::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1108a870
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

// STUB: SHH 0x1108a140 ?Enable@TRndMaterial_DualRibbonNormalMapWithBRDF@@UAEXXZ // EnableCommon and the inline state setters need their retail public declarations.
// FUNCTION: SHH 0x1108b110 ??_GTRndMaterial_DualRibbonNormalMapWithBRDF@@UAEPAXI@Z
// STUB: SHH 0x1108b150 ?ProcessVisualHints@TRndMaterial_DualRibbonNormalMapWithBRDF@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // The shared DX9 dispatch needs typed light, tint, and texture hint payloads and state setters.
// FUNCTION: SHH 0x110891a0 static LoadMaterialShaders
// FUNCTION: SHH 0x11089d40 static UnloadMaterialShaders
// FUNCTION: SHH 0x1108a980 static SetMaterialShaders
