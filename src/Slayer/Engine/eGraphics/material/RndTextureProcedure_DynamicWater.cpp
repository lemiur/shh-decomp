#include "RenderAPI.h"
#include "StdDynArray.hpp"
#include "RndTextureProcedure_DynamicWater.h"
#include "RndDynamicTextureManager.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "StdMem_Track.h"
static unsigned int gs_ShaderReferenceCount;
static TRndPShader* gs_pUpdateWaterSimPixelShader = 0;
static TRndPShader* gs_pInitializeTexturesPixelShader = 0;
static TRndPShader* gs_pUpdateHeightmapPixelShader = 0;
static TRndPShader* gs_pPerturbWaterPixelShader = 0;

#include "System/RndCameraState.hpp"
#include "../platform_specific/dx9/RndDriver_DX9.h"
#include "../platform_specific/dx9/RndProfile_DX9.hpp"
#include "StdStatistics.h"
#include "StdSimple.h"
#include "StdColor.h"
#include "../ViewportFX/RndVFXManager.h"
#include "Scene/RndCamera.hpp"
#include "../platform_specific/dx9/RndStateStack_DX9.hpp"
#include "Geometry/rndModel.h"
#include "StdContainerManager.h"
static TRndCamera gs_Cam(RND_CAMERA_2D);
// Has no settings of its own; the base class does not read or write any either.
void TRndTextureProcedure_DynamicWater::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x110798e0
{
	TRndTextureProcedure::XML_Serialize(formatter);
}
























// Starts with default wave settings and an all-white dampening texture, which weakens no waves. The shaders and
// the simulation textures are only acquired by the first ExecuteUpdate().
TRndTextureProcedure_DynamicWater::TRndTextureProcedure_DynamicWater() // FUNCTION: SHH 0x11079900
	: TRndTextureProcedure(TYPE_DYNAMICWATER, 0, TIDString("UnNamed")), m_bInitialized(false),
	  m_TimeStep(1.0f / 60.0f), m_WaveSpeed(0.1f), m_WaterFriction(0.001f), m_VertexDisplacementScale(1.0f),
	  m_GravityDampening(0.995f), m_ReflectionDampening(1.0f), m_SimulationBounds(30.0f), m_SubframeCount(3),
	  m_waterSimTextureFormat(RND_PROCTEXTURE_FORMAT_64BITFLOAT_A16R16G16B16_512x512),
	  m_waterHeightfieldTextureFormat(RND_PROCTEXTURE_FORMAT_32BITFLOAT_R16_512x512),
	  m_pPreviousSimTexture(0), m_pCurrentSimTexture(0), m_pCurrentHeightmap(0), m_NumSplats(0)
{ m_pInitializingTexture = TRndTexture::CreateFromAsset("black"); m_pDampeningTexture = TRndTexture::CreateFromAsset("white"); }
// Gives the simulation textures back and releases the shaders.
TRndTextureProcedure_DynamicWater::~TRndTextureProcedure_DynamicWater() // FUNCTION: SHH 0x11079af0
{
	Release();
}

// Creates a new water simulation with the same name. The wave settings are not copied; they start with their
// default values.
TRndTextureProcedure* TRndTextureProcedure_DynamicWater::CreateInstance() const // FUNCTION: SHH 0x11079b60
{
	TRndTextureProcedure_DynamicWater* pInstance = new TRndTextureProcedure_DynamicWater;
	CopyBase(this, pInstance);
	return pInstance;
}















// Does nothing.
void TRndTextureProcedure_DynamicWater::SynchronizeForMultithreadingInternal() // FUNCTION: SHH 0x11079bf0
{
}









// Pauses the simulation when time is 0 and lets it run otherwise. The length of the step has no effect on the
// waves; any other value than 0 is stored as 1/6.
void TRndTextureProcedure_DynamicWater::SetSimulationTimeStep(float time) // FUNCTION: SHH 0x11079c00
{
	if (time != 0.0)
		m_TimeStep = 1.0f / 6.0f;
	else
		m_TimeStep = 0.0f;
}












// Sets the fraction of its speed that a wave loses in each step: 0 for none, 1 for all of it.
void TRndTextureProcedure_DynamicWater::SetWaterFriction(float friction) // FUNCTION: SHH 0x11079c50
{
	m_WaterFriction = friction;
}
// Sets the factor that scales the wave height in each step; the further below 1, the faster waves sink.
void TRndTextureProcedure_DynamicWater::SetGravityDampening(float gravity) // FUNCTION: SHH 0x11079c70
{
	m_GravityDampening = gravity;
}
// Has no effect on the waves: the value is sent to the simulation shader, which does not use it.
void TRndTextureProcedure_DynamicWater::SetReflectionDampening(float reflection) // FUNCTION: SHH 0x11079c90
{
	m_ReflectionDampening = reflection;
}
// Sets how strongly each point is pulled towards the height of its neighbors, and so how fast waves spread.
void TRndTextureProcedure_DynamicWater::SetWaveSpeed(float waveSpeed) // FUNCTION: SHH 0x11079cb0
{
	m_WaveSpeed = waveSpeed;
}
// Sets how many simulation steps each update runs; the value is limited to 1 to 6.
void TRndTextureProcedure_DynamicWater::SetSimulationSubframeCount(int subframes) // FUNCTION: SHH 0x11079cd0
{
	m_SubframeCount = subframes < 1 ? 1 : (subframes > 6 ? 6 : subframes);
}

// Sets all channels of a texture to 0.
static void ClearSurface(TRndTexture* pDest) // FUNCTION: SHH 0x11079de0 static ClearSurface
{
	TRndCameraState::PushCurrent(0);
	TRndCameraState::BeginContext(0, false);
	pDest->SetDiscardFlag();
	TRndFrameBuffer fb(pDest, true);
	TRndCameraState::SetRenderTarget(fb, true);
	TRndCameraState::SetViewport(TRectangle(0.0f, 0.0f, pDest->Width(), pDest->Height()), false, 0.0f, 1.0f);
	enum { ClearAllColorTargets = 0xF };
	TRndDriver::ClearFrameBuffer(ClearAllColorTargets, TColor(0, 0, 0, 0), 0.0f, 0);
	TRndCameraState::EndContext();
	TRndCameraState::SetRenderTarget(NULL, true);
	TRndCameraState::PopCurrent();
}





// Sets the texture that weakens waves where its red channel is dark. The initializing texture is stored but
// never used.
void TRndTextureProcedure_DynamicWater::SetControlTextures(TResource<TRndTexture> initializingTexture, TResource<TRndTexture> dampeningTexture) // FUNCTION: SHH 0x11079d20
{
	m_pInitializingTexture = initializingTexture;
	m_pDampeningTexture = dampeningTexture;
}

// Loads the shaders and acquires the simulation textures and the height map, with the water at rest. Does
// nothing when that has already been done.
void TRndTextureProcedure_DynamicWater::Init() // FUNCTION: SHH 0x11079d40
{
	if (m_bInitialized)
		return;
	m_bInitialized = true;
	LoadShaders();
	m_pPreviousSimTexture = TRndDynamicTextureManager::AcquireTexture(m_waterSimTextureFormat);
	m_pCurrentSimTexture = TRndDynamicTextureManager::AcquireTexture(m_waterSimTextureFormat);
	ClearSurface(m_pPreviousSimTexture->GetTexture());
	ClearSurface(m_pCurrentSimTexture->GetTexture());
	m_pCurrentHeightmap = TRndDynamicTextureManager::AcquireTexture(m_waterHeightfieldTextureFormat);
}






// Gives the simulation textures and the height map back to the texture manager and releases the shaders. Does
// nothing before Init().
void TRndTextureProcedure_DynamicWater::Release() // FUNCTION: SHH 0x11079f30
{
	if (!m_bInitialized)
		return;
	m_bInitialized = false;
	if (m_pPreviousSimTexture)
		TRndDynamicTextureManager::ReleaseTexture(m_pPreviousSimTexture);
	if (m_pCurrentSimTexture)
		TRndDynamicTextureManager::ReleaseTexture(m_pCurrentSimTexture);
	if (m_pCurrentHeightmap)
		TRndDynamicTextureManager::ReleaseTexture(m_pCurrentHeightmap);
	UnloadShaders();
}





// Loads the water shaders for the first user and counts the others.
void TRndTextureProcedure_DynamicWater::LoadShaders() // FUNCTION: SHH 0x11079fa0
{
	if (gs_ShaderReferenceCount == 0)
	{
		gs_pUpdateWaterSimPixelShader = TRndShaderLib::GetPShaderByName("Water", "PS_UpdateWaterSim");
		gs_pInitializeTexturesPixelShader = TRndShaderLib::GetPShaderByName("Water", "PS_InitializeTextures");
		gs_pUpdateHeightmapPixelShader = TRndShaderLib::GetPShaderByName("Water", "PS_UpdateHeightmap");
		gs_pPerturbWaterPixelShader = TRndShaderLib::GetPShaderByName("Water", "PS_PerturbWater");
	}
	++gs_ShaderReferenceCount;
}


// Gives up one use of the water shaders; the last one releases them.
void TRndTextureProcedure_DynamicWater::UnloadShaders() // FUNCTION: SHH 0x1107a020
{




	ASSERT(gs_ShaderReferenceCount >= 0);
	if (--gs_ShaderReferenceCount == 0)
	{
		TRndShaderLib::ReleasePShader(gs_pUpdateWaterSimPixelShader);
		TRndShaderLib::ReleasePShader(gs_pInitializeTexturesPixelShader);
		TRndShaderLib::ReleasePShader(gs_pUpdateHeightmapPixelShader);
		TRndShaderLib::ReleasePShader(gs_pPerturbWaterPixelShader);
	}
}
// Returns the height map. It exists only after the first ExecuteUpdate().
TRndTexture* TRndTextureProcedure_DynamicWater::GetCurrentHeightmap() // FUNCTION: SHH 0x1107a0b0
{
	return m_pCurrentHeightmap->GetTexture();
}

// Returns the latest simulation texture, with the surface normal in RGB and the wave height in alpha. It exists
// only after the first ExecuteUpdate().
TRndTexture* TRndTextureProcedure_DynamicWater::GetCurrentSimulationTexture() // FUNCTION: SHH 0x1107a0d0
{
	return m_pCurrentSimTexture->GetTexture();
}

// Returns the simulation texture of the step before the latest one. It exists only after the first
// ExecuteUpdate().
TRndTexture* TRndTextureProcedure_DynamicWater::GetPreviousSimulationTexture() // FUNCTION: SHH 0x1107a0f0
{
	return m_pPreviousSimTexture->GetTexture();
}










// Runs one step of the wave simulation: computes the new height and surface normal of every point from the last
// two states. The result becomes the current state, and the oldest texture is given back.
void TRndTextureProcedure_DynamicWater::UpdateSimTextures() // FUNCTION: SHH 0x1107a110
{

	TRndDynamicTexture* pRenderTarget = TRndDynamicTextureManager::AcquireTexture(m_waterSimTextureFormat);

	{

		TRndCameraState::PushCurrent(0);
		TRndCameraState::BeginContext(0, false);


		pRenderTarget->GetTexture()->SetDiscardFlag();


		TRndCameraState::SetRenderTarget(TRndFrameBuffer(pRenderTarget->GetTexture(), true), true);


		TRndDriver::SetTexture(0, m_pCurrentSimTexture->GetTexture());
		TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSU, 1);
		TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSV, 1);
		TRndDriver::SetSamplerState(0, RND_SMP_MIPFILTER, 0);
		TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, 1);
		TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, 1);


		TRndDriver::SetTexture(1, m_pPreviousSimTexture->GetTexture());
		TRndDriver::SetSamplerState(1, RND_SMP_ADDRESSU, 1);
		TRndDriver::SetSamplerState(1, RND_SMP_ADDRESSV, 1);
		TRndDriver::SetSamplerState(1, RND_SMP_MIPFILTER, 0);
		TRndDriver::SetSamplerState(1, RND_SMP_MAGFILTER, 1);
		TRndDriver::SetSamplerState(1, RND_SMP_MINFILTER, 1);


		if (m_pDampeningTexture.IsPtrValid())
			TRndDriver::SetTexture(2, m_pDampeningTexture.GetPtr());
		TRndDriver::SetSamplerState(2, RND_SMP_ADDRESSU, 1);
		TRndDriver::SetSamplerState(2, RND_SMP_ADDRESSV, 1);
		TRndDriver::SetSamplerState(2, RND_SMP_MIPFILTER, 0);
		TRndDriver::SetSamplerState(2, RND_SMP_MAGFILTER, 2);
		TRndDriver::SetSamplerState(2, RND_SMP_MINFILTER, 2);


		TRndDriver::BlendEnable_Set(false);
		TRndDriver::AlphaTestEnable_Set(false);
		TRndDriver::CullMode_Set(1);
		TRndDriver::DepthFunc_Set(8);


		TRndDriver::SetPixelShader(gs_pUpdateWaterSimPixelShader);


		float invRenderTargetWidthHeight[2];

		invRenderTargetWidthHeight[0] = 1.0 / (float)pRenderTarget->GetTexture()->Width();
		invRenderTargetWidthHeight[1] = 1.0 / (float)pRenderTarget->GetTexture()->Height();

		TRndDriver::SetPixelShaderConstant(0x68, invRenderTargetWidthHeight, 0, 1, 1);




		float verletFriction[2];

		verletFriction[0] = 2.0 - m_WaterFriction;
		verletFriction[1] = 1.0 - m_WaterFriction;

		TRndDriver::SetPixelShaderConstant(0x69, verletFriction, 0, 1, 1);

		float temp = m_GravityDampening;
		TRndDriver::SetPixelShaderConstant(0x6a, &temp, 0, 1, 1);

		temp = 1.0 - m_ReflectionDampening;
		temp = (temp < 0.0) ? 0.0f : ((temp > 1.0) ? 1.0f : temp);
		TRndDriver::SetPixelShaderConstant(0x6b, &temp, 0, 1, 1);

		TRndDriver::SetPixelShaderConstant(0x6c, &m_WaveSpeed, 0, 1, 1);

		temp = m_TimeStep / m_SubframeCount;
		TRndDriver::SetPixelShaderConstant(0x6d, &temp, 0, 1, 1);

		static const float normalHeightScale = 18.0f;
		TRndDriver::SetPixelShaderConstant(0x70, &normalHeightScale, 0, 1, 1);

		static const float normalHeightClamp = 0.5f;
		TRndDriver::SetPixelShaderConstant(0x71, &normalHeightClamp, 0, 1, 1);

		static const float normalWidth = 1.0f;
		TRndDriver::SetPixelShaderConstant(0x73, &normalWidth, 0, 1, 1);


		static const float scrollSpeed = 0.0f;
		float wind[2];
		wind[0] = scrollSpeed;
		wind[1] = scrollSpeed;

		TRndDriver::SetPixelShaderConstant(0x74, wind, 0, 1, 1);





		static float noiseClampingParameters[3] = { 0.1f, 0.15f, 0.02f };

		TRndDriver::SetPixelShaderConstant(0x6f, noiseClampingParameters, 0, 1, 1);

		TRndDriver::SetPixelShaderConstant(0x72, &m_SimulationBounds, 0, 1, 1);


		TRndDriver::DepthTest_Set(false, false);


		TRndDriver::ColorWrite_Set(0, 0xf);


		TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);


		TRndCameraState::EndContext();
		TRndCameraState::SetRenderTarget(NULL, true);
		TRndCameraState::PopCurrent();


		TRndDynamicTextureManager::ReleaseTexture(m_pPreviousSimTexture);


		m_pPreviousSimTexture = m_pCurrentSimTexture;
		m_pCurrentSimTexture = pRenderTarget;
	}
}

// Copies the wave heights from the current simulation texture into the height map, multiplied by the
// displacement scale.
void TRndTextureProcedure_DynamicWater::UpdateHeightmap() // FUNCTION: SHH 0x1107a720
{
	TRndCameraState::PushCurrent(0);
	TRndCameraState::BeginContext(0, false);

	TRndDriver::SetTexture(0, m_pCurrentSimTexture->GetTexture());
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSU, 3);
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSV, 3);
	TRndDriver::SetSamplerState(0, RND_SMP_MIPFILTER, 0);
	TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, 1);
	TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, 1);

	m_pCurrentHeightmap->GetTexture()->SetDiscardFlag();
	TRndCameraState::SetRenderTarget(m_pCurrentHeightmap->GetTexture(), true);


	TRndDriver::BlendEnable_Set(false);
	TRndDriver::AlphaTestEnable_Set(false);
	TRndDriver::CullMode_Set(1);
	TRndDriver::DepthFunc_Set(8);
	TRndDriver::SetPixelShader(gs_pUpdateHeightmapPixelShader);
	TRndDriver::SetPixelShaderConstant(0x6e, &m_VertexDisplacementScale, 0, 1, 1);
	TRndDriver::DepthTest_Set(false, false);
	TRndDriver::ColorWrite_Set(0, 0xf);
	TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
	TRndCameraState::EndContext();
	TRndCameraState::SetRenderTarget(NULL, true);
	TRndCameraState::PopCurrent();
}

















// Queues a disturbance of the water for the next update. It is ignored while the simulation is paused or when
// 64 are already waiting.
void TRndTextureProcedure_DynamicWater::PeturbWater(TRndTextureProcedure_DynamicWater::Splat& newSplat) // FUNCTION: SHH 0x1107a920
{
	if (m_TimeStep <= 0.0)
		return;












	ASSERTMSG(m_NumSplats < RND_TEXTUREPROCEDURE_DYNAMICWATER_MAXSPLATS, "Still too many splats!");
	if (m_NumSplats >= RND_TEXTUREPROCEDURE_DYNAMICWATER_MAXSPLATS)
		return;

	Splat& splat = m_Splats[m_NumSplats];
	splat = newSplat;
	++m_NumSplats;
}




















// Projects one splat texture onto the water model and blends its alpha into the wave height of the current
// simulation texture. The splat's magnitude has no effect on the waves: it only scales the red channel, which
// the simulation does not read. Skips splats whose texture or model is not loaded.
void TRndTextureProcedure_DynamicWater::PeturbWaterPrivate(TRndTextureProcedure_DynamicWater::Splat& splat) // FUNCTION: SHH 0x1107aa20
{
	if (!splat.m_pSplatTexture.IsPtrValid())
		return;
	if (!splat.model.IsPtrValid())
		return;
	if (!(splat.model.GetResourceBase()->m_flags & RESOURCEFLAG_IN_MEMORY))
		return;

	m_projectionOperator.m_Texture = splat.m_pSplatTexture.GetPtr();
	TRndCamera* gs_pCam = &gs_Cam;
	gs_pCam->SetViewport(TRectangle(0.0f, 0.0f, (float)splat.m_pSplatTexture->Width(), (float)splat.m_pSplatTexture->Height()));
	gs_pCam->SetLookAtMatrix(splat.position, splat.position + splat.direction);
	gs_pCam->SetFOV(splat.width);
	m_projectionOperator.m_ProjectionMatrix = gs_pCam->GetShaderTextureMatrix();
	m_projectionOperator.m_TintColor.r = splat.magnitude;
	m_projectionOperator.m_Model = splat.model.GetPtr();

	static TArray<int> meshIndices;
	static TArray<int> materialIndices;
	TStdContainerManager::GetInstance()->Register(&meshIndices);
	TStdContainerManager::GetInstance()->Register(&materialIndices);
	meshIndices.Clear();
	if (splat.meshID != -1)
		meshIndices.Push(splat.meshID);
	m_projectionOperator.ExecuteBatch(meshIndices, materialIndices);
}











// Runs the simulation for one update: applies all queued splats before each step, then refreshes the height map
// and empties the queue. The first call also sets up the shaders and textures; while the simulation is paused,
// nothing else happens.
void TRndTextureProcedure_DynamicWater::ExecuteUpdate() // FUNCTION: SHH 0x1107aeb0
{
	if (!m_bInitialized)
		Init();
	if (m_TimeStep <= 0.0)
		return;

	static TStatisticsManager::TStatisticsNode* pStat;
	static TIDString statName("Water Simulation Update");
	pStat = TStatisticsManager::Increment(pStat, statName, ESTATCATEGORY_RENDER_WATERSIMULATIONS, 1);
	int numSplats = m_NumSplats;
	for (int i = 0; i < m_SubframeCount; ++i)
	{
		TRndProfile::BeginGPUSample("Dynamic Water Splats");
		if (numSplats > 0)
		{
			m_projectionOperator.m_RenderTarget = m_pCurrentSimTexture;
			m_projectionOperator.m_BlendType = RND_FINALBLEND_ALPHA;
			m_projectionOperator.m_TintColor.g = 0.0f;
			m_projectionOperator.m_TintColor.b = 0.0f;
			m_projectionOperator.m_TintColor.a = 1.0f;
			m_projectionOperator.BeginBatch();
			for (unsigned int j = 0; j < static_cast<unsigned int>(numSplats); ++j)
				PeturbWaterPrivate(m_Splats[j]);
			m_projectionOperator.EndBatch();
		}
		TRndProfile::EndGPUSample();
		TRndProfile::BeginGPUSample("Dynamic Water Sim");
		UpdateSimTextures();
		TRndProfile::EndGPUSample();
	}
	TRndProfile::BeginGPUSample("Dynamic Water Vertex Texture Copy");
	UpdateHeightmap();
	TRndProfile::EndGPUSample();
	m_NumSplats = 0;
}
























// Returns the simulation texture for output slot 0, the height map for slot 1, and 0 for any other slot.
TRndDynamicTexture* TRndTextureProcedure_DynamicWater::GetOutputTextureInternal(int slotIndex) // FUNCTION: SHH 0x1107b0a0
{
	switch (slotIndex)
	{
	case PixelTextureOutput:
		return m_pCurrentSimTexture;
		break;
	case VertexTextureOutput:
		return m_pCurrentHeightmap;
	}
	return 0;
}


// Returns whether the queue has room for another splat; it holds 64.
bool TRndTextureProcedure_DynamicWater::SplatsAreAvailable() // FUNCTION: SHH 0x1107b0e0
{
	return m_NumSplats < RND_TEXTUREPROCEDURE_DYNAMICWATER_MAXSPLATS;
}
// Returns the number of splats that wait for the next update.
int TRndTextureProcedure_DynamicWater::GetNumSplats() // FUNCTION: SHH 0x1107b100
{
	return m_NumSplats;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1107b770 ??_GTRndTextureProcedure_DynamicWater@@UAEPAXI@Z
// FUNCTION: SHH 0x1107b720 ?XML_GetInstName@TRndTextureProcedure_DynamicWater@@UBEPBDXZ
// FUNCTION: SHH 0x1107b740 ?GetOutputTextureSlotCount@TRndTextureProcedure_DynamicWater@@MAEIXZ
// FUNCTION: SHH 0x1107b760 ?ExecuteVisible@TRndTextureProcedure_DynamicWater@@UAEXPAUTRndRenderable@@@Z
// FUNCTION: SHH 0x1107b7b0 ?ClearFrameBuffer@TRndDriver@@SAXIUTColor@@MI@Z
// FUNCTION: SHH 0x1107ba40 ?BeginGPUSample@TRndProfile@@SAXPBD@Z
// FUNCTION: SHH 0x1107bb80 ?EndGPUSample@TRndProfile@@SAXXZ
