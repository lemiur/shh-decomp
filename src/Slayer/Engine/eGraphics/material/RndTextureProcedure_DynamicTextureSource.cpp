#include "RenderAPI.h"
#include <RndTextureProcedure.h>
#include "StdDynArray.hpp"
#include "RndDynamicTexture.h"
#include "Geometry/rndRenderable.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "RndTextureProcedure_DynamicTextureSource.h"
// include: c:\slayer\pc\slayer\engine\egraphics\material











// Starts with sampler 0 and no material, which means that the texture is replaced on the whole renderable.
TRndTextureProcedure_DynamicTextureSource::TRndTextureProcedure_DynamicTextureSource(): // FUNCTION: SHH 0x11079320
	TRndTextureProcedure(TYPE_DYNAMICTEXTURESOURCE, 1, TIDString("UnNamed")),
	m_SamplerIndex(0)
{
}
// Prepares to replace the texture that the given material uses in the given sampler.
TRndTextureProcedure_DynamicTextureSource::TRndTextureProcedure_DynamicTextureSource(TResource<TRndMaterial>& material, unsigned int samplerIndex): // FUNCTION: SHH 0x110793d0
	TRndTextureProcedure(TYPE_DYNAMICTEXTURESOURCE, 1, TIDString("UnNamed")),
	m_SamplerIndex(samplerIndex)
{
	m_Material = material;
}
// Nothing to release beyond the members.
TRndTextureProcedure_DynamicTextureSource::~TRndTextureProcedure_DynamicTextureSource() // FUNCTION: SHH 0x11079490
{
}
// Has no settings of its own; the base class does not read or write any either.
void TRndTextureProcedure_DynamicTextureSource::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x110794b0
{
	TRndTextureProcedure::XML_Serialize(formatter);
}
// Does nothing.
void TRndTextureProcedure_DynamicTextureSource::SynchronizeForMultithreadingInternal() // FUNCTION: SHH 0x110794d0
{
}
// Does nothing; the work is done per renderable in ExecuteVisible().
void TRndTextureProcedure_DynamicTextureSource::ExecuteUpdate() // FUNCTION: SHH 0x110794e0
{
}
// Makes a visible renderable use the connected procedure's texture in the chosen sampler.
void TRndTextureProcedure_DynamicTextureSource::ExecuteVisible(TRndRenderable* renderable) { // FUNCTION: SHH 0x110794f0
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
// Passes on the texture of the connected procedure, or 0 when nothing is connected.
TRndDynamicTexture* TRndTextureProcedure_DynamicTextureSource::GetOutputTextureInternal(int slotIndex) // FUNCTION: SHH 0x110796a0
{
	return GetInputMapping(0).GetTexture();
}

// FUNCTION: SHH 0x11079800 ??_GTRndTextureProcedure_DynamicTextureSource@@UAEPAXI@Z
