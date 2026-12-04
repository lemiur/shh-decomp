#include "../../Geometry/RndIMM.h"
#include "../../system/RndResourceManager.h"
#include "StdMemory.h"
#include "StdMem_Track.h"

// Names inferred from which stream releases the buffers.
enum { IMM_BUFFER_OWNED = 1, IMM_BUFFER_SHARED = 8 };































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






// STUB: SHH 0x11166060 // GetVertexFormat requires the PC s_vtxFormats declaration and component lookup.


































































// STUB: SHH 0x11166150 // Recover the vertex and index allocation branches in Create.




































































// STUB: SHH 0x11166440 // Recover the dynamic-buffer selection and lock ranges.









































































































































































// STUB: SHH 0x111668d0 // Recover the renderer unlock and resource-state update.

















































void TRndImmStream::Share(TRndImmStream* pStream) // FUNCTION: SHH 0x111669d0
{
	if (m_bufferType & IMM_BUFFER_OWNED)
	{
		MemCpy(this, pStream, sizeof(*this));
		m_bufferType |= IMM_BUFFER_SHARED;
		m_pBuffer = 0;
	}
}











// STUB: SHH 0x11166a20 // Recover the retail file path and assert for the raw lock.















void TRndImmStream::RawUnlock() // FUNCTION: SHH 0x11166b00
{
	Unlock();
}


// STUB: SHH 0x11166b20 // Recover the GPU upload and editable buffer ranges.












































































// STUB: SHH 0x11166c10 // Recover the renderer state and per-stream draw path.


































































































































