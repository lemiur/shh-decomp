#include "rndWeatherParticleFog.h"
#include "../Geometry/RndIMM.h"
#include "../system/RndRenderTargetGroup.h"
#include "../../../Standard/StdMathMatrix.h"
#include "../../../Standard/StdMem_Track.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../Scene/RndLight.hpp"
#include "../../../Standard/StdMemory.h"
#include "../Geometry/RndImm.hpp"
#include "../Helpers/Rnd2DPrim.h"
#include "../../../Standard/StdMathTrig.h"
bool TRndWeatherParticleFog::m_enable;
TRndWeatherParticleFog::TSubEffect TRndWeatherParticleFog::m_theEffect;
int TRndWeatherParticleFog::sm_cameraCut;
TVector TRndWeatherParticleFog::sm_cameraCutPos;
TRndImmGeometry* TRndWeatherParticleFog::m_pImmGeom;
TRndImmGeometry* TRndWeatherParticleFog::m_pConeGeom;
TRndTexture* TRndWeatherParticleFog::m_pOffscreenBuffer;
TRndTexture* TRndWeatherParticleFog::m_pPenetrationBuffer;

static TRndRenderTargetGroup* s_pRenderTargetGroup;

static TRndVShader* g_pPartVShader;
static TRndPShader* g_pPartPShader;
static TRndVShader* g_pQuadVShader;
static TRndPShader* g_pQuadPShader;
TVector TRndWeatherParticleFog::sm_flashlight_pos;
TVector TRndWeatherParticleFog::sm_flashlight_dir;
float TRndWeatherParticleFog::sm_flashlight_range;
float TRndWeatherParticleFog::sm_flashlight_inner;
float TRndWeatherParticleFog::sm_flashlight_outer;
TRndColor TRndWeatherParticleFog::sm_flashlight_color;
TRndLightAttenuationType TRndWeatherParticleFog::sm_flashlight_attenType;
float TRndWeatherParticleFog::sm_flashlight_attenPower;
TMatrix4 TRndWeatherParticleFog::sm_flashlight_matrix;
bool TRndWeatherParticleFog::sm_flashlight_on;
bool TRndWeatherParticleFog::sm_flashlight_delayThisFrame;
float TRndWeatherParticleFog::sm_flashlight_intensity0to1;










































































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






















TRndWeatherParticleFog::TRndWeatherParticleFog() // FUNCTION: SHH 0x1117e6d0
{
	m_enable = false;
	m_intensity = 0.0f;
}



TRndWeatherParticleFog::~TRndWeatherParticleFog() // FUNCTION: SHH 0x1117e710
{
	Release();
}



void TRndWeatherParticleFog::PreAllocateTexturesAndShaders() // FUNCTION: SHH 0x1117e770
{
	CreateOffscreenBuffer();
	LoadShaders();
}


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


void TRndWeatherParticleFog::Reset(unsigned char a) // FUNCTION: SHH 0x1117e860
{
	m_theEffect.Reset();
}


void TRndWeatherParticleFog::TSubEffect::ApplyParams(const TRndWeatherParticleFog::TParams& p) // FUNCTION: SHH 0x1117e880
{
	m_params = p;
}


void TRndWeatherParticleFog::OnCameraCut(const TVector& cameraCutPos) // FUNCTION: SHH 0x1117e8b0
{
	sm_cameraCut = 1;
	sm_cameraCutPos = cameraCutPos;



}



bool TRndWeatherParticleFog::Tick(const TMatrix4& cameraMatrix, float elapsedTime, const bool bPausedRender) // FUNCTION: SHH 0x1117e8f0
{
	return true;
}


void TRndWeatherParticleFog::TSubEffect::PushParticle(TRndImmStream& vtx, const TVector& pos, const TVector& normal, const TColor& color, float rotRadians, float particleSize) // STUB: SHH 0x1117e900 // Fog particle submission still needs billboard vertex generation and stream writes.
{

















}

bool TRndWeatherParticleFog::Render() // FUNCTION: SHH 0x1117ee10
{
	return true;
}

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

void TRndWeatherParticleFog::ApplyToBackBuffer() // STUB: SHH 0x1117efb0 // Offscreen fog compositing still needs the framebuffer and immediate-stream setup.
{







































































































































}



void TRndWeatherParticleFog::Refresh(const float elapsedTime) // FUNCTION: SHH 0x1117f8c0
{
}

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

TRndWeatherParticleFog::TSubEffect::TSubEffect() // FUNCTION: SHH 0x1117fa60
{
	m_numFogParticles = 0;
}

TRndWeatherParticleFog::TSubEffect::~TSubEffect() // FUNCTION: SHH 0x1117fad0
{
	m_pTexture.m_pResBase = 0;




}

void TRndWeatherParticleFog::TSubEffect::TickSubEffect(float elapsedTime, bool hardReset) // STUB: SHH 0x1117faf0 // Subeffect update still needs the spawn, particle lifetime and movement loops.
{

























































































































































}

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










void TRndWeatherParticleFog::DestroyOffscreenBuffer() // FUNCTION: SHH 0x11180af0
{















}

void TRndWeatherParticleFog::LoadShaders() // FUNCTION: SHH 0x11180b00
{
	Mem_PushCategory("Shaders", MEMORYGROUP_RENDERER_SYSTEM);
	g_pPartVShader = TRndShaderLib::GetVShaderByName("ParticleFog", "VS_Part");
	g_pPartPShader = TRndShaderLib::GetPShaderByName("ParticleFog", "PS_Part");
	g_pQuadVShader = TRndShaderLib::GetVShaderByName("ParticleFog", "VS_Quad");
	g_pQuadPShader = TRndShaderLib::GetPShaderByName("ParticleFog", "PS_Quad");
	Mem_PopCategory("Shaders");

}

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

void TRndWeatherParticleFog::DoAllRendering(TRndCamera* pCamera) // FUNCTION: SHH 0x111812a0
{
	s_pRenderTargetGroup->Enable();
	RenderParticleFogToOffscreenBuffer(pCamera);
	ApplyToBackBuffer();
	s_pRenderTargetGroup->Disable();






}

void TRndWeatherParticleFog::RenderParticleFogToOffscreenBuffer(TRndCamera* pCamera) // STUB: SHH 0x111812d0 // Offscreen fog rendering still needs target ownership and the render submission pass.
{





























































































































































}

// FUNCTION: SHH 0x111826d0 ?OnMapLoad@TRndWeatherParticleSys@@UAEXXZ
