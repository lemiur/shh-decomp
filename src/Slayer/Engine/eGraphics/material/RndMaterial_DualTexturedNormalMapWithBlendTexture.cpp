#include "RenderAPI.h"
#include "RndMaterial_DualTexturedNormalMapWithBlendTexture.h"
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




// Starts with white color multipliers and the normal map at full strength. The specular power is only set by
// loading.
TRndMaterial_DualTexturedNormalMapWithBlendTexture::TRndMaterial_DualTexturedNormalMapWithBlendTexture() // FUNCTION: SHH 0x1108f510
{
	m_type = RND_MATERIAL_DUALTEXTUREDNORMALMAPWITHBLENDTEXTURE;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_parallaxScale = 1.0f;
}




// Nothing to release beyond the base material.
TRndMaterial_DualTexturedNormalMapWithBlendTexture::~TRndMaterial_DualTexturedNormalMapWithBlendTexture() // FUNCTION: SHH 0x1108f670
{
}



// Loads the "M_DTNMWBT" shader variants on the first call; later calls only add a reference.
void TRndMaterial_DualTexturedNormalMapWithBlendTexture::LoadShaders() // FUNCTION: SHH 0x1108f690
{
	LoadMaterialShaders("M_DTNMWBT");
}



// Drops one reference to the blend texture shaders and releases them with the last one.
void TRndMaterial_DualTexturedNormalMapWithBlendTexture::UnloadShaders() // FUNCTION: SHH 0x11090240
{
	UnloadMaterialShaders();
}

// Loads the common settings, the two color multipliers, the normal map strength, the parallax scale and the
// specular power. The blend texture has no settings of its own.
void TRndMaterial_DualTexturedNormalMapWithBlendTexture::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x11090440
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
	m_specularPower = *pData;

	delete[] static_cast<char*>(pParameterBlock);
}
// Makes this the active material; the normal pass binds the blend texture to slot 4, after the other four maps.
void TRndMaterial_DualTexturedNormalMapWithBlendTexture::Enable() // FUNCTION: SHH 0x110905e0
{
	const TRndMode mode = TRndDriver::GetRenderMode();
	float normalAndParallaxScale[2];
	float mEnableParallaxSelfIllum[4];

	EnableCommon(mode, 0, 1, 211, 94);

	if (mode == RND_MODE_NORMAL && m_pTextures)
	{
		s_pLastTexture = m_pTextures[0].GetPtr();

		SetTexture2D(0, m_pTextures[0].GetPtr(), m_pUAddressModes[0], m_pVAddressModes[0]);
		SetTexture2D(1, m_pTextures[1].GetPtr(), m_pUAddressModes[1], m_pVAddressModes[1]);
		SetTexture2D(2, m_pTextures[2].GetPtr(), m_pUAddressModes[2], m_pVAddressModes[2]);
		SetTexture2D(3, m_pTextures[3].GetPtr(), m_pUAddressModes[3], m_pVAddressModes[3]);
		SetTexture2D(4, m_pTextures[4].GetPtr(), m_pUAddressModes[4], m_pVAddressModes[4]);

		TRndDriver::SetPixelShaderConstant(104, &m_diffuseMultiplier.r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(105, &m_specularMultiplier.r, 0, 1, 1);

		normalAndParallaxScale[0] = m_normalMapScale;
		normalAndParallaxScale[1] = m_parallaxScale;
		TRndDriver::SetPixelShaderConstant(106, normalAndParallaxScale, 0, 1, 1);

		if (m_specularPower < 1.0)
			m_specularPower = 1.0f;
		TRndDriver::SetPixelShaderConstant(107, &m_specularPower, 0, 1, 1);

		if (!m_pTextures[2]->m_containsOnlyColor)
			mEnableParallaxSelfIllum[0] = 1.0f;
		else
			mEnableParallaxSelfIllum[0] = 0.0f;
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
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
	}
}

















// Sets the object's opaque and depth pre-pass flags to suit this material.
void TRndMaterial_DualTexturedNormalMapWithBlendTexture::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11090a60
{
	AttachCommonToRenderable(pRenderable);
}



// Does nothing; the object keeps the flags from AttachToRenderable().
void TRndMaterial_DualTexturedNormalMapWithBlendTexture::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11090a80
{
}

// Applies the object's ambient light, tint, UV and texture hints and returns the light counts to use.
inline void TRndMaterial_DualTexturedNormalMapWithBlendTexture::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x11091290
{
#include "RndVisualHintProcess.hpp"
}



// Draws an object with two diffuse layers and their blend texture in the current render pass. Visual hints and
// the lightmap are only applied in the normal pass.
void TRndMaterial_DualTexturedNormalMapWithBlendTexture::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11090a90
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


// FUNCTION: SHH 0x11091250 ??_GTRndMaterial_DualTexturedNormalMapWithBlendTexture@@UAEPAXI@Z

// FUNCTION: SHH 0x1108f6b0 static LoadMaterialShaders
// FUNCTION: SHH 0x11090250 static UnloadMaterialShaders
// FUNCTION: SHH 0x11090ba0 static SetMaterialShaders
