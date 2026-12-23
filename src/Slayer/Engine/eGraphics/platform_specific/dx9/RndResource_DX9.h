#ifndef RNDRESOURCE_DX9_H
#define RNDRESOURCE_DX9_H

// PC only: the X360 PDB has no record of these classes. Names are inferred from the Direct3D calls.
#include "../../../../Standard/StdMem_Helper.h"

struct IDirect3DVertexBuffer9;
struct IDirect3DIndexBuffer9;

// A Direct3D buffer the renderer can rebuild after a lost device. Buffers outside the managed pool are
// chained on a list so ReleaseManaged and RestoreManaged can walk them; a buffer that is not mapped
// locally keeps a system-memory copy of its contents to refill it on restore.
struct TRndResource
{
protected:
	TRndResource() : m_pLocalCopy(0), m_pLockedData(0), m_ppPrev(0), m_pNext(0) {}
	virtual ~TRndResource();
	virtual int Restore() = 0;
	virtual void Release() = 0;
	void UnlockCommon();

	unsigned int m_length;
	unsigned int m_usage;
	unsigned int m_pool;
	unsigned char* m_pLocalCopy;
	unsigned int m_lockOffset;
	unsigned int m_lockSize;
	void* m_pLockedData;
	TRndResource** m_ppPrev;
	TRndResource* m_pNext;

public:
	static void ReleaseManaged();
	static void RestoreManaged();
	static void Delete(TRndResource* pResource);
};
// Copies the locked part of the main memory copy into the Direct3D buffer; a lock size of 0 means all of it.
inline void TRndResource::UnlockCommon() // FUNCTION: SHH 0x1116fbb0
{
	if (m_pLocalCopy && m_pLockedData)
		MemCpy(m_pLockedData, m_pLocalCopy + m_lockOffset, m_lockSize ? m_lockSize : m_length);
	m_pLockedData = 0;
}
// A vertex buffer that survives a lost device.
struct TRndVertexBufferResource : public TRndResource
{
	int Create(unsigned int length, unsigned int usage, unsigned int pool, bool bMapLocal);
	int Lock(unsigned int offset, unsigned int size, void** ppData, unsigned int flags);
	int Unlock();
	IDirect3DVertexBuffer9* GetBuffer() const { return m_pBuffer; }

protected:
	virtual ~TRndVertexBufferResource() {}
	virtual int Restore();
	virtual void Release();

	IDirect3DVertexBuffer9* m_pBuffer;
};
// An index buffer that survives a lost device.
struct TRndIndexBufferResource : public TRndResource
{
	int Create(unsigned int length, unsigned int usage, unsigned int format, unsigned int pool, bool bMapLocal);
	int Lock(unsigned int offset, unsigned int size, void** ppData, unsigned int flags);
	int Unlock();
	IDirect3DIndexBuffer9* GetBuffer() const { return m_pBuffer; }

protected:
	virtual ~TRndIndexBufferResource() {}
	virtual int Restore();
	virtual void Release();

	unsigned int m_format;
	IDirect3DIndexBuffer9* m_pBuffer;
};

#endif
