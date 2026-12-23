#include "RenderAPI.h"
#include "RndVolumetricAgent.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../system/RndRenderTargetGroup.h"
#include "../../../Standard/StdAssert.h"
#include "RndDriver_DX9.hpp"
#include "System/RndCameraState.hpp"
#include "RndVolumetric.h"
#include "Material/RndMaterial.h"
#include "../../../Standard/StdMathHomogeneousMatrix.h"
static TRndVShader* gpVShaderFogBuffer; // GLOBAL: SHH 0x11e57f30
static TRndVShader* gpVShaderFullScreen = 0; // GLOBAL: SHH 0x11e57f34
static TRndPShader* gpPShaderFogBuffer = 0; // GLOBAL: SHH 0x11e57f38
static TRndPShader* gpPShaderFullScreen = 0; // GLOBAL: SHH 0x11e57f3c
static float g_kernelScale = 2.0f; static unsigned int g_numTaps = 8; static TRndTexture* gpPenetrationBuffer = 0; static TRndTexture* gpFinalBufferAccumulate = 0; static TRndTexture* gpStencilBuffer = 0; // GLOBAL: SHH 0x11e57f40
static unsigned int gRefCounter = 0; // GLOBAL: SHH 0x11e57f4c
static TRndRenderTargetGroup* s_pRenderTargetGroup = 0; // GLOBAL: SHH 0x11e57f50
// path: Slayer\Engine\eGraphics\scene\RndVolumetricAgent.cpp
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

#include "../ViewportFX/RndVFXManager.h"
#include "../platform_specific/dx9/RndProfile_DX9.hpp"
#include "../../../Standard/StdStatistics.h"
#include "../../../Standard/StdString.h"
#include "Scene/RndCamera.hpp"
static bool g_debugVolumetric = false; // GLOBAL: SHH 0x11e57f54
static const TVector2 g_Poisson[8] = { TVector2(0.0f, 0.0f), TVector2(0.527837f, -0.085868f), TVector2(-0.040088f, 0.536087f), TVector2(-0.670445f, -0.179949f), TVector2(-0.419418f, -0.616039f), TVector2(0.440453f, -0.639399f), TVector2(-0.757088f, 0.349334f), TVector2(0.574619f, 0.685879f) };
static TVector4 g_PoissonScaled[8];




















// Looks up the shaders, and counts this agent as a user of the shared penetration buffer.
TRndVolumetricAgent::TRndVolumetricAgent() // FUNCTION: SHH 0x1113fdb0
{
	InitLists(1, 0, 1);
	LoadShaders();
	++gRefCounter;
}




// Releases the shaders; the last agent also frees the shared penetration buffer.
TRndVolumetricAgent::~TRndVolumetricAgent() // FUNCTION: SHH 0x1113fe20
{
	UnloadShaders();
	if (!--gRefCounter)
	{
		delete s_pRenderTargetGroup;
		s_pRenderTargetGroup = 0;
	}
}


// Always returns a scale of 1 and a shift of 0, whatever the arguments.
void TRndVolumetricAgent::CalcRangeScaleAndShift(float attenuationRange, float attenuationPower, float currentRangeScale, float& outScale, float& outShift) // FUNCTION: SHH 0x1113fed0
{
	outScale = 1.0f;
	outShift = 0.0f;
}

























// Passes the scale and shift of the depth range to the pixel shader register rangeRescaleReg.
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




// Clears the penetration buffer and sets up what all volumes of a pass share: the render target, additive
// blending, the shaders, and the constants for the camera, density, attenuation and fog.
void TRndVolumetricAgent::PrepareForVolumetricRendering(TRndTexture* pPenetrationBuffer, unsigned int windowWidth, unsigned int windowHeight, float defaultminz, float defaultmaxz, float densityScale, float densityPower, float densityClamp, float attenuationRange, float attenuationPower, float currentRangeScale, float currentRangeShift, unsigned int volumetricDensityAttenParamsReg, unsigned int volLightAttenReg, unsigned int rangeRescaleReg) // FUNCTION: SHH 0x1113ffe0
{
	pPenetrationBuffer->SetDiscardFlag();
	TRndCameraState::SetRenderTarget(TRndFrameBuffer(pPenetrationBuffer), false);





	TRndCameraState::SetViewport(TRectangle(0.0f, 0.0f, (float)windowWidth, (float)windowHeight), false, defaultminz, defaultmaxz);
	TRndDriver::ClearFrameBuffer(1, TColor(255, 0, 0, 0), 1.0f, 0);
	TRndDriver::SetDepthTexture(0, TRndDisplayManager::GetDefaultDepthBuffer(), false);

	TRndDriver::BlendFunc_Set(2, 1, 2, 2, 1, 1);
	TRndDriver::BlendEnable_Set(1);
	TRndDriver::DepthTest_Set(0, 0);
	TRndDriver::AlphaTestEnable_Set(0);
	TRndDriver::ZBias_Set(0.0f, 0.0f);

	TRndDriver::SetVertexShader(gpVShaderFogBuffer);
	TRndDriver::SetPixelShader(gpPShaderFogBuffer);

	TRndDriver::SetVertexShaderMatrix4x4(0, (const float*)&TRndCameraState::GetShaderScreenMatrix(), 0, 1);
	TRndDriver::SetVertexShaderMatrix4x3(0xda, (const float*)&TRndCameraState::GetShaderWorldViewMatrix(), 0, 1);

	float depthCoefficients[4];
	TRndCameraState::GetDepthCoefficients(depthCoefficients[0], depthCoefficients[1], depthCoefficients[2], depthCoefficients[3]);
	TRndDriver::SetPixelShaderConstant(0x6d, depthCoefficients, 0, 1, 1);

	const TMatrix4& cameraMtx = TRndCameraState::GetCameraMatrix();
	TRndDriver::SetPixelShaderConstant(0, (const float*)&cameraMtx.rl, 0, 1, 1);
	TRndDriver::SetPixelShaderVPOSToUVScaleConstant(0x6f, pPenetrationBuffer->Height(), windowWidth, windowHeight);

	float densityAttenuationParams[4] = { (float)(1.0 / densityScale), densityPower, densityClamp, 0.0f };
	TRndDriver::SetPixelShaderConstant(volumetricDensityAttenParamsReg, densityAttenuationParams, 0, 1, 1);

	float lightAttenuationParams[4] = { (float)(1.0 / attenuationRange), attenuationPower, 0.0f, 0.0f };
	TRndDriver::SetPixelShaderConstant(volLightAttenReg, lightAttenuationParams, 0, 1, 1);

	SetRangeRescaleConstant(currentRangeScale, currentRangeShift, rangeRescaleReg);

	TRndMaterial::SetupFogConstants(0xd3, 0x5e, (TRndFinalBlendType)3);

	float fogConstants[4] = { 0.0f, TRndMaterial::s_fogDensity };
	TRndDriver::SetPixelShaderConstant(0x5d, fogConstants, 0, 1, 1);

	float fogVolConstants[4] = { TRndMaterial::s_fogVolFarPlane, 0.0f, 0.0f, 0.0f };
	TRndDriver::SetPixelShaderConstant(0x73, fogVolConstants, 0, 1, 1);

	float viewport[4] = {
		(float)(1.0 / TRndCameraState::GetViewportConstants().x),
		(float)(1.0 / TRndCameraState::GetViewportConstants().y),
		-TRndCameraState::GetViewportConstants().z,
		-TRndCameraState::GetViewportConstants().w
	};
	const TMatrix4x4& projMatrix = TRndCameraState::GetProjectionMatrix();
	float invProjectionScales[2] = { (float)(1.0 / projMatrix.rx.x), (float)(1.0 / projMatrix.ry.y) };

	TRndDriver::SetPixelShaderConstant(0x74, viewport, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(0x75, invProjectionScales, 0, 1, 1);

	const TMatrix4x4& invViewMatrix = TRndCameraState::GetShaderCameraMatrix();
	TRndDriver::SetPixelShaderConstant(0x76, (const float*)&invViewMatrix, 0, 1, 4);
}










// Draws one volume into the penetration buffer twice, once for each culling direction. A mask makes the shader
// write the fog depth of the first draw to the red channel and that of the second to the green one. The
// full-screen pass later uses red minus green as the thickness of the fog.
void TRndVolumetricAgent::RenderIntoPenetrationBuffer(TRndRenderable* pRenderable, const TVector& origin, const TVector& shineDir, unsigned int volOriginReg, unsigned int writeoutMaskReg, unsigned int volumetricZReg) // FUNCTION: SHH 0x111404a0
{
	TRndDriver::SetPixelShaderConstant(volOriginReg, (const float*)&origin, 0, 1, 1);

	pRenderable->PrepareRender();

	TRndDriver::SetVertexShaderConstant(0, (const float*)&TRndCameraState::GetShaderScreenMatrix(), 0, 1, 4);
	{
		const TMatrix4* pWorldTransform = &((TRndDynamicRenderable*)pRenderable)->m_worldTransform[0];
		static TMatrix4x4 transposedWorldTransform;
		transposedWorldTransform.rx.x = pWorldTransform->rx.x;
		transposedWorldTransform.rx.y = pWorldTransform->ry.x;
		transposedWorldTransform.rx.z = pWorldTransform->rz.x;
		transposedWorldTransform.rx.w = pWorldTransform->rl.x;
		transposedWorldTransform.ry.x = pWorldTransform->rx.y;
		transposedWorldTransform.ry.y = pWorldTransform->ry.y;
		transposedWorldTransform.ry.z = pWorldTransform->rz.y;
		transposedWorldTransform.ry.w = pWorldTransform->rl.y;
		transposedWorldTransform.rz.x = pWorldTransform->rx.z;
		transposedWorldTransform.rz.y = pWorldTransform->ry.z;
		transposedWorldTransform.rz.z = pWorldTransform->rz.z;
		transposedWorldTransform.rz.w = pWorldTransform->rl.z;
		TRndDriver::SetVertexShaderConstant(4, (const float*)&transposedWorldTransform, 0, 1, 3);
	}

	TRndDriver::SetPixelShaderConstant(volumetricZReg, (const float*)&shineDir, 0, 1, 1);

	static float maskAdditive[4] = { 1.0f, 0.0f, 0.0f, 0.0f };
	TRndDriver::SetPixelShaderConstant(writeoutMaskReg, maskAdditive, 0, 1, 1);
	TRndDriver::CullMode_Set(3);
	pRenderable->Render();

	static float maskSubtractive[4] = { 0.0f, 1.0f, 0.0f, 0.0f };
	TRndDriver::SetPixelShaderConstant(writeoutMaskReg, maskSubtractive, 0, 1, 1);
	TRndDriver::CullMode_Set(2);
	pRenderable->Render();
}
// A group of volumes with the same settings, which are drawn together and blended onto the screen once.
struct TVolumetricRenderingPass
{
	enum {
		MAX_RENDERABLES_PER_PASS = 128,
	};
	enum {
		MAX_RENDERING_PASSES = 16,
	};
	float m_depthBufMin;
	float m_depthBufMax;
	float m_densityScale;
	float m_densityPower;
	float m_densityClamp;
	float m_attenuationRange;
	float m_attenuationPower;
	TVector m_color;
	unsigned int m_numRenderables;
	unsigned int m_totalComplexity;
	TRndVolumetric* m_pVols[128];

	TVolumetricRenderingPass() { m_depthBufMin = FLT_MAX; m_depthBufMax = -FLT_MAX; m_numRenderables = 0; m_totalComplexity = 0; }
	// Starts the pass with its first volume and takes over its settings; counts its complexity twice.
	void AddInitial(TRndVolumetric* pVol, float depthBufMin, float depthBufMax) // FUNCTION: SHH 0x11141a80
	{
		m_depthBufMin = depthBufMin;
		m_depthBufMax = depthBufMax;
		m_totalComplexity = pVol->GetDepthComplexity();
		m_densityClamp = pVol->GetDensityClamp();
		m_densityScale = pVol->GetDensityScale();
		m_densityPower = pVol->GetDensityPower();
		m_color = pVol->GetColor();
		m_attenuationRange = pVol->GetAttenuationRange();
		m_attenuationPower = pVol->GetAttenuationPower();
		Add(pVol, depthBufMin, depthBufMax);
	}
	// Returns true if the volume has the same color, density and attenuation, so that it can join this pass.
	bool DoVolumetricParamsMatch(TRndVolumetric* pVol) // FUNCTION: SHH 0x11141bd0
	{
		return m_densityClamp == pVol->GetDensityClamp() &&
			m_densityScale == pVol->GetDensityScale() &&
			m_densityPower == pVol->GetDensityPower() &&
			m_color == pVol->GetColor() &&
			m_attenuationPower == pVol->GetAttenuationPower() &&
			m_attenuationRange == pVol->GetAttenuationRange();
	}
	// Adds a volume with matching settings and widens the depth range; does not check if the pass is full.
	void Add(TRndVolumetric* pVol, float depthBufMin, float depthBufMax) // FUNCTION: SHH 0x11141da0
	{
		if (depthBufMin > depthBufMax)
		{
			float temp = depthBufMin;
			depthBufMin = depthBufMax;
			depthBufMax = temp;
		}
		if (depthBufMax > m_depthBufMax)
			m_depthBufMax = depthBufMax;
		if (depthBufMin < m_depthBufMin)
			m_depthBufMin = depthBufMin;
		ASSERT(pVol->GetDensityClamp() == m_densityClamp);
		ASSERT(pVol->GetDensityScale() == m_densityScale);
		ASSERT(pVol->GetDensityPower() == m_densityPower);
		ASSERT(pVol->GetColor() == m_color);
		ASSERT(pVol->GetAttenuationPower() == m_attenuationPower);
		ASSERT(pVol->GetAttenuationRange() == m_attenuationRange);
		m_pVols[m_numRenderables] = pVol;
		m_numRenderables++;
		m_totalComplexity += pVol->GetDepthComplexity();
		if (m_totalComplexity > 16.0)
			m_totalComplexity = 16;
	}
};









































// Does nothing: outScale and outShift keep the values that the caller gave them.
void TRndVolumetricAgent::FitRenderPassIntoPrecisionRange(const TVolumetricRenderingPass& thisPass, float& outScale, float& outShift) // FUNCTION: SHH 0x11140730
{
}









// Returns the w of a point's projected position, which is the depth that the volumetric shader starts from.
// Despite its name, worldPos is in the volume's own space. Leaves the volume's matrix set as the world matrix;
// eyePos is not used.
float TRndVolumetricAgent::SimulatePixelShaderCalcs(TRndVolumetric* pVol, const TVector& worldPos, const TVector& eyePos) // FUNCTION: SHH 0x11140740
{
	TMatrix4 worldMtx(pVol->m_worldTransform[0]);
	TRndCameraState::SetWorldMtx(&worldMtx);
	TVector4 pos;
	pos.x = worldPos.x;
	pos.y = worldPos.y;
	pos.z = worldPos.z;
	pos.w = 1.0f;
	TVector4 proj = TRndCameraState::GetWorldViewProjMatrix() * pos;
	float outputDepth = proj.w;
	return outputDepth;
}




// Does nothing: outMin and outMax are not written, so the caller's values stay as they are.
void TRndVolumetricAgent::CalcFinalPixelValueRange(TRndVolumetric* pVol, const TMatrix4& viewMatrix, float& outMin, float& outMax) // FUNCTION: SHH 0x11140820
{
}

























// Draws all volumes of the pass into the penetration buffer. Their strength falls from 1 to 0 as their origin
// moves from the near to the far distance of the volumetric fog.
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


// Blends the volumes of a finished pass onto the back buffer: a full-screen quad turns the penetration buffer
// into fog with the pass's color and density.
void TRndVolumetricAgent::ApplyVolumetricPenetrationToBackBuffer(const TVolumetricRenderingPass* pVolumetricPass, unsigned int bufferHeight, unsigned int windowWidth, unsigned int windowHeight, float currentRangeScale) // FUNCTION: SHH 0x111409e0
{
	TRndCameraState::SetRenderTarget(TRndFrameBuffer(TRndDisplayManager::GetBackBufferRenderTarget(), false), true);
	TRndDriver::SetPixelShader(gpPShaderFullScreen);
	TRndDriver::SetPixelShaderVPOSToUVScaleConstant(0x6f, bufferHeight, windowWidth, windowHeight);

	TVector color(pVolumetricPass->m_color);
	TRndDriver::SetPixelShaderConstant(0x70, (const float*)&color, 0, 1, 1);

	float densityAttenuationParams[4] = {
		(float)(1.0 / pVolumetricPass->m_densityScale / currentRangeScale),
		pVolumetricPass->m_densityPower,
		pVolumetricPass->m_densityClamp,
		0.0f
	};
	TRndDriver::SetPixelShaderConstant(0x6c, densityAttenuationParams, 0, 1, 1);

	TRndDriver::CullMode_Set(1);
	TRndDriver::BlendEnable_Set(1);
	TRndDriver::SetTexture(1, gpPenetrationBuffer);
	TRndDriver::SetSamplerState(1, (TRndSamplerState)0x10, 3);
	TRndDriver::SetSamplerState(1, (TRndSamplerState)0x21, 3);
	TRndDriver::SetSamplerState(1, (TRndSamplerState)0x54, 1);
	TRndDriver::SetSamplerState(1, (TRndSamplerState)0x65, 1);
	TRndDriver::SetSamplerState(1, (TRndSamplerState)0x76, 0);
	TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
}




















































// Draws the fog volumes for the current camera, with one pass for each group of volumes that share their
// settings (at most 16 groups). Reflection cameras draw none. The input lists are detached afterwards.
void TRndVolumetricAgent::Execute() // FUNCTION: SHH 0x11140bc0
{
	TRndCamera* pCurrentCamera = TRndCameraState::GetCurrent();
	if (pCurrentCamera->IsReflection())
		return;

	bool bailOut = true;
	for (unsigned int index = 0; index < m_numInputLists; ++index)
	{
		TRndSceneList* pList = m_pInputLists[index];
		if (pList)
		{
			TRndSceneLink* runner = pList->m_renderableList.GetHead();
			if (runner)
			{
				bailOut = false;
			}
		}
	}
	if (bailOut)
		return;

	s_pRenderTargetGroup->Enable();
	TRndCamera* pCam = TRndCameraState::GetCurrent();
	float nearPlane = pCam->GetNearClip();
	float farPlane = pCam->GetFarClip();
	TRndCameraState::BeginContext(0, false);

	float defaultminz;
	float defaultmaxz;
	TRndCameraState::GetDepthMinMax(defaultminz, defaultmaxz);

	unsigned int numPasses = 0;
	TVolumetricRenderingPass renderingPass[TVolumetricRenderingPass::MAX_RENDERING_PASSES];

	if (g_debugVolumetric)
	{
		TRndDriver::ClearFrameBuffer(1, TColor(0, 0, 0, 0), 1.0f, 0);
	}

	TMatrix4 viewMatrix(TRndCameraState::GetViewMatrix());
	for (unsigned int index = 0; index < m_numInputLists; ++index)
	{
		TRndSceneList* pList = m_pInputLists[index];
		if (pList)
		{
			TRndSceneLink* runner = pList->m_renderableList.GetHead();
			while (runner)
			{
				TRndSceneLink* pNext = runner->m_pNext;
				if (runner->m_type == 2)
				{
					TRndRenderable* pRenderable = (TRndRenderable*)runner->m_pData;
					ASSERT(pRenderable->GetRenderableType()==RND_RENDERABLE_VOLUMETRIC);
					TRndVolumetric* pVolumetricRenderable = (TRndVolumetric*)pRenderable;
					float depthbufMin;
					float depthbufMax;
					CalcFinalPixelValueRange(pVolumetricRenderable, viewMatrix, depthbufMin, depthbufMax);

					bool added = false;
					for (unsigned int pass = 0; pass < numPasses; ++pass)
					{
						TVolumetricRenderingPass& thisPass = renderingPass[pass];
						if (thisPass.DoVolumetricParamsMatch(pVolumetricRenderable))
						{
							thisPass.Add(pVolumetricRenderable, depthbufMin, depthbufMax);
							added = true;
						}
					}








					if (!added)
					{
						ASSERT(numPasses < TVolumetricRenderingPass::MAX_RENDERING_PASSES);
						renderingPass[numPasses].AddInitial(pVolumetricRenderable, depthbufMin, depthbufMax);
						numPasses++;
					}
				}
				else
				{

					ASSERT(FALSE);
				}
				runner = pNext;
			}
		}
	}

	for (unsigned int pass = 0; pass < numPasses; ++pass)
	{
		const TVolumetricRenderingPass& thisPass = renderingPass[pass];
		float currentRangeScale = 1.0f;
		float currentRangeShift = 0.0f;
		FitRenderPassIntoPrecisionRange(thisPass, currentRangeScale, currentRangeShift);

		static bool s_bLogDebugInfo = false;
		if (s_bLogDebugInfo)
		{
			Log(TString("pass %d: vols: %d range: %f - %f rangeScale: %f rangeShift: %f",
				pass, thisPass.m_numRenderables, thisPass.m_depthBufMin, thisPass.m_depthBufMax,
				currentRangeScale, currentRangeShift));
		}

		PrepareForVolumetricRendering(gpPenetrationBuffer, gpPenetrationBuffer->Width(), gpPenetrationBuffer->Height(),
			defaultminz, defaultmaxz, thisPass.m_densityScale, thisPass.m_densityPower, thisPass.m_densityClamp,
			thisPass.m_attenuationRange, thisPass.m_attenuationPower, currentRangeScale, currentRangeShift,
			0x6c, 0x6b, 0x71);

		TRndProfile::BeginGPUSample("Volumetric Agent - Penetrate");
		RenderVolumetricPassIntoPenetrationBuffer(&thisPass);
		TRndProfile::EndGPUSample();

		{
			static TIDString __s_statName("Total volumetric full-screen passes");
			static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0;
			__s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_RENDER_SCENE_MANAGEMENT, 1);
		}

		unsigned int width = TRndDisplayManager::GetBackBufferRenderTarget()->Width();
		unsigned int height = TRndDisplayManager::GetBackBufferRenderTarget()->Height();

		TRndProfile::BeginGPUSample("Volumetric Agent - Accumulate");
		ApplyVolumetricPenetrationToBackBuffer(&thisPass, height, width, height, currentRangeScale);
		TRndProfile::EndGPUSample();
	}

	TRndCameraState::EndContext();
	s_pRenderTargetGroup->Disable();

	for (unsigned int index = 0; index < m_numInputLists; ++index)
	{
		m_pInputLists[index] = 0;
	}
}


















































































































































































































































































// Looks up the vertex and pixel shaders for the penetration buffer and for the full-screen quad.
void TRndVolumetricAgent::LoadShaders() // FUNCTION: SHH 0x111413a0
{
	gpVShaderFogBuffer = TRndShaderLib::GetVShaderByName("Volumetric", "VS_VolumetricFogBuffer");
	gpVShaderFullScreen = TRndShaderLib::GetVShaderByName("Volumetric", "VS_VolumetricFullScreen");
	gpPShaderFogBuffer = TRndShaderLib::GetPShaderByName("Volumetric", "PS_VolumetricFogBuffer");
	gpPShaderFullScreen = TRndShaderLib::GetPShaderByName("Volumetric", "PS_VolumetricFullScreen");
}




// Releases the four shaders that LoadShaders() looked up.
void TRndVolumetricAgent::UnloadShaders() // FUNCTION: SHH 0x11141410
{
	TRndShaderLib::ReleaseVShader(gpVShaderFogBuffer);
	TRndShaderLib::ReleaseVShader(gpVShaderFullScreen);
	TRndShaderLib::ReleasePShader(gpPShaderFogBuffer);
	TRndShaderLib::ReleasePShader(gpPShaderFullScreen);
}
// FUNCTION: SHH 0x11141a40
