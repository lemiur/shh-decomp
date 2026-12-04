// include: c:\slayer\PC
#include <Slayer\standard\TPropertySystem.h>
#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "IObject.h"
#include "ISectorInfo.h"
#include "IStreamGroup.h"
#include "IEnabler.h"
#include "ILightEffectsManager.h"
#include "IInstance.h"
#include "StdHash.h"
#include "InstanceManager.h"
#include "TProperty.h"
#include "StdRTTI.h"
#include "GO.h"
#include "GOTypes.h"
#include "TCinematics.h"
#include "TCinematic.h"
#include <InstanceProperties.hpp>
#include "../gameexec.h"
#include "../Manager_Object.h"
#include "ICharacter.h"





















































































































INSTANCE_IMPLEMENT(IObject, IInstance) // FUNCTION: SHH 0x10339370 // FUNCTION: SHH 0x10339380 // FUNCTION: SHH 0x10339390 // FUNCTION: SHH 0x103393a0 // FUNCTION: SHH 0x103393b0



































































































TObjectTickData::TObjectTickData() // FUNCTION: SHH 0x10339ca0
{
	m_instantaniousVelocity.Zero();
	m_averagevelocity.Zero();
	m_oldLocation.Zero();
	m_oldLocation.x = 1.0e38f;
}








































































void IObject::Object_Add() // FUNCTION: SHH 0x1033a1c0
{
	GetScriptDef()->Object_Add(this);
}

void IObject::Object_Remove() // FUNCTION: SHH 0x1033a200
{
	if (!Mem_DataIsInGlobalHeap(m_pObjectTickData))
	{
		delete m_pObjectTickData;
		m_pObjectTickData = 0;
	}
}

void IObject::Object_QueryList(TArray<IObject*>& aObjectList, bool bIncludeChildren) // FUNCTION: SHH 0x1033a250
{
	GetScriptDef()->Object_QueryList(aObjectList, bIncludeChildren);
}

void IObject::Object_QueryList(TArray<IObject*>& aObjectList, TTypeInfoPrim runTimeTypeID, bool bIncludeChildren) // FUNCTION: SHH 0x1033a290
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(runTimeTypeID);
	if (!pDef)
	{
		return;
	}
	pDef->Object_QueryList(aObjectList, bIncludeChildren);
}






void IObject::SetManagerFlags(unsigned int newManagerFlags) // FUNCTION: SHH 0x1033a330
{
	managerFlags = newManagerFlags;
	TGO::Object_UpdateManagerFlags(this, false);
}


TGMMesh* IObject::Mesh() // FUNCTION: SHH 0x1033a360
{
	TGMMeshSpec* spec = 0;
	TGMMesh* mesh = 0;
	Mesh_Get(spec, mesh);
	return mesh;
}























void IObject::SlayEd_Transform(TMatrix4x4& tm) // FUNCTION: SHH 0x1033abb0
{
	if (m_bTransformCinematics && m_pCinematics)
		m_pCinematics->Transform(tm);
}































bool IObject::InitRequest() // FUNCTION: SHH 0x1033ada0
{
	return Init();
}

















































































































void IObject::ResetIntoNewLevel() // FUNCTION: SHH 0x1033b230
{
	m_dTouching.Clear();
}










































































































void IObject::XML_Serialize(InstanceTemplates::TXMLPropertyTemplate& t) // STUB: SHH 0x1033bbc0 // Retail reserves the frame for the inline AddProp template even though both calls remain out of line.
{
	t.AddProp("GravityScale", m_scaleGravity);
	t.AddProp("CanSleep", m_bCanSleep);
}



void IObject::Script_Setup() // FUNCTION: SHH 0x1033bc00
{
}

















































































void IObject::GatherSequences(TSequenceUsageTracker* pUsageTracker) // FUNCTION: SHH 0x1033c430
{
}

void IObject::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x1033c440
{
	IInstance::Serialize(aArchive);
	SerializeHierarchy(aArchive);
	aArchive.IsReading();
}








































































































































































void IObject::FixupInstancePtrs() // FUNCTION: SHH 0x1033cae0
{
	IInstance::FixupInstancePtrs();
}










































bool IObject::IsInstanceRef(IInstance* pInstance, unsigned int nUpdateTypes) // STUB: SHH 0x1033cd10 // Retail initializes another local before testing the hierarchy.
{
	enum { UpdateHierarchy = 0x10000 };
	bool bIsRef = false;
	if (nUpdateTypes & UpdateHierarchy)
	{
		if (m_pParent.GetPtr() == pInstance || Hier_IsChild(rtti_cast<IObject>(pInstance)))
		{
			bIsRef = true;
		}
	}
	return bIsRef || IInstance::IsInstanceRef(pInstance, nUpdateTypes);
}































































float IObject::CinematicsAlpha() // FUNCTION: SHH 0x1033d0d0
{
	if (m_pCinematics != 0 && Cine_IsPlaying())
		return m_pCinematics->GetCurrentCinematic()->GetAlpha(m_pCinematics->GetTime());
	return 1.0f;
}



















void IObject::Trigger() // FUNCTION: SHH 0x1033d140
{
}

void IObject::UnTrigger() // FUNCTION: SHH 0x1033d150
{
}





























































































































































































































































































































































































































bool IObject::SendTrigger(IObject* pObject, bool unTrigger) // FUNCTION: SHH 0x1033e470
{
	enum { CinematicTrigger = 0x10 };

	if (!pObject)
	{
		return false;
	}
	return GlobalSendTrigger(pObject, unTrigger, this, (m_triggerFlags & CinematicTrigger) != 0,
		&m_strTargetCinematicSequence, m_bCinematicTriggerRelative);
}






















void IObject::InstantKill(IObject* pAttacker) // FUNCTION: SHH 0x1033e530
{
	TGO::Object_Destroy(this, pAttacker, TGDamage(), false);
}
bool IObject::Sleep_AttemptToSleep() // FUNCTION: SHH 0x1033e560
{
	return true;
}
void IObject::Sleep_Allow(bool bAllow) // FUNCTION: SHH 0x1033e570
{
	if (bAllow)
		m_sleepData.neverSleep = false;
	else
	{
		m_sleepData.neverSleep = true;
		Sleep_Set(false);
	}
}

void IObject::Sleep_Set(bool bSleep) // FUNCTION: SHH 0x1033e5b0
{
	// The PC build forces objects awake regardless of the requested sleep state.
	bSleep = false;
	if (bSleep == m_sleepData.asleep)
		return;
	m_sleepData.asleep = bSleep;
	if (gGame)
		gGame->m_pManagerObject->AddToDirtySectorList(this);
}

bool IObject::Cine_IsEventTypeSupported(int nType) // FUNCTION: SHH 0x1033e600
{
	switch (nType)
	{
	case 1001:
	case 1002:
	case 1005:
	case 1008:
	case 1009:
	case 20001:
	case 20002:
		return true;
	}
	return false;
}


bool IObject::Cine_Select(const TString& desc) // FUNCTION: SHH 0x1033e660
{
	bool bSelected = false;
	if (m_pCinematics)
		bSelected = Cine_Select(m_pCinematics->Find(*desc));
	return bSelected;
}





bool IObject::Cine_Select(int nIndex) // FUNCTION: SHH 0x1033e6b0
{
	bool bSelected = false;
	if (m_pCinematics)
	{
		bSelected = m_pCinematics->IsCinematicValid(nIndex);
		if (bSelected)
			m_pCinematics->SetCurrentCinematic(nIndex);
	}
	return bSelected;
}






void IObject::Cine_ResetTime() // FUNCTION: SHH 0x1033e710
{
	if (m_pCinematics)
		m_pCinematics->SetTime(0.0f);
}



















































































































































bool IObject::Cine_IsPlaying() // FUNCTION: SHH 0x1033ee60
{
	return m_pCinematics != 0 && m_nCineState != 0;
}

bool IObject::Cine_IsOnSpline() // FUNCTION: SHH 0x1033eea0
{
	return Cine_IsPlaying() && m_pCinematics && m_pCinematics->IsTransformationApplicable();
}





















float IObject::Cine_GetTimeScale() // FUNCTION: SHH 0x1033f080
{
	float fTimeScale = 0.0f;
	if (m_pCinematics)
		fTimeScale = m_pCinematics->GetTimeScale();
	return fTimeScale;
}





float IObject::Cine_GetTime() // FUNCTION: SHH 0x1033f0c0
{
	return m_pCinematics ? m_pCinematics->GetTime() : 0.0f;
}





















float IObject::Cine_GetLastEventTime() // FUNCTION: SHH 0x1033f270
{
	float fTime = 0.0f;
	if (m_pCinematics)
		fTime = m_pCinematics->GetCurrentCinematic()->GetLastEventTime();
	return fTime;
}





bool IObject::Cine_IsFinished() // FUNCTION: SHH 0x1033f2c0
{
	bool bFinished = true;
	switch (m_nCineState)
	{
	case CINESTATE_PLAY:
		if (m_pCinematics)
			bFinished &= m_pCinematics->IsDone();
		if (m_pParent.GetPtr() && m_pParent->m_pCinematics)
			bFinished &= m_pParent->m_pCinematics->IsDone();
		break;
	case CINESTATE_STOP:
		bFinished = true;
		break;
	case CINESTATE_DIRECTOR_PLAYING:
		bFinished = false;
		break;
	}
	return bFinished;
}













































































































































































































void IObject::Event_Bump(const TEventParams_Bump& bump, TEventOutput_Bump& output) // FUNCTION: SHH 0x103401c0
{
}


void IObject::Event_InitiateDeath(TEventParams_InitiateDeath& params) // FUNCTION: SHH 0x103401d0
{
	m_isDeathInitiated = true;
	if (TGO::GetPrimaryCharacter() == this && TGO::GodMode())
		params.m_disallow = true;
}






























bool IObject::Event_GainParent(const TEventParams_GainParent& params) // FUNCTION: SHH 0x10340310
{
	if (m_pCinematics)
		m_pCinematics->SetInitialParentPosition(params.m_pObject->Mtx_GetWorld().rl);
	return true;
}




void IObject::Event_LoseParent(const TEventParams_LoseParent& params) // FUNCTION: SHH 0x10340350
{
	if (m_pCinematics)
		m_pCinematics->SetInitialParentPosition(TVector(0.0f, 0.0f, 0.0f));
}



void IObject::Event_LoseChild(const TEventParams_LoseChild& loseChild) // FUNCTION: SHH 0x103403b0
{
}




















































const TMatrix4& IObject::Mtx_GetAbsolute() const // FUNCTION: SHH 0x10340470
{
	return m_matrix;
}
const TMatrix4& IObject::Mtx_GetWorld() const // FUNCTION: SHH 0x10340490
{
	return m_matrix;
}















































































































const char* IObject::Cine_GetScriptName() // FUNCTION: SHH 0x10340a00
{
	return "";
}


bool IObject::Mtx_GetKeyframeLocal(TMatrix4& output) const // FUNCTION: SHH 0x10340a10
{
	if (m_pCinematics)
	{
		output = m_pCinematics->Mtx_GetLocal(m_pCinematics->GetTime());
	}
	else
	{
		return false;
	}
	return true;
}









































































































































































void IObject::SetAverageVelocity(const TVector& v) // STUB: SHH 0x10341330 // Retail reserves eight additional bytes in the stack frame.
{
	AllocateTickData();
	m_pObjectTickData->m_averagevelocity = v;
}




















void IObject::Mtx_MeshVersionCorrect() // FUNCTION: SHH 0x103414e0
{
}






































































































































































































































































































































































void IObject::SetPlayingCinematic(bool bPlaying) // FUNCTION: SHH 0x103429b0
{
	m_fPlayingCinematic = bPlaying;
	Set_TickDisabled();
}
void IObject::SetWaitingForDeletion() // FUNCTION: SHH 0x103429e0
{
	m_waitingForDeletion = true;
	Set_TickDisabled();
}
void IObject::SetDisabled(unsigned char state) // FUNCTION: SHH 0x10342a00
{
	m_disabled = state;
	if (state)
		m_sleepData.asleep = true;
	Set_TickDisabled();
}




























void IObject::Event_CineStart(IStreamedCinematicManager* pStrmCinMgr) // FUNCTION: SHH 0x10342b40
{
	m_WasTickingBeforeCinematic = (managerFlags & 8) == 8;
	SetManagerFlags(managerFlags | 8);
}





void IObject::Event_CineEnd() // FUNCTION: SHH 0x10342b80
{
	if (!m_WasTickingBeforeCinematic)
	{
		SetManagerFlags(managerFlags & ~8);
	}
}





















































































const TMatrix4& IObject::GetSoundPosition(const TMatrix4& m4Camera, GSound* pGSound) // FUNCTION: SHH 0x10343060
{
	return Mtx_GetWorld();
}


// STUB: SHH 0x10345d90 ?GetTypeInfo@IObject@@UBE?AUTTypeInfoPrim@@XZ
// STUB: SHH 0x10345dc0 ?GetParentTypeInfo@IObject@@UBE?AUTTypeInfoPrim@@XZ
// STUB: SHH 0x10345df0 ?GetTypeName@IObject@@UAEPBDXZ
// STUB: SHH 0x10345e10 ?IsEditorType@IObject@@UBE_NXZ
// STUB: SHH 0x10345e20 ??_EIObject@@UAEPAXI@Z
struct TArchive;
struct TProperty;
struct TRTTI;

struct TGMAttachment;
struct TKeyframe;
struct TCinematic;
struct TRndLight;
struct IInstance;
namespace physics { struct TPhantom; }
struct TLightEffectInfo;

// FUNCTION: SHH 0x10346f50 ?InsertAtIndex@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEXHABU?$IInstancePtr@UIObject@@@@@Z
// FUNCTION: SHH 0x10347050 ??1?$IInstancePtr@UISectorInfo@@@@QAE@XZ
// FUNCTION: SHH 0x10347060 ??1?$IInstancePtr@UIStreamGroup@@@@QAE@XZ
// FUNCTION: SHH 0x10347070 ??1?$IInstancePtr@UIEnabler@@@@QAE@XZ
// FUNCTION: SHH 0x10347080 ??0?$TArray@UTOverlapData@@@@QAE@XZ
// FUNCTION: SHH 0x10347100 ??1?$TArray@UTOverlapData@@@@UAE@XZ
// FUNCTION: SHH 0x10347210 ?Clear@?$TArray@UTOverlapData@@@@QAEXXZ
// FUNCTION: SHH 0x103472b0 ?OnHeapSwitch@?$TArray@UTOverlapData@@@@UAEXXZ
// FUNCTION: SHH 0x103472f0 ?OnHeapReset@?$TArray@UTOverlapData@@@@UAEXXZ
// FUNCTION: SHH 0x103473d0 ??0?$TArray@UTLightEffectInfo@@@@QAE@XZ
// FUNCTION: SHH 0x10347450 ??1?$TArray@UTLightEffectInfo@@@@UAE@XZ
// FUNCTION: SHH 0x10347570 ?OnHeapSwitch@?$TArray@UTLightEffectInfo@@@@UAEXXZ
// FUNCTION: SHH 0x103475b0 ?OnHeapReset@?$TArray@UTLightEffectInfo@@@@UAEXXZ
// FUNCTION: SHH 0x103476a0 ?Add@?$TArray@PAUTGMAttachment@@@@QAEHABQAUTGMAttachment@@@Z
// FUNCTION: SHH 0x10347800 ??1?$TArray@PAUTKeyframe@@@@UAE@XZ
// FUNCTION: SHH 0x103478f0 ?OnHeapSwitch@?$TArray@PAUTKeyframe@@@@UAEXXZ
// FUNCTION: SHH 0x10347930 ?OnHeapReset@?$TArray@PAUTKeyframe@@@@UAEXXZ
// FUNCTION: SHH 0x10347a80 ??0?$TArray@PAUTCinematic@@@@QAE@XZ
// FUNCTION: SHH 0x10347b00 ??1?$TArray@PAUTCinematic@@@@UAE@XZ
// FUNCTION: SHH 0x10347bf0 ?OnHeapSwitch@?$TArray@PAUTCinematic@@@@UAEXXZ
// FUNCTION: SHH 0x10347c30 ?OnHeapReset@?$TArray@PAUTCinematic@@@@UAEXXZ
// FUNCTION: SHH 0x10347cf0 ?Clear@?$TArray@PAUTRndLight@@@@QAEXXZ
// FUNCTION: SHH 0x10348660 ??_G?$TArray@UTOverlapData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103486a0 ??_E?$TArray@UTLightEffectInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103486e0 ??_E?$TArray@PAUTKeyframe@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10348720 ??_G?$TArray@PAUTCinematic@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103491e0 ??0iterator@?$THash@PAUIInstance@@@@QAE@PBU1@@Z
// FUNCTION: SHH 0x10349230 ??Eiterator@?$THash@PAUIInstance@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x103492a0 ??Eiterator@?$THash@PAUIInstance@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10349600 ?At@?$TArray@UTLightEffectInfo@@@@QAEAAUTLightEffectInfo@@H@Z
// FUNCTION: SHH 0x103496f0 ?At@?$TArray@PAUTGMAttachment@@@@QAEAAPAUTGMAttachment@@H@Z
// FUNCTION: SHH 0x103497e0 ?Expand@?$TArray@PAUTGMAttachment@@@@AAEXH@Z
// FUNCTION: SHH 0x10349880 ?MoveToNewBuffer@?$TArray@PAUTGMAttachment@@@@AAEXXZ
// FUNCTION: SHH 0x10349930 ?At@?$TArray@PAUTKeyframe@@@@QAEAAPAUTKeyframe@@H@Z
// FUNCTION: SHH 0x10349ae0 ?At@?$TArray@PAUTPhantom@physics@@@@QBEABQAUTPhantom@physics@@H@Z
// FUNCTION: SHH 0x1034adf0 ?Remove@?$TArray@UTLightEffectInfo@@@@QAE_NH@Z
// FUNCTION: SHH 0x1034ae60 ?SetAllocLength@?$TArray@PAUTGMAttachment@@@@QAEXH@Z
// FUNCTION: SHH 0x1034b010 ?Allocate@?$TArray@PAUTGMAttachment@@@@CAPAPAUTGMAttachment@@H@Z
// FUNCTION: SHH 0x1034b0d0 ?Erase@?$TArray@PAUTGMAttachment@@@@QAEXPAPAUTGMAttachment@@0@Z
// FUNCTION: SHH 0x1034b1b0 ?CreateInstance@?$TScriptDefTemplate@UIObject@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1034b330 ?GetTypeInfo@?$TScriptDefTemplate@UIObject@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1034b360 ?CreateDefaultInstance@?$TScriptDefTemplate@UIObject@@@@MAEPAUIInstance@@XZ

template void TArray<IInstancePtr<IObject> >::InsertAtIndex(int, IInstancePtr<IObject> const&);
template IInstancePtr<ISectorInfo>::~IInstancePtr();
template IInstancePtr<IStreamGroup>::~IInstancePtr();
template IInstancePtr<IEnabler>::~IInstancePtr();
template TArray<TOverlapData>::TArray();
template TArray<TOverlapData>::~TArray();
template void TArray<TOverlapData>::Clear();
template void TArray<TOverlapData>::OnHeapSwitch();
template void TArray<TOverlapData>::OnHeapReset();
template TArray<TLightEffectInfo>::TArray();
template TArray<TLightEffectInfo>::~TArray();
template void TArray<TLightEffectInfo>::OnHeapSwitch();
template void TArray<TLightEffectInfo>::OnHeapReset();
template int TArray<TGMAttachment*>::Add(TGMAttachment* const&);
template TArray<TKeyframe*>::~TArray();
template void TArray<TKeyframe*>::OnHeapSwitch();
template void TArray<TKeyframe*>::OnHeapReset();
template TArray<TCinematic*>::TArray();
template TArray<TCinematic*>::~TArray();
template void TArray<TCinematic*>::OnHeapSwitch();
template void TArray<TCinematic*>::OnHeapReset();
template void TArray<TRndLight*>::Clear();
template THash<IInstance*>::iterator::iterator(THash<IInstance*> const*);
template THash<IInstance*>::iterator THash<IInstance*>::iterator::operator++(int);
template THash<IInstance*>::iterator& THash<IInstance*>::iterator::operator++();
template TLightEffectInfo& TArray<TLightEffectInfo>::At(int);
template TGMAttachment*& TArray<TGMAttachment*>::At(int);
template void TArray<TGMAttachment*>::Expand(int);
template void TArray<TGMAttachment*>::MoveToNewBuffer();
template TKeyframe*& TArray<TKeyframe*>::At(int);
template physics::TPhantom* const& TArray<physics::TPhantom*>::At(int)const ;
template bool TArray<TLightEffectInfo>::Remove(int);
template void TArray<TGMAttachment*>::SetAllocLength(int);
template TGMAttachment** TArray<TGMAttachment*>::Allocate(int);
template void TArray<TGMAttachment*>::Erase(TGMAttachment**, TGMAttachment**);
template IInstance* TScriptDefTemplate<IObject>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<IObject>::GetTypeInfo();
template IInstance* TScriptDefTemplate<IObject>::CreateDefaultInstance();

// FUNCTION: SHH 0x10349f90 ??1?$TProperty_GroupList@UTLightEffectInfo@@@@UAE@XZ
template TProperty_GroupList<TLightEffectInfo>::~TProperty_GroupList();
// FUNCTION: SHH 0x10349fb0 ?GetTypeInfo@?$TProperty_GroupList@UTLightEffectInfo@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLightEffectInfo>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10349fe0 ?IsTypeOf@?$TProperty_GroupList@UTLightEffectInfo@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TLightEffectInfo>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x1034a060 ?GetParentTypeInfo@?$TProperty_GroupList@UTLightEffectInfo@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLightEffectInfo>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x1034a090 ?GetTypeName@?$TProperty_GroupList@UTLightEffectInfo@@@@UAEPBDXZ
template char const* TProperty_GroupList<TLightEffectInfo>::GetTypeName();
// FUNCTION: SHH 0x1034a0b0 ?NewProperty@?$TProperty_GroupList@UTLightEffectInfo@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TLightEffectInfo>::NewProperty()const ;
// FUNCTION: SHH 0x1034a190 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTLightEffectInfo@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TLightEffectInfo>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x1034a1c0 ?GetValue@?$TProperty_GroupList@UTLightEffectInfo@@@@UBEPAUTLightEffectInfo@@QAXF@Z
template TLightEffectInfo* TProperty_GroupList<TLightEffectInfo>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x1034a260 ?SetValue@?$TProperty_GroupList@UTLightEffectInfo@@@@UAEXPAXABQAUTLightEffectInfo@@F@Z
template void TProperty_GroupList<TLightEffectInfo>::SetValue(void*, TLightEffectInfo* const&, short);
// FUNCTION: SHH 0x1034a3c0 ?SerializeList@?$TProperty_GroupList@UTLightEffectInfo@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TLightEffectInfo>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x1034a570 ?SerializeItem@?$TProperty_GroupList@UTLightEffectInfo@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TLightEffectInfo>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x1034a5d0 ?ConstrainItem@?$TProperty_GroupList@UTLightEffectInfo@@@@MAEXPAXF@Z
template void TProperty_GroupList<TLightEffectInfo>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x1034a610 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::NewProperty()const ;
// FUNCTION: SHH 0x1034a6c0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x1034a7e0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x1034a820 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x1034a860 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x1034a8c0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x1034a940 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::Constrain(void*, short);
// FUNCTION: SHH 0x1034a9f0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTLightEffectInfo@@@@QAX@Z
template TArray<TLightEffectInfo>& TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::GetList(void* const)const ;
// FUNCTION: SHH 0x1034aa50 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTLightEffectInfo@@QAXF@Z
template TLightEffectInfo& TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x1034ab10 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x1034b060 ??$rtti_cast@U?$TProperty_GroupList@UTLightEffectInfo@@@@@@YAPAU?$TProperty_GroupList@UTLightEffectInfo@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TLightEffectInfo>* rtti_cast<TProperty_GroupList<TLightEffectInfo> >(TRTTI*);
// FUNCTION: SHH 0x1034ab90 ??_E?$TProperty_GroupList@UTLightEffectInfo@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1034acb0 ?SetLength@?$TArray@UTLightEffectInfo@@@@QAEXHABUTLightEffectInfo@@@Z
template void TArray<TLightEffectInfo>::SetLength(int, TLightEffectInfo const&);

// FUNCTION: SHH 0x103484e0 ??$Prop_AddInstPtr@UIStreamGroup@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIStreamGroup@@@@G@Z
template TProperty* TScriptDef::Prop_AddInstPtr<IStreamGroup>(const char*, IInstancePtr<IStreamGroup>&, unsigned short);
// FUNCTION: SHH 0x103485a0 ??$Prop_AddInstPtr@UIEnabler@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIEnabler@@@@G@Z
template TProperty* TScriptDef::Prop_AddInstPtr<IEnabler>(const char*, IInstancePtr<IEnabler>&, unsigned short);
// FUNCTION: SHH 0x10349bd0 ??$Prop_AddGrpList__@UTLightEffectInfo@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTLightEffectInfo@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TLightEffectInfo, TScriptDef>(const char*, TArray<TLightEffectInfo>&, short, unsigned short, const char*, int);

// STUB: SHH 0x10347d70 ??$AddProp@M@TXMLPropertyTemplate@InstanceTemplates@@QAEXPBDAAM@Z // The missing inline XML_ChildValueExists dispatcher changes the reserved frame.
// STUB: SHH 0x103480c0 ??$AddProp@_N@TXMLPropertyTemplate@InstanceTemplates@@QAEXPBDAA_N@Z // The missing inline XML_ChildValueExists dispatcher changes the reserved frame.
// STUB: SHH 0x10348760 ?XML_Serialize@?$TXMLPropertyChildValue@M@InstanceTemplates@@UAEXAAUTXMLPropertyFormatter@@@Z // The shared formatter is missing the inline XML_ChildValue dispatch body.
// FUNCTION: SHH 0x103487a0 ?SetData@?$TXMLPropertyImpl@M@InstanceTemplates@@UBEXQAX@Z
// FUNCTION: SHH 0x103487e0 ?SetDefault@?$TXMLPropertyImpl@M@InstanceTemplates@@UBEXQAX0@Z
// FUNCTION: SHH 0x10348830 ?IsEqual@?$TXMLPropertyImpl@M@InstanceTemplates@@UBE_NQAX@Z
// STUB: SHH 0x10348890 ?XML_Serialize@?$TXMLPropertyChildValue@_N@InstanceTemplates@@UAEXAAUTXMLPropertyFormatter@@@Z // The shared formatter is missing the inline XML_ChildValue dispatch body.
// FUNCTION: SHH 0x103488d0 ?SetData@?$TXMLPropertyImpl@_N@InstanceTemplates@@UBEXQAX@Z
// FUNCTION: SHH 0x10348910 ?SetDefault@?$TXMLPropertyImpl@_N@InstanceTemplates@@UBEXQAX0@Z
// FUNCTION: SHH 0x10348960 ?IsEqual@?$TXMLPropertyImpl@_N@InstanceTemplates@@UBE_NQAX@Z

// FUNCTION: SHH 0x1034abd0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x1034b500 ??_G?$TScriptDefTemplate@UIObject@@@@UAEPAXI@Z
