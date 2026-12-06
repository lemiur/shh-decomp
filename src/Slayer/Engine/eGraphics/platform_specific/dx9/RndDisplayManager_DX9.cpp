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












enum { MAX_NUM_CACHED_TEXTURES = 1024 };
static TRndTexture* gCachedTextures[MAX_NUM_CACHED_TEXTURES];
static bool gDisableTextureCaching;
static bool gTextureCacheInitialized;
static unsigned int gNumCachedTextures;
static IDirect3DQuery9* gpDeviceQuery;



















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

















































void TRndDisplayManager::EndRendering(void* pHWnd, TRectangle* pSourceRect, TRectangle* pDestRect) // STUB: SHH 0x1116d3d0 // The PC device-loss and presentation branches are incomplete.
{



























































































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
	if (gpDeviceQuery)
	{
		TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16));
		gpDeviceQuery->Release();
		gpDeviceQuery = 0;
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





// STUB: SHH 0x1116d980 ?OnActivate@TRndDeviceManager@@SAX_N@Z // The PC activation and resource-restoration path needs reconstruction.
// STUB: SHH 0x1116e900 ?ApplyQueuedGammaChangeIfAny@TRndDriver@@SAXXZ // The PC gamma-ramp state and device update are unresolved.
