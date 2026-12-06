#include "RndVolumetricAgent.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../system/RndRenderTargetGroup.h"
#include "../system/RndDisplayManager.h"
#include "../../../Standard/StdAssert.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "../system/RndCameraState.hpp"
#include "RndVolumetric.h"
#include "../material/RndMaterial.h"
#include "../../../Standard/StdMathHomogeneousMatrix.h"
static TRndVShader* gpVShaderFogBuffer; // GLOBAL: SHH 0x11e57f30
static TRndVShader* gpVShaderFullScreen; // GLOBAL: SHH 0x11e57f34
static TRndPShader* gpPShaderFogBuffer; // GLOBAL: SHH 0x11e57f38
static TRndPShader* gpPShaderFullScreen; // GLOBAL: SHH 0x11e57f3c
static TRndTexture* gpPenetrationBuffer; // GLOBAL: SHH 0x11e57f40
static unsigned int gRefCounter; // GLOBAL: SHH 0x11e57f4c
static TRndRenderTargetGroup* s_pRenderTargetGroup; // GLOBAL: SHH 0x11e57f50

void TRndVolumetricAgent::PreAllocateTextures() // FUNCTION: SHH 0x1113fc90
{
	ASSERTMSG(!s_pRenderTargetGroup, "We already have a texture group!");
	s_pRenderTargetGroup = TRndRenderTargetGroup::CreateAndOpen();
	if (s_pRenderTargetGroup)
	{
		unsigned int width = TRndDisplayManager::GetBackBufferRenderTarget()->Width();
		unsigned int height = TRndDisplayManager::GetBackBufferRenderTarget()->Height();
		gpPenetrationBuffer = s_pRenderTargetGroup->PreAllocate("Penetration Buffer", width, height, 1,
			ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_64BIT_HALF,
			RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
		s_pRenderTargetGroup->Close();
	}
}























TRndVolumetricAgent::TRndVolumetricAgent() // FUNCTION: SHH 0x1113fdb0
{
	InitLists(1, 0, 1);
	LoadShaders();
	++gRefCounter;
}





TRndVolumetricAgent::~TRndVolumetricAgent() // FUNCTION: SHH 0x1113fe20
{
	UnloadShaders();
	if (!--gRefCounter)
	{
		delete s_pRenderTargetGroup;
		s_pRenderTargetGroup = 0;
	}
}



void TRndVolumetricAgent::CalcRangeScaleAndShift(float attenuationRange, float attenuationPower, float currentRangeScale, float& outScale, float& outShift) // FUNCTION: SHH 0x1113fed0
{
	outScale = 1.0f;
	outShift = 0.0f;
}


























void TRndVolumetricAgent::SetRangeRescaleConstant(float rangeScale, float rangeShift, unsigned int rangeRescaleReg) // FUNCTION: SHH 0x1113ff00
{
	// The shader uses two components of the uploaded register.
	float values[2] = { rangeScale, rangeShift };
	TRndDriver::SetPixelShaderConstant(rangeRescaleReg, values, 0, 1, 1);
}
void TRndVolumetricAgent::SetupVolAttenParams(bool directionAttenEnabled, float globalAtten0to1) // FUNCTION: SHH 0x1113ff60
{
	enum { VOL_ATTENUATION_PARAMETERS = 114 };
	// The shader uses three components of the uploaded register.
	float values[3] = { float(directionAttenEnabled != false), float(directionAttenEnabled == false), globalAtten0to1 };
	TRndDriver::SetPixelShaderConstant(VOL_ATTENUATION_PARAMETERS, values, 0, 1, 1);
}






void TRndVolumetricAgent::PrepareForVolumetricRendering(TRndTexture* pPenetrationBuffer, unsigned int windowWidth, unsigned int windowHeight, float defaultminz, float defaultmaxz, float densityScale, float densityPower, float densityClamp, float attenuationRange, float attenuationPower, float currentRangeScale, float currentRangeShift, unsigned int volumetricDensityAttenParamsReg, unsigned int volLightAttenReg, unsigned int rangeRescaleReg) // STUB: SHH 0x1113ffe0 // PC viewport, render-target and shader state sequence needs recovery.
{
}


















































































void TRndVolumetricAgent::RenderIntoPenetrationBuffer(TRndRenderable* pRenderable, const TVector& origin, const TVector& shineDir, unsigned int volOriginReg, unsigned int writeoutMaskReg, unsigned int volumetricZReg) // STUB: SHH 0x111404a0 // The penetration pass's vertex constants and depth write masks need recovery.
{
}








































































































































void TRndVolumetricAgent::FitRenderPassIntoPrecisionRange(const TVolumetricRenderingPass& thisPass, float& outScale, float& outShift) // FUNCTION: SHH 0x11140730
{
}












float TRndVolumetricAgent::SimulatePixelShaderCalcs(TRndVolumetric* pVol, const TVector& worldPos, const TVector& eyePos) // STUB: SHH 0x11140740 // The projected Z computation needs the verified PC matrix and vector temporary layout.
{
	TMatrix4 worldMtx(pVol->m_worldTransform[0]);
	TRndCameraState::SetWorldMtx(&worldMtx);
	TVector4 pos;
	pos.Set(worldPos.x, worldPos.y, worldPos.z, 1.0f);
	TVector4 proj = TRndCameraState::GetWorldViewProjMatrix() * pos;
	return proj.z;
}





void TRndVolumetricAgent::CalcFinalPixelValueRange(TRndVolumetric* pVol, const TMatrix4& viewMatrix, float& outMin, float& outMax) // FUNCTION: SHH 0x11140820
{
}



























void TRndVolumetricAgent::RenderVolumetricPassIntoPenetrationBuffer(const TVolumetricRenderingPass* pVolumetricPass) // FUNCTION: SHH 0x11140830
{
	for (unsigned int rendNdx = 0; rendNdx < pVolumetricPass->m_numRenderables; ++rendNdx)
	{
		TRndVolumetric* pVolumetric = pVolumetricPass->m_pVols[rendNdx];
		if (!pVolumetric)
			continue;

		TVector origin(pVolumetric->GetOrigin());
		TVector eyeToOrigin = origin - TRndCameraState::GetCameraMatrix().rl;
		float planeDelta = TRndMaterial::s_fogVolFarPlane - TRndMaterial::s_fogVolNearPlane;
		float len = eyeToOrigin.Length() - TRndMaterial::s_fogVolNearPlane;
		float intensity = (planeDelta != 0.0) ? (len / planeDelta) : 0.0;
		if (intensity > 1.0)
			intensity = 1.0f;
		if (intensity < 0.0)
			intensity = 0.0f;
		intensity = 1.0 - intensity;

		SetupVolAttenParams(true, intensity);
		RenderIntoPenetrationBuffer(pVolumetric, origin, pVolumetric->GetShineDirection(), 0x68, 0x6e, 0x69);
	}
}




void TRndVolumetricAgent::ApplyVolumetricPenetrationToBackBuffer(const TVolumetricRenderingPass* pVolumetricPass, unsigned int bufferHeight, unsigned int windowWidth, unsigned int windowHeight, float currentRangeScale) // STUB: SHH 0x111409e0 // Compositing state and fullscreen quad arguments need reconstruction.
{
}






















































void TRndVolumetricAgent::Execute() // STUB: SHH 0x11140bc0 // Pass grouping and target operations need reconstruction.
{
}



















































































































































































































































































void TRndVolumetricAgent::LoadShaders() // FUNCTION: SHH 0x111413a0
{
	gpVShaderFogBuffer = TRndShaderLib::GetVShaderByName("Volumetric", "VS_VolumetricFogBuffer");
	gpVShaderFullScreen = TRndShaderLib::GetVShaderByName("Volumetric", "VS_VolumetricFullScreen");
	gpPShaderFogBuffer = TRndShaderLib::GetPShaderByName("Volumetric", "PS_VolumetricFogBuffer");
	gpPShaderFullScreen = TRndShaderLib::GetPShaderByName("Volumetric", "PS_VolumetricFullScreen");
}





void TRndVolumetricAgent::UnloadShaders() // FUNCTION: SHH 0x11141410
{
	TRndShaderLib::ReleaseVShader(gpVShaderFogBuffer);
	TRndShaderLib::ReleaseVShader(gpVShaderFullScreen);
	TRndShaderLib::ReleasePShader(gpPShaderFogBuffer);
	TRndShaderLib::ReleasePShader(gpPShaderFullScreen);
}
// FUNCTION: SHH 0x11141a40
// STUB: SHH 0x11141a80 // Pass initialization needs the PC volumetric layout and natural use sites.
// STUB: SHH 0x11141bd0 // Pass compatibility needs the PC volumetric layout and natural use sites.
// STUB: SHH 0x11141da0 // Pass accumulation needs the PC volumetric layout and natural use sites.
