#include "rndWeatherRainDrop.h"
#include "rndWeatherRain.h"
#include "../particles/RndSimpleParticle.h"
#include "../Geometry/RndIMM.h"




















































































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


void TRndWeatherRain::Release() // STUB: SHH 0x11183be0 // The material, texture-resource, and splash release sequence remains incomplete.
{
	// The rain material/resource and splash release sequence needs recovery.

























}


bool TRndWeatherRain::Init() // STUB: SHH 0x11183c90 // Particle-system allocation and particle-material registration remain incomplete.
{
	// The rain particle system and material registration sequence needs recovery.
	return false;





















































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


void TRndWeatherRain::OnMapLoad() // STUB: SHH 0x11183e00 // The immediate-geometry stream format and rain material registration remain incomplete.
{
	// The rain immediate-geometry stream registration needs recovery.





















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




void TRndWeatherRain::SetTextures(TResource<TRndTexture>& diffuse, TResource<TRndTexture>& normal, TResource<TRndTexture>& splash) // STUB: SHH 0x11184350 // Texture-resource ownership and normal-map updates remain incomplete.
{
	// The resource ownership and normal-map update path needs recovery.




























}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11184bb0 ??_GTRainParticleSystem@@UAEPAXI@Z

// STUB: SHH 0x11184c00 ?VisualHintPersist_WeatherData@TRndRenderable@@QAEXABUTVector@@ABUTVector2@@@Z // The weather-data hint requires the canonical visual-hint layout and inline construction.
// STUB: SHH 0x11184d40 ?SetRenderPassHint_PostBackBufferBlur@TRndRenderable@@QAEXXZ // The post-back-buffer-blur hint requires the canonical visual-hint layout and inline construction.
