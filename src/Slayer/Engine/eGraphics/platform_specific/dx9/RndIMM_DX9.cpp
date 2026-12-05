// path: Slayer\Engine\eGraphics\platform_specific\Dx9\RndIMM_DX9.cpp
#include "../../Geometry/RndIMM.h"
#include "../../system/RndResourceManager.h"
#include "RndResource_DX9.h"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include "StdAssert.h"
#include <d3d9.h>

// Names inferred from which stream releases the buffers.
enum { IMM_BUFFER_OWNED = 1, IMM_BUFFER_SHARED = 8, IMMBUFFER_ONESHOT = 0, IMMBUFFER_STATIC = 1, IMMBUFFER_REUSABLE = 2, IMMBUFFER_EDITABLE = 4, IMMBUFFER_SHARED = 8 };

static void* DefaultCreateVertexBuffer(unsigned int count, unsigned int stride, unsigned int usageFlags, unsigned int memPool, unsigned int& bufferStart, TRndPool*&, TMutex**) // FUNCTION: SHH 0x11165e00 static DefaultCreateVertexBuffer
{
	bufferStart = 0;
	return TRndResourceManager::CreateVertexBuffer(count * stride, usageFlags, memPool, false);
}



static void* DefaultCreateIndexBuffer(unsigned int count, unsigned int stride, unsigned int usageFlags, unsigned int indexType, unsigned int memPool, unsigned int& bufferStart, TRndPool*&) // FUNCTION: SHH 0x11165e30 static DefaultCreateIndexBuffer
{
	bufferStart = 0;
	return TRndResourceManager::CreateIndexBuffer(count * stride, usageFlags, indexType, memPool, false);
}



static void DefaultDestroyVertexBuffer(void* pBuffer, TRndPool*) // FUNCTION: SHH 0x11165e60 static DefaultDestroyVertexBuffer
{
	if (pBuffer)
		TRndResourceManager::Destroy(static_cast<TRndVertexBufferResource*>(pBuffer));
}

static void DefaultDestroyIndexBuffer(void* pBuffer, TRndPool*) // FUNCTION: SHH 0x11165e80 static DefaultDestroyIndexBuffer
{
	if (pBuffer)
		TRndResourceManager::Destroy(static_cast<TRndIndexBufferResource*>(pBuffer));
}

void TRndImmGeometry::SetCreateVertexBufferCallback(void*(*callBack)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int&, TRndPool*&, TMutex**)) // FUNCTION: SHH 0x11165b90
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dataStream) / sizeof(m_dataStream[0])); ++i)
		m_dataStream[i][0].CreateVertexBuffer = callBack;
}




void TRndImmGeometry::SetCreateControlBufferCallback(void*(*callBack)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int&, TRndPool*&, TMutex**)) // FUNCTION: SHH 0x11165bd0
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dataStream) / sizeof(m_dataStream[0])); ++i)
		m_dataStream[i][1].CreateVertexBuffer = callBack;
}




void TRndImmGeometry::SetCreateIndexBufferCallback(void*(*callBack)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int&, TRndPool*&)) // FUNCTION: SHH 0x11165c10
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dataStream) / sizeof(m_dataStream[0])); ++i)
		m_dataStream[i][0].CreateIndexBuffer = callBack;
}




void TRndImmGeometry::SetDestroyVertexBufferCallback(void (*callBack)(void*, TRndPool*)) // FUNCTION: SHH 0x11165c50
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dataStream) / sizeof(m_dataStream[0])); ++i)
		m_dataStream[i][0].DestroyVertexBuffer = callBack;
}




void TRndImmGeometry::SetDestroyControlBufferCallback(void (*callBack)(void*, TRndPool*)) // FUNCTION: SHH 0x11165c90
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dataStream) / sizeof(m_dataStream[0])); ++i)
		m_dataStream[i][1].DestroyVertexBuffer = callBack;
}




void TRndImmGeometry::SetDestroyIndexBufferCallback(void (*callBack)(void*, TRndPool*)) // FUNCTION: SHH 0x11165cd0
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dataStream) / sizeof(m_dataStream[0])); ++i)
		m_dataStream[i][0].DestroyIndexBuffer = callBack;
}
















void TRndImmStream::Clean() // FUNCTION: SHH 0x11165d10
{
	m_pBuffer = 0;
	m_pIndex = 0;
	m_index = 0;
	m_indexIncrement = 0;
	m_format.Clean();
	m_updateBuffer = 0;
	m_pEditableBase = 0;
	m_pBufferBase = 0;
	m_bufferStart = 0;
	m_bufferType = 0;
	m_minVertexEditable = 0;
	m_maxVertexEditable = 0;
	m_bIsIndexed = false;
	m_numVertsAllocated = 0;
	m_pD3DVB = 0;
	m_pD3DIB = 0;
	m_pVBPool = 0;
	m_pIBPool = 0;
	CreateVertexBuffer = DefaultCreateVertexBuffer;
	CreateIndexBuffer = DefaultCreateIndexBuffer;
	DestroyVertexBuffer = DefaultDestroyVertexBuffer;
	DestroyIndexBuffer = DefaultDestroyIndexBuffer;
}










void TRndImmStream::Destroy() // FUNCTION: SHH 0x11165ea0
{
	if (!(m_bufferType & IMM_BUFFER_SHARED) && (m_bufferType & IMM_BUFFER_OWNED))
	{
		DestroyVertexBuffer(m_pD3DVB, m_pVBPool);
		DestroyIndexBuffer(m_pD3DIB, m_pIBPool);
		if (m_pEditableBase)
			delete[] m_pEditableBase;
	}
	m_bufferStart = 0;
	m_pD3DVB = 0;
	m_pD3DIB = 0;
	m_pVBPool = 0;
	m_pIBPool = 0;
	m_pEditableBase = 0;
}


















void TRndImmStream::Prepare(const unsigned int buffType, const bool bMultiStripped, const unsigned int numVerts, const TRndImmStreamFormat* pFormat) // FUNCTION: SHH 0x11165f60
{
	if (pFormat)
		m_format = *pFormat;
	else
		m_format.Clean();

	if (bMultiStripped)
		m_numIndicesAllocated = static_cast<unsigned short>(numVerts * 6 / 4 + 2);
	else
		m_numIndicesAllocated = static_cast<unsigned short>(numVerts);

	m_bIsMultiStrip = bMultiStripped;
	m_bufferType = buffType;
	m_numVertsAllocated = numVerts;
	m_idxUnedited = m_bIsMultiStrip;
	m_idxEdited = 0;
	m_bIsIndexed = m_bIsMultiStrip;
	m_maxVertexEdited = 0;
	m_maxIndexEdited = 0;
	m_pEditableBase = 0;
	m_bufferStart = 0;
	m_pBuffer = 0;
	m_pD3DVB = 0;
	m_pD3DIB = 0;
	m_pVBPool = 0;
	m_pIBPool = 0;
}

TRndImmVtxFormat* TRndImmGeometry::GetVertexFormat(const unsigned int vtxComponents) // FUNCTION: SHH 0x11166060
{
	const unsigned char lookup = s_vtxFmtLookup[vtxComponents];
	ASSERTMSG(lookup!=255, TString("Unsupported vertex format"));
	TRndImmVtxFormat* pFormat = &s_vtxFormats[lookup];
	return pFormat;
}


































































// STUB: SHH 0x11166150 // Recover the vertex and index allocation branches in Create.

































bool TRndImmStream::Lock(int rangeStart, int rangeLength) // FUNCTION: SHH 0x11166440
{
	if (!(m_bufferType & IMMBUFFER_SHARED))
	{
		bool bSuccess = true;
		bool bRet = true;
		Unlock();
		if (!m_pD3DVB)
		{
			bSuccess = Create();
			if (!bSuccess)
				return false;
		}
		if (m_pEditableBase)
		{
			unsigned int rangeEnd = m_numVertsAllocated;
			if (rangeLength != -1)
			{ rangeEnd = rangeStart + rangeLength;
				ASSERT(rangeEnd <= m_numVertsAllocated);
			}

			ASSERT(rangeStart >= 0);
			ASSERTMSG(rangeStart <= m_maxVertexEdited, "There will be a gap in the vertex buffer!!!");
			ASSERTMSG(!m_maxVertexEdited || !m_bIsMultiStrip || (m_bIsMultiStrip && (rangeEnd <= m_maxVertexEdited)), "Cannot append vertices to breakable strips!!!");
			m_minVertexEditable = rangeStart;
			m_maxVertexEditable = rangeEnd;
			m_index = static_cast<unsigned short>(rangeStart);
			m_updateBuffer = 1;
			m_pBufferBase = m_pEditableBase;
			m_pBuffer = m_pEditableBase + m_format.m_stride * rangeStart;
			if (m_indexIncrement)
			{
				m_pIndexBase = reinterpret_cast<unsigned short*>(m_pEditableBase + m_format.m_stride * m_numVertsAllocated);
				m_pIndex = m_pIndexBase + rangeStart;
			}
		}
		else
		{
			unsigned int lockFlags = 0;
			unsigned int stride = m_format.m_stride;





			ASSERTMSG((m_bufferType == IMMBUFFER_ONESHOT) || (m_bufferType & (IMMBUFFER_EDITABLE|IMMBUFFER_REUSABLE)) || ((m_bufferType == IMMBUFFER_STATIC) && (m_maxVertexEdited==0)), "Cannot change this buffer!");
			if (m_bufferType & (IMMBUFFER_REUSABLE | IMMBUFFER_EDITABLE))
			{
				if (m_bufferType & IMMBUFFER_REUSABLE)
				{
					m_idxUnedited = m_bIsMultiStrip;
					m_bIsIndexed = m_bIsMultiStrip;
					m_maxVertexEdited = 0;
					m_maxIndexEdited = 0;
					m_index = 0;
				}
				lockFlags = D3DLOCK_DISCARD;
			}
			else if (m_bufferType == IMMBUFFER_ONESHOT && s_bDiscardDynamicBuffer[0])
			{
				lockFlags = D3DLOCK_DISCARD;
				s_bDiscardDynamicBuffer[0] = false;
			}
			m_updateBuffer = 0;
			if (m_pD3DVB->Lock(m_bufferStart * stride, m_numVertsAllocated * stride, reinterpret_cast<void**>(&m_pBuffer), lockFlags) == D3D_OK)
			{
				m_pBufferBase = m_pBuffer;
				if (m_pD3DIB)
				{
					if (m_pD3DIB->Lock(m_indexStart * 2, m_numIndicesAllocated * 2, reinterpret_cast<void**>(&m_pIndex), lockFlags) == D3D_OK)
						m_pIndexBase = m_pIndex;
					else
						bRet = false;
				}
			}
			else
				bRet = false;
		}
		m_breakStrip = 0;
		return bRet && bSuccess;
	}
	return false;
}

void TRndImmStream::Unlock() // FUNCTION: SHH 0x111668d0
{
	if (m_pBuffer)
	{
		if (!m_pEditableBase)
		{
			m_pD3DVB->Unlock();
			if (m_pD3DIB)
				m_pD3DIB->Unlock();
		}
		unsigned int numVerts = (m_pBuffer - m_pBufferBase) / m_format.m_stride;
		int numIndices = m_pIndex - m_pIndexBase;
		if (numVerts > m_maxVertexEdited)
			m_maxVertexEdited = numVerts;
		if (numIndices > m_maxIndexEdited)
		{
			m_maxIndexEdited = static_cast<unsigned short>(numIndices);
			if (m_pEditableBase)
				m_updateBuffer |= 2;
		}
		m_pBuffer = 0;
		if (m_idxUnedited)
		{
			m_idxUnedited = 0;
			m_pIndex = &m_index;
			m_pIndexBase = &m_index;
			m_indexIncrement = 0;
		}
	}
}






void TRndImmStream::Share(TRndImmStream* pStream) // FUNCTION: SHH 0x111669d0
{
	if (m_bufferType & IMM_BUFFER_OWNED)
	{
		MemCpy(this, pStream, sizeof(*this));
		m_bufferType |= IMM_BUFFER_SHARED;
		m_pBuffer = 0;
	}
}











void* TRndImmStream::RawLock(unsigned int vertexCount) // FUNCTION: SHH 0x11166a20
{
	ASSERTMSG((vertexCount <= m_numVertsAllocated), "Not enough vertices allocated for raw lock!!");
	if (Lock(0, -1))
	{
		m_pBuffer = m_pBufferBase + m_format.m_stride * vertexCount;
		return m_pBufferBase;
	}
	return 0;
}















void TRndImmStream::RawUnlock() // FUNCTION: SHH 0x11166b00
{
	Unlock();
}


void TRndImmStream::UpdateEditable() // FUNCTION: SHH 0x11166b20
{
	if (m_pD3DVB)
	{
		unsigned int bytesToCopy = m_format.m_stride * m_maxVertexEdited;
		void* pLocked;
		m_pD3DVB->Lock(0, bytesToCopy, &pLocked, D3DLOCK_DISCARD);
		MemCpy(pLocked, m_pEditableBase, bytesToCopy);
		m_pD3DVB->Unlock();
	}
	if (m_pD3DIB && (m_updateBuffer & 2))
	{
		unsigned int idxSize = m_maxIndexEdited * 2;
		unsigned char* pSrcIdx = m_pEditableBase + m_format.m_stride * m_numVertsAllocated;
		void* pDestIdx;
		m_pD3DIB->Lock(0, idxSize, &pDestIdx, D3DLOCK_DISCARD);
		MemCpy(pDestIdx, pSrcIdx, idxSize);
		m_pD3DIB->Unlock();
	}
	m_updateBuffer = 0;
}












































































// STUB: SHH 0x11166c10 // Recover the renderer state and per-stream draw path.


































































































































