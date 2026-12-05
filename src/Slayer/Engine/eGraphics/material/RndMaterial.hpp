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

#endif
