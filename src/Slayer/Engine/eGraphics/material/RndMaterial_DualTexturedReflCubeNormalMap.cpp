#include "RndMaterial_DualTexturedReflCubeNormalMap.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "RndMaterial.hpp"
















TRndMaterial_DualTexturedReflCubeNormalMap::TRndMaterial_DualTexturedReflCubeNormalMap() // FUNCTION: SHH 0x11092600
{
	m_type = RND_MATERIAL_DUALTEXTUREDREFLCUBENORMALMAP;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_parallaxScale = 1.0f;
	m_bUseDynamicCubemaps = false;
}





TRndMaterial_DualTexturedReflCubeNormalMap::~TRndMaterial_DualTexturedReflCubeNormalMap() // FUNCTION: SHH 0x11092770
{
}




void TRndMaterial_DualTexturedReflCubeNormalMap::LoadShaders() // FUNCTION: SHH 0x11092790
{
	LoadMaterialShaders("M_DTRCNM");
}




void TRndMaterial_DualTexturedReflCubeNormalMap::UnloadShaders() // FUNCTION: SHH 0x11093340
{
	UnloadMaterialShaders();
}



void TRndMaterial_DualTexturedReflCubeNormalMap::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x11093540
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
	m_cubeMultiplier = *reinterpret_cast<const TRndColor*>(pData);
	pData += 4;
	m_normalMapScale = *pData++;
	m_parallaxScale = *pData++;
	m_specularPower = *pData++;

	if (m_classVersion > 1)
		m_bUseDynamicCubemaps = *reinterpret_cast<const bool*>(pData);

	delete[] static_cast<char*>(pParameterBlock);
}

void TRndMaterial_DualTexturedReflCubeNormalMap::Enable() // FUNCTION: SHH 0x11093730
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
		SetTextureCube(4, m_pTextures[4].GetPtr(), RND_UVADDRESS_WRAP, RND_UVADDRESS_WRAP, RND_UVADDRESS_WRAP);

		TRndDriver::SetPixelShaderConstant(104, &m_diffuseMultiplier.r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(105, &m_specularMultiplier.r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(106, &m_cubeMultiplier.r, 0, 1, 1);

		normalAndParallaxScale[0] = m_normalMapScale;
		normalAndParallaxScale[1] = m_parallaxScale;
		TRndDriver::SetPixelShaderConstant(107, normalAndParallaxScale, 0, 1, 1);

		if (m_specularPower < 1.0)
			m_specularPower = 1.0f;
		TRndDriver::SetPixelShaderConstant(108, &m_specularPower, 0, 1, 1);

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
		TRndDriver::DisableTexture(4);
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
	}
}




















void TRndMaterial_DualTexturedReflCubeNormalMap::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11093bb0
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_DualTexturedReflCubeNormalMap::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11093bd0
{
}


// STUB: SHH 0x11093be0 ?Render@TRndMaterial_DualTexturedReflCubeNormalMap@@UAEXPAUTRndRenderable@@@Z // Cubemap binding needs the retail public declarations and inline resource getter.
// FUNCTION: SHH 0x11094490 ??_GTRndMaterial_DualTexturedReflCubeNormalMap@@UAEPAXI@Z
// STUB: SHH 0x110944d0 ?SetTextureCube@TRndMaterial@@SAXIPAUTRndTexture@@W4TRndUVAddressType@@11@Z // RndMaterial.h needs the retail public declaration and typed cube sampler state.
// STUB: SHH 0x11094700 ?SetTextureDynamicCubemap@TRndMaterial@@SAXIPAUTRndRenderable@@@Z // RndMaterial.h needs the retail public declaration and typed reflection-plane access.
// STUB: SHH 0x110948e0 ?ProcessVisualHints@TRndMaterial_DualTexturedReflCubeNormalMap@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // The shared DX9 dispatch needs typed light, tint, and texture hint payloads and state setters.
// FUNCTION: SHH 0x110927b0 static LoadMaterialShaders
// FUNCTION: SHH 0x11093350 static UnloadMaterialShaders
// STUB: SHH 0x11093da0 static SetMaterialShaders // Cubemap binding needs the retail public declarations and inline resource getter.
