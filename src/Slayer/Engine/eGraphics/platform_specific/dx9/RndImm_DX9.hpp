#ifndef RNDIMM_DX9_HPP
#define RNDIMM_DX9_HPP

// The DX9 colour writers of TRndImmStreamAPI: a vertex colour is one packed D3DCOLOR (A8R8G8B8).

#include "StdColor.h"
#include "../../RndColor.h"

inline void TRndImmStreamAPI::SetColor(const TColor& col) // FUNCTION: SHH 0x1019a2b0
{
	const TRndImmVtxElementData& element = m_format.m_element[RND_VTXATTRIBUTEUSAGE_COLOR][0];


	ASSERT(m_pBuffer);
	ASSERT(element.m_offset != IMM_INVALID_OFFSET);

	unsigned int* pVertexColor = reinterpret_cast<unsigned int*>(m_pBuffer + element.m_offset);

	*pVertexColor = col.Data();

}

inline void TRndImmStreamAPI::SetColor(const TRGBA& col) // FUNCTION: SHH 0x1019a1a0
{
	SetColor(TColor(((unsigned int)(col.a * 255.0f) << 24) | ((unsigned int)(col.r * 255.0f) << 16) | ((unsigned int)(col.g * 255.0f) << 8) | (unsigned int)(col.b * 255.0f)));
}

inline void TRndImmStreamAPI::SetColor(const unsigned int r, const unsigned int g, const unsigned int b, const unsigned int a)
{
	SetColor(TColor((a << 24) | (r << 16) | (g << 8) | b));
}





inline void TRndImmStreamAPI::SetAttribute(TRndVtxAttributeUsage usage, const TColor& attribute, unsigned int ordinal) // FUNCTION: SHH 0x101b16a0
{
	const TRndImmVtxElementData& element = m_format.m_element[usage][ordinal];

	ASSERT(m_pBuffer);
	ASSERT(element.m_offset != IMM_INVALID_OFFSET);
	ASSERT(element.m_size == sizeof(TColor));

	unsigned int* pDest = reinterpret_cast<unsigned int*>(m_pBuffer + element.m_offset);
	const unsigned int color = attribute.Data();
	*pDest = color;

}



inline void TRndImmStreamAPI::SetAttribute(TRndVtxAttributeUsage usage, const TRndColor& attribute, unsigned int ordinal) // FUNCTION: SHH 0x1110be20
{	SetAttribute(usage, TColor(static_cast<unsigned char>(attribute.a * 255.0), static_cast<unsigned char>(attribute.r * 255.0), static_cast<unsigned char>(attribute.g * 255.0), static_cast<unsigned char>(attribute.b * 255.0)), ordinal);
}

#endif
