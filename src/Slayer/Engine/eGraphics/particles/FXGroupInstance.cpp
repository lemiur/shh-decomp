// include: c:\slayer\PC
#include "RenderAPI.h"
#include "Slayer\Standard\StdHashString.h"
#include "FXGroupInstance.h"
#include "FXGroupTemplate.h"
#include "FXInstance.h"
#include "FXInstanceManager.h"
#include "RndParticleInterface.h"
#include "../Geometry/RndParticleGeom.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../StdGlobal/StdGlobalParticleEvents.h"
#include "StdSimple.h"
#include "StdDynArray.hpp"
#include "../../../StdGlobal/StdGlobalParams.h"
#include "StdAssert.h"
#include "FXModulatorManager.h"
#include "FXParticleInstance.h"
#include "FXParticleEmitterObject.h"
#include "FXMeshInstance.h"
#include "FXParticleCollisionSim.h"
namespace { enum { MOD_PROGRAM_COUNT = 4 }; }
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
// GLOBAL: SHH 0x11dfc8c8
short TParticleGroupAssetTrack::s_dTemplate[24];
// GLOBAL: SHH 0x11dfc8f8
int TParticleGroupAssetTrack::s_nTemplate;
// GLOBAL: SHH 0x11dfc8fc
bool TParticleGroupAssetTrack::s_Processing = false;
// GLOBAL: SHH 0x11dfc8fd
bool TParticleGroupAssetTrack::s_done = false;
// GLOBAL: SHH 0x11dfc900
const char* TParticleGroupAssetTrack::s_pGroup = 0;










#include "TOptionsList.h"
#include "TOption.h"
#include "rndParticleSynthImplement.h"
#include "../Helpers/Rnd3DPrim.h"
// FXParticleInstance.h in the X360 PDB. RenderSetup is the only known caller.
inline void TFXParticleInstance::GetDimensions(TVector& center, float& radius)
{
	center = m_systemCenter;
	radius = m_systemRadius;
}

TArray<TString> TFXGroupInstance::m_strMessages;
TArray<TString> TFXGroupInstance::m_strSubMessages;
TArray<TString*> TParticleGroupAssetTrack::s_dTemplateName; // GLOBAL: SHH 0x11dfce44
THashString<short, 101> TParticleGroupAssetTrack::s_hLookupTemplate; // GLOBAL: SHH 0x11dfcc80
THashString<TParticleGroupAssetTrack::TEntryGroup*, 101> TParticleGroupAssetTrack::s_hGroup; // GLOBAL: SHH 0x11dfcab8
THashString<TParticleGroupAssetTrack::TEntryGroup*, 101> TParticleGroupAssetTrack::s_hId; // GLOBAL: SHH 0x11dfc910
TIDString TParticleGroupAssetTrack::s_pID; // GLOBAL: SHH 0x11dfc904


// Starts disabled and without a template, at normal size and full opacity, with an empty render group.
TFXGroupInstance::TFXGroupInstance() // FUNCTION: SHH 0x10fee4a0
	: m_bEnabled(false), m_boundWarningIssued(false), m_aState(PEM_NONE), m_bAxisRender(false), m_fAxisSize(100.0f), m_bDebugSphere(false), m_bHasLivingParticles(false), m_fGroupScale(1.0f), m_alwaysTickOffscreen(false), m_pMatrixSeries(0), m_numMatrices(0), m_bUseUIList(false), m_bRenderAlways(false), m_fGroupAlphaMultiplier(1.0f), m_fGroupAlphaAdd(0.0f), m_skipMatrixSeriesCallback(false)
{
	ClearInstanceState();
	Reset();
	m_pFxGroup = new TRndParticleGroup;
	m_pFxGroup->Clear();

}
// Frees all effects of the group and marks the render group for deletion.
TFXGroupInstance::~TFXGroupInstance() // FUNCTION: SHH 0x10fee6a0
{
	Clear();
	m_pFxGroup->MarkForDeletion();
	m_pFxGroup = 0;

}
// Frees all effects of the group, resets the ages and modulators, and empties the render group.
void TFXGroupInstance::Clear() // FUNCTION: SHH 0x10fee750
{
	for (int i = 0, iTotal = m_dInstanceArray.Length(); i < iTotal; ++i)

	{
		if (m_dInstanceArray[i])
		{
			TFXEffectsInstanceManager::FreeDynamicInstance(m_dInstanceArray[i]);
			m_dInstanceArray[i] = 0;
		}
	}
	Reset();

	m_dInstanceArray.Clear();
	if (m_pFxGroup)
		m_pFxGroup->Clear();
}
// Resets every effect to its start, and the four programmable modulators to 1 and the ages to 0.
void TFXGroupInstance::Reset() // FUNCTION: SHH 0x10fee800
{
	m_aState = PEM_NONE;

	for (int i = 0, iTotal = m_dInstanceArray.Length(); i < iTotal; ++i)
	{
		if (m_dInstanceArray[i])
		{
			TMatrix4 tmReset(false); // R36: The original skips initializing the matrix passed to Reset.
			m_dInstanceArray[i]->Reset(tmReset);
		}
	}

	for (int i = 0; i < int(sizeof(m_fProgramMod) / sizeof(m_fProgramMod[0])); ++i)
		m_fProgramMod[i] = 1.0f;


	m_Age = 0.0f;
	m_OldAge = 0.0f;
}
// Loads the particle group that this instance is set to, and its templates, ahead of time.
void TFXGroupInstance::PreCache() // FUNCTION: SHH 0x10fee900
{
	IStandard->base.pIF->Res()->PreCache(m_strGroupName, RESOURCETYPE_PARTICLE_GROUP, 0);
	PreCache(*m_strGroupName, m_id);
}
// Loads the group and starts it with the creation event. Clears bSleep if the group also runs offscreen.
bool TFXGroupInstance::Init(float fParticleCollisionDistanceScale, bool& bSleep) // FUNCTION: SHH 0x10fee990
{
	bool bSuccess = false;
	TFXParticleCollisionSim::sm_fCollisionDistanceScale = fParticleCollisionDistanceScale;
	if (IEngine()->pStaticParams && IEngine()->pStaticParams->logMemory)
		TParticleGroupAssetTrack::Begin_ID(m_id, *m_strGroupName);

	IStandard->base.pIF->Res()->SuspendStreamGroup(true);
	IStandard->base.pIF->Res()->Push_DepartmentWarningCategory(WARNING_FXArt);
	TResource<TFXGroupTemplate> paGroup = TParticleSynthInterface::GetInterface()->Group_Lock(*m_strGroupName);
	if (paGroup.IsPtrValid())
	{
		bSuccess = SetGroupTemplate(paGroup);
		if (bSuccess)
		{
			if (paGroup->CanTickOffscreen() || m_alwaysTickOffscreen)
				bSleep = false;
			SendEvent(TFXEvent(PEM_CREATION));
		}
	}
	else
	{
		Warning(WARNING_FXArt, TString("TFXGroupInstance::Init() - Unable to lock resource: '%s', exiting Init with FALSE", *m_strGroupName));
	}
	IStandard->base.pIF->Res()->Pop_DepartmentWarningCategory();
	if (IEngine()->pStaticParams && IEngine()->pStaticParams->logMemory)
		TParticleGroupAssetTrack::End();
	IStandard->base.pIF->Res()->SuspendStreamGroup(false);
	return bSuccess;
}


















// Removes all living particles at once. The effects themselves are not stopped, so they can emit new ones.
void TFXGroupInstance::KillParticles() // FUNCTION: SHH 0x10feecc0
{
	if (GetGroupTemplate().IsPtrValid() && m_bHasLivingParticles)
	{
		for (int i = 0; i < m_dInstanceArray.Length(); ++i)
		{
			if (m_dInstanceArray[i])
				m_dInstanceArray[i]->FreeDependents();
		}
		m_bHasLivingParticles = false;
	}






}
// Advances the group, unless the particleSynth option is off or no template is set. bOnScreen is ignored.
void TFXGroupInstance::Tick(float fElapsed, bool bOnScreen, const TMatrix4& ptmParent, const TVector& vMovementDiff, const TVector& vMovementNorm, bool bPositionDirty) // FUNCTION: SHH 0x10feed80
{
	if (IEngine()->pDynamicParams && !IEngine()->pDynamicParams->conRenderOptions.particleSynth)
		return;

	if (!m_paGroup.IsPtrValid())
		return;

	DoTick(fElapsed, ptmParent, vMovementDiff, vMovementNorm, bPositionDirty);
}



























// Runs nCount ticks of fElapsed seconds each at once, as if the group had already been playing.
void TFXGroupInstance::PreTick(float fElapsed, int nCount, const TMatrix4& ptmParent, const TVector& vMovementDiff, const TVector& vMovementNorm, bool bPositionDirty) // FUNCTION: SHH 0x10feee20
{
	for (int i = 0; i < nCount; ++i)
		DoTick(fElapsed, ptmParent, vMovementDiff, vMovementNorm, bPositionDirty);


}
// Frees all effects but remembers which ones existed, so that Instance_Restore() can create them again.
void TFXGroupInstance::Instance_Release() // FUNCTION: SHH 0x10feee70
{
	ClearInstanceState();
	for (int i = 0, iTotal = m_dInstanceArray.Length(); i < iTotal; ++i)
	{
		if (m_dInstanceArray[i])
		{
			SetInstanceState(i);
			TMatrix4 tmReset(false); // R36: The original skips initializing the matrix passed to Reset.
			m_dInstanceArray[i]->Reset(tmReset);
			TFXEffectsInstanceManager::FreeDynamicInstance(m_dInstanceArray[i]);
			m_dInstanceArray[i] = 0;

		}
	}
}
void TFXGroupInstance::Instance_Restore() // FUNCTION: SHH 0x10feef80
{
	TFXEventMapper* pEventMap;

	for (int ii = 0, iTotal = m_dInstanceArray.Length(); ii < iTotal; ++ii)
	{
		if (!m_dInstanceArray[ii] && IsInstanceState(ii))
		{
			pEventMap = GetGroupTemplate()->GetEventMapper(ii);
			if (pEventMap && pEventMap->m_pTemplate.IsPtrValid())
			{
				m_dInstanceArray[ii] = TFXEffectsInstanceManager::AllocDynamicInstance(pEventMap->m_pTemplate);
				Update_DynamicInstance(m_dInstanceArray[ii], pEventMap);
			}
		}
	}

	ClearInstanceState();
}

// Stores a list of matrices (not a copy) for SetupMatrixSeries(), which nothing calls; so it has no effect.
void TFXGroupInstance::SetMatrixSeries(TMatrix4* pMatrixList, int numMatrices) // FUNCTION: SHH 0x10fef0b0
{
	m_pMatrixSeries = pMatrixList;
	m_numMatrices = numMatrices;
}
// Passes the matrix list, if there is one, to the particle renderer. Always returns true.
bool TFXGroupInstance::SetupMatrixSeries() // FUNCTION: SHH 0x10fef0e0
{
	if (m_numMatrices <= 0)
		return true;
	TParticleSynthInterface::GetInterface()->SetMatrixSeries(m_pMatrixSeries, m_numMatrices);
	return true;


}

// Draws the effects, faded by camera distance and angle; draws nothing when they are fully faded out.
void TFXGroupInstance::RenderSetup(bool bDrawBoundSphere, const TMatrix4& tmCamera, const TMatrix4& tmObject, bool bRenderParticleAxis, float fParticleAxisSize) // FUNCTION: SHH 0x10fef140
{
	if (IEngine()->pDynamicParams && !IEngine()->pDynamicParams->conRenderOptions.particleSynth)
		return;

	if (m_paGroup.IsPtrValid())
	{

		if (bDrawBoundSphere && m_boundSphere.m_radius != 0.0f)
		{
			TMatrix4 tmPosition(true);
			tmPosition.rl = TVector(m_boundSphere.m_center);
			TRnd3DPrim::Sphere(tmPosition, m_boundSphere.m_radius, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), 5, 5, true, false, -1);
		}


		TParticleRenderAttributes aRenderAttribs; // The original constructs the attributes without using them.




		float fCameraDistanceFade = 1.0f;
		float fCameraAngleFade = 1.0f;
		float fFadeNear = 1.0f;
		float fFadeFar = 1.0f;
		bool bFade = false;


		for (int i = 0, iTotal = m_dInstanceArray.Length(); i < iTotal; ++i)
		{
			if (m_dInstanceArray[i])
			{
				TFXParticleInstance* pPartInst = rtti_cast<TFXParticleInstance>(m_dInstanceArray[i]);
				if (pPartInst)
				{
					float r = 0.0f;
					TVector center;
					pPartInst->GetDimensions(center, r);
					if (GetBoundSphereRadius() < r)
					{
						m_boundSphere.m_radius = r;
					}
				}
			}
		}

		switch (m_paGroup->GetFadeDistance())
		{
		case EPF_Near:
			{
				fFadeNear = m_boundSphere.m_radius * 0.1f;
				fFadeFar = m_boundSphere.m_radius * 0.5f;
				bFade = true;
				break;
			}
		case EPF_Med:
			{
				fFadeNear = m_boundSphere.m_radius * 0.5f;
				fFadeFar = m_boundSphere.m_radius * 1.5f;
				bFade = true;
				break;
			}
		case EPF_Far:
			{
				fFadeNear = m_boundSphere.m_radius * 1.5f;
				fFadeFar = m_boundSphere.m_radius * 3.0f;
				bFade = true;
				break;
			}
		default:
			{
				fCameraDistanceFade = 1.0f;
				bFade = false;
			}
		}

		TVector vCamObjVector;
		vCamObjVector = tmCamera.rl - tmObject.rl;

		if (bFade)
		{
			float fDist = vCamObjVector.Length();

			float fRange = fFadeFar - fFadeNear;
			float fPos = fDist - fFadeNear;

			fCameraDistanceFade = fPos / fRange;
			if (fCameraDistanceFade > 1.0f) fCameraDistanceFade = 1.0f;
			if (fCameraDistanceFade < 0.0f) fCameraDistanceFade = 0.0f;
		}

		enum { CAMERA_ANGLE_FADE = 8, CAMERA_PULL = 16 };
		if (m_paGroup->IsFlagged(CAMERA_ANGLE_FADE))
		{
			float fTheta = MACos(vCamObjVector.Normal() ^ tmObject.ry);

			float fMappedAngle = fTheta - 65.0f * 0.017453292f;
			// The original keeps the multiply by 1.0f; the X360 build has it too.
			fCameraAngleFade = 1.0f - fMappedAngle * 1.0f / (90.0f * 0.017453292f - 65.0f * 0.017453292f);

			if (fCameraAngleFade > 1.0f) fCameraAngleFade = 1.0f;
			if (fCameraAngleFade < 0.0f) fCameraAngleFade = 0.0f;
		}

		fCameraDistanceFade *= fCameraAngleFade;
		fCameraDistanceFade = fCameraDistanceFade * m_fGroupAlphaMultiplier + m_fGroupAlphaAdd;




		ASSERTMSG((fCameraDistanceFade >= 0.0f) && (fCameraDistanceFade <= 1.0f), TString("0.0f < fFade < 1.0f"));

		if (fCameraDistanceFade <= 0.0f)
			return;

		bool bRenderAxis = m_bAxisRender;

		if (bRenderParticleAxis)
		{
			bRenderAxis = true;
			m_fAxisSize = fParticleAxisSize;
		}

		if (bRenderAxis)
		{
			TMatrix4 tmAxis(tmObject);

			tmAxis.rx *= -1.0f;
			tmAxis.ry *= -1.0f;
			tmAxis.rz *= -1.0f;
			tmAxis.rl = tmObject.rl;

			TRnd3DPrim::Matrix(tmObject, m_fAxisSize, 1.0f);
			TRnd3DPrim::Matrix(tmAxis, m_fAxisSize, 0.25f);
		}

		int nGroupFlags = 0; // Unused here: the three-argument Render passes no group flags.

		TMatrix4 tmObjectCopy(tmObject);

		if (m_paGroup->IsFlagged(CAMERA_PULL))
		{
			vCamObjVector *= m_paGroup->GetPullDistance();
			tmObjectCopy.rl += vCamObjVector;
		}

		m_pFxGroup->Clear();

		int numTemplates = m_dInstanceArray.Length(); // Unused: the loop below reads the length again.

		TParticleSynthSlayerInterface::SetParticleGroup(m_pFxGroup);

		for (int i = 0, iTotal = m_dInstanceArray.Length(); i < iTotal; ++i)
		{
			if (m_dInstanceArray[i])
				m_dInstanceArray[i]->Render(tmCamera, tmObjectCopy, fCameraDistanceFade);
		}

		if (!m_pFxGroup->m_renderListFlags.Flags())
		{
			if (m_pFxGroup->m_particle[0].Length() && !m_paGroup->UseUIList())
				m_pFxGroup->AddToRenderList(TRndScene::GetDefaultWorldListID());
			else if (m_pFxGroup->m_particle[0].Length() && m_paGroup->UseUIList())
				m_pFxGroup->AddToRenderList(TRndScene::GetDefaultScreenFXListID());
		}
		TParticleSynthSlayerInterface::SetParticleGroup(0);
		TParticleSynthInterface::GetInterface()->SetMatrixSeries(0, 0);















	}
}
void TFXGroupInstance::SetBoundSpherePosition(const TVector& vPos) // FUNCTION: SHH 0x10ff00d0
{
	m_boundSphere.m_center = TVectorP(vPos);
}
// Sets the radius of the bounding sphere; RenderSetup() enlarges it when an effect has grown beyond it.
void TFXGroupInstance::SetBoundSphereRadius(float fRad) // FUNCTION: SHH 0x10ff0120
{
	m_boundSphere.m_radius = fRad;
}
// Adds to the age, applies the programmable modulators and ticks all effects. Returns 0 if no time passed.
int TFXGroupInstance::DoTick(float fElapsed, const TMatrix4& ptmParent, const TVector& vMovementDiff, const TVector& vMovementNorm, bool bPositionDirty) // FUNCTION: SHH 0x10ff0140
{
	if (fElapsed == 0.0f)
		return 0;
	int result = 1;
	int nParticles = 0;
	m_Age += fElapsed;
	for (int i = 0; i < MOD_PROGRAM_COUNT; ++i)
		TFXModulatorManager::SetProgrammableModulator(i, m_fProgramMod[i]);
	{
		int iEffect = 0;
		const int nEffects = m_dInstanceArray.Length();
		for (; iEffect < nEffects; ++iEffect)
		{
			if (m_dInstanceArray[iEffect])
			{
				switch (m_dInstanceArray[iEffect]->GetType())
				{
				case FXPARTICLE:
					nParticles += static_cast<TFXParticleInstance*>(m_dInstanceArray[iEffect])->Tick(fElapsed, ptmParent, vMovementDiff, vMovementNorm, bPositionDirty);
					break;
				case FXMESH:
					nParticles += m_dInstanceArray[iEffect]->Tick(fElapsed, ptmParent);
					break;
				case FXSTRIP:
					nParticles += m_dInstanceArray[iEffect]->Tick(fElapsed, ptmParent);
					break;
				}
			}
		}
	}
	if (nParticles > 0)
		m_bHasLivingParticles = true;
	else
		m_bHasLivingParticles = false;
	return result;
}








// Unlocks the group template and the effect templates in the resource manager and lets go of the group. Does
// nothing without startup parameters or a template.
void TFXGroupInstance::UnLock() // FUNCTION: SHH 0x10ff0330
{
	if (IEngine()->pStaticParams && m_paGroup.IsPtrValid())
	{
		TFXEventMapper* pEventMapper = 0;
		for (int i = 0, iTotal = m_paGroup->GetEventMapperCount(); i < iTotal; ++i)
		{
			pEventMapper = m_paGroup->GetEventMapper(i);
			if (pEventMapper)
			{
				if (pEventMapper->m_pTemplate.IsPtrValid())
				{






					bool ret = IStandard->base.pIF->Res()->Unlock(pEventMapper->m_pTemplate.m_pResBase, false, false);
					ASSERT(ret);
				}
			}
		}

		bool ret = IStandard->base.pIF->Res()->Unlock(m_paGroup.m_pResBase, false, false);
		ASSERT(ret);
		m_paGroup = 0;
	}
}
bool TFXGroupInstance::PreCache(const char* pszFilename, const TIDString& pszKey) // FUNCTION: SHH 0x10ff04f0
{
	bool bSuccess = true;
	if (IEngine()->pStaticParams && IEngine()->pStaticParams->logMemory)
		TParticleGroupAssetTrack::Begin_ID(pszKey, pszFilename);

	IStandard->base.pIF->Res()->SuspendStreamGroup(true);
	TResource<TFXGroupTemplate> paGroup = TParticleSynthInterface::GetInterface()->Group_Lock(pszFilename);
	if (!paGroup.IsPtrValid())
	{
		if (!IEngine()->bSlayEd)
			Warning(WARNING_FXArt, TString("Unable to precache group '%s' (referred to by key '%s')", pszFilename, *pszKey.ToString()));
		bSuccess = false;
	}
	else
	{
		TFXEventMapper* pEventMapper = 0;
		for (int i = 0, iTotal = paGroup->GetEventMapperCount(); i < iTotal; ++i)
		{
			pEventMapper = paGroup->GetEventMapper(i);
			if (pEventMapper)
			{
				pEventMapper->m_pTemplate = TParticleSynthInterface::GetInterface()->Template_Lock(*pEventMapper->m_strTemplateName, pEventMapper->m_aTemplateType);
				if (pEventMapper->m_pTemplate.IsPtrValid())
				{
					pEventMapper->m_pTemplate->SetName(*pEventMapper->m_strTemplateName);
					if (IEngine()->pStaticParams)
						pEventMapper->m_pTemplate->PreCache();
				}
			}
		}
	}

	if (IEngine()->pStaticParams && IEngine()->pStaticParams->logMemory)
		TParticleGroupAssetTrack::End();
	IStandard->base.pIF->Res()->SuspendStreamGroup(false);
	return bSuccess;
}














// Tells all effects to finish without delay. Living particles are not removed. A mesh effect loses its model at
// once instead, and IsFinished() never becomes true for it.
void TFXGroupInstance::SendEvent_Finish() // FUNCTION: SHH 0x10ff08a0
{
	for (int i = 0, iTotal = m_dInstanceArray.Length(); i < iTotal; ++i)
	{
		if (m_dInstanceArray[i])
			m_dInstanceArray[i]->Finish(0.0f);
	}


}
// Resets all effects and the age of the group; the programmable modulators keep their values.
void TFXGroupInstance::SendEvent_Reset() // FUNCTION: SHH 0x10ff0920
{
	for (int i = 0, n = m_dInstanceArray.Length(); i < n; ++i)
	{
		if (m_dInstanceArray[i])
		{
			TMatrix4 tmIdentity(false);
			m_dInstanceArray[i]->Reset(tmIdentity);
		}
	}
	m_Age = 0.0f;
	m_OldAge = 0.0f;
}
void TFXGroupInstance::ActivateParticleInstance(int iInstance, TFXEventMapper* pEventMapper) // FUNCTION: SHH 0x10ff09e0
{
	if (!m_dInstanceArray[iInstance])
	{
		if (pEventMapper->m_pTemplate.GetResourceBase()->GetName().ToUlong() == 0xd5499462)
		{
			// Original debug breakpoint guard preserved for /Od frame parity.
			int nBreak = 1;
		}
		m_dInstanceArray[iInstance] = TFXEffectsInstanceManager::AllocDynamicInstance(pEventMapper->m_pTemplate);
		Update_DynamicInstance(m_dInstanceArray[iInstance], pEventMapper);
	}
	if (m_dInstanceArray[iInstance])
	{
		m_dInstanceArray[iInstance]->ChangeState(TFXInstance::FXACTIVATE, pEventMapper->m_Start.m_fTime);
	}
}
void TFXGroupInstance::SendEvent(const TFXEvent& aEvent) // FUNCTION: SHH 0x10ff0b10
{
	bool bCreated = false;
	m_aState = aEvent.m_msg;
	if (!m_paGroup.IsPtrValid())
		return;
	TFXEventMapper* pEventMap = 0;
	switch (m_aState)
	{
		case PEM_FINISH:
			SendEvent_Finish();
			break;
		case PEM_RESET:
			SendEvent_Reset();
			break;
		case PEM_CREATION:
			bCreated = true;
		default:
			for (int i = 0, iTotal = m_dInstanceArray.Length(); i < iTotal; ++i)
			{
				pEventMap = m_paGroup->GetEventMapper(i);
				if (pEventMap && pEventMap->m_pTemplate.IsPtrValid())
				{
					if (m_aState == pEventMap->m_Start.m_nMsg)
					{
						switch (pEventMap->m_Start.m_nMsg)
						{
							case PEM_COLLISIONBOUNCE:
							case PEM_COLLISIONSTICK:
								if ((pEventMap->m_Start.m_nSubMsg & 1) || (pEventMap->m_Start.m_nSubMsg & aEvent.m_subMsg))
									ActivateParticleInstance(i, pEventMap);
								break;
							case PEM_IMPACT:
								if ((pEventMap->m_Start.m_nSubMsg & 1) || (pEventMap->m_Start.m_nSubMsg & aEvent.m_subMsg))
									ActivateParticleInstance(i, pEventMap);
								break;
							default:
								ActivateParticleInstance(i, pEventMap);
								break;
						}
					}

					if (m_dInstanceArray[i])
					{
						if (m_aState == pEventMap->m_Stop.m_nMsg)
						{
							switch (pEventMap->m_Stop.m_nMsg)
							{
								case PEM_COLLISIONBOUNCE:
								case PEM_COLLISIONSTICK:
									// Original reads m_Start sub-message and time here.
									if ((pEventMap->m_Start.m_nSubMsg & 1) || (pEventMap->m_Start.m_nSubMsg & aEvent.m_subMsg))
										m_dInstanceArray[i]->ChangeState(TFXInstance::FXDEACTIVATE, pEventMap->m_Start.m_fTime);
									break;
								case PEM_IMPACT:
									if ((pEventMap->m_Stop.m_nSubMsg & 1) || (pEventMap->m_Stop.m_nSubMsg & aEvent.m_subMsg))
										m_dInstanceArray[i]->ChangeState(TFXInstance::FXDEACTIVATE, pEventMap->m_Stop.m_fTime);
									break;
								default:
									m_dInstanceArray[i]->ChangeState(TFXInstance::FXDEACTIVATE, pEventMap->m_Stop.m_fTime);
									break;
							}
						}

						if (m_aState == pEventMap->m_Drop.m_nMsg)
						{
							TMatrix4 tmIdentity(false);
							m_dInstanceArray[i]->Reset(tmIdentity);
							m_dInstanceArray[i]->SetLockInstanceTime(pEventMap->m_Drop.m_fTime);
						}
					}
				}
			}
			break;
	}

	switch (m_aState)
	{
		case PEM_CREATION:
			SendEvent(TFXEvent(PEM_IDLE));
			SendEvent(TFXEvent(PEM_TIME));
		case PEM_UNTRIGGER:
			SendEvent(TFXEvent(PEM_IDLE));
			break;
		case PEM_TRIGGER:
			SendEvent(TFXEvent(PEM_TIME));
			break;
	}
}

























// Returns whether all effects have finished. Also true when the group has no template or no effects.
bool TFXGroupInstance::IsFinished() // FUNCTION: SHH 0x10ff1120
{
	bool bFinished = true;
	if (!GetGroupTemplate().IsPtrValid())
		return bFinished;
	for (int i = 0, iTotal = m_dInstanceArray.Length(); i < iTotal; ++i)
	{
		if (m_dInstanceArray[i])
			bFinished = m_dInstanceArray[i]->IsFinished();
		if (!bFinished)
			break;
	}
	return bFinished;










}
// Returns whether any effect is active; bFreeInactive also frees the inactive ones, except strips.
bool TFXGroupInstance::IsActive(bool bFreeInactive) // FUNCTION: SHH 0x10ff11e0
{
	if (!m_paGroup.IsPtrValid())
		return false;
	bool bActive = false;
	if (IEngine()->pStaticParams)
	{
		for (int i = 0, iTotal = m_dInstanceArray.Length(); i < iTotal; ++i)
		{
			if (m_dInstanceArray[i])
			{
				if (m_dInstanceArray[i]->IsActive())
					bActive = true;
				else if (m_dInstanceArray[i]->GetType() != FXSTRIP && bFreeInactive)
				{
					m_dInstanceArray[i]->Finish(0.0f);
					TFXEffectsInstanceManager::FreeDynamicInstance(m_dInstanceArray[i]);
					m_dInstanceArray[i] = 0;
				}
			}
		}
	}
	else
	{
		for (int i = 0, iTotal = m_dInstanceArray.Length(); i < iTotal; ++i)
		{
			if (m_dInstanceArray[i])
			{
				if (m_dInstanceArray[i]->IsActive())
				{
					if (m_dInstanceArray[i]->GetTemplate().IsPtrValid())
						bActive = true;
				}
				else if (m_dInstanceArray[i]->GetType() != FXSTRIP && bFreeInactive)
				{
					TFXEffectsInstanceManager::FreeDynamicInstance(m_dInstanceArray[i]);
					m_dInstanceArray[i] = 0;
				}
			}
		}
	}
	return bActive;
}














// Sets the group template and loads everything that it needs. Returns false when the template is not valid or
// contains no effects.
bool TFXGroupInstance::SetGroupTemplate(TResource<TFXGroupTemplate>& pGroup) // FUNCTION: SHH 0x10ff14a0 // The group handle's inlined validity check has a different receiver frame.
{
	m_paGroup = pGroup;
	if (!GetGroupTemplate().IsPtrValid())
		return false;
	m_paGroup->BindMappersToParents();
	return CacheTemplatesAndInstantiateInstances();



}
// Loads the effect templates of the group; strips always fail to load. Effects are created later by events.
bool TFXGroupInstance::CacheTemplatesAndInstantiateInstances() // FUNCTION: SHH 0x10ff1510
{
	if (!m_paGroup.IsPtrValid())
		return false;
	Clear();
	int nModCount = m_paGroup->GetEventMapperCount();
	if (!nModCount)
		return false;
	TResource<TFXTemplate> pTemplate;
	bool containsParticles = false;
	bool success = true;
	TFXEventMapper* pMap = 0;
	for (int i = 0; i < nModCount; ++i)
	{
		pMap = m_paGroup->GetEventMapper(i);
		if (pMap)
		{
			pTemplate = TParticleSynthInterface::GetInterface()->Template_Lock(*pMap->GetTemplateName(), pMap->m_aTemplateType);
			if (pTemplate.IsPtrValid())
			{
				pMap->m_pTemplate = pTemplate;
				pMap->m_pTemplate->SetName(*pMap->GetTemplateName());
				pTemplate->PreCache();
				pTemplate->SetLoaded(true);
				TFXInstance* pInst = 0;
				if (pTemplate->GetType() == FXSTRIP)
				{
					pInst = TFXEffectsInstanceManager::AllocDynamicInstance(pTemplate);
					if (!Update_DynamicInstance(pInst, pMap))
						Warning(WARNING_FXArt, toString());
				}
				else
				{
					pInst = 0;
					if (pTemplate->GetType() == FXPARTICLE)
						containsParticles = true;
				}
				m_dInstanceArray.Add(pInst);
			}
			else
			{
				m_dInstanceArray.Add(0);
				if (!IEngine()->bSlayEd)
				{
					Warning(WARNING_FXArt, TString("TFXGroupInstance::CacheTemplatesAndInstantiateInstances() - Failed to successfully load template '%s' (%s)!",
						*pMap->GetTemplateName(), TParticleSynthInterface::GetTypeName(pMap->m_aTemplateType)));
				}
			}
		}
	}
	if (containsParticles)
		m_pFxGroup->SetLength(m_dInstanceArray.Length());
	return success;
}














// Makes each particle effect that names a parent mesh emit its particles from that mesh. Both effects must
// already exist; others are skipped.
void TFXGroupInstance::Attach_InternalMeshes() // FUNCTION: SHH 0x10ff18e0
{
	if (!m_paGroup.IsPtrValid())
		return;
	int iTotal = m_paGroup->GetEventMapperCount();
	int iParentMesh = -1;
	if (m_dInstanceArray.Length() != iTotal)
		Warning(WARNING_FXArt, TString("Invalid number of instances for template '%s'!  %s (Make sure all listed templates exist!)", *m_strGroupName, *toString()));
	TFXEventMapper* pEventMap = 0;
	for (int i = 0; i < iTotal; ++i)
	{
		pEventMap = m_paGroup->GetEventMapper(i);
		if (pEventMap)
		{
			if (pEventMap->GetTemplateType() == FXPARTICLE)
			{
				if (!pEventMap->m_strParentMesh.IsEmpty())
				{
					int iParent = m_paGroup->FindEventMapperNamed(pEventMap->m_strParentMesh, FXMESH);
					if (iParent >= 0 && iParent < iTotal)
					{
						if (m_dInstanceArray[iParent] && m_dInstanceArray[iParent]->GetType() == FXMESH)
						{
							TFXParticleInstance* pParticle = static_cast<TFXParticleInstance*>(m_dInstanceArray[i]);
							if (pParticle)
								pParticle->SetMesh(static_cast<TFXMeshInstance*>(m_dInstanceArray[iParent]));
						}
					}
				}
			}
		}
	}
}






// Frees one effect and removes its slot, which moves the later effects down by one. Returns false when the slot
// is empty or does not exist.
bool TFXGroupInstance::RemoveInstance(int nIdx) // FUNCTION: SHH 0x10ff1c00
{
	bool bRemoved = false;

	if (nIdx >= 0 && nIdx < m_dInstanceArray.Length() && m_dInstanceArray[nIdx])
	{

		TFXEffectsInstanceManager::FreeDynamicInstance(m_dInstanceArray[nIdx]);
		bRemoved = m_dInstanceArray.Remove(nIdx);
	}



	return bRemoved;
}
// Applies the offsets of the event mappers to the running effects; warns if their numbers differ.
void TFXGroupInstance::UpdateOffsets() // FUNCTION: SHH 0x10ff1c80
{
	if (m_paGroup.IsPtrValid())
	{
		TFXEventMapper* pEventMapper = 0;
		int total = m_paGroup->GetEventMapperCount();
		if (total == m_dInstanceArray.Length())
		{
			for (int i = 0; i < total; ++i)
			{
				if (m_dInstanceArray[i])
				{
					pEventMapper = m_paGroup->GetEventMapper(i);
					if (pEventMapper)
					{
						pEventMapper->UpdateOffset();
						m_dInstanceArray[i]->SetOffset(&pEventMapper->m_tmOffset);
					}
				}
			}
		}
		else
		{
			Warning(WARNING_FXArt, TString("TFXGroupInstance::UpdateOffsets() Failed.  '%s' - Mappers: %d  Instances: %d", m_paGroup->GetName(), total, m_dInstanceArray.Length()));
		}
	}
}






// Returns the effect at an index, or 0 when the index is out of range or the effect has not been started.
TFXInstance* TFXGroupInstance::GetInstance(int nIdx) // FUNCTION: SHH 0x10ff1e60
{
	if (nIdx >= 0 && nIdx < m_dInstanceArray.Length())
		return m_dInstanceArray.At(nIdx);
	return 0;



}


// Sets one of the four values, 0 to 3, through which code can control the attributes of the effects. It takes
// effect at the next tick.
void TFXGroupInstance::SetProgrammableModulator(int nModIndex, float fValue) // FUNCTION: SHH 0x10ff1ea0
{
	ASSERTMSG(nModIndex < MOD_PROGRAM_COUNT, TString("TFXGroupInstance::SetProgrammableModulator(nModIndex = %d) is out of bounds!  Valid range is 0..%d", nModIndex, MOD_PROGRAM_COUNT));
	m_fProgramMod[nModIndex] = fValue;
}
// Sets the scale of one effect. Later starts multiply it by the group's scale, but a running effect does not.
void TFXGroupInstance::SetTemplateScale(TFXEventMapper* pEventMapper, float fValue) // FUNCTION: SHH 0x10ff1f90
{
	if (m_paGroup.IsPtrValid())
	{
		TFXEventMapper* pMapper = 0; // NOTE: The original initializes this local without reading it.
		for (int i = 0, iTotal = m_paGroup->GetEventMapperCount(); i < iTotal; ++i)
		{
			if (pEventMapper == m_paGroup->GetEventMapper(i))
			{
				pEventMapper->m_fScale = fValue;
				if (i < m_dInstanceArray.Length() && m_dInstanceArray[i])
				{
					m_dInstanceArray[i]->Scale(fValue, true);
				}
			}
		}
	}
}


// Sets the group's scale. Running effects are multiplied by it, so that calling this twice scales them twice.
void TFXGroupInstance::Scale(float fScale) // FUNCTION: SHH 0x10ff20d0
{
	m_fGroupScale = fScale;
	if (m_paGroup.IsPtrValid())
	{
		for (int i = 0, iTotal = m_dInstanceArray.Length(); i < iTotal; ++i)
		{
			if (m_dInstanceArray[i])
				m_dInstanceArray[i]->Scale(fScale, false);
		}
	}
}


// Prepares a newly created effect with the template, scale and offset of its event mapper. Returns false with a
// warning if the effect or the mapper is missing.
bool TFXGroupInstance::Update_DynamicInstance(TFXInstance* pInstance, TFXEventMapper* pEventMapper) // FUNCTION: SHH 0x10ff21c0
{
	if (!pInstance)
	{
		Warning(WARNING_FXArt, TString("TFXGroupInstance::Update_DynamicInstance(NULL, pMapper) - Invalid instance!\nThis means that an instance failed to be created (via new or not enough\neffects instances in the effects manager pool.)"));
		return false;
	}
	if (!pEventMapper)
	{
		Warning(WARNING_FXArt, TString("TFXGroupInstance::Update_DynamicInstance(pInstance, NULL) - Invalid mapper!\nThis was passed in by:"));
		return false;
	}
	pInstance->Init(pEventMapper->m_pTemplate);
	pInstance->Scale(pEventMapper->m_fScale * m_fGroupScale, true);
	pInstance->SetOffset(pEventMapper->m_bHasOffset ? &pEventMapper->m_tmOffset : 0);
	if (pEventMapper->GetTemplateType() == FXPARTICLE)
	{
		// Original cast local preserved for /Od frame parity.
		TFXParticleInstance* pParticle = static_cast<TFXParticleInstance*>(pInstance);
	}
	return true;
}






































// Sets the largest width, height and depth of the emitter for all running particle effects that emit from a
// geometric shape. That emitter is part of the shared template, so all other effects with the same template
// change too.
void TFXGroupInstance::SetGeoDims(float fWidth, float fHeight, float fDepth) // FUNCTION: SHH 0x10ff23f0
{
	for (int i = 0; i < m_dInstanceArray.Length(); ++i)
	{
		if (m_dInstanceArray[i] && m_dInstanceArray[i]->GetType() == FXPARTICLE)
		{
			TFXParticleEmitter* pEmitter = static_cast<TFXParticleInstance*>(m_dInstanceArray[i])->GetEmitter();
			if (pEmitter && pEmitter->GetClassType() == tecGeometry)
			{
				TFXParticleEmitterObject* pGeo = static_cast<TFXParticleEmitterObject*>(pEmitter);
				TFXModAttribute width, height, depth;

				pGeo->GetDimensions(width, height, depth);

				width.SetMaximum(fWidth);
				height.SetMaximum(fHeight);
				depth.SetMaximum(fDepth);
				pGeo->SetDimensions(width, height, depth);
			}
		}
	}
}

// Returns the smaller of two integers.
static inline int MinInt(int a, int b) { return a <= b ? a : b; }
// Lists the group's effects as text for debugging, with whether each template could be loaded.
const TString TFXGroupInstance::toString() // FUNCTION: SHH 0x10ff25d0
{
	TString str;
	if (m_paGroup.IsPtrValid())
	{
		str.Set("\nTFXGroupInstance Name: %s\nMappers: %d; Instances: %d\n", m_paGroup->GetName(), m_paGroup->GetEventMapperCount(), m_dInstanceArray.Length());
		for (int i = 0, iTotal = MinInt(m_dInstanceArray.Length(), m_paGroup->GetEventMapperCount()); i < iTotal; ++i)
		{
			TFXEventMapper* pEventMapper = m_paGroup->GetEventMapper(i);
			if (pEventMapper)
			{
				TResource<TFXTemplate> pTemplate = TParticleSynthInterface::GetInterface()->Template_Lock(*pEventMapper->m_strTemplateName, pEventMapper->m_aTemplateType);
				pEventMapper->m_pTemplate->SetName(*pEventMapper->m_strTemplateName);
				str += TString("  [%d] Mapper = %s (%s); Instance = %x\n", i, *pEventMapper->m_strTemplateName, pTemplate.IsPtrValid() ? "Success" : "FAILED", m_dInstanceArray[i]);
			}
		}
	}
	else
		str = "[No Group Template!]";
	str += TString("\n");
	return str;
}
// Starts a single effect of the group and then sends the time event to the whole group.
void TFXGroupInstance::PlaySingleInstance(int nIdx) // FUNCTION: SHH 0x10ff2890
{
	if (m_dInstanceArray.Length() > nIdx)
	{
		TFXEventMapper* pEventMap = m_paGroup->GetEventMapper(nIdx);
		ActivateParticleInstance(nIdx, pEventMap);
		SendEvent(TFXEvent(PEM_TIME));
	}
}
// Adds one effect's settings to the option list. The event names lack Drop, so all after Throw are off by one.
void TFXGroupInstance::GetInstanceOptionsList(TOptionsList& options, unsigned short nIndex) // FUNCTION: SHH 0x10ff2900
{
	if (m_strMessages.Length() == 0)
	{
		m_strMessages.Add("");
		m_strMessages.Add("None");
		m_strMessages.Add("Creation");
		m_strMessages.Add("Idle");
		m_strMessages.Add("Trigger");
		m_strMessages.Add("Untrigger");
		m_strMessages.Add("Destruction");
		m_strMessages.Add("Pickup");
		m_strMessages.Add("Throw");
		m_strMessages.Add("Collision Bounce");
		m_strMessages.Add("Collision Stick");
		m_strMessages.Add("Impact");
		m_strMessages.Add("Damage");
		m_strMessages.Add("Time");
		m_strMessages.Add("Detonate");
		m_strMessages.Add("Finish");
	}

	if (m_strSubMessages.Length() == 0)
	{
		m_strSubMessages.Add("Any");
		m_strSubMessages.Add("Carpet");
		m_strSubMessages.Add("Chainlink");
		m_strSubMessages.Add("Concrete");
		m_strSubMessages.Add("Glass");
		m_strSubMessages.Add("Grass");
		m_strSubMessages.Add("Gravel");
		m_strSubMessages.Add("Ice");
		m_strSubMessages.Add("Metal (Hollow)");
		m_strSubMessages.Add("Metal (Solid)");
		m_strSubMessages.Add("Mud");
		m_strSubMessages.Add("Rock");
		m_strSubMessages.Add("Shrubbery");
		m_strSubMessages.Add("Snow");
		m_strSubMessages.Add("Water");
		m_strSubMessages.Add("Waxed Floor");
		m_strSubMessages.Add("Wood");
		m_strSubMessages.Add("Dirt");
		m_strSubMessages.Add("Office Space");
		m_strSubMessages.Add("Flesh");
		m_strSubMessages.Add("Ether");
		m_strSubMessages.Add("Electronics");
		m_strSubMessages.Add("Bamboo");
		m_strSubMessages.Add("Brick");
		m_strSubMessages.Add("Steel (Hollow)");
	}

	TFXEventMapper* pEventMapper = m_paGroup->GetEventMapper(nIndex);
	if (pEventMapper)
	{
		if (pEventMapper->m_Start.m_nSubMsg > static_cast<unsigned int>(m_strSubMessages.Length()))
		{
			pEventMapper->m_Start.m_nSubMsg = 0;
		}
		if (pEventMapper->m_Stop.m_nSubMsg > static_cast<unsigned int>(m_strSubMessages.Length()))
		{
			pEventMapper->m_Stop.m_nSubMsg = 0;
		}
		if (pEventMapper->m_Drop.m_nSubMsg > static_cast<unsigned int>(m_strSubMessages.Length()))
		{
			pEventMapper->m_Drop.m_nSubMsg = 0;
		}

		options.Opt_AddFloat("Scale", pEventMapper->m_fScale, 0.0f, 1.0e38f, "%0.2f", 0)->SetHelpText(
			"A multiplier for this instance's size.");

		options.Opt_AddGroupPush("Offset", 0)->SetHelpText(
			"The location offset of this instance from the group's center.");
		options.Opt_AddFloat("X", pEventMapper->m_tmOffset.rl.x, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
			"The location offset of this instance from the group's center.");
		options.Opt_AddFloat("Y", pEventMapper->m_tmOffset.rl.y, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
			"The location offset of this instance from the group's center.");
		options.Opt_AddFloat("Z", pEventMapper->m_tmOffset.rl.z, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
			"The location offset of this instance from the group's center.");
		options.Opt_AddGroupPop("Offset", 0);

		options.Opt_AddGroupPush("Rotation", 0)->SetHelpText(
			"The rotation of this instance relative to the group.");
		options.Opt_AddFloat("X", pEventMapper->m_vRotation.x, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
			"The rotation of this instance relative to the group.");
		options.Opt_AddFloat("Y", pEventMapper->m_vRotation.y, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
			"The rotation of this instance relative to the group.");
		options.Opt_AddFloat("Z", pEventMapper->m_vRotation.z, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
			"The rotation of this instance relative to the group.");
		options.Opt_AddGroupPop("Rotation", 0);

		options.Opt_AddGroupPush("Start", 0)->SetHelpText(
			"The criteria required to start this instance.");
		options.Opt_AddIntDropList("Condition", pEventMapper->m_Start.m_nMsg, m_strMessages, 0)->SetHelpText(
			"The event message required to start this instance.");
		options.Opt_AddIntDropList("SubCondition", reinterpret_cast<int&>(pEventMapper->m_Start.m_nSubMsg), m_strSubMessages, 0)->SetHelpText(
			"The material type required to start this instance.  This is only valid for Collision Bounce and Collision Stick messages.");
		options.Opt_AddFloat("Time", pEventMapper->m_Start.m_fTime, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
			"The number of seconds to wait after receiving the message before starting this instance.");
		options.Opt_AddGroupPop("Start", 0);

		options.Opt_AddGroupPush("Stop", 0)->SetHelpText(
			"The criteria required to stop this instance.");
		options.Opt_AddIntDropList("Condition", pEventMapper->m_Stop.m_nMsg, m_strMessages, 0)->SetHelpText(
			"The event message required to stop this instance.");
		options.Opt_AddIntDropList("SubCondition", reinterpret_cast<int&>(pEventMapper->m_Stop.m_nSubMsg), m_strSubMessages, 0)->SetHelpText(
			"The material type required to stop this instance.  This is only valid for Collision Bounce and Collision Stick messages.");
		options.Opt_AddFloat("Time", pEventMapper->m_Stop.m_fTime, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
			"The number of seconds to wait after receiving the message before stopping this instance.");
		options.Opt_AddGroupPop("Stop", 0);

		options.Opt_AddGroupPush("Drop", 0)->SetHelpText(
			"The criteria required to drop this instance.");
		options.Opt_AddIntDropList("Condition", pEventMapper->m_Drop.m_nMsg, m_strMessages, 0)->SetHelpText(
			"The event message required to drop this instance.");
		options.Opt_AddIntDropList("SubCondition", reinterpret_cast<int&>(pEventMapper->m_Drop.m_nSubMsg), m_strSubMessages, 0)->SetHelpText(
			"The material type required to drop this instance.  This is only valid for Collision Bounce and Collision Stick messages.");
		options.Opt_AddFloat("Time", pEventMapper->m_Drop.m_fTime, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
			"The number of seconds to wait after receiving the message before dropping this instance.");
		options.Opt_AddGroupPop("Drop", 0);
	}
}
























// Starts to record which templates a particle group loads, under the given id or, if that is empty, under the
// group's name. Does nothing once OutputAll() has been called.
void TParticleGroupAssetTrack::Begin_ID(const TIDString& pName, const char* pGroup) // FUNCTION: SHH 0x10ff3ee0
{
	if (s_done)
		return;

	if (pName.IsEmpty())
	{
		Begin_RawGroup(pGroup);
		return;
	}




	ASSERTMSG(!s_Processing, TString("You are in 'begin' tracking particle groups, and attempting to enter again!"));

	s_pGroup = pGroup;
	s_pID = pName;
	s_nTemplate = 0;
	s_Processing = true;
}
void TParticleGroupAssetTrack::Begin_RawGroup(const char* pName) // FUNCTION: SHH 0x10ff4030
{
	if (s_done)
		return;
	ASSERTMSG(!s_Processing, TString("You are in 'begin' tracking particle groups, and attempting to enter again!"));
	s_pGroup = pName;
	s_nTemplate = 0;
	s_Processing = true;
}
void TParticleGroupAssetTrack::AddTemplate(const char* pName) // FUNCTION: SHH 0x10ff4130 // The hash insertion and temporary template name sequence still differ.
{
	if (s_done)
		return;

	ASSERTMSG(s_Processing, TString("Attempting to add a processed template, but no loading is tracked!"));
	if (s_nTemplate < static_cast<int>(sizeof(s_dTemplate) / sizeof(s_dTemplate[0])))
	{
		short idx;
		if (!s_hLookupTemplate.Find(idx, pName))
		{
			idx = static_cast<short>(s_dTemplateName.Add(new TString(pName)));
			s_hLookupTemplate.Insert(pName, idx);
		}
		s_dTemplate[s_nTemplate] = idx;
		++s_nTemplate;
	}
}

// Ends the recording that Begin_ID() started and stores it, or counts one more use of a known group.
void TParticleGroupAssetTrack::End() // FUNCTION: SHH 0x10ff42e0
{
	if (s_done)
		return;
	ASSERTMSG(s_Processing, TString("You are 'end' processing particle groups, but no matching begin!"));
	TEntryGroup* pInsert = 0;
	if (!s_pID.IsEmpty())
	{
		if (!s_hId.Find(pInsert, *s_pID.ToString()))
		{
			pInsert = new TEntryGroup;
			pInsert->m_id.Set("%s", *s_pID.ToString());
			pInsert->m_instanceCount = 1;
			pInsert->m_group.Set("%s", s_pGroup);
			pInsert->m_nTemplate = s_nTemplate;
			MemCpy(pInsert->m_dTemplate, s_dTemplate, sizeof(s_dTemplate));
			s_hId.Insert(*s_pID.ToString(), pInsert);
		}
		else
			++pInsert->m_instanceCount;
	}
	else
	{
		if (!s_hGroup.Find(pInsert, s_pGroup))
		{
			pInsert = new TEntryGroup;
			pInsert->m_id.Set("");
			pInsert->m_instanceCount = 1;
			pInsert->m_group.Set("%s", s_pGroup);
			pInsert->m_nTemplate = s_nTemplate;
			MemCpy(pInsert->m_dTemplate, s_dTemplate, sizeof(s_dTemplate));
			s_hGroup.Insert(s_pGroup, pInsert);
		}
		else
			++pInsert->m_instanceCount;
	}
	s_pGroup = 0;
	s_pID = TIDString();
	s_Processing = false;
}

// Sorts report entries by id, or by group name when they have no id.
static int L_CompareEntry(TParticleGroupAssetTrack::TEntryGroup* const* p1, TParticleGroupAssetTrack::TEntryGroup* const* p2) // FUNCTION: SHH 0x10ff5230 static L_CompareEntry
{
	if ((*p1)->m_id.Length())
		return StrCmp((*p1)->m_id.GetBufPtr(), (*p2)->m_id.GetBufPtr());
	return StrCmp(*(*p1)->m_group, *(*p2)->m_group);
}

// Logs all recorded particle groups with their templates, deletes the records and ends all recording.
void TParticleGroupAssetTrack::OutputAll() // FUNCTION: SHH 0x10ff4730
{
	s_done = true;
	TArray<TEntryGroup*> dGroup;
	s_hId.AccumulateData(dGroup);
	if (dGroup.Length())
	{
		dGroup.Sort(L_CompareEntry);
		Log(TString("==================================="));
		Log(TString("ID-BASED PARTICLE GROUPS: %d", dGroup.Length()));
		Log(TString("==================================="));
		for (int i = 0; i < dGroup.Length(); ++i)
		{
			Log(TString("(%4d) %s -> %s", dGroup[i]->m_instanceCount, dGroup[i]->m_id.GetBufPtr(), *dGroup[i]->m_group));
			for (int j = 0; j < dGroup[i]->m_nTemplate; ++j)
				Log(TString("\t%s", s_dTemplateName[dGroup[i]->m_dTemplate[j]]->GetBufPtr()));
		}
		Log(TString("===================================\n"));
		ClearAndDelete(dGroup);
	}

	s_hGroup.AccumulateData(dGroup);
	if (dGroup.Length())
	{
		dGroup.Sort(L_CompareEntry);
		Log(TString("==================================="));
		Log(TString("GENERIC PARTICLE GROUPS: %d", dGroup.Length()));
		Log(TString("==================================="));
		for (int i = 0; i < dGroup.Length(); ++i)
		{
			Log(TString("%s", *dGroup[i]->m_group));
			for (int j = 0; j < dGroup[i]->m_nTemplate; ++j)
				Log(TString("\t%s", s_dTemplateName[dGroup[i]->m_dTemplate[j]]->GetBufPtr()));
		}
		Log(TString("===================================\n"));
		ClearAndDelete(dGroup);
	}
	ClearAndDelete(s_dTemplateName);
}












































































































































// Compiler-generated in this object:
// FUNCTION: SHH 0x10ff6f60
// FUNCTION: SHH 0x10ff72e0 ??0TFXModAttribute@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10ff8a90 ??_E?$TArray@PAUTRndParticleGeom@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ff8ad0 ??_G?$TArray@PAUTFXInstance@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ff8b10 ??_G?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ff9850 ??_E?$THashString@F$0GF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ff9b80 ??_E?$THashString@PAUTEntryGroup@TParticleGroupAssetTrack@@$0GF@@@UAEPAXI@Z

// FUNCTION: SHH 0x10ff73a0 ?Find@?$THashString@F$0GF@@@QBE_NAAFPBD@Z
// FUNCTION: SHH 0x10ff7460 ?Insert@?$THashString@F$0GF@@@QAEXPBDF@Z
// FUNCTION: SHH 0x10ff7620 ?Find@?$THashString@PAUTEntryGroup@TParticleGroupAssetTrack@@$0GF@@@QBE_NAAPAUTEntryGroup@TParticleGroupAssetTrack@@PBD@Z
// FUNCTION: SHH 0x10ff76e0 ?Insert@?$THashString@PAUTEntryGroup@TParticleGroupAssetTrack@@$0GF@@@QAEXPBDPAUTEntryGroup@TParticleGroupAssetTrack@@@Z
// FUNCTION: SHH 0x10ff78a0 ?HashKey@?$THashString@F$0GF@@@QBEIPBD@Z
// FUNCTION: SHH 0x10ff7970 ?HashKey@?$THashString@PAUTEntryGroup@TParticleGroupAssetTrack@@$0GF@@@QBEIPBD@Z
// FUNCTION: SHH 0x10ff7a40 ?Allocate@?$THashAllocator@F@@QAEPAU?$THashNode@F@@XZ
// FUNCTION: SHH 0x10ff7b00 ?Allocate@?$THashAllocator@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEPAU?$THashNode@PAUTEntryGroup@TParticleGroupAssetTrack@@@@XZ
// FUNCTION: SHH 0x10ff7bc0 ??0?$TArray@PAUTRndParticleGeom@@@@QAE@XZ
// FUNCTION: SHH 0x10ff7c40 ??1?$TArray@PAUTRndParticleGeom@@@@UAE@XZ
// FUNCTION: SHH 0x10ff7d30 ?OnHeapSwitch@?$TArray@PAUTRndParticleGeom@@@@UAEXXZ
// FUNCTION: SHH 0x10ff7d70 ?OnHeapReset@?$TArray@PAUTRndParticleGeom@@@@UAEXXZ
// FUNCTION: SHH 0x10ff7e30 ?SetAllocLength@?$TArray@PAUTRndParticleGeom@@@@QAEXH@Z
// FUNCTION: SHH 0x10ff7fe0 ??0?$TArray@PAUTFXInstance@@@@QAE@XZ
// FUNCTION: SHH 0x10ff8060 ??1?$TArray@PAUTFXInstance@@@@UAE@XZ
// FUNCTION: SHH 0x10ff8150 ?Clear@?$TArray@PAUTFXInstance@@@@QAEXXZ
// FUNCTION: SHH 0x10ff81d0 ?OnHeapSwitch@?$TArray@PAUTFXInstance@@@@UAEXXZ
// FUNCTION: SHH 0x10ff8210 ?OnHeapReset@?$TArray@PAUTFXInstance@@@@UAEXXZ
// FUNCTION: SHH 0x10ff82d0 ?Add@?$TArray@PAUTFXInstance@@@@QAEHABQAUTFXInstance@@@Z
// FUNCTION: SHH 0x10ff8430 ?Remove@?$TArray@PAUTFXInstance@@@@QAE_NH@Z
// FUNCTION: SHH 0x10ff84a0 ??$rtti_cast@UTFXParticleInstance@@@@YAPAUTFXParticleInstance@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10ff8510 ??1?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@UAE@XZ

// FUNCTION: SHH 0x10ff8600 ?OnHeapSwitch@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@UAEXXZ

// FUNCTION: SHH 0x10ff8640 ?OnHeapReset@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@UAEXXZ

// FUNCTION: SHH 0x10ff8700 ?Add@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEHABQAUTEntryGroup@TParticleGroupAssetTrack@@@Z

// FUNCTION: SHH 0x10ff8860 ?Sort@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEXP6AHPBQAUTEntryGroup@TParticleGroupAssetTrack@@0@Z@Z

// FUNCTION: SHH 0x10ff8890 ??$ClearAndDelete@U?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@@@YAXAAU?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@@Z

// FUNCTION: SHH 0x10ff89b0 ??$ClearAndDelete@U?$TArray@PAUTString@@@@@@YAXAAU?$TArray@PAUTString@@@@@Z

// FUNCTION: SHH 0x10ff8b50 ?Erase@?$TArray@PAUTRndParticleGeom@@@@QAEXPAPAUTRndParticleGeom@@0@Z
// FUNCTION: SHH 0x10ff8c30 ?Allocate@?$TArray@PAUTRndParticleGeom@@@@CAPAPAUTRndParticleGeom@@H@Z
// FUNCTION: SHH 0x10ff8c80 ?At@?$TArray@PAUTFXInstance@@@@QAEAAPAUTFXInstance@@H@Z
// FUNCTION: SHH 0x10ff8d70 ?Erase@?$TArray@PAUTFXInstance@@@@QAEXPAPAUTFXInstance@@0@Z
// FUNCTION: SHH 0x10ff8e50 ?Expand@?$TArray@PAUTFXInstance@@@@AAEXH@Z
// FUNCTION: SHH 0x10ff8ef0 ?MoveToNewBuffer@?$TArray@PAUTFXInstance@@@@AAEXXZ
// FUNCTION: SHH 0x10ff8fa0 ?Clear@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEXXZ

// FUNCTION: SHH 0x10ff9020 ?At@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEAAPAUTEntryGroup@TParticleGroupAssetTrack@@H@Z

// FUNCTION: SHH 0x10ff9110 ?Sort@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEXHHP6AHPBQAUTEntryGroup@TParticleGroupAssetTrack@@0@Z@Z

// FUNCTION: SHH 0x10ff9220 ?Expand@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@AAEXH@Z

// FUNCTION: SHH 0x10ff92c0 ?MoveToNewBuffer@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@AAEXXZ

// FUNCTION: SHH 0x10ff9370 ?SetAllocLength@?$TArray@PAUTFXInstance@@@@QAEXH@Z
// FUNCTION: SHH 0x10ff9520 ?Allocate@?$TArray@PAUTFXInstance@@@@CAPAPAUTFXInstance@@H@Z
// FUNCTION: SHH 0x10ff9570 ?SetAllocLength@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEXH@Z

// FUNCTION: SHH 0x10ff9720 ?Allocate@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@CAPAPAUTEntryGroup@TParticleGroupAssetTrack@@H@Z

// FUNCTION: SHH 0x10ff9770 ?Erase@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEXPAPAUTEntryGroup@TParticleGroupAssetTrack@@0@Z

// FUNCTION: SHH 0x10ff9890 ??1?$THashString@F$0GF@@@UAE@XZ
// FUNCTION: SHH 0x10ff9950 ?Clear@?$THashString@F$0GF@@@QAEXXZ
// FUNCTION: SHH 0x10ff9aa0 ??1?$THashAllocator@F@@QAE@XZ
// FUNCTION: SHH 0x10ff9b00 ?Free@?$THashAllocator@F@@QAEPAU?$THashNode@F@@PAU2@@Z
// FUNCTION: SHH 0x10ff9bc0 ??1?$THashString@PAUTEntryGroup@TParticleGroupAssetTrack@@$0GF@@@UAE@XZ
// FUNCTION: SHH 0x10ff9c80 ?Clear@?$THashString@PAUTEntryGroup@TParticleGroupAssetTrack@@$0GF@@@QAEXXZ
// FUNCTION: SHH 0x10ff9dd0 ??1?$THashAllocator@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAE@XZ
// FUNCTION: SHH 0x10ff9e30 ?Free@?$THashAllocator@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEPAU?$THashNode@PAUTEntryGroup@TParticleGroupAssetTrack@@@@PAU2@@Z
