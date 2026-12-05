// path: Slayer\Engine\eGraphics\platform_specific\Dx9\RndTexture_DX9.cpp
#include "../../material/RndTexture.h"
#include "../../material/RndDynamicTexture.h"
#include "../../../../StdGlobal/EGInterface.h"
#include "StdString.h"
#include "StdDynArray.hpp"
#include "StdCriticalSection.h"
#include "StdSimple.h"
#include "StdMem_Track.h"
#include "StdMem_util.h"
#include "StdAssert.h"
#include "../../system/rndDeviceManager.h"
#include "RndDriver_DX9.hpp"
#include <d3d9.h>
#include <d3dx9.h>
#include <string.h>
#pragma intrinsic(strcpy, strlen)

// STUB: SHH 0x111684e0 // LoadFromArchive requires the PC archive and binary image header layout.




























































































































































































































bool TRndTexture::LoadFromTGA(const char* filename) // FUNCTION: SHH 0x11169350
{
	D3DSURFACE_DESC levelDesc;
	m_numFrames = 1;
	m_platformSpecific.AllocHandles(1);
	D3DXCreateTextureFromFileA(gpD3DDevice, filename, reinterpret_cast<IDirect3DTexture9**>(&m_platformSpecific.m_pDX9Handle[0]));
	if (m_platformSpecific.m_pDX9Handle[0])
	{
		static_cast<IDirect3DTexture9*>(m_platformSpecific.m_pDX9Handle[0])->GetLevelDesc(0, &levelDesc);
		m_width = static_cast<unsigned short>(levelDesc.Width);
		m_height = static_cast<unsigned short>(levelDesc.Height);
		m_depth = 1;
		m_pixelFormat = RND_PIXELFORMAT_32BIT_INTEGER;
		m_platformSpecific.SetActiveHandle(0);
	}
	char fileBuf[256];
	strcpy(fileBuf, filename);
	fileBuf[strlen(filename) - 4] = 0;
	int curIdx = 0;
	int lastSlash = 0;
	while (fileBuf[curIdx])
	{
		if (fileBuf[curIdx] == '\\' || fileBuf[curIdx] == '/')
			lastSlash = curIdx;
		++curIdx;
	}
	if (fileBuf[lastSlash] == '\\' || fileBuf[lastSlash] == '/')
		++lastSlash;
	filename = &fileBuf[lastSlash];
	unsigned int length = strlen(filename) + 1;
	if (length > 32)
		length = 32;
	StrNCpy(m_pName, filename, length);
	if (length < 32)
		m_pName[length] = 0;
	return true;
}









































void TRndTexture::RawCopyToBuffer(unsigned int* destBuffer) // FUNCTION: SHH 0x11169610
{
	TCriticalSectionLocker locker(TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16));
	if (m_platformSpecific.m_pDX9Handle)
	{
		IDirect3DSurface9* pSystemSurface;
		if (m_pixelFormat == RND_PIXELFORMAT_32BIT_INTEGER)
		{
			HRESULT result = gpD3DDevice->CreateOffscreenPlainSurface(m_width, m_height, D3DFMT_A8R8G8B8, D3DPOOL_SYSTEMMEM, &pSystemSurface, 0);
			ASSERTMSG(result==D3D_OK, TString("Could not create off screen surface for RawCopyToBuffer()"));
		}
		else
		{
			ASSERTMSG(NULL, TString("Unsupported format for raw copy buffer"));
		}


		HRESULT result = gpD3DDevice->GetRenderTargetData(m_platformSpecific.m_pDX9ColorSurfaceHandle, pSystemSurface);
		ASSERTMSG(result==D3D_OK, TString("Could not copy render target to system memory"));
		StdSystemMemTracker::Register(m_platformSpecific.m_pDX9ColorSurfaceHandle, m_width * m_height * 4);
		D3DLOCKED_RECT rect;
		pSystemSurface->LockRect(&rect, 0, D3DLOCK_READONLY);
		int pixelSize = rect.Pitch / m_width;
		int size = m_width * m_height * pixelSize;
		memcpy(destBuffer, rect.pBits, size);
		pSystemSurface->UnlockRect();
		pSystemSurface->Release();
	}
}
































// STUB: SHH 0x11169950 // Recover the asserted sizes and volume-lock row copies.

void TRndTexture::CreateVolumeFromAssets(TArray<TString>& fileNames, TRndTexture* pVolumeTexture) // FUNCTION: SHH 0x11169c90
{
	for (int i = 0; i < fileNames.Length(); ++i)
	{
		TResource<TRndTexture> texture = CreateFromAsset(fileNames.At(i).GetBufPtr());
		RawCopyTextureToVolumeSlice(texture.GetPtr(), pVolumeTexture, static_cast<unsigned short>(i));
		IStandard->base.pIF->Res()->Unlock(texture.m_pResBase, false, false);
	}
}






// STUB: SHH 0x11169d60 // Recover the surface and rectangle copy branches.

void TRndTexture::SaveToFilename(const char* filename) // FUNCTION: SHH 0x1116a0d0
{
	D3DXSaveSurfaceToFileA(filename, D3DXIFF_BMP, m_platformSpecific.m_pDX9ColorSurfaceHandle, 0, 0);
}

// STUB: SHH 0x1116a100 // Recover the six cube-face surface saves.
// STUB: SHH 0x1116a550 // SaveToTGA requires the PC surface extraction and file writer.
// STUB: SHH 0x1116a6a0 // Recover the texture format, usage, and allocation branches.
// STUB: SHH 0x1116aef0 // Recover the PC device resource reallocation path.

void TRndTexture::Deallocate() // FUNCTION: SHH 0x1116b4e0
{
	TCriticalSectionLocker locker(TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16));
	if (!(m_flags & 8))
		TRndDeviceManager::RemoveManagedTexture(this);
	if (m_platformSpecific.m_pDX9Handle)
	{
		for (unsigned int i = 0; i < m_numFrames; ++i)
		{
			if (m_platformSpecific.m_pDX9Handle[i])
			{
				StdSystemMemTracker::UnRegister(m_platformSpecific.m_pDX9Handle[i]);
				m_platformSpecific.m_pDX9Handle[i]->Release();
				m_platformSpecific.m_pDX9Handle[i] = 0;
			}
		}
		delete[] m_platformSpecific.m_pDX9Handle;
		m_platformSpecific.m_pDX9Handle = 0;
		m_platformSpecific.m_ActivepDX9Handle = 0;
	}
	if (m_platformSpecific.m_pDataAddress)
	{
		delete[] m_platformSpecific.m_pDataAddress;
		m_platformSpecific.m_pDataAddress = 0;
	}
	if (m_platformSpecific.m_pDX9ColorSurfaceHandle)
	{
		StdSystemMemTracker::UnRegister(m_platformSpecific.m_pDX9ColorSurfaceHandle);
		m_platformSpecific.m_pDX9ColorSurfaceHandle->Release();
		m_platformSpecific.m_pDX9ColorSurfaceHandle = 0;
	}
	if (m_platformSpecific.m_pDX9DepthSurfaceHandle && !m_bSharesDepth)
	{
		StdSystemMemTracker::UnRegister(m_platformSpecific.m_pDX9DepthSurfaceHandle);
		m_platformSpecific.m_pDX9DepthSurfaceHandle->Release();
	}
	m_platformSpecific.m_pDX9DepthSurfaceHandle = 0;
}



































































































































































































































































































































































































































































































































































































































void TRndTexture::BindDepth(TRndTexture* pDepth) // FUNCTION: SHH 0x1116b6b0
{
	if (!m_platformSpecific.m_pDX9ColorSurfaceHandle)
		Warning(WARNING_MiscArt, "This texture must be a colour buffer!");
	if (!pDepth || !pDepth->m_platformSpecific.m_pDX9DepthSurfaceHandle)
		Warning(WARNING_MiscArt, "No depth texture!");
	ASSERTMSG((((m_bSharesDepth==FALSE) && (m_platformSpecific.m_pDX9DepthSurfaceHandle==NULL)) || (m_bSharesDepth==TRUE)), "Depth buffer already allocated!");
	m_flags |= RND_TEXTUREUSAGE_DEPTHBUFFER;
	m_platformSpecific.m_pDX9DepthSurfaceHandle = pDepth->m_platformSpecific.m_pDX9DepthSurfaceHandle;
	m_bSharesDepth = true;
	m_pSharedDepth = pDepth;
}
