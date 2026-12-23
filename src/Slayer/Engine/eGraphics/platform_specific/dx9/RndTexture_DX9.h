#ifndef RNDTEXTURE_DX9_H
#define RNDTEXTURE_DX9_H

struct IDirect3DBaseTexture9;
struct TArchiveReadFile;
struct TSYTImageHeader;
struct IDirect3DSurface9;
// The Direct3D side of a texture: one handle per animation frame and the surfaces used for rendering.
struct TRndTexture_PlatformSpecific
{
	IDirect3DBaseTexture9** m_pDX9Handle;
	IDirect3DBaseTexture9* m_ActivepDX9Handle;
	IDirect3DSurface9* m_pDX9ColorSurfaceHandle;
	IDirect3DSurface9* m_pDX9DepthSurfaceHandle;
	IDirect3DSurface9* m_pRenderTargetSurfaceHandle;
	IDirect3DSurface9* m_pZPrePassSurfaceHandle;
	unsigned char** m_pDataAddress;
	unsigned int m_allocType;
	unsigned int m_multiSampleFormat;
	unsigned short m_renderTargetRefCounter;
	unsigned short m_renderTargetIndex;
	unsigned int m_memorySize;

	void Clear(); void SetActiveHandle(unsigned int index) { if (m_pDX9Handle) m_ActivepDX9Handle = m_pDX9Handle[index]; }
	void AllocHandles(unsigned int numHandles);
	bool LoadFromArchive(TArchiveReadFile& archive, TSYTImageHeader& header);
};

// Resets all handles to null without releasing them.
inline void TRndTexture_PlatformSpecific::Clear() // FUNCTION: SHH 0x1106a100
{
	m_pDX9Handle = 0;
	m_pDX9ColorSurfaceHandle = 0;
	m_pDX9DepthSurfaceHandle = 0;
	m_pRenderTargetSurfaceHandle = 0;
	m_pZPrePassSurfaceHandle = 0;
	m_ActivepDX9Handle = 0;
	m_pDataAddress = 0;
	m_allocType = 0;
	m_multiSampleFormat = 0;
	m_renderTargetRefCounter = 0;
	m_renderTargetIndex = 0;
	m_memorySize = 0;
}

#include "StdTrivialMemoryPool.h"
// Makes room for one Direct3D handle and one data address per animation frame, all set to null.
inline void TRndTexture_PlatformSpecific::AllocHandles(unsigned int numHandles)
{
	m_pDX9Handle = array_pool_new<IDirect3DBaseTexture9*>(numHandles);
	m_pDataAddress = array_pool_new<unsigned char*>(numHandles);
	for (unsigned int i = 0; i < numHandles; ++i)
	{
		m_pDX9Handle[i] = 0;
		m_pDataAddress[i] = 0;
	}
}
#endif
