#include "RndDisplayManager.h"
#include "RndRenderTargetGroup.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../material/RndTexture.h"
#include "../material/RndDynamicTexture.h"
#include "../../../Standard/StdColor.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdSimple.h"
#include <stdio.h>
#include "rndDeviceManager.h"
#include "../Scene/RndCamera.hpp"
TRndCamera TRndDisplayManager::s_default2DCamera(RND_CAMERA_2D | 0x8); // GLOBAL: SHH 0x11e58e80
TRndCamera TRndDisplayManager::s_defaultScreenFXCamera(RND_CAMERA_2D); // GLOBAL: SHH 0x11e58aa0
TRndRenderTargetGroup* TRndDisplayManager::s_pRenderTargetGroup;
TRndPShader* TRndDisplayManager::s_pBlurShader;
TRndTexture* TRndDisplayManager::s_pQtrResBackbuffer;
TRndTexture* TRndDisplayManager::m_pBackBufferRenderTarget;
TRndTexture* TRndDisplayManager::m_pBlurredBackBufferBands[1];
TRndThreadSafeMergeableFlags<unsigned int> TRndDisplayManager::m_currentDebugRenderMode;
bool TRndDisplayManager::s_bRequestedBlurredBackBufferBands[1];
bool TRndDisplayManager::s_bBlurredBandsDirty = true;
bool TRndDisplayManager::s_bBlurredBandsInitialized;
bool TRndDisplayManager::s_useLightmaps = true;

TRndTexture* TRndDisplayManager::m_pDefaultBackBuffer;
TRndTexture* TRndDisplayManager::m_pDefaultDepthBuffer;
TRndTexture* TRndDisplayManager::m_pDefaultFrontBuffer;
TRndPShader* TRndDisplayManager::s_pPShaderStencilMask;
TRndPShader* TRndDisplayManager::s_pPSDepthConvert;
TRndPShader* TRndDisplayManager::s_pPSRestoreHiZAndStencil;
TRndVShader* TRndDisplayManager::s_pVSRestoreHiZAndStencil;
TColor TRndDisplayManager::m_ClearColor;

























TRndDisplayManager::TRndDisplayManager() // FUNCTION: SHH 0x1114bfe0
{
	m_ClearColor = TColor(0, 0, 0, 0);
	m_pDefaultBackBuffer = 0;
	m_pBackBufferRenderTarget = 0;
	m_pDefaultDepthBuffer = 0;
	m_pDefaultFrontBuffer = 0;
	s_pPShaderStencilMask = 0;
	s_pPSDepthConvert = 0;
	s_pPSRestoreHiZAndStencil = 0;
	s_pVSRestoreHiZAndStencil = 0;
	for (unsigned int band = 0; band < 1; ++band)
	{
		m_pBlurredBackBufferBands[band] = 0;
	}
	m_currentDebugRenderMode.m_flags[0].m_sumFlags = 0;
	for (unsigned int thread = 0; thread < 1; ++thread)
	{
		s_bRequestedBlurredBackBufferBands[thread] = false;
	}
}


TRndDisplayManager::~TRndDisplayManager() // FUNCTION: SHH 0x1114c0b0
{
	s_pRenderTargetGroup = 0;
	s_pBlurShader = 0;
	s_pQtrResBackbuffer = 0;
}


void TRndDisplayManager::InitDefaultCameras() // FUNCTION: SHH 0x1114c0e0
{
	float screenWidth, screenHeight;
	TRndDeviceManager::GetDisplayResolution(screenWidth, screenHeight, 0);


	s_default2DCamera.SetAspectRatio(1.0f);
	s_defaultScreenFXCamera.SetAspectRatio(screenHeight / screenWidth);

}


void TRndDisplayManager::CreateDebugTextures() // STUB: SHH 0x1114c130 // The PC debug-texture creation sequence and formats are incomplete.
{

















}


void TRndDisplayManager::DeleteDebugTextures() // STUB: SHH 0x1114c6e0 // The PC debug-texture release sequence and storage are incomplete.
{
















}


void TRndDisplayManager::LoadShaders() // FUNCTION: SHH 0x1114c7e0
{
	s_pBlurShader = TRndShaderLib::GetPShaderByName("BFX_CinemaFilters", "PS_Blur8Tap");










}


void TRndDisplayManager::UnloadShaders() // FUNCTION: SHH 0x1114c800
{
	TRndShaderLib::ReleasePShader(s_pBlurShader);
	s_pBlurShader = 0;









}


void TRndDisplayManager::PreAllocateTextures() // FUNCTION: SHH 0x1114c820
{















}


void TRndDisplayManager::DeallocateTextures() // FUNCTION: SHH 0x1114c830
{
	if (s_pRenderTargetGroup)
	{
		delete s_pRenderTargetGroup;
		s_pRenderTargetGroup = 0;
	}
}


void TRndDisplayManager::SynchronizeForMultithreading() // FUNCTION: SHH 0x1114c890
{
	// The PC renderer uses one slot for the game and render thread.
	s_bRequestedBlurredBackBufferBands[RENDER_THREAD_INDEX] = s_bRequestedBlurredBackBufferBands[GAME_THREAD_INDEX];
	s_bRequestedBlurredBackBufferBands[0] = false;


}


void TRndDisplayManager::CreateBlurredBackBufferBands() // STUB: SHH 0x1114c8b0 // The back-buffer band setup still differs in render-target flags and arithmetic.
{
	unsigned int width = GetBackBufferRenderTarget()->Width();
	unsigned int height = GetBackBufferRenderTarget()->Height();
	TRndPixelFormat format = m_pBackBufferRenderTarget->PixelFormat();
	for (unsigned int band = 0; band < RND_MAX_BLURRED_BACKBUFFER_BANDS; ++band)
	{














		ASSERT(m_pBlurredBackBufferBands[ band ] == NULL);
		if (!m_pBlurredBackBufferBands[band])
		{
			unsigned int bandWidth = width / (2 << band);
			unsigned int bandHeight = height / (2 << band);
			m_pBlurredBackBufferBands[band] = new TRndTexture;
			m_pBlurredBackBufferBands[band]->Allocate("BlurredBands", static_cast<unsigned short>(bandWidth), static_cast<unsigned short>(bandHeight), 0, ST_TEXTUREDIMENSION_2D, format, RND_TEXTUREUSAGE_RENDERTARGET | 1, 1);
		}
	}
}







void TRndDisplayManager::DeleteBlurredBackBufferBands() // FUNCTION: SHH 0x1114ca30
{
	for (unsigned int band = 0; band < RND_MAX_BLURRED_BACKBUFFER_BANDS; ++band)
	{
		ASSERT(m_pBlurredBackBufferBands[ band ] != NULL);
		if (m_pBlurredBackBufferBands[band])
		{
			m_pBlurredBackBufferBands[band]->Deallocate();
			delete m_pBlurredBackBufferBands[band];
			m_pBlurredBackBufferBands[band] = NULL;
		}
	}
}






void TRndDisplayManager::RenderPoissonBands(TRndTexture* pInitialSamplingTexture, TRndTexture** ppBandRenderTargets, unsigned int numBands) // STUB: SHH 0x1114caf0 // The PC Poisson filtering passes and shader inputs are incomplete.
{
















































































}


void TRndDisplayManager::RenderBlurredBackBufferBands() // FUNCTION: SHH 0x1114cfd0
{
	if (s_bBlurredBandsDirty && s_bRequestedBlurredBackBufferBands[0])
	{
		RenderPoissonBands(m_pBackBufferRenderTarget, m_pBlurredBackBufferBands, 1);
		s_bBlurredBandsInitialized = true;
		s_bBlurredBandsDirty = false;
		s_bRequestedBlurredBackBufferBands[0] = false;
	}
















}


void TRndDisplayManager::GenerateDepthContrastMask() // FUNCTION: SHH 0x1114d020
{

































































































}


bool TRndDisplayManager::BeginRendering() // STUB: SHH 0x1114d030 // The PC frame initialization and render-target setup are incomplete.
{














































	return false;

}



void TRndDisplayManager::Present() // STUB: SHH 0x1114d280 // The PC presentation branch and reset handling are incomplete.
{













































}


bool TRndDisplayManager::SaveTGAToFile(unsigned char* pImage, unsigned int width, unsigned int height, const TFileName& name) // STUB: SHH 0x1114d3e0 // The PC function inlines the canonical TFileName copy constructor.
{
	struct TGA_HEADER
	{
		unsigned char identsize;
		unsigned char colourmaptype;
		unsigned char imagetype;
		unsigned short colourmapstart;
		unsigned short colourmaplength;
		unsigned char colourmapbits;
		unsigned short xstart;
		unsigned short ystart;
		unsigned short width;
		unsigned short height;
		unsigned char bits;
		unsigned char descriptor;
	};

	TFileName filename(name, LOWERCASE);
	filename.SetExt("TGA");
	unsigned int numPixels = width * height;
	FILE* pFile = fopen(filename.GetFullFilePath(), "wb+");
	if (!pFile)
	{
		return false;
	}

	TGA_HEADER TGAheader;
	MemSet(&TGAheader, 0, sizeof(TGAheader));
	TGAheader.imagetype = 2;
	TGAheader.width = static_cast<unsigned short>(width);
	TGAheader.height = static_cast<unsigned short>(height);
	TGAheader.bits = 32;
	TGAheader.descriptor = 0x28;

	fwrite(&TGAheader.identsize, sizeof(TGAheader.identsize), 1, pFile);
	fwrite(&TGAheader.colourmaptype, sizeof(TGAheader.colourmaptype), 1, pFile);
	fwrite(&TGAheader.imagetype, sizeof(TGAheader.imagetype), 1, pFile);
	fwrite(&TGAheader.colourmapstart, sizeof(TGAheader.colourmapstart), 1, pFile);
	fwrite(&TGAheader.colourmaplength, sizeof(TGAheader.colourmaplength), 1, pFile);
	fwrite(&TGAheader.colourmapbits, sizeof(TGAheader.colourmapbits), 1, pFile);
	fwrite(&TGAheader.xstart, sizeof(TGAheader.xstart), 1, pFile);
	fwrite(&TGAheader.ystart, sizeof(TGAheader.ystart), 1, pFile);
	fwrite(&TGAheader.width, sizeof(TGAheader.width), 1, pFile);
	fwrite(&TGAheader.height, sizeof(TGAheader.height), 1, pFile);
	fwrite(&TGAheader.bits, sizeof(TGAheader.bits), 1, pFile);
	fwrite(&TGAheader.descriptor, sizeof(TGAheader.descriptor), 1, pFile);
	/* The PC build writes one byte per pixel even though the header declares 32 bits. */
	fwrite(pImage, 1, numPixels, pFile);
	fclose(pFile);
	return true;
}

















bool TRndDisplayManager::CaptureScreen(const TFileName& fn) // STUB: SHH 0x1114d5d0 // The screenshot surface lock, failure handling and frame still differ.
{





	ASSERT(m_pDefaultBackBuffer);
	ASSERT(m_pDefaultBackBuffer->PixelFormat()==RND_PIXELFORMAT_32BIT_INTEGER);
	unsigned int captureWidth = m_pDefaultBackBuffer->Width();
	unsigned int height = m_pDefaultBackBuffer->Height();
	unsigned int size = captureWidth * height * sizeof(unsigned int);
	unsigned char* data = new unsigned char[size];
	m_pDefaultBackBuffer->RawCopyToBuffer(reinterpret_cast<unsigned int*>(data));
	bool success = SaveTGAToFile(data, captureWidth, height, fn);
	delete[] data;
	return success;
}






bool TRndDisplayManager::CaptureScreenHighResolution(const TFileName& name, unsigned int multiples) // STUB: SHH 0x1114d6e0 // The tiled screenshot rendering and output are incomplete.
{






















































































	return false;
}






unsigned int TRndDisplayManager::GetFrameDataSize() // FUNCTION: SHH 0x1114db70
{
	ASSERT(m_pDefaultBackBuffer);
	ASSERT(m_pDefaultBackBuffer->PixelFormat()==RND_PIXELFORMAT_32BIT_INTEGER);
	return m_pDefaultBackBuffer->Width() * m_pDefaultBackBuffer->Height() * sizeof(unsigned int);
}








void TRndDisplayManager::GetFrameBuffer(unsigned char* pData) // FUNCTION: SHH 0x1114dc10
{
	ASSERT(m_pDefaultBackBuffer);
	ASSERT(m_pDefaultBackBuffer->PixelFormat()==RND_PIXELFORMAT_32BIT_INTEGER);
	m_pDefaultBackBuffer->RawCopyToBuffer(reinterpret_cast<unsigned int*>(pData));
}



void TRndDisplayManager::SetLightmappingEnabled(bool enabled) // FUNCTION: SHH 0x1114dca0
{
	s_useLightmaps = enabled;
}

void TRndDisplayManager::OnMapUnload() // FUNCTION: SHH 0x1114dcb0
{
}
