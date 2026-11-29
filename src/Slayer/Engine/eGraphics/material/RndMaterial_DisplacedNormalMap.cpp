#include "RndMaterial_DisplacedNormalMap.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
#include "RndTexture.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "RndMaterial.hpp"






















TRndMaterial_DisplacedNormalMap::TRndMaterial_DisplacedNormalMap() // FUNCTION: SHH 0x11081dc0
{
	m_type = RND_MATERIAL_DISPLACEDNORMALMAP;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_parallaxScale = 1.0f;
	m_ambientOcclusionRange = 1.0f;
	m_startTransparency = RND_LERPTRANSPARENCY_OPAQUE;
	m_endTransparency = RND_LERPTRANSPARENCY_INVISIBLE;
}






TRndMaterial_DisplacedNormalMap::~TRndMaterial_DisplacedNormalMap() // FUNCTION: SHH 0x11081f50
{
}




void TRndMaterial_DisplacedNormalMap::LoadShaders() // FUNCTION: SHH 0x11081f70
{
	LoadMaterialShaders("M_DISPNM");
	for (unsigned int i = 0; i < RND_MATERIALGEOM_NUM_TYPES; ++i)
	{
		if (s_passShaders[RND_MODE_SHADOWMAP_ALPHA][i][0].pPixelShader)
			TRndShaderLib::ReleasePShader(s_passShaders[RND_MODE_SHADOWMAP_ALPHA][i][0].pPixelShader);
		if (s_passShaders[RND_MODE_SHADOWMAP_ALPHA_DYNAMIC][i][0].pPixelShader)
			TRndShaderLib::ReleasePShader(s_passShaders[RND_MODE_SHADOWMAP_ALPHA_DYNAMIC][i][0].pPixelShader);
		s_passShaders[RND_MODE_SHADOWMAP_ALPHA][i][0].pPixelShader = TRndShaderLib::GetPShaderByName("M_DISPNM_S", "PS_SRA");
		s_passShaders[RND_MODE_SHADOWMAP_ALPHA_DYNAMIC][i][0].pPixelShader = TRndShaderLib::GetPShaderByName("M_DISPNM_S", "PS_SDRA");
		if (s_passShaders[RND_MODE_ZPREPASS_ALPHA][i][0].pPixelShader)
			TRndShaderLib::ReleasePShader(s_passShaders[RND_MODE_ZPREPASS_ALPHA][i][0].pPixelShader);
		s_passShaders[RND_MODE_ZPREPASS_ALPHA][i][0].pPixelShader = TRndShaderLib::GetPShaderByName("M_DISPNM_ZPP", "PS_ZPPA");
	}
}










void TRndMaterial_DisplacedNormalMap::UnloadShaders() // FUNCTION: SHH 0x11082bf0
{
	UnloadMaterialShaders();
}


void TRndMaterial_DisplacedNormalMap::LoadFromArchive(TArchive& archive, bool ignoreTextures) // STUB: SHH 0x11082df0 // TRndTexture's animation helpers need their retail inline bodies.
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
	m_ambientOcclusionRange = *pData++;

	enum { DISPLACEMENT_TEXTURE_INDEX = 3 };
	if (m_pTextures[DISPLACEMENT_TEXTURE_INDEX].IsPtrValid())
	{
		m_pTextures[DISPLACEMENT_TEXTURE_INDEX]->SetAutoplay(false);
		m_pTextures[DISPLACEMENT_TEXTURE_INDEX]->SetFrame(0);
	}

	if (m_classVersion >= 2)
	{
		m_startTransparency = *reinterpret_cast<const TRndLerpTransparencyType*>(pData++);
		m_endTransparency = *reinterpret_cast<const TRndLerpTransparencyType*>(pData++);
	}

	delete[] static_cast<char*>(pParameterBlock);
}





















































































void TRndMaterial_DisplacedNormalMap::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11083690
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_DisplacedNormalMap::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110836b0
{
}







































































































































































































































































void TRndMaterial_DisplacedNormalMap::Render(TRndRenderable* pRenderable) // STUB: SHH 0x110838c0 // The inline shadow-pass helper must be recovered to reproduce the caller frame.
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
	else if (mode == RND_MODE_SHADOWMAP_ALPHA || mode == RND_MODE_SHADOWMAP_ALPHA_DYNAMIC || mode == RND_MODE_ZPREPASS_ALPHA)
	{
		ProcessVisualHintsShadowPass(pRenderable);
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

// STUB: SHH 0x11083080 ?Enable@TRndMaterial_DisplacedNormalMap@@UAEXXZ // EnableCommon and the inline state setters need their retail public declarations.
// STUB: SHH 0x110836c0 ?PreProcessVisualHints@TRndMaterial_DisplacedNormalMap@@UAE_NPAUTRndRenderable@@@Z // The displacement prepass needs the inline texture animation and opacity-state accessors.
// FUNCTION: SHH 0x11084230 ??_GTRndMaterial_DisplacedNormalMap@@UAEPAXI@Z
// STUB: SHH 0x11084270 ?ProcessVisualHints@TRndMaterial_DisplacedNormalMap@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // The shared DX9 dispatch needs typed light, tint, and texture hint payloads and state setters.
// STUB: SHH 0x11085b30 ?ProcessLerpVisualHint@TRndMaterial_DisplacedNormalMap@@AAEXPAUTRndVisualHint@@AAHAAM@Z // The animated displacement texture needs the inline resource getter and frame-count accessor.
// STUB: SHH 0x11085c90 ?ProcessVisualHintsShadowPass@TRndMaterial_DisplacedNormalMap@@AAEXPAUTRndRenderable@@@Z // The shadow pass needs the inline texture frame and texture binding helpers.
// FUNCTION: SHH 0x11082060 static LoadMaterialShaders
// FUNCTION: SHH 0x11082c00 static UnloadMaterialShaders
// FUNCTION: SHH 0x11083a10 static SetMaterialShaders
