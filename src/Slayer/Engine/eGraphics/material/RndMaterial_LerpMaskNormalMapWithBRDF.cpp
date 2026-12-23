#include "RenderAPI.h"
#include "RndMaterial_LerpMaskNormalMapWithBRDF.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "Geometry/rndRenderable.h"
#include "RndDriver_DX9.hpp"
#include "RndMaterial.hpp"
#include "../VisualHints/RndVisualHint_AddLight.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_Tint.h"
#include "../VisualHints/RndVisualHint_UVMod.h"
#include "Scene/RndCamera.hpp"
#include "System/RndDisplayManager.h"











// Starts with white color multipliers and both normal maps at full strength.
TRndMaterial_LerpMaskNormalMapWithBRDF::TRndMaterial_LerpMaskNormalMapWithBRDF() // FUNCTION: SHH 0x110a73a0
{
	m_type = RND_MATERIAL_LERPMASKNORMALMAPWITHBRDF;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	for (unsigned int i = 0; i < 2; ++i)
		m_diffuseMultiplier[i].r = m_diffuseMultiplier[i].g = m_diffuseMultiplier[i].b = m_diffuseMultiplier[i].a = 1.0f;
	for (unsigned int i = 0; i < 2; ++i)
		m_specularMultiplier[i].r = m_specularMultiplier[i].g = m_specularMultiplier[i].b = m_specularMultiplier[i].a = 1.0f;
	for (unsigned int i = 0; i < 2; ++i)
		m_parallaxScale[i] = 1.0f;
	for (unsigned int i = 0; i < 2; ++i)
		m_normalMapScale[i] = 1.0f;
	m_textureReadMask.r = m_textureReadMask.g = m_textureReadMask.b = 0.0f;
	m_textureReadMask.a = 1.0f;
	m_textureReadMaskWasHinted = false;











}


// Nothing to release beyond the base material.
TRndMaterial_LerpMaskNormalMapWithBRDF::~TRndMaterial_LerpMaskNormalMapWithBRDF() // FUNCTION: SHH 0x110a7600
{

}

// Loads the "M_LMASKNMWBRDF" shaders, with separate ones for the alpha-tested shadow and depth passes, whose
// alpha the mask blends from two textures.
void TRndMaterial_LerpMaskNormalMapWithBRDF::LoadShaders() // FUNCTION: SHH 0x110a7620
{
	LOAD_MASK_MATERIAL_SHADERS("M_LMASKNMWBRDF", "M_LMASKNMWBRDF_S", "M_LMASKNMWBRDF_ZPP");
}







// Drops one reference to the masked BRDF normal map shaders and releases them with the last one.
void TRndMaterial_LerpMaskNormalMapWithBRDF::UnloadShaders() // FUNCTION: SHH 0x110a8450
{
	UnloadMaterialShaders();
}

// Loads the common settings, then two color multipliers, normal map strength and parallax scale for each layer.
// Class version 2 added a mask channel, but the shaders always read the red one.
void TRndMaterial_LerpMaskNormalMapWithBRDF::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110a8650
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

	if (m_classVersion > 1)
	{
		m_textureReadMask = TRndColorConvert(pData);
		pData += 4;
	}

	delete[] static_cast<char*>(pParameterBlock);
}
// Makes this the active material; the normal pass uses the mask's U address mode for both of its axes.
void TRndMaterial_LerpMaskNormalMapWithBRDF::Enable() // FUNCTION: SHH 0x110a88a0
{
	const TRndMode mode = TRndDriver::GetRenderMode();
	float normalAndParallaxScale0[2];
	float normalAndParallaxScale1[2];
	float mEnableParallaxSelfIllum[4];

	EnableCommon(mode, 0, 1, 211, 94);

	if (mode == RND_MODE_NORMAL && m_pTextures)
	{
		s_pLastTexture = m_pTextures[0].GetPtr();

		SetTexture2D(0, m_pTextures[0].GetPtr(), m_pUAddressModes[0], m_pVAddressModes[0]);
		SetTexture2D(1, m_pTextures[1].GetPtr(), m_pUAddressModes[1], m_pVAddressModes[1]);
		SetTexture2D(2, m_pTextures[2].GetPtr(), m_pUAddressModes[2], m_pVAddressModes[2]);
		SetTexture2D(3, m_pTextures[3].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
		SetTexture2D(4, m_pTextures[4].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
		SetTexture2D(5, m_pTextures[5].GetPtr(), m_pUAddressModes[5], m_pVAddressModes[5]);
		SetTexture2D(6, m_pTextures[6].GetPtr(), m_pUAddressModes[6], m_pVAddressModes[6]);
		SetTexture2D(7, m_pTextures[7].GetPtr(), m_pUAddressModes[7], m_pVAddressModes[7]);
		SetTexture2D(8, m_pTextures[8].GetPtr(), m_pUAddressModes[8], m_pUAddressModes[8]);

		TRndDriver::SetPixelShaderConstant(104, &m_diffuseMultiplier[0].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(107, &m_diffuseMultiplier[1].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(105, &m_specularMultiplier[0].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(108, &m_specularMultiplier[1].r, 0, 1, 1);

		normalAndParallaxScale0[0] = m_normalMapScale[0];
		normalAndParallaxScale0[1] = m_parallaxScale[0];
		TRndDriver::SetPixelShaderConstant(106, normalAndParallaxScale0, 0, 1, 1);
		normalAndParallaxScale1[0] = m_normalMapScale[1];
		normalAndParallaxScale1[1] = m_parallaxScale[1];
		TRndDriver::SetPixelShaderConstant(109, normalAndParallaxScale1, 0, 1, 1);

		if (!m_pTextures[1]->m_containsOnlyColor)
			mEnableParallaxSelfIllum[0] = 1.0f;
		else
			mEnableParallaxSelfIllum[0] = 0.0f;
		if (!m_pTextures[6]->m_containsOnlyColor)
			mEnableParallaxSelfIllum[1] = 1.0f;
		else
			mEnableParallaxSelfIllum[1] = 0.0f;
		TRndDriver::SetPixelShaderConstant(99, mEnableParallaxSelfIllum, 0, 1, 1);

		if (!m_textureReadMaskWasHinted)
			TRndDriver::SetPixelShaderConstant(110, &m_textureReadMask.r, 0, 1, 1);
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
		TRndDriver::DisableTexture(7);
		TRndDriver::DisableTexture(8);
		if (m_pTextures)
		{
			SetTexture2D(5, m_pTextures[5].GetPtr(), m_pUAddressModes[5], m_pVAddressModes[5]);
			SetTexture2D(8, m_pTextures[8].GetPtr(), m_pUAddressModes[8], m_pVAddressModes[8]);
		}
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
	}
}
































// Sets the object's opaque and depth pre-pass flags to suit this material.
void TRndMaterial_LerpMaskNormalMapWithBRDF::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110a90c0
{
	AttachCommonToRenderable(pRenderable);
}



// Does nothing; the object keeps the flags from AttachToRenderable().
void TRndMaterial_LerpMaskNormalMapWithBRDF::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110a90e0
{

}










// Applies the object's ambient light, tint, UV and texture hints and returns the light counts to use. A texture
// hint for slot 8 replaces the mask that blends the layers.
inline void TRndMaterial_LerpMaskNormalMapWithBRDF::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x110a9af0
{
#define RND_VISUALHINT_PROCESS_TEXTUREREADMASK
#include "RndVisualHintProcess.hpp"
#undef RND_VISUALHINT_PROCESS_TEXTUREREADMASK
}
// Draws an object with both masked layers in the current render pass; only the normal pass applies its hints.
void TRndMaterial_LerpMaskNormalMapWithBRDF::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110a90f0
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


















// FUNCTION: SHH 0x110a9ab0 ??_GTRndMaterial_LerpMaskNormalMapWithBRDF@@UAEPAXI@Z

// FUNCTION: SHH 0x110a8460 static UnloadMaterialShaders
// FUNCTION: SHH 0x110a78c0 static LoadMaterialShaders
// FUNCTION: SHH 0x110a9210 static SetMaterialShaders
