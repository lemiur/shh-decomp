#include "RenderAPI.h"
#include "../material/RndMaterial.hpp"
#include "RndVFXHeatHaze.h"
#include "System/RndCameraState.hpp"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../../../Standard/StdMathVector.h"
#include "../material/RndTexture.h"
#include "../../../Standard/StdSimple.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../Standard/StdFileName.h"
#include "../system/rndDeviceManager.h"
#include "System/RndDisplayManager.h"
#include "Scene/RndCamera.hpp"
#pragma intrinsic(cos)
#include "../platform_specific/dx9/RndProfile_DX9.hpp"
namespace
{
	unsigned int gs_shadersReferenceCounter;
	unsigned int gs_referenceCounter;
	TResource<TRndTexture> gs_pPerlinTexture;
	TRndPShader* gs_pVFXHeatHaze_PS = 0;
	TRndVShader* gs_pVFXHeatHaze_VSPassThru = 0;
	const float gs_turbulenceSpeed[] = { 0.07f, 0.02f, 0.02f, 0.03f };
	const float gs_octaveBlendWeightBases[] = { 0.1f, 0.15f, 0.35f, 0.62f };
}


































// Looks up the heat haze shaders on the first call only. The counter is never lowered, so the shaders are not
// loaded again after UnloadShaders().
void TRndVFXHeatHaze::LoadShaders() // FUNCTION: SHH 0x1115f6d0
{
	if (gs_shadersReferenceCounter == 0)
	{
		gs_pVFXHeatHaze_VSPassThru = TRndShaderLib::GetVShaderByName("BFX_HeatHaze", "VS_Main");
		gs_pVFXHeatHaze_PS = TRndShaderLib::GetPShaderByName("BFX_HeatHaze", "PS_Main");
		++gs_shadersReferenceCounter;
	}

}

// Releases the heat haze shaders; LoadShaders() does not load them again afterwards.
void TRndVFXHeatHaze::UnloadShaders() // FUNCTION: SHH 0x1115f720
{
	if (gs_pVFXHeatHaze_VSPassThru)
	{
		TRndShaderLib::ReleaseVShader(gs_pVFXHeatHaze_VSPassThru);
		gs_pVFXHeatHaze_VSPassThru = 0;
	}
	if (gs_pVFXHeatHaze_PS)
	{
		TRndShaderLib::ReleasePShader(gs_pVFXHeatHaze_PS);
		gs_pVFXHeatHaze_PS = 0;
	}

}

// Moves the noise patterns of the haze on by elapsedTime seconds, so that the air seems to flow.
void TRndVFXHeatHaze::AnimatePerlinParameters(float elapsedTime) // FUNCTION: SHH 0x1115f770
{
	for (int i = 0; i < HEATHAZE_NUMBEROFPERLINOCTAVES; ++i)
	{
		float phaseOffset = float(i) / HEATHAZE_NUMBEROFPERLINOCTAVES * 2.0f * 3.1415927f;
		m_OctaveBlendWeights[i] = m_OctaveBlendWeightBases[i];
		m_TurbulencePhase[i] += m_TurbulanceSpeed[i] * elapsedTime * m_speedMultiplier;
		m_Turbulance[i][0] = (float)cos(float(phaseOffset + m_TurbulencePhase[i]));
		m_Turbulance[i][1] = phaseOffset + m_TurbulencePhase[i];
	}






}

// Starts with the default distortion strength, falloff and speed, and with fixed settings for each layer of
// noise.
TRndVFXHeatHaze::TRndVFXHeatHaze() // FUNCTION: SHH 0x1115f880
{
	m_distanceFalloffExponent = 1.6f;
	m_pixelDistortionRange = 5.0f;
	m_speedMultiplier = 10.0f;
	m_PerlinUVScale = 2.0f;
	m_skyboxBlendFactor = 1.0f;
	m_type = RND_VFX_HEATHAZE;

	for (unsigned int i = 0; i < HEATHAZE_NUMBEROFPERLINOCTAVES; ++i)
		m_TurbulanceSpeed[i] = gs_turbulenceSpeed[i];
	for (unsigned int j = 0; j < HEATHAZE_NUMBEROFPERLINOCTAVES; ++j)
	{
		m_OctaveBlendWeightBases[j] = gs_octaveBlendWeightBases[j];
		m_TurbulencePhase[j] = 0.0f;
		m_Turbulance[j][0] = 0.0f;
		m_Turbulance[j][1] = 0.0f;
	}











}

// Gives up this effect's use of the noise texture.
TRndVFXHeatHaze::~TRndVFXHeatHaze() // FUNCTION: SHH 0x1115f9a0
{
	Release();
}


// Preloads the noise texture, so that the game does not stall when the haze first appears.
void TRndVFXHeatHaze::PreCacheResources() // FUNCTION: SHH 0x1115fa00
{
	IStandard->base.pIF->Res()->PreCache(gs_pPerlinTexture, "perlin2dnoise_octaves", RESOURCETYPE_TEXTURE, 0);


}

// Counts a user of the effect; the first one loads the shaders and the noise texture. Must be called before the
// haze can be drawn.
void TRndVFXHeatHaze::Initialize() // FUNCTION: SHH 0x1115faa0
{
	if (gs_referenceCounter == 0)
	{
		LoadShaders();
		gs_pPerlinTexture = TRndTexture::CreateFromAsset("perlin2dnoise_octaves");
	}
	++gs_referenceCounter;






}


// Gives up one use of the noise texture, and unlocks it for the last user. The shaders stay loaded.
void TRndVFXHeatHaze::Release() // FUNCTION: SHH 0x1115faf0
{
	if (--gs_referenceCounter == 0 && gs_pPerlinTexture.IsPtrValid())
	{
		TResourceManager* pRes = IStandard->base.pIF->Res();
		pRes->Unlock(gs_pPerlinTexture.GetResourceBase(), false, false);
		gs_pPerlinTexture = TResource<TRndTexture>::Null;
	}












}


// Moves the haze on by one frame, and asks for the blurred copy of the back buffer that Render() reads.
void TRndVFXHeatHaze::PreRenderUpdateState() // FUNCTION: SHH 0x1115fb70
{
	AnimatePerlinParameters(TRndDeviceManager::GetTimeDeltaSecs());
	TRndDisplayManager::RequestBlurredBackBufferBands();





}

// Draws the shimmering air over the whole screen: a blurred copy of the image, shifted by animated noise. The
// haze is stronger for distant parts of the scene. Needs a current camera and the noise texture.
void TRndVFXHeatHaze::Render() // FUNCTION: SHH 0x1115fba0
{
	if (!TRndCameraState::GetCurrent() || !gs_pPerlinTexture.IsPtrValid())
		return;

	TRndCameraState::PushCurrent(TRndCameraState::GetCurrent());
	TRndCameraState::BeginContext(0, false);
	TRndCameraState::SetRenderTarget(TRndFrameBuffer(TRndDisplayManager::GetBackBufferRenderTarget()), true);

	TRndDriver::SetVertexShader(gs_pVFXHeatHaze_VSPassThru);
	TRndDriver::SetPixelShader(gs_pVFXHeatHaze_PS);

	TRndMaterial::SetTexture2D(0, gs_pPerlinTexture.GetPtr(), RND_UVADDRESS_WRAP, RND_UVADDRESS_WRAP);
	TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_POINT);
	TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_POINT);
	TRndDriver::SetSamplerState(0, RND_SMP_MIPFILTER, D3DTEXF_NONE);
	TRndTexture* pDepthBuffer = TRndDisplayManager::GetDefaultDepthBuffer();
	TRndDriver::SetDepthTexture(1, pDepthBuffer, false);
	TRndMaterial::SetTexture2D(2, TRndDisplayManager::GetBlurredBackBuffer(0), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);

	float depthCoefficients[4];
	TRndCameraState::GetDepthCoefficients(depthCoefficients[0], depthCoefficients[1], depthCoefficients[2], depthCoefficients[3]);
	TRndDriver::SetPixelShaderConstant(104, depthCoefficients, 0, 1, 1);

	TRndDriver::SetPixelShaderVPOSToUVScaleConstant(105, TRndDisplayManager::GetBackBufferRenderTarget()->Height(),
		TRndDisplayManager::GetBackBufferRenderTarget()->Width(), TRndDisplayManager::GetBackBufferRenderTarget()->Height());

	float octaveOffsets0[4];
	octaveOffsets0[0] = m_Turbulance[0][0];
	octaveOffsets0[1] = m_Turbulance[1][0];
	octaveOffsets0[2] = m_Turbulance[2][0];
	octaveOffsets0[3] = m_Turbulance[3][0];
	TRndDriver::SetPixelShaderConstant(106, octaveOffsets0, 0, 1, 1);

	float octaveOffsets1[4];
	octaveOffsets1[0] = m_Turbulance[0][1];
	octaveOffsets1[1] = m_Turbulance[1][1];
	octaveOffsets1[2] = m_Turbulance[2][1];
	octaveOffsets1[3] = m_Turbulance[3][1];
	TRndDriver::SetPixelShaderConstant(107, octaveOffsets1, 0, 1, 1);

	TRndDriver::SetPixelShaderConstant(108, m_OctaveBlendWeights, 0, 1, 1);

	float miscParameters[4];
	miscParameters[0] = m_distanceFalloffExponent;
	miscParameters[1] = m_pixelDistortionRange;
	miscParameters[2] = m_skyboxBlendFactor;
	miscParameters[3] = TRndCameraState::GetCurrent()->GetFarClip();
	TRndDriver::SetPixelShaderConstant(109, miscParameters, 0, 1, 1);

	TMatrix4 worldMatrix;
	const TVector& eyePos = TRndCameraState::GetCurrent()->GetMatrix().rl;
	worldMatrix.Identity();
	worldMatrix.GetTranslation() = eyePos;
	TRndCameraState::SetWorldMtx(&worldMatrix);
	TRndDriver::SetVertexShaderConstant(0, (const float*)&TRndCameraState::GetShaderScreenMatrix(), 0, 1, 4);

	TRndDriver::RenderStates_SetToDefault();
	TRndDriver::CullMode_Set(D3DCULL_NONE);
	TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);
	TRndDriver::DepthTest_Set(false, false);
	TRndDriver::BlendEnable_Set(true);
	TRndDriver::BlendFunc_Set(D3DBLEND_SRCALPHA, D3DBLENDOP_ADD, D3DBLEND_INVSRCALPHA, D3DBLEND_ONE, D3DBLENDOP_ADD, D3DBLEND_ZERO);

	TRndProfile::BeginGPUSample("TRndVFXHeatHaze");
	DrawQuad(0.0f, 0.0f, m_PerlinUVScale, m_PerlinUVScale);
	TRndProfile::EndGPUSample();

	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();






























}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11160340 ??_ETRndVFXHeatHaze@@UAEPAXI@Z
