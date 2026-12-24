#include "RenderAPI.h"
#include "System/RndDisplayManager.h"
#include "RndRenderTargetGroup.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../material/RndTexture.h"
#include "../material/RndDynamicTexture.h"
#include "System/RndCameraState.hpp"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdMem_Track.h"
#include "../Scene/RndShadowMapAgent.h"
#include <stdio.h>
#include "rndDeviceManager.h"
#include "Scene/RndCamera.hpp"
#include "Scene/RndScene.h"
#include "../Scene/RndProcGeometryAgent.h"
#include "../debugandprofile/RndDebug.h"
#include "../platform_specific/dx9/RndProfile_DX9.hpp"
#include "../../../Standard/StdTimer.h"
#include "../../../StdGlobal/EGInterface.h"
bool TRndDisplayManager::s_overrideSamplerFiltering = false;
bool TRndDisplayManager::s_bIsRendering = false;
bool TRndDisplayManager::s_bBlurredBandsInitialized = false; bool TRndDisplayManager::s_bRenderingSystemOverlay = false;
float TRndDisplayManager::s_samplerMIPLODBias = 0.0f;
TRndTexture* TRndDisplayManager::m_pBlurredBackBufferBands[1];
bool TRndDisplayManager::s_bRequestedBlurredBackBufferBands[1];
bool TRndDisplayManager::s_bBlurredBandsDirty = true;
TRndTexture* TRndDisplayManager::m_pBackBufferRenderTarget = 0;
bool TRndDisplayManager::s_bAutoCacheRenderTarget = true; bool TRndDisplayManager::s_useLightmaps = true;
TRndTexture* TRndDisplayManager::m_pDefaultDepthBuffer = 0;
TRndTexture* TRndDisplayManager::m_pDefaultBackBuffer = 0;
TRndTexture* TRndDisplayManager::m_pDefaultFrontBuffer = 0;
unsigned short TRndDisplayManager::s_currentFrameCount = 0;
TRndPShader* TRndDisplayManager::s_pBlurShader = 0;
TRndRenderTargetGroup* TRndDisplayManager::s_pRenderTargetGroup = 0;
TRndTexture* TRndDisplayManager::s_pQtrResBackbuffer = 0;
TResource<TRndTexture> TRndDisplayManager::m_pUpNormalMap;
TResource<TRndTexture> TRndDisplayManager::m_pBlackCubeMap;
TResource<TRndTexture> TRndDisplayManager::m_pBlackTexture;
TResource<TRndTexture> TRndDisplayManager::m_pWhiteTexture;
TResource<TRndTexture> TRndDisplayManager::m_pWaterDebugTexture;
TRndCamera TRndDisplayManager::s_default2DCamera(RND_CAMERA_2D | 0x8); // GLOBAL: SHH 0x11e58e80
TRndCamera TRndDisplayManager::s_defaultScreenFXCamera(RND_CAMERA_2D); // GLOBAL: SHH 0x11e58aa0
TColor TRndDisplayManager::m_ClearColor;
TRndThreadSafeMergeableFlags<unsigned int> TRndDisplayManager::m_currentDebugRenderMode;

unsigned int TRndDisplayManager::s_samplerStateMag = 2;
unsigned int TRndDisplayManager::s_samplerStateMin = 2;
unsigned int TRndDisplayManager::s_samplerStateMip = 2;
unsigned int TRndDisplayManager::s_samplerAnisotropy = 1;
TRndPShader* TRndDisplayManager::s_pPShaderStencilMask = 0;
TRndPShader* TRndDisplayManager::s_pPSDepthConvert = 0;
TRndPShader* TRndDisplayManager::s_pPSRestoreHiZAndStencil = 0;
TRndVShader* TRndDisplayManager::s_pVSRestoreHiZAndStencil = 0; TRndTexture* TRndDisplayManager::m_p2DBackBuffer = 0; TRndTexture* TRndDisplayManager::m_p2DDepthBuffer = 0; TRndTexture* TRndDisplayManager::m_p3DDepthBuffer = 0;




// Starts without any buffers or shaders, with a black clear color and all debug modes off.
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

// Drops the pointers to the render target group, blur shader and quarter size buffer without freeing them.
TRndDisplayManager::~TRndDisplayManager() // FUNCTION: SHH 0x1114c0b0
{
	s_pRenderTargetGroup = 0;
	s_pBlurShader = 0;
	s_pQtrResBackbuffer = 0;
}

// Sets the aspect ratio of the 2D camera to 1 and that of the screen effects camera to the screen's.
void TRndDisplayManager::InitDefaultCameras() // FUNCTION: SHH 0x1114c0e0
{
	float screenWidth, screenHeight;
	TRndDeviceManager::GetDisplayResolution(screenWidth, screenHeight, 0);


	s_default2DCamera.SetAspectRatio(1.0f);
	s_defaultScreenFXCamera.SetAspectRatio(screenHeight / screenWidth);

}





// Loads five built-in textures. The black cube map and the plain black and white textures stand in where no
// real one is available. Nothing uses the flat normal map and the water debug texture.
void TRndDisplayManager::CreateDebugTextures() // FUNCTION: SHH 0x1114c130
{
	Mem_PushCategory("debug texture", MEMORYGROUP_RENDERER_SYSTEM);




	m_pUpNormalMap = TRndTexture::CreateFromAsset("up");
	m_pBlackCubeMap = TRndTexture::CreateFromAsset("blackCube");
	m_pBlackTexture = TRndTexture::CreateFromAsset("black");
	m_pWhiteTexture = TRndTexture::CreateFromAsset("white");
	m_pWaterDebugTexture = TRndTexture::CreateFromAsset("waterdebug");

	ASSERTMSG(m_pUpNormalMap.GetPtr(), TString("Could not locate 'up' normal map (not even missing texture)"));
	ASSERTMSG(m_pBlackCubeMap.GetPtr(), TString("Could not locate 'black' cube map (not even missing texture)"));
	ASSERTMSG(m_pBlackTexture.GetPtr(), TString("Could not locate 'black' texture (not even missing texture)"));
	ASSERTMSG(m_pWhiteTexture.GetPtr(), TString("Could not locate 'white' texture (not even missing texture)"));
	ASSERTMSG(m_pWaterDebugTexture.GetPtr(), TString("Could not locate 'waterdebug' texture (not even missing texture)"));
	Mem_PopCategory("debug texture");
}
// Gives back the textures that CreateDebugTextures() loaded.
void TRndDisplayManager::DeleteDebugTextures() // FUNCTION: SHH 0x1114c6e0
{
	if (TResourceManager::s_bUseResourceManager)
	{
		IStandard->base.pIF->Res()->Unlock(m_pUpNormalMap.m_pResBase, false, false);
		IStandard->base.pIF->Res()->Unlock(m_pBlackCubeMap.m_pResBase, false, false);
		IStandard->base.pIF->Res()->Unlock(m_pBlackTexture.m_pResBase, false, false);
		IStandard->base.pIF->Res()->Unlock(m_pWhiteTexture.m_pResBase, false, false);
		IStandard->base.pIF->Res()->Unlock(m_pWaterDebugTexture.m_pResBase, false, false);
	}
	else
	{
		m_pUpNormalMap.Free(false);
		m_pBlackCubeMap.Free(false);
		m_pBlackTexture.Free(false);
		m_pWhiteTexture.Free(false);
		m_pWaterDebugTexture.Free(false);
	}
}
// Loads the 8-tap blur shader that RenderPoissonBands() uses.
void TRndDisplayManager::LoadShaders() // FUNCTION: SHH 0x1114c7e0
{
	s_pBlurShader = TRndShaderLib::GetPShaderByName("BFX_CinemaFilters", "PS_Blur8Tap");







}

// Releases the blur shader.
void TRndDisplayManager::UnloadShaders() // FUNCTION: SHH 0x1114c800
{
	TRndShaderLib::ReleasePShader(s_pBlurShader);
	s_pBlurShader = 0;









}

// Does nothing; the display manager reserves no shared render targets.
void TRndDisplayManager::PreAllocateTextures() // FUNCTION: SHH 0x1114c820
{















}

// Frees the shared render target group, if there is one. PreAllocateTextures() does not create any.
void TRndDisplayManager::DeallocateTextures() // FUNCTION: SHH 0x1114c830
{
	if (s_pRenderTargetGroup)
	{
		delete s_pRenderTargetGroup;
		s_pRenderTargetGroup = 0;
	}
}

// Drops a pending request for the blurred back buffer, because both threads share one slot here.
void TRndDisplayManager::SynchronizeForMultithreading() // FUNCTION: SHH 0x1114c890
{
	// The PC renderer uses one slot for the game and render thread.
	s_bRequestedBlurredBackBufferBands[RENDER_THREAD_INDEX] = s_bRequestedBlurredBackBufferBands[GAME_THREAD_INDEX];
	s_bRequestedBlurredBackBufferBands[0] = false;


}

// Creates the half size texture that receives a blurred copy of the back buffer.
void TRndDisplayManager::CreateBlurredBackBufferBands() // FUNCTION: SHH 0x1114c8b0
{
	unsigned int rtWidth = GetBackBufferRenderTarget()->Width();
	unsigned int rtHeight = GetBackBufferRenderTarget()->Height();
	TRndPixelFormat format = m_pBackBufferRenderTarget->PixelFormat();
	for (unsigned int band = 0; band < RND_MAX_BLURRED_BACKBUFFER_BANDS; ++band)
	{














		ASSERT(m_pBlurredBackBufferBands[ band ] == NULL);
		if (!m_pBlurredBackBufferBands[band])
		{
			unsigned int newWidth = rtWidth / (2 << band);
			unsigned int newHeight = rtHeight / (2 << band);
			m_pBlurredBackBufferBands[band] = new TRndTexture;
			m_pBlurredBackBufferBands[band]->Allocate("BlurredBands", static_cast<unsigned short>(newWidth), static_cast<unsigned short>(newHeight), 0, ST_TEXTUREDIMENSION_2D, format, RND_TEXTUREUSAGE_RENDERTARGET | 1, 1);
		}
	}
}






// Frees the blurred copies of the back buffer. They must exist when this is called.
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




// Fills each target with a blurred copy of the one before it; the first one blurs the input texture. The blur
// averages 8 samples that are scattered over a disc of about two pixels in radius.
void TRndDisplayManager::RenderPoissonBands(TRndTexture* pInitialSamplingTexture, TRndTexture** ppBandRenderTargets, unsigned int numBands) // FUNCTION: SHH 0x1114caf0
{
	static const TVector2 poissonConstants[8] =
	{
		TVector2(0.0f, 0.0f),
		TVector2(0.527837f, -0.085868f),
		TVector2(-0.040088f, 0.536087f),
		TVector2(-0.670445f, -0.179949f),
		TVector2(-0.419418f, -0.616039f),
		TVector2(0.440453f, -0.639399f),
		TVector2(-0.757088f, 0.349334f),
		TVector2(0.574619f, 0.685879f)
	};
	TRndProfile::BeginGPUSample("RenderPoissonBands");


	TRndCameraState::PushCurrent(NULL);
	TRndCameraState::BeginContext(0, false);
	{
		static float s_shittyTest = 1.0f;
		TRndCameraState::SetWorldMtx(NULL);
		TRndCameraState::SetCameraMtx(TMatrix4::IDENTITY);
		TRndCameraState::SetProjectionMtx(TMatrix4x4::IDENTITY);


		TRndDriver::AlphaTestEnable_Set(false);
		TRndDriver::BlendEnable_Set(false);
		TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);
		TRndDriver::CullMode_Set(D3DCULL_NONE);
		TRndDriver::DepthTest_Set(false, false);

		TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(0, RND_SMP_MIPFILTER, D3DTEXF_NONE);


		TRndDriver::SetPixelShader(s_pBlurShader);




		for (unsigned int band = 0; band < numBands; ++band)
		{

			TRndTexture* pCurrentBand = ppBandRenderTargets[band];


			TVector4 poissonScaled[8];
			for (unsigned int k = 0; k < 8; ++k)
			{
				poissonScaled[k].x = s_shittyTest * (2.0f / pCurrentBand->m_width) * poissonConstants[k].x;
				poissonScaled[k].y = s_shittyTest * (2.0f / pCurrentBand->m_height) * poissonConstants[k].y;
			}
			TRndDriver::SetPixelShaderConstant(6, &poissonScaled[0].x, 0, 8, 1);

			if (band == 0)


				TRndDriver::SetTexture(0, pInitialSamplingTexture);

			else


				TRndDriver::SetTexture(0, ppBandRenderTargets[band - 1]);




			pCurrentBand->SetDiscardFlag();
			TRndCameraState::SetRenderTarget(pCurrentBand, true);


			TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
		}
	}
	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();

	TRndProfile::EndGPUSample();
}

// Updates the blurred copy of the back buffer, at most once per rendered frame and only if someone has asked
// for it with RequestBlurredBackBufferBands().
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

// Does nothing.
void TRndDisplayManager::GenerateDepthContrastMask() // FUNCTION: SHH 0x1114d020
{

































































































}
bool TRndDisplayManager::BeginRendering() // FUNCTION: SHH 0x1114d030
{
	ASSERTMSG(TRndDeviceManager::IsReadyForRendering()==TRUE, "Cannot begin rendering outside of BeginFrame!");
	s_bIsRendering = true;

	if (TRndDeviceManager::RenderTargetsWereReset())
		TRndShadowMapAgent::ResetResources(false);

	TRndCameraState::Clean();
	s_bBlurredBandsDirty = true;

	TRndCameraState::SetRenderTarget(m_pDefaultDepthBuffer, true);

	TRndDriver::ClearFrameBuffer(1, TColor::White(), 1.0f, 0);

	TRndCameraState::SetRenderTarget(m_pBackBufferRenderTarget, true);
	TRndCameraState::SetViewport(TRectangle(0.0f, 0.0f, GetBackBufferRenderTarget()->Width(), GetBackBufferRenderTarget()->Height()), false, 0.0f, 1.0f);

	TRndDriver::ClearFrameBuffer(0x31, TColor(255, m_ClearColor.r, m_ClearColor.g, m_ClearColor.b), 1.0f, 0);
	return true;
































}

// Renders and shows one complete frame: queues the default 2D and screen effect cameras for the scene lists
// that this thread owns, renders all lists, and presents the result.
void TRndDisplayManager::Present() // FUNCTION: SHH 0x1114d280
{
	TCriticalSection::StdCriticalSection((STD_CRITSEC_CATEGORY)0x16).Enter();

	if (TRndScene::IsListOwnedByThisThread(TRndScene::Get2DDebugList()))
		s_default2DCamera.AddToRenderList(TRndScene::Get2DDebugList());
	if (TRndScene::IsListOwnedByThisThread(TRndScene::GetDefaultUI2DListID()))
		s_default2DCamera.AddToRenderList(TRndScene::GetDefaultUI2DListID());
	if (TRndScene::IsListOwnedByThisThread(TRndScene::GetDefaultUI2DPost3DListID()))
		s_default2DCamera.AddToRenderList(TRndScene::GetDefaultUI2DPost3DListID());
	if (TRndScene::IsListOwnedByThisThread(TRndScene::GetDefaultScreenFXListID()))
		s_defaultScreenFXCamera.AddToRenderList(TRndScene::GetDefaultScreenFXListID());

	TRndDebug::DrawDebugKeys();
	TTimerManager::SetTimer("DisplayManager_Begin");
	TRndDeviceManager::BeginFrame();
	BeginRendering();
	TTimerManager::SetTimer("DisplayManager_Execute");
	TRndProfile::BeginGPUSample("UNKNOWN");
	TRndScene::ExecuteAll();
	TRndProfile::EndGPUSample();
	TRndProcGeometryAgent::EndFrame();
	TTimerManager::SetTimer("DisplayManager_Present");
	EndRendering(0, 0, 0);
	TTimerManager::SetTimer("DisplayManager_End");
	TRndDeviceManager::EndFrame();

	TCriticalSection::StdCriticalSection((STD_CRITSEC_CATEGORY)0x16).Exit();
}



















// Writes a 32-bit image to disk as an uncompressed TGA file, top row first. The extension of the name is
// replaced by TGA. Returns false if the file cannot be opened.
bool TRndDisplayManager::SaveTGAToFile(unsigned char* pImage, unsigned int width, unsigned int height, const TFileName& name) // FUNCTION: SHH 0x1114d3e0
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
	unsigned int imageSize = width * height * 4;
	FILE* file = fopen(filename.GetFullFilePath(), "wb+");
	if (!file)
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

	fwrite(&TGAheader.identsize, sizeof(TGAheader.identsize), 1, file);
	fwrite(&TGAheader.colourmaptype, sizeof(TGAheader.colourmaptype), 1, file);
	fwrite(&TGAheader.imagetype, sizeof(TGAheader.imagetype), 1, file);
	fwrite(&TGAheader.colourmapstart, sizeof(TGAheader.colourmapstart), 1, file);
	fwrite(&TGAheader.colourmaplength, sizeof(TGAheader.colourmaplength), 1, file);
	fwrite(&TGAheader.colourmapbits, sizeof(TGAheader.colourmapbits), 1, file);
	fwrite(&TGAheader.xstart, sizeof(TGAheader.xstart), 1, file);
	fwrite(&TGAheader.ystart, sizeof(TGAheader.ystart), 1, file);
	fwrite(&TGAheader.width, sizeof(TGAheader.width), 1, file);
	fwrite(&TGAheader.height, sizeof(TGAheader.height), 1, file);
	fwrite(&TGAheader.bits, sizeof(TGAheader.bits), 1, file);
	fwrite(&TGAheader.descriptor, sizeof(TGAheader.descriptor), 1, file);
	fwrite(pImage, 1, imageSize, file);
	fclose(file);
	return true;
}

















// Saves the current back buffer as a TGA file. Returns false if the file cannot be opened.
bool TRndDisplayManager::CaptureScreen(const TFileName& fn) // FUNCTION: SHH 0x1114d5d0
{





	ASSERT(m_pDefaultBackBuffer);
	ASSERT(m_pDefaultBackBuffer->PixelFormat()==RND_PIXELFORMAT_32BIT_INTEGER);
	unsigned int w = m_pDefaultBackBuffer->Width();
	unsigned int h = m_pDefaultBackBuffer->Height();
	unsigned int DataSize = w * h * sizeof(unsigned int);
	unsigned char* pData = new unsigned char[DataSize];
	m_pDefaultBackBuffer->RawCopyToBuffer(reinterpret_cast<unsigned int*>(pData));
	bool result = SaveTGAToFile(pData, w, h, fn);
	delete[] pData;
	return result;
}




// Saves a screenshot that is `multiples` times as wide and high as the screen. It renders the scene once per
// tile, with the first camera's viewport shifted each time, and joins the tiles. HDR and color control are
// switched off meanwhile.
bool TRndDisplayManager::CaptureScreenHighResolution(const TFileName& name, unsigned int multiples) // FUNCTION: SHH 0x1114d6e0
{
	bool cc = !DebugRenderModeEnabled(RND_DEBUGMODE_NOCOLORCONTROL);
	bool hdr = !DebugRenderModeEnabled(RND_DEBUGMODE_NOHDR);

	if (cc)
		EnableDebugRenderMode(RND_DEBUGMODE_NOCOLORCONTROL);
	if (hdr)
		EnableDebugRenderMode(RND_DEBUGMODE_NOHDR);

	TRndCamera* pCamera = (TRndCamera*)TRndScene::GetSceneList(0)->m_cameraList.GetHead()->m_pData;

	TRectangle oldRect;
	pCamera->GetViewport(oldRect);
	float oldAspect = pCamera->GetAspectRatio();
	unsigned int w = m_pDefaultBackBuffer->Width();
	unsigned int h = m_pDefaultBackBuffer->Height();
	pCamera->SetAspectRatio((float)h / (float)w);

	unsigned int* singleBuffer = new unsigned int[w * h];
	unsigned int* finalBuffer = new unsigned int[w * h * multiples * multiples];


	TRndDeviceManager::BeginFrame();

	for (unsigned int j = 0; j < multiples; ++j)
	{
		for (unsigned int i = 0; i < multiples; ++i)
		{
			pCamera->SetViewport(-(int)i * w, -(int)j * h, w * multiples, h * multiples);


			BeginRendering();


			if (i != multiples - 1 || j != multiples - 1)
			{
				for (unsigned int k = 0; k < TRndScene::GetNumActiveLists(); ++k)
					TRndScene::Execute(k, false);
			}
			else
			{
				for (unsigned int k = 0; k < TRndScene::GetNumActiveLists(); ++k)
					TRndScene::Execute(k, true);
			}


			EndRendering(NULL, NULL, NULL);



			m_pDefaultBackBuffer->RawCopyToBuffer(singleBuffer);

			for (unsigned int x = 0; x < w; ++x)
			{
				for (unsigned int y = 0; y < h; ++y)

					finalBuffer[(j * h + y) * w * multiples + i * w + x] = singleBuffer[y * w + x];

			}
		}
	}


	TRndDeviceManager::EndFrame();

	pCamera->SetViewport(oldRect);
	pCamera->SetAspectRatio(oldAspect);

	ASSERT(m_pDefaultBackBuffer);
	ASSERT(m_pDefaultBackBuffer->PixelFormat()==RND_PIXELFORMAT_32BIT_INTEGER);


	bool result = SaveTGAToFile((unsigned char*)finalBuffer, w * multiples, h * multiples, name);


	delete[] singleBuffer;
	delete[] finalBuffer;



	// R36: the original restores the colour-control mode twice.
	if (cc)
		DisableDebugRenderMode(RND_DEBUGMODE_NOCOLORCONTROL);
	if (cc)
		DisableDebugRenderMode(RND_DEBUGMODE_NOCOLORCONTROL);
	if (hdr)
		DisableDebugRenderMode(RND_DEBUGMODE_NOHDR);
	return result;
}




// Returns how many bytes GetFrameBuffer() writes: 4 per pixel of the back buffer.
unsigned int TRndDisplayManager::GetFrameDataSize() // FUNCTION: SHH 0x1114db70
{
	ASSERT(m_pDefaultBackBuffer);
	ASSERT(m_pDefaultBackBuffer->PixelFormat()==RND_PIXELFORMAT_32BIT_INTEGER);
	return m_pDefaultBackBuffer->Width() * m_pDefaultBackBuffer->Height() * sizeof(unsigned int);
}







// Copies the back buffer into pData, which must have room for GetFrameDataSize() bytes.
void TRndDisplayManager::GetFrameBuffer(unsigned char* pData) // FUNCTION: SHH 0x1114dc10
{
	ASSERT(m_pDefaultBackBuffer);
	ASSERT(m_pDefaultBackBuffer->PixelFormat()==RND_PIXELFORMAT_32BIT_INTEGER);
	m_pDefaultBackBuffer->RawCopyToBuffer(reinterpret_cast<unsigned int*>(pData));
}


// Turns the use of lightmaps on or off. Loading a world sets the same switch from the world file.
void TRndDisplayManager::SetLightmappingEnabled(bool enabled) // FUNCTION: SHH 0x1114dca0
{
	s_useLightmaps = enabled;
}
// Does nothing; the display manager keeps no data per map.
void TRndDisplayManager::OnMapUnload() // FUNCTION: SHH 0x1114dcb0
{
}
