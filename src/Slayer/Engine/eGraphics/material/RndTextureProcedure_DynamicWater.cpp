#include "RndTextureProcedure_DynamicWater.h"
#include "RndDynamicTextureManager.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "StdMem_Track.h"

static unsigned int gs_ShaderReferenceCount;
static TRndPShader* gs_pUpdateWaterSimPixelShader;
static TRndPShader* gs_pInitializeTexturesPixelShader;
static TRndPShader* gs_pUpdateHeightmapPixelShader;
static TRndPShader* gs_pPerturbWaterPixelShader;

#include "../system/RndCameraState.hpp"
#include "../platform_specific/dx9/RndDriver_DX9.h"
#include "../platform_specific/dx9/RndProfile_DX9.hpp"
#include "StdStatistics.h"
#include "StdSimple.h"
#include "StdColor.h"






































TRndTextureProcedure_DynamicWater::TRndTextureProcedure_DynamicWater() // FUNCTION: SHH 0x11079900
	: TRndTextureProcedure(TYPE_DYNAMICWATER, 0, TIDString("UnNamed")), m_bInitialized(false),
	  m_TimeStep(1.0f / 60.0f), m_WaveSpeed(0.1f), m_WaterFriction(0.001f), m_VertexDisplacementScale(1.0f),
	  m_GravityDampening(0.995f), m_ReflectionDampening(1.0f), m_SimulationBounds(30.0f), m_SubframeCount(3),
	  m_waterSimTextureFormat(RND_PROCTEXTURE_FORMAT_64BITFLOAT_A16R16G16B16_512x512),
	  m_waterHeightfieldTextureFormat(RND_PROCTEXTURE_FORMAT_32BITFLOAT_R16_512x512),
	  m_pPreviousSimTexture(0), m_pCurrentSimTexture(0), m_pCurrentHeightmap(0), m_NumSplats(0)
{ m_pInitializingTexture = TRndTexture::CreateFromAsset("black"); m_pDampeningTexture = TRndTexture::CreateFromAsset("white"); }

TRndTextureProcedure_DynamicWater::~TRndTextureProcedure_DynamicWater() // FUNCTION: SHH 0x11079af0
{
	Release();
}



TRndTextureProcedure* TRndTextureProcedure_DynamicWater::CreateInstance() const // FUNCTION: SHH 0x11079b60
{
	TRndTextureProcedure_DynamicWater* pInstance = new TRndTextureProcedure_DynamicWater;
	CopyBase(this, pInstance);
	return pInstance;
}








void TRndTextureProcedure_DynamicWater::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x110798e0
{
	TRndTextureProcedure::XML_Serialize(formatter);
}




void TRndTextureProcedure_DynamicWater::SynchronizeForMultithreadingInternal() // FUNCTION: SHH 0x11079bf0
{
}











void TRndTextureProcedure_DynamicWater::SetSimulationTimeStep(float time) // FUNCTION: SHH 0x11079c00
{
	if (time != 0.0)
		m_TimeStep = 1.0f / 6.0f;
	else
		m_TimeStep = 0.0f;
}













void TRndTextureProcedure_DynamicWater::SetWaterFriction(float friction) // FUNCTION: SHH 0x11079c50
{
	m_WaterFriction = friction;
}

void TRndTextureProcedure_DynamicWater::SetGravityDampening(float gravity) // FUNCTION: SHH 0x11079c70
{
	m_GravityDampening = gravity;
}

void TRndTextureProcedure_DynamicWater::SetReflectionDampening(float reflection) // FUNCTION: SHH 0x11079c90
{
	m_ReflectionDampening = reflection;
}

void TRndTextureProcedure_DynamicWater::SetWaveSpeed(float waveSpeed) // FUNCTION: SHH 0x11079cb0
{
	m_WaveSpeed = waveSpeed;
}

void TRndTextureProcedure_DynamicWater::SetSimulationSubframeCount(int subframes) // FUNCTION: SHH 0x11079cd0
{
	m_SubframeCount = subframes < 1 ? 1 : (subframes > 6 ? 6 : subframes);
}


static void ClearSurface(TRndTexture* pDest) // STUB: SHH 0x11079de0 static ClearSurface // Recover both framebuffer lifetimes and render target restoration.
{
	TRndCameraState::PushCurrent(0);
	TRndCameraState::BeginContext(0, false);
	pDest->SetDiscardFlag();
	TRndCameraState::SetRenderTarget(TRndFrameBuffer(pDest, true), true);
	TRndCameraState::SetViewport(TRectangle(0.0f, 0.0f, pDest->Width(), pDest->Height()), false, 0.0f, 1.0f);
	enum { ClearAllColorTargets = 0xF };
	TRndDriver::ClearFrameBuffer(ClearAllColorTargets, TColor(0, 0, 0, 0), 0.0f, 0);
	TRndCameraState::EndContext();
	TRndCameraState::SetRenderTarget(TRndFrameBuffer(0, true), true);
	TRndCameraState::PopCurrent();
}








void TRndTextureProcedure_DynamicWater::SetControlTextures(TResource<TRndTexture> initializingTexture, TResource<TRndTexture> dampeningTexture) // FUNCTION: SHH 0x11079d20
{
	m_pInitializingTexture = initializingTexture;
	m_pDampeningTexture = dampeningTexture;
}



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

TRndTexture* TRndTextureProcedure_DynamicWater::GetCurrentHeightmap() // FUNCTION: SHH 0x1107a0b0
{
	return m_pCurrentHeightmap->GetTexture();
}



TRndTexture* TRndTextureProcedure_DynamicWater::GetCurrentSimulationTexture() // FUNCTION: SHH 0x1107a0d0
{
	return m_pCurrentSimTexture->GetTexture();
}



TRndTexture* TRndTextureProcedure_DynamicWater::GetPreviousSimulationTexture() // FUNCTION: SHH 0x1107a0f0
{
	return m_pPreviousSimTexture->GetTexture();
}












// STUB: SHH 0x1107a110 // Recover the simulation texture passes and shader bindings.



































































































































// STUB: SHH 0x1107a720 // Recover the heightmap pass and simulation texture bindings.















































void TRndTextureProcedure_DynamicWater::PeturbWater(TRndTextureProcedure_DynamicWater::Splat& newSplat) // STUB: SHH 0x1107a920 // Recover the splat queue's original assertion and temporary layout.
{
	if (m_TimeStep <= 0.0)
		return;








	ASSERTMSG(m_NumSplats < RND_TEXTUREPROCEDURE_DYNAMICWATER_MAXSPLATS, "Still too many splats!");
	if (m_NumSplats >= RND_TEXTUREPROCEDURE_DYNAMICWATER_MAXSPLATS)
		return;

	m_Splats[m_NumSplats++] = newSplat;
}























// STUB: SHH 0x1107aa20 // Recover splat rotation, projection, and draw submission.








































void TRndTextureProcedure_DynamicWater::ExecuteUpdate() // STUB: SHH 0x1107aeb0 // Recover the profiling and camera-context temporary lifetimes.
{
	if (!m_bInitialized)
		Init();
	if (!(m_TimeStep > 0.0))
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



bool TRndTextureProcedure_DynamicWater::SplatsAreAvailable() // FUNCTION: SHH 0x1107b0e0
{
	return m_NumSplats < RND_TEXTUREPROCEDURE_DYNAMICWATER_MAXSPLATS;
}

int TRndTextureProcedure_DynamicWater::GetNumSplats() // FUNCTION: SHH 0x1107b100
{
	return m_NumSplats;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1107b770 ??_GTRndTextureProcedure_DynamicWater@@UAEPAXI@Z
// FUNCTION: SHH 0x1107b720 ?XML_GetInstName@TRndTextureProcedure_DynamicWater@@UBEPBDXZ
// FUNCTION: SHH 0x1107b740 ?GetOutputTextureSlotCount@TRndTextureProcedure_DynamicWater@@MAEIXZ
// FUNCTION: SHH 0x1107b760 ?ExecuteVisible@TRndTextureProcedure_DynamicWater@@UAEXPAUTRndRenderable@@@Z
// STUB: SHH 0x1107b7b0 ?ClearFrameBuffer@TRndDriver@@SAXIUTColor@@MI@Z // Recover the DX9 per-target clear and render-target flag handling.
// STUB: SHH 0x1107ba40 ?BeginGPUSample@TRndProfile@@SAXPBD@Z // Recover the GPU profiler's DX9 counter and begin marker handling.
// STUB: SHH 0x1107bb80 ?EndGPUSample@TRndProfile@@SAXXZ // Recover the GPU profiler's DX9 counter and end marker handling.
