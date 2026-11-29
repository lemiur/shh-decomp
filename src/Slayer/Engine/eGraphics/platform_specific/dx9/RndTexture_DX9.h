#ifndef RNDTEXTURE_DX9_H
#define RNDTEXTURE_DX9_H

struct IDirect3DBaseTexture9;
struct IDirect3DSurface9;

struct TRndTexture_PlatformSpecific
{
	IDirect3DBaseTexture9** m_pDX9Handle;
	IDirect3DSurface9* m_pDX9ColorSurfaceHandle;
	IDirect3DSurface9* m_pDX9DepthSurfaceHandle;
	IDirect3DSurface9* m_pRenderTargetSurfaceHandle;
	IDirect3DSurface9* m_pZPrePassSurfaceHandle;
	IDirect3DBaseTexture9* m_ActivepDX9Handle;
	unsigned char** m_pDataAddress;
	unsigned int m_allocType;
	unsigned int m_multiSampleFormat;
	unsigned short m_renderTargetRefCounter;
	unsigned short m_renderTargetIndex;
	unsigned int m_memorySize;

	void Clear();
};

#endif
