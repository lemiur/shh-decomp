#include "../IInstancePtr.hpp"
#include "IObject.h"
#include "StdDynArray.hpp"
#include "IEnabler.h"
#include "StdRTTI.h"
#include "TCine_Events.h"
#include <limits.h>
#include "Properties.h"

enum ERefTypeInst { ertiInstance = 1, ertiTotal = 2 };
#include "ICinematicsPlayer.h"
#include "ICharacter.h"
#include "GO.h"
#include "StdMathTrig.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "DialogueEngine.h"
#include "ICinematicsManager.h"
#include "TCinematics.h"
#include "TCinematic.h"
#include "../TGCoreInterface.h"
#include "AnimPreview.h"
#include <stdio.h>
static inline bool StrEquals(const char* a, const char* b) { return StrCmp(a, b) == 0; }































































TCine_EventPersistent::TCine_EventPersistent() : m_aEventIDMap(111) // STUB: SHH 0x10796e80 // The caller must omit THash<TCine_Event*>::THash(unsigned int) inline stack storage.
{
	m_nNextID = 1;
	m_fMul = 1.0f;

	for (TFactoryDef<TCine_Event>* pFactory = static_cast<TFactoryDef<TCine_Event>*>(TCine_Event::GetFactoryBase()->m_pRoot); pFactory; pFactory = pFactory->m_pNext)
	{
		TCine_Event* pEvent = pFactory->CreateFactoryItem();
		m_aDefaultCineEventArray.Add(pEvent);
	}
}


inline TCine_EventPersistent::~TCine_EventPersistent() // FUNCTION: SHH 0x10796ff0
{
	ClearAndDelete(m_aDefaultCineEventArray);
}













bool TCine_Event::IsValidEvent(int nEventType) // FUNCTION: SHH 0x10776e30
{
	// The family boundary names are reconstructed.
	enum { InterpBegin = 1000, InterpEnd = 1010, PhaseBegin = 10000, PhaseEnd = 10002,
		InstantBegin = 20000, InstantEnd = 20009, ScrollingTextureBegin = 30000, ScrollingTextureEnd = 30013 };
	return (nEventType > InterpBegin && nEventType < InterpEnd) ||
		(nEventType > PhaseBegin && nEventType < PhaseEnd) ||
		(nEventType > InstantBegin && nEventType < InstantEnd) ||
		(nEventType > ScrollingTextureBegin && nEventType < ScrollingTextureEnd);
}
TCine_Event* TCine_Event::NewEvent(int nEventType) // STUB: SHH 0x10776ea0 // R17 limit (owner ruling 2026-12-11): matched only with six code-free statements (lines 136-137) at X360 _d lines 136-137; parked, since R17 allows one code-free statement per X360 code-less line
{
	TCine_Event* pEvent = 0;
	switch (nEventType)
	{ // Legacy IDs share the same allocation paths.
	case 1:
	case 1001:
		pEvent = TCine_Position::Alloc();
		break;


	case 2:
	case 1002:
		pEvent = TCine_Rotation::Alloc();
		break;


	case 9:
	case 1009:
		pEvent = TCine_LocalRotation::Alloc();
		break;


	case 8:
	case 1008:
		pEvent = TCine_Scale::Alloc();
		break;


	case -1:
	case 20001:
		pEvent = TCine_Trigger::Alloc();
		break;


	case -2:
	case 20002:
		pEvent = TCine_SequenceTrigger::Alloc();
		break;


	case -3:
	case 10001:
		pEvent = TCine_AnimationTrigger::Alloc();
		break;


	case -4:
	case 20003:
		pEvent = TCine_FacialTrigger::Alloc();
		break;


	case -7:
	case 20006:
		pEvent = TCine_FacialTriggerExt::Alloc();
		break;


	case 3:
	case 1003:
		pEvent = TCine_FOV::Alloc();
		break;


	case 6:
	case 1006:
		pEvent = TCine_TimeScale::Alloc();
		break;


	case 7:
	case 1007:
		pEvent = TCine_Alpha::Alloc();
		break;


	case 4:
	case 1004:
		pEvent = TCine_Fade::Alloc();
		break;


	case 5:
	case 1005:
		pEvent = TCine_LookAt::Alloc();
		break;


	case -5:
	case 20004:
		pEvent = TCine_CharInterpReset::Alloc();
		break;


	case -6:
	case 20005:
		pEvent = TCine_Dialog::Alloc();
		break;


	case -8:
	case 20007:
		pEvent = TCine_Ghost::Alloc();
		break;


	case 20008:
		pEvent = TCine_SequenceSwitch::Alloc();
		break;


	default:
		ASSERTMSG(false, "Invalid cinematic event!");
		break;


	case 30001:
		pEvent = TCine_DiffusePosition::Alloc();
		break;

	case 30002:
		pEvent = TCine_DiffuseRotation::Alloc();
		break;

	case 30003:
		pEvent = TCine_DiffuseScale::Alloc();
		break;

	case 30004:
		pEvent = TCine_SpecularPosition::Alloc();
		break;

	case 30005:
		pEvent = TCine_SpecularRotation::Alloc();
		break;

	case 30006:
		pEvent = TCine_SpecularScale::Alloc();
		break;

	case 30007:
		pEvent = TCine_NormalPosition::Alloc();
		break;

	case 30008:
		pEvent = TCine_NormalRotation::Alloc();
		break;

	case 30009:
		pEvent = TCine_NormalScale::Alloc();
		break;

	case 30010:
		pEvent = TCine_AlphaPosition::Alloc();
		break;

	case 30011:
		pEvent = TCine_AlphaRotation::Alloc();
		break;

	case 30012:
		pEvent = TCine_AlphaScale::Alloc();

	}

	return pEvent;
}


TFactoryBase* TCine_Event::GetFactoryBase() // FUNCTION: SHH 0x10777260
{
	static TFactoryBase factory;
	return &factory;
}

TArray<TCine_Event*>& TCine_Event::GetDefaultCineEventArray() // FUNCTION: SHH 0x107772a0
{
	return TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_aDefaultCineEventArray;
}






void TCine_Event::OnMapUnload() // FUNCTION: SHH 0x107772d0
{
	THash<TCine_Event*>& eventMap = TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_aEventIDMap;
	eventMap.OnMapUnload();
}

















void TCine_Event::Init() // STUB: SHH 0x10777310 // The inlined persistent-data initialization needs the retail constructor reservation.
{
	TPersistentDataPrim::DebugLog("TPersistentData init", __FILE__, __LINE__);
	if (TPersistentData<TCine_EventPersistent>::Init())
	{
		TArray<TCine_Event*>& events = GetDefaultCineEventArray();
		for (int i = 0, count = events.Length(); i < count; ++i)
		{
			TCine_Event* pEvent = events.At(i);
			pEvent->UpdateProperties(static_cast<TPropertyHandler*>(pEvent->Prop_GetPropertyDataPtrDefault()));
		}
	}
}




void TCine_Event::Deinit() // FUNCTION: SHH 0x107773a0
{
	TPersistentDataPrim::DebugLog("TPersistentData deinit", __FILE__, __LINE__);
	TPersistentData<TCine_EventPersistent>::Deinit();
}
void TCine_Event::ReleaseEventMap() // FUNCTION: SHH 0x107773d0
{
	TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_aEventIDMap.Clear();
}

void TCine_Event::AddEvent(TCine_Event* pEvent) // FUNCTION: SHH 0x10777410
{
	TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_aEventIDMap.Replace(pEvent->GetID(), pEvent);
}

void TCine_Event::RemoveEvent(TCine_Event* pEvent) // FUNCTION: SHH 0x10777460
{
	TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_aEventIDMap.Remove(pEvent->GetID());
}

TCine_Event* TCine_Event::FindEvent(int nID) // FUNCTION: SHH 0x107774b0
{
	return TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_aEventIDMap.Find(nID);
}

void TCine_Event::SetAdjustTickMul(float fMul) // FUNCTION: SHH 0x10777500
{
	TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_fMul = fMul;
}

float TCine_Event::GetAdjustTickMul() // FUNCTION: SHH 0x10777540
{
	return TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_fMul;
}

float TCine_Event::GetTickTime() // FUNCTION: SHH 0x10777570
{
	return GetAdjustTickMul() * (1.0f / 60.0f);
}

void TCine_Event::AdjustTick(float& fTime, bool bMul) // FUNCTION: SHH 0x10777590
{
	if (TGO::RunningEditor())
	{
		static const float s_fTPS = 60.0f;

		int nMul = bMul ? static_cast<int>(GetAdjustTickMul() + 0.001f) : 1;




		fTime += fTime >= 0.0 ? 0.001f : -0.001f;
		fTime *= s_fTPS;
		fTime = static_cast<int>(fTime) / nMul * nMul;
		fTime /= s_fTPS;
	}
}






bool TCine_Event::IsValidTime(TCine_Event* pEvent) // FUNCTION: SHH 0x10777680
{
	return MValidFloat(pEvent->m_fTime) && MathAbs(pEvent->m_fTime) <= 60000.0;
}

void TCine_Event::SetID(int nID) // FUNCTION: SHH 0x10777710
{
	m_nID = nID;
	TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_nNextID = MathMax(TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_nNextID, m_nID + 1);
}

void TCine_Event::NewID() // FUNCTION: SHH 0x107777b0
{
	SetID(TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_nNextID);
	AddEvent(this);
}

void TCine_Event::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10777800
{
	aArchive << m_fTime;
	AdjustTick(m_fTime, false);
	if (aArchive.version > 0x41000)
	{
		aArchive << m_nID;
		if (aArchive.IsReading())
			SetID(m_nID);
	}
	else
		NewID();
}








TArchive& operator<<(TArchive& aArchive, TCine_Event*& pEvent) // FUNCTION: SHH 0x10777880
{
	int nType;

	if (aArchive.IsReading())
	{
		aArchive << nType;
		pEvent = TCine_Event::NewEvent(nType);
	}
	else
	{
		nType = pEvent->GetEventType();
		aArchive << nType;
	}

	if (pEvent)
	{
		pEvent->Serialize(aArchive);
	}

	return aArchive;
}













void TCine_Interp::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10777990
{
	TCine_Event::Serialize(aArchive);


	if (aArchive.version >= 0x41005)
		aArchive << m_fTimeInterp;
	if (aArchive.version >= 0x52001)
		aArchive << m_bHoldToNextEvent;
}





bool TCine_Interp::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x107779f0
{
	return true;
}







const char* TCine_Interp::GetModeDesc(CINE_UPDATEMODE nMode) // FUNCTION: SHH 0x10777a00
{
	const char* pszDesc;
	switch (nMode)
	{
	case CINE_UPDATEMODE_FREE: pszDesc = "Free"; break;
	case CINE_UPDATEMODE_RELATIVE: pszDesc = "Relative"; break;
	case CINE_UPDATEMODE_LOCKED: pszDesc = "Locked"; break;
	default: pszDesc = "[Invalid Update Mode]"; break;
	}
	return pszDesc;
}

































void TCine_Position::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10777ac0
{
	TCine_Interp::Serialize(aArchive);

	aArchive << m_vPosition;








	if (aArchive.version <= 0x42007)
	{
		if (aArchive.version > 0x41002)
		{
			bool bSpline = false;
			aArchive << bSpline;
			m_fContinuity = bSpline ? 0.0f : -1.0f;
		}
	}
	else
	{
		aArchive << m_fContinuity;
		if (aArchive.version > 0x52003)
		{
			aArchive << m_nUpdateMode;
		}
	}
	if (aArchive.IsReading() && aArchive.version < 0x90034)
		m_fContinuity += 1.0;
}


TString TCine_Position::GetValue() // FUNCTION: SHH 0x10777bc0
{
	return TString("%s(%0.2f, %0.2f, %0.2f)%s %s", m_fContinuity != 0.0 ? "Spline" : "Linear", m_vPosition.x, m_vPosition.y, m_vPosition.z, m_bHoldToNextEvent ? " [Hold]" : "", GetModeDesc(static_cast<CINE_UPDATEMODE>(m_nUpdateMode)));
}

bool TCine_Position::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x10777c80
{
	bool bEqual = false;



	if (TCine_Interp::IsEventDataEqual(pEvent))
	{
		TCine_Position* pOther = rtti_cast<TCine_Position>(pEvent);
		if (pOther)
		{
			bEqual = pOther->m_vPosition == m_vPosition && pOther->m_bHoldToNextEvent == m_bHoldToNextEvent;
		}
	}
	return bEqual;
}



























TString TCine_Rotation::GetValue() // FUNCTION: SHH 0x10777ea0
{
	return TString("(%0.2f, %0.2f, %0.2f)%s %s", m_vRotation.x, m_vRotation.y, m_vRotation.z, m_bHoldToNextEvent ? " [Hold]" : "", GetModeDesc(static_cast<CINE_UPDATEMODE>(m_nUpdateMode)));
}

bool TCine_Rotation::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x10777f40
{
	bool bEqual = false;



	if (TCine_Interp::IsEventDataEqual(pEvent))
	{
		TCine_Rotation* pOther = rtti_cast<TCine_Rotation>(pEvent);
		bEqual = pOther ? pOther->m_vRotation == m_vRotation : false;
	}
	return bEqual;
}
void TCine_Rotation::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10778010
{

	TCine_Interp::Serialize(aArchive);

	aArchive << m_vRotation;

	if (aArchive.version > 0x52003)
	{
		aArchive << m_nUpdateMode;
	}
}



























TString TCine_LocalRotation::GetValue() // FUNCTION: SHH 0x10778160
{
	return TString("(%0.2f, %0.2f, %0.2f)%s", m_vRotation.x, m_vRotation.y, m_vRotation.z, m_bHoldToNextEvent ? " [Hold]" : "");
}

bool TCine_LocalRotation::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x107781f0
{
	bool bEqual = false;



	if (TCine_Interp::IsEventDataEqual(pEvent))
	{
		TCine_LocalRotation* pOther = rtti_cast<TCine_LocalRotation>(pEvent);
		bEqual = pOther ? pOther->m_vRotation == m_vRotation : false;
	}
	return bEqual;
}

void TCine_LocalRotation::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x107782c0
{
	TCine_Interp::Serialize(aArchive);
	aArchive << m_vRotation;
}


















void TCine_LookAt::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x107783a0
{
	TCine_Interp::Serialize(aArchive);

	if (aArchive.IsReading())
	{
		int nID;
		aArchive << nID;
		m_pLookAtObject = reinterpret_cast<IObject*>(nID);

		m_bObjectPointerContainsID = true;
	}
	else
	{
		int nID = m_pLookAtObject ? m_pLookAtObject->GetID() : -1;

		aArchive << nID;
	}
}

void TCine_LookAt::UpdateRefLinks(THash<unsigned char*>& aRefLinkHash, unsigned int nRefType) // FUNCTION: SHH 0x10778480
{


	if (nRefType == ertiInstance)
	{
		if (m_bObjectPointerContainsID)
		{

			m_pLookAtObject = reinterpret_cast<IObject*>(aRefLinkHash.Find(reinterpret_cast<unsigned int>(m_pLookAtObject.GetPtr())));
			m_bObjectPointerContainsID = false;
		}
	}
}

bool TCine_LookAt::IsRef(unsigned char* nRef, unsigned int nRefType) // FUNCTION: SHH 0x10778510
{
	bool bIsRef = false;

	if (nRefType == ertiInstance)
	{
		IInstance* pInstance = reinterpret_cast<IInstance*>(nRef);
		bIsRef = m_pLookAtObject.GetPtr() == pInstance;
	}

	return bIsRef || TRefLinkBase::IsRef(nRef, nRefType);
}

void TCine_LookAt::UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType) // FUNCTION: SHH 0x10778570
{


	if (nRefType == ertiInstance)
	{
		IInstance* pInstanceOld = reinterpret_cast<IInstance*>(nRefOld);
		IInstance* pInstanceNew = reinterpret_cast<IInstance*>(nRefNew);

		if (m_pLookAtObject.GetPtr() == pInstanceOld)
		{
			m_pLookAtObject = rtti_cast<IObject>(pInstanceNew);
		}
	}
}

void TCine_LookAt::AccumulateRef(TArray<unsigned char*>& aRefArray, unsigned int nRefType) // FUNCTION: SHH 0x107785f0
{

	if (nRefType == ertiInstance)
	{
		aRefArray.Add(InstToRefLinkCast(m_pLookAtObject.GetPtr()));
	}
}


TString TCine_LookAt::GetValue() // FUNCTION: SHH 0x10778640
{


	if (m_pLookAtObject)
	{
		return TString("%s (%d)", m_pLookAtObject->m_instanceName.ToCharPtr(), m_pLookAtObject->GetID());
	}
	else
	{
		return TString("Undefined (-1)");
	}
}
TVector TCine_LookAt::GetOrientation() // FUNCTION: SHH 0x107786f0
{

	return TVector(0.0f, 0.0f, 0.0f);
}

bool TCine_LookAt::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x10778730
{
	TCine_LookAt* pLookAt = rtti_cast<TCine_LookAt>(pEvent);
	return pLookAt ? pLookAt->m_pLookAtObject == m_pLookAtObject : false;
}















void TCine_Scale::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x107787d0
{

	TCine_Interp::Serialize(aArchive);

	aArchive << m_vScale;

	if (aArchive.version <= 0x5200b)
	{
		int nUpdateMode = 0;
		aArchive << nUpdateMode;
	}
}

TString TCine_Scale::GetValue() // FUNCTION: SHH 0x10778830
{
	return TString("(%0.2f, %0.2f, %0.2f)%s", m_vScale.x, m_vScale.y, m_vScale.z, m_bHoldToNextEvent ? " [Hold]" : "");
}

bool TCine_Scale::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x107788c0
{
	bool bEqual = false;



	if (TCine_Interp::IsEventDataEqual(pEvent))
	{
		TCine_Scale* pOther = rtti_cast<TCine_Scale>(pEvent);
		if (pOther)
		{
			bEqual = pOther->m_vScale == m_vScale && pOther->m_bHoldToNextEvent == m_bHoldToNextEvent;
		}
	}
	return bEqual;
}
















void TCine_Trigger::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10778a50
{
	TCine_Event::Serialize(aArchive);

	if (aArchive.IsReading())
	{
		if (aArchive.version >= 0x42001)
		{
			int nObjectCount;
			aArchive << nObjectCount;
			m_dTriggerObjects.SetLength(nObjectCount, IInstancePtr<IObject>());

			for (int i = 0; i < nObjectCount; ++i)
			{
				int nID;
				aArchive << nID;
				m_dTriggerObjects[i] = IInstancePtr<IObject>(nID);
			}
		}
		else
		{
			int nID;
			aArchive << nID;
			m_dTriggerObjects.Add(IInstancePtr<IObject>(nID));
		}

		m_bObjectArrayContainsIDs = true;
	}
	else
	{
		int nObjectCount = 0;
		for (int i = 0; i < m_dTriggerObjects.Length(); ++i)
		{
			if (m_dTriggerObjects[i])
				++nObjectCount;
		}

		aArchive << nObjectCount;

		for (int i = 0; i < m_dTriggerObjects.Length(); ++i)
		{
			if (m_dTriggerObjects[i])
			{
				int nID = m_dTriggerObjects[i]->GetID();
				aArchive << nID;
			}
		}
	}

	if (aArchive.version > 0x41006)
		aArchive << m_bUntrigger;
	if (aArchive.version > 0x51003)
	{
		aArchive << m_bDontTriggerWhenSkipping;
		aArchive << m_bUntriggerAtEndOfCutscene;
	}
}










void TCine_Trigger::UpdateRefLinks(THash<unsigned char*>& aRefLinkHash, unsigned int nRefType) // FUNCTION: SHH 0x10778cf0
{
	if (nRefType == ertiInstance)
	{
		if (m_bObjectArrayContainsIDs)
		{
			for (int i = m_dTriggerObjects.Length() - 1; i >= 0; --i)
			{
				unsigned char* pRef = aRefLinkHash.Find(m_dTriggerObjects.At(i).GetInternalData());
				if (pRef)
				{
					m_dTriggerObjects.At(i) = IInstancePtr<IObject>(reinterpret_cast<int>(pRef));
				}
				else
				{
					m_dTriggerObjects.Remove(i);
				}
			}
		}
		m_bObjectArrayContainsIDs = false;
	}
}















bool TCine_Trigger::IsRef(unsigned char* nRef, unsigned int nRefType) // FUNCTION: SHH 0x10778de0
{
	bool bIsRef = false;
	if (nRefType == ertiInstance)
	{
		IInstance* pInstance = RefLinkToInstCast(nRef);

		for (int i = 0, count = m_dTriggerObjects.Length(); i < count; ++i)
		{
			if (m_dTriggerObjects.At(i).GetPtr() == pInstance)
			{
				bIsRef = true;
				break;
			}
		}
	}

	return bIsRef || TRefLinkBase::IsRef(nRef, nRefType);
}


void TCine_Trigger::UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType) // FUNCTION: SHH 0x10778e80
{

	if (nRefType == ertiInstance)
	{
		IInstance* pInstanceOld = RefLinkToInstCast(nRefOld);
		IInstance* pInstanceNew = RefLinkToInstCast(nRefNew);
		for (int ii = 0, iTotal = m_dTriggerObjects.Length(); ii < iTotal; ++ii)
		{
			if (m_dTriggerObjects[ii].GetPtr() == pInstanceOld)
			{

				m_dTriggerObjects[ii] = rtti_cast<IObject>(pInstanceNew);
				if (!m_dTriggerObjects[ii])
					m_dTriggerObjects.Remove(ii);
				break;
			}
		}
	}
}


void TCine_Trigger::AccumulateRef(TArray<unsigned char*>& aRefArray, unsigned int nRefType) // FUNCTION: SHH 0x10778fa0
{


	if (nRefType == ertiInstance)
	{
		for (int i = 0, count = m_dTriggerObjects.Length(); i < count; ++i)
		{
			aRefArray.Add(InstToRefLinkCast(m_dTriggerObjects.At(i).GetPtr()));
		}
	}
}

TString TCine_Trigger::GetValue() // FUNCTION: SHH 0x10779020
{

	if (m_dTriggerObjects.Length() > 0)
	{
		if (m_dTriggerObjects.Length() == 1)
		{
			return TString("%s (%d)%s", m_dTriggerObjects.At(0)->m_instanceName.ToCharPtr(), m_dTriggerObjects.At(0)->GetID(), m_bUntrigger ? " [Untrigger]" : "");
		}
		else
			return TString("[%d objects] %s", m_dTriggerObjects.Length(), m_bUntrigger ? " [Untrigger]" : "");
	}
	else
		return TString("Undefined (-1)");
}







bool TCine_Trigger::DoEvent(IObject* pOwner, float fBeginTime, float fEndTime) // FUNCTION: SHH 0x10779170
{
	if (m_dTriggerObjects.Length())
	{
		for (int i = 0; i < m_dTriggerObjects.Length(); ++i)
		{
			IObject* pTriggerObject = m_dTriggerObjects.At(i);
			if (!pTriggerObject)
				continue;

			if (IStandard->base.pIF->pStaticParams)
			{
				if (!m_bDontTriggerWhenSkipping || !TGO::Cine_IsCutsceneSkipping())
					IObject::GlobalSendTrigger(pTriggerObject, m_bUntrigger, pOwner, false, 0, false);
			}
			else if (TGO::RunningEditor() && !m_bUntrigger)
			{
				pTriggerObject->SlayEd_Trigger();
			}
		}

		if (IStandard->base.pIF->pStaticParams && m_bUntriggerAtEndOfCutscene)
			static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->AddCutsceneUntriggerItems(m_dTriggerObjects);
	}

	return false;
}











bool TCine_Trigger::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x10779290
{
	TCine_Trigger* pTrigger = rtti_cast<TCine_Trigger>(pEvent);
	return pTrigger ? pTrigger->m_bObjectArrayContainsIDs == m_bObjectArrayContainsIDs && m_dTriggerObjects == pTrigger->m_dTriggerObjects && pTrigger->m_bUntrigger == m_bUntrigger && pTrigger->m_bDontTriggerWhenSkipping == m_bDontTriggerWhenSkipping && pTrigger->m_bUntriggerAtEndOfCutscene && m_bUntriggerAtEndOfCutscene : false; // NOTE: The original requires both end-of-cutscene flags to be set.
}














void TCine_SequenceTrigger::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10779400
{
	TCine_Event::Serialize(aArchive);

	if (aArchive.IsReading())
	{
		int nID;
		aArchive << nID;
		m_pTriggerObject = IInstancePtr<IObject>(nID);

		if (aArchive.version < 0x42001)
		{
			bool bUntrigger;
			aArchive << bUntrigger;
		}





		m_bObjectPointerContainsID = true;
	}
	else
	{
		int nID = m_pTriggerObject ? m_pTriggerObject->GetID() : -1;
		aArchive << nID;
	}
	aArchive << m_strSequenceName;
	if (aArchive.version > 0x4100a)
	{
		aArchive << m_bRelative;
	}
}




void TCine_SequenceTrigger::UpdateRefLinks(THash<unsigned char*>& aRefLinkHash, unsigned int nRefType) // FUNCTION: SHH 0x10779510
{


	if (nRefType == ertiInstance)
	{
		if (m_bObjectPointerContainsID)
		{

			m_pTriggerObject = reinterpret_cast<IObject*>(aRefLinkHash.Find(reinterpret_cast<unsigned int>(m_pTriggerObject.GetPtr())));
			m_bObjectPointerContainsID = false;
		}
	}
}

bool TCine_SequenceTrigger::IsRef(unsigned char* nRef, unsigned int nRefType) // FUNCTION: SHH 0x107795a0
{
	bool bIsRef = false;

	if (nRefType == ertiInstance)
	{
		IInstance* pInstance = RefLinkToInstCast(nRef);
		bIsRef = m_pTriggerObject.GetPtr() == pInstance;
	}

	return bIsRef || TRefLinkBase::IsRef(nRef, nRefType);
}

void TCine_SequenceTrigger::UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType) // FUNCTION: SHH 0x10779610
{


	if (nRefType == ertiInstance)
	{
		IInstance* pInstanceOld = RefLinkToInstCast(nRefOld);
		IInstance* pInstanceNew = RefLinkToInstCast(nRefNew);

		if (m_pTriggerObject.GetPtr() == pInstanceOld)
		{
			m_pTriggerObject = rtti_cast<IObject>(pInstanceNew);
		}
	}
}

void TCine_SequenceTrigger::AccumulateRef(TArray<unsigned char*>& aRefArray, unsigned int nRefType) // FUNCTION: SHH 0x107796a0
{

	if (nRefType == ertiInstance)
	{
		aRefArray.Add(InstToRefLinkCast(m_pTriggerObject.GetPtr()));
	}
}


TString TCine_SequenceTrigger::GetValue() // FUNCTION: SHH 0x107796f0
{

	if (m_pTriggerObject)
	{
		return TString("%s (%d):'%s'", m_pTriggerObject->m_instanceName.ToCharPtr(), m_pTriggerObject->GetID(), *m_strSequenceName);
	}
	else
	{
		return TString("Undefined (-1)");
	}
}

bool TCine_SequenceTrigger::DoEvent(IObject* pOwner, float fBeginTime, float fEndTime) // FUNCTION: SHH 0x107797b0
{
	if (m_pTriggerObject)
	{
		if (IStandard->base.pIF->pStaticParams)
		{
			IObject::GlobalSendTrigger(m_pTriggerObject, false, m_pTriggerObject, true, &m_strSequenceName, m_bRelative);
		}
	}

	return false;
}

bool TCine_SequenceTrigger::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x10779830
{
	TCine_SequenceTrigger* pTrigger = rtti_cast<TCine_SequenceTrigger>(pEvent);

	return pTrigger ? pTrigger->m_pTriggerObject == m_pTriggerObject && StrICmp(*pTrigger->m_strSequenceName, *m_strSequenceName) == 0 && pTrigger->m_bRelative == m_bRelative : false;
}

















void TCine_AnimationTrigger::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10779970
{
	TCine_Event::Serialize(aArchive);

	aArchive << m_strAnimationName;
	aArchive << m_fTweenSecs;


	aArchive << m_nSkipFrames;

	if (aArchive.version <= 0x51008)
	{
		m_nSkipFrames = -1;
	}
	if (aArchive.version > 0x42012)
	{
		aArchive << m_fScriptSpeedScale;
	}
	if (aArchive.version > 0x52007)
	{
		aArchive << m_bDisableAutomaticPlaybackSpeedAdjustment;
	}
}
TString TCine_AnimationTrigger::GetValue() // FUNCTION: SHH 0x10779a20
{
	TString strValue;
	strValue.Set("%s (%.2f) %.2fx ", *m_strAnimationName, m_fTweenSecs, m_fScriptSpeedScale);

	return strValue;
}
bool TCine_AnimationTrigger::DoEvent(IObject* pOwner, float fBeginTime, float fEndTime) // FUNCTION: SHH 0x10779ad0
{
	bool bReturn = false;

	IEntity* pEntity = rtti_cast<IEntity>(pOwner);
	if (pEntity)
	{
		if (IStandard->base.pIF->pStaticParams)
		{
			TAnimPreview* pAnimPreview = pEntity->GetAnimPreview();
			if (pAnimPreview)
			{
				pAnimPreview->m_nAnimPreviewFrame = 0;
				pAnimPreview->m_fAnimPreviewElapsed = 0.0f;
			}

			ICharacter* pChar = rtti_cast<ICharacter>(pEntity);
			if (!pChar)
			{
				ICinematicsPlayer* pCinePlayer = rtti_cast<ICinematicsPlayer>(pEntity);
				if (pCinePlayer)
				{
					pChar = rtti_cast<ICharacter>(TGO::GetPlayer());
				}
			}

			if (pChar)
			{
				TString str(m_strAnimationName);
				int idx = str.InStr(" ");
				if (idx != -1)
					str.SetLength(idx);

				if (!pChar->TriggerToSequence(0, *str, m_fTweenSecs, m_nSkipFrames, false, m_fScriptSpeedScale, false))
					TGO::UIMessage(TString("Character of type '%s', id %d attempted to trigger to sequence '%s', but was unsuccessful", pChar->GetScriptName(), pChar->id, *str), true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);

				pChar->m_bCinematicApplySpeedScale = !m_bDisableAutomaticPlaybackSpeedAdjustment;
			}
			else
			{
				Warning(WARNING_LevelDesign, TString("TCine_AnimationTrigger::DoEvent : Animation Sequence '%s' not found in character '%s'", *m_strAnimationName, pChar->m_instanceName.ToCharPtr()));
			}
		}
		else
		{
			if (UpdatePreview(pEntity, fBeginTime, fEndTime))
				bReturn = true;
		}
	}
	return bReturn;
}

bool TCine_AnimationTrigger::UpdatePreview(IEntity* pOwner, float fBeginTime, float fEndTime) // FUNCTION: SHH 0x10779e10
{
	bool bReturn = false;
	if (TGO::RunningEditor())
	{
		TAnimPreview* pAnimPreview = pOwner->GetAnimPreview();
		if (pAnimPreview)
		{
			TAnimPreviewData& aAnimPreviewData = pOwner->m_pCinematics->GetAnimPreviewData();
			if (fEndTime >= GetBeginTime() || fEndTime <= GetEndTime())
			{
				if (aAnimPreviewData.m_strAnimPreview != m_strAnimationName)
				{
					float scale = 1.0f;
					int idx = m_strAnimationName.InStr("[");
					if (idx == -1)
					{
						for (int i = 0; i < pAnimPreview->m_dAnimPreviewList.Length(); i++)
						{
							const char* pCompare = *pAnimPreview->m_dAnimPreviewList[i];
							if (StrNICmp(pCompare, *m_strAnimationName, m_strAnimationName.Length()) == 0 && pCompare[m_strAnimationName.Length()] == ' ')
							{
								m_strAnimationName.Set("%s", pCompare);
								break;
							}
						}
						idx = m_strAnimationName.InStr("[");
					}
					if (idx != -1)
					{
						TString temp(&(*m_strAnimationName)[idx + 1]);
						idx = temp.InStr("]");
						if (idx != -1)
							temp.SetLength(idx);
						scale = temp.ToFloat();
					}
					aAnimPreviewData.m_strAnimPreview = m_strAnimationName;
					aAnimPreviewData.m_fAnimScaleSpeed = m_fScriptSpeedScale * scale;
					aAnimPreviewData.m_nAnimPreviewMode = 0;
				}
				aAnimPreviewData.m_nAnimPreviewFrame = TTickTime::TimeToTicks(fEndTime - GetBeginTime()) + m_nSkipFrames;
			}
			else
			{
				aAnimPreviewData.m_strAnimPreview.Empty();
				aAnimPreviewData.m_nAnimPreviewMode = 0;
			}
			bReturn = true;
		}
	}
	return bReturn;
}













bool TCine_AnimationTrigger::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x1077a150
{
	TCine_AnimationTrigger* pTrigger = rtti_cast<TCine_AnimationTrigger>(pEvent);

	return pTrigger ? StrICmp(*pTrigger->m_strAnimationName, *m_strAnimationName) == 0 && pTrigger->m_fTweenSecs == m_fTweenSecs && pTrigger->m_nSkipFrames == m_nSkipFrames && pTrigger->m_fScriptSpeedScale == m_fScriptSpeedScale : false;
}

float TCine_AnimationTrigger::GetAnimationTime() const // FUNCTION: SHH 0x1077a210
{
	float length = 3.0f;
	if (TGO::RunningEditor())
	{
		char buffer[256];
		char lock[256];
		int nBuffer = 0;
		bool bInParen = false;
		for (int i = 0; i < m_strAnimationName.Length(); i++)
		{
			if ((*m_strAnimationName)[i] == '(')
				bInParen = true;
			else if ((*m_strAnimationName)[i] == ')')
				break;
			else if (bInParen)
			{
				buffer[nBuffer] = (*m_strAnimationName)[i];
				nBuffer++;
			}
		}
		buffer[nBuffer] = '\0';
		sprintf(lock, "AnimationNew\\%s", buffer);
		Abort("REsource manager: NYI");
		if (length == 0.0f)
		{
			sprintf(lock, "Animation\\%s", buffer);
			Abort(TString("REsource manager: NYI"));
		}
	}
	float scriptScale = 1.0f;
	int idx = m_strAnimationName.InStr("[");
	if (idx != -1)
	{
		TString temp(&(*m_strAnimationName)[idx + 1]);
		idx = temp.InStr("]");
		if (idx != -1)
			temp.SetLength(idx);
		scriptScale = temp.ToFloat();
	}
	return length / (m_fScriptSpeedScale * scriptScale);
}





















void TCine_AnimationTrigger::Prop_Serialize() // FUNCTION: SHH 0x1077a5f0
{
	TCine_Event::Prop_Serialize();
	UpdateAnimationArray(0);
	Prop_AddDataDrpStr("Animation Name", m_strAnimationName, 0, m_aAnimationArray)->SetHelpText("Name of animimation to play.");
	Prop_AddFlt("Tween Time", m_fTweenSecs, 0, 0.0f, 100.0f)->SetHelpText("The time in seconds to merge into the next animation.");
	Prop_AddInt("Skip Frames", m_nSkipFrames, 0, 0, INT_MAX);
	Prop_AddFlt("Script Speed Scale", m_fScriptSpeedScale, 0, 0.01f, 50.0f);
	Prop_AddBool("Disable Auto Speed Adjustment", m_bDisableAutomaticPlaybackSpeedAdjustment, 0);
}


void TCine_AnimationTrigger::UpdateAnimationArray(TCinematic* pCinematic) // FUNCTION: SHH 0x1077a720
{

	struct TInline
	{
		static int StringCompare(const TString* pLeft, const TString* pRight) // FUNCTION: SHH 0x1077a830
		{
			return StrICmp(**pLeft, **pRight);
		}
	};
	TString strScriptName;

	if (pCinematic && pCinematic->GetEventData() && pCinematic->GetOwner())
	{
		strScriptName = pCinematic->GetOwner()->Cine_GetScriptName();
	}

	if (strScriptName.IsEmpty())
	{
		TGCoreInterface::GetGCoreInterface()->GetDefaultPlayerScript(strScriptName);
	}


	m_aAnimationArray.Clear();
	m_aAnimationArray.Sort(TInline::StringCompare);
}







void TCine_FacialTrigger::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x1077a860
{

	TCine_Event::Serialize(aArchive);

	aArchive << m_strFacialName;
	aArchive << m_fTweenTime;

	if (aArchive.version > 0x42013)
	{
		aArchive << m_fDuration;
	}
}
TString TCine_FacialTrigger::GetValue() // FUNCTION: SHH 0x1077a8c0
{
	TString strValue;
	strValue.Set("%s (%.2f)", *m_strFacialName, m_fTweenTime);

	return strValue;
}

bool TCine_FacialTrigger::DoEvent(IObject* pOwner, float fBeginTime, float fEndTime) // FUNCTION: SHH 0x1077a960
{
	if (IStandard->base.pIF->pStaticParams)
	{
		ICharacter* pCharacter = rtti_cast<ICharacter>(pOwner);
		if (!pCharacter)
		{
			ICinematicsPlayer* pCinematicsPlayer = rtti_cast<ICinematicsPlayer>(pOwner);
			if (pCinematicsPlayer)
			{
				// The PC build retains the player lookup from the facial playback path.
				pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
			}
		}
	}
	return false;
}

bool TCine_FacialTrigger::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x1077a9c0
{
	TCine_FacialTrigger* pTrigger = rtti_cast<TCine_FacialTrigger>(pEvent);

	return pTrigger ? StrICmp(*pTrigger->m_strFacialName, *m_strFacialName) == 0 && pTrigger->m_fTweenTime == m_fTweenTime && pTrigger->m_fDuration == m_fDuration : false;
}

void TCine_FacialTrigger::Prop_Serialize() // FUNCTION: SHH 0x1077aa60
{
	TCine_Event::Prop_Serialize();

	struct TInline
	{
		static int StringCompare(const char* const* pLeft, const char* const* pRight) // FUNCTION: SHH 0x1077ab80
		{
			return StrICmp(*pLeft, *pRight);
		}
	};

	TArray<const char*> names;
	ICharacter::GetMeshAnimExpressionList(names);
	names.Sort(TInline::StringCompare);
	Prop_AddDrpStr("Facial Name", m_strFacialName, 0, names)->SetHelpText("The facial animation to play.");
	Prop_AddFlt("Tween Time", m_fTweenTime, 0, 0.0f, 100.0f)->SetHelpText("The time in seconds to merge into the next facial animation.");
	Prop_AddFlt("Duration", m_fDuration, 0, 0.0f, 100000.0f)->SetHelpText("The time in seconds to hold the facial animation.");
}











TCine_FacialTriggerExt::TCine_FacialTriggerExt() // STUB: SHH 0x1077aba0 // Blocked: Constructor inlining and stack-storage shape differ from retail.
{
	m_strEyes = m_strEyebrows = m_strEyeballs = m_strMouth = "";
	m_fTweenEyes = m_fTweenEyebrows = m_fTweenEyeballs = m_fTweenMouth = 0.0f;
	m_fHoldEyes = m_fHoldEyebrows = m_fHoldEyeballs = m_fHoldMouth = 0.0f;
	m_fWeightEyes = m_fWeightEyebrows = m_fWeightEyeballs = m_fWeightMouth = 1.0f;
	m_nPriorityEyes = m_nPriorityEyebrows = m_nPriorityEyeballs = m_nPriorityMouth = 5;
}

TCine_FacialTriggerExt::TCine_FacialTriggerExt(const TCine_FacialTriggerExt& aCineTrigger) // FUNCTION: SHH 0x1077ad60
	: TPropertyDef<TCine_FacialTriggerExt, TCine_Instant>(aCineTrigger)
{
	m_strEyes = aCineTrigger.m_strEyes;
	m_strEyeballs = aCineTrigger.m_strEyeballs;
	m_strEyebrows = aCineTrigger.m_strEyebrows;
	m_strMouth = aCineTrigger.m_strMouth;
	m_fTweenEyes = aCineTrigger.m_fTweenEyes;
	m_fTweenEyeballs = aCineTrigger.m_fTweenEyeballs;
	m_fTweenEyebrows = aCineTrigger.m_fTweenEyebrows;
	m_fTweenMouth = aCineTrigger.m_fTweenMouth;
	m_fHoldEyes = aCineTrigger.m_fHoldEyes;
	m_fHoldEyeballs = aCineTrigger.m_fHoldEyeballs;
	m_fHoldEyebrows = aCineTrigger.m_fHoldEyebrows;
	m_fHoldMouth = aCineTrigger.m_fHoldMouth;
	m_fWeightEyes = aCineTrigger.m_fWeightEyes;
	m_fWeightEyeballs = aCineTrigger.m_fWeightEyeballs;
	m_fWeightEyebrows = aCineTrigger.m_fWeightEyebrows;
	m_fWeightMouth = aCineTrigger.m_fWeightMouth;
	m_nPriorityEyes = aCineTrigger.m_nPriorityEyes;
	m_nPriorityEyeballs = aCineTrigger.m_nPriorityEyeballs;
	m_nPriorityEyebrows = aCineTrigger.m_nPriorityEyebrows;
	m_nPriorityMouth = aCineTrigger.m_nPriorityMouth;
}

void TCine_FacialTriggerExt::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x1077af20
{
	TCine_Event::Serialize(aArchive);
	if (aArchive.version > 0x50004)
	{
		aArchive << m_strEyes; aArchive << m_strEyebrows;
		aArchive << m_strEyeballs; aArchive << m_strMouth;
		aArchive << m_fTweenEyes; aArchive << m_fTweenEyebrows;
		aArchive << m_fTweenEyeballs; aArchive << m_fTweenMouth;
	}
	if (aArchive.version > 0x5200c)
	{
		aArchive << m_fHoldEyes; aArchive << m_fHoldEyebrows;
		aArchive << m_fHoldEyeballs; aArchive << m_fHoldMouth;
		aArchive << m_fWeightEyes; aArchive << m_fWeightEyebrows;
		aArchive << m_fWeightEyeballs; aArchive << m_fWeightMouth;
		if (aArchive.version <= 0x90032)
		{
			unsigned char bPriorityEyes = static_cast<unsigned char>(m_nPriorityEyes);
			unsigned char bPriorityEyebrows = static_cast<unsigned char>(m_nPriorityEyebrows);
			unsigned char bPriorityEyeballs = static_cast<unsigned char>(m_nPriorityEyeballs);
			unsigned char bPriorityMouth = static_cast<unsigned char>(m_nPriorityMouth);
			aArchive << bPriorityEyes; aArchive << bPriorityEyebrows;
			aArchive << bPriorityEyeballs; aArchive << bPriorityMouth;
			m_nPriorityEyes = bPriorityEyes;
			m_nPriorityEyebrows = bPriorityEyebrows;
			m_nPriorityEyeballs = bPriorityEyeballs;
			m_nPriorityMouth = bPriorityMouth;
		}
		else
		{
			aArchive << m_nPriorityEyes;
			aArchive << m_nPriorityEyebrows;
			aArchive << m_nPriorityEyeballs;
			aArchive << m_nPriorityMouth;
		}
	}
}


TString TCine_FacialTriggerExt::GetValue() // FUNCTION: SHH 0x1077b1a0
{
	TString strValue;
	strValue.Set("%s %s %s %s", *m_strEyes, *m_strEyeballs, *m_strEyebrows, *m_strMouth);

	return strValue;
}

bool TCine_FacialTriggerExt::DoEvent(IObject* pOwner, float fBeginTime, float fEndTime) // FUNCTION: SHH 0x1077b250
{
	struct TInline
	{
		static int FindItem(TArray<const char*>& list, const char* item) // FUNCTION: SHH 0x1077b2b0
		{
			int idx = -1;
			for (int i = 0, n = list.Length(); i < n; i++)
			{
				if (StrEquals(list[i], item))
				{
					idx = i;
					break;
				}
			}
			return idx;
		}
	};


	if (IStandard->base.pIF->pStaticParams)
	{
		ICharacter* pCharacter = rtti_cast<ICharacter>(pOwner);
		if (!pCharacter)
		{
			ICinematicsPlayer* pCinematicsPlayer = rtti_cast<ICinematicsPlayer>(pOwner);
			if (pCinematicsPlayer)
			{
				// The PC build retains the player lookup from the facial playback path.
				pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
			}
		}
	}
	return false;
}

bool TCine_FacialTriggerExt::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x1077b330
{
	bool bEqual = false;
	TCine_FacialTriggerExt* pTrigger = rtti_cast<TCine_FacialTriggerExt>(pEvent);

	if (pTrigger
		&& StrICmp(*pTrigger->m_strEyebrows, *m_strEyebrows) == 0
		&& StrICmp(*pTrigger->m_strEyeballs, *m_strEyeballs) == 0
		&& StrICmp(*pTrigger->m_strEyes, *m_strEyes) == 0
		&& StrICmp(*pTrigger->m_strMouth, *m_strMouth) == 0
		&& pTrigger->m_fTweenEyeballs == m_fTweenEyeballs
		&& pTrigger->m_fTweenEyebrows == m_fTweenEyebrows
		&& pTrigger->m_fTweenEyes == m_fTweenEyes
		&& pTrigger->m_fTweenMouth == m_fTweenMouth
		&& pTrigger->m_fHoldEyeballs == m_fHoldEyeballs
		&& pTrigger->m_fHoldEyebrows == m_fHoldEyebrows
		&& pTrigger->m_fHoldEyes == m_fHoldEyes
		&& pTrigger->m_fHoldMouth == m_fHoldMouth
		&& pTrigger->m_fWeightEyeballs == m_fWeightEyeballs
		&& pTrigger->m_fWeightEyebrows == m_fWeightEyebrows
		&& pTrigger->m_fWeightEyes == m_fWeightEyes
		&& pTrigger->m_fWeightMouth == m_fWeightMouth
		&& pTrigger->m_nPriorityEyeballs == m_nPriorityEyeballs
		&& pTrigger->m_nPriorityEyebrows == m_nPriorityEyebrows
		&& pTrigger->m_nPriorityEyes == m_nPriorityEyes
		&& pTrigger->m_nPriorityMouth == m_nPriorityMouth)
	{
		bEqual = true;
	}

	return bEqual;
}















TCine_FOV::TCine_FOV() // FUNCTION: SHH 0x1077b5d0
{
	m_fFOV = 45.0f;
}

bool TCine_FOV::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x1077b620
{
	TCine_FOV* pCineFOV = rtti_cast<TCine_FOV>(pEvent);
	return pCineFOV ? pCineFOV->m_fFOV == m_fFOV : false;
}


void TCine_FOV::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x1077b680
{
	if (aArchive.IsReading() && aArchive.version < 0x52006)
		TCine_Event::Serialize(aArchive);
	else
		TCine_Interp::Serialize(aArchive);
	aArchive << m_fFOV;
}




















bool TCine_TimeScale::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x1077b730
{
	TCine_TimeScale* pCineTimeScale = rtti_cast<TCine_TimeScale>(pEvent);
	return pCineTimeScale ? pCineTimeScale->m_fTimeScale == m_fTimeScale : false;
}


void TCine_TimeScale::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x1077b790
{
	if (aArchive.IsReading() && aArchive.version < 0x52006)
		TCine_Event::Serialize(aArchive);
	else
		TCine_Interp::Serialize(aArchive);
	aArchive << m_fTimeScale;
}




















bool TCine_Alpha::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x1077b840
{
	TCine_Alpha* pCineAlpha = rtti_cast<TCine_Alpha>(pEvent);
	return pCineAlpha ? pCineAlpha->m_fAlpha == m_fAlpha : false;
}


void TCine_Alpha::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x1077b8a0
{
	if (aArchive.IsReading() && aArchive.version < 0x52006)
		TCine_Event::Serialize(aArchive);
	else
		TCine_Interp::Serialize(aArchive);
	aArchive << m_fAlpha;
}




















bool TCine_Fade::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x1077b940
{
	TCine_Fade* pCineFade = rtti_cast<TCine_Fade>(pEvent);

	return !m_bHoldToNextEvent && (pCineFade ? pCineFade->m_rgbaColor == m_rgbaColor : false);
}

void TCine_Fade::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x1077b9b0
{
	if (aArchive.IsReading() && aArchive.version < 0x52006)
		TCine_Event::Serialize(aArchive);
	else
		TCine_Interp::Serialize(aArchive);
	aArchive << m_rgbaColor;
}

void TCine_Fade::Prop_Serialize() // FUNCTION: SHH 0x1077ba10
{
	TCine_Interp::Prop_Serialize();
	Prop_AddClr("Color", reinterpret_cast<TRGB&>(m_rgbaColor.r), 0);
	Prop_AddFlt("Alpha", m_rgbaColor.a, 0, 0.0f, 1.0f);
}














bool TCine_CharInterpReset::DoEvent(IObject* pOwner, float fBeginTime, float fEndTime) // FUNCTION: SHH 0x1077ba70
{
	if (IStandard->base.pIF->pStaticParams)
	{
		ICharacter* pCharacter = rtti_cast<ICharacter>(pOwner);
		if (!pCharacter)
		{
			ICinematicsPlayer* pCinematicsPlayer = rtti_cast<ICinematicsPlayer>(pOwner);
			if (pCinematicsPlayer)
			{
				pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
			}
		}
		if (pCharacter)
		{
			pCharacter->Mtx_SnapInterpolation();
		}
	}




	return false;
}










// GLOBAL: SHH 0x118e8c94
bool TCine_Dialog::b_dummy_world_load = true;


void TCine_Dialog::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x1077bb00
{
	TCine_Event::Serialize(aArchive);






	if (aArchive.version > 0x42011)
	{
		aArchive << m_strType;
		aArchive << m_strSpeakerTag;
		aArchive << m_strListenerTag;
		aArchive << m_strLineTag;
	}
	if (aArchive.version >= 0x50100 && (aArchive.version > 0x50101 || b_dummy_world_load))
	{
		aArchive << m_bFreezeCinematic;
		aArchive << m_bUseDialogueEngineCamera;
	}
}
bool TCine_Dialog::DoEvent(IObject* pOwner, float fBeginTime, float fEndTime) // FUNCTION: SHH 0x1077bbc0
{
	if (IStandard->base.pIF->pStaticParams && !TGO::Cine_IsCutsceneSkipping())
	{
		if (m_nPlayingThread && !TGO::Interface_DialogueEngine()->IsThreadPlaying(m_nPlayingThread))
			m_nPlayingThread = 0;

		if (!m_nPlayingThread)
		{
			TString temp;

			m_nPlayingThread = TGO::Interface_DialogueEngine()->PlayDialog(0, m_strType, m_strLineTag, m_strListenerTag, m_strSpeakerTag, temp);




			if (m_nPlayingThread)
			{
				enum { THREAD_FREEZE_CINEMATIC = 0x01000000, THREAD_CGC = 0x02000000 }; // Names inferred from the cinematic fields and IsCGCPlaying.
				int nFlags = 0;
				if (m_bFreezeCinematic)
					nFlags |= THREAD_FREEZE_CINEMATIC;
				if (m_bUseDialogueEngineCamera)
					nFlags |= THREAD_CGC;
				TGO::Interface_DialogueEngine()->SetThreadFlags(m_nPlayingThread, nFlags);
			}
		}
	}






	return false;
}
bool TCine_Dialog::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x1077bd00
{
	TCine_Dialog* pCineDialog = rtti_cast<TCine_Dialog>(pEvent);
	return pCineDialog ? m_strType == pCineDialog->m_strType && m_strSpeakerTag == pCineDialog->m_strSpeakerTag && m_strListenerTag == pCineDialog->m_strListenerTag && m_strLineTag == pCineDialog->m_strLineTag : false;
}


TString TCine_Dialog::GetValue() // FUNCTION: SHH 0x1077be70
{
	TString strReturn;

	if (!m_strType.IsEmpty())
	{
		strReturn.Append(TString("[%s] ", *m_strType));
	}

	if (!m_strSpeakerTag.IsEmpty())
	{
		strReturn.Append(TString("Speaker: %s", *m_strSpeakerTag));
	}

	if (!m_strLineTag.IsEmpty())
	{
		if (!strReturn.IsEmpty())
		{
			strReturn.Append(", ");
		}
		strReturn.Append(TString("Line: %s", *m_strLineTag));
	}

	if (!m_strListenerTag.IsEmpty())
	{
		if (!strReturn.IsEmpty())
		{
			strReturn.Append(", ");
		}
		strReturn.Append(TString("Listener: %s", *m_strListenerTag));
	}


	return strReturn;
}




void TCine_SequenceSwitch::UpdateRefLinks(THash<unsigned char*>& aRefLinkHash, unsigned int nRefType) // FUNCTION: SHH 0x1077c520
{


	if (nRefType == ertiInstance)
	{
		if (m_bObjectPointerContainsID)
		{

			m_pEnabler = reinterpret_cast<IEnabler*>(aRefLinkHash.Find(reinterpret_cast<unsigned int>(m_pEnabler.GetPtr())));
			m_bObjectPointerContainsID = false;
		}
	}
}
bool TCine_SequenceSwitch::IsRef(unsigned char* nRef, unsigned int nRefType) // FUNCTION: SHH 0x1077c5b0
{
	bool bIsRef = false;

	if (nRefType == ertiInstance)
	{
		IInstance* pInstance = RefLinkToInstCast(nRef);
		bIsRef = m_pEnabler.GetPtr() == pInstance;
	}

	return bIsRef || TRefLinkBase::IsRef(nRef, nRefType);
}
void TCine_SequenceSwitch::UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType) // FUNCTION: SHH 0x1077c620
{


	if (nRefType == ertiInstance)
	{
		IInstance* pInstanceOld = RefLinkToInstCast(nRefOld);
		IInstance* pInstanceNew = RefLinkToInstCast(nRefNew);

		if (m_pEnabler.GetPtr() == pInstanceOld)
		{
			m_pEnabler = rtti_cast<IEnabler>(pInstanceNew);
		}
	}
}


void TCine_SequenceSwitch::AccumulateRef(TArray<unsigned char*>& aRefArray, unsigned int nRefType) // FUNCTION: SHH 0x1077c6b0
{

	if (nRefType == ertiInstance)
	{
		aRefArray.Add(InstToRefLinkCast(m_pEnabler.GetPtr()));
	}
}










































TString TCine_Ghost::GetValue() // FUNCTION: SHH 0x1077c290
{
	TString strValue;
	if (m_bUnghost)
		strValue.Set("[Unghost]");

	return strValue;
}

bool TCine_Ghost::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x1077c320
{
	TCine_Ghost* pCineGhost = rtti_cast<TCine_Ghost>(pEvent);
	return pCineGhost ? m_bUnghost == pCineGhost->m_bUnghost : false;
}

void TCine_Event::Prop_Serialize() // FUNCTION: SHH 0x10777910
{
	Prop_AddFlt("Time", m_fTime, 0, -64000.0f, 64000.0f)->SetHelpText("The beginning time frame");
	Prop_AddInt("ID", m_nID, 16, INT_MIN, INT_MAX)->SetHelpText("A unique ID");
}

void TCine_Interp::Prop_Serialize() // FUNCTION: SHH 0x10777a50
{
	TCine_Event::Prop_Serialize();
	Prop_AddFlt("Time Interpolation", m_fTimeInterp, 0, 0.0f, 1.0f)->SetHelpText("0.0 means time is linear. 1.0 means time is spline interpolated.");
	Prop_AddBool("Hold To Next Event", m_bHoldToNextEvent, 0);
}

void TCine_FOV::Prop_Serialize() // FUNCTION: SHH 0x1077b6e0
{
	TCine_Interp::Prop_Serialize();
	Prop_AddFlt("Field Of View", m_fFOV, 0, 0.0f, 180.0f);
}

void TCine_TimeScale::Prop_Serialize() // FUNCTION: SHH 0x1077b7f0
{
	TCine_Interp::Prop_Serialize();
	Prop_AddFlt("Time Scale", m_fTimeScale, 0, 0.01f, 10.0f);
}

void TCine_Alpha::Prop_Serialize() // FUNCTION: SHH 0x1077b900
{
	TCine_Interp::Prop_Serialize();
	Prop_AddFlt("Alpha", m_fAlpha, 0, 0.0f, 1.0f);
}

void TCine_Ghost::Prop_Serialize() // FUNCTION: SHH 0x1077c3c0
{
	TCine_Event::Prop_Serialize();
	Prop_AddBool("Unghost", m_bUnghost, 0);
}

void TCine_CharInterpReset::Prop_Serialize() // FUNCTION: SHH 0x1077bae0
{
	TCine_Event::Prop_Serialize();
}

void TCine_FacialTriggerExt::Prop_Serialize() // FUNCTION: SHH 0x1077b5c0
{
}

struct TRTTI;
struct IObject;

// FUNCTION: SHH 0x1079ce60 ??0?$TArray@PAUTCine_Event@@@@QAE@XZ
// FUNCTION: SHH 0x1079cee0 ??1?$TArray@PAUTCine_Event@@@@UAE@XZ
// FUNCTION: SHH 0x1079cfd0 ?OnHeapSwitch@?$TArray@PAUTCine_Event@@@@UAEXXZ
// FUNCTION: SHH 0x1079d010 ?OnHeapReset@?$TArray@PAUTCine_Event@@@@UAEXXZ
// FUNCTION: SHH 0x1079e030 ??$rtti_cast@UIEnabler@@@@YAPAUIEnabler@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x1079e1c0 ??_E?$TArray@PAUTCine_Event@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1079e250 ??Eiterator@?$THash@PAUTCine_Event@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x1079e2c0 ??Eiterator@?$THash@PAUTCine_Event@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x1079e390 ?Clear@?$TArray@PAUTCine_Event@@@@QAEXXZ
// FUNCTION: SHH 0x1079e410 ?At@?$TArray@PAUTCine_Event@@@@QAEAAPAUTCine_Event@@H@Z
// FUNCTION: SHH 0x1079e500 ?Add@?$TArray@PAUTCine_Event@@@@QAEHABQAUTCine_Event@@@Z
// FUNCTION: SHH 0x1079ea20 ?Expand@?$TArray@PAUTCine_Event@@@@AAEXH@Z
// FUNCTION: SHH 0x1079eac0 ?MoveToNewBuffer@?$TArray@PAUTCine_Event@@@@AAEXXZ
// FUNCTION: SHH 0x1079ebf0 ?SetAllocLength@?$TArray@PAUTCine_Event@@@@QAEXH@Z
// FUNCTION: SHH 0x1079eda0 ?Allocate@?$TArray@PAUTCine_Event@@@@CAPAPAUTCine_Event@@H@Z
// FUNCTION: SHH 0x1079edf0 ?Erase@?$TArray@PAUTCine_Event@@@@QAEXPAPAUTCine_Event@@0@Z

template TArray<TCine_Event*>::TArray();
template TArray<TCine_Event*>::~TArray();
template void TArray<TCine_Event*>::OnHeapSwitch();
template void TArray<TCine_Event*>::OnHeapReset();
template IEnabler* rtti_cast<IEnabler>(TRTTI*);
template THash<TCine_Event*>::iterator THash<TCine_Event*>::iterator::operator++(int);
template THash<TCine_Event*>::iterator& THash<TCine_Event*>::iterator::operator++();
template void TArray<TCine_Event*>::Clear();
template TCine_Event*& TArray<TCine_Event*>::At(int);
template int TArray<TCine_Event*>::Add(TCine_Event* const&);
template void TArray<TCine_Event*>::Expand(int);
template void TArray<TCine_Event*>::MoveToNewBuffer();
template void TArray<TCine_Event*>::SetAllocLength(int);
template TCine_Event** TArray<TCine_Event*>::Allocate(int);
template void TArray<TCine_Event*>::Erase(TCine_Event**, TCine_Event**);

// FUNCTION: SHH 0x1079cd50 ?SetLength@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEXHABU?$IInstancePtr@UIObject@@@@@Z
template void TArray<IInstancePtr<IObject> >::SetLength(int, IInstancePtr<IObject> const&);
// FUNCTION: SHH 0x1079d0d0 ??0?$THash@PAUTCine_Event@@@@QAE@I@Z
template THash<TCine_Event*>::THash(unsigned int);
// FUNCTION: SHH 0x1079d150 ??1?$THash@PAUTCine_Event@@@@QAE@XZ
template THash<TCine_Event*>::~THash();
// FUNCTION: SHH 0x1079d1a0 ?Replace@?$THash@PAUTCine_Event@@@@QAE_NIPAUTCine_Event@@@Z
template bool THash<TCine_Event*>::Replace(unsigned int, TCine_Event*);
// FUNCTION: SHH 0x1079d290 ?Find@?$THash@PAUTCine_Event@@@@QAEPAUTCine_Event@@I@Z
template TCine_Event* THash<TCine_Event*>::Find(unsigned int);
// FUNCTION: SHH 0x1079d320 ?Remove@?$THash@PAUTCine_Event@@@@QAE_NI@Z
template bool THash<TCine_Event*>::Remove(unsigned int);
// FUNCTION: SHH 0x1079d3e0 ?Clear@?$THash@PAUTCine_Event@@@@QAEXXZ
template void THash<TCine_Event*>::Clear();
// FUNCTION: SHH 0x1079e200 ??0iterator@?$THash@PAUTCine_Event@@@@QAE@PBU1@@Z
template THash<TCine_Event*>::iterator::iterator(const THash<TCine_Event*>*);
// FUNCTION: SHH 0x1079e660 ?SetDivisor@?$THash@PAUTCine_Event@@@@QAEXI@Z
template void THash<TCine_Event*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x1079e840 ?Insert@?$THash@PAUTCine_Event@@@@QAE_NIPAUTCine_Event@@@Z
template bool THash<TCine_Event*>::Insert(unsigned int, TCine_Event*);
// FUNCTION: SHH 0x1079e8d0 ?FindItem@?$THash@PAUTCine_Event@@@@QBE?AUiterator@1@I@Z
template THash<TCine_Event*>::iterator THash<TCine_Event*>::FindItem(unsigned int) const;
// FUNCTION: SHH 0x1079e990 ?FreeNode@?$THash@PAUTCine_Event@@@@IAEXPAUTHashNode@1@@Z
template void THash<TCine_Event*>::FreeNode(THash<TCine_Event*>::THashNode*);
// FUNCTION: SHH 0x1079eb70 ?AllocNode@?$THash@PAUTCine_Event@@@@IAEPAUTHashNode@1@XZ
template THash<TCine_Event*>::THashNode* THash<TCine_Event*>::AllocNode();

// STUB: SHH 0x10796da0 ?Init@?$TPersistentData@UTCine_EventPersistent@@@@SA_NXZ // The allocation needs the retail constructor reservation and result slot.
template bool TPersistentData<TCine_EventPersistent>::Init();
// FUNCTION: SHH 0x10796f60 ?Deinit@?$TPersistentData@UTCine_EventPersistent@@@@SA_NXZ
template bool TPersistentData<TCine_EventPersistent>::Deinit();

// FUNCTION: SHH 0x1079da40 ??$?8U?$IInstancePtr@UIObject@@@@@@YA_NABU?$TArray@U?$IInstancePtr@UIObject@@@@@@0@Z
template bool operator==<IInstancePtr<IObject> >(const TArray<IInstancePtr<IObject> >&, const TArray<IInstancePtr<IObject> >&);


// FUNCTION: SHH 0x1079d630 ??$ClearAndDelete@U?$TArray@PAUTCine_Event@@@@@@YAXAAU?$TArray@PAUTCine_Event@@@@@Z
template void ClearAndDelete<TArray<TCine_Event*> >(TArray<TCine_Event*>&);
// FUNCTION: SHH 0x1079d6f0 ??$rtti_cast@UTCine_Position@@@@YAPAUTCine_Position@@PAUTRTTI@@@Z
template TCine_Position* rtti_cast<TCine_Position>(TRTTI*);
// FUNCTION: SHH 0x1079d760 ??$rtti_cast@UTCine_Rotation@@@@YAPAUTCine_Rotation@@PAUTRTTI@@@Z
template TCine_Rotation* rtti_cast<TCine_Rotation>(TRTTI*);
// FUNCTION: SHH 0x1079d7d0 ??$rtti_cast@UTCine_LocalRotation@@@@YAPAUTCine_LocalRotation@@PAUTRTTI@@@Z
template TCine_LocalRotation* rtti_cast<TCine_LocalRotation>(TRTTI*);
// FUNCTION: SHH 0x1079d840 ??$rtti_cast@UTCine_LookAt@@@@YAPAUTCine_LookAt@@PAUTRTTI@@@Z
template TCine_LookAt* rtti_cast<TCine_LookAt>(TRTTI*);
// FUNCTION: SHH 0x1079d960 ??$rtti_cast@UTCine_Scale@@@@YAPAUTCine_Scale@@PAUTRTTI@@@Z
template TCine_Scale* rtti_cast<TCine_Scale>(TRTTI*);
// FUNCTION: SHH 0x1079d9d0 ??$rtti_cast@UTCine_Trigger@@@@YAPAUTCine_Trigger@@PAUTRTTI@@@Z
template TCine_Trigger* rtti_cast<TCine_Trigger>(TRTTI*);
// FUNCTION: SHH 0x1079dbd0 ??$rtti_cast@UTCine_SequenceTrigger@@@@YAPAUTCine_SequenceTrigger@@PAUTRTTI@@@Z
template TCine_SequenceTrigger* rtti_cast<TCine_SequenceTrigger>(TRTTI*);
// FUNCTION: SHH 0x1079dc40 ??$rtti_cast@UTCine_AnimationTrigger@@@@YAPAUTCine_AnimationTrigger@@PAUTRTTI@@@Z
template TCine_AnimationTrigger* rtti_cast<TCine_AnimationTrigger>(TRTTI*);
// FUNCTION: SHH 0x1079dcb0 ??$rtti_cast@UTCine_FacialTrigger@@@@YAPAUTCine_FacialTrigger@@PAUTRTTI@@@Z
template TCine_FacialTrigger* rtti_cast<TCine_FacialTrigger>(TRTTI*);
// FUNCTION: SHH 0x1079dd20 ??$rtti_cast@UTCine_FacialTriggerExt@@@@YAPAUTCine_FacialTriggerExt@@PAUTRTTI@@@Z
template TCine_FacialTriggerExt* rtti_cast<TCine_FacialTriggerExt>(TRTTI*);
// FUNCTION: SHH 0x1079dd90 ??$rtti_cast@UTCine_FOV@@@@YAPAUTCine_FOV@@PAUTRTTI@@@Z
template TCine_FOV* rtti_cast<TCine_FOV>(TRTTI*);
// FUNCTION: SHH 0x1079de00 ??$rtti_cast@UTCine_TimeScale@@@@YAPAUTCine_TimeScale@@PAUTRTTI@@@Z
template TCine_TimeScale* rtti_cast<TCine_TimeScale>(TRTTI*);
// FUNCTION: SHH 0x1079de70 ??$rtti_cast@UTCine_Alpha@@@@YAPAUTCine_Alpha@@PAUTRTTI@@@Z
template TCine_Alpha* rtti_cast<TCine_Alpha>(TRTTI*);
// FUNCTION: SHH 0x1079dee0 ??$rtti_cast@UTCine_Fade@@@@YAPAUTCine_Fade@@PAUTRTTI@@@Z
template TCine_Fade* rtti_cast<TCine_Fade>(TRTTI*);
// FUNCTION: SHH 0x1079df50 ??$rtti_cast@UTCine_Dialog@@@@YAPAUTCine_Dialog@@PAUTRTTI@@@Z
template TCine_Dialog* rtti_cast<TCine_Dialog>(TRTTI*);
// FUNCTION: SHH 0x1079dfc0 ??$rtti_cast@UTCine_Ghost@@@@YAPAUTCine_Ghost@@PAUTRTTI@@@Z
template TCine_Ghost* rtti_cast<TCine_Ghost>(TRTTI*);
// FUNCTION: SHH 0x1079e0a0 ??$rtti_cast@UTCine_SequenceSwitch@@@@YAPAUTCine_SequenceSwitch@@PAUTRTTI@@@Z
template TCine_SequenceSwitch* rtti_cast<TCine_SequenceSwitch>(TRTTI*);
// FUNCTION: SHH 0x1077e6e0 ?Prop_ConstructDefaults@TCorePropertyHandler@@UAEXXZ
// FUNCTION: SHH 0x1077e6f0 ?Prop_GetPropertyDataPtr@TCorePropertyHandler@@UAEPAXXZ
// FUNCTION: SHH 0x1077e710 ?Prop_GetPropertyArray@TCorePropertyHandler@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x1077e740 ?Prop_FindProperty@TCorePropertyHandler@@UAEPAUTProperty@@PBD@Z
// FUNCTION: SHH 0x1077eab0 ?IsTypeOf@TCorePropertyHandler@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1077eca0 ??_ETCine_FacialTriggerExt@@UAEPAXI@Z
// FUNCTION: SHH 0x1077ece0 ??1TCine_FacialTriggerExt@@UAE@XZ
// FUNCTION: SHH 0x1077f1c0 ??_GTCine_FOV@@UAEPAXI@Z
// FUNCTION: SHH 0x1077f2b0 ?Alloc@?$TCineEventPool@UTCine_Position@@@@SAPAUTCine_Position@@XZ
// FUNCTION: SHH 0x1077f780 ??_ETCine_Position@@UAEPAXI@Z
// FUNCTION: SHH 0x1077f7c0 ??0?$TPropertyDef@UTCine_Position@@UTCine_Interp@@@@QAE@XZ
// FUNCTION: SHH 0x1077fda0 ??_ETCine_Interp@@UAEPAXI@Z
// FUNCTION: SHH 0x1077ffa0 ??1TCine_Interp@@UAE@XZ
// FUNCTION: SHH 0x10780020 ??1?$TPropertyDef@UTCine_EventRoot@@UTCine_Event@@@@UAE@XZ
// FUNCTION: SHH 0x10780160 ??1TCine_Event@@UAE@XZ
// FUNCTION: SHH 0x107801e0 ?ClearProperties@?$TPropertyDef@UTCine_EventRoot@@UTCine_Event@@@@UAEXXZ
// FUNCTION: SHH 0x10780270 ?GetPropertyStack@?$TPropertyDef@UTCine_EventRoot@@UTCine_Event@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x107802b0 ?GetPropertyArray@?$TPropertyDef@UTCine_EventRoot@@UTCine_Event@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x107802f0 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_EventRoot@@UTCine_Event@@@@UAEPAXXZ
// FUNCTION: SHH 0x10780310 ?GetFirstProperty@?$TPropertyDef@UTCine_EventRoot@@UTCine_Event@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x10780350 ?SetFirstProperty@?$TPropertyDef@UTCine_EventRoot@@UTCine_Event@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x107803a0 ??0?$TPropertyDef@UTCine_Interp@@UTCine_EventRoot@@@@QAE@XZ
// FUNCTION: SHH 0x10780460 ?ClearProperties@?$TPropertyDef@UTCine_Interp@@UTCine_EventRoot@@@@UAEXXZ
// FUNCTION: SHH 0x107804f0 ?GetPropertyStack@?$TPropertyDef@UTCine_Interp@@UTCine_EventRoot@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10780530 ?GetPropertyArray@?$TPropertyDef@UTCine_Interp@@UTCine_EventRoot@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x10780570 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Interp@@UTCine_EventRoot@@@@UAEPAXXZ
// FUNCTION: SHH 0x10780590 ?GetFirstProperty@?$TPropertyDef@UTCine_Interp@@UTCine_EventRoot@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x107805d0 ?SetFirstProperty@?$TPropertyDef@UTCine_Interp@@UTCine_EventRoot@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x10780620 ??0?$TPropertyDef@UTCine_Position@@UTCine_Interp@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10780710 ??0?$TPropertyDef@UTCine_Interp@@UTCine_EventRoot@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x107807e0 ??1?$TPropertyDef@UTCine_Position@@UTCine_Interp@@@@UAE@XZ
// FUNCTION: SHH 0x107808a0 ?ClearProperties@?$TPropertyDef@UTCine_Position@@UTCine_Interp@@@@UAEXXZ
// FUNCTION: SHH 0x10780930 ?GetPropertyStack@?$TPropertyDef@UTCine_Position@@UTCine_Interp@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10780970 ?GetPropertyArray@?$TPropertyDef@UTCine_Position@@UTCine_Interp@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x107809b0 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Position@@UTCine_Interp@@@@UAEPAXXZ
// FUNCTION: SHH 0x107809d0 ?GetFirstProperty@?$TPropertyDef@UTCine_Position@@UTCine_Interp@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x10780a10 ?SetFirstProperty@?$TPropertyDef@UTCine_Position@@UTCine_Interp@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x10780a60 ?Alloc@?$TCineEventPool@UTCine_Rotation@@@@SAPAUTCine_Rotation@@XZ
// FUNCTION: SHH 0x10780f80 ??_ETCine_Rotation@@UAEPAXI@Z
// FUNCTION: SHH 0x107811c0 ??1TCine_Orientation@@UAE@XZ
// FUNCTION: SHH 0x107811e0 ??1?$TPropertyDef@UTCine_Orientation@@UTCine_Interp@@@@UAE@XZ
// FUNCTION: SHH 0x107812a0 ?ClearProperties@?$TPropertyDef@UTCine_Orientation@@UTCine_Interp@@@@UAEXXZ
// FUNCTION: SHH 0x10781330 ?GetPropertyStack@?$TPropertyDef@UTCine_Orientation@@UTCine_Interp@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10781370 ?GetPropertyArray@?$TPropertyDef@UTCine_Orientation@@UTCine_Interp@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x107813b0 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Orientation@@UTCine_Interp@@@@UAEPAXXZ
// FUNCTION: SHH 0x107813d0 ?GetFirstProperty@?$TPropertyDef@UTCine_Orientation@@UTCine_Interp@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x10781410 ?SetFirstProperty@?$TPropertyDef@UTCine_Orientation@@UTCine_Interp@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x10781460 ??0?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@QAE@XZ
// FUNCTION: SHH 0x10781520 ??_ETCine_Orientation@@UAEPAXI@Z
// FUNCTION: SHH 0x10781560 ??0?$TPropertyDef@UTCine_Orientation@@UTCine_Interp@@@@QAE@XZ
// FUNCTION: SHH 0x10781640 ??0?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10781710 ?ClearProperties@?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@UAEXXZ
// FUNCTION: SHH 0x107817a0 ?GetPropertyStack@?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x107817e0 ?GetPropertyArray@?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x10781820 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@UAEPAXXZ
// FUNCTION: SHH 0x10781840 ?GetFirstProperty@?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x10781880 ?SetFirstProperty@?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x107818d0 ?Alloc@?$TCineEventPool@UTCine_LocalRotation@@@@SAPAUTCine_LocalRotation@@XZ
// FUNCTION: SHH 0x10781d20 ??_GTCine_LocalRotation@@UAEPAXI@Z
// FUNCTION: SHH 0x10781de0 ??0?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@QAE@XZ
// FUNCTION: SHH 0x10781ea0 ??0?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10781f70 ?ClearProperties@?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@UAEXXZ
// FUNCTION: SHH 0x10782000 ?GetPropertyStack@?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10782040 ?GetPropertyArray@?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x10782080 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@UAEPAXXZ
// FUNCTION: SHH 0x107820a0 ?GetFirstProperty@?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x107820e0 ?SetFirstProperty@?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x10782130 ?Alloc@?$TCineEventPool@UTCine_LookAt@@@@SAPAUTCine_LookAt@@XZ
// FUNCTION: SHH 0x10782560 ??_GTCine_LookAt@@UAEPAXI@Z
// FUNCTION: SHH 0x10782620 ??0?$TPropertyDef@UTCine_LookAt@@UTCine_Orientation@@@@QAE@XZ
// FUNCTION: SHH 0x107826e0 ??0?$TPropertyDef@UTCine_LookAt@@UTCine_Orientation@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x107827b0 ??1?$TPropertyDef@UTCine_LookAt@@UTCine_Orientation@@@@UAE@XZ
// FUNCTION: SHH 0x10782850 ?ClearProperties@?$TPropertyDef@UTCine_LookAt@@UTCine_Orientation@@@@UAEXXZ
// FUNCTION: SHH 0x107828e0 ?GetPropertyStack@?$TPropertyDef@UTCine_LookAt@@UTCine_Orientation@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10782920 ?GetPropertyArray@?$TPropertyDef@UTCine_LookAt@@UTCine_Orientation@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x10782960 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_LookAt@@UTCine_Orientation@@@@UAEPAXXZ
// FUNCTION: SHH 0x10782980 ?GetFirstProperty@?$TPropertyDef@UTCine_LookAt@@UTCine_Orientation@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x107829c0 ?SetFirstProperty@?$TPropertyDef@UTCine_LookAt@@UTCine_Orientation@@@@MAEXPAUTProperty@@@Z
// STUB: SHH 0x10782a10 ?Alloc@?$TCineEventPool@UTCine_Scale@@@@SAPAUTCine_Scale@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10782e70 ??_GTCine_Scale@@UAEPAXI@Z
// FUNCTION: SHH 0x10782eb0 ??0?$TPropertyDef@UTCine_Scale@@UTCine_Interp@@@@QAE@XZ
// FUNCTION: SHH 0x10782f90 ??0?$TPropertyDef@UTCine_Scale@@UTCine_Interp@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10783080 ??1?$TPropertyDef@UTCine_Scale@@UTCine_Interp@@@@UAE@XZ
// FUNCTION: SHH 0x10783140 ?ClearProperties@?$TPropertyDef@UTCine_Scale@@UTCine_Interp@@@@UAEXXZ
// FUNCTION: SHH 0x107831d0 ?GetPropertyStack@?$TPropertyDef@UTCine_Scale@@UTCine_Interp@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10783210 ?GetPropertyArray@?$TPropertyDef@UTCine_Scale@@UTCine_Interp@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// STUB: SHH 0x10783250 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Scale@@UTCine_Interp@@@@UAEPAXXZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10783270 ?GetFirstProperty@?$TPropertyDef@UTCine_Scale@@UTCine_Interp@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x107832b0 ?SetFirstProperty@?$TPropertyDef@UTCine_Scale@@UTCine_Interp@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x10783300 ?Alloc@?$TCineEventPool@UTCine_Trigger@@@@SAPAUTCine_Trigger@@XZ
// FUNCTION: SHH 0x10783760 ??_ETCine_Trigger@@UAEPAXI@Z
// FUNCTION: SHH 0x107837e0 ??0?$TPropertyDef@UTCine_Trigger@@UTCine_Instant@@@@QAE@XZ
// FUNCTION: SHH 0x10783940 ??_GTCine_Instant@@UAEPAXI@Z
// FUNCTION: SHH 0x107839e0 ??1TCine_Instant@@UAE@XZ
// FUNCTION: SHH 0x10783a60 ??0?$TPropertyDef@UTCine_Instant@@UTCine_EventRoot@@@@QAE@XZ
// FUNCTION: SHH 0x10783b20 ?ClearProperties@?$TPropertyDef@UTCine_Instant@@UTCine_EventRoot@@@@UAEXXZ
// FUNCTION: SHH 0x10783bb0 ?GetPropertyStack@?$TPropertyDef@UTCine_Instant@@UTCine_EventRoot@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10783bf0 ?GetPropertyArray@?$TPropertyDef@UTCine_Instant@@UTCine_EventRoot@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x10783c30 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Instant@@UTCine_EventRoot@@@@UAEPAXXZ
// FUNCTION: SHH 0x10783c50 ?GetFirstProperty@?$TPropertyDef@UTCine_Instant@@UTCine_EventRoot@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x10783c90 ?SetFirstProperty@?$TPropertyDef@UTCine_Instant@@UTCine_EventRoot@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x10783ce0 ??0?$TPropertyDef@UTCine_Trigger@@UTCine_Instant@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10783db0 ??0?$TPropertyDef@UTCine_Instant@@UTCine_EventRoot@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10783e80 ??1?$TPropertyDef@UTCine_Trigger@@UTCine_Instant@@@@UAE@XZ
// FUNCTION: SHH 0x10783f40 ?ClearProperties@?$TPropertyDef@UTCine_Trigger@@UTCine_Instant@@@@UAEXXZ
// FUNCTION: SHH 0x10783fd0 ?GetPropertyStack@?$TPropertyDef@UTCine_Trigger@@UTCine_Instant@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10784010 ?GetPropertyArray@?$TPropertyDef@UTCine_Trigger@@UTCine_Instant@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x10784050 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Trigger@@UTCine_Instant@@@@UAEPAXXZ
// FUNCTION: SHH 0x10784070 ?GetFirstProperty@?$TPropertyDef@UTCine_Trigger@@UTCine_Instant@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x107840b0 ?SetFirstProperty@?$TPropertyDef@UTCine_Trigger@@UTCine_Instant@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x10784100 ?Alloc@?$TCineEventPool@UTCine_SequenceTrigger@@@@SAPAUTCine_SequenceTrigger@@XZ
// FUNCTION: SHH 0x107845d0 ??_GTCine_SequenceTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x10784650 ??0?$TPropertyDef@UTCine_SequenceTrigger@@UTCine_Instant@@@@QAE@XZ
// FUNCTION: SHH 0x10784710 ??0?$TPropertyDef@UTCine_SequenceTrigger@@UTCine_Instant@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x107847e0 ??1?$TPropertyDef@UTCine_SequenceTrigger@@UTCine_Instant@@@@UAE@XZ
// FUNCTION: SHH 0x107848a0 ?ClearProperties@?$TPropertyDef@UTCine_SequenceTrigger@@UTCine_Instant@@@@UAEXXZ
// FUNCTION: SHH 0x10784930 ?GetPropertyStack@?$TPropertyDef@UTCine_SequenceTrigger@@UTCine_Instant@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10784970 ?GetPropertyArray@?$TPropertyDef@UTCine_SequenceTrigger@@UTCine_Instant@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x107849b0 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_SequenceTrigger@@UTCine_Instant@@@@UAEPAXXZ
// FUNCTION: SHH 0x107849d0 ?GetFirstProperty@?$TPropertyDef@UTCine_SequenceTrigger@@UTCine_Instant@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x10784a10 ?SetFirstProperty@?$TPropertyDef@UTCine_SequenceTrigger@@UTCine_Instant@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x10784a60 ?Alloc@?$TCineEventPool@UTCine_AnimationTrigger@@@@SAPAUTCine_AnimationTrigger@@XZ
// FUNCTION: SHH 0x10785060 ??_ETCine_AnimationTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x10785100 ??0?$TPropertyDef@UTCine_AnimationTrigger@@UTCine_Phase@@@@QAE@XZ
// FUNCTION: SHH 0x10785260 ??_GTCine_Phase@@UAEPAXI@Z
// FUNCTION: SHH 0x10785300 ??1TCine_Phase@@UAE@XZ
// FUNCTION: SHH 0x10785380 ??0?$TPropertyDef@UTCine_Phase@@UTCine_EventRoot@@@@QAE@XZ
// FUNCTION: SHH 0x10785440 ?ClearProperties@?$TPropertyDef@UTCine_Phase@@UTCine_EventRoot@@@@UAEXXZ
// FUNCTION: SHH 0x107854d0 ?GetPropertyStack@?$TPropertyDef@UTCine_Phase@@UTCine_EventRoot@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10785510 ?GetPropertyArray@?$TPropertyDef@UTCine_Phase@@UTCine_EventRoot@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x10785550 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Phase@@UTCine_EventRoot@@@@UAEPAXXZ
// FUNCTION: SHH 0x10785570 ?GetFirstProperty@?$TPropertyDef@UTCine_Phase@@UTCine_EventRoot@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x107855b0 ?SetFirstProperty@?$TPropertyDef@UTCine_Phase@@UTCine_EventRoot@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x10785600 ??0?$TPropertyDef@UTCine_AnimationTrigger@@UTCine_Phase@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x107856d0 ??0?$TPropertyDef@UTCine_Phase@@UTCine_EventRoot@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x107857a0 ??1?$TPropertyDef@UTCine_AnimationTrigger@@UTCine_Phase@@@@UAE@XZ
// FUNCTION: SHH 0x10785860 ?ClearProperties@?$TPropertyDef@UTCine_AnimationTrigger@@UTCine_Phase@@@@UAEXXZ
// FUNCTION: SHH 0x107858f0 ?GetPropertyStack@?$TPropertyDef@UTCine_AnimationTrigger@@UTCine_Phase@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10785930 ?GetPropertyArray@?$TPropertyDef@UTCine_AnimationTrigger@@UTCine_Phase@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x10785970 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_AnimationTrigger@@UTCine_Phase@@@@UAEPAXXZ
// FUNCTION: SHH 0x10785990 ?GetFirstProperty@?$TPropertyDef@UTCine_AnimationTrigger@@UTCine_Phase@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x107859d0 ?SetFirstProperty@?$TPropertyDef@UTCine_AnimationTrigger@@UTCine_Phase@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x10785a20 ?Alloc@?$TCineEventPool@UTCine_FacialTrigger@@@@SAPAUTCine_FacialTrigger@@XZ
// FUNCTION: SHH 0x10785e90 ??_GTCine_FacialTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x10785f10 ??0?$TPropertyDef@UTCine_FacialTrigger@@UTCine_Instant@@@@QAE@XZ
// FUNCTION: SHH 0x10785fd0 ??0?$TPropertyDef@UTCine_FacialTrigger@@UTCine_Instant@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x107860a0 ??1?$TPropertyDef@UTCine_FacialTrigger@@UTCine_Instant@@@@UAE@XZ
// FUNCTION: SHH 0x10786160 ?ClearProperties@?$TPropertyDef@UTCine_FacialTrigger@@UTCine_Instant@@@@UAEXXZ
// FUNCTION: SHH 0x107861f0 ?GetPropertyStack@?$TPropertyDef@UTCine_FacialTrigger@@UTCine_Instant@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10786230 ?GetPropertyArray@?$TPropertyDef@UTCine_FacialTrigger@@UTCine_Instant@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// STUB: SHH 0x10786270 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_FacialTrigger@@UTCine_Instant@@@@UAEPAXXZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10786290 ?GetFirstProperty@?$TPropertyDef@UTCine_FacialTrigger@@UTCine_Instant@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x107862d0 ?SetFirstProperty@?$TPropertyDef@UTCine_FacialTrigger@@UTCine_Instant@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x10786320 ??0?$TPropertyDef@UTCine_FacialTriggerExt@@UTCine_Instant@@@@QAE@XZ
// FUNCTION: SHH 0x107863e0 ??0?$TPropertyDef@UTCine_FacialTriggerExt@@UTCine_Instant@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x107864b0 ??1?$TPropertyDef@UTCine_FacialTriggerExt@@UTCine_Instant@@@@UAE@XZ
// FUNCTION: SHH 0x10786570 ?ClearProperties@?$TPropertyDef@UTCine_FacialTriggerExt@@UTCine_Instant@@@@UAEXXZ
// FUNCTION: SHH 0x10786600 ?GetPropertyStack@?$TPropertyDef@UTCine_FacialTriggerExt@@UTCine_Instant@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10786640 ?GetPropertyArray@?$TPropertyDef@UTCine_FacialTriggerExt@@UTCine_Instant@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x10786680 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_FacialTriggerExt@@UTCine_Instant@@@@UAEPAXXZ
// FUNCTION: SHH 0x107866a0 ?GetFirstProperty@?$TPropertyDef@UTCine_FacialTriggerExt@@UTCine_Instant@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x107866e0 ?SetFirstProperty@?$TPropertyDef@UTCine_FacialTriggerExt@@UTCine_Instant@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x10786730 ?Alloc@?$TCineEventPool@UTCine_FacialTriggerExt@@@@SAPAUTCine_FacialTriggerExt@@XZ
// FUNCTION: SHH 0x107867c0 ??0?$TPropertyDef@UTCine_FOV@@UTCine_Interp@@@@QAE@XZ
// FUNCTION: SHH 0x107868a0 ??0?$TPropertyDef@UTCine_FOV@@UTCine_Interp@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10786990 ??1?$TPropertyDef@UTCine_FOV@@UTCine_Interp@@@@UAE@XZ
// FUNCTION: SHH 0x10786a50 ?ClearProperties@?$TPropertyDef@UTCine_FOV@@UTCine_Interp@@@@UAEXXZ
// FUNCTION: SHH 0x10786ae0 ?GetPropertyStack@?$TPropertyDef@UTCine_FOV@@UTCine_Interp@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10786b20 ?GetPropertyArray@?$TPropertyDef@UTCine_FOV@@UTCine_Interp@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x10786b60 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_FOV@@UTCine_Interp@@@@UAEPAXXZ
// FUNCTION: SHH 0x10786b80 ?GetFirstProperty@?$TPropertyDef@UTCine_FOV@@UTCine_Interp@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x10786bc0 ?SetFirstProperty@?$TPropertyDef@UTCine_FOV@@UTCine_Interp@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x10786c10 ?Alloc@?$TCineEventPool@UTCine_FOV@@@@SAPAUTCine_FOV@@XZ
// STUB: SHH 0x10786ca0 ?Alloc@?$TCineEventPool@UTCine_TimeScale@@@@SAPAUTCine_TimeScale@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x107870e0 ??_GTCine_TimeScale@@UAEPAXI@Z
// FUNCTION: SHH 0x10787120 ??0?$TPropertyDef@UTCine_TimeScale@@UTCine_Interp@@@@QAE@XZ
// STUB: SHH 0x10787200 ??0?$TPropertyDef@UTCine_TimeScale@@UTCine_Interp@@@@QAE@ABU0@@Z // Blocked: Copy construction has a different inline helper or stack-storage shape.
// FUNCTION: SHH 0x107872f0 ??1?$TPropertyDef@UTCine_TimeScale@@UTCine_Interp@@@@UAE@XZ
// FUNCTION: SHH 0x107873b0 ?ClearProperties@?$TPropertyDef@UTCine_TimeScale@@UTCine_Interp@@@@UAEXXZ
// FUNCTION: SHH 0x10787440 ?GetPropertyStack@?$TPropertyDef@UTCine_TimeScale@@UTCine_Interp@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10787480 ?GetPropertyArray@?$TPropertyDef@UTCine_TimeScale@@UTCine_Interp@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x107874c0 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_TimeScale@@UTCine_Interp@@@@UAEPAXXZ
// FUNCTION: SHH 0x107874e0 ?GetFirstProperty@?$TPropertyDef@UTCine_TimeScale@@UTCine_Interp@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x10787520 ?SetFirstProperty@?$TPropertyDef@UTCine_TimeScale@@UTCine_Interp@@@@MAEXPAUTProperty@@@Z
// STUB: SHH 0x10787570 ?Alloc@?$TCineEventPool@UTCine_Alpha@@@@SAPAUTCine_Alpha@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x107879b0 ??_GTCine_Alpha@@UAEPAXI@Z
// FUNCTION: SHH 0x107879f0 ??0?$TPropertyDef@UTCine_Alpha@@UTCine_Interp@@@@QAE@XZ
// STUB: SHH 0x10787ad0 ??0?$TPropertyDef@UTCine_Alpha@@UTCine_Interp@@@@QAE@ABU0@@Z // Blocked: Copy construction has a different inline helper or stack-storage shape.
// FUNCTION: SHH 0x10787bc0 ??1?$TPropertyDef@UTCine_Alpha@@UTCine_Interp@@@@UAE@XZ
// FUNCTION: SHH 0x10787c80 ?ClearProperties@?$TPropertyDef@UTCine_Alpha@@UTCine_Interp@@@@UAEXXZ
// FUNCTION: SHH 0x10787d10 ?GetPropertyStack@?$TPropertyDef@UTCine_Alpha@@UTCine_Interp@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10787d50 ?GetPropertyArray@?$TPropertyDef@UTCine_Alpha@@UTCine_Interp@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x10787d90 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Alpha@@UTCine_Interp@@@@UAEPAXXZ
// FUNCTION: SHH 0x10787db0 ?GetFirstProperty@?$TPropertyDef@UTCine_Alpha@@UTCine_Interp@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x10787df0 ?SetFirstProperty@?$TPropertyDef@UTCine_Alpha@@UTCine_Interp@@@@MAEXPAUTProperty@@@Z
// STUB: SHH 0x10787e40 ?Alloc@?$TCineEventPool@UTCine_Fade@@@@SAPAUTCine_Fade@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10788380 ??_ETCine_Fade@@UAEPAXI@Z
// FUNCTION: SHH 0x107883c0 ??0?$TPropertyDef@UTCine_Fade@@UTCine_Interp@@@@QAE@XZ
// FUNCTION: SHH 0x107884a0 ??0?$TPropertyDef@UTCine_Fade@@UTCine_Interp@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10788590 ??1?$TPropertyDef@UTCine_Fade@@UTCine_Interp@@@@UAE@XZ
// FUNCTION: SHH 0x10788650 ?ClearProperties@?$TPropertyDef@UTCine_Fade@@UTCine_Interp@@@@UAEXXZ
// FUNCTION: SHH 0x107886e0 ?GetPropertyStack@?$TPropertyDef@UTCine_Fade@@UTCine_Interp@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10788720 ?GetPropertyArray@?$TPropertyDef@UTCine_Fade@@UTCine_Interp@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// STUB: SHH 0x10788760 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Fade@@UTCine_Interp@@@@UAEPAXXZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10788780 ?GetFirstProperty@?$TPropertyDef@UTCine_Fade@@UTCine_Interp@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x107887c0 ?SetFirstProperty@?$TPropertyDef@UTCine_Fade@@UTCine_Interp@@@@MAEXPAUTProperty@@@Z
// STUB: SHH 0x10788810 ?Alloc@?$TCineEventPool@UTCine_CharInterpReset@@@@SAPAUTCine_CharInterpReset@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10788ad0 ??_ETCine_CharInterpReset@@UAEPAXI@Z
// FUNCTION: SHH 0x10788b10 ??0?$TPropertyDef@UTCine_CharInterpReset@@UTCine_Instant@@@@QAE@XZ
// FUNCTION: SHH 0x10788bd0 ??1?$TPropertyDef@UTCine_CharInterpReset@@UTCine_Instant@@@@UAE@XZ
// FUNCTION: SHH 0x10788c90 ?ClearProperties@?$TPropertyDef@UTCine_CharInterpReset@@UTCine_Instant@@@@UAEXXZ
// FUNCTION: SHH 0x10788d20 ?GetPropertyStack@?$TPropertyDef@UTCine_CharInterpReset@@UTCine_Instant@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10788d60 ?GetPropertyArray@?$TPropertyDef@UTCine_CharInterpReset@@UTCine_Instant@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x10788da0 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_CharInterpReset@@UTCine_Instant@@@@UAEPAXXZ
// FUNCTION: SHH 0x10788dc0 ?GetFirstProperty@?$TPropertyDef@UTCine_CharInterpReset@@UTCine_Instant@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x10788e00 ?SetFirstProperty@?$TPropertyDef@UTCine_CharInterpReset@@UTCine_Instant@@@@MAEXPAUTProperty@@@Z
// STUB: SHH 0x10788e50 ?Alloc@?$TCineEventPool@UTCine_Dialog@@@@SAPAUTCine_Dialog@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10789330 ??_ETCine_Dialog@@UAEPAXI@Z
// FUNCTION: SHH 0x10789370 ??1TCine_Dialog@@UAE@XZ
// FUNCTION: SHH 0x10789410 ??0?$TPropertyDef@UTCine_Dialog@@UTCine_Instant@@@@QAE@XZ
// FUNCTION: SHH 0x107894d0 ??0?$TPropertyDef@UTCine_Dialog@@UTCine_Instant@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x107895a0 ??1?$TPropertyDef@UTCine_Dialog@@UTCine_Instant@@@@UAE@XZ
// FUNCTION: SHH 0x10789660 ?ClearProperties@?$TPropertyDef@UTCine_Dialog@@UTCine_Instant@@@@UAEXXZ
// FUNCTION: SHH 0x107896f0 ?GetPropertyStack@?$TPropertyDef@UTCine_Dialog@@UTCine_Instant@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10789730 ?GetPropertyArray@?$TPropertyDef@UTCine_Dialog@@UTCine_Instant@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x10789770 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Dialog@@UTCine_Instant@@@@UAEPAXXZ
// FUNCTION: SHH 0x10789790 ?GetFirstProperty@?$TPropertyDef@UTCine_Dialog@@UTCine_Instant@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x107897d0 ?SetFirstProperty@?$TPropertyDef@UTCine_Dialog@@UTCine_Instant@@@@MAEXPAUTProperty@@@Z
// STUB: SHH 0x10789820 ?Alloc@?$TCineEventPool@UTCine_Ghost@@@@SAPAUTCine_Ghost@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10789b90 ??_GTCine_Ghost@@UAEPAXI@Z
// FUNCTION: SHH 0x10789bd0 ??0?$TPropertyDef@UTCine_Ghost@@UTCine_Instant@@@@QAE@XZ
// FUNCTION: SHH 0x10789c90 ??0?$TPropertyDef@UTCine_Ghost@@UTCine_Instant@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10789d60 ??1?$TPropertyDef@UTCine_Ghost@@UTCine_Instant@@@@UAE@XZ
// FUNCTION: SHH 0x10789e20 ?ClearProperties@?$TPropertyDef@UTCine_Ghost@@UTCine_Instant@@@@UAEXXZ
// FUNCTION: SHH 0x10789eb0 ?GetPropertyStack@?$TPropertyDef@UTCine_Ghost@@UTCine_Instant@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10789ef0 ?GetPropertyArray@?$TPropertyDef@UTCine_Ghost@@UTCine_Instant@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x10789f30 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Ghost@@UTCine_Instant@@@@UAEPAXXZ
// FUNCTION: SHH 0x10789f50 ?GetFirstProperty@?$TPropertyDef@UTCine_Ghost@@UTCine_Instant@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x10789f90 ?SetFirstProperty@?$TPropertyDef@UTCine_Ghost@@UTCine_Instant@@@@MAEXPAUTProperty@@@Z
// STUB: SHH 0x10789fe0 ?Alloc@?$TCineEventPool@UTCine_SequenceSwitch@@@@SAPAUTCine_SequenceSwitch@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x1078a4d0 ??_ETCine_SequenceSwitch@@UAEPAXI@Z
// FUNCTION: SHH 0x1078a570 ??0?$TPropertyDef@UTCine_SequenceSwitch@@UTCine_Instant@@@@QAE@XZ
// FUNCTION: SHH 0x1078a630 ??0?$TPropertyDef@UTCine_SequenceSwitch@@UTCine_Instant@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1078a700 ??1?$TPropertyDef@UTCine_SequenceSwitch@@UTCine_Instant@@@@UAE@XZ
// FUNCTION: SHH 0x1078a7c0 ?ClearProperties@?$TPropertyDef@UTCine_SequenceSwitch@@UTCine_Instant@@@@UAEXXZ
// FUNCTION: SHH 0x1078a850 ?GetPropertyStack@?$TPropertyDef@UTCine_SequenceSwitch@@UTCine_Instant@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x1078a890 ?GetPropertyArray@?$TPropertyDef@UTCine_SequenceSwitch@@UTCine_Instant@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x1078a8d0 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_SequenceSwitch@@UTCine_Instant@@@@UAEPAXXZ
// FUNCTION: SHH 0x1078a8f0 ?GetFirstProperty@?$TPropertyDef@UTCine_SequenceSwitch@@UTCine_Instant@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x1078a930 ?SetFirstProperty@?$TPropertyDef@UTCine_SequenceSwitch@@UTCine_Instant@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x1078a980 ?Alloc@?$TCineEventPool@UTCine_DiffusePosition@@@@SAPAUTCine_DiffusePosition@@XZ
// FUNCTION: SHH 0x1078adb0 ??_ETCine_DiffusePosition@@UAEPAXI@Z
// FUNCTION: SHH 0x1078aff0 ??_ETCine_ScrollingTexturePosition@@UAEPAXI@Z
// FUNCTION: SHH 0x1078b030 ??1TCine_ScrollingTexturePosition@@UAE@XZ
// FUNCTION: SHH 0x1078b050 ??0?$TPropertyDef@UTCine_ScrollingTexturePosition@@UTCine_Interp@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1078b140 ??1?$TPropertyDef@UTCine_ScrollingTexturePosition@@UTCine_Interp@@@@UAE@XZ
// FUNCTION: SHH 0x1078b200 ?ClearProperties@?$TPropertyDef@UTCine_ScrollingTexturePosition@@UTCine_Interp@@@@UAEXXZ
// FUNCTION: SHH 0x1078b290 ?GetPropertyStack@?$TPropertyDef@UTCine_ScrollingTexturePosition@@UTCine_Interp@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x1078b2d0 ?GetPropertyArray@?$TPropertyDef@UTCine_ScrollingTexturePosition@@UTCine_Interp@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x1078b310 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_ScrollingTexturePosition@@UTCine_Interp@@@@UAEPAXXZ
// FUNCTION: SHH 0x1078b330 ?GetFirstProperty@?$TPropertyDef@UTCine_ScrollingTexturePosition@@UTCine_Interp@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x1078b370 ?SetFirstProperty@?$TPropertyDef@UTCine_ScrollingTexturePosition@@UTCine_Interp@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x1078b3c0 ??0?$TPropertyDef@UTCine_DiffusePosition@@UTCine_ScrollingTexturePosition@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1078b4a0 ?ClearProperties@?$TPropertyDef@UTCine_DiffusePosition@@UTCine_ScrollingTexturePosition@@@@UAEXXZ
// FUNCTION: SHH 0x1078b530 ?GetPropertyStack@?$TPropertyDef@UTCine_DiffusePosition@@UTCine_ScrollingTexturePosition@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x1078b570 ?GetPropertyArray@?$TPropertyDef@UTCine_DiffusePosition@@UTCine_ScrollingTexturePosition@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x1078b5b0 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_DiffusePosition@@UTCine_ScrollingTexturePosition@@@@UAEPAXXZ
// FUNCTION: SHH 0x1078b5d0 ?GetFirstProperty@?$TPropertyDef@UTCine_DiffusePosition@@UTCine_ScrollingTexturePosition@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x1078b610 ?SetFirstProperty@?$TPropertyDef@UTCine_DiffusePosition@@UTCine_ScrollingTexturePosition@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x1078b660 ?Alloc@?$TCineEventPool@UTCine_SpecularPosition@@@@SAPAUTCine_SpecularPosition@@XZ
// FUNCTION: SHH 0x1078b9f0 ??_ETCine_SpecularPosition@@UAEPAXI@Z
// FUNCTION: SHH 0x1078bab0 ??0?$TPropertyDef@UTCine_SpecularPosition@@UTCine_ScrollingTexturePosition@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1078bb90 ?ClearProperties@?$TPropertyDef@UTCine_SpecularPosition@@UTCine_ScrollingTexturePosition@@@@UAEXXZ
// FUNCTION: SHH 0x1078bc20 ?GetPropertyStack@?$TPropertyDef@UTCine_SpecularPosition@@UTCine_ScrollingTexturePosition@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x1078bc60 ?GetPropertyArray@?$TPropertyDef@UTCine_SpecularPosition@@UTCine_ScrollingTexturePosition@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x1078bca0 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_SpecularPosition@@UTCine_ScrollingTexturePosition@@@@UAEPAXXZ
// FUNCTION: SHH 0x1078bcc0 ?GetFirstProperty@?$TPropertyDef@UTCine_SpecularPosition@@UTCine_ScrollingTexturePosition@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x1078bd00 ?SetFirstProperty@?$TPropertyDef@UTCine_SpecularPosition@@UTCine_ScrollingTexturePosition@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x1078bd50 ?Alloc@?$TCineEventPool@UTCine_NormalPosition@@@@SAPAUTCine_NormalPosition@@XZ
// FUNCTION: SHH 0x1078c0e0 ??_GTCine_NormalPosition@@UAEPAXI@Z
// FUNCTION: SHH 0x1078c1a0 ??0?$TPropertyDef@UTCine_NormalPosition@@UTCine_ScrollingTexturePosition@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1078c280 ?ClearProperties@?$TPropertyDef@UTCine_NormalPosition@@UTCine_ScrollingTexturePosition@@@@UAEXXZ
// FUNCTION: SHH 0x1078c310 ?GetPropertyStack@?$TPropertyDef@UTCine_NormalPosition@@UTCine_ScrollingTexturePosition@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x1078c350 ?GetPropertyArray@?$TPropertyDef@UTCine_NormalPosition@@UTCine_ScrollingTexturePosition@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x1078c390 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_NormalPosition@@UTCine_ScrollingTexturePosition@@@@UAEPAXXZ
// FUNCTION: SHH 0x1078c3b0 ?GetFirstProperty@?$TPropertyDef@UTCine_NormalPosition@@UTCine_ScrollingTexturePosition@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x1078c3f0 ?SetFirstProperty@?$TPropertyDef@UTCine_NormalPosition@@UTCine_ScrollingTexturePosition@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x1078c440 ?Alloc@?$TCineEventPool@UTCine_AlphaPosition@@@@SAPAUTCine_AlphaPosition@@XZ
// FUNCTION: SHH 0x1078c7d0 ??_ETCine_AlphaPosition@@UAEPAXI@Z
// FUNCTION: SHH 0x1078c890 ??0?$TPropertyDef@UTCine_AlphaPosition@@UTCine_ScrollingTexturePosition@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1078c970 ?ClearProperties@?$TPropertyDef@UTCine_AlphaPosition@@UTCine_ScrollingTexturePosition@@@@UAEXXZ
// FUNCTION: SHH 0x1078ca00 ?GetPropertyStack@?$TPropertyDef@UTCine_AlphaPosition@@UTCine_ScrollingTexturePosition@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x1078ca40 ?GetPropertyArray@?$TPropertyDef@UTCine_AlphaPosition@@UTCine_ScrollingTexturePosition@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x1078ca80 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_AlphaPosition@@UTCine_ScrollingTexturePosition@@@@UAEPAXXZ
// FUNCTION: SHH 0x1078caa0 ?GetFirstProperty@?$TPropertyDef@UTCine_AlphaPosition@@UTCine_ScrollingTexturePosition@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x1078cae0 ?SetFirstProperty@?$TPropertyDef@UTCine_AlphaPosition@@UTCine_ScrollingTexturePosition@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x1078cb30 ?Alloc@?$TCineEventPool@UTCine_DiffuseRotation@@@@SAPAUTCine_DiffuseRotation@@XZ
// FUNCTION: SHH 0x1078cf60 ??_ETCine_DiffuseRotation@@UAEPAXI@Z
// FUNCTION: SHH 0x1078d170 ??_ETCine_ScrollingTextureRotation@@UAEPAXI@Z
// FUNCTION: SHH 0x1078d1b0 ??1TCine_ScrollingTextureRotation@@UAE@XZ
// STUB: SHH 0x1078d1d0 ??0?$TPropertyDef@UTCine_ScrollingTextureRotation@@UTCine_Interp@@@@QAE@ABU0@@Z // Blocked: Copy construction has a different inline helper or stack-storage shape.
// FUNCTION: SHH 0x1078d2c0 ??1?$TPropertyDef@UTCine_ScrollingTextureRotation@@UTCine_Interp@@@@UAE@XZ
// FUNCTION: SHH 0x1078d380 ?ClearProperties@?$TPropertyDef@UTCine_ScrollingTextureRotation@@UTCine_Interp@@@@UAEXXZ
// FUNCTION: SHH 0x1078d410 ?GetPropertyStack@?$TPropertyDef@UTCine_ScrollingTextureRotation@@UTCine_Interp@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x1078d450 ?GetPropertyArray@?$TPropertyDef@UTCine_ScrollingTextureRotation@@UTCine_Interp@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x1078d490 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_ScrollingTextureRotation@@UTCine_Interp@@@@UAEPAXXZ
// FUNCTION: SHH 0x1078d4b0 ?GetFirstProperty@?$TPropertyDef@UTCine_ScrollingTextureRotation@@UTCine_Interp@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x1078d4f0 ?SetFirstProperty@?$TPropertyDef@UTCine_ScrollingTextureRotation@@UTCine_Interp@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x1078d540 ??0?$TPropertyDef@UTCine_DiffuseRotation@@UTCine_ScrollingTextureRotation@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1078d620 ?ClearProperties@?$TPropertyDef@UTCine_DiffuseRotation@@UTCine_ScrollingTextureRotation@@@@UAEXXZ
// FUNCTION: SHH 0x1078d6b0 ?GetPropertyStack@?$TPropertyDef@UTCine_DiffuseRotation@@UTCine_ScrollingTextureRotation@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x1078d6f0 ?GetPropertyArray@?$TPropertyDef@UTCine_DiffuseRotation@@UTCine_ScrollingTextureRotation@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x1078d730 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_DiffuseRotation@@UTCine_ScrollingTextureRotation@@@@UAEPAXXZ
// FUNCTION: SHH 0x1078d750 ?GetFirstProperty@?$TPropertyDef@UTCine_DiffuseRotation@@UTCine_ScrollingTextureRotation@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x1078d790 ?SetFirstProperty@?$TPropertyDef@UTCine_DiffuseRotation@@UTCine_ScrollingTextureRotation@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x1078d7e0 ?Alloc@?$TCineEventPool@UTCine_SpecularRotation@@@@SAPAUTCine_SpecularRotation@@XZ
// FUNCTION: SHH 0x1078db70 ??_ETCine_SpecularRotation@@UAEPAXI@Z
// FUNCTION: SHH 0x1078dc10 ??0?$TPropertyDef@UTCine_SpecularRotation@@UTCine_ScrollingTextureRotation@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1078dcf0 ?ClearProperties@?$TPropertyDef@UTCine_SpecularRotation@@UTCine_ScrollingTextureRotation@@@@UAEXXZ
// FUNCTION: SHH 0x1078dd80 ?GetPropertyStack@?$TPropertyDef@UTCine_SpecularRotation@@UTCine_ScrollingTextureRotation@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x1078ddc0 ?GetPropertyArray@?$TPropertyDef@UTCine_SpecularRotation@@UTCine_ScrollingTextureRotation@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x1078de00 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_SpecularRotation@@UTCine_ScrollingTextureRotation@@@@UAEPAXXZ
// FUNCTION: SHH 0x1078de20 ?GetFirstProperty@?$TPropertyDef@UTCine_SpecularRotation@@UTCine_ScrollingTextureRotation@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x1078de60 ?SetFirstProperty@?$TPropertyDef@UTCine_SpecularRotation@@UTCine_ScrollingTextureRotation@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x1078deb0 ?Alloc@?$TCineEventPool@UTCine_NormalRotation@@@@SAPAUTCine_NormalRotation@@XZ
// FUNCTION: SHH 0x1078e240 ??_GTCine_NormalRotation@@UAEPAXI@Z
// FUNCTION: SHH 0x1078e2e0 ??0?$TPropertyDef@UTCine_NormalRotation@@UTCine_ScrollingTextureRotation@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1078e3c0 ?ClearProperties@?$TPropertyDef@UTCine_NormalRotation@@UTCine_ScrollingTextureRotation@@@@UAEXXZ
// FUNCTION: SHH 0x1078e450 ?GetPropertyStack@?$TPropertyDef@UTCine_NormalRotation@@UTCine_ScrollingTextureRotation@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x1078e490 ?GetPropertyArray@?$TPropertyDef@UTCine_NormalRotation@@UTCine_ScrollingTextureRotation@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x1078e4d0 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_NormalRotation@@UTCine_ScrollingTextureRotation@@@@UAEPAXXZ
// FUNCTION: SHH 0x1078e4f0 ?GetFirstProperty@?$TPropertyDef@UTCine_NormalRotation@@UTCine_ScrollingTextureRotation@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x1078e530 ?SetFirstProperty@?$TPropertyDef@UTCine_NormalRotation@@UTCine_ScrollingTextureRotation@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x1078e580 ?Alloc@?$TCineEventPool@UTCine_AlphaRotation@@@@SAPAUTCine_AlphaRotation@@XZ
// FUNCTION: SHH 0x1078e910 ??_ETCine_AlphaRotation@@UAEPAXI@Z
// FUNCTION: SHH 0x1078e9b0 ??0?$TPropertyDef@UTCine_AlphaRotation@@UTCine_ScrollingTextureRotation@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1078ea90 ?ClearProperties@?$TPropertyDef@UTCine_AlphaRotation@@UTCine_ScrollingTextureRotation@@@@UAEXXZ
// FUNCTION: SHH 0x1078eb20 ?GetPropertyStack@?$TPropertyDef@UTCine_AlphaRotation@@UTCine_ScrollingTextureRotation@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x1078eb60 ?GetPropertyArray@?$TPropertyDef@UTCine_AlphaRotation@@UTCine_ScrollingTextureRotation@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x1078eba0 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_AlphaRotation@@UTCine_ScrollingTextureRotation@@@@UAEPAXXZ
// FUNCTION: SHH 0x1078ebc0 ?GetFirstProperty@?$TPropertyDef@UTCine_AlphaRotation@@UTCine_ScrollingTextureRotation@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x1078ec00 ?SetFirstProperty@?$TPropertyDef@UTCine_AlphaRotation@@UTCine_ScrollingTextureRotation@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x1078ec50 ?Alloc@?$TCineEventPool@UTCine_DiffuseScale@@@@SAPAUTCine_DiffuseScale@@XZ
// FUNCTION: SHH 0x1078f080 ??_GTCine_DiffuseScale@@UAEPAXI@Z
// FUNCTION: SHH 0x1078f2c0 ??_GTCine_ScrollingTextureScale@@UAEPAXI@Z
// FUNCTION: SHH 0x1078f300 ??1TCine_ScrollingTextureScale@@UAE@XZ
// FUNCTION: SHH 0x1078f320 ??0?$TPropertyDef@UTCine_ScrollingTextureScale@@UTCine_Interp@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1078f410 ??1?$TPropertyDef@UTCine_ScrollingTextureScale@@UTCine_Interp@@@@UAE@XZ
// FUNCTION: SHH 0x1078f4d0 ?ClearProperties@?$TPropertyDef@UTCine_ScrollingTextureScale@@UTCine_Interp@@@@UAEXXZ
// FUNCTION: SHH 0x1078f560 ?GetPropertyStack@?$TPropertyDef@UTCine_ScrollingTextureScale@@UTCine_Interp@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x1078f5a0 ?GetPropertyArray@?$TPropertyDef@UTCine_ScrollingTextureScale@@UTCine_Interp@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x1078f5e0 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_ScrollingTextureScale@@UTCine_Interp@@@@UAEPAXXZ
// FUNCTION: SHH 0x1078f600 ?GetFirstProperty@?$TPropertyDef@UTCine_ScrollingTextureScale@@UTCine_Interp@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x1078f640 ?SetFirstProperty@?$TPropertyDef@UTCine_ScrollingTextureScale@@UTCine_Interp@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x1078f690 ??0?$TPropertyDef@UTCine_DiffuseScale@@UTCine_ScrollingTextureScale@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1078f770 ?ClearProperties@?$TPropertyDef@UTCine_DiffuseScale@@UTCine_ScrollingTextureScale@@@@UAEXXZ
// FUNCTION: SHH 0x1078f800 ?GetPropertyStack@?$TPropertyDef@UTCine_DiffuseScale@@UTCine_ScrollingTextureScale@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x1078f840 ?GetPropertyArray@?$TPropertyDef@UTCine_DiffuseScale@@UTCine_ScrollingTextureScale@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x1078f880 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_DiffuseScale@@UTCine_ScrollingTextureScale@@@@UAEPAXXZ
// FUNCTION: SHH 0x1078f8a0 ?GetFirstProperty@?$TPropertyDef@UTCine_DiffuseScale@@UTCine_ScrollingTextureScale@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x1078f8e0 ?SetFirstProperty@?$TPropertyDef@UTCine_DiffuseScale@@UTCine_ScrollingTextureScale@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x1078f930 ?Alloc@?$TCineEventPool@UTCine_SpecularScale@@@@SAPAUTCine_SpecularScale@@XZ
// FUNCTION: SHH 0x1078fcc0 ??_GTCine_SpecularScale@@UAEPAXI@Z
// FUNCTION: SHH 0x1078fd80 ??0?$TPropertyDef@UTCine_SpecularScale@@UTCine_ScrollingTextureScale@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1078fe60 ?ClearProperties@?$TPropertyDef@UTCine_SpecularScale@@UTCine_ScrollingTextureScale@@@@UAEXXZ
// FUNCTION: SHH 0x1078fef0 ?GetPropertyStack@?$TPropertyDef@UTCine_SpecularScale@@UTCine_ScrollingTextureScale@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x1078ff30 ?GetPropertyArray@?$TPropertyDef@UTCine_SpecularScale@@UTCine_ScrollingTextureScale@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x1078ff70 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_SpecularScale@@UTCine_ScrollingTextureScale@@@@UAEPAXXZ
// FUNCTION: SHH 0x1078ff90 ?GetFirstProperty@?$TPropertyDef@UTCine_SpecularScale@@UTCine_ScrollingTextureScale@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x1078ffd0 ?SetFirstProperty@?$TPropertyDef@UTCine_SpecularScale@@UTCine_ScrollingTextureScale@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x10790020 ?Alloc@?$TCineEventPool@UTCine_NormalScale@@@@SAPAUTCine_NormalScale@@XZ
// FUNCTION: SHH 0x107903b0 ??_ETCine_NormalScale@@UAEPAXI@Z
// FUNCTION: SHH 0x10790470 ??0?$TPropertyDef@UTCine_NormalScale@@UTCine_ScrollingTextureScale@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10790550 ?ClearProperties@?$TPropertyDef@UTCine_NormalScale@@UTCine_ScrollingTextureScale@@@@UAEXXZ
// FUNCTION: SHH 0x107905e0 ?GetPropertyStack@?$TPropertyDef@UTCine_NormalScale@@UTCine_ScrollingTextureScale@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10790620 ?GetPropertyArray@?$TPropertyDef@UTCine_NormalScale@@UTCine_ScrollingTextureScale@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x10790660 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_NormalScale@@UTCine_ScrollingTextureScale@@@@UAEPAXXZ
// FUNCTION: SHH 0x10790680 ?GetFirstProperty@?$TPropertyDef@UTCine_NormalScale@@UTCine_ScrollingTextureScale@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x107906c0 ?SetFirstProperty@?$TPropertyDef@UTCine_NormalScale@@UTCine_ScrollingTextureScale@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x10790710 ?Alloc@?$TCineEventPool@UTCine_AlphaScale@@@@SAPAUTCine_AlphaScale@@XZ
// FUNCTION: SHH 0x10790aa0 ??_GTCine_AlphaScale@@UAEPAXI@Z
// FUNCTION: SHH 0x10790b60 ??0?$TPropertyDef@UTCine_AlphaScale@@UTCine_ScrollingTextureScale@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10790c40 ?ClearProperties@?$TPropertyDef@UTCine_AlphaScale@@UTCine_ScrollingTextureScale@@@@UAEXXZ
// FUNCTION: SHH 0x10790cd0 ?GetPropertyStack@?$TPropertyDef@UTCine_AlphaScale@@UTCine_ScrollingTextureScale@@@@UAEAAU?$TArray@UTPropertyInstanceInfo@@@@XZ
// FUNCTION: SHH 0x10790d10 ?GetPropertyArray@?$TPropertyDef@UTCine_AlphaScale@@UTCine_ScrollingTextureScale@@@@UAEAAU?$TArray@PAUTProperty@@@@XZ
// FUNCTION: SHH 0x10790d50 ?Prop_GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_AlphaScale@@UTCine_ScrollingTextureScale@@@@UAEPAXXZ
// FUNCTION: SHH 0x10790d70 ?GetFirstProperty@?$TPropertyDef@UTCine_AlphaScale@@UTCine_ScrollingTextureScale@@@@MAEPAUTProperty@@XZ
// FUNCTION: SHH 0x10790db0 ?SetFirstProperty@?$TPropertyDef@UTCine_AlphaScale@@UTCine_ScrollingTextureScale@@@@MAEXPAUTProperty@@@Z
// FUNCTION: SHH 0x10790e00 ??_E?$TPropertyDef@UTCine_EventRoot@@UTCine_Event@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10790e40 ??_G?$TPropertyDef@UTCine_Interp@@UTCine_EventRoot@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10790ee0 ??1TCine_EventRoot@@UAE@XZ
// FUNCTION: SHH 0x10790f00 ??_G?$TPropertyDef@UTCine_Phase@@UTCine_EventRoot@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10790fa0 ??_E?$TPropertyDef@UTCine_Instant@@UTCine_EventRoot@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791040 ??_G?$TPropertyDef@UTCine_Position@@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791080 ??_G?$TPropertyDef@UTCine_Orientation@@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107910c0 ??_G?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791180 ??_G?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791240 ??_E?$TPropertyDef@UTCine_LookAt@@UTCine_Orientation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791300 ??_G?$TPropertyDef@UTCine_Scale@@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791340 ??_E?$TPropertyDef@UTCine_Trigger@@UTCine_Instant@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791380 ??_E?$TPropertyDef@UTCine_SequenceTrigger@@UTCine_Instant@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107913c0 ??_G?$TPropertyDef@UTCine_AnimationTrigger@@UTCine_Phase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791400 ??_G?$TPropertyDef@UTCine_FacialTrigger@@UTCine_Instant@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791440 ??_G?$TPropertyDef@UTCine_FacialTriggerExt@@UTCine_Instant@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791480 ??_G?$TPropertyDef@UTCine_FOV@@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107914c0 ??_G?$TPropertyDef@UTCine_TimeScale@@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791500 ??_E?$TPropertyDef@UTCine_Alpha@@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791540 ??_E?$TPropertyDef@UTCine_Fade@@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791580 ??_G?$TPropertyDef@UTCine_CharInterpReset@@UTCine_Instant@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107915c0 ??_G?$TPropertyDef@UTCine_Dialog@@UTCine_Instant@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791600 ??_E?$TPropertyDef@UTCine_Ghost@@UTCine_Instant@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791640 ??_G?$TPropertyDef@UTCine_SequenceSwitch@@UTCine_Instant@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791680 ??_E?$TPropertyDef@UTCine_ScrollingTexturePosition@@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107916c0 ??_G?$TPropertyDef@UTCine_ScrollingTextureRotation@@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791700 ??_G?$TPropertyDef@UTCine_ScrollingTextureScale@@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791740 ??_E?$TPropertyDef@UTCine_DiffusePosition@@UTCine_ScrollingTexturePosition@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791800 ??_E?$TPropertyDef@UTCine_SpecularPosition@@UTCine_ScrollingTexturePosition@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107918c0 ??_G?$TPropertyDef@UTCine_NormalPosition@@UTCine_ScrollingTexturePosition@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791980 ??_E?$TPropertyDef@UTCine_AlphaPosition@@UTCine_ScrollingTexturePosition@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791a40 ??_G?$TPropertyDef@UTCine_DiffuseRotation@@UTCine_ScrollingTextureRotation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791ae0 ??_E?$TPropertyDef@UTCine_SpecularRotation@@UTCine_ScrollingTextureRotation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791b80 ??_G?$TPropertyDef@UTCine_NormalRotation@@UTCine_ScrollingTextureRotation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791c20 ??_E?$TPropertyDef@UTCine_AlphaRotation@@UTCine_ScrollingTextureRotation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791cc0 ??_E?$TPropertyDef@UTCine_DiffuseScale@@UTCine_ScrollingTextureScale@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791d80 ??_E?$TPropertyDef@UTCine_SpecularScale@@UTCine_ScrollingTextureScale@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791e40 ??_G?$TPropertyDef@UTCine_NormalScale@@UTCine_ScrollingTextureScale@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791f00 ??_G?$TPropertyDef@UTCine_AlphaScale@@UTCine_ScrollingTextureScale@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10791fc0 ??_ETCine_EventRoot@@UAEPAXI@Z
// FUNCTION: SHH 0x10792000 ??0?$TPropertyDef@UTCine_EventRoot@@UTCine_Event@@@@QAE@XZ
// FUNCTION: SHH 0x10792190 ?GetTypeInfo@TCorePropertyHandler@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107921c0 ?GetParentTypeInfo@TCorePropertyHandler@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107921f0 ?GetTypeName@TCorePropertyHandler@@UAEPBDXZ
// FUNCTION: SHH 0x10792210 ??_ETCine_Event@@UAEPAXI@Z
// FUNCTION: SHH 0x10792350 ??0?$TPropertyDef@UTCine_EventRoot@@UTCine_Event@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10792540 ?DeinitPropertyDef@?$TPropertyDef@UTCine_EventRoot@@UTCine_Event@@@@SAXXZ
// FUNCTION: SHH 0x107925b0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_EventRoot@@UTCine_Event@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x107926e0 ?DeinitPropertyDef@?$TPropertyDef@UTCine_Interp@@UTCine_EventRoot@@@@SAXXZ
// FUNCTION: SHH 0x10792750 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Interp@@UTCine_EventRoot@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x107928a0 ?DeinitPropertyDef@?$TPropertyDef@UTCine_Phase@@UTCine_EventRoot@@@@SAXXZ
// FUNCTION: SHH 0x10792910 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Phase@@UTCine_EventRoot@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x10792a40 ?DeinitPropertyDef@?$TPropertyDef@UTCine_Instant@@UTCine_EventRoot@@@@SAXXZ
// FUNCTION: SHH 0x10792ab0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Instant@@UTCine_EventRoot@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x10792be0 ?DeinitPropertyDef@?$TPropertyDef@UTCine_Position@@UTCine_Interp@@@@SAXXZ
// FUNCTION: SHH 0x10792c50 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Position@@UTCine_Interp@@@@CAPAXW4EDataPtrDefault@1@@Z
// STUB: SHH 0x10792d50 ??0?$TPropertyDef@UTCine_Orientation@@UTCine_Interp@@@@QAE@ABU0@@Z // Blocked: Copy construction has a different inline helper or stack-storage shape.
// FUNCTION: SHH 0x10792e40 ?DeinitPropertyDef@?$TPropertyDef@UTCine_Orientation@@UTCine_Interp@@@@SAXXZ
// STUB: SHH 0x10792eb0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Orientation@@UTCine_Interp@@@@CAPAXW4EDataPtrDefault@1@@Z // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10792fe0 ?DeinitPropertyDef@?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@SAXXZ
// FUNCTION: SHH 0x10793050 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x10793150 ?DeinitPropertyDef@?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@SAXXZ
// FUNCTION: SHH 0x107931c0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x107932c0 ?DeinitPropertyDef@?$TPropertyDef@UTCine_LookAt@@UTCine_Orientation@@@@SAXXZ
// FUNCTION: SHH 0x10793330 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_LookAt@@UTCine_Orientation@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x10793430 ?DeinitPropertyDef@?$TPropertyDef@UTCine_Scale@@UTCine_Interp@@@@SAXXZ
// FUNCTION: SHH 0x107934a0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Scale@@UTCine_Interp@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x107935a0 ?DeinitPropertyDef@?$TPropertyDef@UTCine_Trigger@@UTCine_Instant@@@@SAXXZ
// FUNCTION: SHH 0x10793610 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Trigger@@UTCine_Instant@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x10793710 ?DeinitPropertyDef@?$TPropertyDef@UTCine_SequenceTrigger@@UTCine_Instant@@@@SAXXZ
// FUNCTION: SHH 0x10793780 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_SequenceTrigger@@UTCine_Instant@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x10793880 ?DeinitPropertyDef@?$TPropertyDef@UTCine_AnimationTrigger@@UTCine_Phase@@@@SAXXZ
// FUNCTION: SHH 0x107938f0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_AnimationTrigger@@UTCine_Phase@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x107939f0 ?DeinitPropertyDef@?$TPropertyDef@UTCine_FacialTrigger@@UTCine_Instant@@@@SAXXZ
// FUNCTION: SHH 0x10793a60 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_FacialTrigger@@UTCine_Instant@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x10793b60 ?DeinitPropertyDef@?$TPropertyDef@UTCine_FacialTriggerExt@@UTCine_Instant@@@@SAXXZ
// FUNCTION: SHH 0x10793bd0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_FacialTriggerExt@@UTCine_Instant@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x10793cd0 ?DeinitPropertyDef@?$TPropertyDef@UTCine_FOV@@UTCine_Interp@@@@SAXXZ
// FUNCTION: SHH 0x10793d40 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_FOV@@UTCine_Interp@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x10793e40 ?DeinitPropertyDef@?$TPropertyDef@UTCine_TimeScale@@UTCine_Interp@@@@SAXXZ
// STUB: SHH 0x10793eb0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_TimeScale@@UTCine_Interp@@@@CAPAXW4EDataPtrDefault@1@@Z // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10794000 ?DeinitPropertyDef@?$TPropertyDef@UTCine_Alpha@@UTCine_Interp@@@@SAXXZ
// STUB: SHH 0x10794070 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Alpha@@UTCine_Interp@@@@CAPAXW4EDataPtrDefault@1@@Z // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x107941c0 ?DeinitPropertyDef@?$TPropertyDef@UTCine_Fade@@UTCine_Interp@@@@SAXXZ
// FUNCTION: SHH 0x10794230 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Fade@@UTCine_Interp@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x10794330 ?DeinitPropertyDef@?$TPropertyDef@UTCine_CharInterpReset@@UTCine_Instant@@@@SAXXZ
// STUB: SHH 0x107943a0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_CharInterpReset@@UTCine_Instant@@@@CAPAXW4EDataPtrDefault@1@@Z // Blocked: Constructor inlining and stack-storage shape differ from retail.
// STUB: SHH 0x107944d0 ?DeinitPropertyDef@?$TPropertyDef@UTCine_Dialog@@UTCine_Instant@@@@SAXXZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10794540 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Dialog@@UTCine_Instant@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x10794640 ?DeinitPropertyDef@?$TPropertyDef@UTCine_Ghost@@UTCine_Instant@@@@SAXXZ
// STUB: SHH 0x107946b0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_Ghost@@UTCine_Instant@@@@CAPAXW4EDataPtrDefault@1@@Z // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x107947f0 ?DeinitPropertyDef@?$TPropertyDef@UTCine_SequenceSwitch@@UTCine_Instant@@@@SAXXZ
// STUB: SHH 0x10794860 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_SequenceSwitch@@UTCine_Instant@@@@CAPAXW4EDataPtrDefault@1@@Z // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10794960 ?DeinitPropertyDef@?$TPropertyDef@UTCine_ScrollingTexturePosition@@UTCine_Interp@@@@SAXXZ
// FUNCTION: SHH 0x107949d0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_ScrollingTexturePosition@@UTCine_Interp@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x10794b50 ??0?$TPropertyDef@UTCine_ScrollingTexturePosition@@UTCine_Interp@@@@QAE@XZ
// FUNCTION: SHH 0x10794c30 ?DeinitPropertyDef@?$TPropertyDef@UTCine_ScrollingTextureRotation@@UTCine_Interp@@@@SAXXZ
// STUB: SHH 0x10794ca0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_ScrollingTextureRotation@@UTCine_Interp@@@@CAPAXW4EDataPtrDefault@1@@Z // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10794df0 ??0?$TPropertyDef@UTCine_ScrollingTextureRotation@@UTCine_Interp@@@@QAE@XZ
// FUNCTION: SHH 0x10794ed0 ?DeinitPropertyDef@?$TPropertyDef@UTCine_ScrollingTextureScale@@UTCine_Interp@@@@SAXXZ
// FUNCTION: SHH 0x10794f40 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_ScrollingTextureScale@@UTCine_Interp@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x107950c0 ??0?$TPropertyDef@UTCine_ScrollingTextureScale@@UTCine_Interp@@@@QAE@XZ
// STUB: SHH 0x107951a0 ??0?$TPropertyDef@UTCine_DiffusePosition@@UTCine_ScrollingTexturePosition@@@@QAE@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10795240 ?DeinitPropertyDef@?$TPropertyDef@UTCine_DiffusePosition@@UTCine_ScrollingTexturePosition@@@@SAXXZ
// FUNCTION: SHH 0x107952b0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_DiffusePosition@@UTCine_ScrollingTexturePosition@@@@CAPAXW4EDataPtrDefault@1@@Z
// STUB: SHH 0x107953e0 ??0?$TPropertyDef@UTCine_SpecularPosition@@UTCine_ScrollingTexturePosition@@@@QAE@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10795480 ?DeinitPropertyDef@?$TPropertyDef@UTCine_SpecularPosition@@UTCine_ScrollingTexturePosition@@@@SAXXZ
// FUNCTION: SHH 0x107954f0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_SpecularPosition@@UTCine_ScrollingTexturePosition@@@@CAPAXW4EDataPtrDefault@1@@Z
// STUB: SHH 0x10795620 ??0?$TPropertyDef@UTCine_NormalPosition@@UTCine_ScrollingTexturePosition@@@@QAE@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x107956c0 ?DeinitPropertyDef@?$TPropertyDef@UTCine_NormalPosition@@UTCine_ScrollingTexturePosition@@@@SAXXZ
// FUNCTION: SHH 0x10795730 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_NormalPosition@@UTCine_ScrollingTexturePosition@@@@CAPAXW4EDataPtrDefault@1@@Z
// STUB: SHH 0x10795860 ??0?$TPropertyDef@UTCine_AlphaPosition@@UTCine_ScrollingTexturePosition@@@@QAE@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10795900 ?DeinitPropertyDef@?$TPropertyDef@UTCine_AlphaPosition@@UTCine_ScrollingTexturePosition@@@@SAXXZ
// FUNCTION: SHH 0x10795970 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_AlphaPosition@@UTCine_ScrollingTexturePosition@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x10795aa0 ??0?$TPropertyDef@UTCine_DiffuseRotation@@UTCine_ScrollingTextureRotation@@@@QAE@XZ
// FUNCTION: SHH 0x10795b80 ?DeinitPropertyDef@?$TPropertyDef@UTCine_DiffuseRotation@@UTCine_ScrollingTextureRotation@@@@SAXXZ
// FUNCTION: SHH 0x10795bf0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_DiffuseRotation@@UTCine_ScrollingTextureRotation@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x10795d20 ??0?$TPropertyDef@UTCine_SpecularRotation@@UTCine_ScrollingTextureRotation@@@@QAE@XZ
// FUNCTION: SHH 0x10795e00 ?DeinitPropertyDef@?$TPropertyDef@UTCine_SpecularRotation@@UTCine_ScrollingTextureRotation@@@@SAXXZ
// FUNCTION: SHH 0x10795e70 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_SpecularRotation@@UTCine_ScrollingTextureRotation@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x10795fa0 ??0?$TPropertyDef@UTCine_NormalRotation@@UTCine_ScrollingTextureRotation@@@@QAE@XZ
// FUNCTION: SHH 0x10796080 ?DeinitPropertyDef@?$TPropertyDef@UTCine_NormalRotation@@UTCine_ScrollingTextureRotation@@@@SAXXZ
// FUNCTION: SHH 0x107960f0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_NormalRotation@@UTCine_ScrollingTextureRotation@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x10796220 ??0?$TPropertyDef@UTCine_AlphaRotation@@UTCine_ScrollingTextureRotation@@@@QAE@XZ
// FUNCTION: SHH 0x10796300 ?DeinitPropertyDef@?$TPropertyDef@UTCine_AlphaRotation@@UTCine_ScrollingTextureRotation@@@@SAXXZ
// FUNCTION: SHH 0x10796370 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_AlphaRotation@@UTCine_ScrollingTextureRotation@@@@CAPAXW4EDataPtrDefault@1@@Z
// STUB: SHH 0x107964a0 ??0?$TPropertyDef@UTCine_DiffuseScale@@UTCine_ScrollingTextureScale@@@@QAE@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10796540 ?DeinitPropertyDef@?$TPropertyDef@UTCine_DiffuseScale@@UTCine_ScrollingTextureScale@@@@SAXXZ
// FUNCTION: SHH 0x107965b0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_DiffuseScale@@UTCine_ScrollingTextureScale@@@@CAPAXW4EDataPtrDefault@1@@Z
// STUB: SHH 0x107966e0 ??0?$TPropertyDef@UTCine_SpecularScale@@UTCine_ScrollingTextureScale@@@@QAE@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10796780 ?DeinitPropertyDef@?$TPropertyDef@UTCine_SpecularScale@@UTCine_ScrollingTextureScale@@@@SAXXZ
// FUNCTION: SHH 0x107967f0 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_SpecularScale@@UTCine_ScrollingTextureScale@@@@CAPAXW4EDataPtrDefault@1@@Z
// STUB: SHH 0x10796920 ??0?$TPropertyDef@UTCine_NormalScale@@UTCine_ScrollingTextureScale@@@@QAE@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x107969c0 ?DeinitPropertyDef@?$TPropertyDef@UTCine_NormalScale@@UTCine_ScrollingTextureScale@@@@SAXXZ
// FUNCTION: SHH 0x10796a30 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_NormalScale@@UTCine_ScrollingTextureScale@@@@CAPAXW4EDataPtrDefault@1@@Z
// STUB: SHH 0x10796b60 ??0?$TPropertyDef@UTCine_AlphaScale@@UTCine_ScrollingTextureScale@@@@QAE@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x10796c00 ?DeinitPropertyDef@?$TPropertyDef@UTCine_AlphaScale@@UTCine_ScrollingTextureScale@@@@SAXXZ
// FUNCTION: SHH 0x10796c70 ?GetPropertyDataPtrDefault@?$TPropertyDef@UTCine_AlphaScale@@UTCine_ScrollingTextureScale@@@@CAPAXW4EDataPtrDefault@1@@Z
// FUNCTION: SHH 0x107970b0 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_EventRoot@@@?$TPropertyDef@UTCine_EventRoot@@UTCine_Event@@@@@@SA_NXZ
// FUNCTION: SHH 0x10797190 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Interp@@@?$TPropertyDef@UTCine_Interp@@UTCine_EventRoot@@@@@@SA_NXZ
// FUNCTION: SHH 0x10797280 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Interp@@@?$TPropertyDef@UTCine_Interp@@UTCine_EventRoot@@@@@@SA_NXZ
// FUNCTION: SHH 0x10797360 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_Interp@@@?$TPropertyDef@UTCine_Interp@@UTCine_EventRoot@@@@@@SA_NXZ
// FUNCTION: SHH 0x10797400 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Phase@@@?$TPropertyDef@UTCine_Phase@@UTCine_EventRoot@@@@@@SA_NXZ
// FUNCTION: SHH 0x107974f0 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Phase@@@?$TPropertyDef@UTCine_Phase@@UTCine_EventRoot@@@@@@SA_NXZ
// FUNCTION: SHH 0x107975d0 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_Phase@@@?$TPropertyDef@UTCine_Phase@@UTCine_EventRoot@@@@@@SA_NXZ
// FUNCTION: SHH 0x10797670 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Instant@@@?$TPropertyDef@UTCine_Instant@@UTCine_EventRoot@@@@@@SA_NXZ
// FUNCTION: SHH 0x10797760 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Instant@@@?$TPropertyDef@UTCine_Instant@@UTCine_EventRoot@@@@@@SA_NXZ
// FUNCTION: SHH 0x10797840 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_Instant@@@?$TPropertyDef@UTCine_Instant@@UTCine_EventRoot@@@@@@SA_NXZ
// FUNCTION: SHH 0x107978e0 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Position@@@?$TPropertyDef@UTCine_Position@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x107979d0 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Position@@@?$TPropertyDef@UTCine_Position@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x10797ab0 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_Position@@@?$TPropertyDef@UTCine_Position@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x10797b50 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Orientation@@@?$TPropertyDef@UTCine_Orientation@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x10797c40 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Orientation@@@?$TPropertyDef@UTCine_Orientation@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x10797d20 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_Orientation@@@?$TPropertyDef@UTCine_Orientation@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x10797dc0 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Rotation@@@?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@@@SA_NXZ
// FUNCTION: SHH 0x10797eb0 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Rotation@@@?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@@@SA_NXZ
// FUNCTION: SHH 0x10797f90 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_Rotation@@@?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@@@SA_NXZ
// FUNCTION: SHH 0x10798030 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_LocalRotation@@@?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@@@SA_NXZ
// FUNCTION: SHH 0x10798120 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_LocalRotation@@@?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@@@SA_NXZ
// FUNCTION: SHH 0x10798200 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_LocalRotation@@@?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@@@SA_NXZ
// FUNCTION: SHH 0x107982a0 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_LookAt@@@?$TPropertyDef@UTCine_LookAt@@UTCine_Orientation@@@@@@SA_NXZ
// FUNCTION: SHH 0x10798390 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_LookAt@@@?$TPropertyDef@UTCine_LookAt@@UTCine_Orientation@@@@@@SA_NXZ
// FUNCTION: SHH 0x10798470 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_LookAt@@@?$TPropertyDef@UTCine_LookAt@@UTCine_Orientation@@@@@@SA_NXZ
// FUNCTION: SHH 0x10798510 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Scale@@@?$TPropertyDef@UTCine_Scale@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x10798600 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Scale@@@?$TPropertyDef@UTCine_Scale@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x107986e0 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_Scale@@@?$TPropertyDef@UTCine_Scale@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x10798780 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Trigger@@@?$TPropertyDef@UTCine_Trigger@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x10798870 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Trigger@@@?$TPropertyDef@UTCine_Trigger@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x10798950 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_Trigger@@@?$TPropertyDef@UTCine_Trigger@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x107989f0 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_SequenceTrigger@@@?$TPropertyDef@UTCine_SequenceTrigger@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x10798ae0 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_SequenceTrigger@@@?$TPropertyDef@UTCine_SequenceTrigger@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x10798bc0 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_SequenceTrigger@@@?$TPropertyDef@UTCine_SequenceTrigger@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x10798c60 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_AnimationTrigger@@@?$TPropertyDef@UTCine_AnimationTrigger@@UTCine_Phase@@@@@@SA_NXZ
// FUNCTION: SHH 0x10798d50 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_AnimationTrigger@@@?$TPropertyDef@UTCine_AnimationTrigger@@UTCine_Phase@@@@@@SA_NXZ
// FUNCTION: SHH 0x10798e30 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_AnimationTrigger@@@?$TPropertyDef@UTCine_AnimationTrigger@@UTCine_Phase@@@@@@SA_NXZ
// FUNCTION: SHH 0x10798ed0 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_FacialTrigger@@@?$TPropertyDef@UTCine_FacialTrigger@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x10798fc0 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_FacialTrigger@@@?$TPropertyDef@UTCine_FacialTrigger@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x107990a0 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_FacialTrigger@@@?$TPropertyDef@UTCine_FacialTrigger@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x10799140 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_FacialTriggerExt@@@?$TPropertyDef@UTCine_FacialTriggerExt@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x10799230 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_FacialTriggerExt@@@?$TPropertyDef@UTCine_FacialTriggerExt@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x10799310 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_FacialTriggerExt@@@?$TPropertyDef@UTCine_FacialTriggerExt@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x107993b0 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_FOV@@@?$TPropertyDef@UTCine_FOV@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x107994a0 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_FOV@@@?$TPropertyDef@UTCine_FOV@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x10799580 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_FOV@@@?$TPropertyDef@UTCine_FOV@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x10799620 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_TimeScale@@@?$TPropertyDef@UTCine_TimeScale@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x10799710 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_TimeScale@@@?$TPropertyDef@UTCine_TimeScale@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x107997f0 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_TimeScale@@@?$TPropertyDef@UTCine_TimeScale@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x10799890 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Alpha@@@?$TPropertyDef@UTCine_Alpha@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x10799980 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Alpha@@@?$TPropertyDef@UTCine_Alpha@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x10799a60 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_Alpha@@@?$TPropertyDef@UTCine_Alpha@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x10799b00 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Fade@@@?$TPropertyDef@UTCine_Fade@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x10799bf0 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Fade@@@?$TPropertyDef@UTCine_Fade@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x10799cd0 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_Fade@@@?$TPropertyDef@UTCine_Fade@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x10799d70 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_CharInterpReset@@@?$TPropertyDef@UTCine_CharInterpReset@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x10799e60 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_CharInterpReset@@@?$TPropertyDef@UTCine_CharInterpReset@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x10799f40 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_CharInterpReset@@@?$TPropertyDef@UTCine_CharInterpReset@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x10799fe0 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Dialog@@@?$TPropertyDef@UTCine_Dialog@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079a0d0 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Dialog@@@?$TPropertyDef@UTCine_Dialog@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079a1b0 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_Dialog@@@?$TPropertyDef@UTCine_Dialog@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079a250 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Ghost@@@?$TPropertyDef@UTCine_Ghost@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079a340 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_Ghost@@@?$TPropertyDef@UTCine_Ghost@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079a420 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_Ghost@@@?$TPropertyDef@UTCine_Ghost@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079a4c0 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_SequenceSwitch@@@?$TPropertyDef@UTCine_SequenceSwitch@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079a5b0 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_SequenceSwitch@@@?$TPropertyDef@UTCine_SequenceSwitch@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079a690 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_SequenceSwitch@@@?$TPropertyDef@UTCine_SequenceSwitch@@UTCine_Instant@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079a730 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_ScrollingTexturePosition@@@?$TPropertyDef@UTCine_ScrollingTexturePosition@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079a820 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_ScrollingTexturePosition@@@?$TPropertyDef@UTCine_ScrollingTexturePosition@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079a900 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_ScrollingTexturePosition@@@?$TPropertyDef@UTCine_ScrollingTexturePosition@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079a9a0 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_ScrollingTextureRotation@@@?$TPropertyDef@UTCine_ScrollingTextureRotation@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079aa90 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_ScrollingTextureRotation@@@?$TPropertyDef@UTCine_ScrollingTextureRotation@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079ab70 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_ScrollingTextureRotation@@@?$TPropertyDef@UTCine_ScrollingTextureRotation@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079ac10 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_ScrollingTextureScale@@@?$TPropertyDef@UTCine_ScrollingTextureScale@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079ad00 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_ScrollingTextureScale@@@?$TPropertyDef@UTCine_ScrollingTextureScale@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079ade0 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_ScrollingTextureScale@@@?$TPropertyDef@UTCine_ScrollingTextureScale@@UTCine_Interp@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079ae80 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_DiffusePosition@@@?$TPropertyDef@UTCine_DiffusePosition@@UTCine_ScrollingTexturePosition@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079af70 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_DiffusePosition@@@?$TPropertyDef@UTCine_DiffusePosition@@UTCine_ScrollingTexturePosition@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079b050 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_DiffusePosition@@@?$TPropertyDef@UTCine_DiffusePosition@@UTCine_ScrollingTexturePosition@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079b0f0 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_SpecularPosition@@@?$TPropertyDef@UTCine_SpecularPosition@@UTCine_ScrollingTexturePosition@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079b1e0 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_SpecularPosition@@@?$TPropertyDef@UTCine_SpecularPosition@@UTCine_ScrollingTexturePosition@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079b2c0 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_SpecularPosition@@@?$TPropertyDef@UTCine_SpecularPosition@@UTCine_ScrollingTexturePosition@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079b360 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_NormalPosition@@@?$TPropertyDef@UTCine_NormalPosition@@UTCine_ScrollingTexturePosition@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079b450 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_NormalPosition@@@?$TPropertyDef@UTCine_NormalPosition@@UTCine_ScrollingTexturePosition@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079b530 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_NormalPosition@@@?$TPropertyDef@UTCine_NormalPosition@@UTCine_ScrollingTexturePosition@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079b5d0 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_AlphaPosition@@@?$TPropertyDef@UTCine_AlphaPosition@@UTCine_ScrollingTexturePosition@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079b6c0 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_AlphaPosition@@@?$TPropertyDef@UTCine_AlphaPosition@@UTCine_ScrollingTexturePosition@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079b7a0 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_AlphaPosition@@@?$TPropertyDef@UTCine_AlphaPosition@@UTCine_ScrollingTexturePosition@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079b840 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_DiffuseRotation@@@?$TPropertyDef@UTCine_DiffuseRotation@@UTCine_ScrollingTextureRotation@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079b930 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_DiffuseRotation@@@?$TPropertyDef@UTCine_DiffuseRotation@@UTCine_ScrollingTextureRotation@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079ba10 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_DiffuseRotation@@@?$TPropertyDef@UTCine_DiffuseRotation@@UTCine_ScrollingTextureRotation@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079bab0 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_SpecularRotation@@@?$TPropertyDef@UTCine_SpecularRotation@@UTCine_ScrollingTextureRotation@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079bba0 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_SpecularRotation@@@?$TPropertyDef@UTCine_SpecularRotation@@UTCine_ScrollingTextureRotation@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079bc80 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_SpecularRotation@@@?$TPropertyDef@UTCine_SpecularRotation@@UTCine_ScrollingTextureRotation@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079bd20 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_NormalRotation@@@?$TPropertyDef@UTCine_NormalRotation@@UTCine_ScrollingTextureRotation@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079be10 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_NormalRotation@@@?$TPropertyDef@UTCine_NormalRotation@@UTCine_ScrollingTextureRotation@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079bef0 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_NormalRotation@@@?$TPropertyDef@UTCine_NormalRotation@@UTCine_ScrollingTextureRotation@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079bf90 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_AlphaRotation@@@?$TPropertyDef@UTCine_AlphaRotation@@UTCine_ScrollingTextureRotation@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079c080 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_AlphaRotation@@@?$TPropertyDef@UTCine_AlphaRotation@@UTCine_ScrollingTextureRotation@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079c160 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_AlphaRotation@@@?$TPropertyDef@UTCine_AlphaRotation@@UTCine_ScrollingTextureRotation@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079c200 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_DiffuseScale@@@?$TPropertyDef@UTCine_DiffuseScale@@UTCine_ScrollingTextureScale@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079c2f0 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_DiffuseScale@@@?$TPropertyDef@UTCine_DiffuseScale@@UTCine_ScrollingTextureScale@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079c3d0 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_DiffuseScale@@@?$TPropertyDef@UTCine_DiffuseScale@@UTCine_ScrollingTextureScale@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079c470 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_SpecularScale@@@?$TPropertyDef@UTCine_SpecularScale@@UTCine_ScrollingTextureScale@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079c560 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_SpecularScale@@@?$TPropertyDef@UTCine_SpecularScale@@UTCine_ScrollingTextureScale@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079c640 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_SpecularScale@@@?$TPropertyDef@UTCine_SpecularScale@@UTCine_ScrollingTextureScale@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079c6e0 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_NormalScale@@@?$TPropertyDef@UTCine_NormalScale@@UTCine_ScrollingTextureScale@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079c7d0 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_NormalScale@@@?$TPropertyDef@UTCine_NormalScale@@UTCine_ScrollingTextureScale@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079c8b0 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_NormalScale@@@?$TPropertyDef@UTCine_NormalScale@@UTCine_ScrollingTextureScale@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079c950 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_AlphaScale@@@?$TPropertyDef@UTCine_AlphaScale@@UTCine_ScrollingTextureScale@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079ca40 ?Deinit@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_AlphaScale@@@?$TPropertyDef@UTCine_AlphaScale@@UTCine_ScrollingTextureScale@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079cb20 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_AlphaScale@@@?$TPropertyDef@UTCine_AlphaScale@@UTCine_ScrollingTextureScale@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079cbc0 ?Init@?$TPersistentData@U?$TPropertyDefPersistent@UTCine_EventRoot@@@?$TPropertyDef@UTCine_EventRoot@@UTCine_Event@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079ccb0 ?Init@?$TPersistentData@U?$TPropertyDefBasePersistent@UTCine_EventRoot@@@?$TPropertyDef@UTCine_EventRoot@@UTCine_Event@@@@@@SA_NXZ
// FUNCTION: SHH 0x1079d8b0 ??$Prop_AddInstPtr@UIObject@@@TCorePropertyHandler@@QAEPAUTCoreProperty_Object@@PBDAAU?$IInstancePtr@UIObject@@@@G@Z
// FUNCTION: SHH 0x1079db10 ??$Prop_AddInstPtrList@UIObject@@@TCorePropertyHandler@@QAEPAUTCoreProperty_Object@@PBDAAU?$TArray@U?$IInstancePtr@UIObject@@@@@@FG@Z
// FUNCTION: SHH 0x1079e110 ??$Prop_AddInstPtr@UIEnabler@@@TCorePropertyHandler@@QAEPAUTCoreProperty_Object@@PBDAAU?$IInstancePtr@UIEnabler@@@@G@Z
// FUNCTION: SHH 0x1079eed0 ??_E?$TPropertyDef@UTCine_NormalPosition@@UTCine_ScrollingTexturePosition@@@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079eef0 ??_ETCine_AnimationTrigger@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079ef10 ??_ETCine_FOV@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079ef20 ??_E?$TPropertyDef@UTCine_FacialTriggerExt@@UTCine_Instant@@@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079ef30 ??_E?$TPropertyDef@UTCine_Ghost@@UTCine_Instant@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079ef40 ??_E?$TPropertyDef@UTCine_AnimationTrigger@@UTCine_Phase@@@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079ef60 ??_ETCine_ScrollingTextureScale@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079ef70 ??_E?$TPropertyDef@UTCine_ScrollingTextureRotation@@UTCine_Interp@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079ef80 ??_E?$TPropertyDef@UTCine_SequenceSwitch@@UTCine_Instant@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079efa0 ??_E?$TPropertyDef@UTCine_AlphaRotation@@UTCine_ScrollingTextureRotation@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079efd0 ??_ETCine_FacialTrigger@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079efe0 ??_E?$TPropertyDef@UTCine_SpecularRotation@@UTCine_ScrollingTextureRotation@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079eff0 ??_ETCine_ScrollingTexturePosition@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f010 ??_ETCine_Interp@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f020 ??_E?$TPropertyDef@UTCine_NormalScale@@UTCine_ScrollingTextureScale@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f030 ??_ETCine_SpecularScale@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f040 ??_ETCine_AlphaRotation@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f050 ??_ETCine_SequenceSwitch@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f060 ??_ETCine_Ghost@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f070 ??_ETCine_Dialog@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f080 ??_E?$TPropertyDef@UTCine_Alpha@@UTCine_Interp@@@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f090 ??_E?$TPropertyDef@UTCine_Phase@@UTCine_EventRoot@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f0b0 ??_E?$TPropertyDef@UTCine_DiffuseScale@@UTCine_ScrollingTextureScale@@@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f0c0 ??_ETCine_FacialTriggerExt@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f0e0 ??_ETCine_Rotation@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f0f0 ??_ETCine_Phase@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f100 ??_E?$TPropertyDef@UTCine_EventRoot@@UTCine_Event@@@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f110 ??_ETCine_Orientation@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f120 ??_E?$TPropertyDef@UTCine_Instant@@UTCine_EventRoot@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f130 ??_ETCine_SpecularRotation@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f140 ??_E?$TPropertyDef@UTCine_LookAt@@UTCine_Orientation@@@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f150 ??_ETCine_Event@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f160 ??_E?$TPropertyDef@UTCine_DiffusePosition@@UTCine_ScrollingTexturePosition@@@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f180 ??_ETCine_NormalPosition@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f190 ??_E?$TPropertyDef@UTCine_SpecularPosition@@UTCine_ScrollingTexturePosition@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f1b0 ??_ETCine_DiffuseScale@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f1c0 ??_ETCine_AlphaPosition@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f1d0 ??_ETCine_ScrollingTextureRotation@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f1e0 ??_E?$TPropertyDef@UTCine_CharInterpReset@@UTCine_Instant@@@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f1f0 ??_ETCine_SequenceTrigger@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f210 ??_ETCine_SpecularPosition@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f220 ??_ETCine_DiffusePosition@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f230 ??_E?$TPropertyDef@UTCine_Dialog@@UTCine_Instant@@@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f240 ??_ETCine_CharInterpReset@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f250 ??_ETCine_Fade@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f270 ??_E?$TPropertyDef@UTCine_Scale@@UTCine_Interp@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f280 ??_E?$TPropertyDef@UTCine_AlphaScale@@UTCine_ScrollingTextureScale@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f290 ??_E?$TPropertyDef@UTCine_SpecularScale@@UTCine_ScrollingTextureScale@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f2a0 ??_ETCine_Alpha@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f2b0 ??_E?$TPropertyDef@UTCine_TimeScale@@UTCine_Interp@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f2c0 ??_E?$TPropertyDef@UTCine_FOV@@UTCine_Interp@@@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f2e0 ??_E?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f2f0 ??_ETCine_LocalRotation@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f310 ??_ETCine_DiffuseRotation@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f320 ??_ETCine_Trigger@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f340 ??_ETCine_EventRoot@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f370 ??_ETCine_NormalScale@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f390 ??_E?$TPropertyDef@UTCine_SequenceTrigger@@UTCine_Instant@@@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f3a0 ??_E?$TPropertyDef@UTCine_Position@@UTCine_Interp@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f3b0 ??_E?$TPropertyDef@UTCine_NormalRotation@@UTCine_ScrollingTextureRotation@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f3c0 ??_E?$TPropertyDef@UTCine_FacialTrigger@@UTCine_Instant@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f3e0 ??_ETCine_Scale@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f3f0 ??_E?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f400 ??_E?$TPropertyDef@UTCine_Interp@@UTCine_EventRoot@@@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f410 ??_E?$TPropertyDef@UTCine_AlphaPosition@@UTCine_ScrollingTexturePosition@@@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f420 ??_E?$TPropertyDef@UTCine_ScrollingTexturePosition@@UTCine_Interp@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f430 ??_E?$TPropertyDef@UTCine_Orientation@@UTCine_Interp@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f450 ??_E?$TPropertyDef@UTCine_Fade@@UTCine_Interp@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f460 ??_ETCine_TimeScale@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f480 ??_ETCine_Instant@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f490 ??_ETCine_NormalRotation@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f4a0 ??_E?$TPropertyDef@UTCine_ScrollingTextureScale@@UTCine_Interp@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f4b0 ??_ETCine_LookAt@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f4c0 ??_ETCine_AlphaScale@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f4d0 ??_E?$TPropertyDef@UTCine_Trigger@@UTCine_Instant@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f4e0 ??_ETCine_Position@@W3AEPAXI@Z // Blocked: Comparator selects a different incremental-link thunk for the same scalar deleting destructor.
// FUNCTION: SHH 0x1079f4f0 ??_E?$TPropertyDef@UTCine_DiffuseRotation@@UTCine_ScrollingTextureRotation@@@@W3AEPAXI@Z
// FUNCTION: SHH 0x1079f510 ??1?$TFactoryDef@UTCine_Event@@@@UAE@XZ
// FUNCTION: SHH 0x1079f530 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_EventRoot@@U2@U1@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1079f560 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_EventRoot@@U2@U1@@@UAEPBDXZ
// FUNCTION: SHH 0x1079f580 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_EventRoot@@U2@U1@@@UAEPBDXZ
// FUNCTION: SHH 0x1079f5a0 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_EventRoot@@U2@U1@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x1079f660 ?GetFactoryTypeInfo@?$TFactoryDef@UTCine_Event@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1079f680 ?GetFactoryTypeName@?$TFactoryDef@UTCine_Event@@@@UAEPBDXZ
// FUNCTION: SHH 0x1079f6a0 ?GetParentFactoryTypeName@?$TFactoryDef@UTCine_Event@@@@UAEPBDXZ
// FUNCTION: SHH 0x1079f6c0 ??_E?$TFactoryItem@UTCine_Event@@UTCine_EventRoot@@U2@U1@@@UAEPAXI@Z
// FUNCTION: SHH 0x1079f700 ?InitFactoryDef@?$TFactoryDef@UTCine_Event@@@@QAEXXZ
// FUNCTION: SHH 0x1079f770 ??_G?$TFactoryDef@UTCine_Event@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1079f7b0 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_Interp@@U2@UTCine_EventRoot@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1079f7e0 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Interp@@U2@UTCine_EventRoot@@@@UAEPBDXZ
// FUNCTION: SHH 0x1079f800 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Interp@@U2@UTCine_EventRoot@@@@UAEPBDXZ
// FUNCTION: SHH 0x1079f820 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_Interp@@U2@UTCine_EventRoot@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x1079f900 ??_G?$TFactoryItem@UTCine_Event@@UTCine_Interp@@U2@UTCine_EventRoot@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1079f940 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_Phase@@U2@UTCine_EventRoot@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1079f970 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Phase@@U2@UTCine_EventRoot@@@@UAEPBDXZ
// FUNCTION: SHH 0x1079f990 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Phase@@U2@UTCine_EventRoot@@@@UAEPBDXZ
// FUNCTION: SHH 0x1079f9b0 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_Phase@@U2@UTCine_EventRoot@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x1079fa70 ??_E?$TFactoryItem@UTCine_Event@@UTCine_Phase@@U2@UTCine_EventRoot@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1079fab0 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_Instant@@U2@UTCine_EventRoot@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1079fae0 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Instant@@U2@UTCine_EventRoot@@@@UAEPBDXZ
// FUNCTION: SHH 0x1079fb00 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Instant@@U2@UTCine_EventRoot@@@@UAEPBDXZ
// FUNCTION: SHH 0x1079fb20 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_Instant@@U2@UTCine_EventRoot@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x1079fbe0 ??_G?$TFactoryItem@UTCine_Event@@UTCine_Instant@@U2@UTCine_EventRoot@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1079fc20 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_Position@@U2@UTCine_Interp@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1079fc50 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Position@@U2@UTCine_Interp@@@@UAEPBDXZ
// FUNCTION: SHH 0x1079fc70 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Position@@U2@UTCine_Interp@@@@UAEPBDXZ
// FUNCTION: SHH 0x1079fc90 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_Position@@U2@UTCine_Interp@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x1079fd20 ??_G?$TFactoryItem@UTCine_Event@@UTCine_Position@@U2@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1079fd60 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_Orientation@@U2@UTCine_Interp@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1079fd90 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Orientation@@U2@UTCine_Interp@@@@UAEPBDXZ
// FUNCTION: SHH 0x1079fdb0 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Orientation@@U2@UTCine_Interp@@@@UAEPBDXZ
// STUB: SHH 0x1079fdd0 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_Orientation@@U2@UTCine_Interp@@@@UAEPAUTCine_Event@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x1079fe90 ??_G?$TFactoryItem@UTCine_Event@@UTCine_Orientation@@U2@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1079fed0 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_Rotation@@U2@UTCine_Orientation@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1079ff00 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Rotation@@U2@UTCine_Orientation@@@@UAEPBDXZ
// FUNCTION: SHH 0x1079ff20 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Rotation@@U2@UTCine_Orientation@@@@UAEPBDXZ
// FUNCTION: SHH 0x1079ff40 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_Rotation@@U2@UTCine_Orientation@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x1079ffd0 ??_G?$TFactoryItem@UTCine_Event@@UTCine_Rotation@@U2@UTCine_Orientation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a0010 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_LocalRotation@@U2@UTCine_Orientation@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a0040 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_LocalRotation@@U2@UTCine_Orientation@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a0060 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_LocalRotation@@U2@UTCine_Orientation@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a0080 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_LocalRotation@@U2@UTCine_Orientation@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a0110 ??_E?$TFactoryItem@UTCine_Event@@UTCine_LocalRotation@@U2@UTCine_Orientation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a0150 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_LookAt@@U2@UTCine_Orientation@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a0180 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_LookAt@@U2@UTCine_Orientation@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a01a0 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_LookAt@@U2@UTCine_Orientation@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a01c0 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_LookAt@@U2@UTCine_Orientation@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a0250 ??_G?$TFactoryItem@UTCine_Event@@UTCine_LookAt@@U2@UTCine_Orientation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a0290 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_Scale@@U2@UTCine_Interp@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a02c0 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Scale@@U2@UTCine_Interp@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a02e0 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Scale@@U2@UTCine_Interp@@@@UAEPBDXZ
// STUB: SHH 0x107a0300 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_Scale@@U2@UTCine_Interp@@@@UAEPAUTCine_Event@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x107a0390 ??_G?$TFactoryItem@UTCine_Event@@UTCine_Scale@@U2@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a03d0 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_Trigger@@U2@UTCine_Instant@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a0400 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Trigger@@U2@UTCine_Instant@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a0420 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Trigger@@U2@UTCine_Instant@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a0440 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_Trigger@@U2@UTCine_Instant@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a04d0 ??_G?$TFactoryItem@UTCine_Event@@UTCine_Trigger@@U2@UTCine_Instant@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a0510 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_SequenceTrigger@@U2@UTCine_Instant@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a0540 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_SequenceTrigger@@U2@UTCine_Instant@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a0560 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_SequenceTrigger@@U2@UTCine_Instant@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a0580 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_SequenceTrigger@@U2@UTCine_Instant@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a0610 ??_G?$TFactoryItem@UTCine_Event@@UTCine_SequenceTrigger@@U2@UTCine_Instant@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a0650 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_AnimationTrigger@@U2@UTCine_Phase@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a0680 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_AnimationTrigger@@U2@UTCine_Phase@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a06a0 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_AnimationTrigger@@U2@UTCine_Phase@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a06c0 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_AnimationTrigger@@U2@UTCine_Phase@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a0750 ??_E?$TFactoryItem@UTCine_Event@@UTCine_AnimationTrigger@@U2@UTCine_Phase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a0790 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_FacialTrigger@@U2@UTCine_Instant@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a07c0 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_FacialTrigger@@U2@UTCine_Instant@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a07e0 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_FacialTrigger@@U2@UTCine_Instant@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a0800 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_FacialTrigger@@U2@UTCine_Instant@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a0890 ??_E?$TFactoryItem@UTCine_Event@@UTCine_FacialTrigger@@U2@UTCine_Instant@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a08d0 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_FacialTriggerExt@@U2@UTCine_Instant@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a0900 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_FacialTriggerExt@@U2@UTCine_Instant@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a0920 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_FacialTriggerExt@@U2@UTCine_Instant@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a0940 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_FacialTriggerExt@@U2@UTCine_Instant@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a09d0 ??_E?$TFactoryItem@UTCine_Event@@UTCine_FacialTriggerExt@@U2@UTCine_Instant@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a0a10 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_FOV@@U2@UTCine_Interp@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a0a40 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_FOV@@U2@UTCine_Interp@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a0a60 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_FOV@@U2@UTCine_Interp@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a0a80 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_FOV@@U2@UTCine_Interp@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a0b10 ??_G?$TFactoryItem@UTCine_Event@@UTCine_FOV@@U2@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a0b50 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_TimeScale@@U2@UTCine_Interp@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a0b80 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_TimeScale@@U2@UTCine_Interp@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a0ba0 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_TimeScale@@U2@UTCine_Interp@@@@UAEPBDXZ
// STUB: SHH 0x107a0bc0 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_TimeScale@@U2@UTCine_Interp@@@@UAEPAUTCine_Event@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x107a0c90 ??_E?$TFactoryItem@UTCine_Event@@UTCine_TimeScale@@U2@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a0cd0 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_Alpha@@U2@UTCine_Interp@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a0d00 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Alpha@@U2@UTCine_Interp@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a0d20 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Alpha@@U2@UTCine_Interp@@@@UAEPBDXZ
// STUB: SHH 0x107a0d40 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_Alpha@@U2@UTCine_Interp@@@@UAEPAUTCine_Event@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x107a0e10 ??_G?$TFactoryItem@UTCine_Event@@UTCine_Alpha@@U2@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a0e50 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_Fade@@U2@UTCine_Interp@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a0e80 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Fade@@U2@UTCine_Interp@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a0ea0 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Fade@@U2@UTCine_Interp@@@@UAEPBDXZ
// STUB: SHH 0x107a0ec0 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_Fade@@U2@UTCine_Interp@@@@UAEPAUTCine_Event@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x107a0f50 ??_E?$TFactoryItem@UTCine_Event@@UTCine_Fade@@U2@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a0f90 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_CharInterpReset@@U2@UTCine_Interp@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a0fc0 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_CharInterpReset@@U2@UTCine_Interp@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a0fe0 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_CharInterpReset@@U2@UTCine_Interp@@@@UAEPBDXZ
// STUB: SHH 0x107a1000 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_CharInterpReset@@U2@UTCine_Interp@@@@UAEPAUTCine_Event@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x107a10c0 ??_E?$TFactoryItem@UTCine_Event@@UTCine_CharInterpReset@@U2@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a1100 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_Dialog@@U2@UTCine_Instant@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a1130 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Dialog@@U2@UTCine_Instant@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1150 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Dialog@@U2@UTCine_Instant@@@@UAEPBDXZ
// STUB: SHH 0x107a1170 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_Dialog@@U2@UTCine_Instant@@@@UAEPAUTCine_Event@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x107a1200 ??_G?$TFactoryItem@UTCine_Event@@UTCine_Dialog@@U2@UTCine_Instant@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a1240 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_Ghost@@U2@UTCine_Instant@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a1270 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Ghost@@U2@UTCine_Instant@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1290 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_Ghost@@U2@UTCine_Instant@@@@UAEPBDXZ
// STUB: SHH 0x107a12b0 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_Ghost@@U2@UTCine_Instant@@@@UAEPAUTCine_Event@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x107a1370 ??_G?$TFactoryItem@UTCine_Event@@UTCine_Ghost@@U2@UTCine_Instant@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a13b0 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_SequenceSwitch@@U2@UTCine_Instant@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a13e0 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_SequenceSwitch@@U2@UTCine_Instant@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1400 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_SequenceSwitch@@U2@UTCine_Instant@@@@UAEPBDXZ
// STUB: SHH 0x107a1420 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_SequenceSwitch@@U2@UTCine_Instant@@@@UAEPAUTCine_Event@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x107a14b0 ??_E?$TFactoryItem@UTCine_Event@@UTCine_SequenceSwitch@@U2@UTCine_Instant@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a14f0 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_ScrollingTexturePosition@@U2@UTCine_Interp@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a1520 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_ScrollingTexturePosition@@U2@UTCine_Interp@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1540 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_ScrollingTexturePosition@@U2@UTCine_Interp@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1560 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_ScrollingTexturePosition@@U2@UTCine_Interp@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a15f0 ??_E?$TFactoryItem@UTCine_Event@@UTCine_ScrollingTexturePosition@@U2@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a1630 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_ScrollingTextureRotation@@U2@UTCine_Interp@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a1660 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_ScrollingTextureRotation@@U2@UTCine_Interp@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1680 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_ScrollingTextureRotation@@U2@UTCine_Interp@@@@UAEPBDXZ
// STUB: SHH 0x107a16a0 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_ScrollingTextureRotation@@U2@UTCine_Interp@@@@UAEPAUTCine_Event@@XZ // Blocked: Constructor inlining and stack-storage shape differ from retail.
// FUNCTION: SHH 0x107a1770 ??_E?$TFactoryItem@UTCine_Event@@UTCine_ScrollingTextureRotation@@U2@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a17b0 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_ScrollingTextureScale@@U2@UTCine_Interp@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a17e0 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_ScrollingTextureScale@@U2@UTCine_Interp@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1800 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_ScrollingTextureScale@@U2@UTCine_Interp@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1820 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_ScrollingTextureScale@@U2@UTCine_Interp@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a18b0 ??_G?$TFactoryItem@UTCine_Event@@UTCine_ScrollingTextureScale@@U2@UTCine_Interp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a18f0 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_DiffusePosition@@U2@UTCine_ScrollingTexturePosition@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a1920 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_DiffusePosition@@U2@UTCine_ScrollingTexturePosition@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1940 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_DiffusePosition@@U2@UTCine_ScrollingTexturePosition@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1960 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_DiffusePosition@@U2@UTCine_ScrollingTexturePosition@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a1a20 ??_E?$TFactoryItem@UTCine_Event@@UTCine_DiffusePosition@@U2@UTCine_ScrollingTexturePosition@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a1a60 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_SpecularPosition@@U2@UTCine_ScrollingTexturePosition@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a1a90 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_SpecularPosition@@U2@UTCine_ScrollingTexturePosition@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1ab0 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_SpecularPosition@@U2@UTCine_ScrollingTexturePosition@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1ad0 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_SpecularPosition@@U2@UTCine_ScrollingTexturePosition@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a1b90 ??_E?$TFactoryItem@UTCine_Event@@UTCine_SpecularPosition@@U2@UTCine_ScrollingTexturePosition@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a1bd0 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_NormalPosition@@U2@UTCine_ScrollingTexturePosition@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a1c00 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_NormalPosition@@U2@UTCine_ScrollingTexturePosition@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1c20 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_NormalPosition@@U2@UTCine_ScrollingTexturePosition@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1c40 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_NormalPosition@@U2@UTCine_ScrollingTexturePosition@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a1d00 ??_G?$TFactoryItem@UTCine_Event@@UTCine_NormalPosition@@U2@UTCine_ScrollingTexturePosition@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a1d40 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_AlphaPosition@@U2@UTCine_ScrollingTexturePosition@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a1d70 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_AlphaPosition@@U2@UTCine_ScrollingTexturePosition@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1d90 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_AlphaPosition@@U2@UTCine_ScrollingTexturePosition@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1db0 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_AlphaPosition@@U2@UTCine_ScrollingTexturePosition@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a1e70 ??_E?$TFactoryItem@UTCine_Event@@UTCine_AlphaPosition@@U2@UTCine_ScrollingTexturePosition@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a1eb0 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_DiffuseRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a1ee0 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_DiffuseRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1f00 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_DiffuseRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a1f20 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_DiffuseRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a1fe0 ??_E?$TFactoryItem@UTCine_Event@@UTCine_DiffuseRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a2020 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_SpecularRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a2050 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_SpecularRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a2070 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_SpecularRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a2090 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_SpecularRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a2150 ??_E?$TFactoryItem@UTCine_Event@@UTCine_SpecularRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a2190 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_NormalRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a21c0 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_NormalRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a21e0 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_NormalRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a2200 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_NormalRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a22c0 ??_G?$TFactoryItem@UTCine_Event@@UTCine_NormalRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a2300 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_AlphaRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a2330 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_AlphaRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a2350 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_AlphaRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a2370 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_AlphaRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a2430 ??_G?$TFactoryItem@UTCine_Event@@UTCine_AlphaRotation@@U2@UTCine_ScrollingTextureRotation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a2470 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_DiffuseScale@@U2@UTCine_ScrollingTextureScale@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a24a0 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_DiffuseScale@@U2@UTCine_ScrollingTextureScale@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a24c0 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_DiffuseScale@@U2@UTCine_ScrollingTextureScale@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a24e0 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_DiffuseScale@@U2@UTCine_ScrollingTextureScale@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a25a0 ??_G?$TFactoryItem@UTCine_Event@@UTCine_DiffuseScale@@U2@UTCine_ScrollingTextureScale@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a25e0 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_SpecularScale@@U2@UTCine_ScrollingTextureScale@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a2610 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_SpecularScale@@U2@UTCine_ScrollingTextureScale@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a2630 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_SpecularScale@@U2@UTCine_ScrollingTextureScale@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a2650 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_SpecularScale@@U2@UTCine_ScrollingTextureScale@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a2710 ??_E?$TFactoryItem@UTCine_Event@@UTCine_SpecularScale@@U2@UTCine_ScrollingTextureScale@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a2750 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_NormalScale@@U2@UTCine_ScrollingTextureScale@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a2780 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_NormalScale@@U2@UTCine_ScrollingTextureScale@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a27a0 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_NormalScale@@U2@UTCine_ScrollingTextureScale@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a27c0 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_NormalScale@@U2@UTCine_ScrollingTextureScale@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a2880 ??_E?$TFactoryItem@UTCine_Event@@UTCine_NormalScale@@U2@UTCine_ScrollingTextureScale@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107a28c0 ?GetFactoryTypeInfo@?$TFactoryItem@UTCine_Event@@UTCine_AlphaScale@@U2@UTCine_ScrollingTextureScale@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107a28f0 ?GetFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_AlphaScale@@U2@UTCine_ScrollingTextureScale@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a2910 ?GetParentFactoryTypeName@?$TFactoryItem@UTCine_Event@@UTCine_AlphaScale@@U2@UTCine_ScrollingTextureScale@@@@UAEPBDXZ
// FUNCTION: SHH 0x107a2930 ?CreateFactoryItem@?$TFactoryItem@UTCine_Event@@UTCine_AlphaScale@@U2@UTCine_ScrollingTextureScale@@@@UAEPAUTCine_Event@@XZ
// FUNCTION: SHH 0x107a29f0 ??_G?$TFactoryItem@UTCine_Event@@UTCine_AlphaScale@@U2@UTCine_ScrollingTextureScale@@@@UAEPAXI@Z

template struct TPropertyDef<TCine_EventRoot, TCine_Event>;
template struct TFactoryItem<TCine_Event, TCine_EventRoot, TCine_EventRoot, TCine_Event>;
template TFactoryItem<TCine_Event, TCine_EventRoot, TCine_EventRoot, TCine_Event>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_EventRoot, TCine_EventRoot, TCine_Event> TCine_EventRoot::sm_aFactoryItemTCine_EventRoot;
template struct TPropertyDef<TCine_Interp, TCine_EventRoot>;
template struct TFactoryItem<TCine_Event, TCine_Interp, TCine_Interp, TCine_EventRoot>;
template TFactoryItem<TCine_Event, TCine_Interp, TCine_Interp, TCine_EventRoot>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_Interp, TCine_Interp, TCine_EventRoot> TCine_Interp::sm_aFactoryItemTCine_Interp;
template struct TPropertyDef<TCine_Phase, TCine_EventRoot>;
template struct TFactoryItem<TCine_Event, TCine_Phase, TCine_Phase, TCine_EventRoot>;
template TFactoryItem<TCine_Event, TCine_Phase, TCine_Phase, TCine_EventRoot>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_Phase, TCine_Phase, TCine_EventRoot> TCine_Phase::sm_aFactoryItemTCine_Phase;
template struct TPropertyDef<TCine_Instant, TCine_EventRoot>;
template struct TFactoryItem<TCine_Event, TCine_Instant, TCine_Instant, TCine_EventRoot>;
template TFactoryItem<TCine_Event, TCine_Instant, TCine_Instant, TCine_EventRoot>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_Instant, TCine_Instant, TCine_EventRoot> TCine_Instant::sm_aFactoryItemTCine_Instant;
template struct TPropertyDef<TCine_Position, TCine_Interp>;
template struct TFactoryItem<TCine_Event, TCine_Position, TCine_Position, TCine_Interp>;
template TFactoryItem<TCine_Event, TCine_Position, TCine_Position, TCine_Interp>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_Position, TCine_Position, TCine_Interp> TCine_Position::sm_aFactoryItemTCine_Position;
template TCine_Position* TCineEventPool<TCine_Position>::Alloc();
template struct TPropertyDef<TCine_Orientation, TCine_Interp>;
template struct TFactoryItem<TCine_Event, TCine_Orientation, TCine_Orientation, TCine_Interp>;
template TFactoryItem<TCine_Event, TCine_Orientation, TCine_Orientation, TCine_Interp>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_Orientation, TCine_Orientation, TCine_Interp> TCine_Orientation::sm_aFactoryItemTCine_Orientation;
template struct TPropertyDef<TCine_Rotation, TCine_Orientation>;
template struct TFactoryItem<TCine_Event, TCine_Rotation, TCine_Rotation, TCine_Orientation>;
template TFactoryItem<TCine_Event, TCine_Rotation, TCine_Rotation, TCine_Orientation>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_Rotation, TCine_Rotation, TCine_Orientation> TCine_Rotation::sm_aFactoryItemTCine_Rotation;
template TCine_Rotation* TCineEventPool<TCine_Rotation>::Alloc();
template struct TPropertyDef<TCine_LocalRotation, TCine_Orientation>;
template struct TFactoryItem<TCine_Event, TCine_LocalRotation, TCine_LocalRotation, TCine_Orientation>;
template TFactoryItem<TCine_Event, TCine_LocalRotation, TCine_LocalRotation, TCine_Orientation>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_LocalRotation, TCine_LocalRotation, TCine_Orientation> TCine_LocalRotation::sm_aFactoryItemTCine_LocalRotation;
template TCine_LocalRotation* TCineEventPool<TCine_LocalRotation>::Alloc();
template struct TPropertyDef<TCine_LookAt, TCine_Orientation>;
template struct TFactoryItem<TCine_Event, TCine_LookAt, TCine_LookAt, TCine_Orientation>;
template TFactoryItem<TCine_Event, TCine_LookAt, TCine_LookAt, TCine_Orientation>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_LookAt, TCine_LookAt, TCine_Orientation> TCine_LookAt::sm_aFactoryItemTCine_LookAt;
template TCine_LookAt* TCineEventPool<TCine_LookAt>::Alloc();
template struct TPropertyDef<TCine_Scale, TCine_Interp>;
template struct TFactoryItem<TCine_Event, TCine_Scale, TCine_Scale, TCine_Interp>;
template TFactoryItem<TCine_Event, TCine_Scale, TCine_Scale, TCine_Interp>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_Scale, TCine_Scale, TCine_Interp> TCine_Scale::sm_aFactoryItemTCine_Scale;
template TCine_Scale* TCineEventPool<TCine_Scale>::Alloc();
template struct TPropertyDef<TCine_Trigger, TCine_Instant>;
template struct TFactoryItem<TCine_Event, TCine_Trigger, TCine_Trigger, TCine_Instant>;
template TFactoryItem<TCine_Event, TCine_Trigger, TCine_Trigger, TCine_Instant>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_Trigger, TCine_Trigger, TCine_Instant> TCine_Trigger::sm_aFactoryItemTCine_Trigger;
template TCine_Trigger* TCineEventPool<TCine_Trigger>::Alloc();
template struct TPropertyDef<TCine_SequenceTrigger, TCine_Instant>;
template struct TFactoryItem<TCine_Event, TCine_SequenceTrigger, TCine_SequenceTrigger, TCine_Instant>;
template TFactoryItem<TCine_Event, TCine_SequenceTrigger, TCine_SequenceTrigger, TCine_Instant>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_SequenceTrigger, TCine_SequenceTrigger, TCine_Instant> TCine_SequenceTrigger::sm_aFactoryItemTCine_SequenceTrigger;
template TCine_SequenceTrigger* TCineEventPool<TCine_SequenceTrigger>::Alloc();
template struct TPropertyDef<TCine_AnimationTrigger, TCine_Phase>;
template struct TFactoryItem<TCine_Event, TCine_AnimationTrigger, TCine_AnimationTrigger, TCine_Phase>;
template TFactoryItem<TCine_Event, TCine_AnimationTrigger, TCine_AnimationTrigger, TCine_Phase>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_AnimationTrigger, TCine_AnimationTrigger, TCine_Phase> TCine_AnimationTrigger::sm_aFactoryItemTCine_AnimationTrigger;
template TCine_AnimationTrigger* TCineEventPool<TCine_AnimationTrigger>::Alloc();
template struct TPropertyDef<TCine_FacialTrigger, TCine_Instant>;
template struct TFactoryItem<TCine_Event, TCine_FacialTrigger, TCine_FacialTrigger, TCine_Instant>;
template TFactoryItem<TCine_Event, TCine_FacialTrigger, TCine_FacialTrigger, TCine_Instant>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_FacialTrigger, TCine_FacialTrigger, TCine_Instant> TCine_FacialTrigger::sm_aFactoryItemTCine_FacialTrigger;
template TCine_FacialTrigger* TCineEventPool<TCine_FacialTrigger>::Alloc();
template struct TPropertyDef<TCine_FacialTriggerExt, TCine_Instant>;
template struct TFactoryItem<TCine_Event, TCine_FacialTriggerExt, TCine_FacialTriggerExt, TCine_Instant>;
template TFactoryItem<TCine_Event, TCine_FacialTriggerExt, TCine_FacialTriggerExt, TCine_Instant>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_FacialTriggerExt, TCine_FacialTriggerExt, TCine_Instant> TCine_FacialTriggerExt::sm_aFactoryItemTCine_FacialTriggerExt;
template TCine_FacialTriggerExt* TCineEventPool<TCine_FacialTriggerExt>::Alloc();
template struct TPropertyDef<TCine_FOV, TCine_Interp>;
template struct TFactoryItem<TCine_Event, TCine_FOV, TCine_FOV, TCine_Interp>;
template TFactoryItem<TCine_Event, TCine_FOV, TCine_FOV, TCine_Interp>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_FOV, TCine_FOV, TCine_Interp> TCine_FOV::sm_aFactoryItemTCine_FOV;
template TCine_FOV* TCineEventPool<TCine_FOV>::Alloc();
template struct TPropertyDef<TCine_TimeScale, TCine_Interp>;
template struct TFactoryItem<TCine_Event, TCine_TimeScale, TCine_TimeScale, TCine_Interp>;
template TFactoryItem<TCine_Event, TCine_TimeScale, TCine_TimeScale, TCine_Interp>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_TimeScale, TCine_TimeScale, TCine_Interp> TCine_TimeScale::sm_aFactoryItemTCine_TimeScale;
template TCine_TimeScale* TCineEventPool<TCine_TimeScale>::Alloc();
template struct TPropertyDef<TCine_Alpha, TCine_Interp>;
template struct TFactoryItem<TCine_Event, TCine_Alpha, TCine_Alpha, TCine_Interp>;
template TFactoryItem<TCine_Event, TCine_Alpha, TCine_Alpha, TCine_Interp>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_Alpha, TCine_Alpha, TCine_Interp> TCine_Alpha::sm_aFactoryItemTCine_Alpha;
template TCine_Alpha* TCineEventPool<TCine_Alpha>::Alloc();
template struct TPropertyDef<TCine_Fade, TCine_Interp>;
template struct TFactoryItem<TCine_Event, TCine_Fade, TCine_Fade, TCine_Interp>;
template TFactoryItem<TCine_Event, TCine_Fade, TCine_Fade, TCine_Interp>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_Fade, TCine_Fade, TCine_Interp> TCine_Fade::sm_aFactoryItemTCine_Fade;
template TCine_Fade* TCineEventPool<TCine_Fade>::Alloc();
template struct TPropertyDef<TCine_CharInterpReset, TCine_Instant>;
template struct TFactoryItem<TCine_Event, TCine_CharInterpReset, TCine_CharInterpReset, TCine_Interp>;
template TFactoryItem<TCine_Event, TCine_CharInterpReset, TCine_CharInterpReset, TCine_Interp>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_CharInterpReset, TCine_CharInterpReset, TCine_Interp> TCine_CharInterpReset::sm_aFactoryItemTCine_CharInterpReset;
template TCine_CharInterpReset* TCineEventPool<TCine_CharInterpReset>::Alloc();
template struct TPropertyDef<TCine_Dialog, TCine_Instant>;
template struct TFactoryItem<TCine_Event, TCine_Dialog, TCine_Dialog, TCine_Instant>;
template TFactoryItem<TCine_Event, TCine_Dialog, TCine_Dialog, TCine_Instant>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_Dialog, TCine_Dialog, TCine_Instant> TCine_Dialog::sm_aFactoryItemTCine_Dialog;
template TCine_Dialog* TCineEventPool<TCine_Dialog>::Alloc();
template struct TPropertyDef<TCine_Ghost, TCine_Instant>;
template struct TFactoryItem<TCine_Event, TCine_Ghost, TCine_Ghost, TCine_Instant>;
template TFactoryItem<TCine_Event, TCine_Ghost, TCine_Ghost, TCine_Instant>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_Ghost, TCine_Ghost, TCine_Instant> TCine_Ghost::sm_aFactoryItemTCine_Ghost;
template TCine_Ghost* TCineEventPool<TCine_Ghost>::Alloc();
template struct TPropertyDef<TCine_SequenceSwitch, TCine_Instant>;
template struct TFactoryItem<TCine_Event, TCine_SequenceSwitch, TCine_SequenceSwitch, TCine_Instant>;
template TFactoryItem<TCine_Event, TCine_SequenceSwitch, TCine_SequenceSwitch, TCine_Instant>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_SequenceSwitch, TCine_SequenceSwitch, TCine_Instant> TCine_SequenceSwitch::sm_aFactoryItemTCine_SequenceSwitch;
template TCine_SequenceSwitch* TCineEventPool<TCine_SequenceSwitch>::Alloc();
template struct TPropertyDef<TCine_ScrollingTexturePosition, TCine_Interp>;
template struct TFactoryItem<TCine_Event, TCine_ScrollingTexturePosition, TCine_ScrollingTexturePosition, TCine_Interp>;
template TFactoryItem<TCine_Event, TCine_ScrollingTexturePosition, TCine_ScrollingTexturePosition, TCine_Interp>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_ScrollingTexturePosition, TCine_ScrollingTexturePosition, TCine_Interp> TCine_ScrollingTexturePosition::sm_aFactoryItemTCine_ScrollingTexturePosition;
template struct TPropertyDef<TCine_ScrollingTextureRotation, TCine_Interp>;
template struct TFactoryItem<TCine_Event, TCine_ScrollingTextureRotation, TCine_ScrollingTextureRotation, TCine_Interp>;
template TFactoryItem<TCine_Event, TCine_ScrollingTextureRotation, TCine_ScrollingTextureRotation, TCine_Interp>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_ScrollingTextureRotation, TCine_ScrollingTextureRotation, TCine_Interp> TCine_ScrollingTextureRotation::sm_aFactoryItemTCine_ScrollingTextureRotation;
template struct TPropertyDef<TCine_ScrollingTextureScale, TCine_Interp>;
template struct TFactoryItem<TCine_Event, TCine_ScrollingTextureScale, TCine_ScrollingTextureScale, TCine_Interp>;
template TFactoryItem<TCine_Event, TCine_ScrollingTextureScale, TCine_ScrollingTextureScale, TCine_Interp>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_ScrollingTextureScale, TCine_ScrollingTextureScale, TCine_Interp> TCine_ScrollingTextureScale::sm_aFactoryItemTCine_ScrollingTextureScale;
template struct TPropertyDef<TCine_DiffusePosition, TCine_ScrollingTexturePosition>;
template struct TFactoryItem<TCine_Event, TCine_DiffusePosition, TCine_DiffusePosition, TCine_ScrollingTexturePosition>;
template TFactoryItem<TCine_Event, TCine_DiffusePosition, TCine_DiffusePosition, TCine_ScrollingTexturePosition>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_DiffusePosition, TCine_DiffusePosition, TCine_ScrollingTexturePosition> TCine_DiffusePosition::sm_aFactoryItemTCine_DiffusePosition;
template TCine_DiffusePosition* TCineEventPool<TCine_DiffusePosition>::Alloc();
template struct TPropertyDef<TCine_SpecularPosition, TCine_ScrollingTexturePosition>;
template struct TFactoryItem<TCine_Event, TCine_SpecularPosition, TCine_SpecularPosition, TCine_ScrollingTexturePosition>;
template TFactoryItem<TCine_Event, TCine_SpecularPosition, TCine_SpecularPosition, TCine_ScrollingTexturePosition>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_SpecularPosition, TCine_SpecularPosition, TCine_ScrollingTexturePosition> TCine_SpecularPosition::sm_aFactoryItemTCine_SpecularPosition;
template TCine_SpecularPosition* TCineEventPool<TCine_SpecularPosition>::Alloc();
template struct TPropertyDef<TCine_NormalPosition, TCine_ScrollingTexturePosition>;
template struct TFactoryItem<TCine_Event, TCine_NormalPosition, TCine_NormalPosition, TCine_ScrollingTexturePosition>;
template TFactoryItem<TCine_Event, TCine_NormalPosition, TCine_NormalPosition, TCine_ScrollingTexturePosition>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_NormalPosition, TCine_NormalPosition, TCine_ScrollingTexturePosition> TCine_NormalPosition::sm_aFactoryItemTCine_NormalPosition;
template TCine_NormalPosition* TCineEventPool<TCine_NormalPosition>::Alloc();
template struct TPropertyDef<TCine_AlphaPosition, TCine_ScrollingTexturePosition>;
template struct TFactoryItem<TCine_Event, TCine_AlphaPosition, TCine_AlphaPosition, TCine_ScrollingTexturePosition>;
template TFactoryItem<TCine_Event, TCine_AlphaPosition, TCine_AlphaPosition, TCine_ScrollingTexturePosition>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_AlphaPosition, TCine_AlphaPosition, TCine_ScrollingTexturePosition> TCine_AlphaPosition::sm_aFactoryItemTCine_AlphaPosition;
template TCine_AlphaPosition* TCineEventPool<TCine_AlphaPosition>::Alloc();
template struct TPropertyDef<TCine_DiffuseRotation, TCine_ScrollingTextureRotation>;
template struct TFactoryItem<TCine_Event, TCine_DiffuseRotation, TCine_DiffuseRotation, TCine_ScrollingTextureRotation>;
template TFactoryItem<TCine_Event, TCine_DiffuseRotation, TCine_DiffuseRotation, TCine_ScrollingTextureRotation>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_DiffuseRotation, TCine_DiffuseRotation, TCine_ScrollingTextureRotation> TCine_DiffuseRotation::sm_aFactoryItemTCine_DiffuseRotation;
template TCine_DiffuseRotation* TCineEventPool<TCine_DiffuseRotation>::Alloc();
template struct TPropertyDef<TCine_SpecularRotation, TCine_ScrollingTextureRotation>;
template struct TFactoryItem<TCine_Event, TCine_SpecularRotation, TCine_SpecularRotation, TCine_ScrollingTextureRotation>;
template TFactoryItem<TCine_Event, TCine_SpecularRotation, TCine_SpecularRotation, TCine_ScrollingTextureRotation>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_SpecularRotation, TCine_SpecularRotation, TCine_ScrollingTextureRotation> TCine_SpecularRotation::sm_aFactoryItemTCine_SpecularRotation;
template TCine_SpecularRotation* TCineEventPool<TCine_SpecularRotation>::Alloc();
template struct TPropertyDef<TCine_NormalRotation, TCine_ScrollingTextureRotation>;
template struct TFactoryItem<TCine_Event, TCine_NormalRotation, TCine_NormalRotation, TCine_ScrollingTextureRotation>;
template TFactoryItem<TCine_Event, TCine_NormalRotation, TCine_NormalRotation, TCine_ScrollingTextureRotation>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_NormalRotation, TCine_NormalRotation, TCine_ScrollingTextureRotation> TCine_NormalRotation::sm_aFactoryItemTCine_NormalRotation;
template TCine_NormalRotation* TCineEventPool<TCine_NormalRotation>::Alloc();
template struct TPropertyDef<TCine_AlphaRotation, TCine_ScrollingTextureRotation>;
template struct TFactoryItem<TCine_Event, TCine_AlphaRotation, TCine_AlphaRotation, TCine_ScrollingTextureRotation>;
template TFactoryItem<TCine_Event, TCine_AlphaRotation, TCine_AlphaRotation, TCine_ScrollingTextureRotation>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_AlphaRotation, TCine_AlphaRotation, TCine_ScrollingTextureRotation> TCine_AlphaRotation::sm_aFactoryItemTCine_AlphaRotation;
template TCine_AlphaRotation* TCineEventPool<TCine_AlphaRotation>::Alloc();
template struct TPropertyDef<TCine_DiffuseScale, TCine_ScrollingTextureScale>;
template struct TFactoryItem<TCine_Event, TCine_DiffuseScale, TCine_DiffuseScale, TCine_ScrollingTextureScale>;
template TFactoryItem<TCine_Event, TCine_DiffuseScale, TCine_DiffuseScale, TCine_ScrollingTextureScale>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_DiffuseScale, TCine_DiffuseScale, TCine_ScrollingTextureScale> TCine_DiffuseScale::sm_aFactoryItemTCine_DiffuseScale;
template TCine_DiffuseScale* TCineEventPool<TCine_DiffuseScale>::Alloc();
template struct TPropertyDef<TCine_SpecularScale, TCine_ScrollingTextureScale>;
template struct TFactoryItem<TCine_Event, TCine_SpecularScale, TCine_SpecularScale, TCine_ScrollingTextureScale>;
template TFactoryItem<TCine_Event, TCine_SpecularScale, TCine_SpecularScale, TCine_ScrollingTextureScale>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_SpecularScale, TCine_SpecularScale, TCine_ScrollingTextureScale> TCine_SpecularScale::sm_aFactoryItemTCine_SpecularScale;
template TCine_SpecularScale* TCineEventPool<TCine_SpecularScale>::Alloc();
template struct TPropertyDef<TCine_NormalScale, TCine_ScrollingTextureScale>;
template struct TFactoryItem<TCine_Event, TCine_NormalScale, TCine_NormalScale, TCine_ScrollingTextureScale>;
template TFactoryItem<TCine_Event, TCine_NormalScale, TCine_NormalScale, TCine_ScrollingTextureScale>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_NormalScale, TCine_NormalScale, TCine_ScrollingTextureScale> TCine_NormalScale::sm_aFactoryItemTCine_NormalScale;
template TCine_NormalScale* TCineEventPool<TCine_NormalScale>::Alloc();
template struct TPropertyDef<TCine_AlphaScale, TCine_ScrollingTextureScale>;
template struct TFactoryItem<TCine_Event, TCine_AlphaScale, TCine_AlphaScale, TCine_ScrollingTextureScale>;
template TFactoryItem<TCine_Event, TCine_AlphaScale, TCine_AlphaScale, TCine_ScrollingTextureScale>::~TFactoryItem();
TFactoryItem<TCine_Event, TCine_AlphaScale, TCine_AlphaScale, TCine_ScrollingTextureScale> TCine_AlphaScale::sm_aFactoryItemTCine_AlphaScale;
template TCine_AlphaScale* TCineEventPool<TCine_AlphaScale>::Alloc();
template struct TFactoryDef<TCine_Event>;
template TFactoryDef<TCine_Event>::~TFactoryDef();
template TCoreProperty_Object* TCorePropertyHandler::Prop_AddInstPtr<IObject>(const char*, IInstancePtr<IObject>&, unsigned short);
template TCoreProperty_Object* TCorePropertyHandler::Prop_AddInstPtr<IEnabler>(const char*, IInstancePtr<IEnabler>&, unsigned short);
template TCoreProperty_Object* TCorePropertyHandler::Prop_AddInstPtrList<IObject>(const char*, TArray<IInstancePtr<IObject> >&, short, unsigned short);

void TCine_AnimationTrigger::OnPropChanged(TCinematic* pCinematic) // FUNCTION: SHH 0x1077a700
{
	UpdateAnimationArray(pCinematic);
}

void TCine_SequenceSwitch::OnPropChanged(TCinematic* pCinematic) // FUNCTION: SHH 0x1077c9f0
{
	UpdateSequenceArray(pCinematic);
}

// FUNCTION: SHH 0x1079eee0 ?Serialize@TCine_ScrollingTextureScale@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079ef00 ?Serialize@TCine_Fade@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079ef50 ?Serialize@TCine_LookAt@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079ef90 ?Serialize@TCine_Event@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079efb0 ?Serialize@TCine_ScrollingTexturePosition@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079efc0 ?Serialize@TCine_SequenceSwitch@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079f000 ?Serialize@TCine_FOV@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079f0d0 ?Serialize@TCine_LocalRotation@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079f170 ?Serialize@TCine_ScrollingTextureRotation@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079f1a0 ?Serialize@TCine_Dialog@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079f200 ?Serialize@TCine_Interp@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079f260 ?Serialize@TCine_Alpha@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079f2d0 ?Serialize@TCine_AnimationTrigger@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079f300 ?Serialize@TCine_Rotation@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079f330 ?Serialize@TCine_Position@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079f350 ?Serialize@TCine_FacialTrigger@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079f360 ?Serialize@TCine_Trigger@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079f380 ?Serialize@TCine_TimeScale@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079f3d0 ?Serialize@TCine_Scale@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079f440 ?Serialize@TCine_Ghost@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079f470 ?Serialize@TCine_FacialTriggerExt@@WBE@AEXAAUTArchive@@@Z
// FUNCTION: SHH 0x1079f500 ?Serialize@TCine_SequenceTrigger@@WBE@AEXAAUTArchive@@@Z

void TCine_LookAt::Prop_Serialize() // FUNCTION: SHH 0x10778790
{
	TCine_Interp::Prop_Serialize();
	Prop_AddInstPtr("Look At Object", m_pLookAtObject, 0)->SetHelpText("Pick the object to look at until the next orientation event");
}

void TCine_ScrollingTexturePosition::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x1077cb30
{
	if (aArchive.version < 0xb001e)
		TCine_Event::Serialize(aArchive);
	else
		TCine_Interp::Serialize(aArchive);

	aArchive << m_Position;
}

TString TCine_ScrollingTexturePosition::GetValue() // FUNCTION: SHH 0x1077cba0
{
	return TString("(%0.2f, %0.2f)", m_Position.x, m_Position.y);
}

void TCine_ScrollingTextureRotation::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x1077cc80
{
	if (aArchive.version < 0xb001e)
		TCine_Event::Serialize(aArchive);
	else
		TCine_Interp::Serialize(aArchive);

	aArchive << m_Angle;
}

TString TCine_ScrollingTextureRotation::GetValue() // FUNCTION: SHH 0x1077ccd0
{
	return TString("%0.2f", m_Angle);
}

void TCine_ScrollingTextureScale::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x1077cd70
{
	if (aArchive.version < 0xb001e)
		TCine_Event::Serialize(aArchive);
	else
		TCine_Interp::Serialize(aArchive);

	aArchive << m_Scale;
}

TString TCine_ScrollingTextureScale::GetValue() // FUNCTION: SHH 0x1077cde0
{
	return TString("(%0.2f, %0.2f)", m_Scale.x, m_Scale.y);
}

void TCine_ScrollingTextureRotation::Prop_Serialize() // FUNCTION: SHH 0x1077cd20
{
	TCine_Interp::Prop_Serialize();
	Prop_AddFlt("Angle", m_Angle, 0, -1.0e38f, 1.0e38f);
}

void TCine_SequenceTrigger::Prop_Serialize() // FUNCTION: SHH 0x107798f0
{
	TCine_Event::Prop_Serialize();
	Prop_AddInstPtr("Object", m_pTriggerObject, 0)->SetHelpText("Pick the objects whose sequence will be triggered.");
	Prop_AddStr("Sequence Name", m_strSequenceName, 0);
	Prop_AddBool("Relative", m_bRelative, 0);
}

bool TCine_Ghost::DoEvent(IObject* pObject, float fBeginTime, float fEndTime) // FUNCTION: SHH 0x1077c370
{
	if (IStandard->base.pIF->pStaticParams && pObject)
	{
		if (m_bUnghost)
		{
			pObject->UnGhost();
		}
		else
		{
			pObject->Ghost();
		}
	}
	return false;
}

bool TCine_SequenceSwitch::DoEvent(IObject* pOwner, float fBeginTime, float fEndTime) // FUNCTION: SHH 0x1077c7e0
{
	bool bResult = false;
	if (IStandard->base.pIF->pStaticParams)
	{
		bool bSwitch = false;
		if (TGO::Rand(1.0f) < m_fProbability || (m_pEnabler && m_pEnabler->EnabledState()))
		{
			bSwitch = true;
		}
		if (bSwitch)
		{
			IObject::GlobalSendTrigger(pOwner, false, pOwner, true, &m_strSequence, false);
		}
	}
	return bResult;
}

void TCine_ScrollingTexturePosition::Prop_Serialize() // FUNCTION: SHH 0x1077cc00
{
	TCine_Interp::Prop_Serialize();
	Prop_AddFlt("X", m_Position.x, 0, -64000.0f, 64000.0f);
	Prop_AddFlt("Y", m_Position.y, 0, -64000.0f, 64000.0f);
}

void TCine_ScrollingTextureScale::Prop_Serialize() // FUNCTION: SHH 0x1077ce40
{
	TCine_Interp::Prop_Serialize();
	Prop_AddFlt("X", m_Scale.x, 0, -64000.0f, 64000.0f);
	Prop_AddFlt("Y", m_Scale.y, 0, -64000.0f, 64000.0f);
}



void TCine_Rotation::Prop_Serialize() // FUNCTION: SHH 0x10778060
{
	const char* modes[] = { "Free", "Relative", "Locked", 0 };
	TCine_Interp::Prop_Serialize();
	Prop_AddFlt("Pitch", m_vRotation.x, 0, -36000.0f, 36000.0f);
	Prop_AddFlt("Yaw", m_vRotation.y, 0, -36000.0f, 36000.0f);
	Prop_AddFlt("Roll", m_vRotation.z, 0, -36000.0f, 36000.0f);
	Prop_AddDrp("Update Mode", m_nUpdateMode, 0, modes, CINE_UPDATEMODE_COUNT);
}

void TCine_LocalRotation::Prop_Serialize() // FUNCTION: SHH 0x107782f0
{
	TCine_Interp::Prop_Serialize();
	Prop_AddFlt("Pitch", m_vRotation.x, 0, -36000.0f, 36000.0f);
	Prop_AddFlt("Yaw", m_vRotation.y, 0, -36000.0f, 36000.0f);
	Prop_AddFlt("Roll", m_vRotation.z, 0, -36000.0f, 36000.0f);
}

void TCine_Scale::Prop_Serialize() // FUNCTION: SHH 0x107789b0
{
	TCine_Interp::Prop_Serialize();
	Prop_AddFlt("Width", m_vScale.x, 0, 0.0f, 100.0f);
	Prop_AddFlt("Height", m_vScale.y, 0, 0.0f, 100.0f);
	Prop_AddFlt("Depth", m_vScale.z, 0, 0.0f, 100.0f);
}

TString TCine_SequenceSwitch::GetValue() // FUNCTION: SHH 0x1077c700
{
	TString strEnabler;
	if (m_pEnabler)
		strEnabler.Set(" [%d]", m_pEnabler->GetID());

	return TString("%s%s %.2f", *m_strSequence, *strEnabler, m_fProbability);
}


bool TCine_SequenceSwitch::IsEventDataEqual(TCine_Event* pEvent) // FUNCTION: SHH 0x1077c890
{
	TCine_SequenceSwitch* pSwitch = rtti_cast<TCine_SequenceSwitch>(pEvent);
	return pSwitch && StrCmp(*m_strSequence, *pSwitch->m_strSequence) == 0 && m_pEnabler == pSwitch->m_pEnabler && m_fProbability == pSwitch->m_fProbability;
}


void TCine_SequenceSwitch::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x1077c400
{
	TCine_Event::Serialize(aArchive);
	aArchive << m_strSequence;
	aArchive << m_fProbability;
	aArchive << m_bResetSplineTime;
	if (aArchive.IsReading())
	{
		int nID;
		aArchive << nID;
		m_pEnabler = reinterpret_cast<IEnabler*>(nID);
		m_bObjectPointerContainsID = true;
	}
	else
	{
		int nID = m_pEnabler ? m_pEnabler->GetID() : -1;
		aArchive << nID;
	}
}


void TCine_Position::Prop_Serialize() // FUNCTION: SHH 0x10777d70
{
	const char* modes[] = { "Free", "Relative", "Locked", 0 };
	TCine_Interp::Prop_Serialize();
	Prop_AddFlt("X", m_vPosition.x, 0, -64000.0f, 64000.0f);
	Prop_AddFlt("Y", m_vPosition.y, 0, -64000.0f, 64000.0f);
	Prop_AddFlt("Z", m_vPosition.z, 0, -64000.0f, 64000.0f);
	Prop_AddFlt("Spline Interpolation", m_fContinuity, 0, 0.0f, 1.0f)
		->SetHelpText("0.0 means linear interpolation into and out of the event. 1.0 means completely smooth curver into and out of the event");
	Prop_AddDrp("Update Mode", m_nUpdateMode, 0, modes, CINE_UPDATEMODE_COUNT);
}

void TCine_Trigger::Prop_Serialize() // FUNCTION: SHH 0x10779350
{
	TCine_Event::Prop_Serialize();
	Prop_AddInstPtrList("Objects", m_dTriggerObjects, 16, 0)->SetHelpText("Pick the objects to trigger.");
	Prop_AddBool("Untrigger", m_bUntrigger, 0)->SetHelpText("True mean it will untrigger.  False means it will trigger.");
	Prop_AddBool("Don't Trigger When Skipping", m_bDontTriggerWhenSkipping, 0);
	Prop_AddBool("Untrigger At End Of Cutscene", m_bUntriggerAtEndOfCutscene, 0);
}

void TCine_Dialog::Prop_Serialize() // FUNCTION: SHH 0x1077c1b0
{
	TCine_Event::Prop_Serialize();
	Prop_AddStr("Type", m_strType, 0);
	Prop_AddStr("Speaker Tag", m_strSpeakerTag, 0);
	Prop_AddStr("Listener Tag", m_strListenerTag, 0);
	Prop_AddStr("Line Tag", m_strLineTag, 0);
	Prop_AddBool("Freeze Cinematic", m_bFreezeCinematic, 0);
	Prop_AddBool("Use Dialog Engine Camera", m_bUseDialogueEngineCamera, 0);
}

void TCine_SequenceSwitch::Prop_Serialize() // FUNCTION: SHH 0x1077c940
{
	TCine_Event::Prop_Serialize();
	UpdateSequenceArray(0);
	Prop_AddDataDrpStr("Sequence", m_strSequence, 0, m_aSequenceArray);
	Prop_AddFlt("Probability", m_fProbability, 0, 0.0f, 1.0f);
	Prop_AddBool("Reset Spline Time", m_bResetSplineTime, 0);
	Prop_AddInstPtr("Enabler", m_pEnabler, 0);
}

void TCine_SequenceSwitch::UpdateSequenceArray(TCinematic* pCinematic) // FUNCTION: SHH 0x1077ca10
{
	struct TInline
	{
		static int StringCompare(const TString* pLeft, const TString* pRight) // FUNCTION: SHH 0x1077cb00
		{
			return StrICmp(**pLeft, **pRight);
		}
	};

	m_aSequenceArray.Clear();
	if (pCinematic)
	{
		TCinematicList& aList = pCinematic->GetOwner()->m_pCinematics->GetCinematicList();
		for (int i = 0, nCount = aList.Length(); i < nCount; ++i)
		{
			TString strSequenceName(aList[i]->GetName());
			m_aSequenceArray.Add(strSequenceName);
		}
		m_aSequenceArray.Sort(TInline::StringCompare);
	}
}

// FUNCTION: SHH 0x107922b0 ??_ETCorePropertyHandler@@UAEPAXI@Z
// FUNCTION: SHH 0x10792480 ??0TCorePropertyHandler@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1079d480 ?OnMapUnload@?$THash@PAUTCine_Event@@@@QAEXXZ
// FUNCTION: SHH 0x1079f0a0 ??_ETCorePropertyHandler@@W3AEPAXI@Z
