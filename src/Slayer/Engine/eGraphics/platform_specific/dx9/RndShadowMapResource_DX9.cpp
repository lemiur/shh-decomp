#include "RenderAPI.h"
#include "System/RndShadowMapResource.h"
#include "../../material/RndTexture.h"
#include "../../material/RndDynamicTexture.h"
#include "Scene/rndLight.h"
#include "System/RndMemory.h"
#include "StdMathVector.h"
#include "StdMemory.h"
#include "StdMem_Track.h"
struct TRndSunAtlasSegment
{
	TVector4 m_segment;
	TVector4 m_segmentClamp;
	TVector4 m_zScaleOffset;
};
// Lookup entry of the sun shadow atlas: place of a segment's data and filter scale. Nothing on PC reads it.
struct TRndSplat
{
	float m_atlasOffset;
	float m_clampOffset;
	float m_filterScale;
	float m_pad;
	TRndSplat(float val);
};

static TRndSplat s_sunAtlasSplats9x9[81] =
{
	TRndSplat(8.0f), TRndSplat(8.0f), TRndSplat(8.0f), TRndSplat(5.0f), TRndSplat(5.0f), TRndSplat(5.0f), TRndSplat(5.0f), TRndSplat(5.0f), TRndSplat(5.0f),
	TRndSplat(8.0f), TRndSplat(8.0f), TRndSplat(8.0f), TRndSplat(5.0f), TRndSplat(5.0f), TRndSplat(5.0f), TRndSplat(5.0f), TRndSplat(5.0f), TRndSplat(5.0f),
	TRndSplat(8.0f), TRndSplat(8.0f), TRndSplat(8.0f), TRndSplat(5.0f), TRndSplat(5.0f), TRndSplat(5.0f), TRndSplat(5.0f), TRndSplat(5.0f), TRndSplat(5.0f),
	TRndSplat(8.0f), TRndSplat(8.0f), TRndSplat(8.0f), TRndSplat(4.0f), TRndSplat(1.0f), TRndSplat(1.0f), TRndSplat(6.0f), TRndSplat(6.0f), TRndSplat(6.0f),
	TRndSplat(8.0f), TRndSplat(8.0f), TRndSplat(8.0f), TRndSplat(4.0f), TRndSplat(0.0f), TRndSplat(2.0f), TRndSplat(6.0f), TRndSplat(6.0f), TRndSplat(6.0f),
	TRndSplat(8.0f), TRndSplat(8.0f), TRndSplat(8.0f), TRndSplat(3.0f), TRndSplat(3.0f), TRndSplat(2.0f), TRndSplat(6.0f), TRndSplat(6.0f), TRndSplat(6.0f),
	TRndSplat(7.0f), TRndSplat(7.0f), TRndSplat(7.0f), TRndSplat(7.0f), TRndSplat(7.0f), TRndSplat(7.0f), TRndSplat(6.0f), TRndSplat(6.0f), TRndSplat(6.0f),
	TRndSplat(7.0f), TRndSplat(7.0f), TRndSplat(7.0f), TRndSplat(7.0f), TRndSplat(7.0f), TRndSplat(7.0f), TRndSplat(6.0f), TRndSplat(6.0f), TRndSplat(6.0f),
	TRndSplat(7.0f), TRndSplat(7.0f), TRndSplat(7.0f), TRndSplat(7.0f), TRndSplat(7.0f), TRndSplat(7.0f), TRndSplat(6.0f), TRndSplat(6.0f), TRndSplat(6.0f)
};

static TRndSplat s_sunAtlasSplats3x3[9] =
{
	TRndSplat(4.0f), TRndSplat(1.0f), TRndSplat(1.0f),
	TRndSplat(4.0f), TRndSplat(0.0f), TRndSplat(2.0f),
	TRndSplat(3.0f), TRndSplat(3.0f), TRndSplat(2.0f)
};

// GLOBAL: SHH 0x11e89fa0
static TRndTexture* s_pSharedDepthTexture;
// GLOBAL: SHH 0x11e89fa4
static TRndTexture* s_pRotatedNoiseKernel;
// GLOBAL: SHH 0x11e89fb0
static TRndSunAtlasSegment s_sunAtlasSegments[10];
// Creates the pool, with room for twice numTextures maps, or resizes the maps if it already exists.
void TRndShadowMapResource::Create(unsigned int numTextures, unsigned short width, unsigned short height) // FUNCTION: SHH 0x11171f50
{
	bool bReinit = false;
	if (!m_texturePool.IsValid())
	{
		Mem_PushCategory("ShadowMapping", MEMORYGROUP_RENDERER_SYSTEM);
		m_texturePool.Init(numTextures * 2, 0);
		Mem_PopCategory("ShadowMapping");
	}
	else
	{
		bReinit = true;
	}

	if (m_width != width || m_height != height)
	{
		m_width = width;
		m_height = height;
		if (bReinit)
		{
			TRndShadowMap* pShadowMap = m_texturePool.GetHead();
			while (pShadowMap)
			{
				if (pShadowMap->m_texture)
					pShadowMap->m_texture->ReAllocate(m_width, m_height);
				pShadowMap = m_texturePool.GetNext(pShadowMap);
			}
		}
	}
}
// Creates the depth buffer that all shadow maps share while they are drawn; numAtlasGrids is not used.
void TRndShadowMapResource::Init(unsigned int numAtlasGrids, unsigned int maxWidth, unsigned int maxHeight) // FUNCTION: SHH 0x11172060
{
	Mem_PushCategory("ShadowMapping", MEMORYGROUP_RENDERER_SYSTEM);
	if (s_pSharedDepthTexture)
		delete s_pSharedDepthTexture;
	s_pSharedDepthTexture = new TRndTexture();
	s_pSharedDepthTexture->Allocate("SMRT_D", static_cast<unsigned short>(maxWidth), static_cast<unsigned short>(maxHeight), 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_D24S8, RND_TEXTUREUSAGE_DEPTHBUFFER, 1);
	Mem_PopCategory("ShadowMapping");
}
// Stores the sun shadow atlas segments with a default depth scale. Nothing on PC reads them.
void TRndShadowMapResource::CreateSunAtlasBufferData(unsigned int numSegments, TVector4* pSegments, TVector4* pSegmentsClamp) // FUNCTION: SHH 0x11172150
{
	for (unsigned int i = 0; i < numSegments; ++i)
	{
		s_sunAtlasSegments[i].m_segment = pSegments[i];
		s_sunAtlasSegments[i].m_segmentClamp = pSegmentsClamp[i];
		s_sunAtlasSegments[i].m_zScaleOffset = TVector4(1.0f, 0.0f, 0.0f, -1.0f);
	}
}
// Replaces the stored atlas segments and gives the first one its own scale and offset. Unused data on PC.
void TRndShadowMapResource::UpdateStaticAtlasScaleAndOffset(unsigned int numSegments, TVector4* pSegments, TVector4* pSegmentsClamp, const TVector4& scaleAndOffset, const TVector4& zScaleOffsetCam, const TVector4& zScaleOffsetWorld) // FUNCTION: SHH 0x11172240
{
	for (unsigned int i = 0; i < numSegments; ++i)
	{
		s_sunAtlasSegments[i].m_segment = pSegments[i];
		s_sunAtlasSegments[i].m_segmentClamp = pSegmentsClamp[i];
		s_sunAtlasSegments[i].m_zScaleOffset = zScaleOffsetCam;
	}
	s_sunAtlasSegments[0].m_segment = scaleAndOffset;
	s_sunAtlasSegments[0].m_zScaleOffset = zScaleOffsetWorld;
}
// Frees the depth buffer that the shadow maps share.
void TRndShadowMapResource::ShutDown() // FUNCTION: SHH 0x11172330
{
	delete s_pSharedDepthTexture;
	s_pSharedDepthTexture = 0;
}
// Takes a shadow map from the pool and creates its texture on first use; null when the pool is empty.
TRndShadowMap* TRndShadowMapResource::Allocate(bool bIsRenderTarget) // FUNCTION: SHH 0x11172380
{
	Mem_PushCategory("ShadowMapping", MEMORYGROUP_RENDERER_SYSTEM);
	TRndShadowMap* pShadowMap = m_texturePool.Alloc();
	if (pShadowMap)
	{
		pShadowMap->m_refCount = 1;
		if (!pShadowMap->m_texture)
		{
			pShadowMap->m_texture = new TRndTexture();
			pShadowMap->m_texture->Allocate("SM_C", m_width, m_height, 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_FLOAT, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
			pShadowMap->m_texture->BindDepth(s_pSharedDepthTexture);
			pShadowMap->m_stencilTexture = pShadowMap->m_texture;
		}
	}
	Mem_PopCategory("ShadowMapping");
	return pShadowMap;
}
// Gives a light the shadow maps named in updateFlags that it lacks; if the pool runs out, frees both.
bool TRndShadowMapResource::Allocate(TRndShadowMapCache& shadowMapData, unsigned int updateFlags, bool bIsRenderTarget) // FUNCTION: SHH 0x111724d0
{
	Mem_PushCategory("ShadowMapping", MEMORYGROUP_RENDERER_SYSTEM);
	TRndShadowMap** ppShadowMaps = shadowMapData.m_pShadowMap;
	bool bSuccess = true;
	if ((updateFlags & RND_LIGHT_FLAG_SM_UPDATESTATIC) && !ppShadowMaps[RND_SHADOWMAP_STATIC])
	{
		bSuccess = false;
		TRndShadowMap* pShadowMap = Allocate(bIsRenderTarget);
		if (pShadowMap)
		{
			ppShadowMaps[RND_SHADOWMAP_STATIC] = pShadowMap;
			if (!ppShadowMaps[RND_SHADOWMAP_DYNAMIC])
				ppShadowMaps[RND_SHADOWMAP_DYNAMIC] = pShadowMap;
			shadowMapData.m_pResource = this;
			bSuccess = true;
		}
	}
	if ((updateFlags & RND_LIGHT_FLAG_SM_UPDATEDYNAMIC) && (!ppShadowMaps[RND_SHADOWMAP_DYNAMIC] || ppShadowMaps[RND_SHADOWMAP_DYNAMIC] == ppShadowMaps[RND_SHADOWMAP_STATIC]))
	{
		bSuccess = false;
		TRndShadowMap* pShadowMap = Allocate(bIsRenderTarget);
		if (pShadowMap)
		{
			ppShadowMaps[RND_SHADOWMAP_DYNAMIC] = pShadowMap;
			shadowMapData.m_pResource = this;
			bSuccess = true;
		}
	}
	if (!bSuccess)
		Free(shadowMapData, false);
	Mem_PopCategory("ShadowMapping");
	return bSuccess;
}
// Deletes the textures of all shadow maps in the pool, and then the pool itself.
void TRndShadowMapResource::Destroy() // FUNCTION: SHH 0x111725d0
{
	m_texturePool.Reset();
	TRndShadowMap* pShadowMap = m_texturePool.Alloc();
	while (pShadowMap)
	{
		delete pShadowMap->m_texture;
		pShadowMap->m_texture = 0;
		pShadowMap = m_texturePool.Alloc();
	}
	m_texturePool.Shutdown();
}
// Drops a light's static and dynamic maps; each returns to the pool once no other light borrows it.
void TRndShadowMapResource::Free(TRndShadowMapCache& shadowMapData, const bool bDeleteTexture) // FUNCTION: SHH 0x11172650
{
	TRndShadowMap* pStatic = shadowMapData.m_pShadowMap[RND_SHADOWMAP_STATIC];
	TRndShadowMap* pDynamic = shadowMapData.m_pShadowMap[RND_SHADOWMAP_DYNAMIC];
	if (pStatic)
	{
		--pStatic->m_refCount;
		if (pStatic->m_refCount == 0)
		{
			if (bDeleteTexture)
				m_texturePool.Delete(pStatic);
			else
				m_texturePool.Free(pStatic);
		}
	}
	if (pStatic != pDynamic && pDynamic)
	{
		--pDynamic->m_refCount;
		if (pDynamic->m_refCount == 0)
		{
			if (bDeleteTexture)
				m_texturePool.Delete(pDynamic);
			else
				m_texturePool.Free(pDynamic);
		}
	}
	shadowMapData.m_pShadowMap[RND_SHADOWMAP_STATIC] = 0;
	shadowMapData.m_pShadowMap[RND_SHADOWMAP_DYNAMIC] = 0;
}
// Always returns null: there is no sun shadow atlas texture on PC.
TRndTexture* TRndShadowMapResource::GetSunAtlasBuffer() // FUNCTION: SHH 0x11172710
{
	return 0;
}
// Always returns null: the stored atlas segments are not turned into a texture on PC.
TRndTexture* TRndShadowMapResource::GetSunAtlasBufferData() // FUNCTION: SHH 0x11172720
{
	return 0;
}
// Returns the rotated noise kernel texture, which is never created on PC, so the result is null.
TRndTexture* TRndShadowMapResource::GetRotatedNoiseKernel() // FUNCTION: SHH 0x11172730
{
	return s_pRotatedNoiseKernel;
}
// Copies the picture of another shadow map; does nothing when the two usages are the same.
void TRndShadowMap::CopyBuffer(TRndShadowMap* pBuffer, eRndSurfaceUsage destUsage, eRndSurfaceUsage srcUsage, TRectangle* pSrcArea, TRectangle* pDestArea) // FUNCTION: SHH 0x11172740
{
	// NOTE: The original checks for a null receiver.
	if (this != pBuffer && this && pBuffer && destUsage != srcUsage && m_texture && pBuffer->m_texture)
		m_texture->CopyBuffer(pBuffer->m_texture, pSrcArea, pDestArea);
}
// Turns a sun shadow grid number into the coordinate of its atlas segment's data and a filter scale.
inline TRndSplat::TRndSplat(float val) // FUNCTION: SHH 0x11173020
{
	m_pad = 0.0f;
	if (!val)
		m_filterScale = 1.0f;
	else if (val < 5.0)
		m_filterScale = 0.5f;
	else
		m_filterScale = 0.25f;
	float atlasIndex = static_cast<float>(val + 1.0);
	m_atlasOffset = static_cast<float>((atlasIndex * 3.0 + 0.5) / 30.0);
}

// FUNCTION: SHH 0x111729b0 ?Delete@?$TRndStructPool@UTRndShadowMap@@@@QAEXPAUTRndShadowMap@@@Z
// FUNCTION: SHH 0x11172bb0 ?Alloc@?$TRndStructPool@UTRndShadowMap@@@@QAEPAUTRndShadowMap@@XZ
// FUNCTION: SHH 0x11172c10 ?Free@?$TRndStructPool@UTRndShadowMap@@@@QAEXPAUTRndShadowMap@@@Z
// FUNCTION: SHH 0x11172de0 ?Reset@?$TRndStructPool@UTRndShadowMap@@@@QAEXXZ
// FUNCTION: SHH 0x11172e80 ?Init@?$TRndStructPool@UTRndShadowMap@@@@QAEXII@Z
