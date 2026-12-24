#include "RenderAPI.h"
#include "RndMaterial_LerpMaskSkin.h"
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
// X360 RndVisualHint_Texture.h:29-31. This is the sole caller of the inline accessor.
inline TRndColor& TRndVisualHintP_Texture::GetTextureReadMask()
{
	return m_textureReadMask;
}






// Starts with white multipliers, black subsurface and bruise colors, and no rim light. The specular powers are
// only set by loading.
TRndMaterial_LerpMaskSkin::TRndMaterial_LerpMaskSkin() // FUNCTION: SHH 0x110aaed0
{
	m_type = RND_MATERIAL_LERPMASKSKIN;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	for (unsigned int i = 0; i < 2; ++i)
	{
		m_diffuseMultiplier[i].r = m_diffuseMultiplier[i].g = m_diffuseMultiplier[i].b = m_diffuseMultiplier[i].a = 1.0f;
		m_specularMultiplier[i].r = m_specularMultiplier[i].g = m_specularMultiplier[i].b = m_specularMultiplier[i].a = 1.0f;
		m_parallaxScale[i] = 1.0f;
		m_normalMapScale[i] = 1.0f;
		m_subsurfaceColor[i].r = m_subsurfaceColor[i].g = m_subsurfaceColor[i].b = 0.0f;
		m_subsurfaceColor[i].a = 1.0f;
		m_subsurfaceWidth[i] = 0.0f;
		m_rimPower[i] = 1.0f;
		m_rimMagnitude[i] = 0.0f;
		m_subsurfacePowers[i] = 1.0f;
		m_transmissionColor[i].r = m_transmissionColor[i].g = m_transmissionColor[i].b = m_transmissionColor[i].a = 1.0f;
		m_rimColor[i].r = m_rimColor[i].g = m_rimColor[i].b = m_rimColor[i].a = 1.0f;
	}
	m_shadowBiasFade[0] = 0.0f;
	m_shadowBiasFade[1] = 0.0f;
	m_textureReadMask.r = m_textureReadMask.g = m_textureReadMask.b = 0.0f;
	m_textureReadMask.a = 1.0f;
	m_bruiseColor.r = m_bruiseColor.g = m_bruiseColor.b = 0.0f;
	m_bruiseColor.a = 1.0f;
	m_textureReadMaskWasHinted = false;
}
















// Nothing to release beyond the base material.
TRndMaterial_LerpMaskSkin::~TRndMaterial_LerpMaskSkin() // FUNCTION: SHH 0x110ab2f0
{
}
// Loads the "M_LMASKSKIN" shaders, with separate ones for the alpha-tested shadow and depth passes.
void TRndMaterial_LerpMaskSkin::LoadShaders() // FUNCTION: SHH 0x110ab310
{
	LOAD_MASK_MATERIAL_SHADERS("M_LMASKSKIN", "M_LMASKSKIN_S", "M_LMASKSKIN_ZPP");
}









// Drops one reference to the skin shaders and releases them with the last one.
void TRndMaterial_LerpMaskSkin::UnloadShaders() // FUNCTION: SHH 0x110ac140
{
	UnloadMaterialShaders();
}

// Loads the skin settings of both layers. Most of layer 2 is turned into differences from layer 1; the shader
// adds them back for all but the transmission color. The shadow bias and fade in the file are overruled.
void TRndMaterial_LerpMaskSkin::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110ac340
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	const unsigned char* block = static_cast<const unsigned char*>(LoadParameterBlockFromArchive(archive));
	const unsigned char* runner = block;

	for (int i = 0; i < 2; ++i)
	{
		m_diffuseMultiplier[i] = TRndColorConvert(reinterpret_cast<const float*>(runner));
		m_diffuseMultiplier[i].a = 1.0f;
		runner += sizeof(TRndColor);
		m_specularMultiplier[i] = TRndColorConvert(reinterpret_cast<const float*>(runner));
		m_specularMultiplier[i].a = 1.0f;
		runner += sizeof(TRndColor);
		m_normalMapScale[i] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
		m_parallaxScale[i] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
	}

	m_textureReadMask = TRndColorConvert(reinterpret_cast<const float*>(runner));
	runner += sizeof(TRndColor);
	m_bruiseColor = TRndColorConvert(reinterpret_cast<const float*>(runner));
	runner += sizeof(TRndColor);

	for (int i = 0; i < 2; ++i)
	{
		m_specularPower[i] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
		m_subsurfaceColor[i] = TRndColorConvert(reinterpret_cast<const float*>(runner));
		runner += sizeof(TRndColor);
		m_subsurfaceWidth[i] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
		m_rimPower[i] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
		m_rimMagnitude[i] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
		m_subsurfacePowers[i] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
		m_transmissionColor[i] = TRndColorConvert(reinterpret_cast<const float*>(runner));
		runner += sizeof(TRndColor);
	}

	if (m_classVersion >= 2)
	{
		m_rimColor[0] = TRndColorConvert(reinterpret_cast<const float*>(runner));
		runner += sizeof(TRndColor);
		m_rimColor[1] = TRndColorConvert(reinterpret_cast<const float*>(runner));
		runner += sizeof(TRndColor);
	}

	if (m_classVersion >= 3)
	{
		m_shadowBiasFade[0] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
		m_shadowBiasFade[1] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
	}

	// The PC build applies these defaults even after reading version 3 values.
	m_shadowBiasFade[0] = 6.0f;
	m_shadowBiasFade[1] = 6.0f;

	if (m_specularPower[0] < 0.5)
		m_specularPower[0] = 0.5f;
	if (m_specularPower[1] < 0.5)
		m_specularPower[1] = 0.5f;
	if (m_subsurfacePowers[0] < 0.5)
		m_subsurfacePowers[0] = 0.5f;
	if (m_subsurfacePowers[1] < 0.5)
		m_subsurfacePowers[1] = 0.5f;
	if (m_rimPower[0] < 0.5)
		m_rimPower[0] = 0.5f;
	if (m_rimPower[1] < 0.5)
		m_rimPower[1] = 0.5f;

	m_diffuseMultiplier[1].r -= m_diffuseMultiplier[0].r;
	m_diffuseMultiplier[1].g -= m_diffuseMultiplier[0].g;
	m_diffuseMultiplier[1].b -= m_diffuseMultiplier[0].b;
	m_specularMultiplier[1].r -= m_specularMultiplier[0].r;
	m_specularMultiplier[1].g -= m_specularMultiplier[0].g;
	m_specularMultiplier[1].b -= m_specularMultiplier[0].b;
	m_parallaxScale[1] -= m_parallaxScale[0];
	m_specularPower[1] -= m_specularPower[0];
	m_subsurfaceColor[1].r -= m_subsurfaceColor[0].r;
	m_subsurfaceColor[1].g -= m_subsurfaceColor[0].g;
	m_subsurfaceColor[1].b -= m_subsurfaceColor[0].b;
	m_subsurfaceColor[1].a -= m_subsurfaceColor[0].a;
	m_subsurfaceWidth[1] -= m_subsurfaceWidth[0];
	m_rimPower[1] -= m_rimPower[0];
	m_rimMagnitude[1] -= m_rimMagnitude[0];
	m_subsurfacePowers[1] -= m_subsurfacePowers[0];
	m_transmissionColor[1].r -= m_transmissionColor[0].r;
	m_transmissionColor[1].g -= m_transmissionColor[0].g;
	m_transmissionColor[1].b -= m_transmissionColor[0].b;
	m_transmissionColor[1].a -= m_transmissionColor[0].a;
	m_rimColor[1].r -= m_rimColor[0].r;
	m_rimColor[1].g -= m_rimColor[0].g;
	m_rimColor[1].b -= m_rimColor[0].b;
	m_rimColor[1].a -= m_rimColor[0].a;

	delete[] reinterpret_cast<const char*>(block);
}
























































































































// Makes this the active material and passes the skin settings to the shader: bruise, subsurface, rim and
// transmission colors, and a fixed shadow bias and fade. The second specular power is already a difference from
// the first here, but is still raised to at least 1. Shadow and depth passes keep only the textures that supply
// their alpha.
void TRndMaterial_LerpMaskSkin::Enable() // FUNCTION: SHH 0x110ad0a0
{
	const TRndMode mode = TRndDriver::GetRenderMode();
	float normalAndParallaxScale0[2];
	float normalAndParallaxScale1[2];
	float mEnableParallaxSelfIllum[4];

	EnableCommon(mode, 0, 1, 211, 94);

	if (mode == RND_MODE_NORMAL && m_pTextures)
	{
		s_pLastTexture = m_pTextures[0].GetPtr();

		for (int i = 0; i <= 8; ++i)
			SetTexture2D(i, m_pTextures[i].GetPtr(), m_pUAddressModes[i], m_pVAddressModes[i]);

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
		if (!m_pTextures[4]->m_containsOnlyColor)
			mEnableParallaxSelfIllum[1] = 1.0f;
		else
			mEnableParallaxSelfIllum[1] = 0.0f;
		TRndDriver::SetPixelShaderConstant(99, mEnableParallaxSelfIllum, 0, 1, 1);

		TRndDriver::SetPixelShaderConstant(110, &m_textureReadMask.r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(111, &m_bruiseColor.r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(112, &m_subsurfaceColor[0].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(113, &m_subsurfaceColor[1].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(114, m_subsurfaceWidth, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(116, m_rimPower, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(117, m_rimMagnitude, 0, 1, 1);

		if (m_specularPower[0] < 1.0)
			m_specularPower[0] = 1.0f;
		if (m_specularPower[1] < 1.0)
			m_specularPower[1] = 1.0f;
		TRndDriver::SetPixelShaderConstant(115, m_specularPower, 0, 1, 1);

		TRndDriver::SetPixelShaderConstant(118, m_subsurfacePowers, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(119, &m_transmissionColor[0].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(120, &m_transmissionColor[1].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(121, &m_rimColor[0].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(122, &m_rimColor[1].r, 0, 1, 1);

		static float fade = 3.0f;
		static float bias = 3.5f;
		m_shadowBiasFade[0] = -bias - fade;
		m_shadowBiasFade[1] = fade;
		TRndDriver::SetPixelShaderConstant(123, m_shadowBiasFade, 0, 1, 1);
	}
	else
	{
		s_pLastTexture = 0;
		for (int i = 0; i <= 8; ++i)
			TRndDriver::DisableTexture(i);
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
		if (m_pTextures)
		{
			SetTexture2D(3, m_pTextures[3].GetPtr(), m_pUAddressModes[3], m_pVAddressModes[3]);
			SetTexture2D(8, m_pTextures[8].GetPtr(), m_pUAddressModes[8], m_pVAddressModes[8]);
		}
	}
}
// Sets the object's opaque and depth pre-pass flags to suit this material.
void TRndMaterial_LerpMaskSkin::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110adad0
{
	AttachCommonToRenderable(pRenderable);
}



// Does nothing; the object keeps the flags from AttachToRenderable().
void TRndMaterial_LerpMaskSkin::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110adaf0
{
}

































































// Applies the object's hints and returns the light counts to use. The material's own mask is bound first, so a
// mask that a texture hint gave to the last object does not carry over; a hint's choice of mask channel is
// overruled. Also passes on the factors that turn the projectors' shadow map depths into distances.
inline void TRndMaterial_LerpMaskSkin::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x110ae910
{
	if (m_pTextures)
		SetTexture2D(8, m_pTextures[8].GetPtr(), m_pUAddressModes[8], m_pVAddressModes[8]);


	TRndDriver::SetPixelShaderConstant(110, &m_textureReadMask.r, 0, 1, 1);

#define RND_VISUALHINT_PROCESS_TEXTUREREADMASK
#include "RndVisualHintProcess.hpp"
#undef RND_VISUALHINT_PROCESS_TEXTUREREADMASK

	TRndDriver::SetPixelShaderConstant(110, &m_textureReadMask.r, 0, 1, 1);

	TVector4 shadowAttenuationParams[5];
	for (int i = 0; i < 5; ++i)
		shadowAttenuationParams[i] = TRndMaterial::s_lightShadowAttenuationFactors[i];
	TRndDriver::SetPixelShaderConstant(124, &shadowAttenuationParams[0].x, 0, 5, 1);
}
// Binds the material's mask, or the textures from the object's hints, for alpha-tested shadow and depth passes.
inline void TRndMaterial_LerpMaskSkin::ProcessVisualHintsShadowPass(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b0030
{
	if (m_pTextures)
	{
		SetTexture2D(8, m_pTextures[8].GetPtr(), m_pUAddressModes[8], m_pVAddressModes[8]);
	}
	TRndDriver::SetPixelShaderConstant(110, &m_textureReadMask.r, 0, 1, 1);

	TRndVisualHint* pHint = pRenderable->m_visualHints[0].m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].m_pNext;
	while (pHint)
	{
		switch (pHint->GetType())
		{
		case RND_VISUALHINT_TEXTURE:
		{
			TRndVisualHintP_Texture* pTextureHint = static_cast<TRndVisualHintP_Texture*>(pHint);
			if (!pTextureHint->m_bSetVertexSampler)
				TRndDriver::SetTexture(pTextureHint->m_samplerIndex, pTextureHint->m_pTexture.GetPtr());
			TRndDriver::SetPixelShaderConstant(110, &pTextureHint->GetTextureReadMask().r, 0, 1, 1);
			m_textureReadMaskWasHinted = true;
			break;
		}
		}
		pHint = pHint->m_pNext;
	}

	TRndDriver::SetPixelShaderConstant(110, &m_textureReadMask.r, 0, 1, 1);
}
// Draws skin in the current render pass; texture hints also apply in the alpha-tested shadow and depth passes.
void TRndMaterial_LerpMaskSkin::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110adb00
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
	m_textureReadMaskWasHinted = false;
}

// FUNCTION: SHH 0x110ae8d0 ??_ETRndMaterial_LerpMaskSkin@@UAEPAXI@Z
// FUNCTION: SHH 0x110ab5b0 static LoadMaterialShaders
// FUNCTION: SHH 0x110ac150 static UnloadMaterialShaders
// FUNCTION: SHH 0x110adc60 static SetMaterialShaders
