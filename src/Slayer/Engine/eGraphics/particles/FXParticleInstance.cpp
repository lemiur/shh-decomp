#include "RenderAPI.h"
#include "FXParticleInstance.h"
#include "RndParticle.h"
#include "../Geometry/RndParticleGeom.h"
#include "StdMem_Track.h"
#include "StdDynArray.hpp"
enum { FXPARTICLE_FIRST_TICK = 1 }; // Inferred name for the flag set by Reset and ResetAge.
// GLOBAL: SHH 0x11dfcfb0
static TParticlePageManager gParticlePageManager;
bool TFXParticleInstance::sm_processAttributeUsingLUTTime;
// Frees the page array. Particle lists that still point into it become invalid.
inline void TParticlePageManager::Shutdown()
{
	delete[] m_pageList;
	m_pageList = 0;
	m_freePageList = 0;
	m_numPages = 0;
}
#include "../material/RndMaterial_Particle.h"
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
// Shortcut to the engine interface.
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
#include "../../../StdGlobal/StdGlobalParams.h"
#include "Scene/RndCamera.hpp"
#include "StdTimer.h"

TParticleRenderAttributes TFXParticleInstance::sm_RenderAttribs;











// Allocates all particle pages in one array and puts them on the free list.
inline void TParticlePageManager::Init(int numPages) // FUNCTION: SHH 0x110090a0
{
	m_numPages = numPages;
	m_pageList = new TParticlePage[m_numPages];
	m_freePageList = m_pageList;

	for (int i = 0; i < m_numPages; ++i)
		m_pageList[i].m_pNext = &m_pageList[i + 1];

	m_pageList[m_numPages - 1].m_pNext = 0;


}

























// Unlinks a page from the particle list that holds it and puts it on the free list.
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
















// Returns room for one more particle in a page list and adds a page from the free list when all pages are full.
// Returns null when no free page is left. The old contents of the particle are not cleared.
inline TParticle* TParticlePageManager::AddParticle(TParticlePage** ppPage) // FUNCTION: SHH 0x11009780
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














// Removes a particle by moving the last particle of its page into the gap, so a loop must look at the same slot
// again. A page that becomes empty goes back to the free list.
inline void TParticlePageManager::DeleteParticle(TParticlePage* pPage, TParticle* pParticle) // FUNCTION: SHH 0x1100a700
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

















// Allocates the particle pool shared by all effects. The number is rounded up to whole pages of 32 particles.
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

// Frees the particle pool shared by all effects.
void ShutdownParticles() // FUNCTION: SHH 0x10ffe5b0
{
	gParticlePageManager.Shutdown();
}
// Returns the number of particles in use, counted over all effects.
int GetNumberOfActiveParticles() // FUNCTION: SHH 0x10ffe5f0
{
	int count = 0;
	for (int i = 0; i < gParticlePageManager.m_numPages; ++i)
		count += gParticlePageManager.m_pageList[i].m_numActive;
	return count;

}
// Returns how many pages of the shared pool hold at least one particle.
int GetNumberOfActivePages() // FUNCTION: SHH 0x10ffe640
{
	int count = 0;
	for (int i = 0; i < gParticlePageManager.m_numPages; ++i)
		if (gParticlePageManager.m_pageList[i].m_numActive > 0)
			++count;
	return count;

}
// Returns the size of the shared particle pool in pages.
int GetTotalNumberOfPages() // FUNCTION: SHH 0x10ffe6a0
{
	return gParticlePageManager.m_numPages;
}
// Returns the highest number of particles that all effects together can have.
int GetTotalNumberOfParticles() // FUNCTION: SHH 0x10ffe6b0
{
	return gParticlePageManager.m_numPages * TParticlePage::PARTICLES_PER_PAGE;
}
// Marks every new particle for collision until a collision simulation sets another rate.
TParticleSimulationVars::TParticleSimulationVars() // FUNCTION: SHH 0x10ffe6c0
{
	m_nCollisionFrequency = 1;
	m_nCollisionCounter = 0;
}








// Starts without a template, emitter, particles or geometry.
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





// Starts empty and then attaches the given particle template.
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

// Returns all particles to the shared pool and deletes an attached mesh or chunk emitter.
TFXParticleInstance::~TFXParticleInstance() // FUNCTION: SHH 0x10ffe9d0
{
	FreeParticles();
	m_Age = 0.0f;
	Cleanup();
}
// Goes back to an empty effect: no particles, scale 1, no offset and no colour tint.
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
// Returns all particles to the shared pool and marks the particle geometry for deletion.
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
static inline void SplitTablePosition(float position, int count, int& index, float& portion) { float scaled = position * (count - 1); index = static_cast<int>(scaled); portion = scaled - index; } // Inferred helper: its name and home are unknown, the retail and X360 builds both expand it.
inline TRGB TFXParticleInstance::CalcColor(float fColorPosition) // FUNCTION: SHH 0x110098a0
{
	TRGB cReturn;
	int tColorIndex;
	float tColorPortion;
	int tColorIndexNext;

	TResource<TFXParticleTemplate>& pTemplate = reinterpret_cast<TResource<TFXParticleTemplate>&>(GetTemplate());

	TFXParticleCreationParams* pCreator = &pTemplate->m_CreationParams;

	SplitTablePosition(fColorPosition, pCreator->m_ColorTableCount, tColorIndex, tColorPortion);

	tColorIndexNext = tColorIndex + 1;

	if (tColorIndexNext >= pCreator->m_ColorTableCount || tColorPortion < 0.01f)
	{
		return TRGB(static_cast<float>(pCreator->m_ColorTable[tColorIndex].r), static_cast<float>(pCreator->m_ColorTable[tColorIndex].g), static_cast<float>(pCreator->m_ColorTable[tColorIndex].b));
	}

	float tInvColorPortion = 1.0f - tColorPortion;

	cReturn.r = pCreator->m_ColorTable[tColorIndex].r * tInvColorPortion + pCreator->m_ColorTable[tColorIndexNext].r * tColorPortion;
	cReturn.g = pCreator->m_ColorTable[tColorIndex].g * tInvColorPortion + pCreator->m_ColorTable[tColorIndexNext].g * tColorPortion;
	cReturn.b = pCreator->m_ColorTable[tColorIndex].b * tInvColorPortion + pCreator->m_ColorTable[tColorIndexNext].b * tColorPortion;

	return cReturn;
}
// Puts every page back on the free list. Effects that still point to their pages are not told.
void TFXParticleInstance::OnMapUnload() // FUNCTION: SHH 0x10ffebb0
{
	gParticlePageManager.Reset();
}















// Changes the state now or after a delay. If the template uses "live until untrigger", deactivation stops
// emission but keeps the living particles for one more particle lifetime. Activation ends that phase and
// schedules the template's extra ticks, which give the effect a head start.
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
// Attaches the particle template. Always returns true.
bool TFXParticleInstance::Init(TResource<TFXTemplate>& pTemplate) // FUNCTION: SHH 0x10ffee20
{
	return SetTemplate(pTemplate);
}
// Deletes a mesh or chunk emitter and, unless bIsReplacingTemplate, goes back to the template's emitter.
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
// Switches to a new mesh emitter with the template's emission settings. That emitter supplies no positions.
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
// Switches to emitting from the chunks whose matrices are in the given array.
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
// Stores a bone index that is never read.
void TFXParticleInstance::SetBone(short nBoneIndex) // FUNCTION: SHH 0x10fff3a0
{
	m_nBoneIndex = nBoneIndex;
}
// Removes all particles and any mesh or chunk emitter, and restarts the effect at age 0.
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
// Restarts the effect at age 0 but keeps its living particles.
void TFXParticleInstance::ResetAge() // FUNCTION: SHH 0x10fff470
{
	m_Age = 0.0f;
	m_EmissionRemainder = 0.0f;
	m_miscFlags |= FXPARTICLE_FIRST_TICK;
}
// Returns the template's render settings for one particle list, in shared storage the next call overwrites.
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
// Uses the template's emitter, or copies its settings into an attached mesh or chunk emitter.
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
// Attaches a particle template with its emitter, common and collision settings. Always returns true.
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
// Emits the particles due in this time step, within the allowed maximum. Returns the number attempted.
int TFXParticleInstance::CreateParticles(float aElapsedTime, const TMatrix4& tmParent) // FUNCTION: SHH 0x10fffbf0
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "TFXParticleInstance::CreateParticles");

	TParticle* pParticle = NULL;
	TResource<TFXParticleTemplate>& pTemplate = reinterpret_cast<TResource<TFXParticleTemplate>&>(GetTemplate());


	TFXParticleCreationParams* pCreator = &pTemplate->m_CreationParams;
	TFXParticleLivingParams* pLife = &pTemplate->m_ParticleParams;



	if ((pLife->m_Flags & 0x100) && (m_miscFlags & 1))
	{
		m_EmissionRemainder = 1.0f;
		m_miscFlags &= ~1;
	}


	TFXModMapper::SetModAge(m_Age);
	TFXModMapper::SetModNormalizedAge(m_NormalizedAge);

	float fFlowRate = m_pEmitter->GetEmissionRate().Result();
	float fToCreate = fFlowRate * aElapsedTime + m_EmissionRemainder;
	int nActuallyCreate = static_cast<int>(fToCreate);

	m_EmissionRemainder = fToCreate - nActuallyCreate;



	nActuallyCreate *= m_pEmitter->GetEmissionMultiplier();

	if (m_nLivingParticleCount + nActuallyCreate > m_maxNumberOfParticlesAllowed)
		nActuallyCreate = m_maxNumberOfParticlesAllowed - m_nLivingParticleCount;

	if (m_livingAfterUntriggter)
	{
		nActuallyCreate = 0;
	}

	if (nActuallyCreate <= 0)
	{
		TTimerManager::PopTimer(__FILE__, __LINE__);
		return 0;
	}

	m_fTimeSinceLastCreate = 0.0f;

	TVector pPos, pVel;
	float fTweenPos;
	float fVelocity;
	float tColorPortion;


	TVector colorMod(m_colorMod.r / 255.0f, m_colorMod.g / 255.0f, m_colorMod.b / 255.0f);


	const float finvSpinConv = 65535.0f / 360.0f;




	bool matrixInterpolate = false;
	bool positionInterpolate = false;
	TMatrix4 tmTweened;
	tmTweened = m_tmActive;
	if ((m_miscFlags & 2) && !m_ptmFrozen)
	{
		matrixInterpolate = positionInterpolate = true;

		TMatrix4 m1(tmParent);
		TMatrix4 m2(m_tmActive);

		if (m1.rx == m2.rx && m1.ry == m2.ry && m1.rz == m2.rz)
		{
			matrixInterpolate = false;
		}

		if (m1.rz == m2.rz) // compares the Z row again, not the translation
		{
			positionInterpolate = false;
		}
	}


	unsigned int emitterType = m_pEmitter->GetClassType();


	for (int i = 0; i < nActuallyCreate; i++)
	{
		pParticle = gParticlePageManager.AddParticle(&m_pPageList);

		if (pParticle)
		{
			m_TotalParticlesCreated++;
			m_nLivingParticleCount++;
		}

		TFXModMapper::SetModAge(0.0f);
		TFXModMapper::SetModNormalizedAge(0.0f);

		float aspect = pLife->m_AspectRatio.Result();




		if (pLife->m_Flags & 0x20)
		{
			TFXModMapper::SetModAge(m_Age);
			TFXModMapper::SetModNormalizedAge(m_NormalizedAge);
		}
		else
		{
			TFXModMapper::SetModAge(0.0f);
			TFXModMapper::SetModNormalizedAge(0.0f);
		}

		float pSize = pLife->m_Size.Result() * m_fScale;

		if (pLife->m_Flags & 0x40)
		{
			TFXModMapper::SetModAge(m_Age);
			TFXModMapper::SetModNormalizedAge(m_NormalizedAge);
		}
		else
		{
			TFXModMapper::SetModAge(0.0f);
			TFXModMapper::SetModNormalizedAge(0.0f);
		}

		unsigned char pFrame = static_cast<unsigned char>(pLife->m_TextureFrame.Result());


		if (pFrame == static_cast<int>(pLife->m_TextureFrame.GetMaximum()))
			pFrame--;

		if (pFrame >= pLife->m_TextureFrame.GetMaximum())
			pFrame = 0;

		TColor pColor;
		unsigned short pColorStart;


		if (pCreator->m_ColorTableCount > 1)
		{
			TFXModMapper::SetModAge(m_NormalizedAge);
			TFXModMapper::SetModNormalizedAge(m_NormalizedAge);
			tColorPortion = pCreator->m_ColorStart.Result();

			tColorPortion = MClamp(tColorPortion, 0.0f, 1.0f);
			TRGB color = CalcColor(tColorPortion);
			pColor.Set(static_cast<unsigned char>(color.r), static_cast<unsigned char>(color.g), static_cast<unsigned char>(color.b));
			pColorStart = static_cast<unsigned short>(tColorPortion * 65535.0f);
		}
		else
		{
			pColor = pCreator->m_ColorTable[0];
			pColorStart = 0;
		}

		TFXModMapper::SetModAge(0.0f);
		TFXModMapper::SetModNormalizedAge(0.0f);
		pColor.a = static_cast<unsigned char>(MClamp(pLife->m_Alpha.Result() * 255.0f, 0.0f, 255.0f));

		pColor.r = static_cast<unsigned char>(colorMod.x * pColor.r);
		pColor.g = static_cast<unsigned char>(colorMod.y * pColor.g);
		pColor.b = static_cast<unsigned char>(colorMod.z * pColor.b);

		float lifetime = pCreator->m_ParticleLifespan.Result();


		bool isZero = pLife->m_SpinRate.AlwaysZero();
		unsigned short preComputeRotation;
		if (pLife->m_Flags & 0x400)
		{
			TVector v = m4Identity.ry % m_tmActive.rx;
			TVector vCrossed = v % m4Identity.ry;
			float fTheta = MACos(m4Identity.rx ^ vCrossed) * 57.29578f;

			if (m_tmActive.rx.z < 0.0f)
			{
				fTheta = 360.0f - fTheta;
			}

			fTheta -= 90.0f;
			preComputeRotation = static_cast<unsigned short>(fTheta * finvSpinConv);
		}
		else
		{
			preComputeRotation = static_cast<unsigned short>(pCreator->m_SpinIncPos.Result() * finvSpinConv);
		}

		if (pLife->m_Flags & 2)
		{
			TFXModMapper::SetModAge(0.0f);
			TFXModMapper::SetModNormalizedAge(0.0f);
			fVelocity = pLife->m_Velocity.Result();
		}
		else
		{
			TFXModMapper::SetModAge(m_Age);
			TFXModMapper::SetModNormalizedAge(m_NormalizedAge);
			fVelocity = pCreator->m_Velocity.Result();
		}



		TFXModMapper::SetModAge(m_Age);
		TFXModMapper::SetModNormalizedAge(m_NormalizedAge);
		m_pEmitter->UpdateEmitter();


		if (pParticle)
		{
			pParticle->flags = 0;

			pParticle->wsAge = 0.0f;
			pParticle->wsLifetime = lifetime;
			pParticle->wsLifetimeRcp = 1.0f / lifetime;

			pParticle->wsRotation = preComputeRotation;
			if (pLife->m_Flags & 0x400)
			{
				pParticle->flags |= 2;
			}
			else if ((pLife->m_Flags & 1) && (m_TotalParticlesCreated & 1))
			{
				pParticle->flags |= 4;
			}

			if (isZero)
			{
				pParticle->flags |= 2;
			}

			pParticle->wsAspect = aspect;
			pParticle->wsSize = pSize;
			pParticle->wsFrame = pFrame;

			if (m_pEmitter)
			{
				TFXModMapper::SetModAge(m_Age);
				TFXModMapper::SetModNormalizedAge(m_NormalizedAge);

				switch (emitterType)
				{
				case tecGeometry:
					{
						m_pEmitter->GetVector(pPos, pVel);

						pPos *= m_fScale;

						if (m_ptmOffset)

							pPos = *m_ptmOffset * pPos;


						if (pLife->m_Flags & 8)
						{
							pVel.x = pCreator->m_Direction.x.Result();
							pVel.y = pCreator->m_Direction.y.Result();
							pVel.z = pCreator->m_Direction.z.Result();
						}

						pVel *= m_fScale;

						if (m_ptmOffset)
						{
							TMatrix4 tm(*m_ptmOffset);
							tm.rl.x = 0.0f; tm.rl.y = 0.0f; tm.rl.z = 0.0f;
							pVel = tm * pVel;
						}


						if (nActuallyCreate > 1)
						{
							fTweenPos = static_cast<float>(i + 1) / nActuallyCreate;

							if (matrixInterpolate)
							{
								Matrix4InterpolateScaled(tmTweened, tmParent, m_tmActive, fTweenPos);
							}
							else if (positionInterpolate)
							{
								tmTweened.rl = tmParent.rl * fTweenPos + m_tmActive.rl * (1.0f - fTweenPos);
							}
						}

						TVector tmpPos(pPos);
						TVector tmpVel(pVel);

						Matrix4Transform(&pPos, &tmTweened, &tmpPos);
						Matrix3Transform(&pVel, tmTweened.Get_Matrix3(), &tmpVel);

						break;
					}
				case tecMesh:

					m_pEmitter->GetVector(pPos, pVel);

					if (pLife->m_Flags & 0x10)
					{
						Matrix4Inverse(&tmTweened, &m_tmActive);
						pPos = tmTweened * pPos;

						tmTweened.rl.x = 0.0f; tmTweened.rl.y = 0.0f; tmTweened.rl.z = 0.0f;

						pVel = tmTweened * pVel;
					}

					break;




				case tecChunks:

					m_pEmitter->GetVector(pPos, pVel);

					pPos *= m_fScale;

					if (m_ptmOffset) pPos = *m_ptmOffset * pPos;

					if (pLife->m_Flags & 8)
					{
						pVel.x = pCreator->m_Direction.x.Result();
						pVel.y = pCreator->m_Direction.y.Result();
						pVel.z = pCreator->m_Direction.z.Result();
					}

					pVel *= m_fScale;
					break;
				}
			}


			if (pLife->m_Flags & 0x80)
			{
				TVector vNorm(pVel);
				vNorm.Normalize();
				pParticle->normal.Set(vNorm);
			}

			pParticle->wsVel = pVel * fVelocity;
			pParticle->wsColor = pColor;
			pParticle->wsColorStart = pColorStart;


			m_aSimVars.m_nCollisionCounter++;

			if (m_aSimVars.m_nCollisionCounter >= m_aSimVars.m_nCollisionFrequency)
			{
				m_aSimVars.m_nCollisionCounter = 0;
				pParticle->flags |= 0x10;
			}

			pParticle->wsPt = pPos;
		}
	}
	TTimerManager::PopTimer(__FILE__, __LINE__);

	return nActuallyCreate;
}
// Converts particle ages, or the shared fade age, to a fraction of each particle's lifetime.
inline int TFXParticleInstance::Process_ModBehavior_None(TParticlePage* pParticleList, float* ageList) // FUNCTION: SHH 0x11009d90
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
// Converts particle ages to modulator periods, held at 1 after the first period.
inline int TFXParticleInstance::Process_ModBehavior_Continue(TParticlePage* pParticleList, float recipPeriod, float* ageList) // FUNCTION: SHH 0x11009e60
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
// Converts particle ages to modulator periods that start again at 0 when a period ends.
inline int TFXParticleInstance::Process_ModBehavior_Loop(TParticlePage* pParticleList, float recipPeriod, float* ageList) // FUNCTION: SHH 0x11009f50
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
// Converts particle ages to modulator periods that run forward and backward in turn.
inline int TFXParticleInstance::Process_ModBehavior_PingPong(TParticlePage* pParticleList, float recipPeriod, float* ageList) // FUNCTION: SHH 0x1100a040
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
// Adds a modulator's values to the results; the first modulator adds to 1.
inline void Process_ModMode_Add(TParticlePage* pParticleList, float* valueList, float* resultList, bool first) // FUNCTION: SHH 0x1100a160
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
// Multiplies the results by a modulator's values; the first modulator sets the results.
inline void Process_ModMode_Mult(TParticlePage* pParticleList, float* valueList, float* resultList, bool first) // FUNCTION: SHH 0x1100a250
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
// Subtracts a modulator's values from the results; the first modulator subtracts from 1.
inline void Process_ModMode_Sub(TParticlePage* pParticleList, float* valueList, float* resultList, bool first) // FUNCTION: SHH 0x1100a330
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

// Computes one modulated attribute for all particles of a page at once. Without active modulators, or with a
// range under 0.01, every result is the maximum.
void TFXParticleInstance::ProcessAttribute(TParticlePage* pParticleList, TFXModAttribute* pModAttr, float* resultList, float* tempList) // FUNCTION: SHH 0x11001a20
{
	int modulatorCount = pModAttr->ModMapCount();
	int usedMods = 0;
	float min = pModAttr->GetMinimum();
	float max = pModAttr->GetMaximum();
	float delta = max - min;
	if ((delta < 0.0f ? -delta : delta) < 0.01f)
		modulatorCount = 0;

	int behavior[3];
	TModulator* pMod[3];
	const TFXModMapper* pMap[3];
	float recipPeriod[3];
	int blendMode[3];

	for (int i = 0; i < modulatorCount; ++i)
	{
		pMap[usedMods] = pModAttr->GetModMapper(i);
		pMod[usedMods] = TFXModulatorManager::GetModulatorByIndex(pMap[usedMods]->m_bModIndex);
		blendMode[usedMods] = pMap[usedMods]->m_bBlendMode & 7;
		if (blendMode[usedMods] != 0)
		{
			int modPeriod = pMap[usedMods]->m_aBehavior.GetTimeMS();
			if (modPeriod > 0)
			{
				recipPeriod[usedMods] = 100.0f / static_cast<float>(modPeriod);
				behavior[usedMods] = pMap[usedMods]->m_aBehavior.GetEnabled();
			}
			else
			{
				behavior[usedMods] = -1;
			}
			++usedMods;
		}
	}

	if (usedMods == 0)
	{
		TParticle* pCurr = pParticleList->m_particles;
		int partCount = pParticleList->m_numActive;
		int n;
		for (n = 0; n < partCount; ++pCurr, ++n)
			resultList[n] = max;
	}
	else
	{
		int numParticles;
		for (int i = 0; i < usedMods; ++i)
		{
			switch (behavior[i])
			{
			case 0:
				numParticles = Process_ModBehavior_Continue(pParticleList, recipPeriod[i], tempList);
				break;
			case 0x2000:
				numParticles = Process_ModBehavior_Loop(pParticleList, recipPeriod[i], tempList);
				break;
			case 0x4000:
				numParticles = Process_ModBehavior_PingPong(pParticleList, recipPeriod[i], tempList);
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

		for (int n = 0; n < numParticles; ++n)
			resultList[n] = delta * resultList[n] + min;

	}

























}
// Moves a test particle one step on. Returns true if it has expired or still matches pOtherParticle.
bool TFXParticleInstance::TestParticle(TParticle& particleTest, TParticle* pOtherParticle, TFXParticleTemplate* pTemplate, float aElapsedTime, const TVector& vMovementDiff, const TVector& vMovementNorm) // FUNCTION: SHH 0x11001dc0
{
	TFXParticleLivingParams* pLife = &pTemplate->m_ParticleParams;
	float fScaledTime = aElapsedTime * m_fScale;

	particleTest.wsAge += aElapsedTime;

	if (particleTest.wsAge >= particleTest.wsLifetime)
	{
		return true;
	}
	else
	{

		unsigned char applyColorMod = 0;

		if (m_colorMod.r != 0xff)
		{
			applyColorMod |= 1;
		}

		if (m_colorMod.g != 0xff)
		{
			applyColorMod |= 2;
		}

		if (m_colorMod.b != 0xff)
		{
			applyColorMod |= 4;
		}
		unsigned int colorMod_r, colorMod_g, colorMod_b;


		if (applyColorMod)
		{
			colorMod_r = m_colorMod.r;
			colorMod_g = m_colorMod.g;
			colorMod_b = m_colorMod.b;
		}

		float fParticleAge = particleTest.wsAge * particleTest.wsLifetimeRcp;

		ASSERTMSG((fParticleAge >= 0.0f), TString("TFXParticleInstance::UpdateParticles particle age (%f) is out of range (0.0 - 1.0)", fParticleAge));

		TFXModMapper::SetModAge(particleTest.wsAge);
		TFXModMapper::SetModNormalizedAge(fParticleAge);

		particleTest.wsAspect = pLife->m_AspectRatio.Result();

		if (!(pLife->m_Flags & 0x20))
		{
			particleTest.wsSize = pLife->m_Size.Result() * m_fScale;
		}

		if (!(pLife->m_Flags & 0x40))
		{
			particleTest.wsFrame = static_cast<unsigned char>(pLife->m_TextureFrame.Result());

			if (particleTest.wsFrame == static_cast<int>(pLife->m_TextureFrame.GetMaximum()))
			{
				particleTest.wsFrame--;
			}
		}


		TModulatorFunction::SetCollisionValue(particleTest.flags & 0x20);


		if (!(particleTest.flags & 2))
		{
			float fRotationAngle = pLife->m_SpinRate.Result() * aElapsedTime;

			int nDelta = fRotationAngle * (65535.0f / 360.0f);

			if (particleTest.flags & 4)
			{
				nDelta = particleTest.wsRotation - nDelta;
			}
			else
			{
				nDelta = particleTest.wsRotation + nDelta;
			}

			particleTest.wsRotation = nDelta;
		}

		if (!(particleTest.flags & 1))
		{

			TFXParticleSim* pSim = pTemplate->m_Simulation;

			while (pSim)
			{
				pSim->Simulate(&particleTest);
				pSim = pSim->Next();
			}

			if (particleTest.flags & 9)
			{
				// R36: empty in the original; X360 _d line 1415 holds only the jump over the else.
			}
			else
			{
				particleTest.wsVel.y -= pLife->m_Weight.Result() * fScaledTime;

				if (pLife->m_Flags & 2)
				{

					float reciprocalSqrt = LENGTH_RECIPROCAL(particleTest.wsVel);
					float moveFactor = pLife->m_Velocity.Result() * fScaledTime * reciprocalSqrt;
					particleTest.wsPt += particleTest.wsVel * moveFactor;
				}
				else
				{

					particleTest.wsPt += particleTest.wsVel * aElapsedTime;
				}

				if (pLife->m_Flags & 0x10)
				{
					particleTest.wsPt -= vMovementDiff;
				}

				if (pLife->m_Flags & 0x80)
				{
					TVector vNorm(particleTest.wsVel);
					vNorm.Normalize();
					particleTest.normal.Set(vNorm);
				}

				if (pLife->m_Flags & 0x200)
				{
					particleTest.normal.Set(vMovementNorm);
				}
			}
		}

		TFXParticleCreationParams* pCreator = &pTemplate->m_CreationParams;


		if (pLife->m_bUseEndColor)
		{
			if (pCreator->m_ColorTableCount == 1)
			{

				float invertAge = 1.0f - fParticleAge;
				particleTest.wsColor.r = static_cast<unsigned char>(pCreator->m_ColorTable[0].r * invertAge + pLife->m_EndColor.r * fParticleAge);
				particleTest.wsColor.g = static_cast<unsigned char>(pCreator->m_ColorTable[0].g * invertAge + pLife->m_EndColor.g * fParticleAge);
				particleTest.wsColor.b = static_cast<unsigned char>(pCreator->m_ColorTable[0].b * invertAge + pLife->m_EndColor.b * fParticleAge);
			}
			else
			{
				float tColorPortion = particleTest.wsColorStart * (1.0f / 65535.0f);

				TRGB colorTemp;
				colorTemp = CalcColor(tColorPortion);


				float invertAge = 1.0f - fParticleAge;
				colorTemp.r = colorTemp.r * invertAge + pLife->m_EndColor.r * fParticleAge;
				colorTemp.g = colorTemp.g * invertAge + pLife->m_EndColor.g * fParticleAge;
				colorTemp.b = colorTemp.b * invertAge + pLife->m_EndColor.b * fParticleAge;

				particleTest.wsColor.Set(static_cast<unsigned char>(colorTemp.r), static_cast<unsigned char>(colorTemp.g), static_cast<unsigned char>(colorTemp.b));
			}
		}



		int alpha = pLife->m_Alpha.Result() * 255.0;

		if (alpha & 0xffffff00)
		{
			if (alpha < 0)
			{
				particleTest.wsColor.a = 0;
			}
			else
			{
				particleTest.wsColor.a = 0xff;
			}
		}
		else
		{
			particleTest.wsColor.a = alpha;
		}

		if (applyColorMod)
		{
			if (applyColorMod & 1)
			{
				particleTest.wsColor.r = (particleTest.wsColor.r * colorMod_r) >> 8;
			}

			if (applyColorMod & 2)
			{
				particleTest.wsColor.g = (particleTest.wsColor.g * colorMod_g) >> 8;
			}

			if (applyColorMod & 4)
			{
				particleTest.wsColor.b = (particleTest.wsColor.b * colorMod_b) >> 8;
			}
		}
	}


	float dAge = particleTest.wsAge - pOtherParticle->wsAge;

	TColor dColor = particleTest.wsColor; // R36: never read (an X360 _d local).
	int dR = particleTest.wsColor.r - pOtherParticle->wsColor.r;
	int dG = particleTest.wsColor.g - pOtherParticle->wsColor.g;
	int dB = particleTest.wsColor.b - pOtherParticle->wsColor.b;
	int dA = particleTest.wsColor.a - pOtherParticle->wsColor.a;

	TVector dPt = particleTest.wsPt - pOtherParticle->wsPt;

	int dRot = particleTest.wsRotation - pOtherParticle->wsRotation;

	float dSize = particleTest.wsSize - pOtherParticle->wsSize;


	if (MAbs(dSize) > 0.1f || MAbs(dRot) > 1 || dPt.Length() > 0.1f || MAbs(dAge) > 0.1f || MAbs(dR) > 1 || MAbs(dG) > 1 || MAbs(dB) > 1 || MAbs(dA) > 1)

		return false;


	return true;
}
// Does nothing.
void TFXParticleInstance::PostRenderPages() // FUNCTION: SHH 0x110031f0
{


}
// Draws a list of particle pages. If the effect has no particle geometry yet, only creates it.
void TFXParticleInstance::RenderPages(TRndCamera* pCamera, TParticlePage* pPages, int maxParticles) // FUNCTION: SHH 0x11003200
{

	TRndParticleGeom* pGeom = m_pParticleGeom;

	if (!pGeom)
	{
		TResource<TFXParticleTemplate>& pTemplate = reinterpret_cast<TResource<TFXParticleTemplate>&>(GetTemplate());
		TResource<TRndMaterial> pMaterial = TRndMaterial_Particle::GetMaterial(RND_MATERIAL_PARTICLE_BILLBOARD, RND_PARTICLE_DEPTH_ENABLED, RND_PARTICLE_BLEND_AVERAGE, RND_PARTICLE_SHADER_NORMAL);

		m_pParticleGeom = TRndParticleGeom::Create(pMaterial, (pTemplate->m_ParticleParams.m_Flags & 0x1000) ? 1 : 0, true);
		m_pParticleGeom->SetParticleCount(maxParticles);
	}

	if (!pGeom) return;

	TResource<TFXParticleTemplate>& pTemplate = reinterpret_cast<TResource<TFXParticleTemplate>&>(GetTemplate());


	if (pTemplate->GetTexture().IsPtrValid() && pTemplate->GetTexture()->NumFrames() > 1)
	{
		TResource<TRndTexture>& pTexture = pTemplate->GetTexture();
		float fps = pTexture->m_fps; // R36: fps and frames are never read (both are X360 _d locals).
		unsigned int frames = pTexture->NumFrames();
		pTexture->SetFrame(static_cast<unsigned int>(m_Age * pTexture->m_fps) % pTexture->NumFrames());
	}


	TRndImmStream& vtx2 = pGeom->GetStream(IMMSTREAM_CONTROL);
	bool lockStatus = vtx2.Lock(0, -1);
	TVector minPos(1e20f, 1e20f, 1e20f), maxPos(-1e20f, -1e20f, -1e20f);


	if (!lockStatus)
	{
		return;
	}

	bool wireframe = false;

	if (IEngine()->pDynamicParams)
	{
		wireframe = IEngine()->pDynamicParams->conRenderOptions.wire;
	}

	bool extentsValid = false;


	for (TParticlePage* pCurrPage = pPages; pCurrPage; pCurrPage = pCurrPage->m_pNext)
	{
		TParticle* pFirstParticle = pCurrPage->m_particles;
		TParticle* pParticle = pFirstParticle;
		int n;


		for (n = 0, pParticle = pFirstParticle; n < pCurrPage->m_numActive; n++, pParticle++)
		{

			if (pParticle->wsColor.a)
			{

				TParticleStream control;

				control.Set(*pParticle);


				if (wireframe)
				{
					control.m_vColor = PARTICLE_STREAM_COLOR(TColor(255, 0, 255, 0));
				}


				vtx2.SetData(&control);
				vtx2.Next();


				float size = pParticle->wsSize * 0.5;
				TVector pos(pParticle->wsPt);
				TVector posmin = pos - size;
				TVector posmax = pos + size;

				if (posmin.x < minPos.x) minPos.x = posmin.x;
				else if (posmin.x > maxPos.x) maxPos.x = posmin.x;
				if (posmin.y < minPos.y) minPos.y = posmin.y;
				else if (posmin.y > maxPos.y) maxPos.y = posmin.y;
				if (posmin.z < minPos.z) minPos.z = posmin.z;
				else if (posmin.z > maxPos.z) maxPos.z = posmin.z;

				if (posmax.x < minPos.x) minPos.x = posmax.x;
				else if (posmax.x > maxPos.x) maxPos.x = posmax.x;
				if (posmax.y < minPos.y) minPos.y = posmax.y;
				else if (posmax.y > maxPos.y) maxPos.y = posmax.y;
				if (posmax.z < minPos.z) minPos.z = posmax.z;
				else if (posmax.z > maxPos.z) maxPos.z = posmax.z;

				extentsValid = true;
			}
		}
	}

	vtx2.Unlock();


	if (extentsValid)
	{
		TVector center = (maxPos + minPos) * 0.5f;
		TVector corner = maxPos - center;
		m_systemRadius = corner.Length();
		m_systemCenter = center;
	}

	Render(pCamera->GetMatrix(), TMatrix4(true), 1.0f, 0);
}

// Ages, moves and colours a list's particles and fills the vertex stream. Removes expired ones; with
// live-until-untrigger a page's first expired one stays and later ones stop ageing. EPL_Normal is never filled.
void TFXParticleInstance::UpdateParticles(float aElapsedTime, EParticleList aList, const TVector& vMovementDiff, const TVector& vMovementNorm) // FUNCTION: SHH 0x11003b70
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "TFXParticleInstance::UpdateParticles");
	ASSERT(GetTemplate().IsPtrValid());

	TResource<TFXParticleTemplate>& pTemplate = reinterpret_cast<TResource<TFXParticleTemplate>&>(GetTemplate());


	TParticlePage* pParticleList = NULL;
	TParticlePage** ppPageList;
	if (aList == EPL_Main)
	{
		ppPageList = &m_pPageList;
	}
	else
	{
		ppPageList = &m_pNormalPageList;
	}

	pParticleList = *ppPageList;


	unsigned char applyColorMod = 0;

	if (m_colorMod.r != 0xff)
	{
		applyColorMod |= 1;
	}

	if (m_colorMod.g != 0xff)
	{
		applyColorMod |= 2;
	}

	if (m_colorMod.b != 0xff)
	{
		applyColorMod |= 4;
	}

	unsigned int colorMod_r, colorMod_g, colorMod_b;

	if (applyColorMod)
	{
		colorMod_r = m_colorMod.r;
		colorMod_g = m_colorMod.g;
		colorMod_b = m_colorMod.b;
	}


	if (pTemplate->GetTexture().IsPtrValid() && pTemplate->GetTexture()->NumFrames() > 1)
	{
		TResource<TRndTexture>& pTexture = pTemplate->GetTexture();
		float fps = pTexture->m_fps; // R36: fps and frames are never read (both are X360 _d locals).
		unsigned int frames = pTexture->NumFrames();
		pTexture->SetFrame(static_cast<unsigned int>(m_Age * pTexture->m_fps) % pTexture->NumFrames());
	}

	if (pParticleList)
	{

		static float particleResult[TParticlePage::PARTICLES_PER_PAGE];
		static float particleTemp[TParticlePage::PARTICLES_PER_PAGE];
		float fScaledTime = aElapsedTime * m_fScale;

		TRGB colorTemp;

		float fParticleAge;
		float tColorPortion;



		float finvSysLifeSpan = 1.0f / pTemplate->m_CommonParams.m_SystemLifespan; // R36: never read (an X360 _d local).


		TFXParticleCreationParams* pCreator = &pTemplate->m_CreationParams;
		TFXParticleLivingParams* pLife = &pTemplate->m_ParticleParams;


		// Retire particles whose lifetime is over; collided particles move to the normal list.



		TParticlePage* pCurrPage = *ppPageList;

		while (pCurrPage)
		{
			TParticle* pParticle = pCurrPage->m_particles;
			TParticlePage* pNextPage = pCurrPage->m_pNext;
			int numActive = pCurrPage->m_numActive;

			while (numActive--)
			{
				pParticle->wsAge += aElapsedTime;

				bool forceDeleteParticle = false;



				if (aList == EPL_Main && (pParticle->flags & 9) && m_pNormalPageList)
				{

					TParticle* pNewParticle = gParticlePageManager.AddParticle(&m_pNormalPageList);


					ASSERT(pNewParticle);

					*pNewParticle = *pParticle;

					forceDeleteParticle = true;

					m_nNormalLiving++;
				}


				if (pParticle->wsAge >= pParticle->wsLifetime || forceDeleteParticle)
				{
					if (pTemplate->GetEmitter().GetLiveUntilUntrigger() == 0 || forceDeleteParticle)
					{
						gParticlePageManager.DeleteParticle(pCurrPage, pParticle);
						m_nLivingParticleCount--;
					}
					else
					{

						pParticle->wsAge = pParticle->wsLifetime;
					}
				}
				else
				{
					pParticle++;
				}
			}


			pCurrPage = pNextPage;
		}


		if (*ppPageList == NULL)
		{
			TTimerManager::PopTimer(__FILE__, __LINE__);
			return;
		}


		TRndParticleGeom* pGeom = m_pParticleGeom;
		TRndImmStream& vtx2 = pGeom->GetStream(IMMSTREAM_CONTROL);
		TVector minPos(1e20f, 1e20f, 1e20f), maxPos(-1e20f, -1e20f, -1e20f);
		int requiredElements = m_nLivingParticleCount;
		bool lockStatus = vtx2.Lock(0, -1);



		if (!lockStatus)
		{
			requiredElements = 0;
		}

		if (requiredElements > vtx2.GetElementCount())
		{
			requiredElements = vtx2.GetElementCount();
		}

		m_nRenderedParticleCount = 0;

		bool wireframe = false;

		if (IEngine()->pDynamicParams)
		{
			wireframe = IEngine()->pDynamicParams->conRenderOptions.wire;
		}

		bool extentsValid = false;
		static float collisionList[TParticlePage::PARTICLES_PER_PAGE];

		for (pCurrPage = *ppPageList; pCurrPage; pCurrPage = pCurrPage->m_pNext)
		{
			TParticle* pFirstParticle = pCurrPage->m_particles;
			TParticle* pParticle = pFirstParticle;
			int n;


			for (n = 0; n < pCurrPage->m_numActive; n++, pParticle++)
			{

				collisionList[n] = pParticle->flags & 0x20;
				pParticle++; // R36: a second step per element, so only every other entry is written.
			}

			TModulatorFunction::SetCollisionList(collisionList);


			TFXParticleSim* pSim = pTemplate->m_Simulation;

			while (pSim)
			{
				pParticle = pFirstParticle;

				for (n = 0; n < pCurrPage->m_numActive; n++, pParticle++)
				{
					pSim->Simulate(pParticle);
				}

				pSim = pSim->Next();
			}


			ProcessAttribute(pCurrPage, &pLife->m_AspectRatio, particleResult, particleTemp);

			for (n = 0, pParticle = pFirstParticle; n < pCurrPage->m_numActive; n++, pParticle++)
			{
				pParticle->wsAspect = particleResult[n];
			}

			if (!(pLife->m_Flags & 0x20))
			{
				ProcessAttribute(pCurrPage, &pLife->m_Size, particleResult, particleTemp);

				for (n = 0, pParticle = pFirstParticle; n < pCurrPage->m_numActive; n++, pParticle++)
				{
					pParticle->wsSize = particleResult[n] * m_fScale;
				}
			}

			if (!(pLife->m_Flags & 0x40))
			{
				int maxFrame = pLife->m_TextureFrame.GetMaximum();

				ProcessAttribute(pCurrPage, &pLife->m_TextureFrame, particleResult, particleTemp);

				for (n = 0, pParticle = pFirstParticle; n < pCurrPage->m_numActive; n++, pParticle++)
				{
					pParticle->wsFrame = static_cast<unsigned char>(particleResult[n]);

					if (pParticle->wsFrame >= maxFrame)
					{
						pParticle->wsFrame = maxFrame - 1;
					}
				}
			}


			ProcessAttribute(pCurrPage, &pLife->m_Weight, particleResult, particleTemp);

			for (n = 0, pParticle = pFirstParticle; n < pCurrPage->m_numActive; n++, pParticle++)
			{
				pParticle->wsVel.y -= particleResult[n] * fScaledTime;
			}


			ProcessAttribute(pCurrPage, &pLife->m_SpinRate, particleResult, particleTemp);

			for (n = 0, pParticle = pFirstParticle; n < pCurrPage->m_numActive; n++, pParticle++)
			{
				if (!(pParticle->flags & 2))
				{
					float fRotationAngle = particleResult[n] * aElapsedTime;
					int nDelta = fRotationAngle * (65535.0f / 360.0f);

					if (pParticle->flags & 4)
					{
						nDelta = pParticle->wsRotation - nDelta;
					}
					else
					{
						nDelta = pParticle->wsRotation + nDelta;
					}

					pParticle->wsRotation = nDelta;
				}
			}


			if (m_livingAfterUntriggter)
			{
				sm_processAttributeUsingLUTTime = true;
			}

			ProcessAttribute(pCurrPage, &pLife->m_Alpha, particleResult, particleTemp);

			for (n = 0, pParticle = pFirstParticle; n < pCurrPage->m_numActive; n++, pParticle++)
			{
				int alpha = particleResult[n] * 255.0;

				if (alpha & 0xffffff00)
				{
					if (alpha < 0)
					{
						pParticle->wsColor.a = 0;
					}
					else
					{
						pParticle->wsColor.a = 0xff;
					}
				}
				else
				{
					pParticle->wsColor.a = alpha;
				}
			}

			sm_processAttributeUsingLUTTime = false;




			for (n = 0, pParticle = pFirstParticle; n < pCurrPage->m_numActive; n++, pParticle++)
			{
				fParticleAge = pParticle->wsAge * pParticle->wsLifetimeRcp;

				ASSERTMSG((fParticleAge >= 0.0f) && (fParticleAge <= 1.0f), TString("TFXParticleInstance::UpdateParticles particle age (%f) is out of range (0.0 - 1.0)", fParticleAge));

				if (!(pParticle->flags & 1))
				{
					if (pParticle->flags & 9)
					{ // R36: empty in the original; X360 _d line 1983 holds only the jump over the else.
					}
					else
					{
						if (pLife->m_Flags & 2)
						{

							float reciprocalSqrt = LENGTH_RECIPROCAL(pParticle->wsVel);

							TFXModMapper::SetModAge(pParticle->wsAge);
							TFXModMapper::SetModNormalizedAge(fParticleAge);

							float moveFactor = pLife->m_Velocity.Result() * fScaledTime * reciprocalSqrt;



							pParticle->wsPt += pParticle->wsVel * moveFactor;
						}
						else
						{

							pParticle->wsPt += pParticle->wsVel * aElapsedTime;
						}

						if (pLife->m_Flags & 0x10)
						{
							pParticle->wsPt += vMovementDiff;
						}

						if (pLife->m_Flags & 0x80)
						{
							TVector vNorm(pParticle->wsVel);
							vNorm.Normalize();
							pParticle->normal.Set(vNorm);
						}

						if (pLife->m_Flags & 0x200)
						{
							pParticle->normal.Set(vMovementNorm);
						}
					}
				}
				if (pLife->m_bUseEndColor)
				{
					if (pCreator->m_ColorTableCount == 1)
					{

						float invertAge = 1.0f - fParticleAge;
						pParticle->wsColor.r = static_cast<unsigned char>(pCreator->m_ColorTable[0].r * invertAge + pLife->m_EndColor.r * fParticleAge);
						pParticle->wsColor.g = static_cast<unsigned char>(pCreator->m_ColorTable[0].g * invertAge + pLife->m_EndColor.g * fParticleAge);
						pParticle->wsColor.b = static_cast<unsigned char>(pCreator->m_ColorTable[0].b * invertAge + pLife->m_EndColor.b * fParticleAge);
					}
					else
					{
						tColorPortion = pParticle->wsColorStart * (1.0f / 65535.0f);

						colorTemp = CalcColor(tColorPortion);


						float invertAge = 1.0f - fParticleAge;
						colorTemp.r = colorTemp.r * invertAge + pLife->m_EndColor.r * fParticleAge;
						colorTemp.g = colorTemp.g * invertAge + pLife->m_EndColor.g * fParticleAge;
						colorTemp.b = colorTemp.b * invertAge + pLife->m_EndColor.b * fParticleAge;

						pParticle->wsColor.r = static_cast<unsigned char>(colorTemp.r);
						pParticle->wsColor.g = static_cast<unsigned char>(colorTemp.g);
						pParticle->wsColor.b = static_cast<unsigned char>(colorTemp.b);
					}
				}

				if (applyColorMod)
				{
					if (applyColorMod & 1)
					{
						pParticle->wsColor.r = (pParticle->wsColor.r * colorMod_r) >> 8;
					}
					if (applyColorMod & 2)
					{
						pParticle->wsColor.g = (pParticle->wsColor.g * colorMod_g) >> 8;
					}
					if (applyColorMod & 4)
					{
						pParticle->wsColor.b = (pParticle->wsColor.b * colorMod_b) >> 8;
					}
				}


				if (requiredElements && pParticle->wsColor.a)
				{

					TParticleStream control;

					control.Set(*pParticle);


					if (wireframe)
					{
						control.m_vColor = PARTICLE_STREAM_COLOR(TColor(255, 0, 255, 0));
					}


					vtx2.SetData(&control);
					vtx2.Next();
					m_nRenderedParticleCount++;

					requiredElements--;


					float size = pParticle->wsSize * 0.5;
					TVector pos(pParticle->wsPt);
					TVector posmin = pos - size;
					TVector posmax = pos + size;

					if (posmin.x < minPos.x) minPos.x = posmin.x;
					else if (posmin.x > maxPos.x) maxPos.x = posmin.x;
					if (posmin.y < minPos.y) minPos.y = posmin.y;
					else if (posmin.y > maxPos.y) maxPos.y = posmin.y;
					if (posmin.z < minPos.z) minPos.z = posmin.z;
					else if (posmin.z > maxPos.z) maxPos.z = posmin.z;

					if (posmax.x < minPos.x) minPos.x = posmax.x;
					else if (posmax.x > maxPos.x) maxPos.x = posmax.x;
					if (posmax.y < minPos.y) minPos.y = posmax.y;
					else if (posmax.y > maxPos.y) maxPos.y = posmax.y;
					if (posmax.z < minPos.z) minPos.z = posmax.z;
					else if (posmax.z > maxPos.z) maxPos.z = posmax.z;

					extentsValid = true;
				}
			}
		}

		vtx2.Unlock();


		if (extentsValid)
		{
			TVector center = (maxPos + minPos) * 0.5f;
			TVector corner = maxPos - center;
			m_systemRadius = corner.Length();
			m_systemCenter = center;
		}
	}

	TTimerManager::PopTimer(__FILE__, __LINE__);
}
// Returns true once the effect is in the finished state and its last particle is gone.
bool TFXParticleInstance::IsFinished() const // FUNCTION: SHH 0x11005d20
{
	return TFXInstance::IsFinished() && (m_nLivingParticleCount + m_nNormalLiving == 0);
}
// Changes to the finished state after the given time; living particles are not removed.
void TFXParticleInstance::Finish(float fTimeToFinish) // FUNCTION: SHH 0x11005d70
{
	TFXInstance::Finish(fTimeToFinish);
}
// Returns true while at least one particle of this effect is alive.
bool TFXParticleInstance::HasLivingParticles() const // FUNCTION: SHH 0x11005d90
{
	return (m_nLivingParticleCount + m_nNormalLiving) != 0;
}
// Returns true while the effect is active, about to activate, or still has living particles.
bool TFXParticleInstance::IsActive() const // FUNCTION: SHH 0x11005dc0
{
	ASSERTMSG(GetTemplate().IsPtrValid(), TString("Template does NOT exist/is NOT loaded!  -DAM"));
	return GetState() == FXACTIVE || m_aNextState == FXACTIVATE || m_nLivingParticleCount + m_nNormalLiving > 0;
}
// Removes all particles of this effect at once.
void TFXParticleInstance::FreeDependents() // FUNCTION: SHH 0x11005f10
{
	FreeParticles();
}
// Updates and emits particles; returns how many live. Deactivates if none live and none came for 5 seconds.
int TFXParticleInstance::Tick(float fElapsedTime, const TMatrix4& tmParent, const TVector& vMovementDiff, const TVector& vMovementNorm, bool bPositionDirty) // FUNCTION: SHH 0x11005f30
{
	TFXInstance::Tick(fElapsedTime, tmParent);


	ASSERT(GetTemplate().IsPtrValid());


	TResource<TFXParticleTemplate>& pTemplate = reinterpret_cast<TResource<TFXParticleTemplate>&>(GetTemplate());

	if (m_livingAfterUntriggter)
	{
		switch (pTemplate->GetEmitter().GetLiveUntilUntrigger())
		{
		case 1:
			m_liveUntilUntriggerFakeAge -= fElapsedTime;
			break;
		case 2:
			m_liveUntilUntriggerFakeAge += fElapsedTime;
			break;
		}
		m_liveUntilUntriggerCountdown -= fElapsedTime;
		if (m_liveUntilUntriggerCountdown <= 0.0f)
		{
			Reset(TMatrix4(false));
			ChangeState(FXDEACTIVATE, 0.0f);
			m_livingAfterUntriggter = false;
			m_liveUntilUntriggerCountdown = 0.0f;
			m_liveUntilUntriggerFakeAge = 0.0f;
			return 0;
		}
	}


	const TFXModAttribute& lifespan = pTemplate->m_CreationParams.m_ParticleLifespan;
	const TFXModAttribute& emitter = pTemplate->m_Emitter.GetEmissionRate();
	const float maxLifespan = lifespan.GetMaximum();
	const float maxEmitterRate = emitter.GetMaximum();
	const int emitterCap = pTemplate->m_Emitter.GetEmitCap();
	int maxParticles = static_cast<int>(maxEmitterRate * maxLifespan);

	if (pTemplate->m_CommonParams.m_SystemLifespan <= 0.0f)
	{
		ChangeState(FXDEACTIVATE, 0.0f);
		return 0;
	}

	if (emitterCap && emitterCap < maxParticles)
	{
		maxParticles = emitterCap;
	}
	else if (!maxParticles)
	{
		maxParticles = 1;
	}

	if (m_pParticleGeom && m_pParticleGeom->GetStream(IMMSTREAM_CONTROL).GetElementCount() < maxParticles)
	{
		m_pParticleGeom->MarkForDeletion();
		m_pParticleGeom = 0;
		m_maxNumberOfParticlesAllowed = 0;
	}


	if (!m_pParticleGeom)
	{
		TResource<TRndMaterial> pMaterial = TRndMaterial_Particle::GetMaterial(RND_MATERIAL_PARTICLE_BILLBOARD, RND_PARTICLE_DEPTH_ENABLED, RND_PARTICLE_BLEND_AVERAGE, RND_PARTICLE_SHADER_NORMAL);

		m_pParticleGeom = TRndParticleGeom::Create(pMaterial, (pTemplate->m_ParticleParams.m_Flags & 0x1000) ? 1 : 0, true);
		m_pParticleGeom->GetStream(IMMSTREAM_CONTROL).SetElementCount(static_cast<unsigned short>(maxParticles));
	}



	m_maxNumberOfParticlesAllowed = maxParticles;

	m_pEmitter->UpdateParentMatrix(tmParent);

	m_fTimeSinceLastCreate += fElapsedTime;

	if (bPositionDirty)

		m_miscFlags |= 2;
	else
		m_miscFlags &= ~2;


	TFXParticleCommonParams* pCommon = &pTemplate->m_CommonParams;

	for (int i = 0; i < m_nTickIter; i++)
	{
		unsigned char aState = UpdateState(fElapsedTime);


		pTemplate->m_profile.BeginTick();


		m_Age += fElapsedTime;
		m_NormalizedAge = m_Age / pTemplate->m_CommonParams.m_SystemLifespan;

		if (m_NormalizedAge > 1.0f)

			m_NormalizedAge = 1.0f;

		else if (m_NormalizedAge < 0.0f)

			m_NormalizedAge = 0.0f;



		TFXParticleSim* pSim = pTemplate->m_Simulation;

		while (pSim)
		{
			pSim->Tick(fElapsedTime);
			pSim->SetPosition(tmParent.rl);
			pSim = pSim->Next();
		}


		UpdateParticles(fElapsedTime, EPL_Normal, vMovementDiff, vMovementNorm);
		UpdateParticles(fElapsedTime, EPL_Main, vMovementDiff, vMovementNorm);


		pTemplate->m_profile.EndTick(m_nLivingParticleCount);
		pTemplate->m_profile.BeginEmit();


		int nCreated = 0;

		if (aState == FXACTIVE)
		{
			nCreated = CreateParticles(fElapsedTime, tmParent);



			int nEmitCap = pTemplate->m_Emitter.GetEmitCap();

			if (nEmitCap > 0 && m_TotalParticlesCreated >= nEmitCap && pTemplate->GetEmitter().GetLiveUntilUntrigger() == 0)

				ChangeState(FXDEACTIVATE, 0.0f);


		}

		pTemplate->m_profile.EndEmit(nCreated);

	}

	m_nTickIter = 1;


	int nTotalParticles = m_nLivingParticleCount + m_nNormalLiving;

	if (m_fTimeSinceLastCreate > 5.0f && !nTotalParticles)

		ChangeState(FXDEACTIVATE, 0.0f);


	return nTotalParticles;
}
// Submits the particles for drawing with the template's textures, tints and blending, unless hidden.
int TFXParticleInstance::Render(const TMatrix4& tmCamera, const TMatrix4& tmObject, float fFade, unsigned int groupFlags) // FUNCTION: SHH 0x110068f0
{
	ASSERT(GetTemplate().IsPtrValid());
	TResource<TFXParticleTemplate>& pTemplate = reinterpret_cast<TResource<TFXParticleTemplate>&>(GetTemplate());

	if (m_nRenderedParticleCount < 1 || m_bHidden)
		return 0;


	pTemplate->m_profile.BeginRender();









	int nParticle = 0;


	TParticleRenderAttributes aRenderAttributes;

	aRenderAttributes.m_BlendMode = pTemplate->m_ParticleParams.m_BlendMode;
	aRenderAttributes.m_TextureHandle = pTemplate->GetTexture();
	aRenderAttributes.m_pNormalMap = pTemplate->GetNormalMap();
	aRenderAttributes.m_pHeightMap = pTemplate->GetHeightMap();

	aRenderAttributes.m_SpinCenter = pTemplate->m_ParticleParams.m_SpinOffset * -1.0f;

	aRenderAttributes.m_nTexFrameCount = static_cast<int>(pTemplate->m_ParticleParams.m_TextureFrame.GetMaximum());
	aRenderAttributes.m_nTexFrameCountAcross = static_cast<unsigned char>(pTemplate->m_TextureFrameWidth);
	aRenderAttributes.m_nTexFrameCountDown = static_cast<unsigned char>(pTemplate->m_TextureFrameHeight);


	aRenderAttributes.m_diffuseTint = pTemplate->m_ParticleParams.m_diffuseTint;
	aRenderAttributes.m_specularTint = pTemplate->m_ParticleParams.m_specularTint;
	aRenderAttributes.m_specularPower = pTemplate->m_ParticleParams.m_specularPower;

	aRenderAttributes.m_refractionScale = pTemplate->m_ParticleParams.m_refractionScale;


	aRenderAttributes.m_renderFlags = 0;

	if (pTemplate->m_ParticleParams.m_Flags & 0x10) aRenderAttributes.m_renderFlags |= 0x2;
	if (pTemplate->m_ParticleParams.m_Flags & 0x4) aRenderAttributes.m_renderFlags |= 0x1;
	if (pTemplate->m_ParticleParams.m_Flags & 0x2000) aRenderAttributes.m_renderFlags |= 0x20;
	if (pTemplate->m_ParticleParams.m_Flags & 0x4000) aRenderAttributes.m_renderFlags |= 0x40;
	if (pTemplate->m_ParticleParams.m_Flags & 0x8000) aRenderAttributes.m_renderFlags |= 0x80;

	aRenderAttributes.m_renderFlags |= groupFlags;
	aRenderAttributes.m_fFadeMult = fFade;

	aRenderAttributes.m_pParticleGeom = GetParticleGeom();

	if (m_pPageList)
	{
		aRenderAttributes.m_ParticleCount = m_nRenderedParticleCount;
		aRenderAttributes.m_AlignMode = pTemplate->m_CommonParams.m_OrientMode;

		if (groupFlags & 0x10)
		{
			nParticle += TParticleSynthInterface::GetInterface()->Render(m_systemCenter, m_systemRadius,
				aRenderAttributes, 0, tmCamera, tmObject, TRndScene::GetDefaultWorldListID());
		}
		else
		{
			nParticle += TParticleSynthInterface::GetInterface()->Render(m_systemCenter, m_systemRadius,
				aRenderAttributes, 0, tmCamera, m_tmActive, TRndScene::GetDefaultWorldListID());
		}
	}
	pTemplate->m_profile.EndRender(nParticle);


	return nParticle;
}
// Does nothing.
void TFXParticleInstance::ShowParticleLog() // FUNCTION: SHH 0x11006e00
{

}
// Returns the template's own emitter or the attached mesh or chunk emitter. Can be null.
TFXParticleEmitter* TFXParticleInstance::GetEmitter() // FUNCTION: SHH 0x11006e10
{
	return m_pEmitter;
}






// Adds nothing; an instance has no editor options of its own.
void TFXParticleInstance::GetOptionsList(TOptionsList& aOptionsList) // FUNCTION: SHH 0x11006e30
{

}




// Empties every page and puts all of them on the free list. Particle lists that still point into the pages are
// not updated.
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
// FUNCTION: SHH 0x1100a510 ??0TFXParticleEmitterObject@@QAE@ABV0@@Z
// FUNCTION: SHH 0x1100a610 ??0TFXParticleEmitter@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1100a950 ??4TParticle@@QAEAAU0@ABU0@@Z
// Returns all pages of a particle list to the free list and leaves the list empty.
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
// Marks the particle geometry for deletion and forgets it; the next Tick creates a new one.
inline void TFXParticleInstance::CleanUpParticleGeom()
{
	if (m_pParticleGeom)
	{
		m_pParticleGeom->MarkForDeletion();
		m_pParticleGeom = 0;
	}
}




// Returns a copy of the emitter settings, not the emitter itself.
inline TFXParticleEmitterObject TFXParticleTemplate::GetEmitter() // FUNCTION: SHH 0x1100a4d0
{
	return m_Emitter;
}
// FUNCTION: SHH 0x1100aa70 ??C?$TResource@UTFXParticleTemplate@@@@QAEPAUTFXParticleTemplate@@XZ // The shared resource operator currently resolves to another object. Its lane-owned emission is still open.
