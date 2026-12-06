
#include "rndWeatherSnow.h"
#include "../VisualHints/RndVisualHint_RainSplash.h"
#include "rndWeatherMgr.h"
#include "../Geometry/RndIMM.h"
#include <math.h>
#pragma intrinsic(exp)
#include "../material/RndMaterial_Particle.h"
#include "../Scene/RndScene.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../Standard/StdMem_Track.h"

// GLOBAL: SHH 0x11ea2e2c
TSnowParticleSystem* g_pSnowParticleSystem;






































































void TSnowParticleSystem::Reset() // FUNCTION: SHH 0x11187dd0
{
	if (m_pMaterials)
		m_pMaterials->Reset();

	m_vFreeHead = m_pParticles;
	TSnowParticle* pParticle = static_cast<TSnowParticle*>(m_pParticles);
	for (unsigned int i = 0; i < m_numParticlesAllocated - 1; ++i)
	{
		pParticle->m_vNext = pParticle + 1;
		++pParticle;
	}
	pParticle->m_vNext = 0;
}








void TSnowParticleSystem::CreateFilterKernel(float* kernel, const int kernelSize, const float sigma) // FUNCTION: SHH 0x11187e70
{
	const double alphaSqrdx2 = sigma * sigma * 2.0;
	const double const1 = 1.0 / (alphaSqrdx2 * 3.1415927f);
	float totalWeights = 0.0f;
	float* pKernel = kernel;
	for (int y = -kernelSize; y <= kernelSize; ++y)
	{
		for (int x = -kernelSize; x <= kernelSize; ++x)
		{
			const double xSqrd = double(x) * double(x);
			const double ySqrd = double(y) * double(y);
			const double val = (xSqrd + ySqrd) / -alphaSqrdx2;
			const float gVal = exp(val) * const1;
			*pKernel = gVal;
			++pKernel;
			totalWeights += gVal;
		}
	}
	const float normalise = 1.0f / totalWeights;
	pKernel = kernel;
	for (int y = -kernelSize; y <= kernelSize; ++y)
	{
		for (int x = -kernelSize; x <= kernelSize; ++x)
		{
			*pKernel *= normalise;
			++pKernel;
		}
	}

}

TSnowParticleSystem::TSnowParticleSystem(const unsigned short availableParticles) // STUB: SHH 0x11188010 // Particle-pool initialization and the filtered Perlin force table remain incomplete.
{
	// Snow particle storage and the filtered Perlin force table need recovery.







































































































































}










void TSnowParticleSystem::Update(const float elapsedTime) // STUB: SHH 0x11188850 // Per-particle snow velocity updates and expiry traversal remain incomplete.
{
	// The per-particle snow velocity and expiration traversal need recovery.






























}


void TSnowParticle::RenderParticles(TSimpleParticleMaterial* pMaterial, TRndCamera* camera) // STUB: SHH 0x11188b80 // Camera-facing snow geometry and the dynamic vertex-write path remain incomplete.
{
	// The particle draw stream and camera-facing geometry need recovery.
















































































































































}




TRndWeatherSnow::TRndWeatherSnow() // FUNCTION: SHH 0x11189470
{
	m_enable = false;
	m_texHandle.m_pResBase = TResource<TRndTexture>().GetResourceBase();
	m_numToLaunch = 0.0f;
	m_force = true;
	m_snowSizeMin = 1.5f;
	m_snowSizeMax = 3.5f;
	m_snowGravityMin = 0.2f;
	m_snowGravityMax = 0.25f;
	m_snowDensityMin = 0.6f;
	m_snowDensityMax = 1.0f;
	m_snowLifeSpanMin = 6.5f;
	m_snowLifeSpanMax = 7.8f;
	m_pMaterial.m_pResBase = TResource<TRndMaterial>().GetResourceBase();
	m_pParticleMaterial = 0;
	m_pOcclusionHint = 0;

}


TRndWeatherSnow::~TRndWeatherSnow() // FUNCTION: SHH 0x111895c0
{
	Release();
}


void TRndWeatherSnow::OnMapUnload() // FUNCTION: SHH 0x11189620
{
	if (m_pParticleMaterial->m_pRenderable)
	{
	    m_pParticleMaterial->m_pRenderable->MarkForDeletion();
	    m_pParticleMaterial->m_pRenderable = 0;
	    m_pParticleMaterial->Enable(false);
	}
	m_pOcclusionHint = 0;

}


void TRndWeatherSnow::OnMapLoad() // FUNCTION: SHH 0x11189680
{
	TRndImmGeometry* pGeometry = TRndImmGeometry::Create(4, 1000, 2, 3, static_cast<eRndCoordSystem>(0));
	pGeometry->VisualHintPersist_WeatherData(TVector(0.0f, 0.0f, 0.0f), TVector2(0.0f, 0.0f));
	pGeometry->SetRenderPassHint_Particles();
	pGeometry->SetAsParticle();
	g_pSnowParticleSystem->Reset();
	m_pParticleMaterial->SetRenderable(pGeometry);

	for (unsigned int i = 0; i < 1000; ++i)
	{
		TSimpleParticle* pParticle = m_pParticleMaterial->SpawnNewParticle();
		if (pParticle)
		{
			pParticle->m_vLifeLeft = 0.0f;
			pParticle->m_vPosition.Set(-99999.0f, -99999.0f, -99999.0f);
			pParticle->m_vColor.Set(130, 255, 255, 255);
			pParticle->m_vSize = static_cast<unsigned int>(GetSnowSize());
		}
	}
	m_pOcclusionHint = static_cast<TRndVisualHintP_WeatherData*>(pGeometry->m_visualHints[0].GetFirstHintOfType(RND_VISUALHINT_WEATHER_DATA, RND_VISUALHINTLIFE_PERSISTENT));
}


void TRndWeatherSnow::Release() // FUNCTION: SHH 0x11189870
{
	m_enable = false;
	m_pMaterial.m_pResBase = 0;
	if (m_texHandle.IsPtrValid())
	{
		IStandard->base.pIF->Res()->Unlock(m_texHandle.m_pResBase, false, false);
		m_texHandle.m_pResBase = TResource<TRndTexture>().GetResourceBase();
	}
	delete g_pSnowParticleSystem;
	g_pSnowParticleSystem = 0;


}


bool TRndWeatherSnow::Init() // FUNCTION: SHH 0x11189930
{
	enum { MAX_SNOW_PARTICLES = 1000 };

	InitVolume();
	g_pSnowParticleSystem = new TSnowParticleSystem(MAX_SNOW_PARTICLES);
	m_pMaterial = TRndMaterial_Particle::GetMaterial(RND_MATERIAL_PARTICLE_SNOW,
		RND_PARTICLE_DEPTH_ENABLED, RND_PARTICLE_BLEND_AVERAGE, RND_PARTICLE_SHADER_NORMAL);
	m_pParticleMaterial = g_pSnowParticleSystem->RegisterMaterial(m_pMaterial, 0, TRndScene::GetDefaultWorldListID());
	return true;





















}



bool TRndWeatherSnow::Render() // FUNCTION: SHH 0x11189a00
{
	if (!m_texHandle.IsPtrValid() || !m_enable || !m_pParticleMaterial)
		return false;
	return true;
}

void TRndWeatherSnow::TurnOff() // FUNCTION: SHH 0x11189a60
{
}



float TRndWeatherSnow::GetSnowSize() const // STUB: SHH 0x1118a8f0 // The PC float-to-integer argument conversions and stack frame still differ.
{
	return TRndWeatherManager::RandInRange(int(m_snowSizeMin * 32.0), int(m_snowSizeMax * 32.0));
}

















bool TRndWeatherSnow::Tick(const TMatrix4& cameraMatrix, float elapsedTime) // STUB: SHH 0x11189a70 // Weather bounds, density calculation, and the snow-spawn loop remain incomplete.
{
	// The snow density, weather bounds and particle spawn loop need recovery.
	return false;













































































}

void TRndWeatherSnow::SetSnowTexture(TResource<TRndTexture>& texture) // FUNCTION: SHH 0x11189eb0
{
	m_texHandle = texture;
	if (m_pMaterial.IsPtrValid())
		m_pMaterial->SetTexture(0, texture);
	else
		Warning(WARNING_Programming, "trying to set snow texture without snow having been initialized");

	if (m_pParticleMaterial)
		m_pParticleMaterial->m_pTexture = m_texHandle;
	else
		Warning(WARNING_Programming, "trying to set snow texture without snow having been initialized");




}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1118a8a0 ??_ETSnowParticleSystem@@UAEPAXI@Z
