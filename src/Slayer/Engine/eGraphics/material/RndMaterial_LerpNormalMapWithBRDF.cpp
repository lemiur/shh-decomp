#include "RenderAPI.h"
#include "RndMaterial_LerpNormalMapWithBRDF.h"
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








// Starts with white tints and full normal map and parallax scales for both layers. The blend starts at 0, which
// shows only the first layer.
TRndMaterial_LerpNormalMapWithBRDF::TRndMaterial_LerpNormalMapWithBRDF() // FUNCTION: SHH 0x110b3820
{
	m_type = RND_MATERIAL_LERPNORMALMAPWITHBRDF;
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


// The textures are released by the base class; there is nothing else to free.
TRndMaterial_LerpNormalMapWithBRDF::~TRndMaterial_LerpNormalMapWithBRDF() // FUNCTION: SHH 0x110b3a00
{

}


// Loads the M_LNMWBRDF shaders the first time it is called; later calls only count another user.
void TRndMaterial_LerpNormalMapWithBRDF::LoadShaders() // FUNCTION: SHH 0x110b3a20
{
	LoadMaterialShaders("M_LNMWBRDF");
}



// Gives up one use of the M_LNMWBRDF shaders; the last one releases them.
void TRndMaterial_LerpNormalMapWithBRDF::UnloadShaders() // FUNCTION: SHH 0x110b45d0
{
	UnloadMaterialShaders();
}

// Loads the common material settings, then the tints, normal map scale and parallax scale of each of the two
// layers.
void TRndMaterial_LerpNormalMapWithBRDF::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110b47d0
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

	delete[] static_cast<char*>(pParameterBlock);
}
// Binds all textures except the second layer's two BRDF maps, or sets up a depth or shadow map pass.
void TRndMaterial_LerpNormalMapWithBRDF::Enable() // FUNCTION: SHH 0x110b49b0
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
			SetTexture2D(blendLayer * 3 + 3, m_pTextures[blendLayer * 3 + 3].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
			SetTexture2D(blendLayer * 3 + 4, m_pTextures[blendLayer * 3 + 4].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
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

		if (!m_pTextures[1]->m_containsOnlyColor)
			mEnableParallaxSelfIllum[0] = 1.0f;
		else
			mEnableParallaxSelfIllum[0] = 0.0f;
		if (!m_pTextures[6]->m_containsOnlyColor)
			mEnableParallaxSelfIllum[1] = 1.0f;
		else
			mEnableParallaxSelfIllum[1] = 0.0f;
		TRndDriver::SetPixelShaderConstant(99, mEnableParallaxSelfIllum, 0, 1, 1);
	}
	else
	{
		s_pLastTexture = 0;
		for (unsigned int i = 0; i < 10; ++i)
			TRndDriver::DisableTexture(i);
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
	}
}
























// Sets the material's render flags on the renderable and keeps it out of the depth pre-pass.
void TRndMaterial_LerpNormalMapWithBRDF::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b4f30
{
	AttachCommonToRenderable(pRenderable);

	pRenderable->DisableZPrePass();
}


// Does nothing; attaching leaves no state that has to be undone.
void TRndMaterial_LerpNormalMapWithBRDF::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b4f70
{

}















// Uploads the tints, UV transforms and light counts for one renderable, taking its visual hints into account. A
// lerp hint replaces the initial blend between the two layers.
inline void TRndMaterial_LerpNormalMapWithBRDF::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x110b57f0
{
#define RND_VISUALHINT_PROCESS_LERP
#include "RndVisualHintProcess.hpp"
#undef RND_VISUALHINT_PROCESS_LERP
}
// Draws one renderable with the shaders that fit its geometry type and the lights that reach it.
void TRndMaterial_LerpNormalMapWithBRDF::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b4f80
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


















// FUNCTION: SHH 0x110b57b0 ??_GTRndMaterial_LerpNormalMapWithBRDF@@UAEPAXI@Z

// FUNCTION: SHH 0x110b3a40 static LoadMaterialShaders
// FUNCTION: SHH 0x110b45e0 static UnloadMaterialShaders
// FUNCTION: SHH 0x110b5090 static SetMaterialShaders
