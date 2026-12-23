#include "RenderAPI.h"
#include "Scene/RndDecalInterface.h"
#include "Material/RndMaterial.h"
TRndDecalInterface::TDecal TRndDecalInterface::m_Decals[s_MaxDecals]; // GLOBAL: SHH 0x11e06c10
// path: Slayer\Engine\eGraphics\scene\RndDecalInterface.cpp

// Adds a decal that is projected onto the static level geometry along normal, which must point into the
// surface. The decal agent builds it later. Changes the material itself for use as a decal: alpha blended, in
// front of the surface, clamped textures. Times are in milliseconds. Returns false if all 64 decals are in use.
bool TRndDecalInterface::AddDecal(const TVector& position, const TVector& normal, const TVector& up, float depth, float width, float height, float surfaceNormalACosTolerance, bool includeNegativeTolerance, TResource<TRndMaterial> material, float lifetimeMS, float fadeTimeMS, bool allowMerge) // FUNCTION: SHH 0x110e7d50
{
	TDecal* pDecal = 0;
	for (int i = 0; i < s_MaxDecals; ++i)
	{
		if (!m_Decals[i].IsBusy() && m_Decals[i].IsFree())
		{
			pDecal = &m_Decals[i];
			break;
		}
	}
	if (!pDecal)
		return false;

	pDecal->SetUsed();
	pDecal->SetBusy();

	material.GetPtr()->m_zBias = -10.0f;
	material.GetPtr()->m_zWrite = false;
	material.GetPtr()->m_sortingGroup = RND_MATERIAL_SORTGROUP_DECAL7;
	material.GetPtr()->m_finalBlendMode = RND_FINALBLEND_ALPHA;
	material.GetPtr()->m_shadowmapCastEnable = false;
	for (unsigned int i = 0; i < material.GetPtr()->m_numTextures; ++i)
	{
		material.GetPtr()->m_pUAddressModes[i] = RND_UVADDRESS_CLAMP;
		material.GetPtr()->m_pVAddressModes[i] = RND_UVADDRESS_CLAMP;
	}







	ASSERT(surfaceNormalACosTolerance >= 0.0f);
	if (surfaceNormalACosTolerance < 0.0)
		surfaceNormalACosTolerance = 0.0f;
	ASSERT(normal!=up);

	TVector decalUp = up;
	if (normal == up)
	{
		// The fallback in the PC build uses the normal's x component twice.
		decalUp.x = normal.x;
		decalUp.y = normal.x;
		decalUp.z = normal.y;
	}

	pDecal->m_decalMatrix.rz = normal;
	pDecal->m_decalMatrix.rx = normal % decalUp;
	pDecal->m_decalMatrix.rx.Normalize();
	pDecal->m_decalMatrix.ry = normal % pDecal->m_decalMatrix.rx;
	pDecal->m_decalMatrix.rl = position;

	pDecal->m_width = width;
	pDecal->m_depth = depth;
	pDecal->m_height = height;
	pDecal->m_surfaceNormalACosTolerance = surfaceNormalACosTolerance;
	pDecal->m_includeNegativeTolerance = includeNegativeTolerance;
	pDecal->m_material = material;
	pDecal->m_remainingLifetime = lifetimeMS;
	pDecal->m_fadeTimeMS = fadeTimeMS;
	pDecal->m_allowMerge = allowMerge;
	pDecal->ClearBusy();
	return true;
}



































































// Removes all decals at once, without fading them out.
void TRndDecalInterface::ClearDecals() // FUNCTION: SHH 0x110e83c0
{
	for (unsigned int i = 0; i < s_MaxDecals; ++i)
		m_Decals[i].Clear();
}
