#ifndef RNDVISUALHINT_TEXTURE_H
#define RNDVISUALHINT_TEXTURE_H

#include "RndVisualHint.h"
#include "../RndColor.h"
#include "../system/RndMemory.h"
#include "../../../StdGlobal/StdGlobalResource.h"
#include "../Geometry/RndRenderable.h"

struct TRndTexture;

struct TRndVisualHintP_Texture : public TRndVisualHint
{
	TRndVisualHintP_Texture(TResource<TRndTexture>& pTexture, unsigned int samplerIndex, bool bSetVertexSampler);
	virtual ~TRndVisualHintP_Texture() {}
	void SetTextureReadMask(const TRndColor& mask);
	TRndColor& GetTextureReadMask();
	friend struct TRndVisualHintManager; friend struct TRndMaterial_BRDF; friend struct TRndMaterial_DisplacedNormalMap; friend struct TRndMaterial_DualNormalMap; friend struct TRndMaterial_DualRibbonNormalMapWithBRDF; friend struct TRndMaterial_DualTexturedNormalMap; friend struct TRndMaterial_DualTexturedNormalMapWithBlendTexture; friend struct TRndMaterial_DualTexturedReflCubeNormalMap; friend struct TRndMaterial_DynamicWater; friend struct TRndMaterial_GroundFog; friend struct TRndMaterial_IMM; friend struct TRndMaterial_LerpMaskBRDF; friend struct TRndMaterial_LerpMaskNormalMap; friend struct TRndMaterial_LerpMaskNormalMapWithBRDF; friend struct TRndMaterial_LerpMaskSkin; friend struct TRndMaterial_LerpNormalMap; friend struct TRndMaterial_LerpNormalMapWithBRDF; friend struct TRndMaterial_Mirror; friend struct TRndMaterial_MoviePlayback; friend struct TRndMaterial_NormalMap; friend struct TRndMaterial_NormalMapWithBRDF; friend struct TRndMaterial_NormalMapWithDualBRDF; friend struct TRndMaterial_Particle; friend struct TRndMaterial_Particle_PointSprite; friend struct TRndMaterial_ReflCubeNormalMap; friend struct TRndMaterial_ReflCubeNormalMapWithBRDF; friend struct TRndMaterial_SingleTexture; friend struct TRndMaterial_Skin; friend struct TRndMaterial_Specular; friend struct TRndMaterial_TripleTexturedNormalMap; friend struct TRndMaterial_UVsOpacityNormalMap; // their ProcessVisualHints (RndVisualHintProcess.hpp) read the sampler and texture
protected:
	unsigned int m_samplerIndex;
	bool m_bSetVertexSampler;
	TResource<TRndTexture> m_pTexture;
	TRndColor m_textureReadMask;

	virtual TRndVisualHint* Duplicate() { TRndVisualHintP_Texture* pNew = new TRndVisualHintP_Texture(m_pTexture, 0, false); return pNew; }
};

inline TRndVisualHintP_Texture::TRndVisualHintP_Texture(TResource<TRndTexture>& pTexture, unsigned int samplerIndex, bool bSetVertexSampler)
{
	m_lifespan = RND_VISUALHINTLIFE_PERSISTENT;
	m_type = RND_VISUALHINT_TEXTURE;
	m_pTexture = pTexture;
	m_samplerIndex = samplerIndex;
	m_bSetVertexSampler = bSetVertexSampler;
	m_textureReadMask.r = m_textureReadMask.g = m_textureReadMask.b = m_textureReadMask.a = 1.0f;
}

struct TRndVisualHintT_Texture : public TRndVisualHintP_Texture
{
	TRndVisualHintT_Texture(TResource<TRndTexture>& pTexture, unsigned int samplerIndex, bool bSetVertexSampler)
		: TRndVisualHintP_Texture(pTexture, samplerIndex, bSetVertexSampler)
	{
		m_lifespan = RND_VISUALHINTLIFE_TEMPORARY;
	}
	virtual ~TRndVisualHintT_Texture() {}
	static void* operator new(unsigned int size);
	static void operator delete(void* ptr);

protected:
	virtual TRndVisualHint* Duplicate() { TRndVisualHintT_Texture* pNew = new TRndVisualHintT_Texture(m_pTexture, 0, false); return pNew; }
};

inline void* TRndVisualHintT_Texture::operator new(unsigned int size)
{
	return TRndStackPool::Alloc(size, RND_MEM_ALIGN_16);
}

inline void TRndVisualHintT_Texture::operator delete(void*)
{
	// Allocation comes from the renderer's frame stack.
}

// Retail home is rndrenderable.h; defined here, where the hint type is complete.
inline void TRndRenderable::VisualHint_Texture(TResource<TRndTexture>& pTexture, const TResource<TRndMaterial>& pMaterial, unsigned int samplerIndex, bool bSetVertexSampler)
{
	AddVisualHintToMaterial(pMaterial, new TRndVisualHintT_Texture(pTexture, samplerIndex, bSetVertexSampler));
}

#endif
