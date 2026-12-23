#include "RenderAPI.h"
#include "RndReflectionAgent.h"
// path: Slayer\Engine\eGraphics\scene\RndReflectionAgent.cpp
#include "Scene/RndCamera.hpp"
#include "Scene/RndScene.h"
#include "../../../Standard/StdSimple.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../material/RndTexture.h"
#include "rndWorld.h"
#include "System/RndDisplayManager.h"
#include "System/RndCameraState.hpp"
#include "../ViewportFX/RndVFXManager.h"
#include "../platform_specific/dx9/RndProfile_DX9.hpp"
#include "../../../Standard/StdMem_Track.h"
#include "RndReflectionPlane.h"
enum { MAX_REFLECTION_TEXTURES = 4 };
static bool gReflectionTextureProcessed[MAX_REFLECTION_TEXTURES]; // GLOBAL: SHH 0x11e56190
// Array names inferred from the camera and render-target assignments.
static TRndCamera* gReflectionTextureOwner[MAX_REFLECTION_TEXTURES]; // GLOBAL: SHH 0x11e56194
static TRndTexture* gpReflectionTextures[MAX_REFLECTION_TEXTURES]; // GLOBAL: SHH 0x11e561a4
static unsigned int s_refCounter = 0; // GLOBAL: SHH 0x11e561b4
static unsigned int gNumUsedReflectionTextures = 0; // GLOBAL: SHH 0x11e561b8
static TRndTexture* gReflectionDepthBuffer = 0; // GLOBAL: SHH 0x11e561bc
static TRndTexture* gpScratchTexture = 0; // GLOBAL: SHH 0x11e561c0
static TRndTexture** gpScratchTextureMIPS = 0; // GLOBAL: SHH 0x11e561c4
static unsigned int gNumReflectionMipLevels = 4; // GLOBAL: SHH 0x11901004
static TRndPShader* gpPShaderBlur = 0; // GLOBAL: SHH 0x11e561c8
static TRndPShader* gpPShaderCopy = 0; static TRndRenderTargetGroup* s_pRenderTargetGroup = 0; // GLOBAL: SHH 0x11e561cc
static const TVector2 g_Poisson[8] = { TVector2(0.0f, 0.0f), TVector2(0.527837f, -0.085868f), TVector2(-0.040088f, 0.536087f), TVector2(-0.670445f, -0.179949f), TVector2(-0.419418f, -0.616039f), TVector2(0.440453f, -0.639399f), TVector2(-0.757088f, 0.349334f), TVector2(0.574619f, 0.685879f) }; // GLOBAL: SHH 0x11e561d8
#include "./PC/StdMathMatrix_pc.hpp"


























// Creates four half-resolution reflection textures, their shared depth buffer and the scratch textures for
// blurring. The number of mip levels (5 at most) depends on the size of the back buffer: every level except the
// last must be at least 64 pixels wide and high and divisible by 4.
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

	gReflectionDepthBuffer = new TRndTexture;
	gReflectionDepthBuffer->Allocate("Reflection depth", (unsigned short)(width >> 1), (unsigned short)(height >> 1), 0,
		ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_D24S8, RND_TEXTUREUSAGE_DEPTHBUFFER | RND_TEXTUREUSAGE_TEXTURE, 1);

	for (unsigned int i = 0; i < MAX_REFLECTION_TEXTURES; ++i)
	{
		gpReflectionTextures[i] = new TRndTexture;
		gpReflectionTextures[i]->Allocate("Reflection texture", (unsigned short)(width >> 1), (unsigned short)(height >> 1), 0,
			ST_TEXTUREDIMENSION_2D, pixFormat, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, (unsigned short)gNumReflectionMipLevels);
		gReflectionTextureProcessed[i] = true;
	}

	gpScratchTexture = new TRndTexture;
	gpScratchTexture->Allocate("Scratch Reflection texture", (unsigned short)(width >> 1), (unsigned short)(height >> 1), 0,
		ST_TEXTUREDIMENSION_2D, pixFormat, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
	gpScratchTexture->BindDepth(gReflectionDepthBuffer);

	gpScratchTextureMIPS = new TRndTexture*[gNumReflectionMipLevels];
	for (unsigned int i = 0; i < gNumReflectionMipLevels; ++i)
	{
		gpScratchTextureMIPS[i] = new TRndTexture;
		unsigned int dimx = width / (2 << i);
		unsigned int dimy = height / (2 << i);
		gpScratchTextureMIPS[i]->Allocate("Scratch Reflection texture MIP", (unsigned short)dimx, (unsigned short)dimy, 0,
			ST_TEXTUREDIMENSION_2D, pixFormat, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
	}
}

































// Reserves one input list and counts the agents that share the reflection textures.
TRndReflectionAgent::TRndReflectionAgent() // FUNCTION: SHH 0x11125020
{
	InitLists(1, 0, 1);
	++s_refCounter;
}



// Loads the pixel shaders that blur and copy the reflection.
void TRndReflectionAgent::LoadShaders() // FUNCTION: SHH 0x11125090
{
	gpPShaderBlur = TRndShaderLib::GetPShaderByName("BFX_CinemaFilters", "PS_Blur8Tap");
	gpPShaderCopy = TRndShaderLib::GetPShaderByName("M_Common", "PS_CopyCol");
}





// Releases the blur and copy shaders.
void TRndReflectionAgent::UnloadShaders() // FUNCTION: SHH 0x111250d0
{
	TRndShaderLib::ReleasePShader(gpPShaderBlur);
	gpPShaderBlur = 0;
	TRndShaderLib::ReleasePShader(gpPShaderCopy);
	gpPShaderCopy = 0;
}





// The last agent frees the reflection textures, the depth buffer and the scratch textures.
TRndReflectionAgent::~TRndReflectionAgent() // FUNCTION: SHH 0x11125110
{
	if (--s_refCounter == 0)
	{
		for (unsigned int i = 0; i < MAX_REFLECTION_TEXTURES; ++i)
		{
			delete gpReflectionTextures[i];
			gpReflectionTextures[i] = 0;
		}
		delete gReflectionDepthBuffer;
		gReflectionDepthBuffer = 0;
		delete gpScratchTexture;
		gpScratchTexture = 0;
		for (unsigned int i = 0; i < gNumReflectionMipLevels; ++i)
		{
			delete gpScratchTextureMIPS[i];
			gpScratchTextureMIPS[i] = 0;
		}
		delete[] gpScratchTextureMIPS;
		gpScratchTextureMIPS = 0;
	}
}
// Does nothing.
void TRndReflectionAgent::BeginFrame() // FUNCTION: SHH 0x111252c0
{
}
// Reserves the next free reflection texture for a camera, or returns null once all four are taken.
TRndTexture* GetReflectionTexture(TRndCamera* pCamera) // FUNCTION: SHH 0x111252d0
{
	if (gNumUsedReflectionTextures < MAX_REFLECTION_TEXTURES)
	{
		TRndTexture* pReflectionTexture = gpReflectionTextures[gNumUsedReflectionTextures];
		gReflectionTextureProcessed[gNumUsedReflectionTextures] = false;
		gReflectionTextureOwner[gNumUsedReflectionTextures] = pCamera;
		++gNumUsedReflectionTextures;
		return pReflectionTexture;
	}
	else
	{
		Warning(WARNING_Programming, "Run out of reflection textures");
		return 0;
	}
}
// Adds a mirrored camera to the list, before each camera, per reflection plane it sees; returns the new head.
TRndCameraCache* TRndReflectionAgent::InsertReflectionCameras(TRndCameraCache* pCameraCache, TRndReflectionPlaneSectorInfo** ppReflectionPlaneSectorInfo) // FUNCTION: SHH 0x111253a0
{
	TRndCameraCache* pCameraCacheRunner = pCameraCache;
	TRndCameraCache* pCameraCacheHead = pCameraCache;
	TRndCameraCache* pPreviousCameraCache = 0;

	TRndReflectionPlane* ppReflectionCameraPlanes[128];
	unsigned int numReflectionCamerasAdded = 0;

	while (pCameraCacheRunner != NULL)
	{
		TRndCamera* pCurrentCamera = pCameraCacheRunner->m_pCamera;
		TRndSceneLink* pLink = pCameraCacheRunner->m_pStatic.m_reflectionPlaneList.BeginIterator();
		TRndReflectionPlane* pReflectionPlanes[128];
		float pReflectionPlaneDepths[128];
		unsigned int numReflectionPlanesInArray = 0;

		while (pLink != NULL)
		{
			ASSERTMSG(pLink->m_type==RND_SCENELINK_REFLECTIONPLANE, "Was expecting reflection planes only on this list");
			TRndReflectionPlane* pReflectionPlane = static_cast<TRndReflectionPlane*>(pLink->m_pData);

			TVector centerPoint = pCurrentCamera->GetMatrix().rl;
			TMatrix4 viewMatrix(pCurrentCamera->GetViewMatrix());
			centerPoint = viewMatrix * centerPoint;
			float size = (pReflectionPlane->m_width > pReflectionPlane->m_height) ? pReflectionPlane->m_width : pReflectionPlane->m_height;
			float depth = centerPoint.z - size;

			pReflectionPlanes[numReflectionPlanesInArray] = pReflectionPlane;
			pReflectionPlaneDepths[numReflectionPlanesInArray] = depth;
			++numReflectionPlanesInArray;

			pLink = pLink->m_pNext;
		}

		for (unsigned int i = 0; i < numReflectionPlanesInArray; ++i)
		{
			for (unsigned int j = 0; j < numReflectionPlanesInArray - 1; ++j)
			{
				if (pReflectionPlaneDepths[j] > pReflectionPlaneDepths[j + 1])
				{
					float temp = pReflectionPlaneDepths[j + 1];
					pReflectionPlaneDepths[j + 1] = pReflectionPlaneDepths[j];
					pReflectionPlaneDepths[j] = temp;

					TRndReflectionPlane* tempRP = pReflectionPlanes[j + 1];
					pReflectionPlanes[j + 1] = pReflectionPlanes[j];
					pReflectionPlanes[j] = tempRP;
				}
			}
		}

		gNumUsedReflectionTextures = 0;

		for (unsigned int i = 0; i < numReflectionPlanesInArray; ++i)
		{
			TRndReflectionPlane* pReflectionPlane = pReflectionPlanes[i];

			TRndCamera* pReflectionCamera = new TRndCamera(RND_CAMERA_REFLECTION);
			ppReflectionCameraPlanes[numReflectionCamerasAdded] = pReflectionPlane;
			++numReflectionCamerasAdded;

			pReflectionCamera->SetFOV(pCurrentCamera->GetFOV());
			pReflectionCamera->SetAspectRatio(pCurrentCamera->GetAspectRatio());
			pReflectionCamera->SetNearAndFarClip(pCurrentCamera->GetNearClip(), pCurrentCamera->GetFarClip());
			pReflectionCamera->SetClearFunction(0x51, TColor(0), 1.0f, 0);
			pReflectionCamera->SetClearColor(pCurrentCamera->GetClearColor());

			TRndTexture* pReflectionTexture = GetReflectionTexture(pReflectionCamera);
			pReflectionPlane->m_pTexture = pReflectionTexture;
			pReflectionCamera->SetRenderTarget(gpScratchTexture);

			{
				TMatrix4 cameraMatrix(pCurrentCamera->GetMatrix());

				TPlane plane(pReflectionPlane->m_plane);

				TMatrix4 planeMatrix;
				planeMatrix.rz.x = plane.n.x;
				planeMatrix.rz.y = plane.n.y;
				planeMatrix.rz.z = plane.n.z;
				TVector p12 = pReflectionPlane->m_pVertices[1] - pReflectionPlane->m_pVertices[0];
				p12.Normalize();
				planeMatrix.rx = p12 % planeMatrix.rz;
				planeMatrix.ry = planeMatrix.rx % planeMatrix.rz;
				planeMatrix.rl = pReflectionPlane->m_pVertices[0];

				TMatrix4 invPlaneMatrix;
				Matrix4Inverse(&invPlaneMatrix, &planeMatrix);

				TMatrix4 zMirrorMatrix;
				zMirrorMatrix.rx = TVector(1.0f, 0.0f, 0.0f);
				zMirrorMatrix.ry = TVector(0.0f, 1.0f, 0.0f);
				zMirrorMatrix.rz = TVector(0.0f, 0.0f, -1.0f);
				zMirrorMatrix.rl = TVector(0.0f, 0.0f, 0.0f);

				TMatrix4 reflectionMatrix;
				reflectionMatrix = (invPlaneMatrix * zMirrorMatrix) * planeMatrix;

				TMatrix4 reflectedCameraMatrix;
				Matrix4Transform(&reflectedCameraMatrix.rl, &reflectionMatrix, &cameraMatrix.rl);
				reflectionMatrix.rl = TVector(0.0f, 0.0f, 0.0f);
				Matrix4Transform(&reflectedCameraMatrix.rx, &reflectionMatrix, &cameraMatrix.rx);
				Matrix4Transform(&reflectedCameraMatrix.ry, &reflectionMatrix, &cameraMatrix.ry);
				Matrix4Transform(&reflectedCameraMatrix.rz, &reflectionMatrix, &cameraMatrix.rz);

				pReflectionCamera->SetMatrix(reflectedCameraMatrix);
			}

			pReflectionCamera->EnableGPUClipPlane(0, pReflectionPlane->m_plane);

			{
				TPlane plane1;
				TPlane plane2;
				TPlane plane3;
				TPlane plane4;

				plane1.Compute(pReflectionPlane->m_pVertices[0], pReflectionPlane->m_pVertices[1], pReflectionCamera->GetMatrix().rl, 0.0f);
				plane2.Compute(pReflectionPlane->m_pVertices[1], pReflectionPlane->m_pVertices[2], pReflectionCamera->GetMatrix().rl, 0.0f);
				plane3.Compute(pReflectionPlane->m_pVertices[2], pReflectionPlane->m_pVertices[3], pReflectionCamera->GetMatrix().rl, 0.0f);
				plane4.Compute(pReflectionPlane->m_pVertices[3], pReflectionPlane->m_pVertices[0], pReflectionCamera->GetMatrix().rl, 0.0f);

				pReflectionCamera->EnableGPUClipPlane(1, plane1);
				pReflectionCamera->EnableGPUClipPlane(2, plane2);
				pReflectionCamera->EnableGPUClipPlane(3, plane3);
				pReflectionCamera->EnableGPUClipPlane(4, plane4);
			}

			TRndCameraCache* pNewCameraCache = static_cast<TRndCameraCache*>(TRndStackPool::Alloc(sizeof(TRndCameraCache), RND_MEM_ALIGN_4));
			pNewCameraCache->m_complete = false;
			pNewCameraCache->m_pCamera = pReflectionCamera;

			if (pPreviousCameraCache != NULL)
			{
				pNewCameraCache->m_pNext = pPreviousCameraCache->m_pNext;
				pPreviousCameraCache->m_pNext = pNewCameraCache;
				pPreviousCameraCache = pNewCameraCache;
			}
			else
			{
				pNewCameraCache->m_pNext = pCameraCacheRunner;
				pPreviousCameraCache = pNewCameraCache;
				pCameraCacheHead = pNewCameraCache;
			}
		}

		pPreviousCameraCache = pCameraCacheRunner;
		pCameraCacheRunner = pCameraCacheRunner->m_pNext;
	}

	if (numReflectionCamerasAdded)
	{
		TRndReflectionPlaneSectorInfo* pReflectionPlaneSectorInfo = new TRndReflectionPlaneSectorInfo[numReflectionCamerasAdded];
		unsigned int reflectionPlaneID = 0;

		pCameraCacheRunner = pCameraCacheHead;
		while (pCameraCacheRunner != NULL)
		{
			if (pCameraCacheRunner->m_pCamera->IsReflection())
			{
				TRndReflectionPlane* pReflectionPlane = ppReflectionCameraPlanes[reflectionPlaneID];
				pReflectionPlaneSectorInfo[reflectionPlaneID].m_pReflectionPlane = pReflectionPlane;

				TPlane* pPlanes = new TPlane[5];
				pPlanes[0].Compute(pCameraCacheRunner->m_pCamera->GetMatrix().rl, pReflectionPlane->m_pVertices[0], pReflectionPlane->m_pVertices[1], 0.0f);
				pPlanes[1].Compute(pCameraCacheRunner->m_pCamera->GetMatrix().rl, pReflectionPlane->m_pVertices[1], pReflectionPlane->m_pVertices[2], 0.0f);
				pPlanes[2].Compute(pCameraCacheRunner->m_pCamera->GetMatrix().rl, pReflectionPlane->m_pVertices[2], pReflectionPlane->m_pVertices[3], 0.0f);
				pPlanes[3].Compute(pCameraCacheRunner->m_pCamera->GetMatrix().rl, pReflectionPlane->m_pVertices[3], pReflectionPlane->m_pVertices[0], 0.0f);
				pPlanes[4].Compute(pReflectionPlane->m_pVertices[0], pReflectionPlane->m_pVertices[1], pReflectionPlane->m_pVertices[2], 0.0f);

				pReflectionPlaneSectorInfo[reflectionPlaneID].m_convexHull.InitPlanes(5, pPlanes);
				pReflectionPlaneSectorInfo[reflectionPlaneID].m_pPlanes = pPlanes;
				++reflectionPlaneID;
			}

			pCameraCacheRunner = pCameraCacheRunner->m_pNext;
		}

		*ppReflectionPlaneSectorInfo = pReflectionPlaneSectorInfo;
	}
	else
	{
		*ppReflectionPlaneSectorInfo = 0;
	}

	return pCameraCacheHead;
}































































































































































































































// Deletes the mirrored cameras and the plane data that InsertReflectionCameras() created. The camera list
// itself stays, with null in place of the deleted cameras.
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






























// Finishes the reflection that the current camera has just rendered: blurs it, a bit more for each mip level,
// and copies the levels into that camera's reflection texture. Does nothing if the current camera owns no
// unfinished reflection.
void TRndReflectionAgent::Execute() // FUNCTION: SHH 0x11126520
{
	for (unsigned int i = 0; i < MAX_REFLECTION_TEXTURES; ++i)
	{
		if (gReflectionTextureProcessed[i] == false && TRndCameraState::GetCurrent() == gReflectionTextureOwner[i])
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
					poissonScaled[k].x = (2.0f / (float)gpScratchTextureMIPS[j]->m_width) * g_Poisson[k].x;
					poissonScaled[k].y = (2.0f / (float)gpScratchTextureMIPS[j]->m_height) * g_Poisson[k].y;
				}
				TRndDriver::SetPixelShaderConstant(6, (const float*)poissonScaled, 0, 8, 1);

				if (j == 0)
				{
					TRndDriver::SetTexture(0, gpScratchTexture);
				}
				else
					TRndDriver::SetTexture(0, gpScratchTextureMIPS[j - 1]);



				gpScratchTextureMIPS[j]->SetDiscardFlag();
				TRndCameraState::SetRenderTarget(gpScratchTextureMIPS[j], true);
				TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
			}

			TRndDriver::SetPixelShader(gpPShaderCopy);
			for (unsigned int j = 0; j < gNumReflectionMipLevels; ++j)
			{
				TRndDriver::SetTexture(0, gpScratchTextureMIPS[j]);
				TRndFrameBuffer renderTarget;
				renderTarget.SetRenderTarget(0, gpReflectionTextures[i], j, (eRndCubeFaceID)0, true);
				gpScratchTextureMIPS[j]->SetDiscardFlag();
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
















































































































// Looks the object's replacement reflection plane up again by name in the current world. Does nothing if there
// is no world or the object has no replacement name.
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

// FUNCTION: SHH 0x111272b0

// FUNCTION: SHH 0x11127320


// FUNCTION: SHH 0x111273f0

// FUNCTION: SHH 0x11127480

// FUNCTION: SHH 0x111274b0

// FUNCTION: SHH 0x11127580
