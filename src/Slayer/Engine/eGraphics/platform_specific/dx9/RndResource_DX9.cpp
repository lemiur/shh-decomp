#include "../../system/RndResourceManager.h"
#include "RndResource_DX9.h"
#include <d3d9.h>
#include "RndDriver_DX9.hpp"
#include "../../../../Standard/StdCriticalSection.h"
#include "../../../../Standard/StdSimple.h"
#include "../../../../Standard/StdMem_util.h"
#include "../../../../Standard/StdMem_Track.h"





















namespace TRndResourceManager
{
void Init(void* pHeapBaseAddress, unsigned int heapSize, void* pMainBaseAddress, unsigned int mainHeapSize) // FUNCTION: SHH 0x1116f400
{
}


void Shutdown() // FUNCTION: SHH 0x1116f410
{
}


void OnMapUnload() // FUNCTION: SHH 0x1116f420
{
}
}
// GLOBAL: SHH 0x11e5d91c
static TRndResource* s_pFirstResource;
// GLOBAL: SHH 0x11901574
static TRndResource** s_ppLastResource = &s_pFirstResource;

int TRndVertexBufferResource::Create(unsigned int length, unsigned int usage, unsigned int pool, bool bMapLocal) // STUB: SHH 0x1116eb70 // Bytes match; match cannot verify s_ppLastResource's relocation into uninitialised storage.
{
	TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Enter();
	HRESULT hr = gpD3DDevice->CreateVertexBuffer(length, usage, 0, static_cast<D3DPOOL>(pool), &m_pBuffer, 0);
	TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Exit();
	m_length = length;
	m_usage = usage;
	m_pool = pool;
	if (hr == D3D_OK && pool != D3DPOOL_MANAGED)
	{
		if (!bMapLocal)
			m_pLocalCopy = new unsigned char[length];
		m_ppPrev = s_ppLastResource;
		m_pNext = 0;
		*m_ppPrev = this;
		s_ppLastResource = &m_pNext;
	}
	return hr;
}

int TRndIndexBufferResource::Create(unsigned int length, unsigned int usage, unsigned int format, unsigned int pool, bool bMapLocal) // STUB: SHH 0x1116ec50 // Bytes match; match cannot verify s_ppLastResource's relocation into uninitialised storage.
{
	TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Enter();
	HRESULT hr = gpD3DDevice->CreateIndexBuffer(length, usage, static_cast<D3DFORMAT>(format), static_cast<D3DPOOL>(pool), &m_pBuffer, 0);
	TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Exit();
	m_length = length;
	m_usage = usage;
	m_format = format;
	m_pool = pool;
	if (hr == D3D_OK && pool != D3DPOOL_MANAGED)
	{
		if (!bMapLocal)
			m_pLocalCopy = new unsigned char[length];
		m_ppPrev = s_ppLastResource;
		m_pNext = 0;
		*m_ppPrev = this;
		s_ppLastResource = &m_pNext;
	}
	return hr;
}

int TRndVertexBufferResource::Lock(unsigned int offset, unsigned int size, void** ppData, unsigned int flags) // FUNCTION: SHH 0x1116ed40
{
	TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Enter();
	HRESULT hr = m_pBuffer->Lock(offset, size, &m_pLockedData, flags);
	TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Exit();
	if (m_pLocalCopy && hr == D3D_OK)
	{
		m_lockOffset = offset;
		m_lockSize = size;
		*ppData = m_pLocalCopy + offset;
	}
	else
		*ppData = m_pLockedData;
	return hr;
}

int TRndVertexBufferResource::Unlock() // FUNCTION: SHH 0x1116ede0
{
	UnlockCommon();
	TCriticalSectionLocker locker(TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16));
	return m_pBuffer->Unlock();
}

void TRndVertexBufferResource::Release() // FUNCTION: SHH 0x1116ee60
{
	TCriticalSectionLocker locker(TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16));
	if (m_pBuffer)
	{
		m_pBuffer->Release();
		m_pBuffer = 0;
	}
}

int TRndVertexBufferResource::Restore() // FUNCTION: SHH 0x1116eef0
{
	HRESULT hr = D3D_OK;
	if (!m_pBuffer)
	{
		TCriticalSectionLocker locker(TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16));
		hr = gpD3DDevice->CreateVertexBuffer(m_length, m_usage, 0, static_cast<D3DPOOL>(m_pool), &m_pBuffer, 0);
		if (m_pLocalCopy && hr == D3D_OK)
		{
			void* pLockedData;
			HRESULT lockHr = m_pBuffer->Lock(0, m_length, &pLockedData, 0);
			if (lockHr == D3D_OK)
			{
				MemCpy(pLockedData, m_pLocalCopy, m_length);
				m_pBuffer->Unlock();
			}
		}
	}
	return hr;
}

int TRndIndexBufferResource::Lock(unsigned int offset, unsigned int size, void** ppData, unsigned int flags) // FUNCTION: SHH 0x1116f010
{
	TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Enter();
	HRESULT hr = m_pBuffer->Lock(offset, size, &m_pLockedData, flags);
	TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Exit();
	if (m_pLocalCopy && hr == D3D_OK)
	{
		m_lockOffset = offset;
		m_lockSize = size;
		*ppData = m_pLocalCopy + offset;
	}
	else
		*ppData = m_pLockedData;
	return hr;
}

int TRndIndexBufferResource::Unlock() // FUNCTION: SHH 0x1116f0b0
{
	UnlockCommon();
	TCriticalSectionLocker locker(TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16));
	return m_pBuffer->Unlock();
}

void TRndIndexBufferResource::Release() // FUNCTION: SHH 0x1116f130
{
	TCriticalSectionLocker locker(TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16));
	if (m_pBuffer)
	{
		m_pBuffer->Release();
		m_pBuffer = 0;
	}
}

int TRndIndexBufferResource::Restore() // FUNCTION: SHH 0x1116f1c0
{
	HRESULT hr = D3D_OK;
	if (!m_pBuffer)
	{
		TCriticalSectionLocker locker(TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16));
		hr = gpD3DDevice->CreateIndexBuffer(m_length, m_usage, static_cast<D3DFORMAT>(m_format), static_cast<D3DPOOL>(m_pool), &m_pBuffer, 0);
		if (m_pLocalCopy && hr == D3D_OK)
		{
			void* pLockedData;
			HRESULT lockHr = m_pBuffer->Lock(0, m_length, &pLockedData, 0);
			if (lockHr == D3D_OK)
			{
				MemCpy(pLockedData, m_pLocalCopy, m_length);
				m_pBuffer->Unlock();
			}
		}
	}
	return hr;
}

TRndResource::~TRndResource() // STUB: SHH 0x1116f2e0 // Bytes match; match cannot verify s_ppLastResource's relocation into uninitialised storage.
{
	if (m_ppPrev)
	{
		*m_ppPrev = m_pNext;
		if (m_pNext)
			m_pNext->m_ppPrev = m_ppPrev;
		else
			s_ppLastResource = m_ppPrev;
	}
	if (m_pLocalCopy)
		delete[] m_pLocalCopy;
}

void TRndResource::ReleaseManaged() // FUNCTION: SHH 0x1116f350
{
	TRndResource* pResource = s_pFirstResource;
	while (pResource)
	{
		pResource->Release();
		pResource = pResource->m_pNext;
	}
}

void TRndResource::RestoreManaged() // FUNCTION: SHH 0x1116f380
{
	TRndResource* pResource = s_pFirstResource;
	while (pResource)
	{
		pResource->Restore();
		pResource = pResource->m_pNext;
	}
}

void TRndResource::Delete(TRndResource* pResource) // FUNCTION: SHH 0x1116f3b0
{
	pResource->Release();
	delete pResource;
}

namespace TRndResourceManager
{
TRndVertexBufferResource* CreateVertexBuffer(unsigned int length, unsigned int usage, unsigned int pool, bool bMapLocal) // FUNCTION: SHH 0x1116f430
{
	TRndVertexBufferResource* pResource = new TRndVertexBufferResource;
	HRESULT hResult = pResource->Create(length, usage, pool, bMapLocal);
	if (hResult == D3DERR_OUTOFVIDEOMEMORY)
		Abort(TErrorString("Failed to create vertex buffer because we ran out of video memory. Try decreasing the quality settings."));
	else if (hResult == E_OUTOFMEMORY)
		Abort(TErrorString("Failed to create vertex buffer because we ran out of memory. Try decreasing the quality settings."));
	else if (hResult == D3DERR_INVALIDCALL)
		Abort(TErrorString("Failed to create vertex buffer because the parameters were invalid"));
	StdSystemMemTracker::Register(pResource, length);
	return pResource;
}

TRndIndexBufferResource* CreateIndexBuffer(unsigned int length, unsigned int usage, unsigned int format, unsigned int pool, bool bMapLocal) // FUNCTION: SHH 0x1116f630
{
	TRndIndexBufferResource* pResource = new TRndIndexBufferResource;
	HRESULT hResult = pResource->Create(length, usage, format, pool, bMapLocal);
	if (hResult == D3DERR_OUTOFVIDEOMEMORY)
		Abort(TErrorString("Failed to create index buffer because we ran out of video memory. Try decreasing the quality settings."));
	else if (hResult == E_OUTOFMEMORY)
		Abort(TErrorString("Failed to create index buffer because we ran out of memory. Try decreasing the quality settings."));
	else if (hResult == D3DERR_INVALIDCALL)
		Abort(TErrorString("Failed to create index buffer because the parameters were invalid"));
	StdSystemMemTracker::Register(pResource, length);
	return pResource;
}

void Destroy(TRndVertexBufferResource* pResource) // FUNCTION: SHH 0x1116f830
{
	StdSystemMemTracker::UnRegister(pResource);
	TRndResource::Delete(pResource);
}

void Destroy(TRndIndexBufferResource* pResource) // FUNCTION: SHH 0x1116f850
{
	StdSystemMemTracker::UnRegister(pResource);
	TRndResource::Delete(pResource);
}
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x1116fc30 ??_GTRndResource@@MAEPAXI@Z
// FUNCTION: SHH 0x1116fc70 ??_GTRndVertexBufferResource@@MAEPAXI@Z
// FUNCTION: SHH 0x1116fcc0 ??_ETRndIndexBufferResource@@MAEPAXI@Z
