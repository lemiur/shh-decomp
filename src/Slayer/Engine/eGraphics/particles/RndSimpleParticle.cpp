// RndSimpleParticle.cpp -- particle systems and material lists

#include "RndSimpleParticle.h"
#include "StdMem_Track.h"

// GLOBAL: SHH 0x11dfc838
TSimpleParticleMaterial* TSimpleParticleSystem::s_pMaterialList;
// GLOBAL: SHH 0x11dfc83c
TSimpleParticleSystem* TSimpleParticleSystem::s_pSystems;











// STUB: SHH 0x10fea0d0 // TSimpleParticleMaterial::~TSimpleParticleMaterial() // The immediate geometry cleanup requires the typed renderer hierarchy.







// STUB: SHH 0x10fea170 // void TSimpleParticleMaterial::SetRenderable(TRndImmGeometry* pRenderable) // The immediate geometry material setter and its layout are unresolved.













// TSimpleParticleSystem::TSimpleParticleSystem
TSimpleParticleSystem::TSimpleParticleSystem() : m_pMaterials(0), m_vFreeHead(0), m_pParticles(0), m_pParticlesBase(0) // FUNCTION: SHH 0x10fea1b0
{

}

// TSimpleParticleSystem::~TSimpleParticleSystem
TSimpleParticleSystem::~TSimpleParticleSystem() // STUB: SHH 0x10fea1f0 // The unlink and delete paths use different scopes.
{
	TSimpleParticleSystem* pSystem = s_pSystems;
	TSimpleParticleSystem** ppSystem = &s_pSystems;
	while (pSystem)
	{
		TSimpleParticleSystem* pNextSystem = pSystem->m_pNext;
		if (pSystem == this)
		{
			*ppSystem = pNextSystem;
			break;
		}
		ppSystem = &pSystem->m_pNext;
		pSystem = pNextSystem;
	}
	while (m_pMaterials)
	{
		TSimpleParticleMaterial* pNextInSystem = m_pMaterials->m_pNextInSystem;
		TSimpleParticleMaterial* pMaterial = s_pMaterialList;
		TSimpleParticleMaterial** ppMaterial = &s_pMaterialList;
		TSimpleParticleMaterial* pNext = 0;
		while (pMaterial)
		{
			pNext = pMaterial->m_pNext;
			if (pMaterial == m_pMaterials)
			{
				*ppMaterial = pNext;
				delete m_pMaterials;
				break;
			}
			ppMaterial = &pMaterial->m_pNext;
			pMaterial = pNext;
		}
		m_pMaterials = pNextInSystem;
	}
	Mem_Free(m_pParticlesBase);
	m_pParticlesBase = 0;



















}


// STUB: SHH 0x10fea330 // TSimpleParticleMaterial* TSimpleParticleSystem::RegisterMaterial(TResource<TRndMaterial>& pMaterial, TRndImmGeometry* pGeometry, unsigned int renderList) // The immediate geometry constructor and resource helpers are unresolved.

































// TSimpleParticleSystem::ShutDown
void TSimpleParticleSystem::ShutDown() // STUB: SHH 0x10fea450 // The system successor and material pointer occupy different slots.
{
	for (TSimpleParticleSystem* pSystem = s_pSystems; pSystem;)
	{
		TSimpleParticleSystem* pNextSystem = pSystem->m_pNext;
		delete pSystem;
		pSystem = pNextSystem;
	}
	for (TSimpleParticleMaterial* pParticleMaterial = s_pMaterialList; pParticleMaterial;)
	{
		TSimpleParticleMaterial* pNextMaterial = pParticleMaterial->m_pNext;
		delete pParticleMaterial;
		pParticleMaterial = pNextMaterial;
	}
	s_pMaterialList = 0;
}


// STUB: SHH 0x10fea520 // TSimpleParticle* TSimpleParticleMaterial::SpawnNewParticle() // The particle record layout and next link are unresolved.




















// TSimpleParticleSystem::GetNumParticlesUsed
int TSimpleParticleSystem::GetNumParticlesUsed() // FUNCTION: SHH 0x10fea590
{
	if (m_pMaterials)

		return m_pMaterials->m_vParticlesUsed;

	return 0;
}
// TSimpleParticleSystem::UpdateParticles
void TSimpleParticleSystem::UpdateParticles(const float elapsedTime) // FUNCTION: SHH 0x10fea5c0
{
	if (elapsedTime < 0.00001f)
		return;
	TSimpleParticleSystem* pSystem = s_pSystems;
	while (pSystem)
	{
		pSystem->Update(elapsedTime);
		pSystem = pSystem->m_pNext;
	}




}


// STUB: SHH 0x10fea610 // void TSimpleParticleSystem::RenderParticles(TRndCamera* camera) // The camera matrix and particle render callback state are unresolved.





























// STUB: SHH 0x10fea680 // void TPointSpriteParticle::RenderParticles(TSimpleParticleMaterial* pMaterial, TRndCamera* camera) // The point sprite visual hint and immediate submission path are unresolved.








// STUB: SHH 0x10fea740 // void TVelocitySpriteParticle::RenderParticles(TSimpleParticleMaterial* pMaterial, TRndCamera* camera) // The velocity sprite layout and immediate submission path are unresolved.






// Compiler-generated in this object:
// FUNCTION: SHH 0x10fea9d0 ??_GTSimpleParticleSystem@@UAEPAXI@Z

