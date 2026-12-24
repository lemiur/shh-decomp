// path: Slayer\Engine\eGraphics\platform_specific\Dx9\RndIMM_DX9.cpp
#include "RenderAPI.h"
#include "../../system/RndResourceManager.h"
#include "RndResource_DX9.h"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include "StdAssert.h"
#include <d3d9.h>
#include "System/RndCameraState.hpp"
#include "../../Geometry/RndVtxFormat.h"
#include "StdStatistics.h"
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






// Default way to free a stream's index buffer: returns it to the resource manager. The pool is not used.
static void DefaultDestroyIndexBuffer(void* pBuffer, TRndPool*) // FUNCTION: SHH 0x11165e80 static DefaultDestroyIndexBuffer
{
	if (pBuffer)
		TRndResourceManager::Destroy(static_cast<TRndIndexBufferResource*>(pBuffer));
}
// Replaces the function that allocates the vertex buffer of this batch.
void TRndImmGeometry::SetCreateVertexBufferCallback(void*(*callBack)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int&, TRndPool*&, TMutex**)) // FUNCTION: SHH 0x11165b90
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dataStream) / sizeof(m_dataStream[0])); ++i)
		m_dataStream[i][0].CreateVertexBuffer = callBack;
}



// Replaces the function that allocates the control stream's buffer (the per-instance data).
void TRndImmGeometry::SetCreateControlBufferCallback(void*(*callBack)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int&, TRndPool*&, TMutex**)) // FUNCTION: SHH 0x11165bd0
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dataStream) / sizeof(m_dataStream[0])); ++i)
		m_dataStream[i][1].CreateVertexBuffer = callBack;
}



// Replaces the function that allocates the index buffer of this batch.
void TRndImmGeometry::SetCreateIndexBufferCallback(void*(*callBack)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int&, TRndPool*&)) // FUNCTION: SHH 0x11165c10
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dataStream) / sizeof(m_dataStream[0])); ++i)
		m_dataStream[i][0].CreateIndexBuffer = callBack;
}



// Replaces the function that frees the vertex buffer; it must fit the function that allocated it.
void TRndImmGeometry::SetDestroyVertexBufferCallback(void (*callBack)(void*, TRndPool*)) // FUNCTION: SHH 0x11165c50
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dataStream) / sizeof(m_dataStream[0])); ++i)
		m_dataStream[i][0].DestroyVertexBuffer = callBack;
}



// Replaces the function that frees the control stream's buffer (the per-instance data).
void TRndImmGeometry::SetDestroyControlBufferCallback(void (*callBack)(void*, TRndPool*)) // FUNCTION: SHH 0x11165c90
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dataStream) / sizeof(m_dataStream[0])); ++i)
		m_dataStream[i][1].DestroyVertexBuffer = callBack;
}



// Replaces the function that frees the index buffer; it must fit the function that allocated it.
void TRndImmGeometry::SetDestroyIndexBufferCallback(void (*callBack)(void*, TRndPool*)) // FUNCTION: SHH 0x11165cd0
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dataStream) / sizeof(m_dataStream[0])); ++i)
		m_dataStream[i][0].DestroyIndexBuffer = callBack;
}
enum eIMMBankType { IMMBANKTYPE_VERTEX = 0, IMMBANKTYPE_INDEX = 1, IMMBANKTYPE_MAX = 2 };
struct TRndImmBank { unsigned int m_allocatedSpace; unsigned int m_totalSpace; void* m_pBuffer; void Create(int allocatedBytes, eIMMBankType bankType); void Destroy(eIMMBankType bankType); };
struct TRndImmBankPool { TRndImmBank m_bank[1][33]; unsigned short m_numBanksAllocated; unsigned short m_bankType; void Create(unsigned int allocatedBanks, int allocatedBytes, int remainderBytes, eIMMBankType bankType); void Destroy(); void OnMapUnload(); unsigned int GetBuffer(unsigned int numElements, int elementSize, void** ppBuffer); };











// Resets the stream to an empty, unallocated state with the default buffer callbacks. It only forgets the
// buffers it had: call Destroy first to free them.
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








// Frees the stream's vertex, index and editable buffers. One-shot buffers and buffers shared with another
// stream are only forgotten, because this stream does not own them.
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
















// Sets the buffer type, size and vertex format for a new batch; the buffers themselves are made at the first
// lock. A multi-strip batch also gets room for six indices per four vertices, so that strips can be broken.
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
// Looks up the vertex format for a set of components (position, colour and so on); asserts if there is none.
TRndImmVtxFormat* TRndImmGeometry::GetVertexFormat(const unsigned int vtxComponents) // FUNCTION: SHH 0x11166060
{
	const unsigned char lookup = s_vtxFmtLookup[vtxComponents];
	ASSERTMSG(lookup!=255, TString("Unsupported vertex format"));
	TRndImmVtxFormat* pFormat = &s_vtxFormats[lookup];
	return pFormat;
}

// Allocates the vertex buffer and, for indexed streams, the index buffer. One-shot streams take a slice of the
// shared banks; it returns false when these are full. The others get buffers of their own, and by default a
// failure to create one aborts instead; editable ones also keep a copy in main memory.
bool TRndImmStream::Create() // FUNCTION: SHH 0x11166150
{
	ASSERTMSG(m_format.m_stride, "Stream has no vertex format!!!");
	const unsigned int stride = m_format.m_stride;
	bool createSucceed = true;
	m_pIndex = &m_index;
	m_pIndexBase = &m_index;
	m_minVertexEditable = 0;
	m_maxVertexEditable = m_numVertsAllocated;
	m_minIndexEditable = 0;
	m_maxIndexEditable = m_numIndicesAllocated;
	m_index = 0;
	m_indexStart = 0;
	m_indexIncrement = 0;
	if (m_bufferType == IMMBUFFER_ONESHOT)
	{
		const unsigned int instanceIndex = 0;
		m_bufferStart = static_cast<unsigned short>(s_bankPool[0][0].GetBuffer(m_numVertsAllocated, stride, reinterpret_cast<void**>(&m_pD3DVB)));
		if (!m_pD3DVB)
			return false;
		if (m_bIsIndexed)
		{
			m_indexStart = static_cast<unsigned short>(s_bankPool[1][0].GetBuffer(m_numIndicesAllocated, sizeof(unsigned short), reinterpret_cast<void**>(&m_pD3DIB)));
			m_indexIncrement = 1;
			if (!m_pD3DIB)
				return false;
		}
	}
	else
	{
		unsigned int usageFlags = D3DUSAGE_WRITEONLY;
		unsigned int bufferStart;
		unsigned int idxStart;
		if (m_bufferType & (IMMBUFFER_REUSABLE | IMMBUFFER_EDITABLE))
		{
			if (m_bufferType & IMMBUFFER_EDITABLE)
			{
				const unsigned int vtxMemRequired = m_numVertsAllocated * stride;
				const unsigned int idxMemRequired = m_numIndicesAllocated * sizeof(unsigned short);
				unsigned int totalMemRequired = vtxMemRequired;
				if (m_bIsMultiStrip)
					totalMemRequired += idxMemRequired;
				m_pEditableBase = new unsigned char[totalMemRequired];
			}
			usageFlags = D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY;
		}
		m_pD3DVB = static_cast<TRndVertexBufferResource*>(CreateVertexBuffer(m_numVertsAllocated, stride, usageFlags, D3DPOOL_DEFAULT, bufferStart, m_pVBPool, 0));
		if (m_pD3DVB)
		{
			m_bufferStart = static_cast<unsigned short>(bufferStart);
			if (m_bIsIndexed)
			{
				m_pD3DIB = static_cast<TRndIndexBufferResource*>(CreateIndexBuffer(m_numIndicesAllocated, sizeof(unsigned short), usageFlags, D3DFMT_INDEX16, D3DPOOL_DEFAULT, idxStart, m_pIBPool));
				if (m_pD3DIB)
				{
					m_indexStart = static_cast<unsigned short>(idxStart);
					m_indexIncrement = 1;
				}
				else
					createSucceed = false;
			}
		}
		else
			createSucceed = false;
	}
	return createSucceed;
}


























// Opens the stream for writing vertices and allocates its buffers if needed. For an editable stream the range
// selects which vertices to rewrite in the main memory copy (-1 means up to the end); other streams ignore the
// range and lock the whole buffer. Returns false for a shared stream or when allocating or locking fails.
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
// Ends writing: unlocks the buffers and records how many vertices and indices have been filled so far.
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




// Makes this stream use the buffers of another stream, which keeps owning them. A shared stream can't be
// locked, and Destroy leaves its buffers alone. Does nothing if this is a one-shot stream.
void TRndImmStream::Share(TRndImmStream* pStream) // FUNCTION: SHH 0x111669d0
{
	if (m_bufferType & IMM_BUFFER_OWNED)
	{
		MemCpy(this, pStream, sizeof(*this));
		m_bufferType |= IMM_BUFFER_SHARED;
		m_pBuffer = 0;
	}
}









// Locks the stream and returns its start, so that the caller can fill in whole vertices directly. All
// vertexCount vertices count as written. Returns null when the lock fails; end with RawUnlock.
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














// Ends a RawLock.
void TRndImmStream::RawUnlock() // FUNCTION: SHH 0x11166b00
{
	Unlock();
}

// Copies the written vertices, and the indices if their number grew, from main memory to Direct3D's buffers.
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






// Draws the batch with its own vertex format, once per entry of the control stream when that has data. A render
// range set beforehand limits what is drawn; the range and the constants callback are cleared afterwards.
void TRndImmGeometry::Render() // FUNCTION: SHH 0x11166c10
{
	TRndImmStream* dataStream = m_dataStream[0];
	{
		static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0;
		static TIDString __s_statName("Immediate mode batches");
		__s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, static_cast<EStatCategory>(5), 1);
	}
	if (m_coordSystem)
	{
		TRndDriver::SetVertexShaderConstant(0, reinterpret_cast<const float*>(&TRndCameraState::GetShaderScreenViewportMatrix()), 0, 1, 4);
	}
	if (m_setConstants)
		m_setConstants();

	TRndDriver::SetVertexDeclaration(reinterpret_cast<IDirect3DVertexDeclaration9*>(m_pVtxFmt->GetPlatformSpecificHandle()));

	if (dataStream[1].m_maxVertexEdited)
	{
		TRndDriver::SetStreamSourceFreq(0, D3DSTREAMSOURCE_INDEXEDDATA | dataStream[1].m_maxVertexEdited);
		TRndDriver::SetStreamSourceFreq(1, D3DSTREAMSOURCE_INSTANCEDATA | 1);
	}

	TRndImmStream* pStream = dataStream;
	for (unsigned int streamNum = 0; streamNum < 2; ++streamNum)
	{
		ASSERTMSG(pStream->m_pBuffer==NULL, "Buffer was locked but not unlocked!");
		if (pStream->m_maxVertexEdited)
		{
			if (pStream->m_updateBuffer)
				pStream->UpdateEditable();
			TRndDriver::SetStreamSource(static_cast<unsigned char>(streamNum), pStream->m_pD3DVB, pStream->m_bufferStart * pStream->m_format.m_stride, pStream->m_format.m_stride);
		}
		++pStream;
	}

	const TRndImmPrim& primData = s_primTranslate[m_primType];
	if (!dataStream[0].m_pD3DIB)
	{
		{
			static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0;
			static TIDString __s_statName("Immediate mode primitives");
			__s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, static_cast<EStatCategory>(5), static_cast<int>(dataStream[0].m_maxVertexEdited / primData.m_scale + primData.m_add));
		}
		if (m_renderRangeStart == -1)
			m_renderRangeStart = 0;
		if (m_renderRangeCount == -1)
			m_renderRangeCount = static_cast<unsigned int>(dataStream[0].m_maxVertexEdited / primData.m_scale + primData.m_add);
		TRndDriver::DrawPrimitive(static_cast<D3DPRIMITIVETYPE>(primData.m_primitiveType), m_renderRangeStart, m_renderRangeCount);
	}
	else
	{
		{
			static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0;
			static TIDString __s_statName("Immediate mode primitives");
			__s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, static_cast<EStatCategory>(5), static_cast<int>(dataStream[0].m_maxIndexEdited / primData.m_scale + primData.m_add));
		}
		TRndDriver::SetIndices(dataStream[0].m_pD3DIB);
		if (m_renderRangeStart == -1)
			m_renderRangeStart = dataStream[0].m_indexStart;
		if (m_renderRangeCount == -1)
			m_renderRangeCount = static_cast<unsigned int>(dataStream[0].m_maxIndexEdited / primData.m_scale + primData.m_add);
		TRndDriver::DrawIndexedPrimitive(static_cast<D3DPRIMITIVETYPE>(primData.m_primitiveType), 0, 0, dataStream[0].m_maxVertexEdited, m_renderRangeStart, m_renderRangeCount);
	}
	m_renderRangeCount = -1;
	m_renderRangeStart = -1;
	TRndDriver::SetStreamSourceFreq(0, 1);
	TRndDriver::SetStreamSourceFreq(1, 1);
	m_setConstants = 0;
}


































































































































