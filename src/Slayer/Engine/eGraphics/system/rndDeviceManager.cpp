#include "RenderAPI.h"
#include "rndDeviceManager.h"
#include "../platform_specific/dx9/RndDriver_DX9.h"
#include "../MoviePlayer/RndMoviePlayer.h"
#include "../material/RndMaterial_SingleTexture.h"
#include "../../../StdOS/StdThreading.h"
#include "../../../StdOS/PC/StdThreading_PCXbox.h"
#include "../../../Standard/StdAssert.h"
#include <windows.h>
#include "Geometry/rndRenderable.h"
bool TRndDeviceManager::s_bInitialized = false;
volatile bool TRndDeviceManager::s_resetRenderTargets = false;
bool TRndDeviceManager::s_bDoingSafeDelete = false;
bool TRndDeviceManager::s_bReadyForRendering = false;
bool (*TRndDeviceManager::RayTrace)(const TVector&, const TVector&) = 0;
unsigned int TRndDeviceManager::s_renderThreadID = 0;
unsigned int TRndDeviceManager::s_ownerThreadID = 0;
float TRndDeviceManager::s_currentTimeMs = 0.0f; float TRndDeviceManager::s_currentTimeSecs = 0.0f;
float TRndDeviceManager::s_currentTimeDeltaMs = 0.0f;
float TRndDeviceManager::s_currentTimeDeltaSecs = 0.0f;
volatile bool TRndDeviceManager::s_bHandleMapShutdown = false; // volatile: retail decorated name (2_NC)
static bool s_bDisableRendering = false; static bool s_bRenderThreadActive = false; static volatile bool s_bShuttingDown = false; // set while OnMapUnload runs; BeginFrame skips movie compositing then
void (*TRndDeviceManager::s_EndFrameCallbacks[3])() = { 0 };
int TRndDeviceManager::s_numEndFrameCallbacks = 0;
static TThread* s_pThreadHandle = 0; static TSynchronizationEvent* s_pThreadStart = 0; static TSynchronizationEvent* s_pThreadSync = 0;
static unsigned int s_deleteListIndex = 0;
static TThread* s_pMovieThreadHandle = 0;
static TSynchronizationEvent* s_pMovieThreadStart = 0;
static TSynchronizationEvent* s_pMovieThreadSync = 0; static bool s_bMovieThreadActive = false; // s_bShuttingDownMoviePlayer is volatile: X360 PDB
enum { RND_MAXENDFRAMECALLBACKS = 3 };
static volatile bool s_bShuttingDownMoviePlayer = false; float TRndDeviceManager::s_absToVirtualWidthScale = 1.0f; float TRndDeviceManager::s_absToVirtualHeightScale = 1.0f; volatile bool TRndDeviceManager::s_renderTargetsWereReset = true; bool TRndDeviceManager::s_bEnableMovieSynchronization = true; volatile bool TRndDeviceManager::s_bActivated = true; char TRndDeviceManager::s_shaderPath[272]; static bool s_bEnableStreamingSynchronization = false; unsigned int g_renderThreadID = 0; unsigned int g_mainThreadID = 0; unsigned int g_loadingThreadID = 0; TRndDeviceManagerParams TRndDeviceManager::s_clientParams; // volatile: retail decorated name (0_NC) // volatile: X360 PDB
float TRndDeviceManager::s_gammaAdjustment = 0.0f;
#include "../../../Standard/StdCriticalSection.h"
#include "../../../Standard/StdDynArray.h"
static TArray<TRndRenderable*> s_pendingDeadList;
enum { RND_DEFERRED_DEAD_LISTS = 1 };
static TArray<TRndRenderable*> s_deleteList[RND_DEFERRED_DEAD_LISTS];
float TRndDeviceManager::s_lastGammaAdjNeg1To1 = 0.0f;
// The PC renderer reserves category 25 for the dead-renderable queue.
static const STD_CRITSEC_CATEGORY STD_CRITSEC_RENDERABLEDEADLIST_PC = static_cast<STD_CRITSEC_CATEGORY>(25);
#include "../Components/rndWeatherFog.h"
#include "../Components/rndWeatherParticleFog.h"
#include "../Scene/RndRadianceAgent.h"
#include "../Scene/RndReflectionAgent.h"
#include "../Scene/RndVolumetricAgent.h"
#include "../ViewportFX/RndVFXCinemaFilters.h"
#include "../ViewportFX/RndVFXDepthOfField.h"
#include "../ViewportFX/RndVFXHeatHaze.h"
#include "../ViewportFX/RndVFXManager.h"
#include "../material/RndMaterial_BRDF.h"
#include "../material/RndMaterial_DisplacedNormalMap.h"
#include "../material/RndMaterial_DualNormalMap.h"
#include "../material/RndMaterial_DualRibbonNormalMapWithBRDF.h"
#include "../material/RndMaterial_DualTexturedNormalMap.h"
#include "../material/RndMaterial_DualTexturedNormalMapWithBlendTexture.h"
#include "../material/RndMaterial_DualTexturedReflCubeNormalMap.h"
#include "../material/RndMaterial_DynamicWater.h"
#include "../material/RndMaterial_GroundFog.h"
#include "../material/RndMaterial_IMM.h"
#include "../material/RndMaterial_LerpMaskBRDF.h"
#include "../material/RndMaterial_LerpMaskNormalMap.h"
#include "../material/RndMaterial_LerpMaskNormalMapWithBRDF.h"
#include "../material/RndMaterial_LerpMaskSkin.h"
#include "../material/RndMaterial_LerpNormalMap.h"
#include "../material/RndMaterial_LerpNormalMapWithBRDF.h"
#include "../material/RndMaterial_Mirror.h"
#include "../material/RndMaterial_NormalMap.h"
#include "../material/RndMaterial_NormalMapWithBRDF.h"
#include "../material/RndMaterial_NormalMapWithDualBRDF.h"
#include "../material/RndMaterial_Particle.h"
#include "../material/RndMaterial_ReflCubeNormalMap.h"
#include "../material/RndMaterial_ReflCubeNormalMapWithBRDF.h"
#include "../material/RndMaterial_Skin.h"
#include "../material/RndMaterial_Specular.h"
#include "../material/RndMaterial_TripleTexturedNormalMap.h"
#include "../material/RndMaterial_UVsOpacityNormalMap.h"
#include "../material/RndTextureOperator_BlendBlit.h"
#include "../material/RndTextureOperator_RenderImmToTexture.h"
#include "RndTextureOperator_RenderProjectionToUV.h"
#include "../material/RndTextureProcedure_DynamicWater.h"
#include "System/RndDisplayManager.h"
#include "StdDynArray.hpp"
#include "Scene/RndCamera.hpp"
#include "../Scene/RndDecalAgent.h"
#include "../Scene/RndProcGeometryAgent.h"
#include "../Components/rndComponent.h"
#include "../MoviePlayer/RndPlaybackInterface.h"
#include "Scene/RndScene.h"
#include "Material/RndTextureProcedureManager.h"
#include "../material/RndDynamicTextureManager.h"
#include "Geometry/RndImm.h"
#include "../Scene/RndVolumetric.h"
#include "System/RndMemory.h"
#include "RndResourceManager.h"
#include "../Geometry/RndClothMeshInterface.h"
#include "../Geometry/RndParticleGeom.h"
#include "../particles/FXParticleInstance.h"
#include "../platform_specific/dx9/RndProfile_DX9.hpp"
// The PC renderer guards the deferred-deletion lists with category 23.
static const STD_CRITSEC_CATEGORY STD_CRITSEC_DEFERREDDEADLIST_PC = static_cast<STD_CRITSEC_CATEGORY>(23);
#include "../../../StdGlobal/EGInterface.h"
#include "../../../StdGlobal/StdGlobalParams.h"
#include "../../../StdGlobal/StdGlobalStream.h"
#include "../../../Standard/StdMemory.h"
#include "../Scene/RndShadowMapAgent.h"
#include "RndShaderPak.h"
#include "../Geometry/RndVtxFormat.h"
#include "Scene/rndLight.h"
#define RndCurrentThreadID() Threading_GetCurrentThreadId()
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
#include "../Helpers/RndFont.h"
#include "RndMemImage.h"
#include "VisualHints/RndVisualHint.h"
#include "../VisualHints/RndVisualHint_Debug.h"
#include "RndCameraState.h"
#include "../../../Standard/StdStatistics.h"
#include "../../../Standard/StdTimer.h"
#include "RndRenderTargetGroup.h"
#include "RndParser.h"
#include "../Scene/RndRainSplashAgent.h"
#include "../Scene/RndMotionBlurAgent.h"
#include "RndResourceManagerStub.h"
#include "Scene/RndScene.h"
#include "../Scene/RndCamera.h"
#include "scene/RndConvexHull.h"
#include "../Geometry/RndMesh.h"
#include "Geometry/rndModel.h"
#include "RndClothMesh.h"
bool DummyCollisionCallback(const TVector& srcPos, const TVector& destPos) // FUNCTION: SHH 0x11145d70
{
	return false;
}
#include "../Geometry/RndGeometry.h"

// Asserts that types stored in memory images still have the sizes that existing images rely on.
void VerifyStructSizesCorrect() // FUNCTION: SHH 0x11145d80
{




	unsigned int sizeofFloat = sizeof(float);
	unsigned int sizeofUlong = sizeof(unsigned long);
	unsigned int sizeofSlong = sizeof(signed long);
	unsigned int sizeofUShort = sizeof(unsigned short);
	unsigned int sizeofSShort = sizeof(signed short);
	unsigned int sizeofByte = sizeof(unsigned char);
	unsigned int sizeofBool = sizeof(bool);

	unsigned int sizeofTArray = sizeof(TArray<int>);
	unsigned int sizeofTIDString = sizeof(TIDString);
	unsigned int sizeofTResource = sizeof(TResource<TRndModel>);
	unsigned int sizeofTVector = sizeof(TVector);
	unsigned int sizeofTMatrix4 = sizeof(TMatrix4);
	unsigned int sizeofTBoundBox = sizeof(TBoundBox);
	unsigned int sizeofTBoundSphere = sizeof(TBoundSphere);
	unsigned int sizeofTRndBlendVector = sizeof(TRndBlendVector);

	unsigned int sizeofTRndRenderableType = sizeof(TRndRenderableType);
	unsigned int sizeofTRndSMData = sizeof(TRndSMData);
	unsigned int sizeofTRndConvexHull = sizeof(TRndConvexHull);
	unsigned int sizeofTRndPlaneCache = sizeof(TRndPlaneCache);
	unsigned int sizeofTRndSectorList = sizeof(TRndSectorList);
	unsigned int sizeofTRndBlendShapeMapper = sizeof(TRndBlendShapeMapper);
	unsigned int sizeofTRndVertexBufferHandle = sizeof(TRndVertexBufferHandle);
	unsigned int sizeofTRndGeometryBoundData = sizeof(TRndGeometryBoundData);
	unsigned int sizeofTRndThreadSafeFlags32 = sizeof(TRndThreadSafeFlags32);
	unsigned int sizeofTRndThreadSafeMergeableFlags16 = sizeof(TRndThreadSafeMergeableFlags<unsigned short>);
	unsigned int sizeofTRndThreadSafeMergeableFlags32 = sizeof(TRndThreadSafeMergeableFlags<unsigned int>);
	unsigned int sizeofTRndVisualHintManager = sizeof(TRndVisualHintManager);

	unsigned int sizeofTRndVtxStream = sizeof(TRndVtxStream);
	unsigned int sizeofTRndVtxAttribute = sizeof(TRndVtxAttribute);
	unsigned int sizeofTRndVtxFormat = sizeof(TRndVtxFormat);
	unsigned int sizeofTRndRenderable = sizeof(TRndRenderable);
	unsigned int sizeofTRndStaticRenderable = sizeof(TRndStaticRenderable);
	unsigned int sizeofTRndDynamicRenderable = sizeof(TRndDynamicRenderable);
	unsigned int sizeofTRndGeometry = sizeof(TRndGeometry);
	unsigned int sizeofTRndGeometryRef = sizeof(TRndGeometryRef);
	unsigned int sizeofTRndMesh = sizeof(TRndMesh);
	unsigned int sizeofTRndMeshStatic = sizeof(TRndMeshStatic);
	unsigned int sizeofTRndMeshDynamic = sizeof(TRndMeshDynamic);
	unsigned int sizeofTRndMeshRef = sizeof(TRndMeshRef);
	unsigned int sizeofTRndModel = sizeof(TRndModel);













	ASSERTMSG(sizeofFloat == 4, "The Float datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofUlong == 4, "The Ulong datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofSlong == 4, "The Slong datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofUShort == 2, "The Ushort datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofSShort == 2, "The Sshort datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofByte == 1, "The Byte datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofBool == 1, "The Bool datatype changed in size. Its used in mem images and the size change will invalidate them");

	ASSERTMSG(sizeofTArray == 32, "The TArray datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTIDString == 12, "The TIDString datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTResource == 4, "The TResource datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTVector == 16, "The TVector datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTMatrix4 == 64, "The TMatrix4 datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTBoundBox == 24, "The TBoundBox datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTBoundSphere == 16, "The TBoundSphere datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndBlendVector == 32, "The TBoundSphere datatype changed in size. Its used in mem images and the size change will invalidate them");

	ASSERTMSG(sizeofTRndSMData == 16, "The TRndSMData datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndConvexHull == 44, "The TRndConvexHull datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndPlaneCache == 64, "The TRndPlaneCache datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndSectorList == 8, "The TRndSectorList datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndBlendShapeMapper == 24, "The TRndBlendShapeMapper datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndVertexBufferHandle == 4, "The TRndVertexBufferHandle datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndGeometryBoundData == 48, "The TRndGeometryBoundData datatype changed in size. Its used in mem images and the size change will invalidate them");








	ASSERTMSG(sizeofTRndThreadSafeFlags32 == 4, "The TRndThreadSafeFlags32 datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndThreadSafeMergeableFlags16 == 2, "The TRndThreadSafeMergableFlags16 datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndThreadSafeMergeableFlags32 == 4, "The TRndThreadSafeMergableFlags32 datatype changed in size. Its used in mem images and the size change will invalidate them");


	ASSERTMSG(sizeofTRndVisualHintManager == 44, "The TRndVisualHintManager datatype changed in size. Its used in mem images and the size change will invalidate them");

	ASSERTMSG(sizeofTRndVtxStream == 28, "The TRndVtxStream datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndVtxAttribute == 8, "The TRndVtxAttribute datatype changed in size. Its used in mem images and the size change will invalidate them");












	ASSERTMSG(sizeofTRndRenderable == 100, "The TRndRenderable datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndStaticRenderable == 232, "The TRndStaticRenderable datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndDynamicRenderable == 336, "The TRndDynamicRenderable datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndGeometryRef == 104, "The TRndGeometryRef datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndGeometry == 228, "The TRndGeometry datatype changed in size. Its used in mem images and the size change will invalidate them");












	ASSERTMSG(sizeofTRndMesh == 52, "The TRndMesh datatype changed in size. Its used in mem images and the size change will invalidate them");














	ASSERTMSG(sizeofTRndMeshStatic == 332, "The TRndMeshStatic datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndMeshDynamic == 400, "The TRndMeshDynamic datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndMeshRef == 352, "The TRndMeshRef datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndModel == 512, "The TRndModel datatype changed in size. Its used in mem images and the size change will invalidate them");






	TRndClothMesh::VerifyStructSizesCorrect();
}
#define MEM_VERIFY(description) \
	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_DEBUG); \
	TTimerManager::PushTimer(__FILE__, __LINE__, "\"MemVerify\""); \
	Mem_Verify_Ext(__FILE__, __LINE__, description, 0); \
	TTimerManager::PopTimer(__FILE__, __LINE__); \
	TTimerManager::PopGroup(TIMERCAT_DEBUG)
static bool s_bD3DOwnedByMain = true; // X360 PDB name; the PC build only sets it in Init
bool TRndDeviceManager::Init(const TRndDeviceManagerParams& params, TRndWindowManager* pWinMgr, bool useResourceManager) // FUNCTION: SHH 0x111470f0
{
	ASSERTMSG(s_bInitialized==FALSE, TString("Renderer was attempted to be initialized more than once"));

	s_bInitialized = true;
	s_ownerThreadID = s_renderThreadID = g_renderThreadID = g_mainThreadID = Threading_GetCurrentThreadId();

	VerifyStructSizesCorrect();

	TStatisticsManager::SetupCategory(ESTATCATEGORY_RENDER_SCENE_MANAGEMENT, "Renderer - Scene Management", false);
	TStatisticsManager::SetupCategory(ESTATCATEGORY_RENDER_LIGHTING, "Renderer - Lighting", false);
	TStatisticsManager::SetupCategory(ESTATCATEGORY_RENDER_MATERIALS, "Renderer - Materials", false);
	TStatisticsManager::SetupCategory(ESTATCATEGORY_RENDER_IMM, "Renderer - Immediate mode", false);
	TStatisticsManager::SetupCategory(ESTATCATEGORY_RENDER_GEOMETRY, "Renderer - Geometry", false);
	TStatisticsManager::SetupCategory(ESTATCATEGORY_RENDER_DECALS, "Renderer - Decals", false);
	TStatisticsManager::SetupCategory(ESTATCATEGORY_RENDER_WATERSIMULATIONS, "Renderer - Water Simulations", false);

	TRndResourceManagerStub::SetUseResourceManagerFlag(IStandard->base.pIF->Res() && useResourceManager);

	Mem_PushCategory("GraphicsSystemInit", MEMORYGROUP_RENDERER_SYSTEM);

	s_clientParams = params;

	TRndStackPool::Init(params.m_maxStackPoolMem, params.m_maxStackPoolPreAllocMem);
	TRndHeap::InitPreAllocated(params.m_preAllocRndHeapHandles);

	s_shaderPath[0] = 0;




	s_renderTargetsWereReset = true;

	s_currentTimeMs = 0.0f;
	s_currentTimeDeltaMs = 0.0f;
	s_renderThreadID = 0;
	s_bDoingSafeDelete = false;
	s_deleteListIndex = 0;

	s_pendingDeadList.Reserve(64);
	for (int i = 0; i < RND_DEFERRED_DEAD_LISTS; ++i)
		s_deleteList[i].Reserve(64);





	Mem_PushCategory("VRAM", MEMORYGROUP_RENDERER_SYSTEM);
	TRndRenderTargetGroup::Init();
	if (pWinMgr)
		TRndDisplayManager::Init(params.m_screenWidth, params.m_screenHeight, params.m_buffFmt, !pWinMgr->m_fullscreen, pWinMgr->m_hWnd);
	else
		TRndDisplayManager::Init(params.m_screenWidth, params.m_screenHeight, params.m_buffFmt, false, NULL);
	s_absToVirtualWidthScale = (float)params.m_virtualWidth / (float)s_clientParams.m_screenWidth;
	s_absToVirtualHeightScale = (float)params.m_virtualHeight / (float)s_clientParams.m_screenHeight;
	Mem_PopCategory("VRAM");

	if (IStandard && IEngine() && IEngine()->pStaticParams && IEngine()->pStaticParams->setPackMode)
		TRndShaderPak::Load(".");





	LoadStartupShaders();
	LoadShaders();


	if (!params.m_enableBlendShapes)
		TRndDisplayManager::EnableDebugRenderMode(RND_DEBUGMODE_NOBLENDSHAPES);

	MEM_VERIFY("TRndDeviceManager::Init");

	TRndDisplayManager::InitDefaultCameras();
	TRndDisplayManager::s_currentFrameCount = 0;
	TRndVtxFormat::Init();
	TRndSortingAgent::Init(params.m_maxSortingNodes);
	TRndCameraState::Init();
	TRndCamID::Init();
	TRndLight::Init();
	TRndScene::Init();
	TRndImmGeometry::Init(s_clientParams.m_maxImmHandles, s_clientParams.m_maxImmPreAllocHandles, s_clientParams.m_maxImmPreAllocMaterials, s_clientParams.m_maxImmMem, s_clientParams.m_screenWidth, s_clientParams.m_screenHeight, s_clientParams.m_virtualWidth, s_clientParams.m_virtualHeight);
	TRndParser::Init();
	TRndComponentManager::Init();
	TRndVisualHintManager::Init();
	TRndVFX::Init();
	TRndVisualHintP_Debug::Init();
	TRndMaterial_Particle::Init();
	TRndRadianceAgent::Init();
	TRndParticleGeom::Init(params.m_maxParticles);
	TRndDisplayManager::CreateDebugTextures();
	TRndFont::Init();
	TRndMoviePlayer::Init();
	TRndPlaybackInterface::Init();
	TRndTextureProcedureManager::Initialize();
	TRndDynamicTextureManager::Initialize();
	TRndMemImage::Init();
	TRndClothMeshInterface::Init();






	TRndDisplayManager::PreAllocateTextures();
	TRndRainSplashAgent::PreAllocateTextures();
	TRndReflectionAgent::PreAllocateTextures();
	TRndVolumetricAgent::PreAllocateTextures();
	TRndMotionBlurAgent::PreAllocateTextures();
	TRndVFXCinemaFilters::PreAllocateTextures();
	TRndVFXDepthOfField::PreAllocateTextures();
	TRndShadowMapAgent::PreAllocateTexturesAndShaders();
	TRndWeatherParticleFog::PreAllocateTexturesAndShaders();


	TRndRenderTargetGroup::ConsolidateAndAllocate();




	RayTrace = DummyCollisionCallback;

	Mem_PopCategory("GraphicsSystemInit");

	s_bD3DOwnedByMain = true;










































	SetOwnerThread();

	s_bReadyForRendering = false;
	MEM_VERIFY("TRndDeviceManager::Init");
	return true;
}

// Queues a renderable for deletion; it is freed once every scene list has let go of it.
void TRndDeviceManager::AddDeadRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x111476d0
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_RENDERABLEDEADLIST_PC));
	s_pendingDeadList.Add(pRenderable);

}
// Takes queued renderables off their scene lists. EndFrame() frees those that are then on no list.
void TRndDeviceManager::DeleteDeadRenderables() // FUNCTION: SHH 0x11147740
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_RENDERABLEDEADLIST_PC));

	s_deleteListIndex = (s_deleteListIndex + 1) & (RND_DEFERRED_DEAD_LISTS - 1);

	unsigned int numEntries = s_pendingDeadList.Length();
	unsigned int numDeleted = 0;
	unsigned int numSeen = 0;
	for (unsigned int i = 0; i < numEntries; ++i)
	{
		TRndRenderable* pRenderable = s_pendingDeadList.At(i);

		if (pRenderable)
		{
			++numSeen;

			if (pRenderable->RemoveFromAllRenderLists())
			{
				++numDeleted;

				s_deleteList[s_deleteListIndex].Add(pRenderable);
				s_pendingDeadList.At(i) = 0;
			}
		}
	}



	if (numDeleted == numSeen)
		s_pendingDeadList.Clear();
}

// Frees the renderables that DeleteDeadRenderables() has taken out of the scene lists.
static void DeleteDeferredDeadRenderables() // FUNCTION: SHH 0x11147d70 static DeleteDeferredDeadRenderables
{

	TArray<TRndRenderable*>& deadList = s_deleteList[(s_deleteListIndex + 1) & (RND_DEFERRED_DEAD_LISTS - 1)];





	unsigned int numEntries = deadList.Length();
	TCriticalSection::StdCriticalSection(STD_CRITSEC_DEFERREDDEADLIST_PC).Enter();
	for (unsigned int i = 0; i < numEntries; ++i)
	{
		delete deadList.At(i);
	}

	TCriticalSection::StdCriticalSection(STD_CRITSEC_DEFERREDDEADLIST_PC).Exit();

	deadList.Clear();
}

// Lets the calling thread render. Streaming is synchronized with rendering only when it is the main thread.
void TRndDeviceManager::SetOwnerThread() // FUNCTION: SHH 0x11147870
{
	s_renderThreadID = Threading_GetCurrentThreadId();
	s_ownerThreadID = Threading_GetCurrentThreadId();
	if (s_ownerThreadID == g_mainThreadID)
	{
		s_bEnableStreamingSynchronization = true;
	}
	else
	{
		s_bEnableStreamingSynchronization = false;
	}


























}

// Opens a frame: frees dead lights and cameras, detaches dead renderables, syncs streaming and movies.
bool TRndDeviceManager::BeginFrame() // FUNCTION: SHH 0x111478b0
{






	ASSERTMSG(s_ownerThreadID == RndCurrentThreadID(), "Cannot render from this thread!");
	Mem_PushCategory("UNKNOWN", (TMemoryGroup)8);










































	ASSERT(IsActivated()==TRUE);
	if (IStandard->base.pIF->Stream() && s_bEnableStreamingSynchronization)
		IStandard->base.pIF->Stream()->SynchronizeWithRender();
	if (s_bEnableStreamingSynchronization)
		TRndLight::SychronizeRenderableAssociation();
	TRndLight::DeleteDeferredLights();
	if (s_bEnableStreamingSynchronization)
		TRndShadowMapAgent::SynchronizeRegisteredProjectors();
	TRndCamera::DeleteDeferredCameras();
	DeleteDeadRenderables();
	TRndClothMeshInterface::SynchronizeAllForMultithreading();
	TRndVFX::PrepareAllForRendering();
	TRndScene::PatchReflectionPlanePointers();
	ScanManagedTexturesForConsistency();
	++TRndDisplayManager::s_currentFrameCount;
	if (s_bEnableMovieSynchronization)
		TRndPlaybackInterface::SynchronizeForMultithreading();
	TRndMoviePlayer::DecodeNextFrame();
	if (s_bEnableMovieSynchronization)
		TRndMoviePlayer::SynchronizeAndUpdateMovies();
	TRndDriver::RenderStates_SetToDefault();
	TRndProcGeometryAgent::BeginFrame();
	TRndTextureProcedureManager::BeginFrame();
	TRndReflectionAgent::BeginFrame();
	if (!s_bDisableRendering)
		TRndMoviePlayer::RenderAllCompositeFrames();
	s_bReadyForRendering = true;
	Mem_PopCategory("UNKNOWN");
	return true;































































}

// Sets the length of this frame and advances the renderer's clock by it. The clock restarts on map unload.
void TRndDeviceManager::SetTimeDeltaMs(float currentTimeDeltaMs) // FUNCTION: SHH 0x11147a90
{
	s_currentTimeDeltaMs = currentTimeDeltaMs;
	s_currentTimeDeltaSecs = currentTimeDeltaMs * 0.001f;
	s_currentTimeMs += currentTimeDeltaMs;
	s_currentTimeSecs = s_currentTimeMs * 0.001f;
}

// Adds a function that EndFrame() calls. There is room for 3, and a function may be added only once.
void TRndDeviceManager::AddEndFrameCallback(void (*pCallback)()) // FUNCTION: SHH 0x11147b00
{







	ASSERT(s_numEndFrameCallbacks < RND_MAXENDFRAMECALLBACKS);
	ASSERT(pCallback != NULL);

	for (int ndx = 0; ndx < s_numEndFrameCallbacks; ++ndx)
	{
		ASSERT(pCallback != s_EndFrameCallbacks[ndx]);
	}
	s_EndFrameCallbacks[s_numEndFrameCallbacks] = pCallback;
	++s_numEndFrameCallbacks;
}
// Removes an end-of-frame function and closes the gap, but does not lower the callback count.
void TRndDeviceManager::RemoveEndFrameCallback(void (*pCallback)()) // FUNCTION: SHH 0x11147be0
{


	ASSERT(pCallback != NULL);
	int removeCallbackAt = -1;

	for (int i = 0; i < s_numEndFrameCallbacks; ++i)
	{
		if (s_EndFrameCallbacks[i] == pCallback)
		{
			removeCallbackAt = i;
			break;
		}
	}


	ASSERT(removeCallbackAt != -1);
	if (removeCallbackAt == -1)
	{
		return;
	}
	for (int i = removeCallbackAt; i < RND_MAXENDFRAMECALLBACKS; ++i)
	{
		s_EndFrameCallbacks[i] = (i == RND_MAXENDFRAMECALLBACKS - 1) ? NULL : s_EndFrameCallbacks[i + 1];
	}
}
// Frees dead renderables and this frame's temporary memory, then calls the end-of-frame functions.
bool TRndDeviceManager::EndFrame() // FUNCTION: SHH 0x11147cd0
{
	Mem_PushCategory("UNKNOWN", MEMORYGROUP_RENDERER_SYSTEM);
	s_bReadyForRendering = false;
	DeleteDeferredDeadRenderables();
	TRndMoviePlayer::DeleteDeferredTextures();
	TRndProfile::OutputStats();
	TRndStackPool::Clear();
	TRndImmGeometry::SwapBuffers();
	TRndScene::CleanAll();
	for (int i = 0; i < s_numEndFrameCallbacks; ++i)
	{
		if (s_EndFrameCallbacks[i])
			s_EndFrameCallbacks[i]();
	}
	Mem_PopCategory("UNKNOWN");
	s_renderTargetsWereReset = s_resetRenderTargets;
	s_resetRenderTargets = false;
	return true;
}



























// Does nothing, because there is no separate render thread to wait for.
static void SyncRenderThreads() // FUNCTION: SHH 0x11147fe0 static SyncRenderThreads
{
	// The PC build renders on the calling thread, so there is nothing to synchronise.




















}

// Returns true while any renderable still waits for deletion. OnMapUnload() runs frames until there is none.
bool RenderablesPendingDeletion() // FUNCTION: SHH 0x11147e20
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_RENDERABLEDEADLIST_PC));

	if (s_pendingDeadList.Length() > 0)
		return true;

	for (int i = 0; i < RND_DEFERRED_DEAD_LISTS; ++i)
	{
		if (s_deleteList[i].Length() > 0)
			return true;
	}

	return false;
}

// Tells the movie player that a map was loaded. The movie player ignores that, so this has no effect.
void TRndDeviceManager::OnMapLoad() // FUNCTION: SHH 0x11147ef0
{
	TRndMoviePlayer::OnMapLoad();
}

// Releases everything the renderer holds for the current map. It runs empty frames until all queued renderables
// are deleted, then clears the per-map caches and resets the renderer's clock to 0.
void TRndDeviceManager::OnMapUnload() // FUNCTION: SHH 0x11147f00
{

	s_bDisableRendering = true;

	SyncRenderThreads();




	TRndDecalAgent::OnMapUnload();
	TRndProcGeometryAgent::OnMapUnload();
	TRndComponentManager::OnMapUnload();
	TRndPlaybackInterface::OnMapUnload();
	TRndMoviePlayer::OnMapUnload();


	int i = 0;
	while (RenderablesPendingDeletion())
	{
		BeginFrame();
		EndFrame();
		if (i == 0)
		{
			SyncRenderThreads();
			TRndScene::OnMapUnload();
		}
		++i;
	}

	SyncRenderThreads();
	TRndTextureProcedureManager::OnMapUnload();
	TRndDynamicTextureManager::OnMapUnload();
	TRndImmGeometry::OnMapUnload();
	TRndVolumetric::OnMapUnload();
	TRndMemory::OnMapUnload();
	TRndResourceManager::OnMapUnload();
	TRndClothMeshInterface::OnMapUnload();
	TRndParticleGeom::OnMapUnload();
	TFXParticleInstance::OnMapUnload();

	s_currentTimeMs = 0.0f;
	s_currentTimeSecs = 0.0f;
	s_currentTimeDeltaMs = 0.0f;
	s_currentTimeDeltaSecs = 0.0f;

	s_bDisableRendering = false;
























}

// Entry point of the render thread, which is not used here: it only signals that it ran, and ends.
unsigned long XboxRenderThread(void* pData) // FUNCTION: SHH 0x11147ff0
{
	s_pThreadSync->Set();
	return 1;


















































































































}


// Entry point of the movie decoding thread, which is not used here: it ends at once.
unsigned long BinkVideoThread(void* pData) // FUNCTION: SHH 0x11148010
{
	return 1;










































































































}

// Lets the movie thread finish its current work, then asks it to stop and waits for that. Does nothing here,
// because no movie thread is ever created.
void TRndDeviceManager::ShutdownMovieThread() // FUNCTION: SHH 0x11148020
{
	if (s_pMovieThreadHandle)
	{
		s_pMovieThreadStart->Set();
		s_pMovieThreadSync->WaitDone();
		s_pMovieThreadSync->Reset();
		s_bShuttingDownMoviePlayer = true;
		s_pMovieThreadStart->Set();
		s_pMovieThreadSync->WaitDone();
		s_pMovieThreadSync->Reset();
		s_bMovieThreadActive = false;
	}



}























































// Shuts down movie playback and the movie player. The movie thread must have stopped before this.
void TRndDeviceManager::ShutdownMovieSystem() // FUNCTION: SHH 0x11148080
{
	ASSERT(s_bMovieThreadActive == FALSE);
	TRndPlaybackInterface::Shutdown();
	TRndMoviePlayer::Shutdown();
}
// Shuts down all renderer systems and unloads their shaders. Returns false if Init() has not run.
bool TRndDeviceManager::ShutDown() // FUNCTION: SHH 0x111480d0
{


	ASSERTMSG(s_bInitialized==TRUE, TString("Renderer was attempted to be shutdown without being initialized first (or was already shutdown)"));
	if (!s_bInitialized)
		return false;
	s_bInitialized = false;
	ShutdownMovieSystem();
	TRndClothMeshInterface::Shutdown();
	TRndParticleGeom::ShutDown();
	TRndFont::ShutDown();
	TRndComponentManager::ShutDown();
	DeleteDeadRenderables();
	for (unsigned int i = 0; i < RND_DEFERRED_DEAD_LISTS; ++i)
	{
		DeleteDeferredDeadRenderables();
		s_deleteListIndex = (s_deleteListIndex + 1) & (RND_DEFERRED_DEAD_LISTS - 1);
	}
	TRndVFX::ShutDown();
	TRndImmGeometry::ShutDown();
	TRndLight::Shutdown();
	TRndScene::Shutdown();
	TRndStackPool::Shutdown();
	TRndVisualHintManager::Clean();
	TRndVisualHintP_Debug::ShutDown();
	TRndMaterial_Particle::ShutDown();
	UnloadStartupShaders();
	UnloadShaders();
	if (IStandard && IEngine() && IEngine()->pStaticParams && IEngine()->pStaticParams->setPackMode)
		TRndShaderPak::ShutDown();
	TRndDisplayManager::DeleteDebugTextures();
	TRndDisplayManager::DeallocateTextures();
	TRndDisplayManager::ShutDown();
	TRndTextureProcedureManager::Deinitialize();
	TRndDynamicTextureManager::Deinitialize();
	TRndCameraState::ShutDown();
	TRndCamID::Shutdown();
	TRndVtxFormat::ShutDown();
	TRndMemImage::Shutdown();
	s_pendingDeadList.Reset();
	for (int j = 0; j < RND_DEFERRED_DEAD_LISTS; ++j)
		s_deleteList[j].Reset();
	TRndHeap::ShutdownPreAllocated();
	return true;
}









































// Returns false from the time OnDeactivate() has released the render targets until OnActivate() is called.
// BeginFrame() must not run then. The renderer deactivates itself when the Direct3D device was lost or a render
// target is missing.
bool TRndDeviceManager::IsActivated() // FUNCTION: SHH 0x11148300
{
	return s_bActivated;




}

// Returns the size in real pixels of the camera's viewport, or of the screen if it has no viewport.
void TRndDeviceManager::GetDisplayResolution(float& width, float& height, TRndCamera* pCamera) // FUNCTION: SHH 0x11148310
{
	TRectangle viewport;

	width = static_cast<float>(s_clientParams.m_screenWidth);
	height = static_cast<float>(s_clientParams.m_screenHeight);




	if (pCamera && pCamera->GetViewport(viewport))
	{
		width = viewport.width;
		height = viewport.height;
	}

}

// Same as GetDisplayResolution(), but in the virtual units that 2D drawing uses at every screen size.
void TRndDeviceManager::GetCanvasResolution(float& width, float& height, TRndCamera* pCamera) // FUNCTION: SHH 0x111483b0
{
	TRectangle viewport;

	width = static_cast<float>(s_clientParams.m_virtualWidth);
	height = static_cast<float>(s_clientParams.m_virtualHeight);




	if (pCamera && pCamera->GetViewport(viewport))
	{
		width = viewport.width * s_absToVirtualWidthScale;
		height = viewport.height * s_absToVirtualHeightScale;
	}


}

// Installs the test for whether something blocks the line between two points; no renderer code calls it.
void TRndDeviceManager::SetRayTraceCallback(bool (*pCallback)(const TVector&, const TVector&)) // FUNCTION: SHH 0x11148470
{
	RayTrace = pCallback;
}








// Sets the screen gamma from a slider value between -1 (darkest, gamma 0.7) and 1 (brightest, gamma 4), where 0
// means gamma 1. Values outside that range are clamped. The new gamma ramp is only queued here; the driver
// applies it later.
void TRndDeviceManager::SetGammaAdjustment(float adjNeg1To1) // FUNCTION: SHH 0x11148480
{
	if (adjNeg1To1 < -1.0)
	{
		adjNeg1To1 = -1.0f;
	}
	if (adjNeg1To1 > 1.0)
	{
		adjNeg1To1 = 1.0f;
	}
	if (adjNeg1To1 < 0.0)
	{
		s_gammaAdjustment = adjNeg1To1 * -1.0f * -0.3f;
	}
	else
	{
		s_gammaAdjustment = adjNeg1To1 * 3.0f;
	}

	TRndGammaRamp ramp(s_gammaAdjustment + 1.0f);
	TRndPlatformDriver::m_lastGammaRamp = ramp;
	TRndPlatformDriver::m_gammaRampChanged = true;
	s_lastGammaAdjNeg1To1 = adjNeg1To1;
}
// Returns the gamma ramp that was set last, even if the driver has not applied it yet.
void TRndDeviceManager::GetGammaRamp(TRndGammaRamp& output) // FUNCTION: SHH 0x11148570
{
	output = TRndPlatformDriver::m_lastGammaRamp;
}




















































































































































































































// Loads the shaders of the viewport effects, weather, texture operations, movies, scene agents and all
// materials except the single texture material, which LoadStartupShaders() has loaded before.
void TRndDeviceManager::LoadShaders() // FUNCTION: SHH 0x11148590
{
	TRndDisplayManager::LoadShaders();
	TRndMaterial_Specular::LoadShaders();
	TRndMaterial_BRDF::LoadShaders();
	TRndMaterial_DisplacedNormalMap::LoadShaders();
	TRndMaterial_DualNormalMap::LoadShaders();
	TRndMaterial_DualRibbonNormalMapWithBRDF::LoadShaders();
	TRndMaterial_DualTexturedNormalMap::LoadShaders();
	TRndMaterial_DualTexturedNormalMapWithBlendTexture::LoadShaders();
	TRndMaterial_DualTexturedReflCubeNormalMap::LoadShaders();
	TRndMaterial_DynamicWater::LoadShaders();
	TRndMaterial_GroundFog::LoadShaders();
	TRndMaterial_LerpMaskBRDF::LoadShaders();
	TRndMaterial_LerpMaskNormalMap::LoadShaders();
	TRndMaterial_LerpMaskNormalMapWithBRDF::LoadShaders();
	TRndMaterial_LerpMaskSkin::LoadShaders();
	TRndMaterial_LerpNormalMap::LoadShaders();
	TRndMaterial_LerpNormalMapWithBRDF::LoadShaders();
	TRndMaterial_Mirror::LoadShaders();
	TRndMaterial_NormalMap::LoadShaders();
	TRndMaterial_NormalMapWithBRDF::LoadShaders();
	TRndMaterial_NormalMapWithDualBRDF::LoadShaders();
	TRndMaterial_ReflCubeNormalMap::LoadShaders();
	TRndMaterial_ReflCubeNormalMapWithBRDF::LoadShaders();
	TRndMaterial_Skin::LoadShaders();
	TRndMaterial_TripleTexturedNormalMap::LoadShaders();
	TRndMaterial_UVsOpacityNormalMap::LoadShaders();
	TRndVFX::LoadShaders();
	TRndVFXCinemaFilters::LoadShaders();
	TRndVFXDepthOfField::LoadShaders();
	TRndVFXHeatHaze::LoadShaders();
	TRndWeatherFog::LoadShaders();
	TRndWeatherParticleFog::LoadShaders();
	TRndMaterial_IMM::LoadShaders();
	TRndMaterial_Particle::LoadShaders();
	TRndTextureOperator_BlendBlit::LoadShaders();
	TRndTextureOperator_RenderImmToTexture::LoadShaders();
	TRndTextureOperator_OverrideModelRenderToTexture::LoadShaders();
	TRndTextureProcedure_DynamicWater::LoadShaders();
	TRndMoviePlayer::LoadShaders();
	TRndRadianceAgent::LoadShaders();
	TRndVolumetricAgent::LoadShaders();
	TRndReflectionAgent::LoadShaders();



}
// Releases all shaders that LoadShaders() loaded.
void TRndDeviceManager::UnloadShaders() // FUNCTION: SHH 0x11148670
{
	TRndDisplayManager::UnloadShaders();
	TRndMaterial_Specular::UnloadShaders();
	TRndMaterial_BRDF::UnloadShaders();
	TRndMaterial_DisplacedNormalMap::UnloadShaders();
	TRndMaterial_DualNormalMap::UnloadShaders();
	TRndMaterial_DualRibbonNormalMapWithBRDF::UnloadShaders();
	TRndMaterial_DualTexturedNormalMap::UnloadShaders();
	TRndMaterial_DualTexturedNormalMapWithBlendTexture::UnloadShaders();
	TRndMaterial_DualTexturedReflCubeNormalMap::UnloadShaders();
	TRndMaterial_DynamicWater::UnloadShaders();
	TRndMaterial_GroundFog::UnloadShaders();
	TRndMaterial_LerpMaskBRDF::UnloadShaders();
	TRndMaterial_LerpMaskNormalMap::UnloadShaders();
	TRndMaterial_LerpMaskNormalMapWithBRDF::UnloadShaders();
	TRndMaterial_LerpMaskSkin::UnloadShaders();
	TRndMaterial_LerpNormalMap::UnloadShaders();
	TRndMaterial_LerpNormalMapWithBRDF::UnloadShaders();
	TRndMaterial_Mirror::UnloadShaders();
	TRndMaterial_NormalMap::UnloadShaders();
	TRndMaterial_NormalMapWithBRDF::UnloadShaders();
	TRndMaterial_NormalMapWithDualBRDF::UnloadShaders();
	TRndMaterial_ReflCubeNormalMap::UnloadShaders();
	TRndMaterial_ReflCubeNormalMapWithBRDF::UnloadShaders();
	TRndMaterial_Skin::UnloadShaders();
	TRndMaterial_TripleTexturedNormalMap::UnloadShaders();
	TRndMaterial_UVsOpacityNormalMap::UnloadShaders();
	TRndVFX::UnloadShaders();
	TRndVFXCinemaFilters::UnloadShaders();
	TRndVFXDepthOfField::UnloadShaders();
	TRndVFXHeatHaze::UnloadShaders();
	TRndWeatherFog::UnloadShaders();
	TRndWeatherParticleFog::UnloadShaders();
	TRndMaterial_IMM::UnloadShaders();
	TRndMaterial_Particle::UnloadShaders();
	TRndTextureOperator_BlendBlit::UnloadShaders();
	TRndTextureOperator_RenderImmToTexture::UnloadShaders();
	TRndTextureOperator_OverrideModelRenderToTexture::UnloadShaders();
	TRndTextureProcedure_DynamicWater::UnloadShaders();
	TRndMoviePlayer::UnloadShaders();
	TRndRadianceAgent::UnloadShaders();
	TRndVolumetricAgent::UnloadShaders();
	TRndReflectionAgent::UnloadShaders();



}
// Loads the single texture material's shaders; Init() does this before it loads all others.
void TRndDeviceManager::LoadStartupShaders() // FUNCTION: SHH 0x11148750
{
	TRndMaterial_SingleTexture::LoadShaders();
}

// Releases the shaders that LoadStartupShaders() loaded.
void TRndDeviceManager::UnloadStartupShaders() // FUNCTION: SHH 0x11148760
{
	TRndMaterial_SingleTexture::UnloadShaders();
}

// Does nothing and reports success; shader packs are not built here.
bool TRndDeviceManager::CreateShaderPak() // FUNCTION: SHH 0x11148770
{
	return true;
}
