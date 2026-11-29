#ifndef RNDVISUALHINT_TEXTURE_H
#define RNDVISUALHINT_TEXTURE_H

#include "RndVisualHint.h"
#include "../RndColor.h"
#include "../system/RndMemory.h"
#include "../../../StdGlobal/StdGlobalResource.h"

struct TRndTexture;

struct TRndVisualHintP_Texture : public TRndVisualHint
{
	TRndVisualHintP_Texture(TResource<TRndTexture>& pTexture, unsigned int samplerIndex, bool bSetVertexSampler);
	virtual ~TRndVisualHintP_Texture();
	void SetTextureReadMask(const TRndColor& mask);
	TRndColor& GetTextureReadMask();

protected:
	unsigned int m_samplerIndex;
	bool m_bSetVertexSampler;
	TResource<TRndTexture> m_pTexture;
	TRndColor m_textureReadMask;

	virtual TRndVisualHint* Duplicate();
};

struct TRndVisualHintT_Texture : public TRndVisualHintP_Texture
{
	TRndVisualHintT_Texture(TResource<TRndTexture>& pTexture, unsigned int samplerIndex, bool bSetVertexSampler)
		: TRndVisualHintP_Texture(pTexture, samplerIndex, bSetVertexSampler)
	{
		m_lifespan = RND_VISUALHINTLIFE_TEMPORARY;
	}
	virtual ~TRndVisualHintT_Texture();
	static void* operator new(unsigned int size);
	static void operator delete(void* ptr);

protected:
	virtual TRndVisualHint* Duplicate();
};

inline void* TRndVisualHintT_Texture::operator new(unsigned int size)
{
	return TRndStackPool::Alloc(size, RND_MEM_ALIGN_16);
}

inline void TRndVisualHintT_Texture::operator delete(void*)
{
	// Allocation comes from the renderer's frame stack.
}

#endif
