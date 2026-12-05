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
#include "../../system/RndDisplayManager.h"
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













void TRndTexture::RawCopyTextureToVolumeSlice(const TRndTexture* pSourceTexture, TRndTexture* pDestTexture, unsigned short slice) // FUNCTION: SHH 0x11169950
{
	TCriticalSectionLocker locker(TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16));
	ASSERTMSG(pDestTexture->m_dimensionType == ST_TEXTUREDIMENSION_3D, "You can only call this on volume textures!");


	ASSERTMSG(slice < pDestTexture->m_depth, "Invalid volume slice specified!");


	ASSERT(pSourceTexture->Width() == pDestTexture->Width());
	ASSERT(pSourceTexture->Height() == pDestTexture->Height());
	ASSERT(pSourceTexture->m_pixelFormat == pDestTexture->m_pixelFormat);


	ASSERT(pSourceTexture->MipCount() == pDestTexture->MipCount());
	IDirect3DVolumeTexture9* pDestVolume = (IDirect3DVolumeTexture9*)pDestTexture->m_platformSpecific.m_pDX9Handle[0];
	for (unsigned int mip = 0; mip < pSourceTexture->MipCount(); ++mip)
	{
		D3DLOCKED_BOX destBox;
		pDestVolume->LockBox(mip, &destBox, 0, 0);
		IDirect3DTexture9* pTexture = (IDirect3DTexture9*)pSourceTexture->m_platformSpecific.m_pDX9Handle[0];
		D3DLOCKED_RECT sourceRect;
		pTexture->LockRect(mip, &sourceRect, 0, D3DLOCK_READONLY);










		ASSERT(sourceRect.Pitch == destBox.RowPitch);
		unsigned int size = destBox.SlicePitch;
		unsigned char* pDestSlice = (unsigned char*)destBox.pBits + slice * destBox.SlicePitch;
		MemCpy(pDestSlice, sourceRect.pBits, size);
		pTexture->UnlockRect(0);
		pDestVolume->UnlockBox(0);
	}
}

void TRndTexture::CreateVolumeFromAssets(TArray<TString>& fileNames, TRndTexture* pVolumeTexture) // FUNCTION: SHH 0x11169c90
{
	for (int i = 0; i < fileNames.Length(); ++i)
	{
		TResource<TRndTexture> texture = CreateFromAsset(fileNames.At(i).GetBufPtr());
		RawCopyTextureToVolumeSlice(texture.GetPtr(), pVolumeTexture, static_cast<unsigned short>(i));
		IStandard->base.pIF->Res()->Unlock(texture.m_pResBase, false, false);
	}
}






void TRndTexture::CopyBuffer(TRndTexture* pSource, TRectangle* pSourceRect, TRectangle* pDestRect) // FUNCTION: SHH 0x11169d60
{









	ASSERTMSG(this, "No texture to copy to!");
	ASSERTMSG(pSource, "No texture to copy from!");
	RECT* pSrcRect;
	RECT* pDstRect;
	RECT sourceArea;
	RECT dRect;
	if (pSourceRect)
	{
		pSrcRect = &sourceArea;
		pSrcRect->left = (LONG)pSourceRect->x;
		pSrcRect->top = (LONG)pSourceRect->y;
		pSrcRect->right = (LONG)((double)pSourceRect->x + (double)pSourceRect->width);
		pSrcRect->bottom = (LONG)((double)pSourceRect->y + (double)pSourceRect->height);
	}
	else
	{
		pSrcRect = NULL;
	}
	if (pDestRect)
	{
		pDstRect = &dRect;
		pDstRect->left = (LONG)pDestRect->x;
		pDstRect->top = (LONG)pDestRect->y;
		pDstRect->right = (LONG)((double)pDestRect->x + (double)pDestRect->width);
		pDstRect->bottom = (LONG)((double)pDestRect->y + (double)pDestRect->height);
	}
	else
	{
		pDstRect = NULL;
	}
	if (m_platformSpecific.m_pDX9ColorSurfaceHandle != pSource->m_platformSpecific.m_pDX9ColorSurfaceHandle &&
		m_platformSpecific.m_pDX9ColorSurfaceHandle && pSource->m_platformSpecific.m_pDX9ColorSurfaceHandle)
	{












		HRESULT result = gpD3DDevice->StretchRect(pSource->m_platformSpecific.m_pDX9ColorSurfaceHandle, pSrcRect, m_platformSpecific.m_pDX9ColorSurfaceHandle, pDstRect, D3DTEXF_POINT);
		ASSERTMSG(result==D3D_OK, "Could not copy texture");
	}
	if (m_platformSpecific.m_pDX9DepthSurfaceHandle != pSource->m_platformSpecific.m_pDX9DepthSurfaceHandle &&
		m_platformSpecific.m_pDX9DepthSurfaceHandle && pSource->m_platformSpecific.m_pDX9DepthSurfaceHandle)
	{






		HRESULT result = gpD3DDevice->StretchRect(pSource->m_platformSpecific.m_pDX9DepthSurfaceHandle, pSrcRect, m_platformSpecific.m_pDX9DepthSurfaceHandle, pDstRect, D3DTEXF_POINT);
		ASSERTMSG(result==D3D_OK, "Could not copy texture");
	}
}

void TRndTexture::SaveToFilename(const char* filename) // FUNCTION: SHH 0x1116a0d0
{
	D3DXSaveSurfaceToFileA(filename, D3DXIFF_BMP, m_platformSpecific.m_pDX9ColorSurfaceHandle, 0, 0);
}

static void SaveSurfaceToTGA(IDirect3DSurface9* pSurface, unsigned int width, unsigned int height, const char* fileName) // FUNCTION: SHH 0x1116a350 static SaveSurfaceToTGA
{
	TRndTexture* pStagingTex = new TRndTexture();
	pStagingTex->Allocate("tmp", (unsigned short)width, (unsigned short)height, 0, ST_TEXTUREDIMENSION_2D, (TRndPixelFormat)3, 0x40009, 1);
	IDirect3DTexture9* pTexture = (IDirect3DTexture9*)pStagingTex->GetPlatformSpecific().m_pDX9Handle[0];
	IDirect3DSurface9* pDestSurface = NULL;
	pTexture->GetSurfaceLevel(0, &pDestSurface);
	gpD3DDevice->GetRenderTargetData(pSurface, pDestSurface);
	D3DLOCKED_RECT rect;
	pDestSurface->LockRect(&rect, NULL, D3DLOCK_READONLY);
	unsigned int bytesPerPixel = rect.Pitch / width;




















	ASSERTMSG(bytesPerPixel == 4, "Can only save out 32bit textures!");
	unsigned char* pData = (unsigned char*)rect.pBits;
	TRndDisplayManager::SaveTGAToFile(pData, width, height, fileName);
	pDestSurface->UnlockRect();
	pDestSurface->Release();
	pStagingTex->Deallocate();
	delete pStagingTex;
}

void TRndTexture::SaveCubemapToDisk(const char* dirName, const char* baseName) // FUNCTION: SHH 0x1116a100
{














	ASSERTMSG(m_dimensionType == ST_TEXTUREDIMENSION_CUBE, "Texture must be a cubemap in order to save out as a cubemap texture!");
	IDirect3DCubeTexture9* pTexture = (IDirect3DCubeTexture9*)m_platformSpecific.m_pDX9Handle[0];
	unsigned int width = Width();
	unsigned int height = Height();
	for (unsigned int face = 0; face < 6; ++face)
	{
		D3DCUBEMAP_FACES faceId = (D3DCUBEMAP_FACES)face;
		IDirect3DSurface9* pCubeFaceSurface = NULL;
		pTexture->GetCubeMapSurface(faceId, 0, &pCubeFaceSurface);










		ASSERT(pCubeFaceSurface != NULL);
		char faceDigit = (char)(face + '1');
		TString tgaFile(dirName);
		tgaFile += "\\";
		tgaFile += baseName;
		tgaFile += ".cube0";
		tgaFile.Append(faceDigit);
		tgaFile += ".tga";
		SaveSurfaceToTGA(pCubeFaceSurface, width, height, tgaFile.GetBufPtr());
		pCubeFaceSurface->Release();
	}
}

void TRndTexture::SaveToTGA(const char* fileName) // FUNCTION: SHH 0x1116a550
{










	ASSERTMSG(m_dimensionType == ST_TEXTUREDIMENSION_2D, "Texture must be a 2d texture");
	ASSERTMSG(IsRenderTarget(), "Texture must be a render target");
	IDirect3DSurface9* pSurface = m_platformSpecific.m_pDX9ColorSurfaceHandle;
	SaveSurfaceToTGA(pSurface, Width(), Height(), fileName);
}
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
