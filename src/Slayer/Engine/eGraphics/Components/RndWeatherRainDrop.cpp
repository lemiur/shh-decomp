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
#include "../VisualHints/RndVisualHint_RainSplash.h"











































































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
TRainParticleSystem::TRainParticleSystem(const unsigned short availableParticles) // STUB: SHH 0x11182b20 // Particle-pool allocation, element initialization, and freelist wiring remain incomplete.
{
	// The rain particle allocation, initialization and free-list setup need recovery.
























}


void TRainParticleSystem::Update(const float elapsedTime) // STUB: SHH 0x11182dc0 // Active-list traversal, particle integration, and expiry removal remain incomplete.
{
	// The particle integration and expiration traversal need recovery.















































































































}






void TRainParticles::RenderParticles(TSimpleParticleMaterial* pMaterial, TRndCamera* camera) // STUB: SHH 0x11183130 // The dynamic vertex stream and camera-facing rain-streak geometry remain incomplete.
{
	// The rain vertex stream and camera-facing geometry need recovery.




















































































































}













TRndWeatherRain::TRndWeatherRain() // STUB: SHH 0x11183970 // Weather-resource ownership and the launch parameter defaults remain incomplete.
{
	// The rain resource initializers and launch defaults need recovery.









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


bool TRndWeatherRain::Tick(const TMatrix4& cameraMatrix, float elapsedTime) // STUB: SHH 0x11183fc0 // Weather bounds, rain density, and the particle-spawn loop remain incomplete.
{
	// The rain density, weather bounds and particle spawn loop need recovery.
	return false;














































































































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
