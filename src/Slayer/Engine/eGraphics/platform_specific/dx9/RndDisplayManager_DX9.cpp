#include <d3d9.h>
#include "../../system/RndDisplayManager.h"
#include "../../system/rndDeviceManager.h"
#include "../../material/RndDynamicTexture.h"
#include "RndDriver_DX9.hpp"
#include "RndShaderLib_DX9.h"
#include "../../material/RndTexture.h"
#include "../../system/RndResourceManager.h"
#include "../../../../Standard/StdAssert.h"
#include "../../../../Standard/StdCriticalSection.h"
#include "../../../../Standard/StdSimple.h"
bool GetValidFullscreenMode(float width, float height, IDirect3D9* pD3D, unsigned int adapter, D3DDISPLAYMODE* pMode) // FUNCTION: SHH 0x1116c540
{
	const D3DFORMAT formats[] = { D3DFMT_X8R8G8B8 };
	const unsigned int formatCount = sizeof(formats) / sizeof(formats[0]);
	bool modeFound = false; // RULE-EXCEPTION: R36, retail initializes this unused search result.
	D3DDISPLAYMODE displayMode = { 0 };
	for (unsigned int i = 0; i < formatCount; ++i)
	{
		D3DFORMAT format = formats[i];
		unsigned int modeCount = pD3D->GetAdapterModeCount(adapter, format);
		for (unsigned int j = 0; j < modeCount; ++j)
		{
			pD3D->EnumAdapterModes(adapter, format, j, &displayMode);
			if (displayMode.Width == width && displayMode.Height == height && displayMode.Format == format)
			{
				*pMode = displayMode;
				return true;
			}
		}
	}
	return false;
}

bool GetValidFullscreenMode(IDirect3D9* pD3D, unsigned int adapter, D3DDISPLAYMODE* pMode) // FUNCTION: SHH 0x1116c660
{
	D3DDISPLAYMODE mode;
	pD3D->GetAdapterDisplayMode(D3DADAPTER_DEFAULT, &mode);
	return GetValidFullscreenMode(float(mode.Width), float(mode.Height), pD3D, adapter, pMode);
}

#include "../../system/RndCameraState.hpp"
#include "../../VisualHints/RndVisualHint.h"
#include "../../../../StdOS/StdThreading.h"








enum { MAX_NUM_CACHED_TEXTURES = 1024 };
static TRndTexture* gCachedTextures[MAX_NUM_CACHED_TEXTURES];
static bool gDisableTextureCaching;
static bool gTextureCacheInitialized;
static unsigned int gNumCachedTextures;
// The device's render target 0, the back buffer surface. The name is inferred.
static IDirect3DSurface9* gpBackBufferSurface;
void* gDisplayWindow;

















void TRndDisplayManager::Init(unsigned short xResolution, unsigned short yResolution, TRndPixelFormat bufferFmt, bool windowed, void* hWnd) // STUB: SHH 0x1116c6c0 // The swap-chain setup, device callbacks and failure paths need reconstruction.
{





































































































































































































































}



void TRndDisplayManager::ShutDown() // FUNCTION: SHH 0x1116d2b0
{
	DeleteBlurredBackBufferBands();
	if (m_pBackBufferRenderTarget != m_pDefaultBackBuffer)
	{
		delete m_pBackBufferRenderTarget;
		m_pBackBufferRenderTarget = 0;
	}
	delete m_pDefaultBackBuffer;
	m_pDefaultBackBuffer = 0;
	delete m_pDefaultDepthBuffer;
	m_pDefaultDepthBuffer = 0;
	TRndResourceManager::Shutdown();
	TRndShaderLib::Shutdown();
	TRndDriver::ShutDown();
	gpD3DDevice->Release();
	gpD3D->Release();
	gpD3DDevice = 0;
	gpD3D = 0;
}

















































void TRndDisplayManager::EndRendering(void* pHWnd, TRectangle* pSourceRect, TRectangle* pDestRect) // FUNCTION: SHH 0x1116d3d0
{
	if (m_pDefaultBackBuffer != m_pBackBufferRenderTarget)
	{
		TRectangle destArea;
		TRectangle* pDestArea = 0;
		if (m_pBackBufferRenderTarget->Width() != m_pDefaultBackBuffer->Width() || m_pBackBufferRenderTarget->Height() != m_pDefaultBackBuffer->Height())
		{
			// Fit the render target across the back buffer at its own aspect ratio, centred, on black.
			pDestArea = &destArea;
			destArea.x = 0.0f;
			destArea.width = m_pDefaultBackBuffer->Width();
			float aspectRatio = (float)m_pBackBufferRenderTarget->Height() / (float)m_pBackBufferRenderTarget->Width();
			float height = destArea.width * aspectRatio;
			destArea.y = (m_pDefaultBackBuffer->Height() - height) * 0.5f;
			destArea.height = height;
			TRndCameraState::PushCurrent(0);
			TRndCameraState::BeginContext(0, false);
			TRndCameraState::SetRenderTarget(m_pDefaultBackBuffer, true);
			TRndDriver::ClearFrameBuffer(1, TColor(255, 0, 0, 0), 1.0f, 0);
			TRndCameraState::EndContext();
			TRndCameraState::PopCurrent();
		}
		m_pDefaultBackBuffer->CopyBuffer(m_pBackBufferRenderTarget, 0, pDestArea);
	}
	TRndDriver::ApplyQueuedGammaChangeIfAny();
	TRndVisualHintManager::Clean();
	HRESULT hr;
	if (!pHWnd)
	{
		hr = gpD3DDevice->Present(0, 0, (HWND)gDisplayWindow, 0);
	}
	else
	{
		RECT rcSrc;
		RECT* prcSrc;
		if (pSourceRect)
		{
			prcSrc = &rcSrc;
			prcSrc->left = (LONG)pSourceRect->x;
			prcSrc->top = (LONG)pSourceRect->y;
			prcSrc->right = (LONG)(pSourceRect->x + pSourceRect->width);
			prcSrc->bottom = (LONG)(pSourceRect->y + pSourceRect->height);
		}
		else
			prcSrc = 0;
		RECT rcDst;
		RECT* prcDst;
		if (pDestRect)
		{
			prcDst = &rcDst;
			prcDst->left = (LONG)pDestRect->x;
			prcDst->top = (LONG)pDestRect->y;
			prcDst->right = (LONG)(pDestRect->x + pDestRect->width);
			prcDst->bottom = (LONG)(pDestRect->y + pDestRect->height);
		}
		else
			prcDst = 0;
		hr = gpD3DDevice->Present(prcSrc, prcDst, (HWND)pHWnd, 0);
	}
	if (hr == D3DERR_DEVICELOST)
	{
		TRndDeviceManager::OnDeactivate();
		TRndDeviceManager::OnActivate(true);
		m_pDefaultBackBuffer->m_platformSpecific.m_pDX9ColorSurfaceHandle = gpBackBufferSurface;
	}
	if (hr != D3D_OK)
		Abort("Driver internal error detected. If the problem persists please double check all drivers are the latest or reduce graphic settings.");
	s_bIsRendering = false;
	TRndPlatformDriver::ResetQueryCount();
	static bool s_bShaderReload = false;
	if (s_bShaderReload)
	{
		TRndShaderLib::Reload();
		s_bShaderReload = false;
	}

















}



void TRndDisplayManager::EnableConditionalNode(TRndConditionalNode* pNode) // FUNCTION: SHH 0x1116d7f0
{







































}







void TRndDisplayManager::RestoreHiDepthAndStencil() // FUNCTION: SHH 0x1116d800
{
}






















































































void TRndDeviceManager::AddManagedTexture(TRndTexture* texture) // FUNCTION: SHH 0x1116d810
{
	if (!gDisableTextureCaching)
	{
		if (!gTextureCacheInitialized)
		{
			gNumCachedTextures = 0;
			for (unsigned int i = 0; i < MAX_NUM_CACHED_TEXTURES; ++i)
			{
				gCachedTextures[i] = 0;
			}
			gTextureCacheInitialized = true;
		}
		bool found = false;
		for (unsigned int j = 0; j < gNumCachedTextures; ++j)
		{
			if (gCachedTextures[j] == texture)
			{
				found = true;
			}
		}
		if (!found)
		{
			ASSERT(gNumCachedTextures < MAX_NUM_CACHED_TEXTURES);
			if (gNumCachedTextures < MAX_NUM_CACHED_TEXTURES)
			{
				gCachedTextures[gNumCachedTextures] = texture;
				++gNumCachedTextures;
			}
		}
	}
}













































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































void TRndDeviceManager::RemoveManagedTexture(TRndTexture* texture) // FUNCTION: SHH 0x1116d910
{
	if (!gDisableTextureCaching)
	{
		for (unsigned int i = 0; i < gNumCachedTextures; ++i)
		{
			if (gCachedTextures[i] == texture)
			{
				gCachedTextures[i] = 0;
				if (i == gNumCachedTextures - 1)
				{
					--gNumCachedTextures;
				}
			}
		}
	}
}






static void ReleaseCachedResources() // FUNCTION: SHH 0x1116de40 static ReleaseCachedResources
{
	TRndResource::ReleaseManaged();
	for (unsigned int i = 0; i < gNumCachedTextures; ++i)
	{
		gDisableTextureCaching = true;
		if (gCachedTextures[i])
		{
			Trace(TErrorString("\tDeallocating %s", gCachedTextures[i]->GetName()));
			gCachedTextures[i]->Deallocate();
			Trace("\tDone deallocating");
		}
		gDisableTextureCaching = false;
	}
	if (gpBackBufferSurface)
	{
		TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16));
		gpBackBufferSurface->Release();
		gpBackBufferSurface = 0;
	}
}

void TRndDeviceManager::OnDeactivate() // FUNCTION: SHH 0x1116dd70
{
	Trace("eGraphics: Application lost focus...");
	if (!IsActivated())
		return;
	ReleaseCachedResources();
	s_bActivated = false;
	Trace("eGraphics: Done deactivating");
}

void TRndDeviceManager::ScanManagedTexturesForConsistency() // FUNCTION: SHH 0x1116dfb0
{
	// Original bug: non-static local resets to 0 on every call.
	unsigned int lastScanTime = 0;
	unsigned int currentTime = static_cast<unsigned int>(s_currentTimeMs);
	if (IsActivated() && currentTime - lastScanTime > 2000)
	{
		bool bNeedReset = false;
		for (unsigned int i = 0; i < gNumCachedTextures; ++i)
		{
			if (gCachedTextures[i])
			{
				if ((gCachedTextures[i]->m_flags & RND_TEXTUREUSAGE_RENDERTARGET) && !gCachedTextures[i]->m_platformSpecific.m_pDX9ColorSurfaceHandle)
				{
					bNeedReset = true;
				}
				if ((gCachedTextures[i]->m_flags & RND_TEXTUREUSAGE_DEPTHBUFFER) && !gCachedTextures[i]->m_platformSpecific.m_pDX9DepthSurfaceHandle)
				{
					bNeedReset = true;
				}
			}
		}
		if (bNeedReset)
		{
			Log("eGraphics Info: Some render targets could not be reallocated on app activate. Will retry every 2 secs...");
			Log("Deactivating...");
			OnDeactivate();
			Log("Activating...");
			OnActivate(false);
			Log("Done!");
		}
		lastScanTime = currentTime;
	}
}





void TRndDeviceManager::OnActivate(bool bForce) // FUNCTION: SHH 0x1116d980
{
	Trace("eGraphics: Application gained focus...");
	if (IsActivated())
		return;
	s_bActivated = true;
	HRESULT hr = gpD3DDevice->TestCooperativeLevel();
	if (hr == D3D_OK)
		return;
	while (hr != D3DERR_DEVICENOTRESET)
	{
		Threading_Sleep(0.0f, false);
		hr = gpD3DDevice->TestCooperativeLevel();
	}
	TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Enter();
	if (gpD3DDevice)
		gpD3DDevice->EvictManagedResources();
	gpD3DDevice->Reset(&gD3DPresentParams);
	gpD3DDevice->GetRenderTarget(0, &gpBackBufferSurface);
	TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Exit();
	Mem_PushCategory("TextureBuffers", MEMORYGROUP_PROGRAMMING);
	for (unsigned int i = 0; i < gNumCachedTextures; ++i)
	{
		if (gCachedTextures[i])
		{
			unsigned int usageFlags = gCachedTextures[i]->UsageFlags();
			unsigned int allocFlags;
			if (gCachedTextures[i]->m_bSharesDepth)
				allocFlags = usageFlags & ~RND_TEXTUREUSAGE_DEPTHBUFFER;
			else if (usageFlags & RND_TEXTUREUSAGE_DEPTHBUFFER)
				allocFlags = usageFlags & ~RND_TEXTUREUSAGE_COLORBUFFER;
			else
				allocFlags = usageFlags;
			gDisableTextureCaching = true;
			Trace(TErrorString("\tAllocating %s", gCachedTextures[i]->GetName()));
			gCachedTextures[i]->Allocate(gCachedTextures[i]->m_pName, gCachedTextures[i]->Width(), gCachedTextures[i]->Height(), gCachedTextures[i]->Depth(), gCachedTextures[i]->Dimension(), gCachedTextures[i]->PixelFormat(), allocFlags, 1);
			Trace("\tDone allocating");
			gDisableTextureCaching = false;
			gCachedTextures[i]->m_flags = usageFlags;
		}
	}
	for (unsigned int j = 0; j < gNumCachedTextures; ++j)
	{
		if (gCachedTextures[j] && gCachedTextures[j]->m_bSharesDepth)
		{
			TRndTexture* pSharedDepth = gCachedTextures[j]->m_pSharedDepth;
			gCachedTextures[j]->m_platformSpecific.m_pDX9DepthSurfaceHandle = pSharedDepth->m_platformSpecific.m_pDX9DepthSurfaceHandle;
		}
	}
	Mem_PopCategory("TextureBuffers");
	TRndResource::RestoreManaged();
	s_resetRenderTargets = bForce;
	s_renderTargetsWereReset = true;
	Trace("eGraphics: Done activating");
}
