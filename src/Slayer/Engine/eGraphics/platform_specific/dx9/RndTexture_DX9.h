#ifndef RNDTEXTURE_DX9_H
#define RNDTEXTURE_DX9_H

struct IDirect3DBaseTexture9;
struct TArchiveReadFile;
struct TSYTImageHeader;
struct IDirect3DSurface9;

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

	void Clear();
	void AllocHandles(unsigned int numHandles);
	bool LoadFromArchive(TArchiveReadFile& archive, TSYTImageHeader& header);
};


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
#endif
