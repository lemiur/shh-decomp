#include "RndRainSplashAgent.h"
#include "../material/RndDynamicTexture.h"
#include "../../../Standard/StdMem_Track.h"

// Name inferred from the weather depth target.
enum { DEPTH_SIZE = 512 };
static TRndTexture* s_pSharedDepthBuffer; // GLOBAL: SHH 0x11e56158
static TRndTexture* s_pRenderTarget; // GLOBAL: SHH 0x11e5615c

















void TRndRainSplashAgent::PreAllocateTextures() // STUB: SHH 0x11123e20 // Render-target pool descriptors and static storage referents need reconstruction.
{
	s_pSharedDepthBuffer = new TRndTexture;
	s_pSharedDepthBuffer->Allocate("WeatherDepth", DEPTH_SIZE, DEPTH_SIZE, 0, ST_TEXTUREDIMENSION_2D,
		RND_PIXELFORMAT_32BIT_D24S8, RND_TEXTUREUSAGE_DEPTHBUFFER, 1);
	s_pRenderTarget = new TRndTexture;
	s_pRenderTarget->Allocate("WeatherColor", DEPTH_SIZE, DEPTH_SIZE, 0, ST_TEXTUREDIMENSION_2D,
		RND_PIXELFORMAT_32BIT_FLOAT, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
	s_pRenderTarget->BindDepth(s_pSharedDepthBuffer);
}
















TRndRainSplashAgent::TRndRainSplashAgent() // STUB: SHH 0x11123f50 // Projector light setup and shared render target references need reconstruction.
{
	InitLists(1, 0, 1);
}




















TRndRainSplashAgent::~TRndRainSplashAgent() // STUB: SHH 0x111241a0 // Last-instance depth-map and projector ownership need reconstruction.
{
}







































bool TRndRainSplashAgent::SetupRainSplashDepthTexture(TRndSceneList* pSceneList) // FUNCTION: SHH 0x11124310
{
	return true;
}







void TRndRainSplashAgent::Execute() // STUB: SHH 0x11124320 // Camera passes and weather hint updates need reconstruction.
{
}
















































































































































// FUNCTION: SHH 0x11124c30
