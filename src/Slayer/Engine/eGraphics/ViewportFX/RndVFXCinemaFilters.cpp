#include "RenderAPI.h"
#include "RndVFXCinemaFilters.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../system/rndDeviceManager.h"
#include "System/RndDisplayManager.h"
#include "../system/RndRenderTargetGroup.h"
#include "../material/RndTexture.h"
#include "../../../Standard/StdMathVector.h"
#include "../../../Standard/StdMemory.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdAssert.h"
#include <stdlib.h>
#include <new>
enum { RND_BLOOM_MAXTEXTUREBANDS = 16 };
struct TRndBloomBand
{
	unsigned int width;
	unsigned int height;
	float invWidth;
	float invHeight;
	TRndPixelFormat format;
	TRndTexture* pTexture;
	TRndBloomBand() {}
	TRndBloomBand(unsigned int w, unsigned int h, TRndPixelFormat f)
	{
		width = w;
		height = h;
		invWidth = static_cast<float>(1.0 / static_cast<float>(static_cast<int>(w)));
		invHeight = static_cast<float>(1.0 / static_cast<float>(static_cast<int>(h)));
		format = f;
		pTexture = 0;
	}
};
#include "System/RndCameraState.hpp"
static const unsigned int CINEMA_FILTER_NOISE_FRAMES = 64;
static const char* s_vShaderNames[] = { "VS_Thru" };
static const char* s_filterShaderNames[] =
{
	"PS_Blur4Tap", "PS_Blur8Tap", "PS_CalcLumFactors",
	"PS_Tonemap_Dampen", "PS_Combine", "PS_Tonemap_Scale"
};
static const char* s_mainShaderNames[] =
{
	"PS_Main0000", "PS_Main0001", "PS_Main0010", "PS_Main0011",
	"PS_Main0100", "PS_Main0101", "PS_Main0110", "PS_Main0111",
	"PS_Main1000", "PS_Main1001", "PS_Main1010", "PS_Main1011",
	"PS_Main1100", "PS_Main1101", "PS_Main1110", "PS_Main1111"
};
static TRndVShader* gpVShader[1];
static TRndPShader* gpCinemaFilterPShaders[16] = { 0 };
static TRndPShader* gpPShader[6] = { 0 };
static unsigned int gRefCounter = 0;
static TRndTexture* s_pAverageLuminanceTexture = 0;
static TRndTexture* s_pDampenedLuminanceTexture = 0;
static TRndTexture* s_pTonemappedLuminanceTexture = 0;
static TRndRenderTargetGroup* s_pRenderTargetGroup = 0;
static unsigned int s_numBloomBands;
static TRndBloomBand s_bandData[RND_BLOOM_MAXTEXTUREBANDS];
static TVector2 s_filmGrainOffset[CINEMA_FILTER_NOISE_FRAMES];
#include "RndDriver_DX9.hpp"
#include "../platform_specific/dx9/RndProfile_DX9.hpp"
#include "../system/RndCameraState.h"
#include "RndVFXManager.h"
static bool gFirstFrame = true;
static float gKernelScales[10] = { 2.0f, 3.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 8.0f, 8.0f };
static const TVector2 g_Poisson[8] =
{
	TVector2(0.0f, 0.0f), TVector2(0.527837f, -0.085868f), TVector2(-0.040088f, 0.536087f), TVector2(-0.670445f, -0.179949f),
	TVector2(-0.419418f, -0.616039f), TVector2(0.440453f, -0.639399f), TVector2(-0.757088f, 0.349334f), TVector2(0.574619f, 0.685879f)
};
static TVector4 g_PoissonScaled[8];
#include "../material/RndMaterial.hpp"
#include "../../../Standard/StdMathHomogeneousMatrix.h"

























































































enum { RND_NUM_CINEMA_FILTER_PSHADER_CASES = 16 };
// Picks the PS_Main permutation for the enabled filters; s_mainShaderNames spell the bits in this order.
static TRndPShader* GetFinalCombineShader(bool toneMap, bool colorTint, bool brightnessContrast, bool filmGrain) // FUNCTION: SHH 0x1115d590 static GetFinalCombineShader
{
	const unsigned int toneMapBit = 8;
	const unsigned int colorTintBit = 4;
	const unsigned int contrastBit = 2;
	const unsigned int filmGrainBit = 1;
	unsigned int index = 0;
	if (toneMap)
		index |= toneMapBit;
	if (colorTint)
		index |= colorTintBit;
	if (brightnessContrast)
		index |= contrastBit;
	if (filmGrain)
		index |= filmGrainBit;
	ASSERT(index < RND_NUM_CINEMA_FILTER_PSHADER_CASES);
	return gpCinemaFilterPShaders[index];
}



// The cinema-filter shader selection helper needs recovery.
void TRndVFXCinemaFilters::PreAllocateTextures() // FUNCTION: SHH 0x1115b830
{
	ASSERTMSG(!s_pRenderTargetGroup, "We already have a texture group!");
	unsigned int width = TRndDisplayManager::GetBackBufferRenderTarget()->Width();
	unsigned int backBufferHeight = TRndDisplayManager::GetBackBufferRenderTarget()->Height();
	TRndPixelFormat pixFormat = TRndDisplayManager::GetBackBufferRenderTarget()->m_pixelFormat;
	s_numBloomBands = 1;
	s_bandData[0] = TRndBloomBand(width, backBufferHeight, pixFormat);
	backBufferHeight >>= 1;
	width >>= 1;








	while (width >= 2 && backBufferHeight >= 2)
	{
		ASSERTMSG(s_numBloomBands <= RND_BLOOM_MAXTEXTUREBANDS, TErrorString("Run out of bloom bands!"));
		s_bandData[s_numBloomBands] = TRndBloomBand(width, backBufferHeight, pixFormat);
		width >>= 1;
		backBufferHeight >>= 1;
		++s_numBloomBands;
	}
	unsigned int lumWidth = s_bandData[s_numBloomBands - 1].width;
	unsigned int lumHeight = s_bandData[s_numBloomBands - 1].height;
	s_pDampenedLuminanceTexture = new TRndTexture;
	s_pDampenedLuminanceTexture->Allocate("Dampened Luminance Texture", lumWidth, lumHeight, 1, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_64BIT_HALF, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
	s_pRenderTargetGroup = TRndRenderTargetGroup::CreateAndOpen();
	if (s_pRenderTargetGroup)
	{
		s_pAverageLuminanceTexture = s_pRenderTargetGroup->PreAllocate("Average Luminance Texture", lumWidth, lumHeight, 1, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_64BIT_HALF, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
		s_pTonemappedLuminanceTexture = s_pRenderTargetGroup->PreAllocate("Tonemapped Luminance Texture", lumWidth, lumHeight, 1, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_64BIT_HALF, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
		for (unsigned int i = 0; i < s_numBloomBands; ++i)
		{
			TRndBloomBand* pBand = &s_bandData[i];
			pBand->pTexture = s_pRenderTargetGroup->PreAllocate("Band Bloom surface", pBand->width, pBand->height, 1, ST_TEXTUREDIMENSION_2D, pBand->format, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
		}
		s_pRenderTargetGroup->Close();
	}
	LoadShaders();
}



















































// Counts a user of the cinema filters. The first one also shuffles the 64 texture offsets that make the film
// grain jump around from frame to frame.
void TRndVFXCinemaFilters::Init() // FUNCTION: SHH 0x1115bc60
{
	if (!gRefCounter)
	{
		Mem_PushCategory("TRndVFXCinemaFilters", MEMORYGROUP_RENDERER_SYSTEM);
		TVector2* pOffset = s_filmGrainOffset;
		for (int i = 0; i < CINEMA_FILTER_NOISE_FRAMES; ++i)
		{
			pOffset[i].x = float(i) / CINEMA_FILTER_NOISE_FRAMES;
			pOffset[i].y = float(i) / CINEMA_FILTER_NOISE_FRAMES;
		}
		for (int i = 0; i < CINEMA_FILTER_NOISE_FRAMES; ++i)
		{
			int swapIndexU = ((unsigned int)(rand() & RAND_MAX) * CINEMA_FILTER_NOISE_FRAMES) / (RAND_MAX + 1);
			int swapIndexV = ((unsigned int)(rand() & RAND_MAX) * CINEMA_FILTER_NOISE_FRAMES) / (RAND_MAX + 1);
			float swapValU = pOffset[swapIndexU].x;
			float swapValV = pOffset[swapIndexV].y;
			pOffset[swapIndexU].x = pOffset[i].x;
			pOffset[i].x = swapValU;
			pOffset[swapIndexV].y = pOffset[i].y;
			pOffset[i].y = swapValV;
		}
		Mem_PopCategory("TRndVFXCinemaFilters");
	}
	++gRefCounter;

}
// Looks up the shaders for blur, bloom and tone mapping, and the 16 variants of the final combine shader.
void TRndVFXCinemaFilters::LoadShaders() // FUNCTION: SHH 0x1115bdc0
{
	for (unsigned short i = 0; i < 1; ++i)
		gpVShader[i] = TRndShaderLib::GetVShaderByName("M_Common", s_vShaderNames[i]);
	for (unsigned short j = 0; j < 6; ++j)
		gpPShader[j] = TRndShaderLib::GetPShaderByName("BFX_CinemaFilters", s_filterShaderNames[j]);
	for (unsigned short k = 0; k < 16; ++k)
		gpCinemaFilterPShaders[k] = TRndShaderLib::GetPShaderByName("BFX_CinemaFiltersMain", s_mainShaderNames[k]);

}
// Releases all cinema filter shaders; it is safe to call this when they are not loaded.
void TRndVFXCinemaFilters::UnloadShaders() // FUNCTION: SHH 0x1115bea0
{
	for (unsigned short i = 0; i < 1; ++i)
	{
		if (gpVShader[i])
		{
			TRndShaderLib::ReleaseVShader(gpVShader[i]);
			gpVShader[i] = 0;
		}
	}
	for (unsigned short j = 0; j < 6; ++j)
	{
		if (gpPShader[j])
		{
			TRndShaderLib::ReleasePShader(gpPShader[j]);
			gpPShader[j] = 0;
		}
	}
	for (unsigned short k = 0; k < 16; ++k)
	{
		if (gpCinemaFilterPShaders[k])
		{
			TRndShaderLib::ReleasePShader(gpCinemaFilterPShaders[k]);
			gpCinemaFilterPShaders[k] = 0;
		}
	}

}

// Starts with every filter off and with default settings, such as bloom from bands 4 and 5 and film grain that
// changes 24 times per second.
TRndVFXCinemaFilters::TRndVFXCinemaFilters() // FUNCTION: SHH 0x1115bfa0
{
	m_type = RND_VFX_CINEMAFILTERS;
	m_bIsEnabled = false;
	m_enableTint = false;
	m_tintColor.r = 0.5f;
	m_tintColor.g = 0.5f;
	m_tintColor.b = 0.5f;
	m_tintAmount = 0.0f;
	m_enableBrightness = false;
	m_brightness = 0.0f;
	m_contrast = 1.0f;
	m_enableToneMap = false;
	m_toneMappingDarkThreshold = 0.3f;
	m_toneMappingBrightThreshold = 0.7f;
	m_toneMappingDarkThresholdClamp = 4.0f;
	m_toneMappingBrightThresholdClamp = 0.25f;
	m_toneMappingDampeningFactor = 0.02f;
	m_enableBloom = false;
	m_bloomBand1ID = 4;
	m_bloomBand1Intensity = 0.4f;
	m_bloomBand2ID = 5;
	m_bloomBand2Intensity = 0.3f;
	m_bloomLuminanceThreshold = 1.2f;
	m_enableDepthOfField = false;
	m_DOFNearPlane = 1.0f;
	m_DOFFarPlane = 100.0f;
	m_enableGrain = false;
	m_pFilmGrainNoiseTextureName[0] = 0;
	m_pFilmGrainNoiseTexture.m_pResBase = TResource<TRndTexture>().GetResourceBase();
	m_grainIntensity = 0.0f;
	m_grainWidthScale = 1.0f;
	m_grainHeightScale = 1.0f;
	m_grainTimer = 0.0f;
	m_grainFrameTime = 1.0f / 24.0f;
	m_filmGrainPass = 0;

}

// Moves the film grain on to the next of its 64 offsets when the current grain frame has been shown long
// enough.
void TRndVFXCinemaFilters::PreRenderUpdateState() // FUNCTION: SHH 0x1115c1b0
{
	m_grainTimer += TRndDeviceManager::GetTimeDeltaSecs();
	if (m_grainTimer > m_grainFrameTime)
	{
		m_grainTimer = 0.0f;
		++m_filmGrainPass;
		if (m_filmGrainPass >= CINEMA_FILTER_NOISE_FRAMES)
			m_filmGrainPass = 0;
	}

}

// Gives up one use of the cinema filters. The last user drops the noise texture. The render targets stay: they
// were created at start-up, so they live in the global heap and are not freed here.
void TRndVFXCinemaFilters::Release() // FUNCTION: SHH 0x1115c240
{
	if (gRefCounter)
		--gRefCounter;
	if (!gRefCounter)
	{
		m_pFilmGrainNoiseTexture = TResource<TRndTexture>::Null;
		if (!Mem_DataIsInGlobalHeap(s_pRenderTargetGroup))
		{
			delete s_pRenderTargetGroup;
			s_pRenderTargetGroup = 0;
		}
		for (unsigned int i = 0; i < s_numBloomBands; ++i)
		{
			TRndBloomBand* pBand = &s_bandData[i];
			if (pBand->pTexture && !Mem_DataIsInGlobalHeap(pBand->pTexture))
			{
				pBand->pTexture->Deallocate();
				delete pBand->pTexture;
				pBand->pTexture = 0;
			}
		}
		if (s_pAverageLuminanceTexture && !Mem_DataIsInGlobalHeap(s_pAverageLuminanceTexture))
		{
			s_pAverageLuminanceTexture->Deallocate();
			delete s_pAverageLuminanceTexture;
			s_pAverageLuminanceTexture = 0;
		}
		if (s_pDampenedLuminanceTexture && !Mem_DataIsInGlobalHeap(s_pDampenedLuminanceTexture))
		{
			s_pDampenedLuminanceTexture->Deallocate();
			delete s_pDampenedLuminanceTexture;
			s_pDampenedLuminanceTexture = 0;
		}
	}
}












































// Sets the noise texture and strength of the film grain. Larger scales make the grain coarser, and frameRate is
// how often per second it changes; none of these three may be 0.
void TRndVFXCinemaFilters::SetFilmGrainParams(TResource<TRndTexture>& noiseTexture, float intensity, float xScale, float yScale, float frameRate) // FUNCTION: SHH 0x1115c440
{
	m_grainIntensity = intensity;
	m_pFilmGrainNoiseTexture = noiseTexture;
	m_grainWidthScale = 1.0 / xScale;
	m_grainHeightScale = 1.0 / yScale;
	m_grainFrameTime = 1.0 / frameRate;
}

// Adds bloom to the back buffer: extracts the bright parts of the image, blurs them down through smaller and
// smaller textures, and adds the two chosen sizes back on top.
void TRndVFXCinemaFilters::CalculateBloomTexturesAndCombine() // FUNCTION: SHH 0x1115c4d0
{
	if (m_enableBloom)
	{
		TRndProfile::BeginGPUSample("Back buffer luminance factor calc");
		TRndDriver::SetPixelShader(gpPShader[2]);
		float params[4];
		if (!TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOHDR))
			params[0] = m_bloomLuminanceThreshold;
		else
			params[0] = 1000.0f;
		TRndDriver::SetPixelShaderConstant(2, params, 0, 1, 1);
		TRndDriver::SetTexture(0, TRndDisplayManager::GetBackBufferRenderTarget());
		TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_POINT);
		TRndDriver::DisableTexture(1);

		s_bandData[1].pTexture->SetDiscardFlag();
		TRndCameraState::SetRenderTarget(s_bandData[1].pTexture, true);
		TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
		TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_LINEAR);
		TRndProfile::EndGPUSample();

		unsigned int bloomBandToCalculateUpTo = m_bloomBand1ID;
		if (m_bloomBand2ID > bloomBandToCalculateUpTo)
			bloomBandToCalculateUpTo = m_bloomBand2ID;
		TRndDriver::SetPixelShader(gpPShader[1]);
		TRndProfile::BeginGPUSample("BloomBlur");
		for (int bandIdx = 1; bandIdx < bloomBandToCalculateUpTo; ++bandIdx)
		{
			TRndBloomBand& bandData = s_bandData[bandIdx];
			for (unsigned int i = 0; i < 8; ++i)
			{
				g_PoissonScaled[i].x = gKernelScales[bandIdx] * bandData.invWidth * g_Poisson[i].x;
				g_PoissonScaled[i].y = gKernelScales[bandIdx] * bandData.invHeight * g_Poisson[i].y;
			}
			TRndDriver::SetPixelShaderConstant(6, &g_PoissonScaled[0].x, 0, 8, 1);
			TRndDriver::SetTexture(0, bandData.pTexture);
			s_bandData[bandIdx + 1].pTexture->SetDiscardFlag();
			TRndCameraState::SetRenderTarget(s_bandData[bandIdx + 1].pTexture, true);
			TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
		}
		TRndProfile::EndGPUSample();

		TRndCameraState::SetRenderTarget(TRndFrameBuffer(TRndDisplayManager::GetBackBufferRenderTarget(), false), true);
		TRndDriver::SetPixelShader(gpPShader[4]);
		params[0] = m_bloomBand1Intensity;
		params[1] = m_bloomBand2Intensity;
		TRndDriver::SetPixelShaderConstant(3, params, 0, 1, 1);
		TRndDriver::SetTexture(0, s_bandData[m_bloomBand1ID].pTexture);
		TRndDriver::SetTexture(1, s_bandData[m_bloomBand2ID].pTexture);
		TRndProfile::BeginGPUSample("BloomCombine");
		TRndDriver::BlendEnable_Set(true);
		TRndDriver::BlendFunc_Set(D3DBLEND_ONE, D3DBLENDOP_ADD, D3DBLEND_ONE, D3DBLEND_ONE, D3DBLENDOP_ADD, D3DBLEND_ZERO);
		TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
		TRndDriver::BlendEnable_Set(false);
		TRndProfile::EndGPUSample();
	}
}



































// Measures how bright the image is, for tone mapping: averages it down to a tiny texture, blends that slowly
// with the previous frames so that brightness adapts over time, and turns the result into the tone mapping
// scale.
void TRndVFXCinemaFilters::CalculateAverageLuminanceTexture() // FUNCTION: SHH 0x1115c910
{
	unsigned int firstBandID = 3;
	TRndProfile::BeginGPUSample("Tonemap_Downsample");
	s_bandData[firstBandID].pTexture->CopyBuffer(s_bandData[0].pTexture, 0, 0);
	TRndProfile::EndGPUSample();

	TRndProfile::BeginGPUSample("Tonemap_Average");
	TRndDriver::SetPixelShader(gpPShader[0]);
	TRndDriver::DisableTexture(1);
	for (int bandIdx = firstBandID; bandIdx < s_numBloomBands - 1; ++bandIdx)
	{
		TRndBloomBand* bandData = &s_bandData[bandIdx];
		TRndDriver::SetTexture(0, bandData->pTexture);
		for (unsigned int i = 0; i < 8; ++i)
		{
			g_PoissonScaled[i].x = gKernelScales[bandIdx] * bandData->invWidth * g_Poisson[i].x;
			g_PoissonScaled[i].y = gKernelScales[bandIdx] * bandData->invHeight * g_Poisson[i].y;
		}
		TRndDriver::SetPixelShaderConstant(6, &g_PoissonScaled[0].x, 0, 8, 1);
		TRndTexture* pRenderTarget;
		if (bandIdx + 1 == s_numBloomBands - 1)
			pRenderTarget = s_pAverageLuminanceTexture;
		else
			pRenderTarget = s_bandData[bandIdx + 1].pTexture;
		pRenderTarget->SetDiscardFlag();
		TRndCameraState::SetRenderTarget(pRenderTarget, true);
		TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
	}
	TRndProfile::EndGPUSample();

	TRndCameraState::SetRenderTarget(s_pDampenedLuminanceTexture, true);
	TRndDriver::SetPixelShader(gpPShader[3]);
	TRndDriver::AlphaTestEnable_Set(false);
	if (gFirstFrame)
	{
		TRndDriver::BlendEnable_Set(false);
		gFirstFrame = false;
	}
	else
	{
		TRndDriver::BlendEnable_Set(true);
		TRndDriver::BlendFunc_Set(D3DBLEND_SRCALPHA, D3DBLENDOP_ADD, D3DBLEND_INVSRCALPHA, D3DBLEND_ONE, D3DBLENDOP_ADD, D3DBLEND_ZERO);
	}
	TRndProfile::BeginGPUSample("Tonemap_DampenAndCompute");
	TRndDriver::SetTexture(0, s_pAverageLuminanceTexture);
	TRndDriver::DisableTexture(1);
	float params[4];
	params[0] = m_toneMappingDampeningFactor;
	TRndDriver::SetPixelShaderConstant(5, params, 0, 1, 1);
	TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
	TRndDriver::BlendEnable_Set(false);

	TRndCameraState::SetRenderTarget(s_pTonemappedLuminanceTexture, true);
	TRndDriver::SetPixelShader(gpPShader[5]);
	TRndDriver::SetTexture(0, s_pDampenedLuminanceTexture);
	if (!TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOHDR))
	{
		params[0] = m_toneMappingDarkThreshold;
		params[1] = m_toneMappingBrightThreshold;
		params[2] = m_toneMappingDarkThresholdClamp;
		params[3] = m_toneMappingBrightThresholdClamp;
	}
	else
	{
		params[0] = 0.0f;
		params[1] = 100.0f;
		params[2] = 1.0f;
		params[3] = 1.0f;
	}
	TRndDriver::SetPixelShaderConstant(4, params, 0, 1, 1);
	TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
	TRndProfile::EndGPUSample();
}
























































// Applies the enabled filters to the finished image: first bloom, then tone mapping, tint, brightness and
// contrast, and film grain in a single pass. Runs at most once per frame, and not at all when the debug modes
// switch off both HDR and color control.
void TRndVFXCinemaFilters::Render() // FUNCTION: SHH 0x1115cd80
{
	float params[4];
	if (s_bRefreshAll)
		gFirstFrame = true;

	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOHDR) && TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOCOLORCONTROL))
		return;

	if (m_bRenderedThisFrame == false)
	{
		s_pRenderTargetGroup->Enable();
		TRndCameraState::PushCurrent(NULL);
		TRndCameraState::BeginContext(0, false);
		TRndCameraState::SetWorldMtx(NULL);
		TRndCameraState::SetCameraMtx(TMatrix4::IDENTITY);
		TRndCameraState::SetProjectionMtx(TMatrix4x4::IDENTITY);

		TRndDriver::AlphaTestEnable_Set(false);
		TRndDriver::BlendEnable_Set(false);
		TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);
		TRndDriver::CullMode_Set(D3DCULL_NONE);
		TRndDriver::DepthTest_Set(false, false);
		TRndDriver::ColorWrite_Set(0, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA);

		TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(0, RND_SMP_MIPFILTER, D3DTEXF_NONE);

		TRndDriver::SetSamplerState(1, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(1, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(1, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(1, RND_SMP_MINFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(1, RND_SMP_MIPFILTER, D3DTEXF_NONE);

		TRndDriver::SetSamplerState(2, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(2, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(2, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(2, RND_SMP_MINFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(2, RND_SMP_MIPFILTER, D3DTEXF_NONE);

		if (m_enableBloom)
		{
			CalculateBloomTexturesAndCombine();
		}

		// Keep a copy of the scene; the final combine reads it while writing the back buffer.
		s_bandData[0].pTexture->CopyBuffer(TRndDisplayManager::m_pBackBufferRenderTarget, NULL, NULL);

		if (m_enableToneMap)
		{
			CalculateAverageLuminanceTexture();
		}

		TRndProfile::BeginGPUSample("Back buffer tonemap calibration");
		TRndCameraState::SetRenderTarget(TRndFrameBuffer(TRndDisplayManager::GetBackBufferRenderTarget(), false), true);

		TRndPShader* pFinalCombineShader = GetFinalCombineShader(m_enableToneMap, m_enableTint, m_enableBrightness, m_enableGrain);
		TRndDriver::SetPixelShader(pFinalCombineShader);

		if (!TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOCOLORCONTROL) && m_enableBrightness && !m_enableTint)
		{
			params[0] = 0.0f;
			params[1] = m_brightness;
			params[2] = m_contrast;
		}
		else
		{
			params[0] = 0.0f;
			params[1] = 0.0f;
			params[2] = 1.0f;
		}
		TRndDriver::SetPixelShaderConstant(0, params, 0, 1, 1);

		if (!TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOCOLORCONTROL) && m_enableTint)
		{
			params[0] = m_tintAmount;
			if (m_enableBrightness)
			{
				params[1] = m_brightness;
				params[2] = m_contrast;
			}
			else
			{
				params[1] = 0.0f;
				params[2] = 1.0f;
			}
			TRndDriver::SetPixelShaderConstant(0, params, 0, 1, 1);

			params[0] = m_tintColor.r;
			params[1] = m_tintColor.g;
			params[2] = m_tintColor.b;
			TRndDriver::SetPixelShaderConstant(1, params, 0, 1, 1);
		}

		TRndDriver::SetTexture(0, s_bandData[0].pTexture);
		TRndDriver::SetTexture(1, s_pTonemappedLuminanceTexture);
		{
			TResource<TRndTexture> pUseGrainTexture;
			float useGrainIntensity = m_grainIntensity;
			if (m_grainIntensity != 0.0 && m_pFilmGrainNoiseTexture.IsPtrValid())
				pUseGrainTexture = m_pFilmGrainNoiseTexture;
			else
			{
				pUseGrainTexture = TRndDisplayManager::m_pBlackTexture;
				useGrainIntensity = 0.0f;
			}
			TRndDriver::SetTexture(2, pUseGrainTexture.GetPtr());
			TRndDriver::SetSamplerState(2, RND_SMP_ADDRESSU, D3DTADDRESS_WRAP);
			TRndDriver::SetSamplerState(2, RND_SMP_ADDRESSV, D3DTADDRESS_WRAP);
			TRndDriver::SetSamplerState(2, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
			TRndDriver::SetSamplerState(2, RND_SMP_MINFILTER, D3DTEXF_LINEAR);
			TRndDriver::SetSamplerState(2, RND_SMP_MIPFILTER, D3DTEXF_NONE);

			params[0] = m_grainWidthScale / (float)pUseGrainTexture->Width();
			params[1] = m_grainHeightScale / (float)pUseGrainTexture->Height();
			params[2] = useGrainIntensity;
			TRndDriver::SetPixelShaderConstant(14, params, 0, 1, 1);

			params[0] = s_filmGrainOffset[m_filmGrainPass].x;
			params[1] = s_filmGrainOffset[m_filmGrainPass].y;
			params[2] = 1.0f / (float)(TRndDisplayManager::GetBackBufferRenderTarget()->Width() - 1);
			params[3] = 1.0f / (float)(TRndDisplayManager::GetBackBufferRenderTarget()->Height() - 1);
			TRndDriver::SetPixelShaderConstant(15, params, 0, 1, 1);
		}

		TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
		TRndProfile::EndGPUSample();
		TRndCameraState::EndContext();
		TRndCameraState::PopCurrent();
		s_pRenderTargetGroup->Disable();
	}
	m_bRenderedThisFrame = true;

















































}
