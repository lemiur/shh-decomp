// path: Slayer\Engine\eGraphics\platform_specific\Dx9\RndTexture_DX9.cpp
#include "RenderAPI.h"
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
#include "System/RndDisplayManager.h"
#include "Material/RndSTImageBase.h"
#include "../../../../StdGlobal/StdGlobalStream.h"
D3DFORMAT gD3dCompressionFormat[ST_TEXTURECOMPRESSION_NUMTYPES] = { D3DFMT_A8R8G8B8, D3DFMT_DXT1, D3DFMT_DXT2, D3DFMT_DXT3, D3DFMT_DXT4, D3DFMT_DXT5, D3DFMT_UNKNOWN }; // GLOBAL: SHH 0x11901540
bool TRndTexture_PlatformSpecific::LoadFromArchive(TArchiveReadFile& archive, TSYTImageHeader& header) // FUNCTION: SHH 0x111684e0
{
	D3DFORMAT d3dFormat = gD3dCompressionFormat[header.m_DataType];
	unsigned int fullSize = 0;
	ASSERTMSG((header.m_Dim!=ST_TEXTUREDIMENSION_3D)&&(header.m_Dim!=ST_TEXTUREDIMENSION_1D), "1D and 3D texture are not supported yet!");
	D3DLOCKED_RECT lr;
	for (unsigned int frame = 0; frame < header.m_NumFrames; ++frame)
	{
		unsigned int frameSize = 0;
		if (header.m_Dim == ST_TEXTUREDIMENSION_2D)
		{
			IDirect3DTexture9* pTexture = static_cast<IDirect3DTexture9*>(m_pDX9Handle[frame]);
			unsigned int numMipmaps = header.m_NumMipmap;
			bool bSkipFirst = false;
			unsigned int levelsSkipped = 0;
			unsigned int autoDownRes = TRndDeviceManager::s_clientParams.m_autoDownResTextures;
			TTrivialMemoryPool::Enable();
			if (!TTrivialMemoryPool::GetActiveMemoryPool() && autoDownRes > 256)
				autoDownRes >>= 1;
			TTrivialMemoryPool::Disable();
			if (autoDownRes > 0)
			{
				while (header.m_NumMipmap > 1 && (header.m_Width > autoDownRes || header.m_Height > autoDownRes))
				{
					++levelsSkipped;
					--header.m_NumMipmap;
					header.m_Width >>= 1;
					header.m_Height >>= 1;
				}
			}
			else if (numMipmaps > 1 && (header.m_Width >= TRndDeviceManager::s_clientParams.m_skipFirstTextureMIP || header.m_Height >= TRndDeviceManager::s_clientParams.m_skipFirstTextureMIP))
			{
				bSkipFirst = true;
				--header.m_NumMipmap;
				header.m_Width >>= 1;
				header.m_Height >>= 1;
			}
			TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Enter();
			HRESULT hr = gpD3DDevice->CreateTexture(header.m_Width, header.m_Height, header.m_NumMipmap, 0, d3dFormat, D3DPOOL_MANAGED, &pTexture, 0);
			TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Exit();
			if (SUCCEEDED(hr))
			{
				for (unsigned int mip = 0; mip < numMipmaps; ++mip)
				{
					if (bSkipFirst && mip == 0)
					{
						// The skipped top level is twice the size of the new first level.
						unsigned int mipWidth, mipHeight;
						header.ComputeMipmapDim(mip, &mipWidth, &mipHeight);
						unsigned int rowSize;
						switch (header.m_DataType)
						{
						case ST_TEXTURECOMPRESSION_NONE: rowSize = mipWidth * 4; break;
						case ST_TEXTURECOMPRESSION_DXT1: rowSize = mipWidth / 2; break;
						case ST_TEXTURECOMPRESSION_DXT3:
						case ST_TEXTURECOMPRESSION_DXT5: rowSize = mipWidth; break;
						default: rowSize = 0; break;
						}
						rowSize *= 2;
						mipHeight *= 2;
						fullSize += rowSize * mipHeight;
						archive.SeekPosition(archive.Pos() + rowSize * mipHeight);
					}
					else if (levelsSkipped && static_cast<int>(levelsSkipped - mip) > 0)
					{
						// Levels dropped by the auto down-res are skipped in the archive.
						unsigned int mipWidth, mipHeight;
						header.ComputeMipmapDim(0, &mipWidth, &mipHeight);
						unsigned int rowSize;
						switch (header.m_DataType)
						{
						case ST_TEXTURECOMPRESSION_NONE: rowSize = mipWidth * 4; break;
						case ST_TEXTURECOMPRESSION_DXT1: rowSize = mipWidth / 2; break;
						case ST_TEXTURECOMPRESSION_DXT3:
						case ST_TEXTURECOMPRESSION_DXT5: rowSize = mipWidth; break;
						default: rowSize = 0; break;
						}
						rowSize = static_cast<unsigned int>(rowSize * pow(2.0, static_cast<double>(levelsSkipped - mip)));
						// VC8 inlines powl through pow and spills the result before converting mipHeight.
						mipHeight *= powl(2, levelsSkipped - mip);
						fullSize += rowSize * mipHeight;
						archive.SeekPosition(archive.Pos() + rowSize * mipHeight);
					}
					else
					{
						unsigned int texLevel = mip;
						if (bSkipFirst)
							texLevel--;
						texLevel -= levelsSkipped;
						unsigned int mipWidth, mipHeight;
						header.ComputeMipmapDim(texLevel, &mipWidth, &mipHeight);
						unsigned int rowSize;
						switch (header.m_DataType)
						{
						case ST_TEXTURECOMPRESSION_NONE: rowSize = mipWidth * 4; break;
						case ST_TEXTURECOMPRESSION_DXT1: rowSize = mipWidth / 2; break;
						case ST_TEXTURECOMPRESSION_DXT3:
						case ST_TEXTURECOMPRESSION_DXT5: rowSize = mipWidth; break;
						default: rowSize = 0; break;
						}
						TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Enter();
						pTexture->LockRect(texLevel, &lr, 0, 0);
						TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Exit();
						void* pDest = lr.pBits;
						if (mipWidth / mipHeight == header.m_Width / header.m_Height && mipHeight / mipWidth == header.m_Height / header.m_Width)
						{
							archive.Serialize(pDest, rowSize * mipHeight);
							frameSize += rowSize * mipHeight;
						}
						fullSize += rowSize * mipHeight;
						TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Enter();
						pTexture->UnlockRect(texLevel);
						TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Exit();
					}
				}
			}
			else if (hr == E_OUTOFMEMORY)
				Abort(TErrorString("Failed to create texture because we ran out of memory. Try decreasing the quality settings."));
			else if (hr == D3DERR_OUTOFVIDEOMEMORY)
				Abort(TErrorString("Failed to create texture because we ran out of video memory. Try decreasing the quality settings."));
			else
			{
				switch (hr)
				{
				case E_OUTOFMEMORY: Abort(TErrorString("Failed to create texture because we ran out of memory. Try decreasing the quality settings.")); break;
				default: Abort(TErrorString("Failed to create texture because we ran out of video memory. Try decreasing the quality settings.")); break;
				}
			}
			m_pDX9Handle[frame] = pTexture;
		}
		else
		{
			IDirect3DCubeTexture9* pCubeTexture = static_cast<IDirect3DCubeTexture9*>(m_pDX9Handle[frame]);
			unsigned int mipCount = header.m_NumMipmap;
			bool bSkipFirst = false;
			if (mipCount > 1 && (header.m_Width >= TRndDeviceManager::s_clientParams.m_skipFirstTextureMIP || header.m_Height >= TRndDeviceManager::s_clientParams.m_skipFirstTextureMIP))
			{
				bSkipFirst = true;
				--header.m_NumMipmap;
				header.m_Width >>= 1;
				header.m_Height >>= 1;
			}
			TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Enter();
			HRESULT hr = gpD3DDevice->CreateCubeTexture(header.m_Width, header.m_NumMipmap, 0, d3dFormat, D3DPOOL_MANAGED, &pCubeTexture, 0);
			TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Exit();
			if (SUCCEEDED(hr))
			{
				for (unsigned int mip = 0; mip < mipCount; ++mip)
				{
					if (bSkipFirst && mip == 0)
					{
						unsigned int mipWidth, mipHeight;
						header.ComputeMipmapDim(mip, &mipWidth, &mipHeight);
						unsigned int rowSize;
						switch (header.m_DataType)
						{
						case ST_TEXTURECOMPRESSION_NONE: rowSize = mipWidth * 4; break;
						case ST_TEXTURECOMPRESSION_DXT1: rowSize = mipWidth / 2; break;
						case ST_TEXTURECOMPRESSION_DXT3:
						case ST_TEXTURECOMPRESSION_DXT5: rowSize = mipWidth; break;
						default: rowSize = 0; break;
						}
						rowSize *= 2;
						mipHeight *= 2;
						for (unsigned int face = 0; face < 6; ++face)
						{
							fullSize += rowSize * mipHeight;
							archive.SeekPosition(archive.Pos() + rowSize * mipHeight);
						}
					}
					else
					{
						unsigned int texLevel = mip;
						if (bSkipFirst)
							texLevel--;
						unsigned int mipWidth, mipHeight;
						header.ComputeMipmapDim(texLevel, &mipWidth, &mipHeight);
						unsigned int rowSize;
						switch (header.m_DataType)
						{
						case ST_TEXTURECOMPRESSION_NONE: rowSize = mipWidth * 4; break;
						case ST_TEXTURECOMPRESSION_DXT1: rowSize = mipWidth / 2; break;
						case ST_TEXTURECOMPRESSION_DXT3:
						case ST_TEXTURECOMPRESSION_DXT5: rowSize = mipWidth; break;
						default: rowSize = 0; break;
						}
						for (unsigned int face = 0; face < 6; ++face)
						{
							TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Enter();
							IDirect3DSurface9* pSurface;
							pCubeTexture->GetCubeMapSurface(static_cast<D3DCUBEMAP_FACES>(face), texLevel, &pSurface);
							pSurface->LockRect(&lr, 0, 0);
							TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Exit();
							void* pDest = lr.pBits;
							archive.Serialize(pDest, rowSize * mipHeight);
							frameSize += rowSize * mipHeight;
							TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Enter();
							pSurface->UnlockRect();
							pSurface->Release();
							TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Exit();
						}
						fullSize += frameSize;
					}
				}
			}
			else
			{
				Abort(TErrorString("Failed to create texture because we ran out of video memory. Try decreasing the quality settings."));
			}
			m_pDX9Handle[frame] = pCubeTexture;
		}
		StdSystemMemTracker::Register(m_pDX9Handle[frame], frameSize);
	}
	SetActiveHandle(0);
	if (IStandard->base.pIF->Stream())
		IStandard->base.pIF->Stream()->AddSizeToStreamGroup(IStandard->base.pIF->Res()->QueryStreamingGroup(), fullSize);
	return true;
}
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







































// Reads a render target back into main memory, four bytes per pixel. Only the 32-bit integer format is
// supported. Does nothing when the texture has no Direct3D handles.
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











// Copies a 2D texture with all its mip levels into one slice of a volume texture. Size, format and number of
// mip levels must be the same. Every mip level is locked, but the unlock calls always name level 0.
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
// Fills a volume texture from a list of 2D texture files: the first file becomes slice 0, and so on.
void TRndTexture::CreateVolumeFromAssets(TArray<TString>& fileNames, TRndTexture* pVolumeTexture) // FUNCTION: SHH 0x11169c90
{
	for (int i = 0; i < fileNames.Length(); ++i)
	{
		TResource<TRndTexture> texture = CreateFromAsset(fileNames.At(i).GetBufPtr());
		RawCopyTextureToVolumeSlice(texture.GetPtr(), pVolumeTexture, static_cast<unsigned short>(i));
		IStandard->base.pIF->Res()->Unlock(texture.m_pResBase, false, false);
	}
}



// Copies the colour and depth surfaces of another texture into this one, without filtering. A null rectangle
// stands for the whole surface; areas of different size are stretched. A surface that either texture lacks, or
// that both share, is skipped.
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
// Saves the colour surface to disk as a BMP, whatever the file extension says.
void TRndTexture::SaveToFilename(const char* filename) // FUNCTION: SHH 0x1116a0d0
{
	D3DXSaveSurfaceToFileA(filename, D3DXIFF_BMP, m_platformSpecific.m_pDX9ColorSurfaceHandle, 0, 0);
}
// Saves a 32-bit render target surface as a TGA file, through a temporary texture in main memory.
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
// Saves the six faces of a cube map as <baseName>.cube01.tga to .cube06.tga in the given folder.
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
// Saves a 2D render target as a TGA file; asserts for any other kind of texture.
void TRndTexture::SaveToTGA(const char* fileName) // FUNCTION: SHH 0x1116a550
{










	ASSERTMSG(m_dimensionType == ST_TEXTUREDIMENSION_2D, "Texture must be a 2d texture");
	ASSERTMSG(IsRenderTarget(), "Texture must be a render target");
	IDirect3DSurface9* pSurface = m_platformSpecific.m_pDX9ColorSurfaceHandle;
	SaveSurfaceToTGA(pSurface, Width(), Height(), fileName);
}
void TRndTexture::Allocate(const char* name, unsigned short width, unsigned short height, unsigned short depth, TImageDimensionType dimType, TRndPixelFormat pixelFormat, unsigned int usageFlags, unsigned short mipLevels) // FUNCTION: SHH 0x1116a6a0
{
	static bool bCreateTargetWarned = true;
	static bool bCreateDepthWarned = true;

	Mem_PushCategory(name, MEMORYGROUP_FIXED_OVERHEAD);

	if (name)
	{



		ASSERTMSG(StrLen(name) < ST_IMAGE_NAME_LEN, TString("Texture name too long"));
		StrCpy(m_pName, name);
	}

	m_flags = usageFlags & 0x03DDE03F;
	m_width = width;
	m_height = height;
	m_depth = depth;
	m_pixelFormat = pixelFormat;
	m_dimensionType = dimType;
	m_numMipmaps = mipLevels;
	unsigned int bIsColorBuffer, bIsDepthBuffer;
	D3DFORMAT depthFormat = D3DFMT_D24S8;
	bool bMultisample = false; // R36: the original sets this flag and never reads it; its name is not recorded
	bool bAllowDiscard = true;
	IDirect3DSurface9** ppSurface = 0;

	bIsColorBuffer = usageFlags & RND_TEXTUREUSAGE_COLORBUFFER;
	bIsDepthBuffer = usageFlags & RND_TEXTUREUSAGE_DEPTHBUFFER;


	ASSERTMSG((!bIsColorBuffer && !bIsDepthBuffer)||(bIsColorBuffer && !bIsDepthBuffer)||(!bIsColorBuffer && bIsDepthBuffer), "Cannot be both a colour buffer and depth buffer!");

	if (!bIsDepthBuffer)
		ppSurface = &m_platformSpecific.m_pDX9ColorSurfaceHandle;
	else
		ppSurface = &m_platformSpecific.m_pDX9DepthSurfaceHandle;

	unsigned int nBytesPerPixel = 0;
	D3DFORMAT colorFormat;
	switch (pixelFormat)
	{
	case RND_PIXELFORMAT_64BIT_INTEGER:
		colorFormat = D3DFMT_A16B16G16R16;
		nBytesPerPixel = 8;
		break;
	case RND_PIXELFORMAT_32BIT_INTEGER:
	case RND_PIXELFORMAT_FRONTBUFFER_INTEGER:
		colorFormat = D3DFMT_A8R8G8B8;
		nBytesPerPixel = 4;
		break;
	case RND_PIXELFORMAT_16BIT_INTEGER:
		colorFormat = D3DFMT_R5G6B5;
		nBytesPerPixel = 2;
		break;
	case RND_PIXELFORMAT_8BIT_INTEGER:
		colorFormat = D3DFMT_L8;
		nBytesPerPixel = 1;
		break;
	case RND_PIXELFORMAT_16BIT_HALF:
		colorFormat = D3DFMT_R16F;
		nBytesPerPixel = 2;
		break;
	case RND_PIXELFORMAT_32BIT_HALF:
		colorFormat = D3DFMT_G16R16F;
		nBytesPerPixel = 4;
		break;
	case RND_PIXELFORMAT_64BIT_HALF:
		colorFormat = D3DFMT_A16B16G16R16F;
		nBytesPerPixel = 8;
		break;
	case RND_PIXELFORMAT_32BIT_FLOAT:
		colorFormat = D3DFMT_R32F;
		nBytesPerPixel = 4;
		break;
	case RND_PIXELFORMAT_64BIT_FLOAT:
		colorFormat = D3DFMT_G32R32F;
		nBytesPerPixel = 8;
		break;
	case RND_PIXELFORMAT_128BIT_FLOAT:
		colorFormat = D3DFMT_A32B32G32R32F;
		nBytesPerPixel = 16;
		break;
	case RND_PIXELFORMAT_32BIT_D24S8:
		colorFormat = D3DFMT_D24S8;
		bAllowDiscard = false;
		nBytesPerPixel = 4;
		break;








	default:

		ASSERTMSG(NULL, TString("You cannot create a render target with this format"));
		break;
	}

	m_numFrames = 1;
	m_platformSpecific.AllocHandles(1);

	if (!(usageFlags & 8))
		TRndDeviceManager::AddManagedTexture(this);

	TCriticalSectionLocker locker(TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16));
	if (usageFlags & (RND_TEXTUREUSAGE_RENDERTARGET | RND_TEXTUREUSAGE_TEXTURE))
	{
		unsigned int d3dUsage = 0;
		D3DPOOL pool = D3DPOOL_DEFAULT;
		if ((usageFlags & 0x4007) == RND_TEXTUREUSAGE_TEXTURE)
		{
			if (!(usageFlags & 0x400))
				pool = D3DPOOL_MANAGED;
			else
				d3dUsage = D3DUSAGE_DYNAMIC;
		}
		if (usageFlags & 0x40000)
			pool = D3DPOOL_SYSTEMMEM;
		ppSurface = &m_platformSpecific.m_pDX9ColorSurfaceHandle;
		if (usageFlags & RND_TEXTUREUSAGE_RENDERTARGET)
		{
			d3dUsage |= D3DUSAGE_RENDERTARGET;
		}
		else if (usageFlags & RND_TEXTUREUSAGE_DEPTHBUFFER)
		{
			d3dUsage |= D3DUSAGE_RENDERTARGET;
			colorFormat = D3DFMT_R32F;
			m_flags |= RND_TEXTUREUSAGE_RENDERTARGET;
		}
		if (usageFlags & 0x80000)
			d3dUsage = 0;
		HRESULT result;
		switch (m_dimensionType)
		{
		case ST_TEXTUREDIMENSION_1D:
		case ST_TEXTUREDIMENSION_2D:
			result = gpD3DDevice->CreateTexture(width, height, m_numMipmaps, d3dUsage, colorFormat, pool, reinterpret_cast<IDirect3DTexture9**>(m_platformSpecific.m_pDX9Handle), 0);
			if (m_platformSpecific.m_pDX9Handle[0])
				static_cast<IDirect3DTexture9*>(m_platformSpecific.m_pDX9Handle[0])->GetSurfaceLevel(0, ppSurface);
			break;
		case ST_TEXTUREDIMENSION_3D:
			result = gpD3DDevice->CreateVolumeTexture(width, height, depth, m_numMipmaps, d3dUsage, colorFormat, pool, reinterpret_cast<IDirect3DVolumeTexture9**>(m_platformSpecific.m_pDX9Handle), 0);
			break;
		case ST_TEXTUREDIMENSION_CUBE:
			result = gpD3DDevice->CreateCubeTexture(width, m_numMipmaps, d3dUsage, colorFormat, pool, reinterpret_cast<IDirect3DCubeTexture9**>(m_platformSpecific.m_pDX9Handle), 0);
			break;
		}
		if (result != D3D_OK)
		{
			if (bCreateTargetWarned)
			{
				bCreateTargetWarned = false;
				Warning(WARNING_MiscArt, "Could not create render target! Will re-attempt creation");
			}
		}
		m_platformSpecific.SetActiveHandle(0);
		StdSystemMemTracker::Register(m_platformSpecific.m_pDX9Handle[0], width * height * nBytesPerPixel);
	}
	if (usageFlags & RND_TEXTUREUSAGE_DEPTHBUFFER)
	{
		if (gpD3DDevice->CreateDepthStencilSurface(width, height, depthFormat, D3DMULTISAMPLE_NONE, 0, bAllowDiscard,
			&m_platformSpecific.m_pDX9DepthSurfaceHandle, 0) != D3D_OK)
		{
			if (bCreateDepthWarned)
			{
				bCreateDepthWarned = false;
				Warning(WARNING_MiscArt, "Could not create depth render target! Will re-attempt creation");
			}
		}
		else
			StdSystemMemTracker::Register(m_platformSpecific.m_pDX9DepthSurfaceHandle, width * height * 4);
	}
	Mem_PopCategory(name);
}


























// Recreates the texture, and its depth buffer if it has its own, at a new size and in the same format. The
// contents are lost. A failure only gives a warning, the first time. The reference to the old colour surface is
// not released.
void TRndTexture::ReAllocate(unsigned short width, unsigned short height) // FUNCTION: SHH 0x1116aef0
{
	static bool bCreateTargetWarned = true;
	static bool bCreateDepthWarned = true;
	Mem_PushCategory("RenderTargets", MEMORYGROUP_RENDERER_SYSTEM);
	IDirect3DSurface9** ppSurface = 0;
	unsigned int usageFlags = m_flags;
	bool bAllowDiscard = true;
	D3DFORMAT depthFormat = D3DFMT_D24S8;
	m_width = width;
	m_height = height;
	if (!(usageFlags & RND_TEXTUREUSAGE_DEPTHBUFFER))
		ppSurface = &m_platformSpecific.m_pDX9ColorSurfaceHandle;
	if (!(usageFlags & (RND_TEXTUREUSAGE_RENDERTARGET | RND_TEXTUREUSAGE_TEXTURE)))
		ppSurface = &m_platformSpecific.m_pDX9DepthSurfaceHandle;
	unsigned int bytesPerPixel = 0;
	D3DFORMAT format;
	switch (m_pixelFormat)
	{
	case RND_PIXELFORMAT_32BIT_INTEGER:
	case RND_PIXELFORMAT_FRONTBUFFER_INTEGER:
		format = D3DFMT_A8R8G8B8;
		bytesPerPixel = 4;
		break;
	case RND_PIXELFORMAT_16BIT_INTEGER:
		format = D3DFMT_R5G6B5;
		bytesPerPixel = 2;
		break;
	case RND_PIXELFORMAT_16BIT_HALF:
		format = D3DFMT_R16F;
		bytesPerPixel = 2;
		break;
	case RND_PIXELFORMAT_32BIT_HALF:
		format = D3DFMT_G16R16F;
		bytesPerPixel = 4;
		break;
	case RND_PIXELFORMAT_64BIT_HALF:
		format = D3DFMT_A16B16G16R16F;
		bytesPerPixel = 8;
		break;
	case RND_PIXELFORMAT_32BIT_FLOAT:
		format = D3DFMT_R32F;
		bytesPerPixel = 4;
		break;
	case RND_PIXELFORMAT_64BIT_FLOAT:
		format = D3DFMT_G32R32F;
		bytesPerPixel = 8;
		break;
	case RND_PIXELFORMAT_128BIT_FLOAT:
		format = D3DFMT_A32B32G32R32F;
		bytesPerPixel = 16;
		break;
	case RND_PIXELFORMAT_32BIT_D24S8:
		format = D3DFMT_D24S8;
		bAllowDiscard = false;
		bytesPerPixel = 4;
		break;
	default:
		ASSERTMSG(NULL, TString("You cannot create a render target with this format"));
		break;
	}
	TCriticalSectionLocker locker(TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16));
	if (usageFlags & (RND_TEXTUREUSAGE_RENDERTARGET | RND_TEXTUREUSAGE_TEXTURE))
	{
		unsigned int d3dUsage = 0;
		D3DPOOL pool = D3DPOOL_DEFAULT;
		if ((usageFlags & 0x4007) == RND_TEXTUREUSAGE_TEXTURE)
		{
			if (!(usageFlags & 0x400))
				pool = D3DPOOL_MANAGED;
			else
				d3dUsage = D3DUSAGE_DYNAMIC;
		}
		if (usageFlags & RND_TEXTUREUSAGE_RENDERTARGET)
		{
			d3dUsage |= D3DUSAGE_RENDERTARGET;
			ppSurface = &m_platformSpecific.m_pDX9ColorSurfaceHandle;
		}
		else if (usageFlags & RND_TEXTUREUSAGE_DEPTHBUFFER)
		{
			d3dUsage |= D3DUSAGE_DEPTHSTENCIL;
			usageFlags &= ~RND_TEXTUREUSAGE_DEPTHBUFFER;
			ppSurface = &m_platformSpecific.m_pDX9DepthSurfaceHandle;
		}
		IDirect3DBaseTexture9* pTexture = m_platformSpecific.m_pDX9Handle[0];
		StdSystemMemTracker::UnRegister(pTexture);
		pTexture->Release();
		HRESULT result;
		switch (m_dimensionType)
		{
		case ST_TEXTUREDIMENSION_1D:
		case ST_TEXTUREDIMENSION_2D:
			result = gpD3DDevice->CreateTexture(width, height, m_numMipmaps, d3dUsage, format, pool, reinterpret_cast<IDirect3DTexture9**>(m_platformSpecific.m_pDX9Handle), 0);
			break;
		case ST_TEXTUREDIMENSION_3D:
			result = gpD3DDevice->CreateVolumeTexture(width, height, m_depth, m_numMipmaps, d3dUsage, format, pool, reinterpret_cast<IDirect3DVolumeTexture9**>(m_platformSpecific.m_pDX9Handle), 0);
			break;
		case ST_TEXTUREDIMENSION_CUBE:
			result = gpD3DDevice->CreateCubeTexture(width, m_numMipmaps, d3dUsage, format, pool, reinterpret_cast<IDirect3DCubeTexture9**>(m_platformSpecific.m_pDX9Handle), 0);
			break;
		}
		if (result != D3D_OK)
		{
			if (bCreateTargetWarned)
			{
				bCreateTargetWarned = false;
				Warning(WARNING_MiscArt, "Could not create render target! Will re-attempt creation");
			}
		}
		m_platformSpecific.SetActiveHandle(0);
		StdSystemMemTracker::Register(m_platformSpecific.m_pDX9Handle[0], width * height * bytesPerPixel);
		if (m_platformSpecific.m_pDX9Handle[0])
			static_cast<IDirect3DTexture9*>(m_platformSpecific.m_pDX9Handle[0])->GetSurfaceLevel(0, ppSurface);
	}
	if (!m_bSharesDepth && (usageFlags & RND_TEXTUREUSAGE_DEPTHBUFFER))
	{
		StdSystemMemTracker::UnRegister(m_platformSpecific.m_pDX9DepthSurfaceHandle);
		m_platformSpecific.m_pDX9DepthSurfaceHandle->Release();
		if (gpD3DDevice->CreateDepthStencilSurface(width, height, depthFormat, D3DMULTISAMPLE_NONE, 0, bAllowDiscard,
			&m_platformSpecific.m_pDX9DepthSurfaceHandle, 0) != D3D_OK)
		{
			if (bCreateDepthWarned)
			{
				bCreateDepthWarned = false;
				Warning(WARNING_MiscArt, "Could not create depth render target! Will re-attempt creation");
			}
		}
		else
			StdSystemMemTracker::Register(m_platformSpecific.m_pDX9DepthSurfaceHandle, width * height * 4);
	}
}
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













































































// Makes this colour buffer use the depth buffer of another texture, which must stay alive. Asserts if this
// texture already has a depth buffer of its own.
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
