#include "rndWeatherRainDrop.h"
#include "rndWeatherRain.h"
#include "../particles/RndSimpleParticle.h"
#include "../Geometry/RndIMM.h"
#include "../material/RndMaterial_Particle.h"
#include "../Scene/RndScene.h"
#include "../../../Standard/StdMem_Track.h"
#include "../Geometry/RndParticleGeom.h"
// GLOBAL: SHH 0x11e97e5c
TMatrix4* TRainParticles::s_particleGrid;
// GLOBAL: SHH 0x11e97e60
TRainParticleSystem* s_pRainParticleSystem;
// GLOBAL: SHH 0x11e97e64
TVectorP TRainParticles::s_lastGridPos;
#include "../VisualHints/RndVisualHint_RainSplash.h"
#include "rndWeatherMgr.h"
#include "../system/RndDisplayManager.h"
#include "../../../Standard/StdTimer.h"
struct TParticleStream { TVectorP m_vPosition; float m_size; unsigned int m_vColor; unsigned int m_normal_frame; unsigned int m_velocity; short m_vRotation; short m_vAspect; };






















































void TRainParticleSystem::Reset() // FUNCTION: SHH 0x11182a80
{
	if (m_pMaterials)
		m_pMaterials->Reset();

	m_vFreeHead = m_pParticles;
	TRainParticles* pParticle = static_cast<TRainParticles*>(m_pParticles);
	for (unsigned int i = 0; i < m_numParticlesAllocated - 1; ++i)
	{
		pParticle->m_vNext = pParticle + 1;
		++pParticle;
	}
	pParticle->m_vNext = 0;
}

TRainParticleSystem::TRainParticleSystem(const unsigned short availableParticles) // FUNCTION: SHH 0x11182b20
{
	m_numParticlesAllocated = availableParticles;
	const int partSize = availableParticles * sizeof(TVelocitySpriteParticle);
	char* pParticleMem = static_cast<char*>(__Mem_Allocate(partSize, 128, __FILE__, __LINE__));
	m_pParticlesBase = pParticleMem; TVelocitySpriteParticle* particle = reinterpret_cast<TVelocitySpriteParticle*>(pParticleMem); m_pParticles = particle;
	for (int i = 0; i < availableParticles; ++i) { particle->m_vRotation = 0; particle->m_vAspect = 64; particle->m_vFrame = 0; particle->m_vLifeLeft = -1.0f; particle->m_vNext = particle + 1; ++particle; }
	(--particle)->m_vNext = 0; m_vFreeHead = m_pParticles; m_pMaterials = 0; m_pNext = s_pSystems; s_pSystems = this; SystemRenderFunc = TPointSpriteParticle::RenderParticles;
	m_speed = 400.0f;
	if (!TRainParticles::s_particleGrid)
		TRainParticles::s_particleGrid = new TMatrix4[43];
	{
		TSimpleParticle* pParticle = m_pParticles;
		while (pParticle) {
			pParticle->m_vColor.Set(255, 255, 255, 255);
			pParticle->m_vSize = 48;
			pParticle->m_vRotation = 0x8000;
			pParticle->m_vAspect = 0x200;
			pParticle = pParticle->m_vNext;
		}
	}
	SystemRenderFunc = TRainParticles::RenderParticles;
	for (int i = 0; i < 43; ++i) TRainParticles::s_particleGrid[i].Identity();
	TRainParticles::s_lastGridPos = TVectorP(-9999.0f, -9999.0f, -9999.0f);
}









void TRainParticleSystem::Update(const float elapsedTime) // FUNCTION: SHH 0x11182dc0
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "RainUpdate");
	float partSpeed = m_speed * elapsedTime;
	TSimpleParticleMaterial* pMaterialGroup = m_pMaterials;
	while (pMaterialGroup) {
		if (pMaterialGroup->m_bEnabled) {
			TSimpleParticle* pSimpleParticle = pMaterialGroup->m_pUsedHead; TSimpleParticle** ppParticle = &pMaterialGroup->m_pUsedHead; int particleCount = pMaterialGroup->m_vParticlesUsed;
			TRndImmStream& vertices = pMaterialGroup->m_pRenderable->GetStream(IMMSTREAM_CONTROL);
			if (vertices.Lock(0, -1)) {
				while (pSimpleParticle) {
					const float timeLeft = pSimpleParticle->m_vLifeLeft - elapsedTime; TSimpleParticle* pNextParticle = pSimpleParticle->m_vNext;
					if (timeLeft >= 0.0f) {
						pSimpleParticle->m_vLifeLeft = timeLeft; ppParticle = &pSimpleParticle->m_vNext;
						TVelocitySpriteParticle* pParticle = static_cast<TVelocitySpriteParticle*>(pSimpleParticle);
						{
							const float vx = pParticle->m_vVelocity.x * partSpeed; const float vy = pParticle->m_vVelocity.y * partSpeed; const float vz = pParticle->m_vVelocity.z * partSpeed;
							pParticle->m_vPosition.x += vx; pParticle->m_vPosition.y += vy; pParticle->m_vPosition.z += vz;
							TVectorP normal = pParticle->m_vVelocity; TColor& col = pParticle->m_vColor; normal.Normalize();
							TParticleStream pcontrol; pcontrol.m_vPosition = pParticle->m_vPosition; pcontrol.m_size = pParticle->m_vSize / 32.0;
							pcontrol.m_vColor = (col.a << 24) | (col.b << 16) | (col.g << 8) | col.r; pcontrol.m_normal_frame = 0;
							pcontrol.m_velocity = (static_cast<unsigned char>(normal.z * 127.0 + 128.0) << 16) | (static_cast<unsigned char>(normal.y * 127.0 + 128.0) << 8) | static_cast<unsigned char>(normal.x * 127.0 + 128.0);
							pcontrol.m_vAspect = pParticle->m_vAspect; vertices.SetData(&pcontrol); vertices.Next();
						}
					} else { *ppParticle = pNextParticle; pSimpleParticle->m_vLifeLeft = -1.0f; pSimpleParticle->m_vNext = m_vFreeHead; m_vFreeHead = pSimpleParticle; --particleCount; }
					pSimpleParticle = pNextParticle;
				}
				vertices.Unlock();
			}
			pMaterialGroup->m_ppUsedHead = ppParticle; pMaterialGroup->m_vParticlesUsed = particleCount;
		}
		pMaterialGroup = pMaterialGroup->m_pNextInSystem;
	}


	TTimerManager::PopTimer(__FILE__, __LINE__);















































































































}






void TRainParticles::RenderParticles(TSimpleParticleMaterial* pMaterial, TRndCamera* camera) // STUB: SHH 0x11183130 // The dynamic vertex stream and camera-facing rain-streak geometry remain incomplete.
{
	// The rain vertex stream and camera-facing geometry need recovery.




























































































}













TRndWeatherRain::TRndWeatherRain() // FUNCTION: SHH 0x11183970
	: m_speed(500.0f), m_accumulatedTime(0.0f), m_fovMultiplier(1.25f), m_depthMultiplier(1.25f),
	  m_colorHead(0.53125f, 0.53125f, 0.5625f), m_alphaHead(0.8f),
	  m_colorTail(0.53125f, 0.53125f, 0.5625f), m_alphaTail(0.8f)
{
	m_numParticles = 704;
	m_rainDropDiffuseTexture.m_pResBase = TResource<TRndTexture>().GetResourceBase();
	m_rainDropNormalTexture.m_pResBase = TResource<TRndTexture>().GetResourceBase();
	m_enable = false;
	m_numToLaunch = 0.0f;
	m_force = true;
	m_pMaterial.m_pResBase = TResource<TRndMaterial>().GetResourceBase();
	m_pParticleMaterial = 0;
	m_pOcclusionHint = 0;
}


TRndWeatherRain::~TRndWeatherRain() // FUNCTION: SHH 0x11183b70
{
	Release();
}


void TRndWeatherRain::Release() // FUNCTION: SHH 0x11183be0
{
	m_pMaterial.m_pResBase = 0;
	m_enable = false;
	m_splash.Release();

	if (s_pRainParticleSystem)
	{
		delete s_pRainParticleSystem;
	}
	s_pRainParticleSystem = 0;
	m_pParticleMaterial = 0;

	if (TRainParticles::s_particleGrid)
	{
		delete[] TRainParticles::s_particleGrid;
	}
	TRainParticles::s_particleGrid = 0;










}


bool TRndWeatherRain::Init() // FUNCTION: SHH 0x11183c90
{
	enum { MAX_RAIN_PARTICLES = 704 };

	InitVolume();
	m_splash.Init();

	m_pMaterial = TRndMaterial_Particle::GetMaterial(RND_MATERIAL_PARTICLE_RAIN,
		RND_PARTICLE_DEPTH_ENABLED, RND_PARTICLE_BLEND_AVERAGE, RND_PARTICLE_SHADER_REFRACTION);
	s_pRainParticleSystem = new TRainParticleSystem(MAX_RAIN_PARTICLES);
	m_pParticleMaterial = s_pRainParticleSystem->RegisterMaterial(m_pMaterial, 0, TRndScene::GetDefaultWorldListID());
	return true;













































}


void TRndWeatherRain::TurnOff() // FUNCTION: SHH 0x11183d70
{
	m_splash.TurnOff();



}





void TRndWeatherRain::OnMapUnload() // FUNCTION: SHH 0x11183d90
{
	m_splash.OnMapUnload();

	if (m_pParticleMaterial->m_pRenderable)
	{
		m_pParticleMaterial->m_pRenderable->MarkForDeletion();
		m_pParticleMaterial->m_pRenderable = 0;
		m_pParticleMaterial->Enable(false);
	}

	m_pOcclusionHint = 0;

}


void TRndWeatherRain::OnMapLoad() // STUB: SHH 0x11183e00 // 352/352B (99.4%): TRndImmGeometry base is 4 bytes shorter (m_fadeMult at +0x334 vs retail +0x338).
{
	TRndParticleGeom* pRenderable = TRndParticleGeom::Create(m_pMaterial, false, false);
	pRenderable->GetStream(IMMSTREAM_CONTROL).SetElementCount(704);
	pRenderable->SetFadeMult(1.2f);
	pRenderable->SetBrightness(4.0f);
	pRenderable->SetTexture(m_rainDropDiffuseTexture);
	pRenderable->SetNormalMap(m_rainDropNormalTexture);

	pRenderable->VisualHintPersist_WeatherData(TVector(0.0f, 0.0f, 0.0f), TVector2(0.0f, 0.0f));
	pRenderable->SetRenderPassHint_PostBackBufferBlur();

	m_pOcclusionHint = static_cast<TRndVisualHintP_WeatherData*>(pRenderable->m_visualHints[0].GetFirstHintOfType(RND_VISUALHINT_WEATHER_DATA, RND_VISUALHINTLIFE_PERSISTENT));

	s_pRainParticleSystem->Reset();
	m_pParticleMaterial->SetRenderable(pRenderable);

	m_splash.OnMapLoad();






}


bool TRndWeatherRain::Render() // FUNCTION: SHH 0x11183f60
{
	if (!m_rainDropDiffuseTexture.IsPtrValid() || !m_enable || !m_pParticleMaterial)
		return false;
	return true;

}



bool TRndWeatherRain::Tick(const TMatrix4& cameraMatrix, float elapsedTime) // FUNCTION: SHH 0x11183fc0
{
	if (!m_rainDropDiffuseTexture.IsPtrValid() || !m_enable || !m_pParticleMaterial)
		return false;
	if (!UpdateVolume(cameraMatrix, elapsedTime))
		return false;
	if (!m_force && m_pParticleMaterial->GetNumParticlesUsed() == 0)
	{
		m_enable = false;
		m_force = true;
		TurnOff();
		return true;
	}
	m_pOcclusionHint->SetGridCenter(cameraMatrix.rl);
	m_pOcclusionHint->SetBlockableFlags(m_bBlockableByGeometry ? 0xd : 0);
	TTimerManager::PushTimer(__FILE__, __LINE__, "RainTick");
	m_pParticleMaterial->Enable(true);
	TRndDisplayManager::RequestBlurredBackBufferBands();
	const float intensity = g_pRndWeatherMgr->GetIntensity();
	m_numToLaunch += elapsedTime * 704.0f * intensity;
	int particlesToSpawn = static_cast<int>(m_numToLaunch);
	m_numToLaunch -= static_cast<float>(particlesToSpawn);
	if (!m_force)
		particlesToSpawn = 0;
	if (particlesToSpawn > 0)
	{
		TVector vWind;
		vWind = g_pRndWeatherMgr->GetWind();
		TVector vPartVel;
		vPartVel.x = vWind.x;
		vPartVel.y = -1.0f;
		vPartVel.z = vWind.z;
		while (particlesToSpawn--)
		{
			TVelocitySpriteParticle* pParticle = static_cast<TVelocitySpriteParticle*>(m_pParticleMaterial->SpawnNewParticle());
			if (!pParticle)
				break;
			pParticle->m_vLifeLeft = TRndWeatherManager::RandInRange(0.9f, 1.1f);
			pParticle->m_vPosition.x = TRndWeatherManager::RandInRange(-128.0f, 128.0f);
			pParticle->m_vPosition.y = TRndWeatherManager::RandInRange(350.0f, 400.0f);
			pParticle->m_vPosition.z = TRndWeatherManager::RandInRange(-128.0f, 128.0f);
			pParticle->m_vVelocity = vPartVel;
		}
	}

























































	TTimerManager::PopTimer(__FILE__, __LINE__);
	m_splash.Tick(cameraMatrix, elapsedTime);
	return true;














































































































}




void TRndWeatherRain::SetTextures(TResource<TRndTexture>& diffuse, TResource<TRndTexture>& normal, TResource<TRndTexture>& splash) // FUNCTION: SHH 0x11184350
{
	m_splash.SetTexture(splash);
	m_rainDropDiffuseTexture = diffuse;
	m_rainDropNormalTexture = normal;

	if (m_pMaterial.IsPtrValid())
	{
		m_pMaterial->SetTexture(0, m_rainDropDiffuseTexture);
	}
	else
	{
		Warning(WARNING_Programming, "trying to set rain texture without Init having been called first");
	}

	if (m_pParticleMaterial)
	{
		TRndParticleGeom* particleGeometry = static_cast<TRndParticleGeom*>(m_pParticleMaterial->m_pRenderable);
		if (particleGeometry)
		{
			particleGeometry->SetTexture(m_rainDropDiffuseTexture);
			particleGeometry->SetNormalMap(m_rainDropNormalTexture);
		}
		m_pParticleMaterial->m_pTexture = diffuse;
	}
	else
	{
		Warning(WARNING_Programming, "trying to set rain texture without Init having been called first");
	}


}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11184bb0 ??_GTRainParticleSystem@@UAEPAXI@Z

// STUB: SHH 0x11184c00 ?VisualHintPersist_WeatherData@TRndRenderable@@QAEXABUTVector@@ABUTVector2@@@Z // The weather-data hint requires the canonical visual-hint layout and inline construction.
// FUNCTION: SHH 0x11184d40 ?SetRenderPassHint_PostBackBufferBlur@TRndRenderable@@QAEXXZ
