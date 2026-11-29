#include "RndMaterial_NormalMapWithDualBRDF.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "RndMaterial.hpp"















TRndMaterial_NormalMapWithDualBRDF::TRndMaterial_NormalMapWithDualBRDF() // FUNCTION: SHH 0x110c0000
{
	m_type = RND_MATERIAL_NORMALMAPWITHDUALBRDF;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_parallaxScale = 1.0f;
}





TRndMaterial_NormalMapWithDualBRDF::~TRndMaterial_NormalMapWithDualBRDF() // FUNCTION: SHH 0x110c0160
{
}




void TRndMaterial_NormalMapWithDualBRDF::LoadShaders() // FUNCTION: SHH 0x110c0180
{
	LoadMaterialShaders("M_NMWDBRDF");
}




void TRndMaterial_NormalMapWithDualBRDF::UnloadShaders() // FUNCTION: SHH 0x110c0d30
{
	UnloadMaterialShaders();
}



void TRndMaterial_NormalMapWithDualBRDF::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110c0f30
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




































































void TRndMaterial_NormalMapWithDualBRDF::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110c1630
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_NormalMapWithDualBRDF::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110c1650
{
}











void TRndMaterial_NormalMapWithDualBRDF::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110c1660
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

// STUB: SHH 0x110c10b0 ?Enable@TRndMaterial_NormalMapWithDualBRDF@@UAEXXZ // EnableCommon and the inline state setters need their retail public declarations.
// FUNCTION: SHH 0x110c1e50 ??_ETRndMaterial_NormalMapWithDualBRDF@@UAEPAXI@Z
// STUB: SHH 0x110c1e90 ?ProcessVisualHints@TRndMaterial_NormalMapWithDualBRDF@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // The shared DX9 dispatch needs typed light, tint, and texture hint payloads and state setters.
// FUNCTION: SHH 0x110c01a0 static LoadMaterialShaders
// FUNCTION: SHH 0x110c0d40 static UnloadMaterialShaders
// FUNCTION: SHH 0x110c1770 static SetMaterialShaders
