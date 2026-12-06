#include "RndReflectionAgent.h"
#include "RndCamera.hpp"
#include "RndScene.h"
#include "../../../Standard/StdSimple.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../material/RndTexture.h"
#include "rndWorld.h"
#include "../system/RndDisplayManager.h"
#include "../system/RndCameraState.hpp"
#include "../ViewportFX/RndVFXManager.h"
#include "../platform_specific/dx9/RndProfile_DX9.hpp"
#include "../../../Standard/StdMem_Track.h"
enum { MAX_REFLECTION_TEXTURES = 4 };
static bool gReflectionTextureProcessed[MAX_REFLECTION_TEXTURES]; // GLOBAL: SHH 0x11e56190
// Array names inferred from the camera and render-target assignments.
static TRndCamera* gReflectionCameras[MAX_REFLECTION_TEXTURES]; // GLOBAL: SHH 0x11e56194
static TRndTexture* gReflectionTextures[MAX_REFLECTION_TEXTURES]; // GLOBAL: SHH 0x11e561a4
static unsigned int gNumUsedReflectionTextures; // GLOBAL: SHH 0x11e561b8
static unsigned int s_refCounter; // GLOBAL: SHH 0x11e561b4
static TRndTexture* gReflectionDepthTarget; // GLOBAL: SHH 0x11e561bc
static TRndTexture* gReflectionBlurTarget; // GLOBAL: SHH 0x11e561c0
static TRndTexture** gReflectionMipTargets; // GLOBAL: SHH 0x11e561c4
static unsigned int gNumReflectionMipLevels = 4; // GLOBAL: SHH 0x11901004
static TRndPShader* gpPShaderBlur; // GLOBAL: SHH 0x11e561c8
static TRndPShader* gpPShaderCopy; // GLOBAL: SHH 0x11e561cc
static TVector2 s_poissonTaps[8]; // GLOBAL: SHH 0x11e561d8


























void TRndReflectionAgent::PreAllocateTextures() // FUNCTION: SHH 0x11124c70
{
	unsigned int width = TRndDisplayManager::GetBackBufferRenderTarget()->Width();
	unsigned int height = TRndDisplayManager::GetBackBufferRenderTarget()->Height();
	TRndPixelFormat pixFormat = TRndDisplayManager::GetBackBufferRenderTarget()->m_pixelFormat;

	unsigned int maxAllowableMip = 4;
	unsigned int mipWidth = width;
	unsigned int mipHeight = height;
	for (unsigned int i = 1; i <= 4; ++i)
	{
		mipWidth >>= 1;
		mipHeight >>= 1;
		if ((mipWidth % 4) != 0 || mipWidth < 64)
		{
			maxAllowableMip = i - 1;
			break;
		}
		if ((mipHeight % 4) != 0 || mipHeight < 64)
		{
			maxAllowableMip = i - 1;
			break;
		}
	}
	gNumReflectionMipLevels = maxAllowableMip + 1;

	gReflectionDepthTarget = new TRndTexture;
	gReflectionDepthTarget->Allocate("Reflection depth", (unsigned short)(width >> 1), (unsigned short)(height >> 1), 0,
		ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_D24S8, RND_TEXTUREUSAGE_DEPTHBUFFER | RND_TEXTUREUSAGE_TEXTURE, 1);

	for (unsigned int i = 0; i < MAX_REFLECTION_TEXTURES; ++i)
	{
		gReflectionTextures[i] = new TRndTexture;
		gReflectionTextures[i]->Allocate("Reflection texture", (unsigned short)(width >> 1), (unsigned short)(height >> 1), 0,
			ST_TEXTUREDIMENSION_2D, pixFormat, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, (unsigned short)gNumReflectionMipLevels);
		gReflectionTextureProcessed[i] = true;
	}

	gReflectionBlurTarget = new TRndTexture;
	gReflectionBlurTarget->Allocate("Scratch Reflection texture", (unsigned short)(width >> 1), (unsigned short)(height >> 1), 0,
		ST_TEXTUREDIMENSION_2D, pixFormat, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
	gReflectionBlurTarget->BindDepth(gReflectionDepthTarget);

	gReflectionMipTargets = new TRndTexture*[gNumReflectionMipLevels];
	for (unsigned int i = 0; i < gNumReflectionMipLevels; ++i)
	{
		gReflectionMipTargets[i] = new TRndTexture;
		unsigned int dimx = width / (2 << i);
		unsigned int dimy = height / (2 << i);
		gReflectionMipTargets[i]->Allocate("Scratch Reflection texture MIP", (unsigned short)dimx, (unsigned short)dimy, 0,
			ST_TEXTUREDIMENSION_2D, pixFormat, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
	}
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






TRndReflectionAgent::~TRndReflectionAgent() // FUNCTION: SHH 0x11125110
{
	if (--s_refCounter == 0)
	{
		for (unsigned int i = 0; i < MAX_REFLECTION_TEXTURES; ++i)
		{
			delete gReflectionTextures[i];
			gReflectionTextures[i] = 0;
		}
		delete gReflectionDepthTarget;
		gReflectionDepthTarget = 0;
		delete gReflectionBlurTarget;
		gReflectionBlurTarget = 0;
		for (unsigned int i = 0; i < gNumReflectionMipLevels; ++i)
		{
			delete gReflectionMipTargets[i];
			gReflectionMipTargets[i] = 0;
		}
		delete[] gReflectionMipTargets;
		gReflectionMipTargets = 0;
	}
}


























void TRndReflectionAgent::BeginFrame() // FUNCTION: SHH 0x111252c0
{
}









TRndTexture* GetReflectionTexture(TRndCamera* pCamera) // FUNCTION: SHH 0x111252d0
{
	if (gNumUsedReflectionTextures < MAX_REFLECTION_TEXTURES)
	{
		TRndTexture* pReflectionTexture = gReflectionTextures[gNumUsedReflectionTextures];
		gReflectionTextureProcessed[gNumUsedReflectionTextures] = false;
		gReflectionCameras[gNumUsedReflectionTextures] = pCamera;
		++gNumUsedReflectionTextures;
		return pReflectionTexture;
	}
	else
	{
		Warning(WARNING_Programming, "Run out of reflection textures");
		return 0;
	}
}













TRndCameraCache* TRndReflectionAgent::InsertReflectionCameras(TRndCameraCache* pCameraCache, TRndReflectionPlaneSectorInfo** ppReflectionPlaneSectorInfo) // STUB: SHH 0x111253a0 // PC reflected camera construction and sector traversal need reconstruction.
{
	return pCameraCache;
}

































































































































































































































void TRndReflectionAgent::CleanupData(TRndCameraCache* pCameraCache, TRndReflectionPlaneSectorInfo** ppReflectionPlaneSectorInfo) // FUNCTION: SHH 0x11126460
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

































void TRndReflectionAgent::Execute() // STUB: SHH 0x11126520 // 1289/1289 (98.3%): cvtsd2ss vs shl ecx,4 scheduling order in poissonScaled[k].x/y.
{
	for (unsigned int i = 0; i < MAX_REFLECTION_TEXTURES; ++i)
	{
		if (!gReflectionTextureProcessed[i] && TRndCameraState::GetCurrent() == gReflectionCameras[i])
		{
			TRndProfile::BeginGPUSample("Reflection Splat");
			TRndCameraState::PushCurrent(0);
			TRndCameraState::BeginContext(0, false);

			TRndCameraState::SetWorldMtx(0);
			TRndCameraState::SetCameraMtx(TMatrix4::IDENTITY);
			TRndCameraState::SetProjectionMtx(TMatrix4x4::IDENTITY);

			TRndDriver::AlphaTestEnable_Set(0);
			TRndDriver::BlendEnable_Set(0);
			TRndDriver::DepthFunc_Set(8);
			TRndDriver::CullMode_Set(1);
			TRndDriver::DepthTest_Set(0, 0);

			TRndDriver::SetSamplerState(0, (TRndSamplerState)0x10, 3);
			TRndDriver::SetSamplerState(0, (TRndSamplerState)0x21, 3);
			TRndDriver::SetSamplerState(0, (TRndSamplerState)0x54, 2);
			TRndDriver::SetSamplerState(0, (TRndSamplerState)0x65, 2);
			TRndDriver::SetSamplerState(0, (TRndSamplerState)0x76, 0);

			TRndDriver::SetPixelShader(gpPShaderBlur);

			for (unsigned int j = 0; j < gNumReflectionMipLevels; ++j)
			{
				TVector4 poissonScaled[8];
				for (unsigned int k = 0; k < 8; ++k)
				{
					poissonScaled[k].x = (2.0 / (float)gReflectionMipTargets[j]->m_width) * s_poissonTaps[k].x;
					poissonScaled[k].y = (2.0 / (float)gReflectionMipTargets[j]->m_height) * s_poissonTaps[k].y;
				}
				TRndDriver::SetPixelShaderConstant(6, (const float*)poissonScaled, 0, 8, 1);

				if (j == 0)
					TRndDriver::SetTexture(0, gReflectionBlurTarget);
				else
					TRndDriver::SetTexture(0, gReflectionMipTargets[j - 1]);

				gReflectionMipTargets[j]->SetDiscardFlag();
				{
					TRndFrameBuffer fb(gReflectionMipTargets[j], true);
					TRndCameraState::SetRenderTarget(fb, true);
				}
				TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
			}

			TRndDriver::SetPixelShader(gpPShaderCopy);
			for (unsigned int j = 0; j < gNumReflectionMipLevels; ++j)
			{
				TRndDriver::SetTexture(0, gReflectionMipTargets[j]);
				TRndFrameBuffer renderTarget;
				renderTarget.SetRenderTarget(0, gReflectionTextures[i], j, (eRndCubeFaceID)0, true);
				gReflectionMipTargets[j]->SetDiscardFlag();
				TRndCameraState::SetRenderTarget(renderTarget, true);
				TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
			}

			TRndCameraState::EndContext();
			TRndCameraState::PopCurrent();
			TRndProfile::EndGPUSample();
			gReflectionTextureProcessed[i] = true;
		}
	}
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


// FUNCTION: SHH 0x111273f0

// STUB: SHH 0x11127480 // Reflection sector info needs its complete owning declaration.

// FUNCTION: SHH 0x111274b0

// FUNCTION: SHH 0x11127580
