#include "RenderAPI.h"
#include "RndWeatherRainSplash.h"
#include "rndWeatherMgr.h"
#include "Geometry/RndImm.h"
#include "Material/RndMaterial.h"
#include "../../../Standard/StdMem_Track.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_RainSplash.h"
#include "../material/RndMaterial_Particle.h"
#include "../../../StdGlobal/EGInterface.h"
#include "Scene/RndScene.h"
#include "Geometry/rndModel.h"
#include "../../../Standard/StdRandom.h"
enum { MAX_SPLASH_PARTICLES = 1700 };
static unsigned short s_FreeParticleIndices[MAX_SPLASH_PARTICLES];
static TSplashParticle* s_SplashParticlePool[MAX_SPLASH_PARTICLES];
static TSplashParticleSystem* s_pSplashParticleSystem;
#include <math.h>





















// Allocates the splashes and puts all of them on the free list.
TSplashParticleSystem::TSplashParticleSystem(const unsigned short availableParticles) // FUNCTION: SHH 0x11184da0
{
	m_numParticlesAllocated = availableParticles;
	unsigned int size = availableParticles * sizeof(TSplashParticle);
	char* pAlloc = static_cast<char*>(__Mem_Allocate(size, 128, __FILE__, __LINE__));
	m_pParticlesBase = pAlloc;
	TSplashParticle* pParticle = reinterpret_cast<TSplashParticle*>(pAlloc);
	m_pParticles = pParticle;
	for (int i = 0; i < availableParticles; ++i)
	{
		pParticle->m_vRotation = 0;
		pParticle->m_vAspect = 64;
		pParticle->m_vFrame = 0;
		pParticle->m_vLifeLeft = -1.0f;
		pParticle->m_vNext = pParticle + 1;
		++pParticle;
	}
	(--pParticle)->m_vNext = 0;
	m_vFreeHead = m_pParticles;
	m_pMaterials = 0;
	m_pNext = s_pSystems;
	s_pSystems = this;
	SystemRenderFunc = TPointSpriteParticle::RenderParticles;
	SystemRenderFunc = TSplashParticle::RenderParticles;
}
static TVectorP s_SplashPointsArray[MAX_SPLASH_PARTICLES];
static TVector4 s_gridArea;
static TVector4 s_prevGridArea;
// Removes all splashes and returns them to the free list.
void TSplashParticleSystem::Reset() // FUNCTION: SHH 0x11184ef0
{
	if (m_pMaterials)
	{
		m_pMaterials->Reset();
	}
	m_vFreeHead = m_pParticles;
	TSplashParticle* pParticle = static_cast<TSplashParticle*>(m_pParticles);
	for (unsigned int i = 0; i < m_numParticlesAllocated - 1; ++i)
	{
		pParticle->m_vNext = pParticle + 1;
		++pParticle;
	}
	pParticle->m_vNext = 0;
}
// Lets each splash grow and fade with age. Splashes whose time is up return to the free list.
void TSplashParticleSystem::Update(const float elapsedTime) // FUNCTION: SHH 0x11184f90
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
						TSplashParticle* pParticle = static_cast<TSplashParticle*>(pSimpleParticle);
						const float t = pParticle->m_vLifeLeft * pParticle->m_vRecipTotalLife;
						{
							const float oneMinusT = 1.0f - t;
							vertices.SetPointSprite(pParticle->m_vPosition,
								TColor(
									static_cast<unsigned char>(t * pParticle->m_vColorStart.a + oneMinusT * pParticle->m_vColorEnd.a),
									static_cast<unsigned char>(t * pParticle->m_vColorStart.r + oneMinusT * pParticle->m_vColorEnd.r),
									static_cast<unsigned char>(t * pParticle->m_vColorStart.g + oneMinusT * pParticle->m_vColorEnd.g),
									static_cast<unsigned char>(t * pParticle->m_vColorStart.b + oneMinusT * pParticle->m_vColorEnd.b)),
								oneMinusT * (pParticle->m_vSizeEnd - pParticle->m_vSizeStart) + pParticle->m_vSizeStart);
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


// Queues all splashes for drawing, in one piece, with the splash texture.
void TSplashParticle::RenderParticles(TSimpleParticleMaterial* pMaterial, TRndCamera* camera) // FUNCTION: SHH 0x11185270
{
	pMaterial->m_pRenderable->VisualHint_Texture(pMaterial->m_pTexture, TResource<TRndMaterial>::Null, 0, false);
	pMaterial->m_pRenderable->AddToRenderList(pMaterial->m_renderList, -1);
}
// Sets the default look: 1.5 units growing to 4-7 in about 0.2 s. The 2% bias to characters has no effect.
TRndRainSplash::TRndRainSplash() // FUNCTION: SHH 0x11185330
{
	m_texHandle.m_pResBase = TResource<TRndTexture>().GetResourceBase();
	m_pParticleMaterial = 0;
	m_rainSplashOpacity = 55.0f;
	m_rainSplashSizeStart = 1.5f;
	m_rainSplashSizeEndMin = 4.0f;
	m_rainSplashSizeEndMax = 7.0f;
	m_rainSplashLifeSpanMin = 0.17f;
	m_rainSplashLifeSpanMax = 0.25f;
	m_rainSplashSpawningCharacterBias = 0.02f;
	m_pMaterial.m_pResBase = TResource<TRndMaterial>().GetResourceBase();
	m_pParticleMaterial = 0;
	m_pOcclusionHint = 0;


}
// Releases the splashes and unlocks their texture.
TRndRainSplash::~TRndRainSplash() // FUNCTION: SHH 0x11185490
{
	Release();
}

// Frees the splashes, unlocks their texture and forgets the models that attract splashes.
void TRndRainSplash::Release() // FUNCTION: SHH 0x11185530
{
	delete s_pSplashParticleSystem;
	s_pSplashParticleSystem = 0;
	m_pMaterial.m_pResBase = 0;
	if (m_texHandle.IsPtrValid())
	{
		IStandard->base.pIF->Res()->Unlock(m_texHandle.m_pResBase, false, false);
		m_texHandle.m_pResBase = TResource<TRndTexture>().GetResourceBase();
	}
	m_rainSplashBiasModels.Purge();

}

// Gives up the geometry of the splashes when a level ends. OnMapLoad() creates it again.
void TRndRainSplash::OnMapUnload() // FUNCTION: SHH 0x11185630
{
	if (m_pParticleMaterial->m_pRenderable)
	{
		m_pParticleMaterial->m_pRenderable->MarkForDeletion();
		m_pParticleMaterial->m_pRenderable = 0;
		m_pParticleMaterial->Enable(false);
	}
	m_pOcclusionHint = 0;

}

// Creates the geometry for a new level, and all 1700 splashes far away, where they are not seen.
void TRndRainSplash::OnMapLoad() // FUNCTION: SHH 0x11185690
{
	TRndImmGeometry* pRenderable = TRndImmGeometry::Create(4, MAX_SPLASH_PARTICLES, 2, 3, static_cast<eRndCoordSystem>(0));
	pRenderable->VisualHintPersist_WeatherData(TVector(0.0f, 0.0f, 0.0f), TVector2(0.0f, 0.0f));
	pRenderable->SetRenderPassHint_Particles();
	pRenderable->SetAsParticle();
	s_pSplashParticleSystem->Reset();
	m_pParticleMaterial->SetRenderable(pRenderable);
	for (unsigned int i = 0; i < MAX_SPLASH_PARTICLES; ++i)
	{
		TSplashParticle* pParticle = static_cast<TSplashParticle*>(m_pParticleMaterial->SpawnNewParticle());
		if (pParticle)
		{
			float lifetime = GetRandomLifetime();
			s_SplashParticlePool[i] = pParticle;
			pParticle->m_vRecipTotalLife = 1.0 / lifetime;
			pParticle->m_vLifeLeft = lifetime;
			pParticle->m_vPosition.x = -99999.0f;
			pParticle->m_vPosition.y = -99999.0f;
			pParticle->m_vPosition.z = -99999.0f;
			pParticle->m_vRotation = 0;
			pParticle->m_vColorStart.Set(static_cast<unsigned char>(m_rainSplashOpacity), 255, 255, 255);
			pParticle->m_vColorEnd.Set(0, 255, 255, 255);
			pParticle->m_vSize = 320;
			pParticle->m_vSizeStart = m_rainSplashSizeStart;
			pParticle->m_vSizeEnd = TRndWeatherManager::RandInRange(m_rainSplashSizeEndMin, m_rainSplashSizeEndMax);
		}
	}
	m_pOcclusionHint = static_cast<TRndVisualHintP_WeatherData*>(pRenderable->m_visualHints[0].GetFirstHintOfType(RND_VISUALHINT_WEATHER_DATA, RND_VISUALHINTLIFE_PERSISTENT));
}

// Creates the splash material and room for 1700 splashes. Always returns true.
bool TRndRainSplash::Init() // FUNCTION: SHH 0x11185900
{
	enum { SPLASH_BIAS_BUCKETS = 1024 };
	s_pSplashParticleSystem = new TSplashParticleSystem(MAX_SPLASH_PARTICLES);
	m_pMaterial = TRndMaterial_Particle::GetMaterial(RND_MATERIAL_PARTICLE_RAINSPLASH,
		RND_PARTICLE_DEPTH_ENABLED, RND_PARTICLE_BLEND_ADD, RND_PARTICLE_SHADER_NORMAL);
	m_pParticleMaterial = s_pSplashParticleSystem->RegisterMaterial(m_pMaterial, 0, TRndScene::GetDefaultWorldListID());
	m_rainSplashBiasModels.Clear();
	m_rainSplashBiasModels.SetDivisor(SPLASH_BIAS_BUCKETS);
	return true;

}

// Moves all splashes out of sight and forgets the models that attract splashes.
void TRndRainSplash::TurnOff() // FUNCTION: SHH 0x111859f0
{
	if (!s_pSplashParticleSystem)
		return;

	s_pSplashParticleSystem->Reset();
	for (unsigned int i = 0; i < MAX_SPLASH_PARTICLES; ++i)
	{
		TSplashParticle* pParticle = static_cast<TSplashParticle*>(m_pParticleMaterial->SpawnNewParticle());
		if (pParticle)
		{
			float lifetime = GetRandomLifetime();
			s_SplashParticlePool[i] = pParticle;
			pParticle->m_vRecipTotalLife = 1.0 / lifetime;
			pParticle->m_vLifeLeft = lifetime;
			pParticle->m_vPosition.x = -99999.0f;
			pParticle->m_vPosition.y = -99999.0f;
			pParticle->m_vPosition.z = -99999.0f;
			pParticle->m_vRotation = 0;
			pParticle->m_vColorStart.Set(static_cast<unsigned char>(m_rainSplashOpacity), 255, 255, 255);
			pParticle->m_vColorEnd.Set(0, 255, 255, 255);
			pParticle->m_vSize = 320;
			pParticle->m_vSizeStart = m_rainSplashSizeStart;
			pParticle->m_vSizeEnd = TRndWeatherManager::RandInRange(m_rainSplashSizeEndMin, m_rainSplashSizeEndMax);
		}
	}
	m_rainSplashBiasModels.Clear();

}
// Always returns true: every free splash is used again at once.
bool TRndRainSplash::ShouldWeSpawn() const // FUNCTION: SHH 0x11185b90
{
	return true;

}

// Sets the splash image. Warns if Init() has not created the material yet.
void TRndRainSplash::SetTexture(TResource<TRndTexture>& texture) // FUNCTION: SHH 0x11185ba0
{
	m_texHandle = texture;
	if (m_pMaterial.IsPtrValid())
		m_pMaterial->SetTexture(0, m_texHandle);
	else
		Warning(WARNING_Programming, "Trying to set texture on rain splash without having initialised the material first");
}

// Returns how long a new splash lasts, in seconds, between the set minimum and maximum.
float TRndRainSplash::GetRandomLifetime() const // FUNCTION: SHH 0x11185c90
{
	return TRndWeatherManager::RandInRange(m_rainSplashLifeSpanMin, m_rainSplashLifeSpanMax);
}
// Turns a pointer into a hash key. The low 4 bits are dropped because aligned pointers share them.
static inline unsigned int GetKeyFromPointer(const void* ptr)
{
	return reinterpret_cast<unsigned int>(ptr) >> 4;
}

// Adds a model, such as a character, that attracts extra splashes. Adding it twice has no effect.
void TRndRainSplash::AddRainSplashBiasModel(TRndModel* pModel) // FUNCTION: SHH 0x11185cc0
{
	unsigned int key = GetKeyFromPointer(pModel);
	if (!m_rainSplashBiasModels.Contains(key))
	{
		m_rainSplashBiasModels.Insert(key, pModel);
	}

}

// Stops a model from attracting splashes. Ignored if it was never added.
void TRndRainSplash::RemoveRainSplashBiasModel(TRndModel* pModel) // FUNCTION: SHH 0x11185d10
{
	unsigned int key = GetKeyFromPointer(pModel);
	if (m_rainSplashBiasModels.Contains(key))
	{
		m_rainSplashBiasModels.Remove(key);
	}

}

// Picks a point mostly near the center of a random attracting model, never the last of several. False if none.
bool TRndRainSplash::GetModelBiasedSpawnPoint(float& dx, float& dz) // FUNCTION: SHH 0x11185d60
{
	if (!m_rainSplashBiasModels.Length())
		return false;

	int indexOfModel = TRandom::RandInt(m_rainSplashBiasModels.Length() - 1);
	THash<TRndModel*>::iterator iter = m_rainSplashBiasModels.begin();
	for (int i = 0; i < indexOfModel; ++i)
		++iter;

	const TBoundSphere* pBoundSphere = iter.second()->GetBoundSphere();
	float characterMinX = pBoundSphere->GetCenter().x - pBoundSphere->GetRadius();
	float characterMaxX = pBoundSphere->GetCenter().x + pBoundSphere->GetRadius();
	float characterMinZ = pBoundSphere->GetCenter().z - pBoundSphere->GetRadius();
	float characterMaxZ = pBoundSphere->GetCenter().z + pBoundSphere->GetRadius();
	dx = TRandom::RandInRange(characterMinX, characterMaxX);
	dz = TRandom::RandInRange(characterMinZ, characterMaxZ);

	static unsigned int steps = 1;
	for (unsigned int i = 0; i < steps; ++i)
	{
		float xDist = fabs(dx - pBoundSphere->GetCenter().x);
		float minX = pBoundSphere->GetCenter().x - xDist;
		float maxX = pBoundSphere->GetCenter().x + xDist;
		float zDist = fabs(dz - pBoundSphere->GetCenter().z);
		float minZ = pBoundSphere->GetCenter().z - zDist;
		float maxZ = pBoundSphere->GetCenter().z + zDist;
		dx = TRandom::RandInRange(minX, maxX);
		dz = TRandom::RandInRange(minZ, maxZ);
	}

	return true;

}
// Starts a new splash within 500 units of the camera for each expired one; far ones are fainter.
bool TRndRainSplash::Tick(const TMatrix4& cameraMatrix, float elapsedTime) // FUNCTION: SHH 0x11186530
{

	if (!m_texHandle.IsPtrValid() || !m_pParticleMaterial)
		return false;


	m_vCameraMatrix = &cameraMatrix;


	m_pParticleMaterial->Enable(true);

	float gridRadiusW = 500.0f;
	float gridRadiusH = gridRadiusW;
	TVector2 center(cameraMatrix.rl.x, cameraMatrix.rl.z);



	float minX = center.x - gridRadiusW;
	float minZ = center.y - gridRadiusH;
	float maxX = center.x + gridRadiusW;
	float maxZ = center.y + gridRadiusH;


	s_prevGridArea = s_gridArea;


	s_gridArea.x = minX;
	s_gridArea.y = minZ;
	s_gridArea.z = maxX;
	s_gridArea.w = maxZ;


	m_pOcclusionHint->SetGridCenter(cameraMatrix.rl);
	m_pOcclusionHint->SetBlockableFlags(m_bBlockableByGeometry ? 0xd : 0);


	unsigned int numFree = 0;
	for (unsigned short i = 0; i < MAX_SPLASH_PARTICLES; ++i)
	{

		if (!s_SplashParticlePool[i] || s_SplashParticlePool[i]->m_vLifeLeft < 0.0f)
		{

			s_FreeParticleIndices[numFree++] = i;
		}
	}





	for (unsigned int i = 0; i < numFree; ++i)
	{

		unsigned int freeParticleIndex = s_FreeParticleIndices[i];


		TVectorP* pPoint = &s_SplashPointsArray[freeParticleIndex];

		float spawnX = TRndWeatherManager::RandInRange(minX, maxX);
		float spawnY = 0.0f;
		float spawnZ = TRndWeatherManager::RandInRange(minZ, maxZ);


		float randFloat = TRndWeatherManager::RandInRange(0.0f, 1.0f);
		if (randFloat <= m_rainSplashSpawningCharacterBias)
		{
			GetModelBiasedSpawnPoint(spawnX, spawnZ);
		}


		pPoint->x = spawnX;
		pPoint->y = spawnY;
		pPoint->z = spawnZ;
	}



	for (unsigned int i = 0; i < numFree; ++i)
	{

		if (!ShouldWeSpawn())
			continue;


		TSplashParticle* simpleParticle = static_cast<TSplashParticle*>(m_pParticleMaterial->SpawnNewParticle());
		if (!simpleParticle)
		{

			ASSERTMSG(FALSE, "We should have had some free particles here!");
			break;
		}


		unsigned int freeParticleIndex = s_FreeParticleIndices[i];


		s_SplashParticlePool[freeParticleIndex] = simpleParticle;




		float totalLife = GetRandomLifetime();


		simpleParticle->m_vRecipTotalLife = 1.0 / totalLife;
		simpleParticle->m_vLifeLeft = totalLife;
		simpleParticle->m_vPosition = s_SplashPointsArray[freeParticleIndex];
		simpleParticle->m_vPosition.y += 1.0f;


		float dist = sqrtf((simpleParticle->m_vPosition.x - m_vCameraMatrix->rl.x) * (simpleParticle->m_vPosition.x - m_vCameraMatrix->rl.x) + (simpleParticle->m_vPosition.z - m_vCameraMatrix->rl.z) * (simpleParticle->m_vPosition.z - m_vCameraMatrix->rl.z));

		if (dist < 300.0f)
			dist = 1.0f;
		else
		{
			dist = 1.0f - (dist - 300.0f) / 200.0f;

			if (dist < 0.0f)
				dist = 0.0f;
		}


		simpleParticle->m_vColorStart.Set(static_cast<unsigned char>(dist * m_rainSplashOpacity), 160, 160, 160);
		simpleParticle->m_vColorEnd.Set(0, 160, 160, 160);
		simpleParticle->m_vSizeEnd = TRndWeatherManager::RandInRange(m_rainSplashSizeEndMin, m_rainSplashSizeEndMax);
	}

	return true;
}

// Shows one splash at the given point. Does nothing if all splashes are in use.
void TRndRainSplash::AddSplash(const TVector& pos) // FUNCTION: SHH 0x11186b90
{
	TSplashParticle* pParticle = static_cast<TSplashParticle*>(m_pParticleMaterial->SpawnNewParticle());
	if (pParticle)
	{
		float lifetime = GetRandomLifetime();
		pParticle->m_vRecipTotalLife = 1.0 / lifetime;
		pParticle->m_vLifeLeft = lifetime;
		pParticle->m_vPosition = pos;
		pParticle->m_vColorStart.Set(static_cast<unsigned char>(m_rainSplashOpacity), 160, 160, 160);
		pParticle->m_vColorEnd.Set(0, 160, 160, 160);
		pParticle->m_vSizeEnd = TRndWeatherManager::RandInRange(m_rainSplashSizeEndMin, m_rainSplashSizeEndMax);
	}


}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11187470 ??_GTSplashParticleSystem@@UAEPAXI@Z

// Header-owned archive and particle helpers.
// FUNCTION: SHH 0x111875d0 ??Eiterator@?$THash@PAUTRndModel@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x111876a0 ??Eiterator@?$THash@PAUTRndModel@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x11187710 ??1?$THash@PAUTRndModel@@@@QAE@XZ
// FUNCTION: SHH 0x11187760 ?SetDivisor@?$THash@PAUTRndModel@@@@QAEXI@Z
// FUNCTION: SHH 0x11187940 ?Insert@?$THash@PAUTRndModel@@@@QAE_NIPAUTRndModel@@@Z
// FUNCTION: SHH 0x111879d0 ?Contains@?$THash@PAUTRndModel@@@@QAE_NI@Z
// FUNCTION: SHH 0x11187a50 ??0iterator@?$THash@PAUTRndModel@@@@QAE@PBU1@@Z
// FUNCTION: SHH 0x11187aa0 ?Remove@?$THash@PAUTRndModel@@@@QAE_NI@Z
// FUNCTION: SHH 0x11187b60 ?Clear@?$THash@PAUTRndModel@@@@QAEXXZ
// FUNCTION: SHH 0x11187c00 ?FindItem@?$THash@PAUTRndModel@@@@QBE?AUiterator@1@I@Z
// FUNCTION: SHH 0x11187cc0 ?AllocNode@?$THash@PAUTRndModel@@@@IAEPAUTHashNode@1@@XZ
// FUNCTION: SHH 0x11187d40 ?FreeNode@?$THash@PAUTRndModel@@@@IAEXPAUTHashNode@1@@Z

// FUNCTION: SHH 0x111874c0 ?SetPointSprite@TRndImmStreamAPI@@QAEXABUTVectorP@@ABUTColor@@M@Z
// FUNCTION: SHH 0x11187570 ?SetRenderPassHint_Particles@TRndRenderable@@QAEXXZ
