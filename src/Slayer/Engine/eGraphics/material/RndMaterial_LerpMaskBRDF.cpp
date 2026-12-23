#include "RenderAPI.h"
#include "RndMaterial_LerpMaskBRDF.h"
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
















// Starts with white color multipliers for both layers and with the mask's alpha channel as the one that blends
// them.
TRndMaterial_LerpMaskBRDF::TRndMaterial_LerpMaskBRDF() // FUNCTION: SHH 0x1109fdc0
{
	m_type = RND_MATERIAL_LERPMASKBRDF;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	for (unsigned int i = 0; i < 2; ++i)
		m_diffuseMultiplier[i].r = m_diffuseMultiplier[i].g = m_diffuseMultiplier[i].b = m_diffuseMultiplier[i].a = 1.0f;
	for (unsigned int i = 0; i < 2; ++i)
		m_specularMultiplier[i].r = m_specularMultiplier[i].g = m_specularMultiplier[i].b = m_specularMultiplier[i].a = 1.0f;
	for (unsigned int i = 0; i < 2; ++i)
		m_parallaxScale[i] = 1.0f;
	m_textureReadMask.r = m_textureReadMask.g = m_textureReadMask.b = 0.0f;
	m_textureReadMask.a = 1.0f;
	m_textureReadMaskWasHinted = false;








}


// Nothing to release beyond the base material.
TRndMaterial_LerpMaskBRDF::~TRndMaterial_LerpMaskBRDF() // FUNCTION: SHH 0x1109fff0
{

}

// Loads the "M_LMASKBRDF" shaders. The alpha-tested shadow and depth passes get shaders of their own, because
// the mask blends the alpha of two textures.
void TRndMaterial_LerpMaskBRDF::LoadShaders() // FUNCTION: SHH 0x110a0010
{
	LOAD_MASK_MATERIAL_SHADERS("M_LMASKBRDF", "M_LMASKBRDF_S", "M_LMASKBRDF_ZPP");
}







// Drops one reference to the masked BRDF shaders and releases them with the last one.
void TRndMaterial_LerpMaskBRDF::UnloadShaders() // FUNCTION: SHH 0x110a0e40
{
	UnloadMaterialShaders();
}

// Loads the common settings, then two color multipliers and a parallax scale for each layer. Files newer than
// class version 1 also choose the mask channel for the normal pass; other passes always read the red one.
void TRndMaterial_LerpMaskBRDF::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110a1040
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
		m_parallaxScale[i] = *pData++;
	}

	if (m_classVersion > 1)
	{
		m_textureReadMask = *reinterpret_cast<const TRndColor*>(pData);
		pData += 4;
	}

	delete[] static_cast<char*>(pParameterBlock);
}
// Makes this the active material; in the normal pass, maps 4 and 5 use the address modes of maps 2 and 3.
void TRndMaterial_LerpMaskBRDF::Enable() // FUNCTION: SHH 0x110a1230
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
		SetTexture2D(2, m_pTextures[2].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
		SetTexture2D(3, m_pTextures[3].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
		SetTexture2D(4, m_pTextures[4].GetPtr(), m_pUAddressModes[2], m_pVAddressModes[2]);
		SetTexture2D(5, m_pTextures[5].GetPtr(), m_pUAddressModes[3], m_pVAddressModes[3]);
		SetTexture2D(6, m_pTextures[6].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
		SetTexture2D(7, m_pTextures[7].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
		SetTexture2D(8, m_pTextures[8].GetPtr(), RND_UVADDRESS_WRAP, RND_UVADDRESS_WRAP);

		TRndDriver::SetPixelShaderConstant(104, &m_diffuseMultiplier[0].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(107, &m_diffuseMultiplier[1].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(105, &m_specularMultiplier[0].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(108, &m_specularMultiplier[1].r, 0, 1, 1);

		normalAndParallaxScale0[0] = 0.0f;
		normalAndParallaxScale0[1] = m_parallaxScale[0];
		TRndDriver::SetPixelShaderConstant(106, normalAndParallaxScale0, 0, 1, 1);
		normalAndParallaxScale1[0] = 0.0f;
		normalAndParallaxScale1[1] = m_parallaxScale[1];
		TRndDriver::SetPixelShaderConstant(109, normalAndParallaxScale1, 0, 1, 1);

		if (!m_pTextures[1]->m_containsOnlyColor)
			mEnableParallaxSelfIllum[0] = 1.0f;
		else
			mEnableParallaxSelfIllum[0] = 0.0f;
		if (!m_pTextures[5]->m_containsOnlyColor)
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
			SetTexture2D(4, m_pTextures[4].GetPtr(), m_pUAddressModes[4], m_pVAddressModes[4]);
			SetTexture2D(8, m_pTextures[8].GetPtr(), m_pUAddressModes[8], m_pVAddressModes[8]);
		}
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
	}
}





























// Sets the object's opaque and depth pre-pass flags to suit this material.
void TRndMaterial_LerpMaskBRDF::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110a19a0
{
	AttachCommonToRenderable(pRenderable);
}



// Does nothing; the object keeps the flags from AttachToRenderable().
void TRndMaterial_LerpMaskBRDF::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110a19c0
{

}








// Applies the object's hints and returns the light counts to use. A texture hint also chooses the mask channel,
// and that choice stays in effect for the following objects until the next Enable().
inline void TRndMaterial_LerpMaskBRDF::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x110a2380
{
#define RND_VISUALHINT_PROCESS_TEXTUREREADMASK
#include "RndVisualHintProcess.hpp"
#undef RND_VISUALHINT_PROCESS_TEXTUREREADMASK
}
// Draws an object with both masked layers in the current render pass; only the normal pass applies its hints.
void TRndMaterial_LerpMaskBRDF::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110a19d0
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


















// FUNCTION: SHH 0x110a2340 ??_GTRndMaterial_LerpMaskBRDF@@UAEPAXI@Z

// FUNCTION: SHH 0x110a0e50 static UnloadMaterialShaders
// FUNCTION: SHH 0x110a02b0 static LoadMaterialShaders
// FUNCTION: SHH 0x110a1af0 static SetMaterialShaders
