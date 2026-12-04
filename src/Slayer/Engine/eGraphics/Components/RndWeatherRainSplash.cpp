#include "RndWeatherRainSplash.h"
#include "rndWeatherMgr.h"
#include "../Geometry/RndIMM.h"
#include "../material/RndMaterial.h"
#include "../../../Standard/StdMem_Track.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../material/RndMaterial_Particle.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../Scene/RndScene.h"

enum { MAX_SPLASH_PARTICLES = 1700 };

static TSplashParticle* s_pSplashParticles[MAX_SPLASH_PARTICLES];
static TSplashParticleSystem* s_pSplashParticleSystem;





























TSplashParticleSystem::TSplashParticleSystem(const unsigned short availableParticles) // STUB: SHH 0x11184da0 // Particle-system initialization uses different temporaries around the inherited setup calls.
{
	m_numParticlesAllocated = availableParticles;
	unsigned int size = availableParticles * sizeof(TSplashParticle);
	m_pParticlesBase = static_cast<char*>(__Mem_Allocate(size, 128, __FILE__, __LINE__));
	TSplashParticle* pParticle = reinterpret_cast<TSplashParticle*>(m_pParticlesBase);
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

void TSplashParticleSystem::Update(const float elapsedTime) // STUB: SHH 0x11184f90 // Particle update still needs the lifetime loop and removal from the active list.
{















}



void TSplashParticle::RenderParticles(TSimpleParticleMaterial* pMaterial, TRndCamera* camera) // STUB: SHH 0x11185270 // Particle render submission has a different inline material enabling and hint frame.
{
	TRndImmGeometry* pRenderable = pMaterial->m_pRenderable;
	TRndVisualHintT_Texture* pHint = new TRndVisualHintT_Texture(pMaterial->m_pTexture, 0, false);
	pRenderable->AddVisualHintToMaterial(TResource<TRndMaterial>::Null, pHint);
	pMaterial->m_pRenderable->AddToRenderList(pMaterial->m_renderList, -1);
}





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



TRndRainSplash::~TRndRainSplash() // FUNCTION: SHH 0x11185490
{
	Release();
}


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


void TRndRainSplash::OnMapLoad() // STUB: SHH 0x11185690 // Map load still needs scene attachment, material lookup and splash texture setup.
{












}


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
			s_pSplashParticles[i] = pParticle;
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



bool TRndRainSplash::ShouldWeSpawn() const // FUNCTION: SHH 0x11185b90
{
	return true;

}


void TRndRainSplash::SetTexture(TResource<TRndTexture>& texture) // FUNCTION: SHH 0x11185ba0
{
	m_texHandle = texture;
	if (m_pMaterial.IsPtrValid())
		m_pMaterial->SetTexture(0, m_texHandle);
	else
		Warning(WARNING_Programming, "Trying to set texture on rain splash without having initialised the material first");
}


float TRndRainSplash::GetRandomLifetime() const // FUNCTION: SHH 0x11185c90
{
	return TRndWeatherManager::RandInRange(m_rainSplashLifeSpanMin, m_rainSplashLifeSpanMax);
}



static inline unsigned int GetKeyFromPointer(const void* ptr)
{
	return reinterpret_cast<unsigned int>(ptr) >> 4;
}


void TRndRainSplash::AddRainSplashBiasModel(TRndModel* pModel) // FUNCTION: SHH 0x11185cc0
{
	unsigned int key = GetKeyFromPointer(pModel);
	if (!m_rainSplashBiasModels.Contains(key))
	{
		m_rainSplashBiasModels.Insert(key, pModel);
	}

}


void TRndRainSplash::RemoveRainSplashBiasModel(TRndModel* pModel) // FUNCTION: SHH 0x11185d10
{
	unsigned int key = GetKeyFromPointer(pModel);
	if (m_rainSplashBiasModels.Contains(key))
	{
		m_rainSplashBiasModels.Remove(key);
	}

}


bool TRndRainSplash::GetModelBiasedSpawnPoint(float& dx, float& dz) // STUB: SHH 0x11185d60 // Spawn sampling still needs the model geometry intersection and world-space bias calculation.
{
	return false;













































}



bool TRndRainSplash::Tick(const TMatrix4& cameraMatrix, float elapsedTime) // STUB: SHH 0x11186530 // Weather tick still needs the driving state, spawn sampling, collision and particle scheduling.
{
	return false;
































































































































}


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

// STUB: SHH 0x111874c0 ?SetPointSprite@TRndImmStreamAPI@@QAEXABUTVectorP@@ABUTColor@@M@Z // The particle draw does not yet emit point-sprite vertex submission.
// STUB: SHH 0x11187570 ?SetRenderPassHint_Particles@TRndRenderable@@QAEXXZ // The rain-splash renderable setup does not yet emit the particle render-pass hint setter.
