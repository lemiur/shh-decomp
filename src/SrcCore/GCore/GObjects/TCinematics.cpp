#include "TCinematics.h"
#include "TCinematic.h"
#include "IObject.h"
#include "StdDynArray.hpp"
#include "TCine_Events.h"
#include "TPropertyDef.h"
#include "StdMathHomogeneousMatrix.h"
#include "TKeyframe.h"
#include "../SequenceUsageTracker.h"









// Deletes all of the object's cinematics.
TCinematics::~TCinematics() // FUNCTION: SHH 0x107b0ed0
{
	ClearAndDelete(m_aCinematicList);
}
// Sets the owning object and takes its world matrix as the start. Does nothing if the owner is the same.
void TCinematics::Init(IObject* pObject) // FUNCTION: SHH 0x107b0f50
{
	if (m_aCineEventData.m_pObject != pObject)
	{
		m_aCineEventData.m_pObject = pObject;
		Mtx_SetInitial(pObject->Mtx_GetWorld());
	}
}



// Lets each cinematic drop a position path that would not move the object, then clears the table that finds
// cinematic events by ID. That table is shared by the cinematics of all objects.
void TCinematics::InitInLevel() // FUNCTION: SHH 0x107b0f90 // The revised index and bound need comparison in the original unit.
{
	for (int i = 0, nCinematics = m_aCinematicList.Length(); i < nCinematics; ++i)
	{
		m_aCinematicList[i]->InitInLevel();
	}

	TCine_Event::ReleaseEventMap();
}

// Forgets the cached parent matrix, so that it is worked out again. The given position is not used.
void TCinematics::SetInitialParentPosition(const TVector& vPosition) // FUNCTION: SHH 0x107b1000 // The original-unit byte and referent check is pending.
{
	m_aCineEventData.m_fLastParentTime = -FLT_MAX;
	m_aCineEventData.m_tmLastParent.Identity();
}
// Reports the animations that the cinematics trigger. Each name is cut off at its first space.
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
// Returns the object's list of cinematics, which stays owned by this class.
TCinematicList& TCinematics::GetCinematicList() // FUNCTION: SHH 0x107b1280
{
	return m_aCinematicList;
}
// Returns whether the current cinematic is known to leave the object's scale at 1.
bool TCinematics::IsLocalIdentity() const // FUNCTION: SHH 0x107b12a0
{
	return GetCurrentCinematic()->IsLocalIdentity();
}
// Sets the world matrix that the cinematics move the object from. Scale and skew are removed.
void TCinematics::Mtx_SetInitial(const TMatrix4& tmInitial) // FUNCTION: SHH 0x107b12d0
{
	m_aCineEventData.m_tmInitial = tmInitial;
	m_aCineEventData.m_tmInitial.Normalize();
}
// Returns the world matrix that the cinematics move the object from.
const TMatrix4& TCinematics::Mtx_GetInitial() const // FUNCTION: SHH 0x107b1300
{
	return m_aCineEventData.m_tmInitial;
}
// Returns the scale that the current cinematic gives the object at a time, as a matrix.
TMatrix4 TCinematics::Mtx_GetLocal(float fTime) // FUNCTION: SHH 0x107b1320
{
	return GetCurrentCinematic()->Mtx_GetLocal(fTime);
}
// Returns the current cinematic's motion since its start at a time, including the parent's motion.
TMatrix4 TCinematics::Mtx_GetKeyframeRelative(float fTime) // FUNCTION: SHH 0x107b1360
{
	return GetCurrentCinematic()->Mtx_GetKeyframeRelative(fTime);
}
// Gives the start position plus the path offset at a time. Position is unchanged without a valid cinematic.
void TCinematics::Mtx_GetPosition(float Time, TVector& Position) // FUNCTION: SHH 0x107b13a0
{
	if (IsCurrentCinematicValid())
	{
		const TMatrix4& tmInitial = Mtx_GetInitial();
		Mtx_GetRelativePosition(Time, Position);
		Position += tmInitial.rl;
	}
}

// Gives the current cinematic's offset from the start position at a time. Leaves Position unchanged if the
// current index is not valid.
void TCinematics::Mtx_GetRelativePosition(float Time, TVector& Position) // FUNCTION: SHH 0x107b13f0 // Verify the life of the first cinematic pointer and the returned vector temporary.
{
	if (IsCurrentCinematicValid())
	{
		TCinematic* pCinematic = GetCurrentCinematic(); // NOTE: The original fetches the pointer again for the virtual call.

		Position = GetCurrentCinematic()->GetPosition(Time);
	}
}

// Adds a cinematic with the given name and returns its index. It starts with a position, a rotation and a local
// rotation of zero at time 0, so it leaves the object where it is.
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

// Converts a keyframe animation to a cinematic and returns its index. Angles go to both rotation tracks.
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

// Gives every event in every cinematic a new ID.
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
// Returns whether the current index points to a cinematic in the list.
bool TCinematics::IsCurrentCinematicValid() const // FUNCTION: SHH 0x107b1db0
{
	return IsCinematicValid(m_nCurrentCinematic);
}
// Returns the current cinematic. Check IsCurrentCinematicValid() first; the index is not checked here.
TCinematic* TCinematics::GetCurrentCinematic() // FUNCTION: SHH 0x107b1dd0
{
	return m_aCinematicList[m_nCurrentCinematic];
}
// Read-only version of GetCurrentCinematic(). The index is not checked here either.
const TCinematic* TCinematics::GetCurrentCinematic() const // FUNCTION: SHH 0x107b1e00
{
	return m_aCinematicList[m_nCurrentCinematic];
}
// Returns the index of the current cinematic. It is 0 at first, even if the list is empty.
int TCinematics::GetCurrentCinematicIndex() const // FUNCTION: SHH 0x107b1e30
{
	return m_nCurrentCinematic;
}
// Returns whether the index is inside the list of cinematics.
bool TCinematics::IsCinematicValid(int nIndex) const // FUNCTION: SHH 0x107b1e50
{
	return nIndex >= 0 && nIndex < m_aCinematicList.Length();
}
// Returns the cinematic at the index, which must be valid.
TCinematic* TCinematics::GetCinematic(int nIndex) // FUNCTION: SHH 0x107b1e90
{
	return m_aCinematicList[nIndex];
}
// Returns a cinematic's index by name, or -1. An empty name means the only cinematic, or else "Default".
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





// Returns the point that the current cinematic turns the object around, relative to the start position.
TVector TCinematics::GetPivot() // FUNCTION: SHH 0x107b1f80
{
	return GetCurrentCinematic()->GetPivot();
}
// Rotates the paths and pivots of all cinematics by the matrix. Its scale and position are not applied.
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
// Returns whether the current cinematic starts over after its last event.
bool TCinematics::IsLooping() // FUNCTION: SHH 0x107b2150
{
	return GetCurrentCinematic()->IsLooping();
}
// Returns whether the current cinematic can move, turn or scale the object, or the object has a parent.
bool TCinematics::IsTransformationApplicable() // FUNCTION: SHH 0x107b2180
{
	return GetCurrentCinematic()->IsTransformationApplicable();
}
// Sets the playback speed that Elapse() uses. 1 is normal; a negative value plays backwards.
void TCinematics::SetTimeScale(float fTimeScale) // FUNCTION: SHH 0x107b21b0
{
	m_aCineEventData.m_fTimeScale = fTimeScale;
}
// Returns the playback speed. 1 is normal; a negative value plays backwards.
float TCinematics::GetTimeScale() const // FUNCTION: SHH 0x107b21d0
{
	return m_aCineEventData.m_fTimeScale;
}
// Advances the current cinematic by fTime times the playback speed and runs the events on the way.
bool TCinematics::Elapse(float fTime) // FUNCTION: SHH 0x107b21f0
{
	return GetCurrentCinematic()->Elapse(fTime * m_aCineEventData.m_fTimeScale);
}
// Fills the screen with the current cinematic's starting fade colour while cinematics are paused.
void TCinematics::PausedTick() // FUNCTION: SHH 0x107b2240
{
	GetCurrentCinematic()->PausedTick();
}
// Jumps to a time in the current cinematic. Events on the way run only if they are joggable.
bool TCinematics::SetTime(float fTime) // FUNCTION: SHH 0x107b2270
{
	return GetCurrentCinematic()->SetTime(fTime);
}
// Returns the current playback time in seconds, which all of the object's cinematics share.
float TCinematics::GetTime() const // FUNCTION: SHH 0x107b22b0
{
	return m_aCineEventData.m_fTime;
}
// Returns whether playback has passed the last event, or the first if backwards. Never true for a loop.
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
// Returns how many event lists are in use, plus the most instant events that share one time.
int TCinematics::GetSingleEventCount() // FUNCTION: SHH 0x107b2370
{
	return GetCurrentCinematic()->GetSingleEventCount();
}
// Returns the state of the animation preview that runs along with the cinematic.
TAnimPreviewData& TCinematics::GetAnimPreviewData() // FUNCTION: SHH 0x107b23a0
{
	return m_aAnimPreviewData;
}
// Lists the events in a time range. A type other than 0 is compared only with the first event at each time.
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
// Returns whether an event in any of the cinematics refers to the given object.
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

// Makes the events that refer to nRefOld refer to nRefNew instead. nRefType is the kind of reference; 1 stands
// for instances.
void TCinematics::UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType) // FUNCTION: SHH 0x107b2aa0
{
	for (int i = 0, nCount = m_aCinematicList.Length(); i < nCount; ++i)
	{
		m_aCinematicList[i]->UpdateRef(nRefOld, nRefNew, nRefType);
	}
}
// Adds everything that the events refer to, of the given reference type, to the array.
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

// Saves or loads optional cinematics. Loading deletes the old ones first and gives 0 if none were saved.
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






// Saves or loads the playback state: the current cinematic, its time and speed, the starting matrix and the
// position and orientation locks. The cinematics themselves are not included, and the owner's ID is ignored on
// loading. Returns false if the archive tag does not match.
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



// Saves or loads the same playback state as SerializeSaveGame(), but without a tag to check. The owner's ID is
// ignored on loading here too. Returns false on an archive error.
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











// FUNCTION: SHH 0x107b3900 ??1TCine_Position@@UAE@XZ
// FUNCTION: SHH 0x107b3920 ??1TCine_Rotation@@UAE@XZ
// FUNCTION: SHH 0x107b39b0 ??1TCine_LocalRotation@@UAE@XZ
// FUNCTION: SHH 0x107b3bc0 ??1?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@UAE@XZ

// FUNCTION: SHH 0x107b3c50 ??1?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@UAE@XZ


// FUNCTION: SHH 0x107b3e40 ??$ClearAndDelete@UTCinematicList@@@@YAXAAUTCinematicList@@@Z


// FUNCTION: SHH 0x107b44c0 ??$WriteArrayHeader@PAUTCinematic@@@detail@@YAXAAUTArchive@@ABU?$TArray@PAUTCinematic@@@@@Z

