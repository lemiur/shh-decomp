// include: c:\slayer\PC
#include <Slayer\standard\TPropertySystem.h>
#include "StdDynArray.hpp"
#include "IAnimatedMesh.h"
#include "InstanceManager.h"
#include "../../GMesh/GMAnimMesh.h"
#include "TProperty.h"
#include "StdRTTI.h"
#include "StdMathBound.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "GPhysicsInterface.h"
#include "../THavokRagdollManager.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/rndModel.h"
INSTANCE_IMPLEMENT(IAnimatedMesh, IMesh) // FUNCTION: SHH 0x1034b550 // FUNCTION: SHH 0x1034b560 // FUNCTION: SHH 0x1034b570 // FUNCTION: SHH 0x1034b580 // FUNCTION: SHH 0x1034b590

IAnimatedMesh::~IAnimatedMesh() // FUNCTION: SHH 0x1034b710
{
}

void IAnimatedMesh::RefreshSequenceList() // FUNCTION: SHH 0x1034b7a0 // Awaiting comparison of the temporary strings and unwind handlers.
{
	m_dSequenceList.Clear();
	m_dSequenceList.Add("None");
	m_dSequenceList.Add("[Advance on trigger]");
	m_SequenceManager.GetSequenceNames(m_dSequenceList);
}

void IAnimatedMesh::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1034b850
{
	IMesh::SlayEd_QueryDrawInfo(dList);
	RefreshSequenceList();
}

bool IAnimatedMesh::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x1034ba80
{
	IObject::SerializePersistentData(aArchive);
	m_SequenceManager.SerializePersistentData(aArchive);
	return aArchive.errorMessage == 0;
}

void IAnimatedMesh::PreCache() // FUNCTION: SHH 0x1034bac0
{
	IMesh::PreCache();
	m_SequenceManager.PreCache();
}

bool IAnimatedMesh::Init() // STUB: SHH 0x1034baf0 // Retail reserves four more frame bytes around the blend-shape flag call.
{
	Mem_PushCategory("AnimatedMesh", MEMORYGROUP_ENVIRONMENT_ART);
	if (!IMesh::Init())
	{
		Mem_PopCategory("AnimatedMesh");
		return false;
	}

	if (m_pMesh)
	{
		m_SequenceManager.Init(this, m_pMesh);
		if (m_pMesh->m_pModel.IsResourceValid())
			m_pMesh->m_pModel->VisualHint_SetDisableBlendShapeFade(true);
	}

	Mem_PopCategory("AnimatedMesh");
	return true;
}

void IAnimatedMesh::InitInLevel() // FUNCTION: SHH 0x1034bbc0
{
	IObject::InitInLevel();
	m_fAnimationLimitDistance = (float)((double)m_fAnimationLimitDistance * (double)m_fAnimationLimitDistance);
}

float IAnimatedMesh::GetRadius() // STUB: SHH 0x1034bc00
{
	TBoundBox bound;
	Phys_GetAABB(bound);
	return (bound.m_vMax - bound.m_vMin).Length() * 0.5;
}

void IAnimatedMesh::PostLoadMesh() // FUNCTION: SHH 0x1034bc50
{
	IMesh::PostLoadMesh();
}

void IAnimatedMesh::InitBounds() // FUNCTION: SHH 0x1034bc70
{
	if (m_pMesh->GetRagdollMgr() && m_pMesh->GetRagdollMgr()->HasRagdoll())
	{
		physics::InitPhysics(this);
		physics::sim::SetupRagdoll(this);
	}
	else
		IMesh::InitBounds();
}

void IAnimatedMesh::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x1034bff0
{
	TGMAnimMesh* pAnimMesh = rtti_cast<TGMAnimMesh>(m_pMesh);
	if (pAnimMesh)
	{
		pAnimMesh->SetDirty();
	}
	IMesh::Mtx_SetWorld(input, bUpdateRigidBodies);
}

void IAnimatedMesh::Trigger() // FUNCTION: SHH 0x1034c040
{
	m_SequenceManager.StartAnimation();
}

void IAnimatedMesh::UnTrigger() // FUNCTION: SHH 0x1034c060
{
	m_SequenceManager.StopAnimation();
}

void IAnimatedMesh::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) // FUNCTION: SHH 0x1034c080
{
	IMesh::GetAsTarget(aProspect, pTriggerer, aTransform);
}

TGameFacialAnimation* IAnimatedMesh::GetFA() // FUNCTION: SHH 0x1034c0b0
{
	if (m_pMesh)
	{
		TGMAnimMesh* pAnimMesh = rtti_cast<TGMAnimMesh>(m_pMesh);
		if (pAnimMesh)
		{
			return &pAnimMesh->m_facialAnimation;
		}
	}
	return 0;
}

void IAnimatedMesh::QueryMessages(TArray<TString>& dMessageList) // FUNCTION: SHH 0x1034c530
{
	dMessageList.Add("StartAnimation");
	dMessageList.Add("StopAnimation");
}

void IAnimatedMesh::PlaySequence(const TString& sequenceName) // STUB: SHH 0x1034c5c0 // Retail places the At() temporary above the inlined operator== locals.
{
	for (int i = 0, nSequences = m_SequenceManager.m_dSequences.Length(); i < nSequences; i++)
	{
		if (sequenceName == m_SequenceManager.m_dSequences.At(i).m_SequenceName)
			m_SequenceManager.Trans(m_SequenceManager.m_dSequences.At(i).m_SequenceName, 0, 0, 0.0f, false);
	}
}

void IAnimatedMesh::Event_Die(TEventParams_Die& params) // FUNCTION: SHH 0x1034c890
{
}

void IAnimatedMesh::Event_CineStart(IStreamedCinematicManager* pStrmCinMgr) // FUNCTION: SHH 0x1034c8a0
{
	RemoveHighlight();
	IMesh::Event_CineStart(pStrmCinMgr);
}

void IAnimatedMesh::Event_CineEnd() // FUNCTION: SHH 0x1034c8d0
{
	IMesh::Event_CineEnd();
}

void TMesh_Sequence::SerializePersistentData(TArchive& archive) // FUNCTION: SHH 0x1034cdc0
{
	archive << m_AnimationTime;
}

TMesh_SequenceManager::TMesh_SequenceManager() // FUNCTION: SHH 0x1034d240 // Awaiting comparison of the constructor unwind handler.
	: m_pOwner(0)
	, m_pMesh(0)
	, m_CurrentSequenceIndex(0)
	, m_IsAnimating(false)
	, m_StartAnimating(true)
{
}

void TMesh_SequenceManager::SerializePersistentData(TArchive& archive) // FUNCTION: SHH 0x1034d380 // Awaiting comparison of the loop and archive calls.
{
	archive << m_CurrentSequenceIndex;
	archive << m_FirstSequenceName;
	for (int i = 0, nSequences = m_dSequences.Length(); i < nSequences; ++i)
	{
		m_dSequences[i].SerializePersistentData(archive);
	}
}

void TMesh_SequenceManager::PreCache() // FUNCTION: SHH 0x1034d400
{
	for (int i = 0, nSequences = m_dSequences.Length(); i < nSequences; ++i)
	{
		m_dSequences[i].PreCache();
	}
}

void TMesh_SequenceManager::StartAnimation() // FUNCTION: SHH 0x1034db00
{
	if (m_IsAnimating)
		return;
	if (m_dSequences.IsEmpty())
		return;
	Trans(m_FirstSequenceName, 0, 0, 0.0f, false);
}

void TMesh_SequenceManager::StopAnimation() // FUNCTION: SHH 0x1034db50
{
	m_IsAnimating = false;
	m_pOwner->SetManagerFlags(m_pOwner->managerFlags & ~8);
}

void TMesh_SequenceManager::GetSequenceNames(TArray<TString>& dSequenceNameList) // FUNCTION: SHH 0x1034db80
{
	for (int i = 0, nSequences = m_dSequences.Length(); i < nSequences; ++i)
	{
		dSequenceNameList.Add(m_dSequences[i].m_SequenceName);
	}
}

int TMesh_SequenceManager::GetIndexOfSequence(const TString& sequenceName) // FUNCTION: SHH 0x1034dbd0 // Awaiting comparison of the inlined string comparison.
{
	for (int i = 0, nSequences = m_dSequences.Length(); i < nSequences; ++i)
	{
		if (sequenceName == m_dSequences[i].m_SequenceName)
			return i;
	}
	return -1;
}

// FUNCTION: SHH 0x1034e7d0 ?GetTypeInfo@IAnimatedMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1034e800 ?GetParentTypeInfo@IAnimatedMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1034e830 ?GetTypeName@IAnimatedMesh@@UAEPBDXZ
// FUNCTION: SHH 0x1034e850 ?IsEditorType@IAnimatedMesh@@UBE_NXZ
// FUNCTION: SHH 0x1034e860 ??_EIAnimatedMesh@@UAEPAXI@Z
struct TArchive;
struct TProperty;
struct TRTTI;

TMesh_HitReaction::TMesh_HitReaction() // FUNCTION: SHH 0x1034dc70
{
	m_bRemoveWhenPlayed = false;
}

struct TMesh_HitReaction;
struct TMesh_Sequence;

// FUNCTION: SHH 0x1034e910 ??0?$TArray@UTMesh_Sequence@@@@QAE@XZ
// FUNCTION: SHH 0x1034e990 ??1?$TArray@UTMesh_Sequence@@@@UAE@XZ
// FUNCTION: SHH 0x1034eab0 ?OnHeapSwitch@?$TArray@UTMesh_Sequence@@@@UAEXXZ
// FUNCTION: SHH 0x1034eaf0 ?OnHeapReset@?$TArray@UTMesh_Sequence@@@@UAEXXZ
// FUNCTION: SHH 0x1034ebe0 ??0?$TArray@UTMesh_HitReaction@@@@QAE@XZ
// FUNCTION: SHH 0x1034ec60 ??1?$TArray@UTMesh_HitReaction@@@@UAE@XZ
// FUNCTION: SHH 0x1034ed80 ?OnHeapSwitch@?$TArray@UTMesh_HitReaction@@@@UAEXXZ
// FUNCTION: SHH 0x1034edc0 ?OnHeapReset@?$TArray@UTMesh_HitReaction@@@@UAEXXZ
// FUNCTION: SHH 0x1034eeb0 ?Remove@?$TArray@UTMesh_HitReaction@@@@QAE_NH@Z
// FUNCTION: SHH 0x1034ef90 ??_E?$TArray@UTMesh_Sequence@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1034efd0 ??_E?$TArray@UTMesh_HitReaction@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1034f010 ?At@?$TArray@UTMesh_Sequence@@@@QAEAAUTMesh_Sequence@@H@Z
// FUNCTION: SHH 0x1034f100 ?At@?$TArray@UTMesh_Sequence@@@@QBEABUTMesh_Sequence@@H@Z
// FUNCTION: SHH 0x1034f1f0 ?At@?$TArray@UTMesh_HitReaction@@@@QAEAAUTMesh_HitReaction@@H@Z
// FUNCTION: SHH 0x1034f2e0 ?Erase@?$TArray@UTMesh_HitReaction@@@@QAEXPAUTMesh_HitReaction@@0@Z
// FUNCTION: SHH 0x103517e0 ?Remove@?$TArray@UTMesh_Sequence@@@@QAE_NH@Z
// FUNCTION: SHH 0x10351850 ?SetLength@?$TArray@UTMesh_HitReaction@@@@QAEXHABUTMesh_HitReaction@@@Z
// FUNCTION: SHH 0x10351990 ?Add@?$TArray@UTMesh_HitReaction@@@@QAEHABUTMesh_HitReaction@@@Z
// FUNCTION: SHH 0x10351fd0 ?Erase@?$TArray@UTMesh_Sequence@@@@QAEXPAUTMesh_Sequence@@0@Z
// FUNCTION: SHH 0x103520f0 ?Expand@?$TArray@UTMesh_Sequence@@@@AAEXH@Z
// FUNCTION: SHH 0x10352210 ?Expand@?$TArray@UTMesh_HitReaction@@@@AAEXH@Z
// FUNCTION: SHH 0x103522b0 ?MoveToNewBuffer@?$TArray@UTMesh_HitReaction@@@@AAEXXZ
// FUNCTION: SHH 0x10352330 ?SetAllocLength@?$TArray@UTMesh_Sequence@@@@QAEXH@Z
// FUNCTION: SHH 0x10352490 ?Allocate@?$TArray@UTMesh_Sequence@@@@CAPAUTMesh_Sequence@@H@Z
// FUNCTION: SHH 0x103525a0 ?SetAllocLength@?$TArray@UTMesh_HitReaction@@@@QAEXH@Z
// FUNCTION: SHH 0x10352700 ?Allocate@?$TArray@UTMesh_HitReaction@@@@CAPAUTMesh_HitReaction@@H@Z
// FUNCTION: SHH 0x103529b0 ?CreateInstance@?$TScriptDefTemplate@UIAnimatedMesh@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10352b30 ?GetTypeInfo@?$TScriptDefTemplate@UIAnimatedMesh@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10352b60 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAnimatedMesh@@@@MAEPAUIInstance@@XZ

template TArray<TMesh_Sequence>::TArray();
template TArray<TMesh_Sequence>::~TArray();
template void TArray<TMesh_Sequence>::OnHeapSwitch();
template void TArray<TMesh_Sequence>::OnHeapReset();
template TArray<TMesh_HitReaction>::TArray();
template TArray<TMesh_HitReaction>::~TArray();
template void TArray<TMesh_HitReaction>::OnHeapSwitch();
template void TArray<TMesh_HitReaction>::OnHeapReset();
template bool TArray<TMesh_HitReaction>::Remove(int);
template TMesh_Sequence& TArray<TMesh_Sequence>::At(int);
template TMesh_Sequence const& TArray<TMesh_Sequence>::At(int)const ;
template TMesh_HitReaction& TArray<TMesh_HitReaction>::At(int);
template void TArray<TMesh_HitReaction>::Erase(TMesh_HitReaction*, TMesh_HitReaction*);
template bool TArray<TMesh_Sequence>::Remove(int);
template void TArray<TMesh_HitReaction>::SetLength(int, TMesh_HitReaction const&);
template int TArray<TMesh_HitReaction>::Add(TMesh_HitReaction const&);
template void TArray<TMesh_Sequence>::Erase(TMesh_Sequence*, TMesh_Sequence*);
template void TArray<TMesh_Sequence>::Expand(int);
template void TArray<TMesh_HitReaction>::Expand(int);
template void TArray<TMesh_HitReaction>::MoveToNewBuffer();
template void TArray<TMesh_Sequence>::SetAllocLength(int);
template TMesh_Sequence* TArray<TMesh_Sequence>::Allocate(int);
template void TArray<TMesh_HitReaction>::SetAllocLength(int);
template TMesh_HitReaction* TArray<TMesh_HitReaction>::Allocate(int);
template IInstance* TScriptDefTemplate<IAnimatedMesh>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<IAnimatedMesh>::GetTypeInfo();
template IInstance* TScriptDefTemplate<IAnimatedMesh>::CreateDefaultInstance();

// FUNCTION: SHH 0x1034fae0 ??1?$TProperty_GroupList@UTMesh_HitReaction@@@@UAE@XZ
template TProperty_GroupList<TMesh_HitReaction>::~TProperty_GroupList();
// FUNCTION: SHH 0x1034fb70 ??1?$TProperty_GroupList@UTMesh_Sequence@@@@UAE@XZ
template TProperty_GroupList<TMesh_Sequence>::~TProperty_GroupList();
// FUNCTION: SHH 0x1034fc00 ?GetTypeInfo@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TMesh_HitReaction>::GetTypeInfo()const ;
// FUNCTION: SHH 0x1034fc30 ?IsTypeOf@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TMesh_HitReaction>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x1034fcb0 ?GetParentTypeInfo@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TMesh_HitReaction>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x1034fce0 ?GetTypeName@?$TProperty_GroupList@UTMesh_HitReaction@@@@UAEPBDXZ
template char const* TProperty_GroupList<TMesh_HitReaction>::GetTypeName();
// FUNCTION: SHH 0x1034fd00 ?NewProperty@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TMesh_HitReaction>::NewProperty()const ;
// FUNCTION: SHH 0x1034fde0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TMesh_HitReaction>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x1034fe10 ?GetValue@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBEPAUTMesh_HitReaction@@QAXF@Z
template TMesh_HitReaction* TProperty_GroupList<TMesh_HitReaction>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x1034feb0 ?SetValue@?$TProperty_GroupList@UTMesh_HitReaction@@@@UAEXPAXABQAUTMesh_HitReaction@@F@Z
template void TProperty_GroupList<TMesh_HitReaction>::SetValue(void*, TMesh_HitReaction* const&, short);
// FUNCTION: SHH 0x1034ffc0 ?SerializeList@?$TProperty_GroupList@UTMesh_HitReaction@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TMesh_HitReaction>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10350110 ?SerializeItem@?$TProperty_GroupList@UTMesh_HitReaction@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TMesh_HitReaction>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10350170 ?ConstrainItem@?$TProperty_GroupList@UTMesh_HitReaction@@@@MAEXPAXF@Z
template void TProperty_GroupList<TMesh_HitReaction>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x103501b0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::NewProperty()const ;
// FUNCTION: SHH 0x10350260 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10350340 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10350380 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x103503c0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10350420 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103504a0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::Constrain(void*, short);
// FUNCTION: SHH 0x10350550 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTMesh_HitReaction@@@@QAX@Z
template TArray<TMesh_HitReaction>& TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::GetList(void* const)const ;
// FUNCTION: SHH 0x103505b0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTMesh_HitReaction@@QAXF@Z
template TMesh_HitReaction& TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10350670 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x103506f0 ?GetTypeInfo@?$TProperty_GroupList@UTMesh_Sequence@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TMesh_Sequence>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10350720 ?IsTypeOf@?$TProperty_GroupList@UTMesh_Sequence@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TMesh_Sequence>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x103507a0 ?GetParentTypeInfo@?$TProperty_GroupList@UTMesh_Sequence@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TMesh_Sequence>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x103507d0 ?GetTypeName@?$TProperty_GroupList@UTMesh_Sequence@@@@UAEPBDXZ
template char const* TProperty_GroupList<TMesh_Sequence>::GetTypeName();
// FUNCTION: SHH 0x103507f0 ?NewProperty@?$TProperty_GroupList@UTMesh_Sequence@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TMesh_Sequence>::NewProperty()const ;
// FUNCTION: SHH 0x103508d0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTMesh_Sequence@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TMesh_Sequence>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10350900 ?GetValue@?$TProperty_GroupList@UTMesh_Sequence@@@@UBEPAUTMesh_Sequence@@QAXF@Z
template TMesh_Sequence* TProperty_GroupList<TMesh_Sequence>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x103509a0 ?SetValue@?$TProperty_GroupList@UTMesh_Sequence@@@@UAEXPAXABQAUTMesh_Sequence@@F@Z
template void TProperty_GroupList<TMesh_Sequence>::SetValue(void*, TMesh_Sequence* const&, short);
// FUNCTION: SHH 0x10350ab0 ?SerializeList@?$TProperty_GroupList@UTMesh_Sequence@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TMesh_Sequence>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10350c00 ?SerializeItem@?$TProperty_GroupList@UTMesh_Sequence@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TMesh_Sequence>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10350c60 ?ConstrainItem@?$TProperty_GroupList@UTMesh_Sequence@@@@MAEXPAXF@Z
template void TProperty_GroupList<TMesh_Sequence>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10350ca0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::NewProperty()const ;
// FUNCTION: SHH 0x10350d50 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10350e30 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10350e70 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10350eb0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10350f10 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10350f90 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::Constrain(void*, short);
// FUNCTION: SHH 0x10351040 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTMesh_Sequence@@@@QAX@Z
template TArray<TMesh_Sequence>& TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::GetList(void* const)const ;
// FUNCTION: SHH 0x103510a0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTMesh_Sequence@@QAXF@Z
template TMesh_Sequence& TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10351160 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10351b80 ??$rtti_cast@U?$TProperty_GroupList@UTMesh_HitReaction@@@@@@YAPAU?$TProperty_GroupList@UTMesh_HitReaction@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TMesh_HitReaction>* rtti_cast<TProperty_GroupList<TMesh_HitReaction> >(TRTTI*);
// FUNCTION: SHH 0x10351bf0 ??$rtti_cast@U?$TProperty_GroupList@UTMesh_Sequence@@@@@@YAPAU?$TProperty_GroupList@UTMesh_Sequence@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TMesh_Sequence>* rtti_cast<TProperty_GroupList<TMesh_Sequence> >(TRTTI*);
// FUNCTION: SHH 0x10351220 ??_E?$TProperty_GroupList@UTMesh_Sequence@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10351450 ?SetLength@?$TArray@UTMesh_Sequence@@@@QAEXHABUTMesh_Sequence@@@Z
template void TArray<TMesh_Sequence>::SetLength(int, TMesh_Sequence const&);
// FUNCTION: SHH 0x10351590 ?Add@?$TArray@UTMesh_Sequence@@@@QAEHABUTMesh_Sequence@@@Z
template int TArray<TMesh_Sequence>::Add(TMesh_Sequence const&);
// FUNCTION: SHH 0x10352190 ?MoveToNewBuffer@?$TArray@UTMesh_Sequence@@@@AAEXXZ
template void TArray<TMesh_Sequence>::MoveToNewBuffer();

// FUNCTION: SHH 0x1034f3f0 ??$Prop_AddGrpList__@UTMesh_HitReaction@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTMesh_HitReaction@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TMesh_HitReaction, TScriptDef>(const char*, TArray<TMesh_HitReaction>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x1034f730 ??$Prop_AddGrpList__@UTMesh_Sequence@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTMesh_Sequence@@@@FG0H@Z // Mixed retail include-path capitalization for property and array headers is unresolved.
template TProperty* TPropertySystem::Prop_AddGrpList__<TMesh_Sequence, TScriptDef>(const char*, TArray<TMesh_Sequence>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x103511e0 ??_G?$TProperty_GroupList@UTMesh_HitReaction@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1034ef20 ??$rtti_cast@UTGMAnimMesh@@@@YAPAUTGMAnimMesh@@PAUTRTTI@@@Z
template TGMAnimMesh* rtti_cast<TGMAnimMesh>(TRTTI*);

// FUNCTION: SHH 0x1034fa80 ??4TMesh_HitReaction@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1034fb00 ??1TMesh_HitReaction@@QAE@XZ
// FUNCTION: SHH 0x1034fb90 ??1TMesh_Sequence@@QAE@XZ
// FUNCTION: SHH 0x10351260 ??4TMesh_Sequence@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10351c60 ??0TMesh_Sequence@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10351e10 ??_GTMesh_Sequence@@QAEPAXI@Z
// FUNCTION: SHH 0x10351ea0 ??0TMesh_HitReaction@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10351f40 ??_GTMesh_HitReaction@@QAEPAXI@Z
// FUNCTION: SHH 0x103524e0 ??$UninitializedCopy@PAUTMesh_Sequence@@PAU1@@opt@@YAXPAUTMesh_Sequence@@00@Z
// FUNCTION: SHH 0x10352750 ??$UninitializedCopy@PAUTMesh_HitReaction@@PAU1@@opt@@YAXPAUTMesh_HitReaction@@00@Z
// FUNCTION: SHH 0x10352810 ??$Move@PAUTMesh_Sequence@@PAU1@@opt@@YAXPAUTMesh_Sequence@@00@Z
// FUNCTION: SHH 0x103528e0 ??$Move@PAUTMesh_HitReaction@@PAU1@@opt@@YAXPAUTMesh_HitReaction@@00@Z
// FUNCTION: SHH 0x103513d0 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10351410 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10352d00 ??_E?$TScriptDefTemplate@UIAnimatedMesh@@@@UAEPAXI@Z




















































static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}




TMesh_Sequence::TMesh_Sequence() : m_Tween(3), m_Skip(0), m_LoopAmount(1), m_LoopCounter(0), m_AnimationIndex(-1), m_AnimationTime(0.0f), m_AnimationLength(0.0f), m_Speed(1.0f), m_pManager(NULL), m_pTriggerOnStart(NULL), m_pTriggerOnLoop(NULL), m_pTriggerOnStartOnce(NULL), m_pTriggerOnLoopOnce(NULL), m_RandomStartFrame(false) // FUNCTION: SHH 0x1034ca60
{
}




void TMesh_Sequence::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1034cb90
{
	TProperty* pProp = NULL;

	pProp = pScriptDef->Prop_AddRes("Animation", "animation\\", "animation\\", ".hka", m_AnimationName, 0);
	pProp->nSlayEdPropType = 2;

	pProp = pScriptDef->Prop_AddStr("SequenceName", m_SequenceName, 0);
	pProp->SetHelpText("The name of the sequence for lookup purposes.");

	pProp = pScriptDef->Prop_AddDynDrpStr("Next Sequence Name", m_NextSequenceName, 0, IAnimatedMesh::m_dSequenceList);
	pProp->SetHelpText("The name of the next sequence to play after this one.");

	pScriptDef->Prop_AddInt("Tween", m_Tween, 0, INT_MIN, INT_MAX);
	pScriptDef->Prop_AddInt("Skip", m_Skip, 0, INT_MIN, INT_MAX);
	pScriptDef->Prop_AddFlt("Speed", m_Speed, 0, -1.0e38f, 1.0e38f);

	pProp = pScriptDef->Prop_AddInt("Loop Amount", m_LoopAmount, 0, INT_MIN, INT_MAX);
	pProp->SetHelpText("The number of times the animation will loop. 0 means infinite.");

	pProp = pScriptDef->Prop_AddBool("Random Start Frame", m_RandomStartFrame, 0);
	pProp->SetHelpText("When TRUE a random start frame is chosen between the first and last frame of the animation.");

	pProp = pScriptDef->Prop_AddInstPtr("Trigger On Start", m_pTriggerOnStart, 0);

	pProp = pScriptDef->Prop_AddInstPtr("Trigger On Loop", m_pTriggerOnLoop, 0);
	pProp->SetHelpText("This trigger is sent each time the sequence loops or ends.");

	pProp = pScriptDef->Prop_AddInstPtr("Trigger On Start Once", m_pTriggerOnStartOnce, 0);

	pProp = pScriptDef->Prop_AddInstPtr("Trigger On Loop Once", m_pTriggerOnLoopOnce, 0);
	pProp->SetHelpText("This trigger is sent when the sequence loops or ends. It is sent only once.");
}












void TMesh_Sequence::OnStart() // FUNCTION: SHH 0x1034cdf0
{
	if (m_pTriggerOnStart)
		m_pManager->m_pOwner->SendTrigger(m_pTriggerOnStart, false);

	if (m_pTriggerOnStartOnce)
	{
		m_pManager->m_pOwner->SendTrigger(m_pTriggerOnStartOnce, false);
		m_pTriggerOnStartOnce = NULL;
	}
}




void TMesh_Sequence::OnLoop() // FUNCTION: SHH 0x1034ced0
{
	if (m_pTriggerOnLoop)
		m_pManager->m_pOwner->SendTrigger(m_pTriggerOnLoop, false);

	if (m_pTriggerOnLoopOnce)
	{
		m_pManager->m_pOwner->SendTrigger(m_pTriggerOnLoopOnce, false);
		m_pTriggerOnLoopOnce = NULL;
	}
}




void TMesh_Sequence::PreCache() // STUB: SHH 0x1034cfb0 // Retail builds the filename before the resource-manager temps, as an implicit conversion would; the explicit temporary copies it and the bare TString is ambiguous.
{
	IEngine()->Res()->PreCache(TFileName(m_AnimationName, LOWERCASE), RESOURCETYPE_SKELETON_ANIM, 0);
}




void TMesh_Sequence::Init(TMesh_SequenceManager* pManager) // STUB: SHH 0x1034d020 // Retail evaluates the resource manager before the TIDString argument and ends the filename lifetime before Lock.
{
	TFileName fileName(m_AnimationName);
	m_AnimationHandle.m_pResBase = IEngine()->Res()->GetResource(TIDString(fileName.GetFile(REMOVE_EXT)), RESOURCETYPE_SKELETON_ANIM);

	IEngine()->Res()->Lock(m_AnimationHandle.m_pResBase, NULL);

	if (m_AnimationHandle.IsPtrValid())
		Warning(WARNING_LevelDesign, TString("Missing animation %s for Mesh Sequence %s", *m_AnimationName, *m_SequenceName));

	m_AnimationLength = TAnimationAPI::Anim_GetLength(m_AnimationHandle);
	m_pManager = pManager;
}























void TMesh_SequenceManager::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1034d2c0
{
	TProperty* pProp = NULL;

	pProp = pScriptDef->Prop_AddBool("Start Animating", m_StartAnimating, 0);
	pProp->SetHelpText("If TRUE, the animation starts after load.");

	pProp = pScriptDef->Prop_AddDynDrpStr("First Sequence Name", m_FirstSequenceName, 0, IAnimatedMesh::m_dSequenceList);
	pProp->SetHelpText("Used if 'Start Animating' is set to true.  The name of the first sequence to play.");

	pProp = pScriptDef->Prop_AddGrpList_("Sequences", m_dSequences, 0x100, 0, __FILE__, __LINE__);
	pProp->SetHelpText("List of sequences.");
}

























































































































































































































































void TMesh_HitReaction::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1034dce0
{
	TProperty* pProp = NULL;

	pProp = pScriptDef->Prop_AddStr("Object Name", m_ObjectName, 0);
	pProp->SetHelpText("The name of the object hitting the mesh.");

	pProp = pScriptDef->Prop_AddDynDrpStr("Sequence Name", m_SequenceName, 0, IAnimatedMesh::m_dSequenceList);
	pProp->SetHelpText("The name of the sequence to play when this reaction occurs.");

	pProp = pScriptDef->Prop_AddStr("Character Sequence Name", m_CharacterSequence, 0);
	pProp->SetHelpText("The name of the sequence the character needs to be in.");

	pProp = pScriptDef->Prop_AddBool("Remove When Played", m_bRemoveWhenPlayed, 0);
	pProp->SetHelpText("Should this reaction be removed from the list when played once.");
}
