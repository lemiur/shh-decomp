#include "RenderAPI.h"
#include "rndWeatherRainDrop.h"
#include "rndWeatherRain.h"
#include "../particles/RndSimpleParticle.h"
#include "Geometry/RndImm.h"
#include "../material/RndMaterial_Particle.h"
#include "Scene/RndScene.h"
#include "../../../Standard/StdMem_Track.h"
#include "../Geometry/RndParticleGeom.h"
// GLOBAL: SHH 0x11e97e5c
TMatrix4* TRainParticles::s_particleGrid;
// GLOBAL: SHH 0x11e97e60
TRainParticleSystem* s_pRainParticleSystem = 0;
// GLOBAL: SHH 0x11e97e64
TVectorP TRainParticles::s_lastGridPos;
#include "../VisualHints/RndVisualHint_RainSplash.h"
#include "rndWeatherMgr.h"
#include "System/RndDisplayManager.h"
#include "../../../Standard/StdTimer.h"

#include "Scene/RndCamera.hpp"



















































// Removes all raindrops and returns them to the free list.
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
// Allocates the raindrops, which fall at 400 units per second, and the grid of 43 places to draw them.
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








// Moves the falling drops and writes them to the vertex buffer. Drops whose time is up return to the free list.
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



// Draws the rain around the camera. There is only one block of drops, 256 by 400 by 256 units. It is drawn at
// up to 43 places of a grid that moves with the camera: 5 by 5 blocks, plus 3 by 3 above and below. Blocks out
// of view are skipped.
void TRainParticles::RenderParticles(TSimpleParticleMaterial* pMaterial, TRndCamera* camera) // FUNCTION: SHH 0x11183130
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
	TRndParticleGeom* pGeom = static_cast<TRndParticleGeom*>(pMaterial->m_pRenderable);
	pGeom->SetTexture(pMaterial->m_pTexture);
	TBoundSphere bound;
	bound.m_radius = MSqrt(128.0f * 128.0f + 200.0f * 200.0f + 128.0f * 128.0f);
	for (int i = 0; i < 43; i++)
	{
		TBoundBox tmpBox;
		tmpBox.m_vMin.x = s_particleGrid[i].rl.x - 128.0f;
		tmpBox.m_vMin.y = s_particleGrid[i].rl.y;
		tmpBox.m_vMin.z = s_particleGrid[i].rl.z - 128.0f;
		tmpBox.m_vMax.x = s_particleGrid[i].rl.x + 128.0f;
		tmpBox.m_vMax.y = s_particleGrid[i].rl.y + 400.0f;
		tmpBox.m_vMax.z = s_particleGrid[i].rl.z + 128.0f;
		if (camera->GetBoxVisibility(tmpBox) != VISIBILITY_INVISIBLE)
		{
			TRndInstancedImmGeometry* pInstancedParticle = new TRndInstancedImmGeometry;
			TMatrix4& refWorldMtx = pInstancedParticle->GetWorldTransform();
			pInstancedParticle->m_pTemplateGeometry = pGeom;
			refWorldMtx = s_particleGrid[i];
			bound.m_center = refWorldMtx.rl;
			pInstancedParticle->SetBoundSphere(bound);
			pInstancedParticle->AddToRenderList(pMaterial->m_renderList);
			pInstancedParticle->SetRenderPassHint_PostBackBufferBlur();
			pInstancedParticle->SetAsParticle();
		}
	}
















}












// Starts switched off, with room for 704 drops. Init() and SetTextures() must be called before it can rain.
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

// Releases the drops, the splashes and the drawing grid.
TRndWeatherRain::~TRndWeatherRain() // FUNCTION: SHH 0x11183b70
{
	Release();
}

// Switches the rain off and frees the drops, the splashes and the drawing grid.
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

// Creates the rain's material, its 704 drops and the splashes. Always returns true.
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

// Removes the splashes at once. The drops that are still falling are not touched.
void TRndWeatherRain::TurnOff() // FUNCTION: SHH 0x11183d70
{
	m_splash.TurnOff();



}




// Gives up the geometry of the drops and splashes when a level ends. OnMapLoad() creates it again.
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

// Creates the geometry of the drops and splashes for a new level, and starts without any drops.
void TRndWeatherRain::OnMapLoad() // FUNCTION: SHH 0x11183e00
{
	TRndParticleGeom* pRenderable = TRndParticleGeom::Create(m_pMaterial, false, false);
	pRenderable->GetStream(IMMSTREAM_CONTROL).SetElementCount(704);
	pRenderable->SetBrightness(1.2f);
	pRenderable->SetRefractionScale(4.0f);
	pRenderable->SetTexture(m_rainDropDiffuseTexture);
	pRenderable->SetNormalMap(m_rainDropNormalTexture);

	pRenderable->VisualHintPersist_WeatherData(TVector(0.0f, 0.0f, 0.0f), TVector2(0.0f, 0.0f));
	pRenderable->SetRenderPassHint_PostBackBufferBlur();

	m_pOcclusionHint = static_cast<TRndVisualHintP_WeatherData*>(pRenderable->m_visualHints[0].GetFirstHintOfType(RND_VISUALHINT_WEATHER_DATA, RND_VISUALHINTLIFE_PERSISTENT));

	s_pRainParticleSystem->Reset();
	m_pParticleMaterial->SetRenderable(pRenderable);

	m_splash.OnMapLoad();






}

// Returns true if the rain is on and has its textures. The drawing itself is done by the particle system.
bool TRndWeatherRain::Render() // FUNCTION: SHH 0x11183f60
{
	if (!m_rainDropDiffuseTexture.IsPtrValid() || !m_enable || !m_pParticleMaterial)
		return false;
	return true;

}

// Adds new drops, up to 704 per second depending on the weather's intensity, which fall in the direction of the
// wind. Once m_force is cleared, no drops are added, and the rain switches itself off after the last one.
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


// Sets the images for the drops (color and surface normals) and for the splashes. Warns if Init() has not been
// called yet.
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


// FUNCTION: SHH 0x11184d40 ?SetRenderPassHint_PostBackBufferBlur@TRndRenderable@@QAEXXZ
