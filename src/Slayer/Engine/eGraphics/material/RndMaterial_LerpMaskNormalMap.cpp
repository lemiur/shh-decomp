#include "RenderAPI.h"
#include "RndMaterial_LerpMaskNormalMap.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "Geometry/rndRenderable.h"
#include "RndDriver_DX9.hpp"
#include "RndMaterial.hpp"
#include "../VisualHints/RndVisualHint_Lerp.h"
#include "../VisualHints/RndVisualHint_AddLight.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_Tint.h"
#include "../VisualHints/RndVisualHint_UVMod.h"
#include "Scene/RndCamera.hpp"
#include "System/RndDisplayManager.h"


















// Starts with white color multipliers, a specular power of 10 for both layers, and a blend that uses the full
// range of the mask.
TRndMaterial_LerpMaskNormalMap::TRndMaterial_LerpMaskNormalMap() // FUNCTION: SHH 0x110a3760
{
	m_type = RND_MATERIAL_LERPMASKNORMALMAP;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	for (unsigned int i = 0; i < 2; ++i)
	{
		m_diffuseMultiplier[i].r = m_diffuseMultiplier[i].g = m_diffuseMultiplier[i].b = m_diffuseMultiplier[i].a = 1.0f;
		m_specularMultiplier[i].r = m_specularMultiplier[i].g = m_specularMultiplier[i].b = m_specularMultiplier[i].a = 1.0f;
		m_parallaxScale[i] = 1.0f;
		m_normalMapScale[i] = 1.0f;
		m_specularPower[i] = 10.0f;
	}
	SetLerpThreshold(0.0f, 1.0f);
}







// Nothing to release beyond the base material.
TRndMaterial_LerpMaskNormalMap::~TRndMaterial_LerpMaskNormalMap() // FUNCTION: SHH 0x110a3950
{
}
// Loads the "M_LMASKNM" shaders, with separate ones for the alpha-tested shadow and depth passes.
void TRndMaterial_LerpMaskNormalMap::LoadShaders() // FUNCTION: SHH 0x110a3970
{
	LOAD_MASK_MATERIAL_SHADERS("M_LMASKNM", "M_LMASKNM_S", "M_LMASKNM_ZPP");
}










// Drops one reference to the masked normal map shaders and releases them with the last one.
void TRndMaterial_LerpMaskNormalMap::UnloadShaders() // FUNCTION: SHH 0x110a47a0
{
	UnloadMaterialShaders();
}

// Loads the common settings, then colors, normal map strength, parallax scale and specular power for each
// layer, and at the end the mask range that blends the layers.
void TRndMaterial_LerpMaskNormalMap::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110a49a0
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
		m_specularPower[i] = *pData++;
	}
	const float min = *pData++;
	const float range = *pData++;
	SetLerpThreshold(min, range);

	delete[] static_cast<char*>(pParameterBlock);
}











// Sets which mask values blend the layers: the second layer starts to appear above min and is complete at min +
// range. A range of 0 gives a hard edge at min, but if min is 0 as well, the second layer stays almost
// invisible. A negative range counts as 0.
void TRndMaterial_LerpMaskNormalMap::SetLerpThreshold(float min, float range) // FUNCTION: SHH 0x110a4be0
{
	if (range < 0.0)
		range = 0.0f;

	m_range = range;
	m_lerpThresholdMinRange[0] = min;
	if ((range < 0.0 ? -range : range) > 0.000001f)
		m_lerpThresholdMinRange[1] = 1.0 / range;
	else
	{
		m_lerpThresholdMinRange[1] = 256.0f;
		if (min == 0.0)
			m_lerpThresholdMinRange[1] = 1.0f / 256.0f;
	}
}
// Makes this the active material; shadow and depth passes keep the mask and second diffuse map for their alpha.
void TRndMaterial_LerpMaskNormalMap::Enable() // FUNCTION: SHH 0x110a4cd0
{
	const TRndMode mode = TRndDriver::GetRenderMode();
	float normalAndParallaxScale0[2];
	float normalAndParallaxScale1[2];
	float mEnableParallaxSelfIllum[4];
	float lerpParams[4];

	EnableCommon(mode, 0, 1, 211, 94);

	if (mode == RND_MODE_NORMAL && m_pTextures)
	{
		s_pLastTexture = m_pTextures[0].GetPtr();

		for (int i = 0; i < 7; ++i)
			SetTexture2D(i, m_pTextures[i].GetPtr(), m_pUAddressModes[i], m_pVAddressModes[i]);

		TRndDriver::SetPixelShaderConstant(104, &m_diffuseMultiplier[0].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(108, &m_diffuseMultiplier[1].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(105, &m_specularMultiplier[0].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(109, &m_specularMultiplier[1].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(107, &m_specularPower[0], 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(111, &m_specularPower[1], 0, 1, 1);

		normalAndParallaxScale0[0] = m_normalMapScale[0];
		normalAndParallaxScale0[1] = m_parallaxScale[0];
		TRndDriver::SetPixelShaderConstant(106, normalAndParallaxScale0, 0, 1, 1);
		normalAndParallaxScale1[0] = m_normalMapScale[1];
		normalAndParallaxScale1[1] = m_parallaxScale[1];
		TRndDriver::SetPixelShaderConstant(110, normalAndParallaxScale1, 0, 1, 1);

		if (!m_pTextures[1]->m_containsOnlyColor)
			mEnableParallaxSelfIllum[0] = 1.0f;
		else
			mEnableParallaxSelfIllum[0] = 0.0f;
		if (!m_pTextures[4]->m_containsOnlyColor)
			mEnableParallaxSelfIllum[1] = 1.0f;
		else
			mEnableParallaxSelfIllum[1] = 0.0f;
		TRndDriver::SetPixelShaderConstant(99, mEnableParallaxSelfIllum, 0, 1, 1);

		lerpParams[0] = 1.0f;
		lerpParams[1] = 0.0f;
		lerpParams[2] = 0.0f;
		lerpParams[3] = 0.0f;
		TRndDriver::SetPixelShaderConstant(112, lerpParams, 0, 1, 1);
	}
	else
	{
		s_pLastTexture = 0;
		TRndDriver::DisableTexture(0);
		TRndDriver::DisableTexture(1);
		TRndDriver::DisableTexture(2);
		TRndDriver::DisableTexture(3);
		TRndDriver::DisableTexture(4);
		TRndDriver::DisableTexture(5);
		TRndDriver::DisableTexture(6);
		if (m_pTextures)
		{
			SetTexture2D(3, m_pTextures[3].GetPtr(), m_pUAddressModes[3], m_pVAddressModes[3]);
			SetTexture2D(6, m_pTextures[6].GetPtr(), m_pUAddressModes[6], m_pVAddressModes[6]);
		}
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
	}
}




























// Sets the object's opaque and depth pre-pass flags to suit this material.
void TRndMaterial_LerpMaskNormalMap::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110a5360
{
	AttachCommonToRenderable(pRenderable);
}



// Does nothing; the object keeps the flags from AttachToRenderable().
void TRndMaterial_LerpMaskNormalMap::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110a5380
{
}
// Moves the mask threshold so that no second layer shows at blend amount 0 and all of it shows at 1.
inline void TRndMaterial_LerpMaskNormalMap::ProcessLerpVisualHint(TRndVisualHint* pHint, float* lerpValues)
{
	TRndVisualHint_Lerp* pLerpHint = static_cast<TRndVisualHint_Lerp*>(pHint);
	const float startThreshold = 1.0f;
	const float targetThreshold = 0.0 - m_range;
	lerpValues[0] = startThreshold + (targetThreshold - startThreshold) * pLerpHint->m_percentile;
}





















// Applies the object's hints and returns the light counts to use. A lerp hint moves the mask threshold, so that
// the second layer spreads over the object as its amount grows; without one, the material's own threshold is
// used.
inline void TRndMaterial_LerpMaskNormalMap::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x110a5d90
{
#define RND_VISUALHINT_PROCESS_LERPMASK
#include "RndVisualHintProcess.hpp"
#undef RND_VISUALHINT_PROCESS_LERPMASK
}
// Passes the mask threshold, moved by the object's lerp hint, to the alpha-tested shadow and depth shaders.
inline void TRndMaterial_LerpMaskNormalMap::ProcessVisualHintsShadowPass(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110a7260
{
	float lerpValues[2] = { m_lerpThresholdMinRange[0], m_lerpThresholdMinRange[1] };

	TRndVisualHint* pHint = pRenderable->m_visualHints[0].m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].GetHead();
	while (pHint)
	{
		switch (pHint->GetType())
		{
		case RND_VISUALHINT_LERP:
			ProcessLerpVisualHint(pHint, lerpValues);
			break;
		}
		pHint = pHint->m_pNext;
	}

	enum { LERP_THRESHOLD_REGISTER = 113 };
	TRndDriver::SetPixelShaderConstant(LERP_THRESHOLD_REGISTER, lerpValues, 0, 1, 1);
}

// Draws an object with both masked layers in the current render pass. The blend amount is applied in the normal
// pass and in the alpha-tested shadow and depth passes.
void TRndMaterial_LerpMaskNormalMap::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110a5390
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
	else if (mode == RND_MODE_ZPREPASS_ALPHA || mode == RND_MODE_SHADOWMAP_ALPHA || mode == RND_MODE_SHADOWMAP_ALPHA_DYNAMIC)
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


// FUNCTION: SHH 0x110a5d50 ??_ETRndMaterial_LerpMaskNormalMap@@UAEPAXI@Z
// FUNCTION: SHH 0x110a3c10 static LoadMaterialShaders
// FUNCTION: SHH 0x110a47b0 static UnloadMaterialShaders
// FUNCTION: SHH 0x110a54e0 static SetMaterialShaders
