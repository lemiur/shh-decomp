#include "RndMaterial_BRDF.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "RndMaterial.hpp"
















TRndMaterial_BRDF::TRndMaterial_BRDF() // FUNCTION: SHH 0x1107e390
{
	m_type = RND_MATERIAL_BRDF;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_parallaxScale = 1.0f;
}





TRndMaterial_BRDF::~TRndMaterial_BRDF() // FUNCTION: SHH 0x1107e4e0
{
}




void TRndMaterial_BRDF::LoadShaders() // FUNCTION: SHH 0x1107e500
{
	LoadMaterialShaders("M_BRDF");
}




void TRndMaterial_BRDF::UnloadShaders() // FUNCTION: SHH 0x1107f0b0
{
	UnloadMaterialShaders();
}



void TRndMaterial_BRDF::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x1107f2b0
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
	m_parallaxScale = *pData;

	delete[] static_cast<char*>(pParameterBlock);
}


























































void TRndMaterial_BRDF::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1107f7a0
{
	AttachCommonToRenderable(pRenderable);
}



void TRndMaterial_BRDF::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1107f7c0
{
}











void TRndMaterial_BRDF::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1107f7d0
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

// STUB: SHH 0x1107f410 ?Enable@TRndMaterial_BRDF@@UAEXXZ // EnableCommon and the inline state setters need their retail public declarations.
// FUNCTION: SHH 0x1107ff40 ??_ETRndMaterial_BRDF@@UAEPAXI@Z
// STUB: SHH 0x1107ff80 ?PrepareForShadowMappingRender@TRndMaterial@@QAEXIIIII@Z // The base declaration in RndMaterial.h has different access from the retail symbol.
// STUB: SHH 0x110806a0 ?SetCommonDepthCoefficients@TRndMaterial@@QAEXI@Z // The base declaration in RndMaterial.h has different access from the retail symbol.
// STUB: SHH 0x11080720 ?SetStaticShadowmap@TRndMaterial@@SAXIPAUTRndTexture@@@Z // The base declaration in RndMaterial.h has different access from the retail symbol.
// STUB: SHH 0x11080a50 ?ProcessVisualHints@TRndMaterial_BRDF@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // The shared DX9 dispatch needs typed light, tint, and texture hint payloads and state setters.
// FUNCTION: SHH 0x1107e520 static LoadMaterialShaders
// FUNCTION: SHH 0x1107f0c0 static UnloadMaterialShaders
// FUNCTION: SHH 0x1107f8e0 static SetMaterialShaders
