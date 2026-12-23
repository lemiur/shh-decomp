// RndSimpleParticle.cpp -- particle systems and material lists
#include "RenderAPI.h"
#include "RndSimpleParticle.h"
#include "StdMem_Track.h"
#include "Geometry/RndImm.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "Scene/RndCamera.hpp"
// GLOBAL: SHH 0x11dfc838
TSimpleParticleMaterial* TSimpleParticleSystem::s_pMaterialList;
// GLOBAL: SHH 0x11dfc83c
TSimpleParticleSystem* TSimpleParticleSystem::s_pSystems = 0;









TSimpleParticleMaterial::~TSimpleParticleMaterial() // FUNCTION: SHH 0x10fea0d0
{
	m_pRenderable->MarkForDeletion();

	Init(TResource<TRndMaterial>::Null, TResource<TRndTexture>::Null, 0, 0);
}


void TSimpleParticleMaterial::SetRenderable(TRndImmGeometry* pRenderable) // FUNCTION: SHH 0x10fea170
{


	m_pRenderable = pRenderable;
	if (pRenderable)
		pRenderable->SetMaterial(m_pMaterial);

}





// TSimpleParticleSystem::TSimpleParticleSystem
TSimpleParticleSystem::TSimpleParticleSystem() : m_pMaterials(0), m_vFreeHead(0), m_pParticles(0), m_pParticlesBase(0) // FUNCTION: SHH 0x10fea1b0
{

}

// TSimpleParticleSystem::~TSimpleParticleSystem
TSimpleParticleSystem::~TSimpleParticleSystem() // FUNCTION: SHH 0x10fea1f0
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
		TSimpleParticleMaterial** ppLink = &s_pMaterialList;
		TSimpleParticleMaterial* pNextMaterial = 0;
		while (pMaterial)
		{
			pNextMaterial = pMaterial->m_pNext;
			if (pMaterial == m_pMaterials)
			{
				*ppLink = pNextMaterial;
				delete m_pMaterials;
				break;
			}
			ppLink = &pMaterial->m_pNext;
			pMaterial = pNextMaterial;
		}
		m_pMaterials = pNextInSystem;
	}
	Mem_Free(m_pParticlesBase);
	m_pParticlesBase = 0;
	m_pParticles = 0;
	m_vFreeHead = 0;

















}

TSimpleParticleMaterial* TSimpleParticleSystem::RegisterMaterial(TResource<TRndMaterial>& pMaterial, TRndImmGeometry* pGeometry, unsigned int renderList) // FUNCTION: SHH 0x10fea330
{
	TSimpleParticleMaterial* pMat = s_pMaterialList;
	TSimpleParticleMaterial** ppLink = &s_pMaterialList;
	TSimpleParticleMaterial* pNext = 0;
	while (pMat)
	{
		pNext = pMat->m_pNext;
		if (pMat->m_pMaterial == pMaterial)
			break;
		ppLink = &pMat->m_pNext;
		pMat = pNext;
	}
	pMat = new TSimpleParticleMaterial(pMaterial, pMaterial->GetTexture(0), pGeometry, renderList, this);
	pMat->m_pNext = pNext;
	if (pGeometry)
		pGeometry->SetMaterial(pMaterial);
	*ppLink = pMat;
	return pMat;
}















// TSimpleParticleSystem::ShutDown
void TSimpleParticleSystem::ShutDown() // FUNCTION: SHH 0x10fea450
{
	TSimpleParticleSystem* pSimpleSystem = s_pSystems;
	while (pSimpleSystem)
	{
		TSimpleParticleSystem* pNextSystem = pSimpleSystem->m_pNext;
		delete pSimpleSystem;
		pSimpleSystem = pNextSystem;
	}
	TSimpleParticleMaterial* pMaterial = s_pMaterialList;
	while (pMaterial)
	{
		TSimpleParticleMaterial* pNextMaterial = pMaterial->m_pNext;
		delete pMaterial;
		pMaterial = pNextMaterial;
	}
	s_pMaterialList = 0;
}

TSimpleParticle* TSimpleParticleMaterial::SpawnNewParticle() // FUNCTION: SHH 0x10fea520
{
	TSimpleParticle* pParticle = m_pSystem->m_vFreeHead;

	if (!pParticle)
		return 0;

	m_pSystem->m_vFreeHead = pParticle->m_vNext;

	pParticle->m_vNext = 0;

	*m_ppUsedHead = pParticle;
	m_ppUsedHead = &pParticle->m_vNext;

	++m_vParticlesUsed;

	return pParticle;
}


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


void TSimpleParticleSystem::RenderParticles(TRndCamera* camera) // FUNCTION: SHH 0x10fea610
{
	if (!camera)
		return;
	TSimpleParticleMaterial* pMaterial = s_pMaterialList;
	TMatrix4 cameraMatrix(camera->GetMatrix());
	while (pMaterial)
	{
		if (pMaterial->m_bEnabled && pMaterial->m_vParticlesUsed)
			pMaterial->RenderFunc(pMaterial, camera);
		pMaterial = pMaterial->m_pNext;
	}
}

















void TPointSpriteParticle::RenderParticles(TSimpleParticleMaterial* pMaterial, TRndCamera* camera) // FUNCTION: SHH 0x10fea680
{
	pMaterial->m_pRenderable->VisualHint_Texture(pMaterial->m_pTexture, TResource<TRndMaterial>::Null, 0, false);
	pMaterial->m_pRenderable->AddToRenderList(pMaterial->m_renderList, -1);
}




void TVelocitySpriteParticle::RenderParticles(TSimpleParticleMaterial* pMaterial, TRndCamera* camera) // FUNCTION: SHH 0x10fea740
{
	pMaterial->m_pRenderable->VisualHint_Texture(pMaterial->m_pTexture, TResource<TRndMaterial>::Null, 0, false);
	pMaterial->m_pRenderable->AddToRenderList(pMaterial->m_renderList, -1);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10fea9d0 ??_GTSimpleParticleSystem@@UAEPAXI@Z

