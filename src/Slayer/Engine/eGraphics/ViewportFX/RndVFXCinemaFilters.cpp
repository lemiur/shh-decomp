#include "RndVFXCinemaFilters.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../system/rndDeviceManager.h"
#include "../system/RndDisplayManager.h"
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
static TRndVShader* s_pVShaders[1];
static TRndPShader* s_pFilterShaders[6];
static TRndPShader* s_pMainShaders[16];
static unsigned int s_referenceCount;
static TVector2 s_noiseOffsets[CINEMA_FILTER_NOISE_FRAMES];
static TRndRenderTargetGroup* s_pRenderTargetGroup;
static TRndTexture* s_pAverageLuminanceTexture;
static TRndTexture* s_pDampenedLuminanceTexture;
static TRndTexture* s_pTonemappedLuminanceTexture;
static unsigned int s_numBloomBands;
static TRndBloomBand s_bloomBands[RND_BLOOM_MAXTEXTUREBANDS];

#include "../platform_specific/dx9/RndDriver_DX9.hpp"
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

















































































































// The cinema-filter shader selection helper needs recovery.
void TRndVFXCinemaFilters::PreAllocateTextures() // FUNCTION: SHH 0x1115b830
{
	ASSERTMSG(!s_pRenderTargetGroup, "We already have a texture group!");
	unsigned int width = TRndDisplayManager::GetBackBufferRenderTarget()->Width();
	unsigned int backBufferHeight = TRndDisplayManager::GetBackBufferRenderTarget()->Height();
	TRndPixelFormat pixFormat = TRndDisplayManager::GetBackBufferRenderTarget()->m_pixelFormat;
	s_numBloomBands = 1;
	s_bloomBands[0] = TRndBloomBand(width, backBufferHeight, pixFormat);
	backBufferHeight >>= 1;
	width >>= 1;








	while (width >= 2 && backBufferHeight >= 2)
	{
		ASSERTMSG(s_numBloomBands <= RND_BLOOM_MAXTEXTUREBANDS, TErrorString("Run out of bloom bands!"));
		s_bloomBands[s_numBloomBands] = TRndBloomBand(width, backBufferHeight, pixFormat);
		width >>= 1;
		backBufferHeight >>= 1;
		++s_numBloomBands;
	}
	unsigned int lumWidth = s_bloomBands[s_numBloomBands - 1].width;
	unsigned int lumHeight = s_bloomBands[s_numBloomBands - 1].height;
	s_pDampenedLuminanceTexture = new TRndTexture;
	s_pDampenedLuminanceTexture->Allocate("Dampened Luminance Texture", lumWidth, lumHeight, 1, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_64BIT_HALF, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
	s_pRenderTargetGroup = TRndRenderTargetGroup::CreateAndOpen();
	if (s_pRenderTargetGroup)
	{
		s_pAverageLuminanceTexture = s_pRenderTargetGroup->PreAllocate("Average Luminance Texture", lumWidth, lumHeight, 1, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_64BIT_HALF, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
		s_pTonemappedLuminanceTexture = s_pRenderTargetGroup->PreAllocate("Tonemapped Luminance Texture", lumWidth, lumHeight, 1, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_64BIT_HALF, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
		for (unsigned int i = 0; i < s_numBloomBands; ++i)
		{
			TRndBloomBand* pBand = &s_bloomBands[i];
			pBand->pTexture = s_pRenderTargetGroup->PreAllocate("Band Bloom surface", pBand->width, pBand->height, 1, ST_TEXTUREDIMENSION_2D, pBand->format, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
		}
		s_pRenderTargetGroup->Close();
	}
	LoadShaders();
}





















































void TRndVFXCinemaFilters::Init() // FUNCTION: SHH 0x1115bc60
{
	if (!s_referenceCount)
	{
		Mem_PushCategory("TRndVFXCinemaFilters", MEMORYGROUP_RENDERER_SYSTEM);
		TVector2* pOffset = s_noiseOffsets;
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
	++s_referenceCount;

}

void TRndVFXCinemaFilters::LoadShaders() // FUNCTION: SHH 0x1115bdc0
{
	for (unsigned short i = 0; i < 1; ++i)
		s_pVShaders[i] = TRndShaderLib::GetVShaderByName("M_Common", s_vShaderNames[i]);
	for (unsigned short j = 0; j < 6; ++j)
		s_pFilterShaders[j] = TRndShaderLib::GetPShaderByName("BFX_CinemaFilters", s_filterShaderNames[j]);
	for (unsigned short k = 0; k < 16; ++k)
		s_pMainShaders[k] = TRndShaderLib::GetPShaderByName("BFX_CinemaFiltersMain", s_mainShaderNames[k]);

}

void TRndVFXCinemaFilters::UnloadShaders() // FUNCTION: SHH 0x1115bea0
{
	for (unsigned short i = 0; i < 1; ++i)
	{
		if (s_pVShaders[i])
		{
			TRndShaderLib::ReleaseVShader(s_pVShaders[i]);
			s_pVShaders[i] = 0;
		}
	}
	for (unsigned short j = 0; j < 6; ++j)
	{
		if (s_pFilterShaders[j])
		{
			TRndShaderLib::ReleasePShader(s_pFilterShaders[j]);
			s_pFilterShaders[j] = 0;
		}
	}
	for (unsigned short k = 0; k < 16; ++k)
	{
		if (s_pMainShaders[k])
		{
			TRndShaderLib::ReleasePShader(s_pMainShaders[k]);
			s_pMainShaders[k] = 0;
		}
	}

}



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



void TRndVFXCinemaFilters::Release() // FUNCTION: SHH 0x1115c240
{
	if (s_referenceCount)
		--s_referenceCount;
	if (!s_referenceCount)
	{
		m_pFilmGrainNoiseTexture = TResource<TRndTexture>::Null;
		if (!Mem_DataIsInGlobalHeap(s_pRenderTargetGroup))
		{
			delete s_pRenderTargetGroup;
			s_pRenderTargetGroup = 0;
		}
		for (unsigned int i = 0; i < s_numBloomBands; ++i)
		{
			TRndBloomBand* pBand = &s_bloomBands[i];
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














































void TRndVFXCinemaFilters::SetFilmGrainParams(TResource<TRndTexture>& noiseTexture, float intensity, float xScale, float yScale, float frameRate) // FUNCTION: SHH 0x1115c440
{
	m_grainIntensity = intensity;
	m_pFilmGrainNoiseTexture = noiseTexture;
	m_grainWidthScale = 1.0 / xScale;
	m_grainHeightScale = 1.0 / yScale;
	m_grainFrameTime = 1.0 / frameRate;
}



void TRndVFXCinemaFilters::CalculateBloomTexturesAndCombine() // STUB: SHH 0x1115c4d0 // all 1083 bytes equal but the frame, 0x138 vs 0x13c: one more /Ob1 reservation of a declined inline in retail (RndCameraState.hpp instead of .h gives 0x150)
{
	if (m_enableBloom)
	{
		TRndProfile::BeginGPUSample("Back buffer luminance factor calc");
		TRndDriver::SetPixelShader(s_pFilterShaders[2]);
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

		s_bloomBands[1].pTexture->SetDiscardFlag();
		TRndCameraState::SetRenderTarget(s_bloomBands[1].pTexture, true);
		TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
		TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_LINEAR);
		TRndProfile::EndGPUSample();

		unsigned int bloomBandToCalculateUpTo = m_bloomBand1ID;
		if (m_bloomBand2ID > bloomBandToCalculateUpTo)
			bloomBandToCalculateUpTo = m_bloomBand2ID;
		TRndDriver::SetPixelShader(s_pFilterShaders[1]);
		TRndProfile::BeginGPUSample("BloomBlur");
		for (int bandIdx = 1; bandIdx < bloomBandToCalculateUpTo; ++bandIdx)
		{
			TRndBloomBand& bandData = s_bloomBands[bandIdx];
			for (unsigned int i = 0; i < 8; ++i)
			{
				g_PoissonScaled[i].x = gKernelScales[bandIdx] * bandData.invWidth * g_Poisson[i].x;
				g_PoissonScaled[i].y = gKernelScales[bandIdx] * bandData.invHeight * g_Poisson[i].y;
			}
			TRndDriver::SetPixelShaderConstant(6, &g_PoissonScaled[0].x, 0, 8, 1);
			TRndDriver::SetTexture(0, bandData.pTexture);
			s_bloomBands[bandIdx + 1].pTexture->SetDiscardFlag();
			TRndCameraState::SetRenderTarget(s_bloomBands[bandIdx + 1].pTexture, true);
			TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
		}
		TRndProfile::EndGPUSample();

		TRndCameraState::SetRenderTarget(TRndFrameBuffer(TRndDisplayManager::GetBackBufferRenderTarget(), false), true);
		TRndDriver::SetPixelShader(s_pFilterShaders[4]);
		params[0] = m_bloomBand1Intensity;
		params[1] = m_bloomBand2Intensity;
		TRndDriver::SetPixelShaderConstant(3, params, 0, 1, 1);
		TRndDriver::SetTexture(0, s_bloomBands[m_bloomBand1ID].pTexture);
		TRndDriver::SetTexture(1, s_bloomBands[m_bloomBand2ID].pTexture);
		TRndProfile::BeginGPUSample("BloomCombine");
		TRndDriver::BlendEnable_Set(true);
		TRndDriver::BlendFunc_Set(D3DBLEND_ONE, D3DBLENDOP_ADD, D3DBLEND_ONE, D3DBLEND_ONE, D3DBLENDOP_ADD, D3DBLEND_ZERO);
		TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
		TRndDriver::BlendEnable_Set(false);
		TRndProfile::EndGPUSample();
	}
}






































void TRndVFXCinemaFilters::CalculateAverageLuminanceTexture() // STUB: SHH 0x1115c910 // /Ob1 budget: ours expands the first BlendEnable_Set(false) (gFirstFrame branch), retail calls it; frame 0x10c vs 0x120, the rest of the body equal
{
	unsigned int firstBandID = 3;
	TRndProfile::BeginGPUSample("Tonemap_Downsample");
	s_bloomBands[firstBandID].pTexture->CopyBuffer(s_bloomBands[0].pTexture, 0, 0);
	TRndProfile::EndGPUSample();

	TRndProfile::BeginGPUSample("Tonemap_Average");
	TRndDriver::SetPixelShader(s_pFilterShaders[0]);
	TRndDriver::DisableTexture(1);
	for (int bandIdx = firstBandID; bandIdx < s_numBloomBands - 1; ++bandIdx)
	{
		TRndBloomBand* bandData = &s_bloomBands[bandIdx];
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
			pRenderTarget = s_bloomBands[bandIdx + 1].pTexture;
		pRenderTarget->SetDiscardFlag();
		TRndCameraState::SetRenderTarget(pRenderTarget, true);
		TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
	}
	TRndProfile::EndGPUSample();

	TRndCameraState::SetRenderTarget(s_pDampenedLuminanceTexture, true);
	TRndDriver::SetPixelShader(s_pFilterShaders[3]);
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
	TRndDriver::SetPixelShader(s_pFilterShaders[5]);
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



























































void TRndVFXCinemaFilters::Render() // STUB: SHH 0x1115cd80 // The filter selection, shader parameter setup, and final compositing pass remain incomplete.
{






















































































































































































}
