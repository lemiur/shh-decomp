#include "TCinematics.h"
#include "TCinematic.h"
#include "IObject.h"
#include "StdDynArray.hpp"
#include "TCine_Events.h"
#include "TPropertyDef.h"
#include "StdMathHomogeneousMatrix.h"
#include "TKeyframe.h"
#include "../SequenceUsageTracker.h"










TCinematics::~TCinematics() // FUNCTION: SHH 0x107b0ed0
{
	ClearAndDelete(m_aCinematicList);
}

void TCinematics::Init(IObject* pObject) // FUNCTION: SHH 0x107b0f50
{
	if (m_aCineEventData.m_pObject != pObject)
	{
		m_aCineEventData.m_pObject = pObject;
		Mtx_SetInitial(pObject->Mtx_GetWorld());
	}
}





void TCinematics::InitInLevel() // FUNCTION: SHH 0x107b0f90 // The revised index and bound need comparison in the original unit.
{
	for (int i = 0, nCinematics = m_aCinematicList.Length(); i < nCinematics; ++i)
	{
		m_aCinematicList[i]->InitInLevel();
	}

	TCine_Event::ReleaseEventMap();
}


void TCinematics::SetInitialParentPosition(const TVector& vPosition) // FUNCTION: SHH 0x107b1000 // The original-unit byte and referent check is pending.
{
	m_aCineEventData.m_fLastParentTime = -FLT_MAX;
	m_aCineEventData.m_tmLastParent.Identity();
}

void TCinematics::GatherSequences(TSequenceUsageTracker* pSequences) // FUNCTION: SHH 0x107b1030
{
	TCinematicList& list = GetCinematicList();
	for (int i = 0; i < list.Length(); ++i)
	{
		TCinematic* pCinematic = list[i];

		for (TCinematic::iterator i = pCinematic->begin(); i != pCinematic->end(); ++i)
		{
			for (int j = 0; j < i.Length(); ++j)
			{
				TCine_AnimationTrigger* pTrig = rtti_cast<TCine_AnimationTrigger>(i[j]);
				if (pTrig)
				{
					TString str = pTrig->m_strAnimationName;
					int idx = str.InStr(" ");
					if (idx != -1)
						str.SetLength(idx);

					pSequences->Mesh_InsertSequence(*str);
				}
			}
		}
	}
}
void TCinematics::SetCurrentCinematic(int nIndex) // FUNCTION: SHH 0x107b1260
{
	m_nCurrentCinematic = nIndex;
}

TCinematicList& TCinematics::GetCinematicList() // FUNCTION: SHH 0x107b1280
{
	return m_aCinematicList;
}

bool TCinematics::IsLocalIdentity() const // FUNCTION: SHH 0x107b12a0
{
	return GetCurrentCinematic()->IsLocalIdentity();
}

void TCinematics::Mtx_SetInitial(const TMatrix4& tmInitial) // FUNCTION: SHH 0x107b12d0
{
	m_aCineEventData.m_tmInitial = tmInitial;
	m_aCineEventData.m_tmInitial.Normalize();
}

const TMatrix4& TCinematics::Mtx_GetInitial() const // FUNCTION: SHH 0x107b1300
{
	return m_aCineEventData.m_tmInitial;
}

TMatrix4 TCinematics::Mtx_GetLocal(float fTime) // FUNCTION: SHH 0x107b1320
{
	return GetCurrentCinematic()->Mtx_GetLocal(fTime);
}

TMatrix4 TCinematics::Mtx_GetKeyframeRelative(float fTime) // FUNCTION: SHH 0x107b1360
{
	return GetCurrentCinematic()->Mtx_GetKeyframeRelative(fTime);
}

void TCinematics::Mtx_GetPosition(float Time, TVector& Position) // FUNCTION: SHH 0x107b13a0
{
	if (IsCurrentCinematicValid())
	{
		const TMatrix4& tmInitial = Mtx_GetInitial();
		Mtx_GetRelativePosition(Time, Position);
		Position += tmInitial.rl;
	}
}



void TCinematics::Mtx_GetRelativePosition(float Time, TVector& Position) // FUNCTION: SHH 0x107b13f0 // Verify the life of the first cinematic pointer and the returned vector temporary.
{
	if (IsCurrentCinematicValid())
	{
		TCinematic* pCinematic = GetCurrentCinematic(); // NOTE: The original fetches the pointer again for the virtual call.

		Position = GetCurrentCinematic()->GetPosition(Time);
	}
}



int TCinematics::NewCinematic(const char* pszName) // FUNCTION: SHH 0x107b1470
{
	TCinematic* pCinematic = new TCinematic;

	pCinematic->m_pCineEventData = &m_aCineEventData;
	pCinematic->m_strName = pszName;

	TCine_Position aCinePosition;

	aCinePosition.m_fTime = 0.0f;
	aCinePosition.m_vPosition.Set(0.0f, 0.0f, 0.0f);
	pCinematic->AddEvent(aCinePosition.Duplicate(), true, false);

	TCine_Rotation aCineRotation;

	aCineRotation.m_fTime = 0.0f;
	aCineRotation.m_vRotation.Set(0.0f, 0.0f, 0.0f);
	pCinematic->AddEvent(aCineRotation.Duplicate(), true, false);

	TCine_LocalRotation aCineLocalRotation;

	aCineLocalRotation.m_fTime = 0.0f;
	aCineLocalRotation.m_vRotation.Set(0.0f, 0.0f, 0.0f);
	pCinematic->AddEvent(aCineLocalRotation.Duplicate(), true, false);

	pCinematic->UpdateLargestSingleEventCount();

	return m_aCinematicList.Add(pCinematic);
}


int TCinematics::NewCinematic(TKeyframe* pKeyframe) // FUNCTION: SHH 0x107b1750
{
	int nReturn = NewCinematic(*pKeyframe->m_strName);
	TCinematic* pCinematic = GetCinematic(nReturn);

	pCinematic->m_pCineEventData = &m_aCineEventData;
	pCinematic->SetPivot(pKeyframe->m_vPivot);

	if (int iTotal = pKeyframe->GetKeyframeCount())
	{
		for (int ii = 0; ii < iTotal; ++ii)
		{
			TKeyData* pKeyData = pKeyframe->GetRefKeyframeData(ii);
			TCine_Position aCinePosition;

			aCinePosition.m_fTime = pKeyData->m_fTime;
			aCinePosition.m_vPosition = pKeyData->m_vPosition;
			pCinematic->AddEvent(aCinePosition.Duplicate(), true, false);

			TCine_Rotation aCineRotation;

			aCineRotation.m_fTime = pKeyData->m_fTime;
			aCineRotation.m_vRotation = pKeyData->m_vAngle;
			pCinematic->AddEvent(aCineRotation.Duplicate(), true, false);

			TCine_LocalRotation aCineLocalRotation;

			aCineLocalRotation.m_fTime = pKeyData->m_fTime;
			aCineLocalRotation.m_vRotation = pKeyData->m_vAngle;
			pCinematic->AddEvent(aCineLocalRotation.Duplicate(), true, false);
		}
	}
	else
	{
		TCine_Position aCinePosition;

		aCinePosition.m_fTime = 0.0f;
		aCinePosition.m_vPosition.Set(0.0f, 0.0f, 0.0f);
		pCinematic->AddEvent(aCinePosition.Duplicate(), true, false);

		TCine_Rotation aCineRotation;

		aCineRotation.m_fTime = 0.0f;
		aCineRotation.m_vRotation.Set(0.0f, 0.0f, 0.0f);
		pCinematic->AddEvent(aCineRotation.Duplicate(), true, false);

		TCine_LocalRotation aCineLocalRotation;

		aCineLocalRotation.m_fTime = 0.0f;
		aCineLocalRotation.m_vRotation.Set(0.0f, 0.0f, 0.0f);
		pCinematic->AddEvent(aCineLocalRotation.Duplicate(), true, false);
	}

	pCinematic->EnableLooping(pKeyframe->m_bLoop);
	pCinematic->UpdateLargestSingleEventCount();

	return nReturn;
}


void TCinematics::NewIDs() // FUNCTION: SHH 0x107b1c00
{
	TCinematicList& aCinematicList = GetCinematicList();

	for (int ii = 0, iTotal = aCinematicList.Length(); ii < iTotal; ++ii)
	{
		TCinematic* pCinematic = aCinematicList[ii];
		if (pCinematic)
		{
			for (TCinematic::iterator iEventPtrList = pCinematic->begin(); iEventPtrList != pCinematic->end(); ++iEventPtrList)
			{
				for (int jj = 0, nCount = iEventPtrList.Length(); jj < nCount; ++jj)
				{
					iEventPtrList[jj]->NewID();
				}
			}
		}
	}
}
IObject* TCinematics::GetOwner() // FUNCTION: SHH 0x107b1d90
{
	return m_aCineEventData.m_pObject;
}

bool TCinematics::IsCurrentCinematicValid() const // FUNCTION: SHH 0x107b1db0
{
	return IsCinematicValid(m_nCurrentCinematic);
}

TCinematic* TCinematics::GetCurrentCinematic() // FUNCTION: SHH 0x107b1dd0
{
	return m_aCinematicList[m_nCurrentCinematic];
}

const TCinematic* TCinematics::GetCurrentCinematic() const // FUNCTION: SHH 0x107b1e00
{
	return m_aCinematicList[m_nCurrentCinematic];
}

int TCinematics::GetCurrentCinematicIndex() const // FUNCTION: SHH 0x107b1e30
{
	return m_nCurrentCinematic;
}

bool TCinematics::IsCinematicValid(int nIndex) const // FUNCTION: SHH 0x107b1e50
{
	return nIndex >= 0 && nIndex < m_aCinematicList.Length();
}

TCinematic* TCinematics::GetCinematic(int nIndex) // FUNCTION: SHH 0x107b1e90
{
	return m_aCinematicList[nIndex];
}

int TCinematics::Find(const char* pszItem) // FUNCTION: SHH 0x107b1ec0
{
	int nIndex = -1;
	const char* pszName = pszItem;
	if (!StrLen(pszItem))
	{
		if (m_aCinematicList.Length() == 1)
			nIndex = 0;
		else
			pszName = "Default";
	}

	if (nIndex == -1)
	{
		for (int i = 0, count = m_aCinematicList.Length(); i < count; ++i)
		{
			if (m_aCinematicList[i]->m_strName == pszName)
			{
				nIndex = i;
				break;
			}
		}
	}

	return nIndex;
}






TVector TCinematics::GetPivot() // FUNCTION: SHH 0x107b1f80
{
	return GetCurrentCinematic()->GetPivot();
}

void TCinematics::Transform(TMatrix4x4& tm) // FUNCTION: SHH 0x107b1fc0
{
	TCinematicList& aCinematicList = GetCinematicList();
	TMatrix4x4 tmNorm(tm);

	tmNorm.rx.Normalize();
	tmNorm.ry.Normalize();
	tmNorm.rz.Normalize();
	tmNorm.rl.Set(0.0f, 0.0f, 0.0f, 1.0f);

	for (int ii = 0, iTotal = aCinematicList.Length(); ii < iTotal; ++ii)
	{
		TCinematic* pCinematic = aCinematicList.At(ii);
		if (pCinematic)
		{
			pCinematic->Transform(tmNorm);
		}
	}
}
void TCinematics::EnableLooping(bool bEnable) // FUNCTION: SHH 0x107b2120
{
	GetCurrentCinematic()->EnableLooping(bEnable);
}

bool TCinematics::IsLooping() // FUNCTION: SHH 0x107b2150
{
	return GetCurrentCinematic()->IsLooping();
}

bool TCinematics::IsTransformationApplicable() // FUNCTION: SHH 0x107b2180
{
	return GetCurrentCinematic()->IsTransformationApplicable();
}

void TCinematics::SetTimeScale(float fTimeScale) // FUNCTION: SHH 0x107b21b0
{
	m_aCineEventData.m_fTimeScale = fTimeScale;
}

float TCinematics::GetTimeScale() const // FUNCTION: SHH 0x107b21d0
{
	return m_aCineEventData.m_fTimeScale;
}

bool TCinematics::Elapse(float fTime) // FUNCTION: SHH 0x107b21f0
{
	return GetCurrentCinematic()->Elapse(fTime * m_aCineEventData.m_fTimeScale);
}

void TCinematics::PausedTick() // FUNCTION: SHH 0x107b2240
{
	GetCurrentCinematic()->PausedTick();
}

bool TCinematics::SetTime(float fTime) // FUNCTION: SHH 0x107b2270
{
	return GetCurrentCinematic()->SetTime(fTime);
}

float TCinematics::GetTime() const // FUNCTION: SHH 0x107b22b0
{
	return m_aCineEventData.m_fTime;
}

bool TCinematics::IsDone() // FUNCTION: SHH 0x107b22d0
{
	bool bDone = false;

	if (IsCurrentCinematicValid())
	{
		TCinematic* pCinematic = GetCurrentCinematic();

		if (!pCinematic->IsLooping())
		{
			if (GetTimeScale() > 0.0f)
			{
				if (GetTime() > pCinematic->GetLastEventTime())
				{
					bDone = true;
				}
			}
			else
			{
				if (GetTime() < pCinematic->GetFirstEventTime())
				{
					bDone = true;
				}
			}
		}
	}

	return bDone;
}

int TCinematics::GetSingleEventCount() // FUNCTION: SHH 0x107b2370
{
	return GetCurrentCinematic()->GetSingleEventCount();
}

TAnimPreviewData& TCinematics::GetAnimPreviewData() // FUNCTION: SHH 0x107b23a0
{
	return m_aAnimPreviewData;
}

void TCinematics::GetEvents(float fTimeBegin, float fTimeEnd, TArray<TCine_Event*>& aEventPtrList, int nType) // FUNCTION: SHH 0x107b23c0
{
	aEventPtrList.Clear();

	if (IsCurrentCinematicValid())
	{
		TCinematic* pCinematic = GetCurrentCinematic();

		for (TCinematic::iterator iEventPtrList = pCinematic->begin(); iEventPtrList != pCinematic->end(); ++iEventPtrList)
		{
			if (nType == 0 || nType == (*iEventPtrList.Begin())->GetEventType())
			{
				if (iEventPtrList.fTime >= fTimeBegin)
				{
					if (iEventPtrList.fTime <= fTimeEnd)
					{
						aEventPtrList.Add(iEventPtrList);
					}
					else
					{
						break;
					}
				}
			}
		}
	}
}
void TCinematics::Dump() // FUNCTION: SHH 0x107b2550
{
	Log(TString("*** Cinematics for '%s' ***", m_aCineEventData.m_pObject->m_instanceName.ToCharPtr()));

	for (int iCinematic = 0; iCinematic < m_aCinematicList.Length(); ++iCinematic)
	{
		TCinematic* pCinematic = m_aCinematicList[iCinematic];

		Log(TString("%s, %d lists, %d events total", *pCinematic->m_strName, pCinematic->m_aCineListList.Length(), pCinematic->m_nSingleEventCount));

		for (int iList = 0; iList < pCinematic->m_aCineListList.Length(); ++iList)
		{
			TCineList* pList = pCinematic->m_aCineListList[iList];

			Log(TString("\t%s list:", pList->GetName()));

			for (TCineList::TEventIterator iEvent = pList->Begin(); iEvent != pList->End(); ++iEvent)
			{
				TCine_Event* pEvent = *iEvent;
				Log(TString("\t\t%d:  %.2f %s : %s", pEvent->GetID(), pEvent->m_fTime, pEvent->GetDescription().GetBufPtr(), pEvent->GetValue().GetBufPtr()));
			}
		}
	}
}
void TCinematics::UpdateRefLinks(THash<unsigned char*>& aRefLinkHash, unsigned int nRefType) // FUNCTION: SHH 0x107b29b0
{
	for (int i = 0, nCount = m_aCinematicList.Length(); i < nCount; ++i)
	{
		m_aCinematicList[i]->UpdateRefLinks(aRefLinkHash, nRefType);
	}
}

bool TCinematics::IsRef(unsigned char* nRef, unsigned int nRefType) // FUNCTION: SHH 0x107b2a20
{
	bool bIsRef = false;
	for (int i = 0, nCount = m_aCinematicList.Length(); i < nCount; ++i)
	{
		if (m_aCinematicList[i]->IsRef(nRef, nRefType))
		{
			bIsRef = true;
			break;
		}
	}
	return bIsRef;
}



void TCinematics::UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType) // FUNCTION: SHH 0x107b2aa0
{
	for (int i = 0, nCount = m_aCinematicList.Length(); i < nCount; ++i)
	{
		m_aCinematicList[i]->UpdateRef(nRefOld, nRefNew, nRefType);
	}
}

void TCinematics::AccumulateRef(TArray<unsigned char*>& aRefArray, unsigned int nRefType) // FUNCTION: SHH 0x107b2b10
{
	for (int i = 0, nCount = m_aCinematicList.Length(); i < nCount; ++i)
	{
		m_aCinematicList[i]->AccumulateRef(aRefArray, nRefType);
	}
}

// FUNCTION: SHH 0x107b3f00 ??$?6PAUTCinematic@@@@YAAAUTArchive@@AAU0@AAU?$TArray@PAUTCinematic@@@@@Z
void TCinematics::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x107b2b80
{
	if (aArchive.IsReading())
	{
		ClearAndDelete(m_aCinematicList);
	}

	aArchive << m_aCinematicList;

	if (aArchive.IsReading())
	{
		for (int i = 0, nCount = m_aCinematicList.Length(); i < nCount; ++i)
		{
			m_aCinematicList[i]->m_pCineEventData = &m_aCineEventData;
			m_aCinematicList[i]->OnPropChanged();
		}
	}
}


TArchive& operator<<(TArchive& aArchive, TCinematics*& pCinematics) // FUNCTION: SHH 0x107b2c60
{
	bool bValid = pCinematics;

	if (aArchive.IsReading())
	{
		delete pCinematics;
		pCinematics = 0;
	}

	aArchive << bValid;

	if (bValid)
	{
		if (aArchive.IsReading() && !pCinematics)
			pCinematics = new TCinematics;

		pCinematics->Serialize(aArchive);
	}

	return aArchive;
}









bool TCinematics::SerializeSaveGame(TArchive& aArchive) // FUNCTION: SHH 0x107b2da0
{
	bool bTag = aArchive.Tag("TCinematics");
	ASSERTMSG(bTag, "Tag error with TCinematics when serializing save game");
	if (!bTag)
		return false;

	aArchive << m_cinematicSpeed;
	aArchive << m_bPositionLocked;
	aArchive << m_bOrientationLocked;
	aArchive << m_nCurrentCinematic;
	aArchive << m_aCineEventData.m_fLastParentTime;
	aArchive << m_aCineEventData.m_fTime;
	aArchive << m_aCineEventData.m_fTimeScale;
	m_aCineEventData.m_tmInitial.Serialize(aArchive);

	// Keep the reserved vector field in the original save-game layout.
	TVector dummy(0.0f, 0.0f, 0.0f);
	aArchive << dummy;

	int id = m_aCineEventData.m_pObject->GetID();
	aArchive << id;
	return true;
}





bool TCinematics::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x107b2f90
{
	aArchive << m_cinematicSpeed;
	aArchive << m_bPositionLocked;
	aArchive << m_bOrientationLocked;
	aArchive << m_nCurrentCinematic;

	aArchive << m_aCineEventData.m_fLastParentTime;
	aArchive << m_aCineEventData.m_fTime;
	aArchive << m_aCineEventData.m_fTimeScale;
	m_aCineEventData.m_tmInitial.Serialize(aArchive);

	int id = m_aCineEventData.m_pObject->GetID();
	aArchive << id;

	// The original queries archive direction without fixing up the saved object ID.
	if (aArchive.IsReading())
	{
	}




	return !aArchive.errorMessage;
}

// FUNCTION: SHH 0x107b3ce0 ?Add@?$TArray@PAUTCinematic@@@@QAEHABQAUTCinematic@@@Z
// FUNCTION: SHH 0x107b4020 ?Clear@?$TArray@PAUTCinematic@@@@QAEXXZ
// FUNCTION: SHH 0x107b40a0 ?SetLength@?$TArray@PAUTCinematic@@@@QAEXHABQAUTCinematic@@@Z
// FUNCTION: SHH 0x107b41a0 ?At@?$TArray@PAUTCinematic@@@@QBEABQAUTCinematic@@H@Z
// FUNCTION: SHH 0x107b4290 ?Erase@?$TArray@PAUTCinematic@@@@QAEXPAPAUTCinematic@@0@Z
// FUNCTION: SHH 0x107b4370 ?Expand@?$TArray@PAUTCinematic@@@@AAEXH@Z
// FUNCTION: SHH 0x107b4410 ?MoveToNewBuffer@?$TArray@PAUTCinematic@@@@AAEXXZ
// FUNCTION: SHH 0x107b4580 ?SetAllocLength@?$TArray@PAUTCinematic@@@@QAEXH@Z
// FUNCTION: SHH 0x107b4730 ?Allocate@?$TArray@PAUTCinematic@@@@CAPAPAUTCinematic@@H@Z

template int TArray<TCinematic*>::Add(TCinematic* const&);
template void TArray<TCinematic*>::Clear();
template void TArray<TCinematic*>::SetLength(int, TCinematic* const&);
template TCinematic* const& TArray<TCinematic*>::At(int)const ;
template void TArray<TCinematic*>::Erase(TCinematic**, TCinematic**);
template void TArray<TCinematic*>::Expand(int);
template void TArray<TCinematic*>::MoveToNewBuffer();
template void TArray<TCinematic*>::SetAllocLength(int);
template TCinematic** TArray<TCinematic*>::Allocate(int);

// FUNCTION: SHH 0x107b3900 ??1TCine_Position@@UAE@XZ
// FUNCTION: SHH 0x107b3920 ??1TCine_Rotation@@UAE@XZ
// FUNCTION: SHH 0x107b39b0 ??1TCine_LocalRotation@@UAE@XZ
// FUNCTION: SHH 0x107b3bc0 ??1?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@UAE@XZ
template TPropertyDef<TCine_Rotation, TCine_Orientation>::~TPropertyDef();
// FUNCTION: SHH 0x107b3c50 ??1?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@UAE@XZ
template TPropertyDef<TCine_LocalRotation, TCine_Orientation>::~TPropertyDef();

// FUNCTION: SHH 0x107b3e40 ??$ClearAndDelete@UTCinematicList@@@@YAXAAUTCinematicList@@@Z
template void ClearAndDelete<TCinematicList>(TCinematicList&);

// FUNCTION: SHH 0x107b44c0 ??$WriteArrayHeader@PAUTCinematic@@@detail@@YAXAAUTArchive@@ABU?$TArray@PAUTCinematic@@@@@Z
template void detail::WriteArrayHeader<TCinematic*>(TArchive&, const TArray<TCinematic*>&);
