#include "RenderAPI.h"
#include "RndMaterial_DisplacedNormalMap.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "Geometry/rndRenderable.h"
#include "RndTexture.h"
#include "RndDriver_DX9.hpp"
#include "RndMaterial.hpp"
#include "../VisualHints/RndVisualHint_Lerp.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_AddLight.h"
#include "../VisualHints/RndVisualHint_Tint.h"
#include "../VisualHints/RndVisualHint_UVMod.h"
#include "Scene/RndCamera.hpp"













// Starts with white color multipliers and a transparency that goes from opaque at the start of the blend to
// invisible at its end. The specular power is only set by loading.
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





// Nothing to release beyond the base material.
TRndMaterial_DisplacedNormalMap::~TRndMaterial_DisplacedNormalMap() // FUNCTION: SHH 0x11081f50
{
}


// Loads the "M_DISPNM" shaders. The alpha-tested shadow and depth passes get pixel shaders of their own,
// because the alpha comes from two textures here.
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









// Drops one reference to the displacement shaders and releases them with the last one.
void TRndMaterial_DisplacedNormalMap::UnloadShaders() // FUNCTION: SHH 0x11082bf0
{
	UnloadMaterialShaders();
}

// Loads the material and stops its displacement texture at frame 0. Transparency modes need class version 2.
void TRndMaterial_DisplacedNormalMap::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x11082df0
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
// Makes this the active material; shadow and depth passes also bind the displacement map, for its alpha.
void TRndMaterial_DisplacedNormalMap::Enable() // FUNCTION: SHH 0x11083080
{
	const TRndMode mode = TRndDriver::GetRenderMode();
	float normalAndParallaxScale[2];
	float mEnableParallaxSelfIllum[4];
	float displacementMapParams[4];

	EnableCommon(mode, 0, 1, 211, 94);

	if (mode == RND_MODE_NORMAL && m_pTextures)
	{
		s_pLastTexture = m_pTextures[0].GetPtr();

		for (int i = 0; i < 3; ++i)
			SetTexture2D(i, m_pTextures[i].GetPtr(), m_pUAddressModes[i], m_pVAddressModes[i]);

		TRndDriver::SetPixelShaderConstant(104, &m_diffuseMultiplier.r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(105, &m_specularMultiplier.r, 0, 1, 1);

		normalAndParallaxScale[0] = m_normalMapScale;
		normalAndParallaxScale[1] = m_parallaxScale;
		TRndDriver::SetPixelShaderConstant(106, normalAndParallaxScale, 0, 1, 1);

		if (m_specularPower < 1.0)
			m_specularPower = 1.0f;
		TRndDriver::SetPixelShaderConstant(107, &m_specularPower, 0, 1, 1);

		if (!m_pTextures[1]->m_containsOnlyColor)
			mEnableParallaxSelfIllum[0] = 1.0f;
		else
			mEnableParallaxSelfIllum[0] = 0.0f;
		TRndDriver::SetPixelShaderConstant(99, mEnableParallaxSelfIllum, 0, 1, 1);

		TRndDriver::SetPixelShaderConstant(108, &m_ambientOcclusionRange, 0, 1, 1);

		displacementMapParams[0] = m_pTextures[3].GetPtr()->Width();
		displacementMapParams[1] = m_pTextures[3].GetPtr()->Height();
		displacementMapParams[2] = 1.0 / displacementMapParams[0];
		displacementMapParams[3] = 1.0 / displacementMapParams[1];
		TRndDriver::SetPixelShaderConstant(109, displacementMapParams, 0, 1, 1);
	}
	else
	{
		s_pLastTexture = 0;
		TRndDriver::DisableTexture(0);
		TRndDriver::DisableTexture(1);
		TRndDriver::DisableTexture(2);
		TRndDriver::DisableTexture(3);
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);

		if (m_pTextures[3].IsPtrValid())
			SetTexture2D(2, m_pTextures[3].GetPtr(), m_pUAddressModes[3], m_pVAddressModes[3]);
	}
}



























// Sets the object's opaque and depth pre-pass flags from the material's own blend settings;
// PreProcessVisualHints() adjusts them for each object.
void TRndMaterial_DisplacedNormalMap::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11083690
{
	AttachCommonToRenderable(pRenderable);
}



// Does nothing; the object keeps the flags that it was given.
void TRndMaterial_DisplacedNormalMap::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110836b0
{
}

// Turns the blend amount of a lerp hint into a frame of the displacement texture and returns both.
inline void TRndMaterial_DisplacedNormalMap::ProcessLerpVisualHint(TRndVisualHint* pHint, int& frameNumber, float& percentile) // FUNCTION: SHH 0x11085b30
{
	TRndVisualHint_Lerp* pLerpHint = static_cast<TRndVisualHint_Lerp*>(pHint);

	if (m_pTextures[3].IsPtrValid())
	{
		TRndTexture* tex = m_pTextures[3].GetPtr();
		const int maxFrameNumber = tex->NumFrames() - 1;
		frameNumber = static_cast<int>(pLerpHint->m_percentile * static_cast<float>(maxFrameNumber));
		frameNumber = frameNumber < 0 ? 0 : (frameNumber > maxFrameNumber ? maxFrameNumber : frameNumber);
	}
	percentile = pLerpHint->m_percentile;
}
// Applies the object's hints, picks the displacement frame, and sets how the object blends at either end.
inline void TRndMaterial_DisplacedNormalMap::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x11084270
{
	int frameNumber = 0;
	float percentile = 0.0f;
#define RND_VISUALHINT_PROCESS_DISPLACEMENT
#include "RndVisualHintProcess.hpp"
#undef RND_VISUALHINT_PROCESS_DISPLACEMENT

	bool displacementTextureWasReplaced = false;
	pHint = pRenderable->m_visualHints[0].m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].m_pNext;
	while (pHint)
	{
		switch (pHint->GetType())
		{
		case RND_VISUALHINT_TEXTURE:
		{
			TRndVisualHintP_Texture* pTexHint = static_cast<TRndVisualHintP_Texture*>(pHint);
			if (pTexHint->m_samplerIndex == 3)
				displacementTextureWasReplaced = true;
			break;
		}
		}
		pHint = pHint->m_pNext;
	}

	if (!displacementTextureWasReplaced)
	{
		if (m_pTextures[3].IsPtrValid())
		{
			TRndTexture* tex = m_pTextures[3].GetPtr();
			tex->SetFrame(frameNumber);
			TRndDisplayManager::s_overrideSamplerFiltering = true;
			TRndDisplayManager::s_samplerStateMag = D3DTEXF_POINT;
			TRndDisplayManager::s_samplerStateMin = D3DTEXF_POINT;
			TRndDisplayManager::s_samplerStateMip = D3DTEXF_NONE;
			TRndDisplayManager::s_samplerMIPLODBias = 0.0f;
			SetTexture2D(3, m_pTextures[3].GetPtr(), m_pUAddressModes[3], m_pVAddressModes[3]);
			TRndDisplayManager::s_overrideSamplerFiltering = false;
			TRndDisplayManager::s_samplerMIPLODBias = 0.0f;
		}
		else
			TRndDriver::DisableTexture(3);
	}

	TRndAlphaTestType alphaTestMode = m_alphaTestMode;
	TRndFinalBlendType finalBlendMode = m_finalBlendMode;
	bool zWrite = m_zWrite;
	if (percentile <= 0.0)
	{
		switch (m_startTransparency)
		{
		case RND_LERPTRANSPARENCY_OPAQUE:
			finalBlendMode = RND_FINALBLEND_REPLACE;
			alphaTestMode = RND_ALPHATEST_NONE;
			zWrite = true;
			break;
		case RND_LERPTRANSPARENCY_OPAQUEWITHALPHATEST:
			finalBlendMode = RND_FINALBLEND_REPLACE;
			alphaTestMode = RND_ALPHATEST_GREATER;
			zWrite = true;
			break;
		case RND_LERPTRANSPARENCY_PARTIALLYTRANSPARENT:
			finalBlendMode = RND_FINALBLEND_ALPHA;
			alphaTestMode = RND_ALPHATEST_GREATER;
			zWrite = false;
			break;
		}
	}
	else if (percentile >= 1.0)
	{
		switch (m_endTransparency)
		{
		case RND_LERPTRANSPARENCY_OPAQUE:
			finalBlendMode = RND_FINALBLEND_REPLACE;
			alphaTestMode = RND_ALPHATEST_NONE;
			zWrite = true;
			break;
		case RND_LERPTRANSPARENCY_OPAQUEWITHALPHATEST:
			finalBlendMode = RND_FINALBLEND_REPLACE;
			alphaTestMode = RND_ALPHATEST_GREATER;
			zWrite = true;
			break;
		case RND_LERPTRANSPARENCY_PARTIALLYTRANSPARENT:
			finalBlendMode = RND_FINALBLEND_ALPHA;
			alphaTestMode = RND_ALPHATEST_GREATER;
			zWrite = false;
			break;
		}
	}
	SetBlendMode(finalBlendMode);
	TRndDriver::DepthTest_Set(m_zTest, zWrite);
	TRndDriver::AlphaTestEnable_Set(alphaTestMode != RND_ALPHATEST_NONE);
}












// Picks the displacement frame for an alpha-tested shadow or depth pass from the object's lerp hint. Leaves the
// displacement texture alone if a texture hint replaces it.
inline void TRndMaterial_DisplacedNormalMap::ProcessVisualHintsShadowPass(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11085c90
{


	int frameNumber = 0;
	float percentile = 0.0f;
	TRndVisualHint* pHint = pRenderable->m_visualHints[0].m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].m_pNext;
	bool displacementTextureWasReplaced = false;
	while (pHint)
	{
		switch (pHint->GetType())
		{
		case RND_VISUALHINT_LERP:
			ProcessLerpVisualHint(pHint, frameNumber, percentile);
			break;
		case RND_VISUALHINT_TEXTURE:
		{
			TRndVisualHintP_Texture* pTexHint = static_cast<TRndVisualHintP_Texture*>(pHint);
			if (pTexHint->m_samplerIndex == 3)
				displacementTextureWasReplaced = true;
			break;
		}
		}
		pHint = pHint->m_pNext;
	}

	if (!displacementTextureWasReplaced)
	{
		if (m_pTextures[3].IsPtrValid())
		{
			TRndTexture* tex = m_pTextures[3].GetPtr();
			tex->SetFrame(frameNumber);
			SetTexture2D(2, m_pTextures[3].GetPtr(), m_pUAddressModes[3], m_pVAddressModes[3]);
		}
		else
			TRndDriver::DisableTexture(3);
	}
}







// Sets the object's opaque and depth pre-pass flags to suit its blend amount: the start or end transparency
// mode at 0 or 1, and the material's own settings in between. Returns false if the object is invisible and must
// not be drawn.
bool TRndMaterial_DisplacedNormalMap::PreProcessVisualHints(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110836c0
{
	bool bMaterialInvalid = pRenderable->IsInvisible();
	if (!bMaterialInvalid)
	{
		TRndVisualHint* pHint = pRenderable->m_visualHints[0].m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].m_pNext;
		float percentile = 0.0f;
		while (pHint)
		{
			if (pHint->GetType() == RND_VISUALHINT_LERP)
			{
				TRndVisualHint_Lerp* pLerpHint = static_cast<TRndVisualHint_Lerp*>(pHint);
				percentile = pLerpHint->m_percentile;
			}
			pHint = pHint->m_pNext;
		}

		const TRndAlphaTestType defaultAlphaTestMode = m_alphaTestMode;
		const TRndFinalBlendType defaultFinalBlendMode = m_finalBlendMode;
		const bool defaultzWrite = m_zWrite;
		if (percentile <= 0.0)
		{
			switch (m_startTransparency)
			{
			case RND_LERPTRANSPARENCY_OPAQUE:
				m_finalBlendMode = RND_FINALBLEND_REPLACE;
				m_alphaTestMode = RND_ALPHATEST_NONE;
				m_zWrite = true;
				break;
			case RND_LERPTRANSPARENCY_OPAQUEWITHALPHATEST:
				m_finalBlendMode = RND_FINALBLEND_REPLACE;
				m_alphaTestMode = RND_ALPHATEST_GREATER;
				m_zWrite = true;
				break;
			case RND_LERPTRANSPARENCY_PARTIALLYTRANSPARENT:
				m_finalBlendMode = RND_FINALBLEND_ALPHA;
				m_alphaTestMode = RND_ALPHATEST_GREATER;
				m_zWrite = false;
				break;
			case RND_LERPTRANSPARENCY_INVISIBLE:
				bMaterialInvalid = true;
				break;
			}
		}
		else if (percentile >= 1.0)
		{
			switch (m_endTransparency)
			{
			case RND_LERPTRANSPARENCY_OPAQUE:
				m_finalBlendMode = RND_FINALBLEND_REPLACE;
				m_alphaTestMode = RND_ALPHATEST_NONE;
				m_zWrite = true;
				break;
			case RND_LERPTRANSPARENCY_OPAQUEWITHALPHATEST:
				m_finalBlendMode = RND_FINALBLEND_REPLACE;
				m_alphaTestMode = RND_ALPHATEST_GREATER;
				m_zWrite = true;
				break;
			case RND_LERPTRANSPARENCY_PARTIALLYTRANSPARENT:
				m_finalBlendMode = RND_FINALBLEND_ALPHA;
				m_alphaTestMode = RND_ALPHATEST_GREATER;
				m_zWrite = false;
				break;
			case RND_LERPTRANSPARENCY_INVISIBLE:
				bMaterialInvalid = true;
				break;
			}
		}

		AttachCommonToRenderable(pRenderable);
		m_alphaTestMode = defaultAlphaTestMode;
		m_finalBlendMode = defaultFinalBlendMode;
		m_zWrite = defaultzWrite;
	}
	return !bMaterialInvalid;
}














// Draws an object with this material in the current render pass. The displacement frame is picked in the normal
// pass and in the alpha-tested shadow and depth passes.
void TRndMaterial_DisplacedNormalMap::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110838c0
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



// FUNCTION: SHH 0x11084230 ??_GTRndMaterial_DisplacedNormalMap@@UAEPAXI@Z



// FUNCTION: SHH 0x11082060 static LoadMaterialShaders
// FUNCTION: SHH 0x11082c00 static UnloadMaterialShaders
// FUNCTION: SHH 0x11083a10 static SetMaterialShaders
