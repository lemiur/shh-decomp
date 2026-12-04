#include <rndtextureprocedure.h>
#include "../../../Standard/StdDynArray.hpp"
#include "RndDynamicTexture.h"
#include "../Geometry/RndRenderable.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "RndTextureProcedure_DynamicTextureSource.h"
// include: c:\slayer\pc\slayer\engine\egraphics\material













TRndTextureProcedure_DynamicTextureSource::TRndTextureProcedure_DynamicTextureSource(): // FUNCTION: SHH 0x11079320
	TRndTextureProcedure(TYPE_DYNAMICTEXTURESOURCE, 1, TIDString("UnNamed")),
	m_SamplerIndex(0)
{
}

TRndTextureProcedure_DynamicTextureSource::TRndTextureProcedure_DynamicTextureSource(TResource<TRndMaterial>& material, unsigned int samplerIndex): // FUNCTION: SHH 0x110793d0
	TRndTextureProcedure(TYPE_DYNAMICTEXTURESOURCE, 1, TIDString("UnNamed")),
	m_SamplerIndex(samplerIndex)
{
	m_Material = material;
}

TRndTextureProcedure_DynamicTextureSource::~TRndTextureProcedure_DynamicTextureSource() // FUNCTION: SHH 0x11079490
{
}

void TRndTextureProcedure_DynamicTextureSource::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x110794b0
{
	TRndTextureProcedure::XML_Serialize(formatter);
}

void TRndTextureProcedure_DynamicTextureSource::SynchronizeForMultithreadingInternal() // FUNCTION: SHH 0x110794d0
{
}

void TRndTextureProcedure_DynamicTextureSource::ExecuteUpdate() // FUNCTION: SHH 0x110794e0
{
}

void TRndTextureProcedure_DynamicTextureSource::ExecuteVisible(TRndRenderable* renderable) { // STUB: SHH 0x110794f0 // The inlined TResource::SetPtr and temporary hint construction still differ.
	TRndDynamicTexture* pTexture = GetInputMapping(0).GetTexture();
	if (pTexture) {
		renderable->AddVisualHintToMaterial(m_Material,
			new TRndVisualHintT_Texture(pTexture->GetTextureResourceHandle(), m_SamplerIndex, false));
	}
}
TRndTextureProcedure* TRndTextureProcedure_DynamicTextureSource::CreateInstance() const { // FUNCTION: SHH 0x11079600
	ASSERTMSG(FALSE, "These cannot be instanced!");
	return 0;
}

TRndDynamicTexture* TRndTextureProcedure_DynamicTextureSource::GetOutputTextureInternal(int slotIndex) // FUNCTION: SHH 0x110796a0
{
	return GetInputMapping(0).GetTexture();
}

// FUNCTION: SHH 0x11079800 ??_GTRndTextureProcedure_DynamicTextureSource@@UAEPAXI@Z
