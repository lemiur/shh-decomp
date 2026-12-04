#include "RndReflectionAgent.h"
#include "RndCamera.hpp"
#include "RndScene.h"
#include "../../../Standard/StdSimple.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "rndWorld.h"
enum { MAX_REFLECTION_TEXTURES = 4 };
static bool gReflectionTextureProcessed[MAX_REFLECTION_TEXTURES]; // GLOBAL: SHH 0x11e56190
// Array names inferred from the camera and render-target assignments.
static TRndCamera* gReflectionCameras[MAX_REFLECTION_TEXTURES]; // GLOBAL: SHH 0x11e56194
static TRndTexture* gReflectionTextures[MAX_REFLECTION_TEXTURES]; // GLOBAL: SHH 0x11e561a4
static unsigned int gNumUsedReflectionTextures; // GLOBAL: SHH 0x11e561b8
static unsigned int s_refCounter; // GLOBAL: SHH 0x11e561b4
static TRndPShader* gpPShaderBlur; // GLOBAL: SHH 0x11e561c8
static TRndPShader* gpPShaderCopy; // GLOBAL: SHH 0x11e561cc


























void TRndReflectionAgent::PreAllocateTextures() // STUB: SHH 0x11124c70 // Reflection targets, mip pools and texture allocation need reconstruction.
{
}
























































































TRndReflectionAgent::TRndReflectionAgent() // FUNCTION: SHH 0x11125020
{
	InitLists(1, 0, 1);
	++s_refCounter;
}




void TRndReflectionAgent::LoadShaders() // FUNCTION: SHH 0x11125090
{
	gpPShaderBlur = TRndShaderLib::GetPShaderByName("BFX_CinemaFilters", "PS_Blur8Tap");
	gpPShaderCopy = TRndShaderLib::GetPShaderByName("M_Common", "PS_CopyCol");
}






void TRndReflectionAgent::UnloadShaders() // FUNCTION: SHH 0x111250d0
{
	TRndShaderLib::ReleasePShader(gpPShaderBlur);
	gpPShaderBlur = 0;
	TRndShaderLib::ReleasePShader(gpPShaderCopy);
	gpPShaderCopy = 0;
}






TRndReflectionAgent::~TRndReflectionAgent() // STUB: SHH 0x11125110 // Last-instance reflection target and mip-chain cleanup needs reconstruction.
{
	--s_refCounter;
}


























void TRndReflectionAgent::BeginFrame() // FUNCTION: SHH 0x111252c0
{
}









TRndTexture* GetReflectionTexture(TRndCamera* pCamera) // STUB: SHH 0x111252d0 // The reflection pool arrays and engine warning call need their declarations.
{
	if (gNumUsedReflectionTextures < MAX_REFLECTION_TEXTURES)
	{
		TRndTexture* pTexture = gReflectionTextures[gNumUsedReflectionTextures];
		gReflectionTextureProcessed[gNumUsedReflectionTextures] = false;
		gReflectionCameras[gNumUsedReflectionTextures] = pCamera;
		++gNumUsedReflectionTextures;
		return pTexture;
	}
	Warning(WARNING_Programming, "Run out of reflection textures");
	return 0;
}













TRndCameraCache* TRndReflectionAgent::InsertReflectionCameras(TRndCameraCache* pCameraCache, TRndReflectionPlaneSectorInfo** ppReflectionPlaneSectorInfo) // STUB: SHH 0x111253a0 // PC reflected camera construction and sector traversal need reconstruction.
{
	return pCameraCache;
}

































































































































































































































void TRndReflectionAgent::CleanupData(TRndCameraCache* pCameraCache, TRndReflectionPlaneSectorInfo** ppReflectionPlaneSectorInfo) // STUB: SHH 0x11126460 // Camera cache and reflection sector info ownership need reconstruction.
{
	TRndCameraCache* pCameraCacheRunner = pCameraCache;
	while (pCameraCacheRunner)
	{
		if (pCameraCacheRunner->m_pCamera->IsReflection())
		{
			delete pCameraCacheRunner->m_pCamera;
			pCameraCacheRunner->m_pCamera = 0;
		}
		pCameraCacheRunner = pCameraCacheRunner->m_pNext;
	}
	if (*ppReflectionPlaneSectorInfo)
	{
		delete[] *ppReflectionPlaneSectorInfo;
		*ppReflectionPlaneSectorInfo = 0;
	}
}

































void TRndReflectionAgent::Execute() // STUB: SHH 0x11126520 // Texture resolve and reflection-pass state need reconstruction.
{
}



















































































































void TRndRenderable::PatchReflectionPlanePointer() // FUNCTION: SHH 0x11126a30 // The resource and replacement-name predicates leave a different stack frame.
{
	if (!TRndWorld::GetWorld().IsPtrValid())
		return;

	if (!m_replacementReflectionPlaneName.IsEmpty())
	{
		m_pReflectionPlane = 0;
		SetReflectionPlane(TRndWorld::GetWorld()->GetReflectionPlane(m_replacementReflectionPlaneName));
	}
}

// FUNCTION: SHH 0x11127270

// STUB: SHH 0x111272b0 // Hull initialization needs the engine-tools lane's allocation template.

// STUB: SHH 0x11127320 // Near and far clipping need the PC camera base layout.


// STUB: SHH 0x111273f0 // The compiler-generated array deleting destructor reserves a different stack frame.

// STUB: SHH 0x11127480 // Reflection sector info needs its complete owning declaration.

// STUB: SHH 0x111274b0 // The existing framebuffer default constructor needs a natural use in the reflection pass.

// STUB: SHH 0x11127580 // The existing camera projection coefficient helper needs a natural call in the reflection pass.
