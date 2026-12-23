#ifndef RNDTEXTUREPROCEDURE_TEXTUREHINT_H
#define RNDTEXTUREPROCEDURE_TEXTUREHINT_H

#include "RndTextureProcedure.h"
#include "StdGlobalResource.h"

struct TRndMaterial;
// Makes a visible renderable use the texture of another procedure, in the pixel or the vertex shader.
struct TRndTextureProcedure_TextureHint : public TRndTextureProcedure
{
	TRndTextureProcedure_TextureHint();
	TRndTextureProcedure_TextureHint(TResource<TRndMaterial>& material, unsigned int samplerIndex);
	virtual ~TRndTextureProcedure_TextureHint();
	void SetSamplerIndex(unsigned int samplerIndex, bool vertexSampler);
	void SetMaterialToOverride(TResource<TRndMaterial>& material);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);
private:
	unsigned int m_SamplerIndex;
	bool m_OveridingVertexSampler;
	TResource<TRndMaterial> m_Material;
	virtual void SynchronizeForMultithreadingInternal();
	virtual TRndDynamicTexture* GetOutputTextureInternal(int slotIndex);
	virtual void ExecuteUpdate();
	virtual void ExecuteVisible(TRndRenderable* renderable);
	virtual TRndTextureProcedure* CreateInstance() const;
	virtual unsigned int GetOutputTextureSlotCount();
};




























// Returns 1; the only output is the texture of the connected procedure.
inline unsigned int TRndTextureProcedure_TextureHint::GetOutputTextureSlotCount() { return 1; } // FUNCTION: SHH 0x1107e330

#endif
