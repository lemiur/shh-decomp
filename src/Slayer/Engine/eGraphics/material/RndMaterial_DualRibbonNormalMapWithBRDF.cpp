#include "RenderAPI.h"
#include "RndMaterial_DualRibbonNormalMapWithBRDF.h"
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




// Starts with white color multipliers and all scales at 1. The specular color, parallax scale and blend scale
// exist for the first layer only.
TRndMaterial_DualRibbonNormalMapWithBRDF::TRndMaterial_DualRibbonNormalMapWithBRDF() // FUNCTION: SHH 0x11088f70
{
	m_type = RND_MATERIAL_DUALRIBBONNORMALMAPWITHBRDF;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	for (unsigned int i = 0; i < 2; ++i)
	{
		m_diffuseMultiplier[i].r = m_diffuseMultiplier[i].g = m_diffuseMultiplier[i].b = m_diffuseMultiplier[i].a = 1.0f;
		if (i != 1)
			m_specularMultiplier[i].r = m_specularMultiplier[i].g = m_specularMultiplier[i].b = m_specularMultiplier[i].a = 1.0f;
		m_normalMapScale[i] = 1.0f;
		if (i != 1)
		{
			m_parallaxScale[i] = 1.0f;
			m_texLerpScales[i] = 1.0f;
		}
	}
}





// Nothing to release beyond the base material.
TRndMaterial_DualRibbonNormalMapWithBRDF::~TRndMaterial_DualRibbonNormalMapWithBRDF() // FUNCTION: SHH 0x11089160
{
}


// Loads the "M_DRNMWBRDF" shader variants on the first call; later calls only add a reference.
void TRndMaterial_DualRibbonNormalMapWithBRDF::LoadShaders() // FUNCTION: SHH 0x11089180
{
	LoadMaterialShaders("M_DRNMWBRDF");
}



// Drops one reference to the dual ribbon shaders and releases them with the last one.
void TRndMaterial_DualRibbonNormalMapWithBRDF::UnloadShaders() // FUNCTION: SHH 0x11089d30
{
	UnloadMaterialShaders();
}

// Loads the common settings, then the color and normal map strength of both layers. Specular color, parallax
// scale and blend scale are read for the first layer only.
void TRndMaterial_DualRibbonNormalMapWithBRDF::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x11089f30
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	void* pParameterBlock = LoadParameterBlockFromArchive(archive);
	const float* pData = static_cast<const float*>(pParameterBlock);

	for (unsigned int i = 0; i < 2; ++i)
	{
		m_diffuseMultiplier[i] = TRndColorConvert(pData);
		m_diffuseMultiplier[i].a = 1.0f;
		pData += 4;
		if (i != 1)
		{
			m_specularMultiplier[i] = TRndColorConvert(pData);
			m_specularMultiplier[i].a = 1.0f;
			pData += 4;
		}
		m_normalMapScale[i] = *pData++;
		if (i != 1)
		{
			m_parallaxScale[i] = *pData++;
			m_texLerpScales[i] = *pData++;
		}
	}

	delete[] static_cast<char*>(pParameterBlock);
}
// Makes this the active material; the normal pass binds ten textures, for two layers and two ribbons.
void TRndMaterial_DualRibbonNormalMapWithBRDF::Enable() // FUNCTION: SHH 0x1108a140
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
		SetTexture2D(3, m_pTextures[3].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
		SetTexture2D(4, m_pTextures[4].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
		SetTexture2D(5, m_pTextures[5].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
		SetTexture2D(6, m_pTextures[6].GetPtr(), m_pUAddressModes[6], m_pVAddressModes[6]);
		SetTexture2D(7, m_pTextures[7].GetPtr(), m_pUAddressModes[7], m_pVAddressModes[7]);
		SetTexture2D(8, m_pTextures[8].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
		SetTexture2D(9, m_pTextures[9].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);

		TRndDriver::SetPixelShaderConstant(104, &m_diffuseMultiplier[0].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(105, &m_specularMultiplier[0].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(108, &m_diffuseMultiplier[1].r, 0, 1, 1);

		normalAndParallaxScale[0] = m_normalMapScale[0];
		normalAndParallaxScale[1] = m_parallaxScale[0];
		TRndDriver::SetPixelShaderConstant(106, normalAndParallaxScale, 0, 1, 1);
		normalAndParallaxScale[0] = m_normalMapScale[1];
		TRndDriver::SetPixelShaderConstant(109, normalAndParallaxScale, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(110, &m_texLerpScales[0], 0, 1, 1);

		if (!m_pTextures[1]->m_containsOnlyColor)
			mEnableParallaxSelfIllum[0] = 1.0f;
		else
			mEnableParallaxSelfIllum[0] = 0.0f;
		TRndDriver::SetPixelShaderConstant(99, mEnableParallaxSelfIllum, 0, 1, 1);
	}
	else
	{
		s_pLastTexture = 0;
		for (unsigned int i = 0; i < 12; ++i)
			TRndDriver::DisableTexture(i);
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
	}
}



































// Sets the object's opaque flag and always keeps it out of the depth pre-pass, whatever the blend mode.
void TRndMaterial_DualRibbonNormalMapWithBRDF::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1108a820
{
	AttachCommonToRenderable(pRenderable);
	pRenderable->DisableZPrePass();
}



// Does nothing; the object stays out of the depth pre-pass.
void TRndMaterial_DualRibbonNormalMapWithBRDF::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1108a860
{
}

// Applies the object's ambient light, tint, UV and texture hints and returns the light counts to use.
inline void TRndMaterial_DualRibbonNormalMapWithBRDF::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x1108b150
{
#include "RndVisualHintProcess.hpp"
}



// Draws an object with both ribbon layers in the current render pass. The normal pass applies its visual hints
// first. The shaders of this material do not support lightmaps.
void TRndMaterial_DualRibbonNormalMapWithBRDF::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1108a870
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


// FUNCTION: SHH 0x1108b110 ??_GTRndMaterial_DualRibbonNormalMapWithBRDF@@UAEPAXI@Z

// FUNCTION: SHH 0x110891a0 static LoadMaterialShaders
// FUNCTION: SHH 0x11089d40 static UnloadMaterialShaders
// FUNCTION: SHH 0x1108a980 static SetMaterialShaders
