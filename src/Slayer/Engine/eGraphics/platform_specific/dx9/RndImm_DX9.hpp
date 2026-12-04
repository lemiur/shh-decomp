#ifndef RNDIMM_DX9_HPP
#define RNDIMM_DX9_HPP

// The DX9 colour writers of TRndImmStreamAPI: a vertex colour is one packed D3DCOLOR (A8R8G8B8).

#include "StdColor.h"


inline void TRndImmStreamAPI::SetColor(const TColor& col)
{
	const TRndImmVtxElementData& element = m_format.m_element[RND_VTXATTRIBUTEUSAGE_COLOR][0];


	ASSERT(m_pBuffer);
	ASSERT(element.m_offset != IMM_INVALID_OFFSET);

	unsigned int* pVertexColor = reinterpret_cast<unsigned int*>(m_pBuffer + element.m_offset);

	*pVertexColor = col.Data();

}




#endif
