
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

// GLOBAL: SHH 0x11ea0e28
signed char TSnowParticleSystem::s_perlinTable[64][64][2];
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










void TSnowParticleSystem::Update(const float elapsedTime) // FUNCTION: SHH 0x11188850
{
	signed char (&motionTable)[64][64][2] = s_perlinTable;
	float subWindSpeed = elapsedTime * 0.15625;
	float yVarSpeed = elapsedTime * 0.26953125;
	float windSpeed = elapsedTime * 230.0;
	{
		TSimpleParticleMaterial* pMaterialGroup = m_pMaterials;
		while (pMaterialGroup)
		{
			if (pMaterialGroup->m_bEnabled)
			{
				TSimpleParticle* pSimpleParticle = pMaterialGroup->m_pUsedHead;
				TSimpleParticle** ppParticle = &pMaterialGroup->m_pUsedHead;
				int particleCount = pMaterialGroup->m_vParticlesUsed;
				TRndImmStream& vertices = pMaterialGroup->m_pRenderable->GetStream(IMMSTREAM_VERTEX);
				if (vertices.Lock(0, -1))
				{
					while (pSimpleParticle)
					{
						const float timeLeft = pSimpleParticle->m_vLifeLeft - elapsedTime;
						TSimpleParticle* pNextParticle = pSimpleParticle->m_vNext;
						if (timeLeft >= 0.0f)
						{
							pSimpleParticle->m_vLifeLeft = timeLeft;
							ppParticle = &pSimpleParticle->m_vNext;
							TSnowParticle* pParticle = static_cast<TSnowParticle*>(pSimpleParticle);
							{
								const float x = pParticle->m_vPosition.x;
								const float z = pParticle->m_vPosition.z;
								const int xVal = static_cast<int>(x) & 63;
								const int zVal = static_cast<int>(z) & 63;
								const signed char (&sinCos)[2] = motionTable[xVal][zVal];
								const float sinom = static_cast<float>(sinCos[0]);
								const float cosom = static_cast<float>(sinCos[1]);
								float wx = pParticle->m_vVelocity.x * windSpeed;
								float wy = pParticle->m_vVelocity.y * windSpeed;
								float wz = pParticle->m_vVelocity.z * windSpeed;
								pParticle->m_vPosition.x = x + subWindSpeed * sinom + wx;
								pParticle->m_vPosition.z = z + subWindSpeed * cosom + wz;
								pParticle->m_vPosition.y += yVarSpeed * sinom + wy;
								vertices.SetPointSprite(pParticle->m_vPosition, pParticle->m_vColor, pParticle->m_vSize / 32.0);
								vertices.Next();
							}
						}
						else
						{
							*ppParticle = pNextParticle;
							pSimpleParticle->m_vLifeLeft = -1.0f;
							pSimpleParticle->m_vNext = m_vFreeHead;
							m_vFreeHead = pSimpleParticle;
							--particleCount;
						}
						pSimpleParticle = pNextParticle;
					}
					vertices.Unlock();
				}
				pMaterialGroup->m_ppUsedHead = ppParticle;
				pMaterialGroup->m_vParticlesUsed = particleCount;
			}
			pMaterialGroup = pMaterialGroup->m_pNextInSystem;
		}
	}






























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



inline float TRndWeatherSnow::GetSnowSize() const // STUB: SHH 0x1118a8f0 // The PC float-to-integer argument conversions and stack frame still differ.
{
	return TRndWeatherManager::RandInRange(int(m_snowSizeMin * 32.0), int(m_snowSizeMax * 32.0));
}

inline float TRndWeatherSnow::GetSnowGravity() const
{
	return TRndWeatherManager::RandInRange(m_snowGravityMin, m_snowGravityMax) * 40.0;
}

inline float TRndWeatherSnow::GetSnowDensity() const
{
	return TRndWeatherManager::RandInRange(m_snowDensityMin, m_snowDensityMax);
}

















bool TRndWeatherSnow::Tick(const TMatrix4& cameraMatrix, float elapsedTime) // FUNCTION: SHH 0x11189a70
{
	if (!m_texHandle.IsPtrValid() || !m_enable || !m_pParticleMaterial)
		return false;
	if (!UpdateVolume(cameraMatrix, elapsedTime))
		return false;
	m_pParticleMaterial->Enable(true);
	TVector vVel = g_pRndWeatherMgr->GetWind();
	float length = vVel.Length();
	const float minLength = 0.5f;
	if (length < minLength)
		length = minLength;
	const float minLifeTime = m_snowLifeSpanMin;
	const float maxLifeTime = m_snowLifeSpanMax;
	const float maxParticlesPerFrame = 1000.0 / ((maxLifeTime + minLifeTime) * 30.0 * 0.5);
	const float spawnBalance = maxParticlesPerFrame * 30.0;
	m_pOcclusionHint->SetGridCenter(cameraMatrix.rl);
	m_pOcclusionHint->SetBlockableFlags(m_bBlockableByGeometry ? 1 : 0);
	m_numToLaunch += elapsedTime * spawnBalance * GetSnowDensity();
	int numParticlesToLaunch = static_cast<int>(m_numToLaunch);
	m_numToLaunch -= static_cast<float>(numParticlesToLaunch);
	vVel.y = -(GetSnowGravity() * elapsedTime);
	if (!m_force)
	{
		if (g_pSnowParticleSystem->GetNumParticlesUsed() == 0)
		{
			m_enable = false;
			m_force = true;
			TurnOff();
			return true;
		}
		numParticlesToLaunch = 0;
	}
	while (numParticlesToLaunch--)
	{
		TSnowParticle* pParticle = static_cast<TSnowParticle*>(m_pParticleMaterial->SpawnNewParticle());
		if (!pParticle)
			break;
		const float lifeTime = TRndWeatherManager::RandInRange(minLifeTime, maxLifeTime);
		pParticle->m_vLifeLeft = lifeTime;
		pParticle->m_vPosition.x = TRndWeatherManager::RandInRange(-128.0f, 128.0f);
		pParticle->m_vPosition.y = TRndWeatherManager::RandInRange(380.0f, 400.0f);
		pParticle->m_vPosition.z = TRndWeatherManager::RandInRange(-128.0f, 128.0f);
		pParticle->m_vVelocity = vVel;
		pParticle->m_vSize = static_cast<unsigned int>(GetSnowSize());
	}
	return true;













































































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
