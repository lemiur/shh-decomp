// flags: /Oi
#include "RndVFXHeatHaze.h"
#include "../system/RndCameraState.hpp"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../../../Standard/StdMathVector.h"
#include "../material/RndTexture.h"
#include "../../../Standard/StdSimple.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../Standard/StdFileName.h"
#include "../system/rndDeviceManager.h"
#include "../system/RndDisplayManager.h"

#pragma intrinsic(cos)

namespace
{
	unsigned int gs_shadersReferenceCounter;
	unsigned int gs_referenceCounter;
	TResource<TRndTexture> gs_pPerlinTexture;
	TRndVShader* gs_pVFXHeatHaze_VSPassThru;
	TRndPShader* gs_pVFXHeatHaze_PS;
	const float gs_turbulenceSpeed[] = { 0.07f, 0.02f, 0.02f, 0.03f };
	const float gs_octaveBlendWeightBases[] = { 0.1f, 0.15f, 0.35f, 0.62f };
}





































void TRndVFXHeatHaze::LoadShaders() // FUNCTION: SHH 0x1115f6d0
{
	if (gs_shadersReferenceCounter == 0)
	{
		gs_pVFXHeatHaze_VSPassThru = TRndShaderLib::GetVShaderByName("BFX_HeatHaze", "VS_Main");
		gs_pVFXHeatHaze_PS = TRndShaderLib::GetPShaderByName("BFX_HeatHaze", "PS_Main");
		++gs_shadersReferenceCounter;
	}

}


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


TRndVFXHeatHaze::~TRndVFXHeatHaze() // FUNCTION: SHH 0x1115f9a0
{
	Release();
}



void TRndVFXHeatHaze::PreCacheResources() // STUB: SHH 0x1115fa00 // The texture precache unwind funclet and temporary lifetime still differ.
{
	TFileName name("perlin2dnoise_octaves", LOWERCASE);
	TResourceManager* pRes = IStandard->base.pIF->Res();
	gs_pPerlinTexture.m_pResBase = pRes->PreCache(TIDString(name.GetFile(REMOVE_EXT)), RESOURCETYPE_TEXTURE, 0);
}



void TRndVFXHeatHaze::Initialize() // FUNCTION: SHH 0x1115faa0
{
	if (gs_referenceCounter == 0)
	{
		LoadShaders();
		gs_pPerlinTexture = TRndTexture::CreateFromAsset("perlin2dnoise_octaves");
	}
	++gs_referenceCounter;






}



void TRndVFXHeatHaze::Release() // FUNCTION: SHH 0x1115faf0
{
	if (--gs_referenceCounter == 0 && gs_pPerlinTexture.IsPtrValid())
	{
		TResourceManager* pRes = IStandard->base.pIF->Res();
		pRes->Unlock(gs_pPerlinTexture.GetResourceBase(), false, false);
		gs_pPerlinTexture = TResource<TRndTexture>::Null;
	}












}



void TRndVFXHeatHaze::PreRenderUpdateState() // FUNCTION: SHH 0x1115fb70
{
	AnimatePerlinParameters(TRndDeviceManager::GetTimeDeltaSecs());
	TRndDisplayManager::RequestBlurredBackBufferBands();





}



void TRndVFXHeatHaze::Render() // STUB: SHH 0x1115fba0 // Frame-buffer sampling and camera render-context setup remain incomplete.
{
	// The PC frame-buffer and camera context setup need recovery.

































































































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11160340 ??_ETRndVFXHeatHaze@@UAEPAXI@Z
