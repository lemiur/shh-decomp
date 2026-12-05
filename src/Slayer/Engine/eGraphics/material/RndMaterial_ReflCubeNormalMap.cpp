#include "RndMaterial_ReflCubeNormalMap.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "RndMaterial.hpp"


















TRndMaterial_ReflCubeNormalMap::TRndMaterial_ReflCubeNormalMap() // FUNCTION: SHH 0x110c81c0
{
	m_type = RND_MATERIAL_REFLCUBENORMALMAP;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_parallaxScale = 1.0f;
	m_bUseDynamicCubemaps = false;
}






TRndMaterial_ReflCubeNormalMap::~TRndMaterial_ReflCubeNormalMap() // FUNCTION: SHH 0x110c8330
{
}




void TRndMaterial_ReflCubeNormalMap::LoadShaders() // FUNCTION: SHH 0x110c8350
{
	LoadMaterialShaders("M_RCNM");
}




void TRndMaterial_ReflCubeNormalMap::UnloadShaders() // FUNCTION: SHH 0x110c8f00
{
	UnloadMaterialShaders();
}



void TRndMaterial_ReflCubeNormalMap::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110c9100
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
	m_cubeMultiplier = TRndColorConvert(pData);
	pData += 4;
	m_normalMapScale = *pData++;
	m_parallaxScale = *pData++;
	m_specularPower = *pData++;

	if (m_classVersion > 1)
		m_bUseDynamicCubemaps = *reinterpret_cast<const bool*>(pData);

	delete[] static_cast<char*>(pParameterBlock);
}

void TRndMaterial_ReflCubeNormalMap::Enable() // FUNCTION: SHH 0x110c9330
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
		SetTextureCube(3, m_pTextures[3].GetPtr(), RND_UVADDRESS_WRAP, RND_UVADDRESS_WRAP, RND_UVADDRESS_WRAP);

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
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
	}
}


















void TRndMaterial_ReflCubeNormalMap::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110c9740
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_ReflCubeNormalMap::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110c9760
{
}


// STUB: SHH 0x110c9770 ?Render@TRndMaterial_ReflCubeNormalMap@@UAEXPAUTRndRenderable@@@Z // Cubemap binding needs the retail public declarations and inline resource getter.
// FUNCTION: SHH 0x110ca010 ??_GTRndMaterial_ReflCubeNormalMap@@UAEPAXI@Z
// STUB: SHH 0x110ca050 ?ProcessVisualHints@TRndMaterial_ReflCubeNormalMap@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // The shared DX9 dispatch needs typed light, tint, and texture hint payloads and state setters.
// FUNCTION: SHH 0x110c8370 static LoadMaterialShaders
// FUNCTION: SHH 0x110c8f10 static UnloadMaterialShaders
// STUB: SHH 0x110c9930 static SetMaterialShaders // Cubemap binding needs the retail public declarations and inline resource getter.
