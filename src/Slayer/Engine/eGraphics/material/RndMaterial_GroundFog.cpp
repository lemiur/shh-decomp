#include "RndMaterial_GroundFog.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "RndMaterial.hpp"
#include "../VisualHints/RndVisualHint_AddLight.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_Tint.h"
#include "../VisualHints/RndVisualHint_UVMod.h"
#include "../VisualHints/RndVisualHint_GroundFogHole.h"
#include "../Scene/RndCamera.hpp"
#include "../system/RndDisplayManager.h"
















TRndMaterial_GroundFog::TRndMaterial_GroundFog() // FUNCTION: SHH 0x1109a300
{
	m_type = RND_MATERIAL_GROUNDFOG;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_parallaxScale = 1.0f;
	m_maxViewDistance = 100.0f;
	m_maxFogAlpha = 1.0f;
	m_edgeSofteningThreshold = 0.9f;
	m_heightFieldDepthScale = 20.0f;
	m_zTest = true;
	m_zWrite = false;
	m_alphaTestMode = RND_ALPHATEST_GREATER;
	m_alphaTestThreshold = 0.0f;
	m_finalBlendMode = RND_FINALBLEND_ALPHA;
	m_shadowmapCastEnable = false;
	m_size = 0.0f;
	m_rotation = 0.0f;
}






TRndMaterial_GroundFog::~TRndMaterial_GroundFog() // FUNCTION: SHH 0x1109a4c0
{
}




void TRndMaterial_GroundFog::LoadShaders() // FUNCTION: SHH 0x1109a4e0
{
	LoadMaterialShaders("M_GF");
}




void TRndMaterial_GroundFog::UnloadShaders() // FUNCTION: SHH 0x1109b090
{
	UnloadMaterialShaders();
}



void TRndMaterial_GroundFog::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x1109b290
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	void* pParameterBlock = LoadParameterBlockFromArchive(archive);
	const float* pData = static_cast<const float*>(pParameterBlock);

	m_diffuseMultiplier = TRndColorConvert(pData);
	m_diffuseMultiplier.a = 1.0f;
	pData += 4;
	m_normalMapScale = *pData++;
	m_parallaxScale = *pData++;
	m_maxViewDistance = *pData++;
	m_maxFogAlpha = *pData++;
	m_edgeSofteningThreshold = *pData++;

	m_zTest = true;
	m_zWrite = false;
	m_alphaTestMode = RND_ALPHATEST_GREATER;
	m_alphaTestThreshold = 0.0f;
	m_finalBlendMode = RND_FINALBLEND_ALPHA;
	m_shadowmapCastEnable = false;

	delete[] static_cast<char*>(pParameterBlock);
}












































































































































void TRndMaterial_GroundFog::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1109c1f0
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_GroundFog::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1109c210
{
}











inline void TRndMaterial_GroundFog::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x1109cd10
{
#define RND_VISUALHINT_PROCESS_GROUNDFOG
#include "RndVisualHintProcess.hpp"
#undef RND_VISUALHINT_PROCESS_GROUNDFOG
}

void TRndMaterial_GroundFog::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1109c220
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

// STUB: SHH 0x1109b430 ?Enable@TRndMaterial_GroundFog@@UAEXXZ // EnableCommon and the inline state setters need their retail public declarations.
// FUNCTION: SHH 0x1109cc40 ??_ETRndMaterial_GroundFog@@UAEPAXI@Z
// STUB: SHH 0x1109cc80 ?SetDepthTexture@TRndDriver@@SAXIPAUTRndTexture@@_N@Z // The DX9 depth sampler needs the original texture and sampler-state inline definitions.
// FUNCTION: SHH 0x1109a500 static LoadMaterialShaders
// FUNCTION: SHH 0x1109b0a0 static UnloadMaterialShaders
// FUNCTION: SHH 0x1109c330 static SetMaterialShaders
