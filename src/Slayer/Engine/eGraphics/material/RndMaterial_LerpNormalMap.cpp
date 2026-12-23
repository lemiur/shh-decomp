#include "RenderAPI.h"
#include "RndMaterial_LerpNormalMap.h"
#include "../../../Standard/StdMem_Track.h"
#include "Geometry/rndRenderable.h"
#include "RndMaterialShaders_DX9.hpp"
#include "Geometry/rndRenderable.h"
#include "RndDriver_DX9.hpp"
#include "RndMaterial.hpp"
#include "../VisualHints/RndVisualHint_AddLight.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_Tint.h"
#include "../VisualHints/RndVisualHint_UVMod.h"
#include "../VisualHints/RndVisualHint_Lerp.h"
#include "Scene/RndCamera.hpp"
#include "System/RndDisplayManager.h"







// Starts with white color multipliers, both normal maps at full strength, and only the first layer visible. The
// specular powers are only set by loading.
TRndMaterial_LerpNormalMap::TRndMaterial_LerpNormalMap() // FUNCTION: SHH 0x110b02a0
{
	m_type = RND_MATERIAL_LERPNORMALMAP;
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


// Nothing to release beyond the base material.
TRndMaterial_LerpNormalMap::~TRndMaterial_LerpNormalMap() // FUNCTION: SHH 0x110b0480
{

}


// Loads the "M_LNM" shader variants on the first call; later calls only add a reference.
void TRndMaterial_LerpNormalMap::LoadShaders() // FUNCTION: SHH 0x110b04a0
{
	LoadMaterialShaders("M_LNM");
}



// Drops one reference to the lerped normal map shaders and releases them with the last one.
void TRndMaterial_LerpNormalMap::UnloadShaders() // FUNCTION: SHH 0x110b1050
{
	UnloadMaterialShaders();
}

// Loads the common settings, then colors, normal map strength, parallax scale and specular power for each of
// the two layers.
void TRndMaterial_LerpNormalMap::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110b1250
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

	delete[] static_cast<char*>(pParameterBlock);
}
// Makes this the active material; the normal pass binds a diffuse, specular and normal map for each layer.
void TRndMaterial_LerpNormalMap::Enable() // FUNCTION: SHH 0x110b1450
{
	const TRndMode mode = TRndDriver::GetRenderMode();
	float normalAndParallaxScale[2];
	float mEnableParallaxSelfIllum[4];
	unsigned int blendLayer;

	EnableCommon(mode, 0, 1, 211, 94);

	if (mode == RND_MODE_NORMAL && m_pTextures)
	{
		s_pLastTexture = m_pTextures[0].GetPtr();

		for (blendLayer = 0; blendLayer < 2; ++blendLayer)
		{
			SetTexture2D(blendLayer * 3, m_pTextures[blendLayer * 3].GetPtr(), m_pUAddressModes[blendLayer * 3], m_pVAddressModes[blendLayer * 3]);
			SetTexture2D(blendLayer * 3 + 1, m_pTextures[blendLayer * 3 + 1].GetPtr(), m_pUAddressModes[blendLayer * 3 + 1], m_pVAddressModes[blendLayer * 3 + 1]);
			SetTexture2D(blendLayer * 3 + 2, m_pTextures[blendLayer * 3 + 2].GetPtr(), m_pUAddressModes[blendLayer * 3 + 2], m_pVAddressModes[blendLayer * 3 + 2]);
		}

		TRndDriver::SetPixelShaderConstant(104, &m_diffuseMultiplier[0].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(105, &m_specularMultiplier[0].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(108, &m_diffuseMultiplier[1].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(109, &m_specularMultiplier[1].r, 0, 1, 1);

		normalAndParallaxScale[0] = m_normalMapScale[0];
		normalAndParallaxScale[1] = m_parallaxScale[0];
		TRndDriver::SetPixelShaderConstant(106, normalAndParallaxScale, 0, 1, 1);
		normalAndParallaxScale[0] = m_normalMapScale[1];
		normalAndParallaxScale[1] = m_parallaxScale[1];
		TRndDriver::SetPixelShaderConstant(110, normalAndParallaxScale, 0, 1, 1);

		if (m_specularPower[0] < 1.0)
			m_specularPower[0] = 1.0f;
		TRndDriver::SetPixelShaderConstant(107, &m_specularPower[0], 0, 1, 1);
		if (m_specularPower[1] < 1.0)
			m_specularPower[1] = 1.0f;
		TRndDriver::SetPixelShaderConstant(111, &m_specularPower[1], 0, 1, 1);

		if (!m_pTextures[1]->m_containsOnlyColor)
			mEnableParallaxSelfIllum[0] = 1.0f;
		else
			mEnableParallaxSelfIllum[0] = 0.0f;
		if (!m_pTextures[4]->m_containsOnlyColor)
			mEnableParallaxSelfIllum[1] = 1.0f;
		else
			mEnableParallaxSelfIllum[1] = 0.0f;
		TRndDriver::SetPixelShaderConstant(99, mEnableParallaxSelfIllum, 0, 1, 1);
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
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
	}
}
















// Sets the object's opaque flag and always keeps it out of the depth pre-pass, whatever the blend mode.
void TRndMaterial_LerpNormalMap::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b1ad0
{
	AttachCommonToRenderable(pRenderable);

	pRenderable->DisableZPrePass();
}


// Does nothing; the object stays out of the depth pre-pass.
void TRndMaterial_LerpNormalMap::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b1b10
{

}
















// Applies the object's hints and returns the light counts to use. A lerp hint sets how far the first layer is
// blended into the second; without one, m_initialLerp is used.
inline void TRndMaterial_LerpNormalMap::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x110b23e0
{
#define RND_VISUALHINT_PROCESS_LERP
#include "RndVisualHintProcess.hpp"
#undef RND_VISUALHINT_PROCESS_LERP
}
// Draws an object with its two layers in the current render pass; only the normal pass applies its hints.
void TRndMaterial_LerpNormalMap::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b1b20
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

















// FUNCTION: SHH 0x110b23a0 ??_ETRndMaterial_LerpNormalMap@@UAEPAXI@Z

// FUNCTION: SHH 0x110b04c0 static LoadMaterialShaders
// FUNCTION: SHH 0x110b1060 static UnloadMaterialShaders
// FUNCTION: SHH 0x110b1c30 static SetMaterialShaders
