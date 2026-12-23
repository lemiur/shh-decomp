#include "RenderAPI.h"
#include "rndWeatherSnow.h"
#include "../VisualHints/RndVisualHint_RainSplash.h"
#include "rndWeatherMgr.h"
#include "Geometry/RndImm.h"
#include <math.h>
#pragma intrinsic(exp)
#include "../material/RndMaterial_Particle.h"
#include "Scene/RndScene.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../Standard/StdMem_Track.h"

// GLOBAL: SHH 0x11ea0e28
signed char TSnowParticleSystem::s_perlinTable[64][64][2];
// GLOBAL: SHH 0x11ea2e28
TMatrix4* TSnowParticle::s_particleGrid = 0;
// GLOBAL: SHH 0x11ea2e2c
TSnowParticleSystem* g_pSnowParticleSystem = 0;
// GLOBAL: SHH 0x11ea2e30
TVectorP TSnowParticle::s_lastGridPos;

#pragma intrinsic(sin, cos)

#include "Scene/RndCamera.hpp"
#include "../VisualHints/RndVisualHint_Texture.h"

























































// Puts every snowflake back on the free list, so the whole pool can be launched again.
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
TSnowParticleSystem::TSnowParticleSystem(const unsigned short availableParticles) // FUNCTION: SHH 0x11188010
{
	enum { GRID_SIZE = 43, PERLIN_SIZE = 64, PERLIN_OCTAVES = 5 };
	m_numParticlesAllocated = availableParticles;
	const int partSize = availableParticles * sizeof(TSnowParticle);
	char* pParticleMem = static_cast<char*>(__Mem_Allocate(partSize, 128, __FILE__, __LINE__));
	m_pParticlesBase = pParticleMem;
	TSnowParticle* particle = reinterpret_cast<TSnowParticle*>(pParticleMem);
	m_pParticles = particle;
	for (int i = 0; i < availableParticles; ++i)
	{
		particle->m_vRotation = 0;
		particle->m_vAspect = 64;
		particle->m_vFrame = 0;
		particle->m_vLifeLeft = -1.0f;
		particle->m_vNext = particle + 1;
		++particle;
	}
	(--particle)->m_vNext = 0;
	m_vFreeHead = m_pParticles;
	m_pMaterials = 0;
	m_pNext = s_pSystems;
	s_pSystems = this;
	SystemRenderFunc = TPointSpriteParticle::RenderParticles;
	SystemRenderFunc = TSnowParticle::RenderParticles;

	{
		{
			if (!TSnowParticle::s_particleGrid)
				TSnowParticle::s_particleGrid = new TMatrix4[GRID_SIZE];
			for (int i = 0; i < GRID_SIZE; ++i)
				TSnowParticle::s_particleGrid[i].Identity();
			TSnowParticle::s_lastGridPos = TVectorP(-9999.0f, -9999.0f, -9999.0f);

			static float srcTable[PERLIN_SIZE][PERLIN_SIZE];
			static float workTable[PERLIN_SIZE][PERLIN_SIZE];
			static float destTable[PERLIN_SIZE][PERLIN_SIZE];
			float sigma;
			for (int y = 0; y < PERLIN_SIZE; ++y)
			{
				for (int x = 0; x < PERLIN_SIZE; ++x)
				{
					srcTable[x][y] = float(rand() & RAND_MAX) * (1.0f / RAND_MAX);
					destTable[x][y] = 0.0f;
				}
			}

			const float persistence = 1.0f;
			sigma = 0.5f;

			for (int octave = 0; octave < PERLIN_OCTAVES; ++octave)
			{
				const int windowSize = (1 << octave) - 1;
				int ampScalar = 1 << (PERLIN_OCTAVES - octave);
				float amplitudeScale = 1.0 / float(ampScalar);
				float amplitude = persistence * amplitudeScale;
				const int kernelSize = windowSize * 2 + 1;
				float* weights = new float[kernelSize * kernelSize];
				float minAmp = 10000.0f;
				float maxAmp = -10000.0f;
				if (windowSize > 0)
					CreateFilterKernel(weights, windowSize, sigma);

				for (int x = 0; x < PERLIN_SIZE; ++x)
				{
					for (int y = 0; y < PERLIN_SIZE; ++y)
					{
						float value = 0.0f;
						if (windowSize > 0)
						{
							float* pWeights = weights;
							float tabCount = 0.0f; // R36: The original initializes a weight accumulator and leaves it unused.
							for (int dy = -windowSize; dy <= windowSize; ++dy)
							{
								for (int dx = -windowSize; dx <= windowSize; ++dx)
								{
									int wrappedx = (y + dx) & (PERLIN_SIZE - 1);
									int wrappedy = (x + dy) & (PERLIN_SIZE - 1);
									value += srcTable[wrappedx][wrappedy] * *pWeights;
									++pWeights;
								}
							}
						}
						else
						{
							value = srcTable[y][x];
						}
						workTable[y][x] = value;
						if (value < minAmp)
							minAmp = value;
						if (value > maxAmp)
							maxAmp = value;
					}
				}
				for (int x = 0; x < PERLIN_SIZE; ++x)
				{
					for (int y = 0; y < PERLIN_SIZE; ++y)
					{
						float value = workTable[y][x] - minAmp;
						value *= 1.0 / (maxAmp - minAmp);
						destTable[y][x] += value * amplitude;
					}
				}
				sigma *= 2.0;
				delete[] weights;
			}

			for (int y = 0; y < PERLIN_SIZE; ++y)
			{
				for (int x = 0; x < PERLIN_SIZE; ++x)
				{
					float val = destTable[x][y];
					float theta = val * double(2 * 3.1415927f);
					float sinang = float(sin(theta)) * 128.0;
					float cosang = float(cos(theta)) * 128.0;
					if (sinang > 127.0)
						sinang = 127.0f;
					else if (sinang < -128.0)
						sinang = -128.0f;
					if (cosang > 127.0)
						cosang = 127.0f;
					else if (cosang < -128.0)
						cosang = -128.0f;
					s_perlinTable[x][y][0] = static_cast<signed char>(sinang);
					s_perlinTable[x][y][1] = static_cast<signed char>(cosang);
				}
			}
		}
	}
}





























// Moves all falling flakes and refills the point sprite buffer. Besides its own velocity, each flake drifts
// along a precomputed noise table, which gives the swirling motion. Flakes whose life is over return to the
// free list.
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

// Draws the same set of flakes in each visible cell of a 43-cell grid that follows the camera.
void TSnowParticle::RenderParticles(TSimpleParticleMaterial* pMaterial, TRndCamera* camera) // FUNCTION: SHH 0x11188b80
{
	if (!camera)
		return;
	TMatrix4 cameraMatrix = camera->GetMatrix();
	float camX = cameraMatrix.rl.x;
	float camY = cameraMatrix.rl.y;
	float camZ = cameraMatrix.rl.z;
	float xPos = (int)(camX / 256.0f);
	float yPos = (int)(camY / 400.0f);
	float zPos = (int)(camZ / 256.0f);
	if (camX < 0.0f)
		xPos -= 0.5f;
	else
		xPos += 0.5f;
	if (camY < 0.0f)
		yPos -= 1.0f;
	if (camZ < 0.0f)
		zPos -= 0.5f;
	else
		zPos += 0.5f;
	if (s_lastGridPos.x != xPos ||
		s_lastGridPos.y != yPos ||
		s_lastGridPos.z != zPos)
	{
		s_lastGridPos.x = xPos;
		s_lastGridPos.y = yPos;
		s_lastGridPos.z = zPos;
		int gridNum = 0;
		for (int z = 0; z < 5; z++)
		{
			for (int x = 0; x < 5; x++)
			{
				float xOffset = x - 2;
				float zOffset = z - 2;
				s_particleGrid[gridNum].rl.x = (xPos + xOffset) * 256.0f;
				s_particleGrid[gridNum].rl.y = yPos * 400.0f;
				s_particleGrid[gridNum].rl.z = (zPos + zOffset) * 256.0f;
				gridNum++;
				if (x > 0 && x < 4 && z > 0 && z < 4)
				{
					s_particleGrid[gridNum].rl.x = (xPos + xOffset) * 256.0f;
					s_particleGrid[gridNum].rl.y = (yPos + 1.0f) * 400.0f;
					s_particleGrid[gridNum].rl.z = (zPos + zOffset) * 256.0f;
					gridNum++;
					s_particleGrid[gridNum].rl.x = (xPos + xOffset) * 256.0f;
					s_particleGrid[gridNum].rl.y = (yPos - 1.0f) * 400.0f;
					s_particleGrid[gridNum].rl.z = (zPos + zOffset) * 256.0f;
					gridNum++;
				}
			}
		}
	}
	TRndImmGeometry* pGeom = pMaterial->m_pRenderable;
	pGeom->AddVisualHintToMaterial(TResource<TRndMaterial>::Null, new TRndVisualHintT_Texture(pMaterial->m_pTexture, 0, false));
	TBoundSphere bound;
	bound.m_radius = MSqrt(128.0f * 128.0f + 200.0f * 200.0f + 128.0f * 128.0f);
	bound.m_radius *= 1.2f;
	for (int i = 0; i < 43; i++)
	{
		TBoundBox tmpBox;
		tmpBox.m_vMin.x = s_particleGrid[i].rl.x - 179.2f;
		tmpBox.m_vMin.y = s_particleGrid[i].rl.y - 40000.0f;
		tmpBox.m_vMin.z = s_particleGrid[i].rl.z - 179.2f;
		tmpBox.m_vMax.x = s_particleGrid[i].rl.x + 179.2f;
		tmpBox.m_vMax.y = s_particleGrid[i].rl.y + 4000.0f;
		tmpBox.m_vMax.z = s_particleGrid[i].rl.z + 179.2f;
		if (camera->GetBoxVisibility(tmpBox) != VISIBILITY_INVISIBLE)
		{
			TRndInstancedImmGeometry* pInstancedParticle = new TRndInstancedImmGeometry;
			TMatrix4& refWorldMtx = pInstancedParticle->GetWorldTransform();
			pInstancedParticle->m_pTemplateGeometry = pGeom;
			refWorldMtx = s_particleGrid[i];
			bound.m_center = refWorldMtx.rl;
			pInstancedParticle->SetBoundSphere(bound);
			pInstancedParticle->DisableFrustumCulling();
			pInstancedParticle->AddToRenderList(pMaterial->m_renderList);
			pInstancedParticle->SetRenderPassHint_Particles();
			pInstancedParticle->SetAsParticle();
		}
	}


































































}


// Starts disabled, without a texture or material, and with default ranges for flake size, fall speed, density
// and life span.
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

// Frees the snow particle system and the texture reference.
TRndWeatherSnow::~TRndWeatherSnow() // FUNCTION: SHH 0x111895c0
{
	Release();
}

// Drops the snow geometry of the map being unloaded and disables the snow particles.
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

// Creates the snow geometry for the new map and fills it with 1000 flakes parked far outside the world.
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

// Disables snow, unlocks its texture and deletes the snow particle system.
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

// Creates the 1000-flake particle system and its depth-tested, blended material. Always returns true.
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


// Draws nothing itself; only returns whether snow is enabled and its texture and particle material are set.
bool TRndWeatherSnow::Render() // FUNCTION: SHH 0x11189a00
{
	if (!m_texHandle.IsPtrValid() || !m_enable || !m_pParticleMaterial)
		return false;
	return true;
}
// Does nothing. Tick() calls it once the last flake is gone after snowfall was told to stop.
void TRndWeatherSnow::TurnOff() // FUNCTION: SHH 0x11189a60
{
}


// Returns a random flake size within the configured range, in 1/32 units.
inline float TRndWeatherSnow::GetSnowSize() const // FUNCTION: SHH 0x1118a8f0
{
	return TRndWeatherManager::RandInRange(int((m_snowSizeMin) * 32.0), int((m_snowSizeMax) * 32.0));
}
// Returns a random fall speed within the configured range, scaled by 40.
inline float TRndWeatherSnow::GetSnowGravity() const
{
	return TRndWeatherManager::RandInRange(m_snowGravityMin, m_snowGravityMax) * 40.0;
}
// Returns a random density factor within the configured range; it scales how many flakes are launched.
inline float TRndWeatherSnow::GetSnowDensity() const
{
	return TRndWeatherManager::RandInRange(m_snowDensityMin, m_snowDensityMax);
}














// Launches new flakes at the top of the snow cells, carried by the current wind. When snowfall has been told to
// stop, it launches none and disables the snow once the last flake is gone. Returns false if snow is off, not
// set up, or no time has passed.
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
// Sets the flake texture on the material and the particles. Warns if Init() has not run yet.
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
