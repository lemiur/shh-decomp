#ifndef RNDTEXTUREPROCEDURE_DYNAMICTEXTURESOURCE_H
#define RNDTEXTUREPROCEDURE_DYNAMICTEXTURESOURCE_H

#include "RndTextureProcedure.h"
#include "StdGlobalResource.h"

struct TRndMaterial;
// Shows the texture of another procedure on a renderable, in place of one of its material's textures.
struct TRndTextureProcedure_DynamicTextureSource : public TRndTextureProcedure
{
	TRndTextureProcedure_DynamicTextureSource();
	TRndTextureProcedure_DynamicTextureSource(TResource<TRndMaterial>& material, unsigned int samplerIndex);
	virtual ~TRndTextureProcedure_DynamicTextureSource();
	void SetSamplerIndex(unsigned int);
	void SetMaterialToOverride(TResource<TRndMaterial>& material);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);
private:
	unsigned int m_SamplerIndex;
	TResource<TRndMaterial> m_Material;
	virtual void SynchronizeForMultithreadingInternal();
	virtual TRndDynamicTexture* GetOutputTextureInternal(int slotIndex);
	virtual void ExecuteUpdate();
	virtual void ExecuteVisible(TRndRenderable* renderable);
	virtual TRndTextureProcedure* CreateInstance() const;
	virtual unsigned int GetOutputTextureSlotCount();
};

























// Returns 1; the only output is the texture of the connected procedure.
inline unsigned int TRndTextureProcedure_DynamicTextureSource::GetOutputTextureSlotCount() { return 1; } // FUNCTION: SHH 0x110797e0

#endif
