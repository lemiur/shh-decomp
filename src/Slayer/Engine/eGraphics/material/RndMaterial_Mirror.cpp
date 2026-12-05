#include "RndMaterial_Mirror.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../system/RndDriver.hpp"
#include "RndMaterial.hpp"

#include "../../../Standard/StdMathHomogeneousMatrix.h"
#include "../Scene/RndReflectionPlane.h"

#include "../VisualHints/RndVisualHint_AddLight.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_Tint.h"
#include "../VisualHints/RndVisualHint_UVMod.h"
#include "../Scene/RndCamera.hpp"
#include "../system/RndDisplayManager.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"



TRndMaterial_Mirror::TRndMaterial_Mirror() // FUNCTION: SHH 0x110b6c30
{
	m_type = RND_MATERIAL_MIRROR;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_contrastPower = 1.0f;
	m_contrastScale = 1.0f;
	m_contrastFresnel = 0.0f;
	m_blurScale = 0.0f;
	m_blurFresnel = 0.0f;


}



TRndMaterial_Mirror::~TRndMaterial_Mirror() // FUNCTION: SHH 0x110b6d90
{

}



void TRndMaterial_Mirror::LoadShaders() // FUNCTION: SHH 0x110b6db0
{
	LoadMaterialShaders("M_MIRROR");
}




void TRndMaterial_Mirror::UnloadShaders() // FUNCTION: SHH 0x110b7960
{
	UnloadMaterialShaders();
}



void TRndMaterial_Mirror::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110b7b60
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	void* pParameterBlock = LoadParameterBlockFromArchive(archive);
	const float* pData = static_cast<const float*>(pParameterBlock);

	m_diffuseMultiplier = TRndColorConvert(pData);
	m_diffuseMultiplier.a = 1.0f;
	pData += 4;
	m_normalMapScale = *pData++;
	m_contrastPower = *pData++;
	m_contrastScale = *pData++;
	m_contrastFresnel = *pData++;
	m_blurScale = *pData++;
	m_blurFresnel = *pData++;

	delete[] static_cast<char*>(pParameterBlock);
}

void TRndMaterial_Mirror::Enable() // STUB: SHH 0x110b7ce0 // Frame 0xcc vs 0xc4: the declined SetPixelShaderVPOSToUVScaleConstant reserves 24 bytes here, 16 in retail.
{
	const TRndMode mode = TRndDriver::GetRenderMode();
	float normalMapScale[2];
	float contrastParams[3];
	float blurParams[2];
	const TMatrix4x4* pShaderViewMtx;

	EnableCommon(mode, 0, 1, 211, 94);

	if (mode == RND_MODE_NORMAL && m_pTextures)
	{
		s_pLastTexture = m_pTextures[0].GetPtr();

		SetTexture2D(0, m_pTextures[0].GetPtr(), m_pUAddressModes[0], m_pVAddressModes[0]);
		SetTexture2D(1, m_pTextures[1].GetPtr(), m_pUAddressModes[1], m_pVAddressModes[1]);

		TRndDriver::SetPixelShaderConstant(104, &m_diffuseMultiplier.r, 0, 1, 1);

		normalMapScale[0] = m_normalMapScale;
		normalMapScale[1] = 0.0f;
		TRndDriver::SetPixelShaderConstant(105, normalMapScale, 0, 1, 1);

		contrastParams[0] = m_contrastPower;
		contrastParams[1] = m_contrastScale;
		contrastParams[2] = m_contrastFresnel;
		TRndDriver::SetPixelShaderConstant(106, contrastParams, 0, 1, 1);

		blurParams[0] = m_blurScale;
		blurParams[1] = m_blurFresnel;
		TRndDriver::SetPixelShaderConstant(107, blurParams, 0, 1, 1);

		TRndDriver::SetPixelShaderVPOSToUVScaleConstant(108, TRndDriver::GetRenderTarget(0)->Height(), TRndDriver::GetRenderTarget(0)->Width(), TRndDriver::GetRenderTarget(0)->Height());

		pShaderViewMtx = &TRndCameraState::GetShaderViewMatrix();
		TRndDriver::SetPixelShaderConstant(109, &pShaderViewMtx->rx.x, 0, 1, 3);
	}
	else
	{
		s_pLastTexture = 0;
		TRndDriver::DisableTexture(0);
		TRndDriver::DisableTexture(1);
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
	}
}





















void TRndMaterial_Mirror::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b8110
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_Mirror::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b8130
{

}



inline void TRndMaterial_Mirror::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x110b89a0
{
#include "RndVisualHintProcess.hpp"
}



void TRndMaterial_Mirror::Render(TRndRenderable* pRenderable) // STUB: SHH 0x110b8140 // Frame 0x80 vs 0x90, every instruction else matches: waits on the declined-inline reserve of SetTexture2D (TRndDriver::SetTexture and SetSamplerState inline, triage rows 15-16).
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

	// The reflection is sampled unless this pass renders into it.
	if (pRenderable->m_pReflectionPlane && pRenderable->m_pReflectionPlane->m_pTexture != TRndDriver::GetRenderTarget(0))
	{
		TRndTexture* pTexture = pRenderable->m_pReflectionPlane->m_pTexture;
		SetTexture2D(2, pTexture, RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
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


















// FUNCTION: SHH 0x110b8960 ??_ETRndMaterial_Mirror@@UAEPAXI@Z

// FUNCTION: SHH 0x110b6dd0 static LoadMaterialShaders
// FUNCTION: SHH 0x110b7970 static UnloadMaterialShaders
