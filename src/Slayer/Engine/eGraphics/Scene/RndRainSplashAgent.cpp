#include "RndRainSplashAgent.h"
#include "../material/RndDynamicTexture.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndLight.hpp"

static unsigned int s_ReferenceCount; // GLOBAL: SHH 0x11e56154
static TRndTexture* s_pSharedDepthBuffer; // GLOBAL: SHH 0x11e56158
static TRndTexture* s_pRenderTarget; // GLOBAL: SHH 0x11e5615c
static TRndProjectorLight* s_pGridProjector; // GLOBAL: SHH 0x11e56160
















void TRndRainSplashAgent::PreAllocateTextures() // FUNCTION: SHH 0x11123e20
{
	const unsigned int width = 512;
	const unsigned int height = 512;

	s_pSharedDepthBuffer = new TRndTexture;
	s_pSharedDepthBuffer->Allocate("WeatherDepth", width, height, 0, ST_TEXTUREDIMENSION_2D,
		RND_PIXELFORMAT_32BIT_D24S8, RND_TEXTUREUSAGE_DEPTHBUFFER, 1);

	s_pRenderTarget = new TRndTexture;
	s_pRenderTarget->Allocate("WeatherColor", width, height, 0, ST_TEXTUREDIMENSION_2D,
		RND_PIXELFORMAT_32BIT_FLOAT, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);

	s_pRenderTarget->BindDepth(s_pSharedDepthBuffer);
}











TRndRainSplashAgent::TRndRainSplashAgent() // STUB: SHH 0x11123f50 // Projector setup is reconstructed. VC8 assigns different local stack slots and unwind offsets.
{
	InitLists(1, 0, 1);

	if (s_ReferenceCount == 0)
	{
		s_pGridProjector = new TRndProjectorLight(false);
		s_pGridProjector->SetFOV(1024.0f);
		s_pGridProjector->SetAspectRatio(1.0f);
		s_pGridProjector->SetLightType(RND_LIGHT_PARALLEL);
		s_pGridProjector->SetNearClip(1.0f);
		s_pGridProjector->SetFarClip(5000.0f);
		s_pGridProjector->m_transformability = RND_LIGHT_TRANFORMABILITY_TRANSLATABLE;
		s_pGridProjector->SetRenderTarget(s_pRenderTarget);
		enum { WEATHER_CLEAR_FLAGS = 0x31 }; // Name inferred from the weather depth pass.
		s_pGridProjector->SetClearFunction(WEATHER_CLEAR_FLAGS, TColor(255, 255, 255, 255), 1.0f, 0);
		s_pGridProjector->SetTextureViewport(TRectangle(0.0f, 0.0f, 1.0f, 1.0f));

	}

	++s_ReferenceCount;
}


TRndRainSplashAgent::~TRndRainSplashAgent() // FUNCTION: SHH 0x111241a0
{
	if (--s_ReferenceCount == 0)
	{
		if (s_pSharedDepthBuffer)
		{
			delete s_pSharedDepthBuffer;
			s_pSharedDepthBuffer = 0;
		}
		if (s_pRenderTarget)
		{
			delete s_pRenderTarget;
			s_pRenderTarget = 0;
		}
		delete s_pGridProjector;
		s_pGridProjector = 0;
	}
}
























bool TRndRainSplashAgent::SetupRainSplashDepthTexture(TRndSceneList* pSceneList) // FUNCTION: SHH 0x11124310
{
	return true;
}







void TRndRainSplashAgent::Execute() // STUB: SHH 0x11124320 // Camera passes and weather hint updates need reconstruction.
{
}
















































































































































// FUNCTION: SHH 0x11124c30
