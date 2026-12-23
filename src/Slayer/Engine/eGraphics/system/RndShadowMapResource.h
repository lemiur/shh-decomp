#ifndef RNDSHADOWMAPRESOURCE_H
#define RNDSHADOWMAPRESOURCE_H

#include "System/RndMemory.h"

enum eRndSurfaceUsage
{
	RND_SURFACEUSAGE_RENDERTARGET = 0, RND_SURFACEUSAGE_TEXTURE = 1, RND_SURFACEUSAGE_MAX = 2
};

enum eRndShadowMapID { RND_SHADOWMAP_STATIC = 0, RND_SHADOWMAP_DYNAMIC = 1, RND_SHADOWMAP_MAX = 2 };

struct TRndTexture;
struct TRectangle;
struct TRndShadowMap
{
	TRndTexture* m_stencilTexture;
	TRndTexture* m_texture;
	unsigned int m_refCount;
	TRndShadowMap() : m_stencilTexture(0), m_texture(0), m_refCount(1) {}
	~TRndShadowMap() { m_refCount = 0; }
	void CopyBuffer(TRndShadowMap* pBuffer, eRndSurfaceUsage destUsage, eRndSurfaceUsage srcUsage, TRectangle* pSrcArea, TRectangle* pDestArea);
};

struct TRndShadowMapResource;
struct TRndShadowMapCache
{ friend void CalcProjectorLOD(struct TRndProjectorLight* pProjectorLight); // RndPortalAgent.cpp sets the LOD fields
private: friend struct TRndShadowMapAgent; friend struct TRndShadowMapResource; friend struct TRndPortalAgent; friend struct TRndGridProj;
	TRndShadowMapResource* m_pResource;
	TRndShadowMap* m_pShadowMap[2];
	TRectangle* m_pAtlasArea[2];
	unsigned short m_lodSampleTick;
	unsigned char m_lodBit;
	unsigned char m_lodChanged;
	void SetAtlasArea(eRndShadowMapID id, TRectangle* pAtlasArea) { m_pAtlasArea[id] = pAtlasArea; }
	TRectangle* GetAtlasArea(eRndShadowMapID id);
public:
	void BorrowBuffer(eRndShadowMapID destID, TRndShadowMapCache& srcMap, eRndShadowMapID srcID) // FUNCTION: SHH 0x11136d90
	{
		ASSERTMSG(m_pShadowMap[destID]==NULL, "Shadowmap is already set");
		ASSERTMSG(srcMap.m_pShadowMap[srcID], "Shadowmap source does not exist");
		m_pShadowMap[destID] = srcMap.m_pShadowMap[srcID];
		++m_pShadowMap[destID]->m_refCount;
	}
	void Init() // FUNCTION: SHH 0x11138e40
	{
		m_pShadowMap[RND_SHADOWMAP_STATIC] = 0;
		m_pShadowMap[RND_SHADOWMAP_DYNAMIC] = 0;
		m_pAtlasArea[RND_SHADOWMAP_STATIC] = 0;
		m_pAtlasArea[RND_SHADOWMAP_DYNAMIC] = 0;
		m_pResource = 0;
		m_lodSampleTick = 0;
		m_lodBit = 0;
		m_lodChanged = 1;
	}
	TRndShadowMapCache() { Init(); }
	void Free(const bool bDeleteTextures);
	void CopyBuffer(eRndShadowMapID destID, eRndSurfaceUsage destUsage, TRndShadowMapCache& srcMap, eRndShadowMapID srcID, eRndSurfaceUsage srcUsage, TRectangle* pSrcArea, TRectangle* pDestArea);
	TRndTexture* GetBuffer(eRndShadowMapID destID) // FUNCTION: SHH 0x11137b40
	{
		if (m_pShadowMap[destID])
		{
			return m_pShadowMap[destID]->m_texture;
		}
		return 0;
	}
	TRndTexture* GetStencilBuffer(eRndShadowMapID);
	TRndTexture* GetRenderTarget(eRndShadowMapID destID) { return GetBuffer(destID); }
};

struct TRndShadowMap;
struct TRndShadowMapCache;
struct TRndTexture;
struct TVector4;
struct TRndShadowMapResource
{
protected:
	TRndStructPool<TRndShadowMap> m_texturePool;
	unsigned short m_width;
	unsigned short m_height;
	TRndShadowMap* Allocate(bool bIsRenderTarget);
public:
	bool Allocate(TRndShadowMapCache& shadowMapData, unsigned int updateFlags, bool bIsRenderTarget);
	void Create(unsigned int numTextures, unsigned short width, unsigned short height);
	void Destroy();
	void Reset(const bool);
	void Free(TRndShadowMapCache& shadowMapData, const bool bDeleteTexture);
	static void Init(unsigned int numAtlasGrids, unsigned int maxWidth, unsigned int maxHeight);
	static void ShutDown();
	static TRndTexture* GetSunAtlasBuffer();
	static TRndTexture* GetSunAtlasBufferData();
	static TRndTexture* GetRotatedNoiseKernel();
	static void UpdateStaticAtlasScaleAndOffset(unsigned int numSegments, TVector4* pSegments, TVector4* pSegmentsClamp, const TVector4& scaleAndOffset, const TVector4& zScaleOffsetCam, const TVector4& zScaleOffsetWorld);
	static void CreateSunAtlasBufferData(unsigned int numSegments, TVector4* pSegments, TVector4* pSegmentsClamp);
	TRndShadowMapResource() {}
	TRndShadowMapResource(unsigned int, unsigned short, unsigned short);
	~TRndShadowMapResource() { Destroy(); }
};

#endif
