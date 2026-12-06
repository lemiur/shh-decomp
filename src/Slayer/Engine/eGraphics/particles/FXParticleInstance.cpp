#include "FXParticleInstance.h"
#include "RndParticle.h"
#include "../Geometry/RndParticleGeom.h"
#include "StdMem_Track.h"
#include "StdDynArray.hpp"
enum { FXPARTICLE_FIRST_TICK = 1 }; // Inferred name for the flag set by Reset and ResetAge.

// GLOBAL: SHH 0x11dfcfb0
static TParticlePageManager gParticlePageManager;
bool TFXParticleInstance::sm_processAttributeUsingLUTTime;

inline void TParticlePageManager::Shutdown()
{
	delete[] m_pageList;
	m_pageList = 0;
	m_freePageList = 0;
	m_numPages = 0;
}

#include "FXParticleEmitterChunk.h"
#include "FXParticleEmitterMesh.h"
#include "FXParticleEmitterTrivialMesh.h"
#include "FXMeshInstance.h"
#include "FXMeshTemplate.h"
#include "FXParticleCollisionSim.h"
#include "RndParticleInterface.h"
#include "FXModulatorManager.h"
float LENGTH_RECIPROCAL(const TVector& vec) // FUNCTION: SHH 0x10ffe4e0
{
	return 1.0f / (static_cast<float>(sqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z)) + 0.0001f);
}



















inline void TParticlePageManager::Init(int numPages) // FUNCTION: SHH 0x110090a0
{
	m_numPages = numPages;
	m_pageList = new TParticlePage[m_numPages];
	m_freePageList = m_pageList;

	for (int i = 0; i < m_numPages; ++i)
		m_pageList[i].m_pNext = &m_pageList[i + 1];

	m_pageList[m_numPages - 1].m_pNext = 0;


}


























inline void TParticlePageManager::FreePage(TParticlePage* pPage) // FUNCTION: SHH 0x11009480
{
	TParticlePage* pNext = pPage->m_pNext;
	TParticlePage** ppThis = pPage->m_ppThis;
	*ppThis = pNext;
	if (pNext)
		pNext->m_ppThis = ppThis;

	pPage->Clear();

	pPage->m_pNext = m_freePageList;
	m_freePageList = pPage;




}


















TParticle* TParticlePageManager::AddParticle(TParticlePage** ppPage) // FUNCTION: SHH 0x11009780
{
	TParticlePage* pPage = *ppPage;
	TParticle* pParticle = 0;
	while (pPage)
	{
		int nActive = pPage->m_numActive;
		if (nActive < TParticlePage::PARTICLES_PER_PAGE)
		{
			pParticle = &pPage->m_particles[nActive];
			++pPage->m_numActive;
			break;
		}
		ppPage = &pPage->m_pNext;
		pPage = pPage->m_pNext;
	}

	if (!pParticle && m_freePageList)
	{
		*ppPage = m_freePageList;
		pParticle = m_freePageList->m_particles;
		TParticlePage* pNext = m_freePageList->m_pNext;
		m_freePageList->m_ppThis = ppPage;
		m_freePageList->m_pNext = 0;
		m_freePageList->m_numActive = 1;
		m_freePageList = pNext;
	}
	return pParticle;
















}
















void TParticlePageManager::DeleteParticle(TParticlePage* pPage, TParticle* pParticle) // FUNCTION: SHH 0x1100a700
{
	ASSERTMSG(pPage && pParticle, "Eh?");

	TParticle* pParticleList = pPage->m_particles;
	int nActive = pPage->m_numActive - 1;
	TParticle* pLastParticle = &pParticleList[nActive];

	ASSERTMSG(pParticle >= pParticleList && pParticle <= pLastParticle, "Particle is not a member of this page!");

	if (pParticle != pLastParticle)
		*pParticle = *pLastParticle;
	pPage->m_numActive = nActive;
	if (nActive == 0)
		FreePage(pPage);
}


















void InitializeParticles(int numberOfParticles) // FUNCTION: SHH 0x10ffe560
{
	int numPages = numberOfParticles / TParticlePage::PARTICLES_PER_PAGE;
	if (numPages * TParticlePage::PARTICLES_PER_PAGE < numberOfParticles)
	{
		++numPages;
		numberOfParticles = numPages * TParticlePage::PARTICLES_PER_PAGE;
	}
	gParticlePageManager.Init(numPages);
}


void ShutdownParticles() // FUNCTION: SHH 0x10ffe5b0
{
	gParticlePageManager.Shutdown();
}

int GetNumberOfActiveParticles() // FUNCTION: SHH 0x10ffe5f0
{
	int count = 0;
	for (int i = 0; i < gParticlePageManager.m_numPages; ++i)
		count += gParticlePageManager.m_pageList[i].m_numActive;
	return count;

}

int GetNumberOfActivePages() // FUNCTION: SHH 0x10ffe640
{
	int count = 0;
	for (int i = 0; i < gParticlePageManager.m_numPages; ++i)
		if (gParticlePageManager.m_pageList[i].m_numActive > 0)
			++count;
	return count;

}

int GetTotalNumberOfPages() // FUNCTION: SHH 0x10ffe6a0
{
	return gParticlePageManager.m_numPages;
}

int GetTotalNumberOfParticles() // FUNCTION: SHH 0x10ffe6b0
{
	return gParticlePageManager.m_numPages * TParticlePage::PARTICLES_PER_PAGE;
}

TParticleSimulationVars::TParticleSimulationVars() // FUNCTION: SHH 0x10ffe6c0
{
	m_nCollisionFrequency = 1;
	m_nCollisionCounter = 0;
}









TFXParticleInstance::TFXParticleInstance() // FUNCTION: SHH 0x10ffe6f0
	: m_systemCenter(0.0f, 0.0f, 0.0f), m_systemRadius(0.0f),
	  m_liveUntilUntriggerCountdown(0.0f), m_liveUntilUntriggerFakeAge(0.0f),
	  m_livingAfterUntriggter(false)
{
	m_nBoneIndex = -1;
	m_nTickIter = 1;
	m_pEmitter = 0;
	m_nLivingParticleCount = 0;
	m_nRenderedParticleCount = 0;
	m_pPageList = 0;
	m_pNormalPageList = 0;
	m_pParticleGeom = 0;
	DefaultInstance();
}






TFXParticleInstance::TFXParticleInstance(TResource<TFXTemplate>& pTemplate) // FUNCTION: SHH 0x10ffe860
	: m_systemCenter(0.0f, 0.0f, 0.0f), m_systemRadius(0.0f),
	  m_liveUntilUntriggerCountdown(0.0f), m_liveUntilUntriggerFakeAge(0.0f),
	  m_livingAfterUntriggter(false)
{
	m_nBoneIndex = -1;
	m_nTickIter = 1;
	m_pEmitter = 0;
	m_pPageList = 0;
	m_pNormalPageList = 0;
	m_pParticleGeom = 0;
	DefaultInstance();
	TFXParticleInstance::Init(pTemplate);
}


TFXParticleInstance::~TFXParticleInstance() // FUNCTION: SHH 0x10ffe9d0
{
	FreeParticles();
	m_Age = 0.0f;
	Cleanup();
}

void TFXParticleInstance::DefaultInstance() // FUNCTION: SHH 0x10ffea40 // The initialization sequence is present. The packed color setter and matrix temporary still differ.
{
	FreeParticles();
	m_fScale = 1.0f;
	m_ptmOffset = 0;
	m_pParticleGeom = 0;
	m_EmissionRemainder = 0.0f;
	m_colorMod.Data() = 0xffffffff;
	Reset(TMatrix4(false));
	m_maxNumberOfParticlesAllowed = 0;





}

void TFXParticleInstance::FreeParticles() // FUNCTION: SHH 0x10ffead0
{
	gParticlePageManager.ClearList(&m_pPageList);
	m_nLivingParticleCount = 0;
	m_nRenderedParticleCount = 0;

	gParticlePageManager.ClearList(&m_pNormalPageList);
	m_nNormalLiving = 0;
	m_maxNumberOfParticlesAllowed = 0;

	CleanUpParticleGeom();



}

TRGB TFXParticleInstance::CalcColor(float fColorPosition) // STUB: SHH 0x110098a0 // 607/607 bytes; local variable names need VC8 /Od stack-slot order.
{
	TRGB finalColor;
	TResource<TFXParticleTemplate>& pParticleTemplate = reinterpret_cast<TResource<TFXParticleTemplate>&>(GetTemplate());
	TFXParticleCreationParams* pCreateParams = &pParticleTemplate->m_CreationParams;
	int nColorTableCount = pCreateParams->m_ColorTableCount;
	float fPos = fColorPosition * static_cast<float>(nColorTableCount - 1);
	int tColorIndex = static_cast<int>(fPos);
	float fBlend = fPos - static_cast<float>(tColorIndex);
	int nNextIndex = tColorIndex + 1;

	if (nNextIndex >= pCreateParams->m_ColorTableCount || fBlend < 0.01f)
	{
		return TRGB(
			static_cast<float>(pCreateParams->m_ColorTable[tColorIndex].r),
			static_cast<float>(pCreateParams->m_ColorTable[tColorIndex].g),
			static_cast<float>(pCreateParams->m_ColorTable[tColorIndex].b));
	}

	float fInvBlend = 1.0f - fBlend;
	finalColor.r = pCreateParams->m_ColorTable[tColorIndex].r * fInvBlend + pCreateParams->m_ColorTable[nNextIndex].r * fBlend;
	finalColor.g = pCreateParams->m_ColorTable[tColorIndex].g * fInvBlend + pCreateParams->m_ColorTable[nNextIndex].g * fBlend;
	finalColor.b = pCreateParams->m_ColorTable[tColorIndex].b * fInvBlend + pCreateParams->m_ColorTable[nNextIndex].b * fBlend;
	return finalColor;

























}

void TFXParticleInstance::ChangeState(unsigned char aState, float fTimeToChange) // FUNCTION: SHH 0x10ffebd0
{
	unsigned char oldState = GetState();
	TResource<TFXParticleTemplate>& pParticleTemplate = reinterpret_cast<TResource<TFXParticleTemplate>&>(GetTemplate());

	if (aState == FXDEACTIVATE && pParticleTemplate.IsPtrValid() && !m_livingAfterUntriggter)
	{
		if (pParticleTemplate->m_Emitter.GetLiveUntilUntrigger() == 0)
		{
			m_liveUntilUntriggerCountdown = 0.0f;
			m_livingAfterUntriggter = false;
			m_liveUntilUntriggerFakeAge = 0.0f;
		}
		else
		{
			m_liveUntilUntriggerCountdown = pParticleTemplate->m_CreationParams.m_ParticleLifespan.GetMaximum();
			m_livingAfterUntriggter = true;
			if (pParticleTemplate->m_Emitter.GetLiveUntilUntrigger() != 2)
			{
				m_liveUntilUntriggerFakeAge = m_liveUntilUntriggerCountdown;
			}
			else
			{
				m_liveUntilUntriggerFakeAge = 0.0f;
			}
			fTimeToChange = static_cast<float>(m_liveUntilUntriggerCountdown * 200.0);
		}
	}

	TFXInstance::ChangeState(aState, fTimeToChange);

	if (aState == FXACTIVATE)
	{
		m_liveUntilUntriggerCountdown = 0.0f;
		m_livingAfterUntriggter = false;
		m_liveUntilUntriggerFakeAge = 0.0f;

		if (pParticleTemplate.IsPtrValid())
		{
			if (pParticleTemplate->m_Emitter.GetEmitCap() > 0)
			{
				m_TotalParticlesCreated = 0;
			}
			if (aState != oldState)
			{
				m_fTimeSinceLastCreate = 0.0f;
				m_miscFlags |= FXPARTICLE_FIRST_TICK;
			}
			m_nTickIter = static_cast<short>(pParticleTemplate->m_CommonParams.m_PrecalcTicks + 1);
		}
	}




















}

bool TFXParticleInstance::Init(TResource<TFXTemplate>& pTemplate) // FUNCTION: SHH 0x10ffee20
{
	return SetTemplate(pTemplate);
}

void TFXParticleInstance::ResetEmitter(bool bIsReplacingTemplate) // FUNCTION: SHH 0x10ffee40 // The reset and geometry-emitter reattachment are present. The inline resource access reserves a different frame.
{
	if (m_pEmitter && m_pEmitter->GetClassType() != tecGeometry)
	{
		delete m_pEmitter;
		m_pEmitter = 0;
	}

	if (!bIsReplacingTemplate && GetTemplate().IsPtrValid())
	{
		TResource<TFXParticleTemplate>& pParticleTemplate = reinterpret_cast<TResource<TFXParticleTemplate>&>(GetTemplate());
		m_pEmitter = &pParticleTemplate->m_Emitter;
	}



}

void TFXParticleInstance::SetMesh() // FUNCTION: SHH 0x10ffef10
{
	ResetEmitter(true);
	m_pEmitter = new TFXParticleEmitterMesh;

	if (m_pEmitter)
	{
		TResource<TFXParticleTemplate>& pParticleTemplate = reinterpret_cast<TResource<TFXParticleTemplate>&>(GetTemplate());
		TFXParticleEmitter* pEmitter = m_pEmitter;
		pEmitter->Copy(&pParticleTemplate->m_Emitter);
	}
}
void TFXParticleInstance::SetMesh(TFXMeshInstance* pFXMeshInstance) // FUNCTION: SHH 0x10ffefe0
{
	ASSERTMSG(pFXMeshInstance, TString("TFXParticleInstance::SetMesh() was passed an invalid TFXMeshInstance pointer! - DAM"));



	if (m_pEmitter && m_pEmitter->GetClassType() != tecGeometry)
	{
		delete m_pEmitter;
		m_pEmitter = 0;
	}

	TResource<TFXMeshTemplate> pMeshTemplate = pFXMeshInstance->GetTemplate().GetResourceBase();
	if (pMeshTemplate.IsPtrValid())
	{
		if (pMeshTemplate->m_pModelTemplate.IsPtrValid())
		{
			m_pEmitter = new TFXParticleEmitterTrivialMesh(pFXMeshInstance);


			ASSERTMSG(m_pEmitter, TString("TFXParticleInstance::SetMesh() - Error creating TParticleTrivialMeshEmitter! - DAM"));
		}

		UpdateEmitter(reinterpret_cast<TResource<TFXParticleTemplate>&>(GetTemplate()));
	}
}

void TFXParticleInstance::Attach_Chunks(TArray<TMatrix4 *>* pdEmissionArray) // FUNCTION: SHH 0x10fff2a0
{
	if (m_pEmitter && m_pEmitter->GetClassType() != tecGeometry)
	{
		delete m_pEmitter;
		m_pEmitter = 0;
	}
	m_pEmitter = new TFXParticleEmitterChunk(pdEmissionArray);
	UpdateEmitter(reinterpret_cast<TResource<TFXParticleTemplate>&>(GetTemplate()));




}

void TFXParticleInstance::SetBone(short nBoneIndex) // FUNCTION: SHH 0x10fff3a0
{
	m_nBoneIndex = nBoneIndex;
}

void TFXParticleInstance::Reset(const TMatrix4& ptmParent) // FUNCTION: SHH 0x10fff3c0
{
	TFXInstance::Reset(ptmParent);
	FreeParticles();
	ResetEmitter(true);
	m_Age = 0.0f;
	m_TotalParticlesCreated = 0;
	m_nLivingParticleCount = 0;
	m_EmissionRemainder = 0.0f;
	m_miscFlags = 0;
	m_miscFlags |= FXPARTICLE_FIRST_TICK;
	m_nNormalLiving = 0;
	m_nRenderedParticleCount = 0;




}

void TFXParticleInstance::ResetAge() // FUNCTION: SHH 0x10fff470
{
	m_Age = 0.0f;
	m_EmissionRemainder = 0.0f;
	m_miscFlags |= FXPARTICLE_FIRST_TICK;
}

TParticleRenderAttributes* TFXParticleInstance::GetRenderAttribs(EParticleList aList) // FUNCTION: SHH 0x10fff4c0
{
	ASSERT(GetTemplate().IsPtrValid());

	TResource<TFXParticleTemplate>& pParticleTemplate = reinterpret_cast<TResource<TFXParticleTemplate>&>(GetTemplate());

	sm_RenderAttribs.m_BlendMode = pParticleTemplate->m_ParticleParams.m_BlendMode;
	sm_RenderAttribs.m_AlignMode = pParticleTemplate->m_CommonParams.m_OrientMode;
	sm_RenderAttribs.m_TextureHandle = pParticleTemplate->GetTexture();
	sm_RenderAttribs.m_pNormalMap = pParticleTemplate->GetNormalMap();
	sm_RenderAttribs.m_pHeightMap = pParticleTemplate->GetHeightMap();
	sm_RenderAttribs.m_pParticleGeom = GetParticleGeom();

	sm_RenderAttribs.m_diffuseTint = pParticleTemplate->m_ParticleParams.m_diffuseTint;
	sm_RenderAttribs.m_specularTint = pParticleTemplate->m_ParticleParams.m_specularTint;
	sm_RenderAttribs.m_specularPower = pParticleTemplate->m_ParticleParams.m_specularPower;
	sm_RenderAttribs.m_refractionScale = pParticleTemplate->m_ParticleParams.m_refractionScale;

	switch (aList)
	{
	case EPL_Main:
		sm_RenderAttribs.m_ParticleCount = m_nLivingParticleCount;
		break;
	case EPL_Normal:
		sm_RenderAttribs.m_ParticleCount = m_nNormalLiving;
		break;
	}

	sm_RenderAttribs.m_SpinCenter = pParticleTemplate->m_ParticleParams.m_SpinOffset * -1.0f;
	sm_RenderAttribs.m_nTexFrameCount = static_cast<int>(pParticleTemplate->m_ParticleParams.m_TextureFrame.GetMaximum());
	sm_RenderAttribs.m_nTexFrameCountAcross = static_cast<unsigned char>(pParticleTemplate->m_TextureFrameWidth);
	sm_RenderAttribs.m_nTexFrameCountDown = static_cast<unsigned char>(pParticleTemplate->m_TextureFrameHeight);

	sm_RenderAttribs.m_renderFlags = 0;
	if (pParticleTemplate->m_ParticleParams.m_Flags & 0x10)
		sm_RenderAttribs.m_renderFlags |= 0x2;
	if (pParticleTemplate->m_ParticleParams.m_Flags & 0x4)
		sm_RenderAttribs.m_renderFlags |= 0x1;
	if (pParticleTemplate->m_ParticleParams.m_Flags & 0x2000)
		sm_RenderAttribs.m_renderFlags |= 0x20;
	if (pParticleTemplate->m_ParticleParams.m_Flags & 0x4000)
		sm_RenderAttribs.m_renderFlags |= 0x40;
	if (pParticleTemplate->m_ParticleParams.m_Flags & 0x8000)
		sm_RenderAttribs.m_renderFlags |= 0x80;

	return &sm_RenderAttribs;
}

void TFXParticleInstance::UpdateEmitter(TResource<TFXParticleTemplate> pParticleTemplate) // FUNCTION: SHH 0x10fff800 // Emitter selection and copy are present. The enum switch and resource spills still differ.
{
	if (!pParticleTemplate.IsPtrValid())
	{
		m_pEmitter = 0;
		return;
	}

	if (!m_pEmitter)
		m_pEmitter = &pParticleTemplate->m_Emitter;
	else
	{
		switch (m_pEmitter->GetClassType())
		{
		case tecGeometry:
			m_pEmitter = &pParticleTemplate->m_Emitter;
			break;
		case tecMesh:
		case tecChunks:
			m_pEmitter->Copy(&pParticleTemplate->m_Emitter);
			break;
		}
	}



}

bool TFXParticleInstance::SetTemplate(TResource<TFXTemplate>& pTemplate) // FUNCTION: SHH 0x10fff8d0
{
	ASSERTMSG(pTemplate.IsPtrValid(), TString("TFXParticleInstance::SetTemplate() passed in INVALID template ptr! -DAM"));
	ASSERTMSG(pTemplate->GetType() == FXPARTICLE, TString("TFXParticleInstance::SetTemplate() passed in '%s' template ptr!", TParticleSynthInterface::GetTypeName(pTemplate->GetType())));

	bool bResult = TFXInstance::SetTemplate(pTemplate); // original quirk: return value unused, function returns true
	TResource<TFXParticleTemplate>& pParticleTemplate = reinterpret_cast<TResource<TFXParticleTemplate>&>(GetTemplate());

	UpdateEmitter(pParticleTemplate);
	m_CommonParams = pParticleTemplate->m_CommonParams;

	TFXParticleSim* pCurSim = pParticleTemplate->m_Simulation;
	if (pParticleTemplate->m_ParticleParams.m_TextureFrame.GetMaximum() == 1.0)
	{
		pParticleTemplate->m_ParticleParams.m_Flags |= 0x40;
	}

	while (pCurSim)
	{
		if (pCurSim->GetClassID() == 0)
		{
			m_aSimVars.m_nCollisionCounter = 0;
			m_aSimVars.m_nCollisionFrequency = static_cast<TFXParticleCollisionSim*>(pCurSim)->m_nSampleRate;
		}
		pCurSim = pCurSim->Next();
	}

	return true;





}

int TFXParticleInstance::CreateParticles(float aElapsedTime, const TMatrix4& tmParent) // STUB: SHH 0x10fffbf0 // The spawn path still needs the particle template, emitter and simulation integration.
{
















































































































































































































































































































































	return 0;

}

int TFXParticleInstance::Process_ModBehavior_None(TParticlePage* pParticleList, float* ageList) // FUNCTION: SHH 0x11009d90
{
	TParticle* pParticle = pParticleList->m_particles;
	int particleCount = pParticleList->m_numActive;
	int i;
	for (i = 0; i < particleCount; ++pParticle, ++i)
	{
		if (sm_processAttributeUsingLUTTime)
			ageList[i] = m_liveUntilUntriggerFakeAge * pParticle->wsLifetimeRcp;
		else
			ageList[i] = pParticle->wsAge * pParticle->wsLifetimeRcp;
	}
	return i;






}

int TFXParticleInstance::Process_ModBehavior_Continue(TParticlePage* pParticleList, float recipPeriod, float* ageList) // FUNCTION: SHH 0x11009e60
{
	TParticle* pParticle = pParticleList->m_particles;
	int particleCount = pParticleList->m_numActive;
	int i;
	for (i = 0; i < particleCount; ++pParticle, ++i)
	{
		float age = pParticle->wsAge * recipPeriod;
		if (sm_processAttributeUsingLUTTime)
			age = m_liveUntilUntriggerFakeAge * recipPeriod;
		if (age >= 1.0f)
			age = 1.0f;
		ageList[i] = age;
	}
	return i;








}

int TFXParticleInstance::Process_ModBehavior_Loop(TParticlePage* pParticleList, float recipPeriod, float* ageList) // FUNCTION: SHH 0x11009f50
{
	TParticle* pParticle = pParticleList->m_particles;
	int particleCount = pParticleList->m_numActive;
	int i;
	for (i = 0; i < particleCount; ++pParticle, ++i)
	{
		float age = pParticle->wsAge * recipPeriod;
		if (sm_processAttributeUsingLUTTime)
			age = m_liveUntilUntriggerFakeAge * recipPeriod;
		age -= static_cast<int>(age);
		ageList[i] = age;
	}
	return i;





}

int TFXParticleInstance::Process_ModBehavior_PingPong(TParticlePage* pParticleList, float recipPeriod, float* ageList) // FUNCTION: SHH 0x1100a040
{
	TParticle* pParticle = pParticleList->m_particles;
	int particleCount = pParticleList->m_numActive;
	int i;
	for (i = 0; i < particleCount; ++pParticle, ++i)
	{
		float age = pParticle->wsAge * recipPeriod;
		if (sm_processAttributeUsingLUTTime)
			age = m_liveUntilUntriggerFakeAge * recipPeriod;
		int nTrunced = static_cast<int>(age);
		age -= nTrunced;
		if (nTrunced & 1)
			age = 1.0f - age;
		ageList[i] = age;
	}
	return i;








}

void Process_ModMode_Add(TParticlePage* pParticleList, float* valueList, float* resultList, bool first) // FUNCTION: SHH 0x1100a160
{
	TParticle* pParticle = pParticleList->m_particles;
	int particleCount = pParticleList->m_numActive;
	if (first)
	{
		for (int i = 0; i < particleCount; ++pParticle, ++i)
			resultList[i] = valueList[i] + 1.0f;
	}
	else
	{
		for (int i = 0; i < particleCount; ++pParticle, ++i)
			resultList[i] += valueList[i];
	}





}

void Process_ModMode_Mult(TParticlePage* pParticleList, float* valueList, float* resultList, bool first) // FUNCTION: SHH 0x1100a250
{
	TParticle* pParticle = pParticleList->m_particles;
	int particleCount = pParticleList->m_numActive;
	if (first)
	{
		for (int i = 0; i < particleCount; ++pParticle, ++i)
			resultList[i] = valueList[i];
	}
	else
	{
		for (int i = 0; i < particleCount; ++pParticle, ++i)
			resultList[i] *= valueList[i];
	}





}

void Process_ModMode_Sub(TParticlePage* pParticleList, float* valueList, float* resultList, bool first) // FUNCTION: SHH 0x1100a330
{
	TParticle* pParticle = pParticleList->m_particles;
	int particleCount = pParticleList->m_numActive;
	if (first)
	{
		for (int i = 0; i < particleCount; ++pParticle, ++i)
			resultList[i] = 1.0f - valueList[i];
	}
	else
	{
		for (int i = 0; i < particleCount; ++pParticle, ++i)
			resultList[i] -= valueList[i];
	}





}



void TFXParticleInstance::ProcessAttribute(TParticlePage* pParticleList, TFXModAttribute* pModAttr, float* resultList, float* tempList) // STUB: SHH 0x11001a20 // 927/927 bytes; retail frame is 0x10c vs 0xa8 (0x64 bytes unrecovered local space).
{
	int modMapCount = pModAttr->ModMapCount();
	int activeCount = 0;
	float fMin = pModAttr->GetMinimum();
	float fMax = pModAttr->GetMaximum();
	float fRange = fMax - fMin;
	if ((fRange < 0.0f ? -fRange : fRange) < 0.01f)
		modMapCount = 0;

	int behavior[3];
	TModulator* pMod[3];
	const TFXModMapper* pMap[3];
	float modRecipPeriod[3];
	int blendMode[3];

	for (int i = 0; i < modMapCount; ++i)
	{
		pMap[activeCount] = pModAttr->GetModMapper(i);
		pMod[activeCount] = TFXModulatorManager::GetModulatorByIndex(pMap[activeCount]->m_bModIndex);
		blendMode[activeCount] = pMap[activeCount]->m_bBlendMode & 7;
		if (blendMode[activeCount] != 0)
		{
			int nTimeMS = pMap[activeCount]->m_aBehavior.GetTimeMS();
			if (nTimeMS > 0)
			{
				modRecipPeriod[activeCount] = 100.0f / static_cast<float>(nTimeMS);
				behavior[activeCount] = pMap[activeCount]->m_aBehavior.GetEnabled();
			}
			else
			{
				behavior[activeCount] = -1;
			}
			++activeCount;
		}
	}

	if (activeCount == 0)
	{
		TParticle* pParticle = pParticleList->m_particles;
		int particleCount = pParticleList->m_numActive;
		for (int i = 0; i < particleCount; ++pParticle, ++i)
			resultList[i] = fMax;
		return;
	}

	int numParticles;
	for (int i = 0; i < activeCount; ++i)
	{
		switch (behavior[i])
		{
		case 0:
			numParticles = Process_ModBehavior_Continue(pParticleList, modRecipPeriod[i], tempList);
			break;
		case 0x2000:
			numParticles = Process_ModBehavior_Loop(pParticleList, modRecipPeriod[i], tempList);
			break;
		case 0x4000:
			numParticles = Process_ModBehavior_PingPong(pParticleList, modRecipPeriod[i], tempList);
			break;
		default:
			numParticles = Process_ModBehavior_None(pParticleList, tempList);
			break;
		}

		pMod[i]->GetValueList(numParticles, tempList);

		switch (blendMode[i])
		{
		case 1:
			Process_ModMode_Add(pParticleList, tempList, resultList, i == 0);
			break;
		case 2:
			Process_ModMode_Mult(pParticleList, tempList, resultList, i == 0);
			break;
		case 4:
			Process_ModMode_Sub(pParticleList, tempList, resultList, i == 0);
			break;
		}
	}

	for (int i = 0; i < numParticles; ++i)
		resultList[i] = fRange * resultList[i] + fMin;




























}

bool TFXParticleInstance::TestParticle(TParticle& particleTest, TParticle* pOtherParticle, TFXParticleTemplate* pTemplate, float aElapsedTime, const TVector& vMovementDiff, const TVector& vMovementNorm) // STUB: SHH 0x11001dc0 // The collision, bounce and secondary-particle paths remain open.
{
































































































































































































































	return false;

}

void TFXParticleInstance::PostRenderPages() // FUNCTION: SHH 0x110031f0
{


}

void TFXParticleInstance::RenderPages(TRndCamera* pCamera, TParticlePage* pPages, int maxParticles) // STUB: SHH 0x11003200 // Page drawing still needs the packed particle vertex and camera-facing geometry paths.
{














































































































}



void TFXParticleInstance::UpdateParticles(float aElapsedTime, EParticleList aList, const TVector& vMovementDiff, const TVector& vMovementNorm) // STUB: SHH 0x11003b70 // The simulation update and retirement path remains open.
{










































































































































































































































































































































































































































































}

bool TFXParticleInstance::IsFinished() const // FUNCTION: SHH 0x11005d20
{
	return TFXInstance::IsFinished() && (m_nLivingParticleCount + m_nNormalLiving == 0);
}

void TFXParticleInstance::Finish(float fTimeToFinish) // FUNCTION: SHH 0x11005d70
{
	TFXInstance::Finish(fTimeToFinish);
}

bool TFXParticleInstance::HasLivingParticles() const // FUNCTION: SHH 0x11005d90
{
	return (m_nLivingParticleCount + m_nNormalLiving) != 0;
}

bool TFXParticleInstance::IsActive() const // FUNCTION: SHH 0x11005dc0
{






















	ASSERTMSG(GetTemplate().IsPtrValid(), TString("Template does NOT exist/is NOT loaded!  -DAM"));
	return GetState() == FXACTIVE || m_aNextState == FXACTIVATE || m_nLivingParticleCount + m_nNormalLiving > 0;
}

void TFXParticleInstance::FreeDependents() // FUNCTION: SHH 0x11005f10
{
	FreeParticles();
}

int TFXParticleInstance::Tick(float fElapsedTime, const TMatrix4& tmParent, const TVector& vMovementDiff, const TVector& vMovementNorm, bool bPositionDirty) // STUB: SHH 0x11005f30 // The tick scheduler, spawn phase and particle updates remain open.
{




























































































































































	return 0;

}

int TFXParticleInstance::Render(const TMatrix4& tmCamera, const TMatrix4& tmObject, float fFade, unsigned int groupFlags) // STUB: SHH 0x110068f0 // The particle-group render path and fade handling remain open.
{








































































	return 0;

}

void TFXParticleInstance::ShowParticleLog() // FUNCTION: SHH 0x11006e00
{

}

TFXParticleEmitter* TFXParticleInstance::GetEmitter() // FUNCTION: SHH 0x11006e10
{
	return m_pEmitter;
}







void TFXParticleInstance::GetOptionsList(TOptionsList& aOptionsList) // FUNCTION: SHH 0x11006e30
{

}

void TFXParticleInstance::OnMapUnload() // FUNCTION: SHH 0x10ffebb0
{
	gParticlePageManager.Reset();
}

inline void TParticlePageManager::Reset() // FUNCTION: SHH 0x11009520
{
	for (int i = 0; i < m_numPages; ++i)
	{
		m_pageList[i].Clear();
		m_pageList[i].m_pNext = &m_pageList[i + 1];
	}
	m_pageList[m_numPages - 1].m_pNext = 0;
	m_freePageList = m_pageList;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11009440 ??_ETFXParticleInstance@@UAEPAXI@Z
// STUB: SHH 0x1100a510 ??0TFXParticleEmitterObject@@QAE@ABV0@@Z // The emitter-object copy is owned by the unrecovered emitter-copy path.
// STUB: SHH 0x1100a610 ??0TFXParticleEmitter@@QAE@ABU0@@Z // The base emitter copy is owned by the unrecovered emitter-copy path.
// FUNCTION: SHH 0x1100a950 ??4TParticle@@QAEAAU0@ABU0@@Z

inline void TParticlePageManager::ClearList(TParticlePage** ppFirstPage)
{
	TParticlePage* pPage = *ppFirstPage;
	while (pPage)
	{
		TParticlePage* pNext = pPage->m_pNext;
		FreePage(pPage);
		pPage = pNext;
	}
}

inline void TFXParticleInstance::CleanUpParticleGeom()
{
	if (m_pParticleGeom)
	{
		m_pParticleGeom->MarkForDeletion();
		m_pParticleGeom = 0;
	}
}

// Out-of-line instances owned by this object.
// STUB: SHH 0x11009610 ?Set@TRFNormal@@QAEXABUTVector@@@Z // The packed normal setter needs the original rounded float-to-integer helper.

// STUB: SHH 0x1100a420 ??GTVector@@QBE?AU0@M@Z // The unrecovered render or simulation path has yet to emit this vector operator instance.
// STUB: SHH 0x1100a4d0 ?GetEmitter@TFXParticleTemplate@@QAE?AVTFXParticleEmitterObject@@XZ // The template installation path has yet to emit the emitter getter.
// FUNCTION: SHH 0x1100aa70 ??C?$TResource@UTFXParticleTemplate@@@@QAEPAUTFXParticleTemplate@@XZ // The shared resource operator currently resolves to another object. Its lane-owned emission is still open.
