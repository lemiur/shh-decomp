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

void TRndVFXCinemaFilters::LoadShaders() // STUB: SHH 0x1115bdc0 // The relocation checker rejects the inferred extent of the shader-name table.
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



void TRndVFXCinemaFilters::CalculateBloomTexturesAndCombine() // STUB: SHH 0x1115c4d0 // Bloom downsampling, blur passes, and final texture composition remain incomplete.
{




























































































}



void TRndVFXCinemaFilters::CalculateAverageLuminanceTexture() // STUB: SHH 0x1115c910 // The luminance reduction and temporal-filter passes remain incomplete.
{



















































































































}















void TRndVFXCinemaFilters::Render() // STUB: SHH 0x1115cd80 // The filter selection, shader parameter setup, and final compositing pass remain incomplete.
{






















































































































































































}
