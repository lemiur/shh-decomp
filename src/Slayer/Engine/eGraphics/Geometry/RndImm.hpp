#ifndef RNDIMM_HPP
#define RNDIMM_HPP

// The inline vertex writers of TRndImmStreamAPI. Each writes one attribute of the current vertex through the
// stream format's byte offset for that attribute; Next moves to the following vertex and emits its index.
// The bodies sit on the lines of the original header (rndimm.hpp in the X360 PDB), which the asserts record.

#include "RndVtxFormat.h"
// Inline bodies of RndImm.h. Each sits on the line its retail assert records (rndimm.hpp __LINE__).
// Only the bodies retail emits out of line are recovered so far; the other rndimm.hpp inlines are declared in RndIMM.h.















































































































































































































































































inline void TRndImmStreamAPI::Next()
{

	ASSERT(m_pBuffer);
	ASSERT(m_index < m_maxVertexEditable);

	// A pending strip break repeats the previous index, joining the strips with degenerate triangles.
	if (m_breakStrip)
	{

		ASSERT(m_index > 0);

		*m_pIndex = m_index - 1;
		m_pIndex += m_indexIncrement;

		m_breakStrip--;
	}


	m_pBuffer += m_format.m_stride;
	*m_pIndex = m_index;
	m_index++;
	m_pIndex += m_indexIncrement;

}


inline void TRndImmStreamAPI::BreakStrip()
{

	ASSERT(m_bIsMultiStrip);

	m_breakStrip = 2;

}


inline void TRndImmStreamAPI::NextAndBreakStrip()
{

	ASSERT(m_pBuffer);

	Next();
	BreakStrip();

}




inline void TRndImmStreamAPI::SetPosition(float x, float y, float z)
{
	const TRndImmVtxElementData& element = m_format.m_element[RND_VTXATTRIBUTEUSAGE_POSITION][0];


	ASSERT(m_pBuffer);
	ASSERT(element.m_offset != IMM_INVALID_OFFSET);

	float* pPosition = reinterpret_cast<float*>(m_pBuffer + element.m_offset);

	pPosition[0] = x;
	pPosition[1] = y;
	pPosition[2] = z;

}


inline void TRndImmStreamAPI::SetPosition(const TVector& pos)
{
	SetPosition(pos.x, pos.y, pos.z);
}


inline void TRndImmStreamAPI::SetUV(float u, float v)
{
	const TRndImmVtxElementData& element = m_format.m_element[RND_VTXATTRIBUTEUSAGE_TEXCOORD][0];


	ASSERT(m_pBuffer);
	ASSERT(element.m_offset != IMM_INVALID_OFFSET);

	float* pUV = reinterpret_cast<float*>(m_pBuffer + element.m_offset);

	pUV[0] = u;
	pUV[1] = v;

inline void TRndImm::SetDebugVisualHintWireFrame(bool w)
{
	TRndImmHelperData& tmpData = s_helperData[0]; // the PC build has one buffer set
	ASSERT(tmpData.m_pIMMGeom);
	tmpData.m_pIMMGeom->VisualHint_SetDebugWireFrame(w);
}


































inline void TRndImmStream::SetElementCount(const unsigned short num)
{
	ASSERTMSG(m_numVertsAllocated==0, "This stream has already been created!!!");
	m_numVertsAllocated = num;
}





















































































































































inline void TRndImmStreamAPI::SetData(void* pData)
{
	MemCpy(m_pBuffer, pData, m_format.m_stride);
}

#endif
