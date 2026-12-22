#include "RndMaterial_BRDF.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "RndMaterial.hpp"
#include "RndTexture.h"


#include "../VisualHints/RndVisualHint_AddLight.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_Tint.h"
#include "../VisualHints/RndVisualHint_UVMod.h"
#include "../Scene/RndCamera.hpp"
#include "../system/RndDisplayManager.h"
#include "../system/RndDriver.hpp"
#include "StdSimple.h"





TRndMaterial_BRDF::TRndMaterial_BRDF() // FUNCTION: SHH 0x1107e390
{
	m_type = RND_MATERIAL_BRDF;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_parallaxScale = 1.0f;
}





TRndMaterial_BRDF::~TRndMaterial_BRDF() // FUNCTION: SHH 0x1107e4e0
{
}




void TRndMaterial_BRDF::LoadShaders() // FUNCTION: SHH 0x1107e500
{
	LoadMaterialShaders("M_BRDF");
}




void TRndMaterial_BRDF::UnloadShaders() // FUNCTION: SHH 0x1107f0b0
{
	UnloadMaterialShaders();
}



void TRndMaterial_BRDF::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x1107f2b0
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
	m_parallaxScale = *pData;

	delete[] static_cast<char*>(pParameterBlock);
}




void TRndMaterial_BRDF::Enable() // FUNCTION: SHH 0x1107f410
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
		SetTexture2D(2, m_pTextures[2].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
		SetTexture2D(3, m_pTextures[3].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);

		TRndDriver::SetPixelShaderConstant(104, &m_diffuseMultiplier.r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(105, &m_specularMultiplier.r, 0, 1, 1);

		normalAndParallaxScale[1] = m_parallaxScale;
		TRndDriver::SetPixelShaderConstant(106, normalAndParallaxScale, 0, 1, 1);

		if (!m_pTextures[1]->m_containsOnlyColor)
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
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
	}
}














void TRndMaterial_BRDF::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1107f7a0
{
	AttachCommonToRenderable(pRenderable);
}



void TRndMaterial_BRDF::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1107f7c0
{
}

inline void TRndMaterial_BRDF::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x11080a50
{
#include "RndVisualHintProcess.hpp"
}






void TRndMaterial_BRDF::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1107f7d0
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


// FUNCTION: SHH 0x1107ff40 ??_ETRndMaterial_BRDF@@UAEPAXI@Z



















































inline void TRndMaterial::SetStaticShadowmap(unsigned int textureID, TRndTexture* pTexture) // FUNCTION: SHH 0x11080720
{
	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NULLSHADOWMAPS))
		TRndDriver::DisableTexture(textureID);
	else
		TRndDriver::SetTexture(textureID, pTexture);

	TRndDriver::SetSamplerState(textureID, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(textureID, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(textureID, RND_SMP_MAGFILTER, D3DTEXF_POINT);
	TRndDriver::SetSamplerState(textureID, RND_SMP_MINFILTER, D3DTEXF_POINT);
	TRndDriver::SetSamplerState(textureID, RND_SMP_MIPFILTER, D3DTEXF_NONE);
}

// FUNCTION: SHH 0x1107e520 static LoadMaterialShaders
// FUNCTION: SHH 0x1107f0c0 static UnloadMaterialShaders
// FUNCTION: SHH 0x1107f8e0 static SetMaterialShaders
