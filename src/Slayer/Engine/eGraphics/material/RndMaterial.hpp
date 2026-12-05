#ifndef RNDMATERIAL_HPP
#define RNDMATERIAL_HPP

#include "RndMaterial.h"
#include "../RndColor.h"
#include "../platform_specific/dx9/RndDriver_DX9.h"
#include "../Geometry/RndIMM.h"
#include "../system/RndCameraState.hpp"
inline bool TRndMaterial::PreProcessVisualHints(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11066ee0
{
	return !pRenderable->IsInvisible();
}







































































































inline void TRndMaterial::SetCommonDepthCoefficients(const unsigned int commonDepthCoefficientsReg) // FUNCTION: SHH 0x110806a0
{
	float depthCoefficients[4];
	TRndCameraState::GetDepthCoefficientsForDepthTextureRendering(depthCoefficients[0], depthCoefficients[1], depthCoefficients[2], depthCoefficients[3]);
	TRndDriver::SetPixelShaderConstant(commonDepthCoefficientsReg, depthCoefficients, 0, 1, 1);
}




inline TRndMaterialGeomHint TRndMaterial::ObjectMode(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110807d0
{
	// Name inferred from the flag's precedence over geometry type.
	enum { FORCE_DYNAMIC_LIGHTING = 0x800 };
	if (pRenderable->m_stateFlags & FORCE_DYNAMIC_LIGHTING)
	{
		return RND_MATERIALGEOM_UNSKINNED_DYNAMIC;
	}
	else if (pRenderable->m_type == RND_RENDERABLE_GEOMETRY)
	{
		if (!pRenderable->IsStatic())
		{
			if (pRenderable->GetBoneGroupID() != static_cast<unsigned int>(-1))
				return RND_MATERIALGEOM_SKINNED_DYNAMIC;
		}
		else
		{
			return RND_MATERIALGEOM_UNSKINNED_STATIC;
		}
	}
	else if (pRenderable->m_type == RND_RENDERABLE_IMMBATCH)
	{
		TRndImmGeometry* pImmGeometry = static_cast<TRndImmGeometry*>(pRenderable);
		if (pImmGeometry->IsLightAsStatic())
			return RND_MATERIALGEOM_UNSKINNED_STATIC;
	}
	return RND_MATERIALGEOM_UNSKINNED_DYNAMIC;
}







inline void TRndMaterial::ApplyDebugLighting(const bool bDisableLighting, const unsigned int ambientTintAndLerp,
	const unsigned int ambientAdd, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels) // FUNCTION: SHH 0x11080890
{
	if (bDisableLighting)
	{
		bUseSunlight = false;
		numProjectors = 0;
		numPerPixels = 0;

		const TRndColor fullBrightLight[2] =
		{
			TRndColorConvert(0.0f, 0.0f, 0.0f, 0.0f),
			TRndColorConvert(1.0f, 1.0f, 1.0f, 0.0f)
		};
		TRndDriver::SetPixelShaderConstant(ambientTintAndLerp, &fullBrightLight[0].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(ambientAdd, &fullBrightLight[1].r, 0, 1, 1);
	}
}


#include <d3d9.h>
#include "RndTexture.hpp"
#include "../system/RndDisplayManager.h"

// The Direct3D address mode of each TRndUVAddressType; RND_UVADDRESS_NONE clamps.
static D3DTEXTUREADDRESS s_d3dAddressModes[RND_UVADDRESS_NUMTYPES] = { D3DTADDRESS_WRAP, D3DTADDRESS_CLAMP, D3DTADDRESS_MIRROR, D3DTADDRESS_BORDER, D3DTADDRESS_CLAMP };

inline void TRndMaterial::SetTexture2D(unsigned int textureID, TRndTexture* pTexture, TRndUVAddressType uAddressType, TRndUVAddressType vAddressType)
{
	TRndDriver::SetTexture(textureID, pTexture);
	TRndDriver::SetSamplerState(textureID, RND_SMP_ADDRESSU, s_d3dAddressModes[uAddressType]);
	TRndDriver::SetSamplerState(textureID, RND_SMP_ADDRESSV, s_d3dAddressModes[vAddressType]);

	if (TRndDisplayManager::s_overrideSamplerFiltering)
	{
		TRndDriver::SetSamplerState(textureID, RND_SMP_MAGFILTER, TRndDisplayManager::s_samplerStateMag);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MINFILTER, TRndDisplayManager::s_samplerStateMin);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MIPFILTER, TRndDisplayManager::s_samplerStateMip);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MIPLODBIAS, static_cast<int>(TRndDisplayManager::s_samplerMIPLODBias));
		TRndDriver::SetSamplerState(textureID, RND_SMP_MAXANISOTROPY, TRndDisplayManager::s_samplerAnisotropy);
	}
	else if (pTexture)
	{
		TRndDriver::SetSamplerState(textureID, RND_SMP_MAGFILTER, pTexture->m_magFilter);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MINFILTER, pTexture->m_minFilter);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MIPFILTER, pTexture->m_mipFilter);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MIPLODBIAS, static_cast<int>(pTexture->m_mipLODBias));
		TRndDriver::SetSamplerState(textureID, RND_SMP_MAXANISOTROPY, pTexture->m_maxAnistropy);
	}
}

































































































inline void TRndMaterial::SetTextureCube(unsigned int textureID, TRndTexture* pTexture, TRndUVAddressType uAddressType, TRndUVAddressType vAddressType, TRndUVAddressType wAddressType)
{
	TRndTexture* pCubeTexture = (pTexture->m_dimensionType == ST_TEXTUREDIMENSION_CUBE) ? pTexture : TRndDisplayManager::m_pBlackCubeMap.GetPtr();
	TRndDriver::SetTexture(textureID, pCubeTexture);
	TRndDriver::SetSamplerState(textureID, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(textureID, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(textureID, RND_SMP_ADDRESSW, D3DTADDRESS_CLAMP);

	if (TRndDisplayManager::s_overrideSamplerFiltering)
	{
		TRndDriver::SetSamplerState(textureID, RND_SMP_MAGFILTER, TRndDisplayManager::s_samplerStateMag);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MINFILTER, TRndDisplayManager::s_samplerStateMin);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MIPFILTER, TRndDisplayManager::s_samplerStateMip);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MIPLODBIAS, static_cast<int>(TRndDisplayManager::s_samplerMIPLODBias));
		TRndDriver::SetSamplerState(textureID, RND_SMP_MAXANISOTROPY, TRndDisplayManager::s_samplerAnisotropy);
	}
	else if (pTexture)
	{
		TRndDriver::SetSamplerState(textureID, RND_SMP_MAGFILTER, pTexture->m_magFilter);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MINFILTER, pTexture->m_minFilter);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MIPFILTER, pTexture->m_mipFilter);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MIPLODBIAS, static_cast<int>(TRndDisplayManager::s_samplerMIPLODBias));
		TRndDriver::SetSamplerState(textureID, RND_SMP_MAXANISOTROPY, pTexture->m_maxAnistropy);
	}
}

#endif
