#include "RenderAPI.h"
#include "rndWeatherParticleFog.h"
#include "Geometry/RndImm.h"
#include "../system/RndRenderTargetGroup.h"
#include "../../../Standard/StdMathMatrix.h"
#include "../../../Standard/StdMem_Track.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "Scene/RndLight.hpp"
#include "../../../Standard/StdMemory.h"
#include "RndImm.hpp"
#include "../Helpers/Rnd2DPrim.h"
#include "../../../Standard/StdMathTrig.h"
static TRndVShader* g_pPartVShader = 0;
TRndWeatherParticleFog::TSubEffect TRndWeatherParticleFog::m_theEffect;
static TRndPShader* g_pPartPShader = 0;
static TRndVShader* g_pQuadVShader = 0;
static TRndPShader* g_pQuadPShader = 0;
TRndImmGeometry* TRndWeatherParticleFog::m_pImmGeom = 0;
TRndImmGeometry* TRndWeatherParticleFog::m_pConeGeom = 0;

float TRndWeatherParticleFog::sm_flashlight_range = 0.0f;

TRndLightAttenuationType TRndWeatherParticleFog::sm_flashlight_attenType = RND_LIGHT_ATTENUATION_NONE;
bool TRndWeatherParticleFog::sm_flashlight_on = false;
bool TRndWeatherParticleFog::sm_flashlight_delayThisFrame = false;
static bool sm_flashlightRendered = false;
TVector TRndWeatherParticleFog::sm_flashlight_pos(0.0f, 0.0f, 0.0f);
TVector TRndWeatherParticleFog::sm_flashlight_dir(0.0f, 0.0f, 1.0f);
static bool s_disableEffectBecauseNothingIsVisible = false;
float TRndWeatherParticleFog::sm_flashlight_inner = 1.0f;
float TRndWeatherParticleFog::sm_flashlight_outer = 1.0f;
TRndColor TRndWeatherParticleFog::sm_flashlight_color;
int TRndWeatherParticleFog::sm_cameraCut = 0;
float TRndWeatherParticleFog::sm_flashlight_attenPower = 1.0f;
TMatrix4 TRndWeatherParticleFog::sm_flashlight_matrix(true);
TRndTexture* TRndWeatherParticleFog::m_pOffscreenBuffer = 0;
TRndTexture* TRndWeatherParticleFog::m_pPenetrationBuffer = 0;
float TRndWeatherParticleFog::sm_flashlight_intensity0to1 = 1.0f;
bool TRndWeatherParticleFog::m_enable = false; TMatrix4 TRndWeatherParticleFog::sm_cameraMatrix;
static TRndRenderTargetGroup* s_pRenderTargetGroup = 0;
#include "rndWeatherMgr.h"
#include "Scene/RndCamera.hpp"


#include "System/RndCameraState.hpp"
#include "System/RndDisplayManager.h"
#include "../platform_specific/dx9/RndProfile_DX9.hpp"
#include "../Scene/RndVolumetricAgent.h"
#include "../Helpers/RndPrimitives.h"

int TRndWeatherParticleFog::sm_coneCross = 20; int TRndWeatherParticleFog::sm_coneRadial = 20;
TVector TRndWeatherParticleFog::sm_cameraCutPos(0.0f, 0.0f, 0.0f);


























































// Default look of the fog: a single white particle of 10 to 100 units that fades in within 2 seconds, drifts
// slowly and fades out 75 to 100 units from the camera.
TRndWeatherParticleFog::TParams::TParams() // FUNCTION: SHH 0x1117e320
	: m_color(255.0f, 255.0f, 255.0f),
	  m_minSize(10.0f), m_maxSize(100.0f), m_fadeInTime(2.0f),
	  m_halfDistribSizeNear(10.0f, 10.0f, 100.0f),
	  m_halfDistribSizeFar(100.0f, 100.0f, 100.0f),
	  m_farFadeoutBegin(75.0f), m_farFadeoutDepth(25.0f),
	  m_nearFadeoutBegin(5.0f), m_nearFadeoutDepth(5.0f),
	  m_maxAlpha(1.0f), m_minRotSpeed(0.1f), m_maxRotSpeed(0.5f),
	  m_minVel(0.0f, 0.0f, 0.0f), m_maxVel(0.0f, 1.0f, 0.0f),
	  m_divisorBase(0.0f), m_divisorMult(1.0f), m_averageNumParts(20.0f),
	  m_systemMaxAlpha(1.0f), m_numParticles(1), m_coneRadius(100.0f), m_coneHeight(50.0f),
	  m_windDir(-1.0f), m_maxSpeed(2.0f), m_minSpeed(0.0f),
	  m_worldYFadeoutBegin(0.0f), m_worldYFadeoutHeight(0.0f)
{
}





















// Starts disabled. The state is shared, so creating an object also disables the fog that already exists.
TRndWeatherParticleFog::TRndWeatherParticleFog() // FUNCTION: SHH 0x1117e6d0
{
	m_enable = false;
	m_intensity = 0.0f;
}


// Disables the fog and releases its shaders and geometry.
TRndWeatherParticleFog::~TRndWeatherParticleFog() // FUNCTION: SHH 0x1117e710
{
	Release();
}


// Creates the two off-screen buffers and loads the shaders. Called once, when the graphics device is set up.
void TRndWeatherParticleFog::PreAllocateTexturesAndShaders() // FUNCTION: SHH 0x1117e770
{
	CreateOffscreenBuffer();
	LoadShaders();
}

// Disables the fog, hides its particles and releases its shaders and geometry.
void TRndWeatherParticleFog::Release() // FUNCTION: SHH 0x1117e780
{
	m_enable = false;
	Reset(0);
	DestroyOffscreenBuffer();
	UnloadShaders();
	if (m_pConeGeom)
	{
		m_pConeGeom->MarkForDeletion();
		m_pConeGeom = 0;
	}










}

// Gives up the geometry. The shaders stay, because the off-screen buffer never belongs to the level's memory.
void TRndWeatherParticleFog::OnMapUnload() // FUNCTION: SHH 0x1117e7d0
{
	if (m_pOffscreenBuffer && !Mem_DataIsInGlobalHeap(m_pOffscreenBuffer))
	{
		DestroyOffscreenBuffer();
		UnloadShaders();
	}
	if (m_pConeGeom)
	{
		m_pConeGeom->MarkForDeletion();
		m_pConeGeom = 0;
	}
	if (m_pImmGeom)
	{
		m_pImmGeom->MarkForDeletion();
		m_pImmGeom = 0;
	}


}

// Hides all fog particles and gives up the geometry. The parameter is ignored.
void TRndWeatherParticleFog::Reset(unsigned char a) // FUNCTION: SHH 0x1117e860
{
	m_theEffect.Reset();
}

// Sets the look of the fog. Particles that already exist keep their size, color and speed.
void TRndWeatherParticleFog::TSubEffect::ApplyParams(const TRndWeatherParticleFog::TParams& p) // FUNCTION: SHH 0x1117e880
{
	m_params = p;
}

// Notes that the camera jumps to a new place, where the fog must appear at once without fading in.
void TRndWeatherParticleFog::OnCameraCut(const TVector& cameraCutPos) // FUNCTION: SHH 0x1117e8b0
{
	sm_cameraCut = 1;
	sm_cameraCutPos = cameraCutPos;



}


// Always returns true without doing anything. The particles are moved when they are drawn.
bool TRndWeatherParticleFog::Tick(const TMatrix4& cameraMatrix, float elapsedTime, const bool bPausedRender) // FUNCTION: SHH 0x1117e8f0
{
	return true;
}

// Writes one particle as a quad turned by rotRadians. It looks square to the camera but is slanted in depth.
void TRndWeatherParticleFog::TSubEffect::PushParticle(TRndImmStream& vtx, const TVector& pos, const TVector& normal, const TColor& color, float rotRadians, float particleSize) // FUNCTION: SHH 0x1117e900
{
	TVector crossX = sm_cameraMatrix.rz % sm_cameraMatrix.rx;
	TVector crossY = sm_cameraMatrix.rz % sm_cameraMatrix.ry;
	float sinRot = MSin(rotRadians);
	float cosRot = MCos(rotRadians);
	TVector rotX, rotY;
	rotX = sm_cameraMatrix.rx * cosRot; rotY = sm_cameraMatrix.ry * cosRot;
	crossX *= sinRot; crossY *= sinRot;
	rotX += sm_cameraMatrix.rz; rotY += sm_cameraMatrix.rz;
	rotX += crossX; rotY += crossY;
	rotX.Normalize(); rotY.Normalize();
	TVector left(rotX); TVector up(rotY);
	float halfSize = particleSize / 2.0f;
	TVector UL = pos + up * halfSize + left * halfSize; TVector LL = pos - up * halfSize + left * halfSize;
	TVector UR = pos + up * halfSize - left * halfSize; TVector LR = pos - up * halfSize - left * halfSize;
	vtx.SetPosition(UL.x, UL.y, UL.z); vtx.SetColor(color); vtx.SetUV(0.0f, 0.0f); vtx.Next();
	vtx.SetPosition(LL.x, LL.y, LL.z); vtx.SetColor(color); vtx.SetUV(0.0f, 1.0f); vtx.Next(); vtx.SetPosition(UR.x, UR.y, UR.z); vtx.SetColor(color); vtx.SetUV(1.0f, 0.0f); vtx.Next();
	vtx.SetPosition(LL.x, LL.y, LL.z); vtx.SetColor(color); vtx.SetUV(0.0f, 1.0f); vtx.Next(); vtx.SetPosition(UR.x, UR.y, UR.z); vtx.SetColor(color); vtx.SetUV(1.0f, 0.0f); vtx.Next(); vtx.SetPosition(LR.x, LR.y, LR.z); vtx.SetColor(color); vtx.SetUV(1.0f, 1.0f); vtx.Next();
}
// Always returns true without drawing. DoAllRendering() draws the fog.
bool TRndWeatherParticleFog::Render() // FUNCTION: SHH 0x1117ee10
{
	return true;
}
// Blends the light cone's settings between a view along the beam (1) and one from the side (0).
void TRndWeatherParticleFog::TParams::InterpolateConeParams(float front0to1) // FUNCTION: SHH 0x1117ee20
{
	if (front0to1 < 0.0)
	{
		front0to1 = 0.0f;
	}
	if (front0to1 > 1.0)
	{
		front0to1 = 1.0f;
	}
	float side0to1 = 1.0f - front0to1;
	m_interpCone.m_coneAttenPower = m_frontCone.m_coneAttenPower * front0to1 + m_sideCone.m_coneAttenPower * side0to1;
	m_interpCone.m_coneAttenRange = m_frontCone.m_coneAttenRange * front0to1 + m_sideCone.m_coneAttenRange * side0to1;
	m_interpCone.m_coneDensityClamp = m_frontCone.m_coneDensityClamp * front0to1 + m_sideCone.m_coneDensityClamp * side0to1;
	m_interpCone.m_coneDensityPower = m_frontCone.m_coneDensityPower * front0to1 + m_sideCone.m_coneDensityPower * side0to1;
	m_interpCone.m_coneDensityScale = m_frontCone.m_coneDensityScale * front0to1 + m_sideCone.m_coneDensityScale * side0to1;
}
// Draws the fog from the off-screen buffer over the picture, brighter inside the flashlight's light cone.
void TRndWeatherParticleFog::ApplyToBackBuffer() // FUNCTION: SHH 0x1117efb0
{
	static bool s_bDrawColorTexture = false;
	if (!m_enable || s_disableEffectBecauseNothingIsVisible)
		return;

	TRndCameraState::PushCurrent(TRndCameraState::GetCurrent());
	TRndCameraState::BeginContext(0, false);


	TMatrix4 cameraMtx = TRndCameraState::GetCameraMatrix();

	TRndProfile::BeginGPUSample("Particle fog final composite");






	TRndCameraState::SetWorldMtx(0);
	TRndCameraState::SetCameraMtx(TMatrix4::IDENTITY);
	TRndCameraState::SetProjectionMtx(TMatrix4x4::IDENTITY);

	TRndDriver::AlphaTestEnable_Set(0);
	TRndDriver::BlendEnable_Set(1);
	TRndDriver::BlendFunc_Set(D3DBLEND_SRCALPHA, D3DBLENDOP_ADD, D3DBLEND_INVSRCALPHA, D3DBLEND_ONE, D3DBLENDOP_ADD, D3DBLEND_ZERO);

	TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);
	TRndDriver::CullMode_Set(D3DCULL_NONE);
	TRndDriver::DepthTest_Set(0, 0);


	float divisor[4];
	divisor[0] = m_theEffect.m_params.m_divisorMult;
	if (divisor[0] < 0.25) divisor[0] = 0.25f;
	divisor[1] = m_theEffect.m_params.m_divisorBase;
	divisor[2] = m_theEffect.m_params.m_averageNumParts;
	divisor[3] = m_theEffect.m_params.m_systemMaxAlpha;
	TRndDriver::SetPixelShaderConstant(0x83, divisor, 0, 1, 1);


	float partFogColor[3];
	partFogColor[0] = m_theEffect.m_params.m_color.r / 255.0;
	partFogColor[1] = m_theEffect.m_params.m_color.g / 255.0;

	partFogColor[2] = m_theEffect.m_params.m_color.b / 255.0;

	TRndDriver::SetPixelShaderConstant(0x84, partFogColor, 0, 1, 1);


	float partFogDepthMult[3];
	partFogDepthMult[0] = 1.0f;
	partFogDepthMult[1] = 1.0f;
	partFogDepthMult[2] = 1.0f;


	TRndDriver::SetPixelShaderConstant(0x85, partFogDepthMult, 0, 1, 1);

	unsigned int width = TRndDisplayManager::GetBackBufferRenderTarget()->Width();
	unsigned int height = TRndDisplayManager::GetBackBufferRenderTarget()->Height();



	TRndDriver::SetPixelShaderVPOSToUVScaleConstant(0x6f, height, width, height);


	unsigned int peneWidth = m_pPenetrationBuffer->Width();
	unsigned int peneHeight = m_pPenetrationBuffer->Height();

	TRndDriver::SetPixelShaderVPOSToUVScaleConstant(0x86, peneHeight, peneWidth, peneHeight);

	TRndDriver::SetPixelShaderConstant(0x82, TRndVFX::s_currentDepthCoeffs, 0, 1, 1);



	m_theEffect.m_params.InterpolateConeParams(MAbs(cameraMtx.rz ^ sm_flashlight_matrix.rz));

	TRndVolumetricAgent::SetRangeRescaleConstant(0.005f, 0.0f, 0x71);

	float densityAttenuationParams[4] = { (float)(1.0 / m_theEffect.m_params.m_interpCone.m_coneDensityScale), m_theEffect.m_params.m_interpCone.m_coneDensityPower, m_theEffect.m_params.m_interpCone.m_coneDensityClamp, 0.0f };
	TRndDriver::SetPixelShaderConstant(0x6c, densityAttenuationParams, 0, 1, 1);

	TRndDriver::SetPixelShaderConstant(0, (const float*)&cameraMtx.rl, 0, 1, 1);

	TRndDriver::SetPixelShader(g_pQuadPShader);
	TRndDriver::SetVertexShader(g_pQuadVShader);

	TRndDriver::SetTexture(0, m_pOffscreenBuffer);
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
	TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_LINEAR);
	TRndDriver::SetSamplerState(0, RND_SMP_MIPFILTER, D3DTEXF_NONE);

	TRndDriver::SetDepthTexture(1, TRndDisplayManager::GetDefaultDepthBuffer(), false);

	TRndDriver::SetTexture(2, sm_flashlightRendered ? m_pPenetrationBuffer : TRndDisplayManager::m_pBlackTexture.GetPtr());
	TRndDriver::SetSamplerState(2, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(2, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);




	TRndDriver::SetSamplerState(2, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
	TRndDriver::SetSamplerState(2, RND_SMP_MINFILTER, D3DTEXF_LINEAR);

	TRndDriver::SetSamplerState(2, RND_SMP_MIPFILTER, D3DTEXF_NONE);

	TRndDriver::DisableTexture(3);


	TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
	TRndProfile::EndGPUSample();

	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();





	if (s_bDrawColorTexture)
	{

		TRndRectanglePrim vtxInfo;


		vtxInfo.m_dSSVertex[0] = TVector2(64.0f, 64.0f);
		vtxInfo.m_dSSVertex[1] = TVector2(320.0f, 64.0f);
		vtxInfo.m_dSSVertex[2] = TVector2(320.0f, 320.0f);
		vtxInfo.m_dSSVertex[3] = TVector2(64.0f, 320.0f);

		TRndImm::SetMaterial(m_pOffscreenBuffer, 7, RND_FINALBLEND_REPLACE, RND_ALPHATEST_NONE, 2.0f);
		TRnd2DPrim::RectangleTextured(vtxInfo, TColor(255, 255, 255, 255), -1, 1.0f);
	}

}



// Does nothing.
void TRndWeatherParticleFog::Refresh(const float elapsedTime) // FUNCTION: SHH 0x1117f8c0
{
}
// Copies the flashlight's data, but its light cone only uses place and strength. On and off show a frame late.
void TRndWeatherParticleFog::PullLightParamsFromFlashlight(TRndPixelLight* pFlashLight, bool isOn, float intensity0to1) // FUNCTION: SHH 0x1117f8d0
{







	ASSERT(pFlashLight);
	if (!pFlashLight)
		return;
	sm_flashlight_pos = pFlashLight->GetPosition();
	sm_flashlight_dir = pFlashLight->GetDirection();
	sm_flashlight_dir.Normalize();
	sm_flashlight_range = pFlashLight->GetRange();
	sm_flashlight_inner = pFlashLight->GetInner();
	sm_flashlight_outer = pFlashLight->GetOuter();
	sm_flashlight_color = pFlashLight->GetColor();
	sm_flashlight_attenType = pFlashLight->m_attenuationType;
	sm_flashlight_attenPower = pFlashLight->m_attenuationPower;
	sm_flashlight_matrix = pFlashLight->GetMatrix();
	sm_flashlight_intensity0to1 = intensity0to1;
	if (isOn != sm_flashlight_on)
		sm_flashlight_delayThisFrame = true;
	sm_flashlight_on = isOn;
}
// Starts without any fog particles.
TRndWeatherParticleFog::TSubEffect::TSubEffect() // FUNCTION: SHH 0x1117fa60
{
	m_numFogParticles = 0;
}
// Lets go of the fog texture without unlocking it.
TRndWeatherParticleFog::TSubEffect::~TSubEffect() // FUNCTION: SHH 0x1117fad0
{
	m_pTexture.m_pResBase = 0;




}
// Moves and fades the fog particles. Those out of view or too far away start again ahead of the camera.
void TRndWeatherParticleFog::TSubEffect::TickSubEffect(float elapsedTime, bool hardReset) // FUNCTION: SHH 0x1117faf0
{
	m_numFogParticles = MMin(MAX_FOG_PARTICLES, m_params.m_numParticles);


	TBoundSphere bs;
	int numVisible = 0;
	for (TFogParticle* pPart = m_particles; pPart - 1 != &m_particles[m_numFogParticles - 1]; pPart++)
	{
		bs.m_center = pPart->m_pos;
		bs.m_radius = pPart->m_size;
		if (pPart->m_visible)
		{
			pPart->m_visible = TRndCamera::GetCurrent()->GetSphereVisibility(bs) != VISIBILITY_INVISIBLE;

			TVector camToPart = pPart->m_pos - sm_cameraMatrix.rl;

			float d = camToPart ^ sm_cameraMatrix.rz;
			pPart->m_visible &= (d > 0.0f);
			if (pPart->m_visible)

				numVisible++;
		}


	}


	TFogParticle* pThisPart = m_particles; // never read: the loop below declares its own pThisPart (original quirk, X360 _d line 464)

	s_disableEffectBecauseNothingIsVisible = true;

	const TParams& p = m_params;
	TPlane cameraPlane(sm_cameraMatrix.rz, sm_cameraMatrix.rl);

	for (TFogParticle* pThisPart = m_particles; pThisPart - 1 != &m_particles[p.m_numParticles - 1]; pThisPart++)
	{
		if (hardReset || !pThisPart->m_visible || pThisPart->m_distFromCamera >= p.m_farFadeoutBegin + p.m_farFadeoutDepth)
		{

			pThisPart->m_visible = true;
			pThisPart->m_alpha = hardReset ? 1.0f : 0.0f;
			pThisPart->m_color = p.m_color;
			pThisPart->m_size = TRndWeatherManager::RandInRange(p.m_minSize, p.m_maxSize);

			TVector local;

			local.z = TRndWeatherManager::RandInRange(0.0f, p.m_halfDistribSizeNear.z);
			float localZUnit = local.z / p.m_halfDistribSizeNear.z;


			float halfX = p.m_halfDistribSizeNear.x + (p.m_halfDistribSizeFar.x - p.m_halfDistribSizeNear.x) * localZUnit;
			float halfY = p.m_halfDistribSizeNear.y + (p.m_halfDistribSizeFar.y - p.m_halfDistribSizeNear.y) * localZUnit;

			local.x = TRndWeatherManager::RandInRange(-halfX, halfX);
			local.y = TRndWeatherManager::RandInRange(-halfY, halfY);

			pThisPart->m_pos = sm_cameraMatrix * local;

			if (p.m_worldYFadeoutHeight > 0.0f && pThisPart->m_pos.y > p.m_worldYFadeoutBegin)

				pThisPart->m_pos.y = p.m_worldYFadeoutBegin;



			TVector vWind;

			if (p.m_windDir < 0.0f)

				vWind = g_pRndWeatherMgr->GetWind();

			else
			{
				float c, s;
				MSinCos((p.m_windDir - 90.0f) * 0.017453292f, &s, &c);
				vWind.x = c;
				vWind.z = s;
				vWind.y = 0.0f;
			}

			pThisPart->m_vel = vWind;
			pThisPart->m_vel.y = TRndWeatherManager::RandInRange(p.m_minVel.y, p.m_maxVel.y);
			pThisPart->m_vel.Normalize();
			pThisPart->m_vel *= TRndWeatherManager::RandInRange(p.m_minSpeed, p.m_maxSpeed);


			pThisPart->m_rotation = TRndWeatherManager::RandInRange(0.0f, 6.2831855f);
			pThisPart->m_rotSpeed = TRndWeatherManager::RandInRange(p.m_minRotSpeed, p.m_maxRotSpeed);
		}
		else
		{

			pThisPart->m_pos += pThisPart->m_vel * elapsedTime;
			pThisPart->m_rotation += pThisPart->m_rotSpeed * elapsedTime;
		}

		if (pThisPart->m_visible)
		{


			TVector posNoY = pThisPart->m_pos;
			posNoY.y = sm_cameraMatrix.rl.y;

			pThisPart->m_distFromCamera = cameraPlane.DistanceToPlane(posNoY);
			if (pThisPart->m_distFromCamera < 0.0f)
				pThisPart->m_distFromCamera = 0.0f;
		}

		float myMax = p.m_maxAlpha;

		if (pThisPart->m_distFromCamera < p.m_nearFadeoutBegin)
		{
			float factor = 1.0f - (p.m_nearFadeoutBegin - pThisPart->m_distFromCamera) / p.m_nearFadeoutDepth;
			if (factor < 0.0f) factor = 0.0f;
			if (factor > 1.0f) factor = 1.0f;
			myMax = p.m_maxAlpha * factor;
		}

		if (pThisPart->m_distFromCamera > p.m_farFadeoutBegin)
		{
			float factor = (pThisPart->m_distFromCamera - p.m_farFadeoutBegin) / p.m_farFadeoutDepth;
			if (factor < 0.0f) factor = 0.0f;
			if (factor > 1.0f) factor = 1.0f;
			myMax = p.m_maxAlpha * (1.0f - factor);
		}

		float worldFade = myMax;
		if (p.m_worldYFadeoutHeight > 0.0f &&

			pThisPart->m_pos.y > p.m_worldYFadeoutBegin)
		{
			worldFade = 1.0f - (pThisPart->m_pos.y - p.m_worldYFadeoutBegin) / p.m_worldYFadeoutHeight;
			if (worldFade < 0.0f)
			{
				worldFade = 0.0f;
				pThisPart->m_visible = false;
			}
		}

		if (worldFade < myMax) myMax = worldFade;

		float partAlpha = pThisPart->m_alpha;

		if (partAlpha < myMax)
			partAlpha += myMax * (p.m_fadeInTime != 0.0f ? elapsedTime / p.m_fadeInTime : 1.0);

		if (partAlpha > myMax)
			partAlpha = myMax;


		if (partAlpha > 0.0f)
			s_disableEffectBecauseNothingIsVisible = false;

		pThisPart->m_alpha = partAlpha;
	}
}
// Writes all visible fog particles to the vertex buffer.
void TRndWeatherParticleFog::TSubEffect::RenderSubEffect(TRndImmStream& vtx) // FUNCTION: SHH 0x11180750
{
	TParams& params = m_params;
	for (int i = 0; i < MAX_FOG_PARTICLES; ++i)
	{
		if (i < m_numFogParticles && m_particles[i].m_visible)
		{
			static TVector normal(0.0f, 0.0f, -1.0f);
			static TVector up(0.0f, 1.0f, 0.0f);
			TColor col(static_cast<unsigned char>(m_particles[i].m_alpha * 255.0), m_particles[i].m_color.r, m_particles[i].m_color.g, m_particles[i].m_color.b);
			PushParticle(vtx, m_particles[i].m_pos, normal, col, m_particles[i].m_rotation, m_particles[i].m_size);
		}
	}




}
// Hides all fog particles and moves them far away, so that the next update places them anew.
void TRndWeatherParticleFog::TSubEffect::ResetParticles() // FUNCTION: SHH 0x11180900
{
	for (TFogParticle* pThisPart = &m_particles[0]; pThisPart - 1 != &m_particles[MAX_FOG_PARTICLES - 1]; ++pThisPart)
	{
		pThisPart->m_visible = false;
		pThisPart->m_pos.Set(-6666666.0f, -6666666.0f, -6666666.0f);
		pThisPart->m_alpha = 1.0f;
	}

}
void TRndWeatherParticleFog::TSubEffect::Reset() // FUNCTION: SHH 0x11180980
{
	ResetParticles();
	if (m_pConeGeom)
	{
		m_pConeGeom->MarkForDeletion();
		m_pConeGeom = 0;
	}
	if (m_pImmGeom)
	{
		m_pImmGeom->MarkForDeletion();
		m_pImmGeom = 0;
	}


}









// Creates the two textures that the fog is drawn to before it is put on the screen: 160 by 90 pixels for the
// particles and 640 by 360 for the light cone.
void TRndWeatherParticleFog::CreateOffscreenBuffer() // FUNCTION: SHH 0x111809e0
{
	ASSERTMSG(!s_pRenderTargetGroup, "We already have a texture group!");
	s_pRenderTargetGroup = TRndRenderTargetGroup::CreateAndOpen();
	if (s_pRenderTargetGroup)
	{
		m_pOffscreenBuffer = s_pRenderTargetGroup->PreAllocate("PrtFgOffScrnBfr", 160, 90, 1,
			ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_64BIT_HALF, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
		m_pPenetrationBuffer = s_pRenderTargetGroup->PreAllocate("PrtFgPentBfr", 640, 360, 1,
			ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_64BIT_HALF, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
		s_pRenderTargetGroup->Close();
	}
}









// Does nothing: the off-screen buffers are never released.
void TRndWeatherParticleFog::DestroyOffscreenBuffer() // FUNCTION: SHH 0x11180af0
{















}
// Loads the shaders that draw the particles and those that put the finished fog on the screen.
void TRndWeatherParticleFog::LoadShaders() // FUNCTION: SHH 0x11180b00
{
	Mem_PushCategory("Shaders", MEMORYGROUP_RENDERER_SYSTEM);
	g_pPartVShader = TRndShaderLib::GetVShaderByName("ParticleFog", "VS_Part");
	g_pPartPShader = TRndShaderLib::GetPShaderByName("ParticleFog", "PS_Part");
	g_pQuadVShader = TRndShaderLib::GetVShaderByName("ParticleFog", "VS_Quad");
	g_pQuadPShader = TRndShaderLib::GetPShaderByName("ParticleFog", "PS_Quad");
	Mem_PopCategory("Shaders");

}
// Releases the four fog shaders.
void TRndWeatherParticleFog::UnloadShaders() // FUNCTION: SHH 0x11180b80
{
	if (g_pPartVShader)
	{
		TRndShaderLib::ReleaseVShader(g_pPartVShader);
		g_pPartVShader = 0;
	}
	if (g_pPartPShader)
	{
		TRndShaderLib::ReleasePShader(g_pPartPShader);
		g_pPartPShader = 0;
	}
	if (g_pQuadVShader)
	{
		TRndShaderLib::ReleaseVShader(g_pQuadVShader);
		g_pQuadVShader = 0;
	}
	if (g_pQuadPShader)
	{
		TRndShaderLib::ReleasePShader(g_pQuadPShader);
		g_pQuadPShader = 0;
	}
}

// Builds the flashlight's light cone: the tip at the origin, opening along +Z, with a closed end.
void TRndWeatherParticleFog::GenerateConeIntoVertexStream(float radius, float height, const TRGBA& color, int numSections) // FUNCTION: SHH 0x11180c10
{
	unsigned int NumVerts = numSections * 6;
	m_pConeGeom = TRndImmGeometry::Create(0, NumVerts, 2, 3, RND3DCOORD);
	if (m_pConeGeom)
	{
		TRndImmStream& coneStream = m_pConeGeom->GetStream(IMMSTREAM_VERTEX);
		bool bSucceeded = coneStream.Lock(0, -1);
		if (bSucceeded)
		{
			TRndImmStreamAPI* pVtx = &coneStream;
			float psi = MATan(radius, height);
			// The original computes the cone slope and resets its index while emitting through the stream cursor.
			float cp = MCos(psi);
			float sp = MSin(psi);

			int index = 0;

			for (int ix = 0; ix < numSections; ++ix)
			{
				float theta = float(ix) * double(3.1415927f) * 2.0 / float(numSections);
				float ct = MCos(theta);
				float st = MSin(theta);
				float theta2 = float(ix + 1) * double(3.1415927f) * 2.0 / float(numSections);
				float ct2 = MCos(theta2);
				float st2 = MSin(theta2);

				pVtx->SetPosition(TVector(0.0f, 0.0f, height));
				pVtx->SetColor(color);
				pVtx->Next();
				pVtx->SetPosition(TVector(radius * double(st), radius * double(ct), height));
				pVtx->SetColor(color);
				pVtx->Next();
				pVtx->SetPosition(TVector(radius * double(st2), radius * double(ct2), height));
				pVtx->SetColor(color);
				pVtx->Next();
			}

			index = 0;
			for (int ix = 0; ix < numSections; ++ix)
			{
				float theta = float(ix) * double(3.1415927f) * 2.0 / float(numSections);
				float ct = MCos(theta);
				float st = MSin(theta);
				float theta2 = float(ix + 1) * double(3.1415927f) * 2.0 / float(numSections);
				float ct2 = MCos(theta2);
				float st2 = MSin(theta2);

				pVtx->SetPosition(TVector(radius * double(st), radius * double(ct), height));
				pVtx->SetColor(color);
				pVtx->Next();
				pVtx->SetPosition(TVector(0.0f, 0.0f, 0.0f));
				pVtx->SetColor(color);
				pVtx->Next();
				pVtx->SetPosition(TVector(radius * double(st2), radius * double(ct2), height));
				pVtx->SetColor(color);
				pVtx->Next();
			}
			coneStream.Unlock();
		}
		else
		{
			m_pConeGeom->MarkForDeletion();
			m_pConeGeom = 0;
		}
	}

}
// Updates the fog, draws it and the light cone off-screen and then adds them to the picture.
void TRndWeatherParticleFog::DoAllRendering(TRndCamera* pCamera) // FUNCTION: SHH 0x111812a0
{
	s_pRenderTargetGroup->Enable();
	RenderParticleFogToOffscreenBuffer(pCamera);
	ApplyToBackBuffer();
	s_pRenderTargetGroup->Disable();






}
// Moves the fog by a fixed 1/30 second and draws it and the light cone to the off-screen buffers.
void TRndWeatherParticleFog::RenderParticleFogToOffscreenBuffer(TRndCamera* pCamera) // FUNCTION: SHH 0x111812d0
{
	if (!m_enable)
		return;

	if (!m_pImmGeom)
	{
		m_pImmGeom = TRndImmGeometry::Create(0, MAX_FOG_PARTICLES * 6, 2, 3, RND3DCOORD);
	}

	if (!m_pConeGeom)
	{
		GenerateConeIntoVertexStream(m_theEffect.m_params.m_coneRadius, m_theEffect.m_params.m_coneHeight, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), sm_coneRadial);
	}

	TRndProfile::BeginGPUSample("RndPartFogToOffscreenBuf");




	{
		sm_cameraMatrix = pCamera->GetMatrix();
		float elapsedTime = 1.0f / 30.0f;

		if (sm_cameraCut > 0 && sm_cameraCutPos == sm_cameraMatrix.rl)
		{

			m_theEffect.TickSubEffect(1.0f, true);
			sm_cameraCut = 0;
		}
		else
		{
			m_theEffect.TickSubEffect(elapsedTime, false);
		}
	}


	if (s_disableEffectBecauseNothingIsVisible)
		return;

	TRndCameraState::PushCurrent(TRndCameraState::GetCurrent());
	TRndCameraState::BeginContext(0, false);
	{
		float defaultminz, defaultmaxz;
		TRndCameraState::GetDepthMinMax(defaultminz, defaultmaxz);

		TRndImmStream& vtx = m_pImmGeom->GetStream(IMMSTREAM_VERTEX);
		if (vtx.Lock(0, -1))
		{
			m_theEffect.RenderSubEffect(vtx);
			vtx.Unlock();
		}

		TRndCameraState::SetWorldMtx(0);









		m_pOffscreenBuffer->SetDiscardFlag();

		TRndCameraState::SetRenderTarget(m_pOffscreenBuffer, true);

		TRndDriver::ClearFrameBuffer(0xf, TColor(0, 0, 0, 0), 1.0f, 0);

		TRndDriver::ColorWrite_Set(0, 0xf);


		TRndDriver::AlphaTestEnable_Set(0);
		TRndDriver::BlendEnable_Set(1);
		TRndDriver::BlendFunc_Set(D3DBLEND_ONE, D3DBLENDOP_ADD, D3DBLEND_ONE, D3DBLEND_ONE, D3DBLENDOP_ADD, D3DBLEND_ZERO);
		TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);
		TRndDriver::CullMode_Set(D3DCULL_NONE);
		TRndDriver::DepthTest_Set(0, 0);

		TRndDriver::SetTexture(0, m_theEffect.m_pTexture.GetPtr());
		TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(0, RND_SMP_MIPFILTER, D3DTEXF_NONE);
		TRndDriver::DisableTexture(1);


		TRndDriver::SetPixelShader(g_pPartPShader);
		TRndDriver::SetVertexShader(g_pPartVShader);

		TRndMaterial::CommonRender(m_pImmGeom, 0, 4, 0xe, 0x5d);
		TRndDriver::SetPixelShaderConstant(0x82, TRndVFX::s_currentDepthCoeffs, 0, 1, 1);




		m_pImmGeom->Render();


		if (m_pConeGeom)
		{
			bool shouldRender = sm_flashlight_on;

			if (sm_flashlight_delayThisFrame)
			{
				sm_flashlight_delayThisFrame = false;
				shouldRender = !shouldRender;
			}

			if (shouldRender)
			{
				TRndCameraState::SetWorldMtx(&sm_flashlight_matrix);

				m_pConeGeom->SetWorldMtx(&sm_flashlight_matrix);

				TRndDriver::SetPixelShaderConstant(0x82, TRndVFX::s_currentDepthCoeffs, 0, 1, 1);













				TRndVolumetricAgent::PrepareForVolumetricRendering(m_pPenetrationBuffer, m_pPenetrationBuffer->Width(), m_pPenetrationBuffer->Height(), defaultminz, defaultmaxz, m_theEffect.m_params.m_interpCone.m_coneDensityScale, m_theEffect.m_params.m_interpCone.m_coneDensityPower, m_theEffect.m_params.m_interpCone.m_coneDensityClamp, m_theEffect.m_params.m_interpCone.m_coneAttenRange, m_theEffect.m_params.m_interpCone.m_coneAttenPower, 0.005f, 0.0f, 0x6c, 0x6b, 0x71);


				TRndVolumetricAgent::SetupVolAttenParams(false, sm_flashlight_intensity0to1);







				TRndVolumetricAgent::RenderIntoPenetrationBuffer(m_pConeGeom, sm_flashlight_matrix.rl, sm_flashlight_matrix.rz, 0x68, 0x6e, 0x69);

				sm_flashlightRendered = true;
			}
			else
				sm_flashlightRendered = false;
		}


		TRndCameraState::SetRenderTarget(TRndFrameBuffer(TRndDisplayManager::GetBackBufferRenderTarget(), false), true);
	}
	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();


	TRndProfile::EndGPUSample();

}


// FUNCTION: SHH 0x111826d0 ?OnMapLoad@TRndWeatherParticleSys@@UAEXXZ
