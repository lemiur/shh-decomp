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

#include "StdAssert.h"
#include "FXModulatorManager.h"
#include "FXParticleInstance.h"

namespace { enum { MOD_PROGRAM_COUNT = 4 }; }



// GLOBAL: SHH 0x11dfc8c8
short TParticleGroupAssetTrack::s_dTemplate[24];
// GLOBAL: SHH 0x11dfc8f8
int TParticleGroupAssetTrack::s_nTemplate;
// GLOBAL: SHH 0x11dfc8fc
bool TParticleGroupAssetTrack::s_Processing;
// GLOBAL: SHH 0x11dfc8fd
bool TParticleGroupAssetTrack::s_done;
// GLOBAL: SHH 0x11dfc900
const char* TParticleGroupAssetTrack::s_pGroup;
// GLOBAL: SHH 0x11dfc904
TIDString TParticleGroupAssetTrack::s_pID;
// GLOBAL: SHH 0x11dfc910
THashString<TParticleGroupAssetTrack::TEntryGroup*, 101> TParticleGroupAssetTrack::s_hId;
// GLOBAL: SHH 0x11dfcab8
THashString<TParticleGroupAssetTrack::TEntryGroup*, 101> TParticleGroupAssetTrack::s_hGroup;
// GLOBAL: SHH 0x11dfcc80
THashString<short, 101> TParticleGroupAssetTrack::s_hLookupTemplate;
// GLOBAL: SHH 0x11dfce44
TArray<TString*> TParticleGroupAssetTrack::s_dTemplateName;
























TFXGroupInstance::TFXGroupInstance() // STUB: SHH 0x10fee4a0 // The constructor body has the retail length, but its exception cleanup funclet differs.
	: m_bEnabled(false), m_boundWarningIssued(false), m_aState(PEM_NONE), m_bAxisRender(false), m_fAxisSize(100.0f), m_bDebugSphere(false), m_bHasLivingParticles(false), m_fGroupScale(1.0f), m_alwaysTickOffscreen(false), m_pMatrixSeries(0), m_numMatrices(0), m_bUseUIList(false), m_bRenderAlways(false), m_fGroupAlphaMultiplier(1.0f), m_fGroupAlphaAdd(0.0f), m_skipMatrixSeriesCallback(false)
{
	ClearInstanceState();
	Reset();
	m_pFxGroup = new TRndParticleGroup;
	m_pFxGroup->Clear();

}

TFXGroupInstance::~TFXGroupInstance() // FUNCTION: SHH 0x10fee6a0
{
	Clear();
	m_pFxGroup->MarkForDeletion();
	m_pFxGroup = 0;

}

void TFXGroupInstance::Clear() // STUB: SHH 0x10fee750 // The instance-array access and clearing call sequence still differs.
{
	for (int i = 0, n = m_dInstanceArray.Length(); i < n; ++i)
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

void TFXGroupInstance::Reset() // STUB: SHH 0x10fee800 // Reset's matrix and template-array helper lifetimes still differ.
{
	m_aState = PEM_NONE;
	for (int i = 0, n = m_dInstanceArray.Length(); i < n; ++i)
	{
		if (m_dInstanceArray[i])
		{
			TMatrix4 tmIdentity;
			tmIdentity.Identity();
			m_dInstanceArray[i]->Reset(tmIdentity);
		}
	}
	for (int i = 0; i < sizeof(m_fProgramMod) / sizeof(m_fProgramMod[0]); ++i)
		m_fProgramMod[i] = 0.0f;
	m_Age = 0.0f;
	m_OldAge = 0.0f;



}

void TFXGroupInstance::PreCache() // STUB: SHH 0x10fee900 // The temporary filename and resource-manager helper frame still differ.
{
	IStandard->base.pIF->Res()->PreCache(TFileName(m_strGroupName, LOWERCASE), RESOURCETYPE_PARTICLE_GROUP, 0);
	PreCache(*m_strGroupName, m_id);
}

// STUB: SHH 0x10fee990 // The PC resource and group initialization, diagnostics and collision settings are unrecovered.

















































void TFXGroupInstance::KillParticles() // STUB: SHH 0x10feecc0 // The resource guard and instance traversal use different inlined array state.
{
	if (m_paGroup.IsPtrValid() && m_bHasLivingParticles)
	{
		for (int i = 0, n = m_dInstanceArray.Length(); i < n; ++i)
		{
			if (m_dInstanceArray[i])
				m_dInstanceArray[i]->FreeDependents();
		}
		m_bHasLivingParticles = false;
	}






}

// STUB: SHH 0x10feed80 // The PC dynamic-parameter flag at offset 0xC9 needs a typed layout.





































void TFXGroupInstance::PreTick(float fElapsed, int nCount, const TMatrix4& ptmParent, const TVector& vMovementDiff, const TVector& vMovementNorm, bool bPositionDirty) // FUNCTION: SHH 0x10feee20
{
	for (int i = 0; i < nCount; ++i)
		DoTick(fElapsed, ptmParent, vMovementDiff, vMovementNorm, bPositionDirty);


}

void TFXGroupInstance::Instance_Release() // STUB: SHH 0x10feee70 // The instance-array, matrix reset and state-bit helper frames still differ.
{
	ClearInstanceState();
	for (int i = 0, n = m_dInstanceArray.Length(); i < n; ++i)
	{
		if (m_dInstanceArray[i])
		{
			SetInstanceState(i);
			TMatrix4 tmIdentity;
			tmIdentity.Identity();
			m_dInstanceArray[i]->Reset(tmIdentity);
			TFXEffectsInstanceManager::FreeDynamicInstance(m_dInstanceArray[i]);
			m_dInstanceArray[i] = 0;
		}
	}
}
void TFXGroupInstance::Instance_Restore() // STUB: SHH 0x10feef80 // The mapper resource guard and array access frame still differ.
{
	for (int i = 0, n = m_dInstanceArray.Length(); i < n; ++i)
	{
		if (!m_dInstanceArray[i] && IsInstanceState(i))
		{
			TFXEventMapper* pEventMap = m_paGroup->GetEventMapper(i);
			if (pEventMap && pEventMap->m_pTemplate.IsPtrValid())
			{
				m_dInstanceArray[i] = TFXEffectsInstanceManager::AllocDynamicInstance(pEventMap->m_pTemplate);
				Update_DynamicInstance(m_dInstanceArray[i], pEventMap);
			}
		}
	}
	ClearInstanceState();
}





void TFXGroupInstance::SetMatrixSeries(TMatrix4* pMatrixList, int numMatrices) // FUNCTION: SHH 0x10fef0b0
{
	m_pMatrixSeries = pMatrixList;
	m_numMatrices = numMatrices;
}

bool TFXGroupInstance::SetupMatrixSeries() // FUNCTION: SHH 0x10fef0e0
{
	if (m_numMatrices <= 0)
		return true;
	TParticleSynthInterface::GetInterface()->SetMatrixSeries(m_pMatrixSeries, m_numMatrices);
	return true;


}

// STUB: SHH 0x10fef140 // The per-instance render path, camera transforms and render-list state are unrecovered.
























































































































































































void TFXGroupInstance::SetBoundSpherePosition(const TVector& vPos) // FUNCTION: SHH 0x10ff00d0
{
	m_boundSphere.m_center = TVectorP(vPos);
}

void TFXGroupInstance::SetBoundSphereRadius(float fRad) // FUNCTION: SHH 0x10ff0120
{
	m_boundSphere.m_radius = fRad;
}

int TFXGroupInstance::DoTick(float fElapsed, const TMatrix4& ptmParent, const TVector& vMovementDiff, const TVector& vMovementNorm, bool bPositionDirty) // STUB: SHH 0x10ff0140 // The instance-array helpers and per-effect tick locals still differ.
{
	if (fElapsed == 0.0f)
		return 0;
	int result = 1;
	int nParticles = 0;
	m_Age += fElapsed;
	for (int i = 0; i < MOD_PROGRAM_COUNT; ++i)
		TFXModulatorManager::SetProgrammableModulator(i, m_fProgramMod[i]);
	for (int j = 0, n = m_dInstanceArray.Length(); j < n; ++j)
	{
		if (m_dInstanceArray[j])
		{
			switch (m_dInstanceArray[j]->GetType())
			{
			case FXPARTICLE:
				nParticles += static_cast<TFXParticleInstance*>(m_dInstanceArray[j])->Tick(fElapsed, ptmParent, vMovementDiff, vMovementNorm, bPositionDirty);
				break;
			case FXMESH:
				nParticles += m_dInstanceArray[j]->Tick(fElapsed, ptmParent);
				break;
			case FXSTRIP:
				nParticles += m_dInstanceArray[j]->Tick(fElapsed, ptmParent);
				break;
			}
		}
	}
	if (nParticles > 0)
		m_bHasLivingParticles = true;
	else
		m_bHasLivingParticles = false;
	return result;
}













// STUB: SHH 0x10ff0330 // The resource release path and original unlock assertions are unrecovered.


























// STUB: SHH 0x10ff04f0 // Template resource precaching and asset tracking have unrecovered paths.


























































void TFXGroupInstance::SendEvent_Finish() // STUB: SHH 0x10ff08a0 // The repeated instance-array accessor expansion still differs.
{
	for (int i = 0, n = m_dInstanceArray.Length(); i < n; ++i)
	{
		if (m_dInstanceArray[i])
			m_dInstanceArray[i]->Finish(0.0f);
	}


}

void TFXGroupInstance::SendEvent_Reset() // STUB: SHH 0x10ff0920 // The aligned reset matrix and repeated array access frame still differ.
{
	for (int i = 0, n = m_dInstanceArray.Length(); i < n; ++i)
	{
		if (m_dInstanceArray[i])
		{
			TMatrix4 tmIdentity;
			tmIdentity.Identity();
			m_dInstanceArray[i]->Reset(tmIdentity);
		}
	}
	m_Age = 0.0f;
	m_OldAge = 0.0f;
}
// STUB: SHH 0x10ff09e0 // Mapper resource assignment and particle activation still need their PC source bodies.













// STUB: SHH 0x10ff0b10 // The event message switch and mapper dispatch are unrecovered.


















































































































bool TFXGroupInstance::IsFinished() // STUB: SHH 0x10ff1120 // The resource guard and array iteration frame still differ.
{
	bool bFinished = true;
	if (!m_paGroup.IsPtrValid())
		return bFinished;
	for (int i = 0, n = m_dInstanceArray.Length(); i < n; ++i)
	{
		if (m_dInstanceArray[i])
			bFinished = m_dInstanceArray[i]->IsFinished();
		if (!bFinished)
			break;
	}
	return bFinished;










}

// STUB: SHH 0x10ff11e0 // Inactive instance cleanup, state checks and iterator lifetime are unrecovered.



























































bool TFXGroupInstance::SetGroupTemplate(TResource<TFXGroupTemplate>& pGroup) // STUB: SHH 0x10ff14a0 // The group handle's inlined validity check has a different receiver frame.
{
	m_paGroup = pGroup;
	if (!m_paGroup.IsPtrValid())
		return false;
	m_paGroup->BindMappersToParents();
	return CacheTemplatesAndInstantiateInstances();



}

bool TFXGroupInstance::CacheTemplatesAndInstantiateInstances() // STUB: SHH 0x10ff1510 // Template caching, warning temporaries and resource-handle helpers still differ.
{
	if (!m_paGroup.IsPtrValid())
		return false;
	Clear();
	int nCount = m_paGroup->GetEventMapperCount();
	if (!nCount)
		return false;
	TResource<TFXTemplate> pTemplate;
	bool bHasParticleTemplate = false;
	bool bResult = true;
	TFXEventMapper* pEventMap = 0;
	for (int i = 0; i < nCount; ++i)
	{
		pEventMap = m_paGroup->GetEventMapper(i);
		if (pEventMap)
		{
			pTemplate = TParticleSynthInterface::GetInterface()->Template_Lock(*pEventMap->GetTemplateName(), pEventMap->GetTemplateType());
			if (pTemplate.IsPtrValid())
			{
				pEventMap->m_pTemplate = pTemplate;
				pEventMap->m_pTemplate->SetName(*pEventMap->GetTemplateName());
				pTemplate->PreCache();
				pTemplate->SetLoaded(true);
				TFXInstance* pInst = 0;
				if (pTemplate->GetType() == FXSTRIP)
				{
					pInst = TFXEffectsInstanceManager::AllocDynamicInstance(pTemplate);
					if (!Update_DynamicInstance(pInst, pEventMap))
						Warning(WARNING_FXArt, toString());
				}
				else
				{
					pInst = 0;
					if (pTemplate->GetType() == FXPARTICLE)
						bHasParticleTemplate = true;
				}
				m_dInstanceArray.Add(pInst);
			}
			else
			{
				m_dInstanceArray.Add(0);
				if (!IStandard->base.pIF->bSlayEd)
				{
					Warning(WARNING_FXArt, TString("TFXGroupInstance::CacheTemplatesAndInstantiateInstances() - Failed to successfully load template '%s' (%s)!",
						*pEventMap->GetTemplateName(), TParticleSynthInterface::GetTypeName(pEventMap->GetTemplateType())));
				}
			}
		}
	}
	if (bHasParticleTemplate)
		m_pFxGroup->SetLength(m_dInstanceArray.Length());
	return bResult;
}
















// STUB: SHH 0x10ff18e0 // The particle and mesh attachment APIs and their dispatch are unrecovered.










































bool TFXGroupInstance::RemoveInstance(int nIdx) // STUB: SHH 0x10ff1c00 // The array removal call is inlined differently by the current shared template.
{
	if (nIdx >= 0 && nIdx < m_dInstanceArray.Length())
	{
		if (m_dInstanceArray[nIdx])
			TFXEffectsInstanceManager::FreeDynamicInstance(m_dInstanceArray[nIdx]);
		return m_dInstanceArray.Remove(nIdx);
	}
	return false;





}

// STUB: SHH 0x10ff1c80 // The event mapper parent indices, matrix update and error path are unrecovered.





























TFXInstance* TFXGroupInstance::GetInstance(int nIdx) // FUNCTION: SHH 0x10ff1e60
{
	if (nIdx >= 0 && nIdx < m_dInstanceArray.Length())
		return m_dInstanceArray.At(nIdx);
	return 0;



}

// STUB: SHH 0x10ff1ea0 // The programmable modulator's formatted diagnostic and slots are unrecovered.





// STUB: SHH 0x10ff1f90 // The per-mapper scale and the instance scale helper are unrecovered.























void TFXGroupInstance::Scale(float fScale) // STUB: SHH 0x10ff20d0 // The existing instance scale call needs the retail inline helper body.
{
	m_fGroupScale *= fScale;
	if (m_paGroup.IsPtrValid())
	{
		for (int i = 0, n = m_dInstanceArray.Length(); i < n; ++i)
		{
			if (m_dInstanceArray[i])
				m_dInstanceArray[i]->Scale(fScale, false);
		}
	}
}




// STUB: SHH 0x10ff21c0 // Effect initialization and parent mapper offsets are unrecovered.































































// STUB: SHH 0x10ff23f0 // Emitter dimensional attribute updates and particle casts are unrecovered.























// STUB: SHH 0x10ff25d0 // Instance and mapper diagnostic formatting is unrecovered.




















































































































































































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
void TParticleGroupAssetTrack::AddTemplate(const char* pName) // STUB: SHH 0x10ff4130 // The hash insertion and temporary template name sequence still differ.
{
	if (s_done)
		return;

	ASSERTMSG(s_Processing, TString("Attempting to add a processed template, but no loading is tracked!"));
	if (s_nTemplate < sizeof(s_dTemplate) / sizeof(s_dTemplate[0]))
	{
		short idx;
		if (!s_hLookupTemplate.Find(idx, pName))
		{
			TString* pTemplate = new TString(pName);
			idx = static_cast<short>(s_dTemplateName.Add(pTemplate));
			s_hLookupTemplate.Insert(pName, idx);
		}
		s_dTemplate[s_nTemplate] = idx;
		++s_nTemplate;
	}
}

void TParticleGroupAssetTrack::End() // STUB: SHH 0x10ff42e0 // The ID conversion, asset record initialization and hash insertion still differ.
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


static int L_CompareEntry(TParticleGroupAssetTrack::TEntryGroup* const* p1, TParticleGroupAssetTrack::TEntryGroup* const* p2) // STUB: SHH 0x10ff5230 static L_CompareEntry // The original asset tracking sort that emits this comparator is unrecovered.
{
	if ((*p1)->m_id.Length())
		return StrCmp(*(*p1)->m_id, *(*p2)->m_id);
	return StrCmp(*(*p1)->m_group, *(*p2)->m_group);
}


// STUB: SHH 0x10ff4730 // Asset tracking aggregation and log output are unrecovered.













































void TFXGroupInstance::PlaySingleInstance(int nIdx) // FUNCTION: SHH 0x10ff2890
{
	if (m_dInstanceArray.Length() > nIdx)
	{
		TFXEventMapper* pEventMap = m_paGroup->GetEventMapper(nIdx);
		ActivateParticleInstance(nIdx, pEventMap);
		SendEvent(TFXEvent(PEM_TIME));
	}
}

// STUB: SHH 0x10ff2900 // The PC options list construction is unrecovered. (no PDB evidence: ?GetInstanceOptionsList@TFXGroupInstance@@QAEXAAUTOptionsList@@G@Z)


// Compiler-generated in this object:
// STUB: SHH 0x10ff6f60 // The base and particle-array destruction cleanup routine still differs. ??_GTRndParticleGroup@@UAEPAXI@Z
// STUB: SHH 0x10ff72e0 // The original particle attribute-copy path is incomplete. ??0TFXModAttribute@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10ff8a90 ??_E?$TArray@PAUTRndParticleGeom@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ff8ad0 ??_G?$TArray@PAUTFXInstance@@@@UAEPAXI@Z
// STUB: SHH 0x10ff8b10 // The owning call site for the vector-deleting destructor is unrecovered. ??_E?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ff9850 ??_E?$THashString@F$0GF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ff9b80 ??_E?$THashString@PAUTEntryGroup@TParticleGroupAssetTrack@@$0GF@@@UAEPAXI@Z

// STUB: SHH 0x10ff70c0 // The original particle attribute-copy path is incomplete. ?SetDimensions@TFXParticleEmitterObject@@QAEXUTFXModAttribute@@00@Z
// STUB: SHH 0x10ff7280 // The original particle attribute-copy path is incomplete. ?GetDimensions@TFXParticleEmitterObject@@QAEXAAUTFXModAttribute@@00@Z
// FUNCTION: SHH 0x10ff73a0 ?Find@?$THashString@F$0GF@@@QBE_NAAFPBD@Z
// STUB: SHH 0x10ff7460 // The shared hash template emits different code for insertion and allocation. ?Insert@?$THashString@F$0GF@@@QAEXPBDF@Z
// FUNCTION: SHH 0x10ff7620 ?Find@?$THashString@PAUTEntryGroup@TParticleGroupAssetTrack@@$0GF@@@QBE_NAAPAUTEntryGroup@TParticleGroupAssetTrack@@PBD@Z
// STUB: SHH 0x10ff76e0 // The shared hash template emits different code for insertion and allocation. ?Insert@?$THashString@PAUTEntryGroup@TParticleGroupAssetTrack@@$0GF@@@QAEXPBDPAUTEntryGroup@TParticleGroupAssetTrack@@@Z
// FUNCTION: SHH 0x10ff78a0 ?HashKey@?$THashString@F$0GF@@@QBEIPBD@Z
// FUNCTION: SHH 0x10ff7970 ?HashKey@?$THashString@PAUTEntryGroup@TParticleGroupAssetTrack@@$0GF@@@QBEIPBD@Z
// STUB: SHH 0x10ff7a40 // The shared hash template emits different code for node allocation. ?Allocate@?$THashAllocator@F@@QAEPAU?$THashNode@F@@XZ
// STUB: SHH 0x10ff7b00 // The shared hash template emits different code for node allocation. ?Allocate@?$THashAllocator@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEPAU?$THashNode@PAUTEntryGroup@TParticleGroupAssetTrack@@@@XZ
// FUNCTION: SHH 0x10ff7bc0 ??0?$TArray@PAUTRndParticleGeom@@@@QAE@XZ
// STUB: SHH 0x10ff7c40 // The shared array implementation emits different code for the destructor and heap-reset path. ??1?$TArray@PAUTRndParticleGeom@@@@UAE@XZ
// FUNCTION: SHH 0x10ff7d30 ?OnHeapSwitch@?$TArray@PAUTRndParticleGeom@@@@UAEXXZ
// STUB: SHH 0x10ff7d70 // The shared array implementation emits different code for the heap callback and its array state changes. ?OnHeapReset@?$TArray@PAUTRndParticleGeom@@@@UAEXXZ
// STUB: SHH 0x10ff7e30 // The shared array implementation emits different code for the capacity-change path. ?SetAllocLength@?$TArray@PAUTRndParticleGeom@@@@QAEXH@Z
// FUNCTION: SHH 0x10ff7fe0 ??0?$TArray@PAUTFXInstance@@@@QAE@XZ
// STUB: SHH 0x10ff8060 // The shared array implementation emits different code for the destructor and heap-reset path. ??1?$TArray@PAUTFXInstance@@@@UAE@XZ
// FUNCTION: SHH 0x10ff8150 ?Clear@?$TArray@PAUTFXInstance@@@@QAEXXZ
// FUNCTION: SHH 0x10ff81d0 ?OnHeapSwitch@?$TArray@PAUTFXInstance@@@@UAEXXZ
// STUB: SHH 0x10ff8210 // The shared array implementation emits different code for the heap callback and its array state changes. ?OnHeapReset@?$TArray@PAUTFXInstance@@@@UAEXXZ
// STUB: SHH 0x10ff82d0 // The shared array implementation emits different code for the element insertion and growth path. ?Add@?$TArray@PAUTFXInstance@@@@QAEHABQAUTFXInstance@@@Z
// STUB: SHH 0x10ff8430 // The owning call site for the element removal path is unrecovered. ?Remove@?$TArray@PAUTFXInstance@@@@QAE_NH@Z
// STUB: SHH 0x10ff84a0 // The original particle instance cast and its calling path are unrecovered. ??$rtti_cast@UTFXParticleInstance@@@@YAPAUTFXParticleInstance@@PAUTRTTI@@@Z
// STUB: SHH 0x10ff8510 // The owning call site for the destructor and heap-reset path is unrecovered. ??1?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@UAE@XZ
// STUB: SHH 0x10ff8600 // The owning call site for the heap callback and its array state changes is unrecovered. ?OnHeapSwitch@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@UAEXXZ
// STUB: SHH 0x10ff8640 // The owning call site for the heap callback and its array state changes is unrecovered. ?OnHeapReset@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@UAEXXZ
// STUB: SHH 0x10ff8700 // The owning call site for the element insertion and growth path is unrecovered. ?Add@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEHABQAUTEntryGroup@TParticleGroupAssetTrack@@@Z
// STUB: SHH 0x10ff8860 // The owning call site for the sort overload is unrecovered. ?Sort@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEXP6AHPBQAUTEntryGroup@TParticleGroupAssetTrack@@0@Z@Z
// STUB: SHH 0x10ff8890 // The owning call site for the owning pointer-array cleanup is unrecovered. ??$ClearAndDelete@U?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@@@YAXAAU?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@@Z
// STUB: SHH 0x10ff89b0 // The owning call site for the owning pointer-array cleanup is unrecovered. ??$ClearAndDelete@U?$TArray@PAUTString@@@@@@YAXAAU?$TArray@PAUTString@@@@@Z
// FUNCTION: SHH 0x10ff8b50 ?Erase@?$TArray@PAUTRndParticleGeom@@@@QAEXPAPAUTRndParticleGeom@@0@Z
// STUB: SHH 0x10ff8c30 // The shared array implementation emits different code for the element allocation path. ?Allocate@?$TArray@PAUTRndParticleGeom@@@@CAPAPAUTRndParticleGeom@@H@Z
// FUNCTION: SHH 0x10ff8c80 ?At@?$TArray@PAUTFXInstance@@@@QAEAAPAUTFXInstance@@H@Z
// FUNCTION: SHH 0x10ff8d70 ?Erase@?$TArray@PAUTFXInstance@@@@QAEXPAPAUTFXInstance@@0@Z
// FUNCTION: SHH 0x10ff8e50 ?Expand@?$TArray@PAUTFXInstance@@@@AAEXH@Z
// FUNCTION: SHH 0x10ff8ef0 ?MoveToNewBuffer@?$TArray@PAUTFXInstance@@@@AAEXXZ
// STUB: SHH 0x10ff8fa0 // The owning call site for the element cleanup path is unrecovered. ?Clear@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEXXZ
// STUB: SHH 0x10ff9020 // The owning call site for the bounds-checked element access is unrecovered. ?At@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEAAPAUTEntryGroup@TParticleGroupAssetTrack@@H@Z
// STUB: SHH 0x10ff9110 // The owning call site for the sort overload is unrecovered. ?Sort@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEXHHP6AHPBQAUTEntryGroup@TParticleGroupAssetTrack@@0@Z@Z
// STUB: SHH 0x10ff9220 // The owning call site for the buffer growth path is unrecovered. ?Expand@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@AAEXH@Z
// STUB: SHH 0x10ff92c0 // The owning call site for the buffer move and element copy path is unrecovered. ?MoveToNewBuffer@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@AAEXXZ
// STUB: SHH 0x10ff9370 // The shared array implementation emits different code for the capacity-change path. ?SetAllocLength@?$TArray@PAUTFXInstance@@@@QAEXH@Z
// STUB: SHH 0x10ff9520 // The shared array implementation emits different code for the element allocation path. ?Allocate@?$TArray@PAUTFXInstance@@@@CAPAPAUTFXInstance@@H@Z
// STUB: SHH 0x10ff9570 // The owning call site for the capacity-change path is unrecovered. ?SetAllocLength@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEXH@Z
// STUB: SHH 0x10ff9720 // The owning call site for the element allocation path is unrecovered. ?Allocate@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@CAPAPAUTEntryGroup@TParticleGroupAssetTrack@@H@Z
// STUB: SHH 0x10ff9770 // The owning call site for the element removal path is unrecovered. ?Erase@?$TArray@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEXPAPAUTEntryGroup@TParticleGroupAssetTrack@@0@Z
// FUNCTION: SHH 0x10ff9890 ??1?$THashString@F$0GF@@@UAE@XZ
// FUNCTION: SHH 0x10ff9950 ?Clear@?$THashString@F$0GF@@@QAEXXZ
// FUNCTION: SHH 0x10ff9aa0 ??1?$THashAllocator@F@@QAE@XZ
// FUNCTION: SHH 0x10ff9b00 ?Free@?$THashAllocator@F@@QAEPAU?$THashNode@F@@PAU2@@Z
// FUNCTION: SHH 0x10ff9bc0 ??1?$THashString@PAUTEntryGroup@TParticleGroupAssetTrack@@$0GF@@@UAE@XZ
// FUNCTION: SHH 0x10ff9c80 ?Clear@?$THashString@PAUTEntryGroup@TParticleGroupAssetTrack@@$0GF@@@QAEXXZ
// FUNCTION: SHH 0x10ff9dd0 ??1?$THashAllocator@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAE@XZ
// FUNCTION: SHH 0x10ff9e30 ?Free@?$THashAllocator@PAUTEntryGroup@TParticleGroupAssetTrack@@@@QAEPAU?$THashNode@PAUTEntryGroup@TParticleGroupAssetTrack@@@@PAU2@@Z
