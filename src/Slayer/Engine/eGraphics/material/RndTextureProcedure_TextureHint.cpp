#include "RenderAPI.h"
#include "RndTextureProcedure_TextureHint.h"
#include "StdDynArray.hpp"
#include "RndDynamicTexture.h"
#include "Geometry/rndRenderable.h"
#include "../VisualHints/RndVisualHint_Texture.h"














TRndTextureProcedure_TextureHint::TRndTextureProcedure_TextureHint(): // FUNCTION: SHH 0x1107de10
	TRndTextureProcedure(TYPE_TEXTUREHINT, 1, TIDString("UnNamed")),
	m_SamplerIndex(0),
	m_OveridingVertexSampler(false)
{
	SetFlag(EXECUTE_ONLY_WHEN_VISIBLE, true);
}

TRndTextureProcedure_TextureHint::TRndTextureProcedure_TextureHint(TResource<TRndMaterial>& material, unsigned int samplerIndex): // FUNCTION: SHH 0x1107ded0
	TRndTextureProcedure(TYPE_TEXTUREHINT, 1, TIDString("UnNamed")),
	m_SamplerIndex(samplerIndex),
	m_OveridingVertexSampler(false)
{
	m_Material = material;
}

TRndTextureProcedure_TextureHint::~TRndTextureProcedure_TextureHint() // FUNCTION: SHH 0x1107df90
{
}

void TRndTextureProcedure_TextureHint::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x1107dfb0
{
	TRndTextureProcedure::XML_Serialize(formatter);
}

void TRndTextureProcedure_TextureHint::SynchronizeForMultithreadingInternal() // FUNCTION: SHH 0x1107dfd0
{
}

void TRndTextureProcedure_TextureHint::ExecuteUpdate() // FUNCTION: SHH 0x1107dfe0
{
}
void TRndTextureProcedure_TextureHint::ExecuteVisible(TRndRenderable* renderable) { // FUNCTION: SHH 0x1107dff0
	TRndDynamicTexture* pTexture = GetInputMapping(0).GetTexture();
	if (pTexture) {
		renderable->AddVisualHintToMaterial(m_Material,
			new TRndVisualHintT_Texture(pTexture->GetTextureResourceHandle(), m_SamplerIndex, m_OveridingVertexSampler));
	}
}
TRndTextureProcedure* TRndTextureProcedure_TextureHint::CreateInstance() const { // FUNCTION: SHH 0x1107e110
	ASSERTMSG(FALSE, "These cannot be instanced!");
	return 0;
}

TRndDynamicTexture* TRndTextureProcedure_TextureHint::GetOutputTextureInternal(int slotIndex) // FUNCTION: SHH 0x1107e1b0
{
	return GetInputMapping(0).GetTexture();
}

void TRndTextureProcedure_TextureHint::SetSamplerIndex(unsigned int samplerIndex, bool vertexSampler) // FUNCTION: SHH 0x1107e200
{
	m_SamplerIndex = samplerIndex;
	m_OveridingVertexSampler = vertexSampler;
}

// FUNCTION: SHH 0x1107e350 ??_GTRndTextureProcedure_TextureHint@@UAEPAXI@Z
