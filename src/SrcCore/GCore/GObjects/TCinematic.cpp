// TCinematic.cpp -- cinematic event lists and timeline playback
#include "RenderAPI.h"
#include "TCinematic.h"
#include "StdDynArray.hpp"
#include "StdMathHomogeneousMatrix.h"
#include <float.h>
#include "TCinematics.h"
#include "GO.h"
#include "StdMathInclude.h"
#include "StdMathTrig.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "Scene/RndScene.h"
#include "ICameraControl.h"
#include "ICinematicsManager.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"



// Takes the events out of the shared ID map. It does not delete them.
TCineList::~TCineList() // FUNCTION: SHH 0x107a2a30
{
	RemoveAllEvents();
}
// Does nothing. Only the position list has work to do at this point.
void TCineList::InitInLevel() // FUNCTION: SHH 0x107a2a90
{}

// Empties the list and takes its events out of the shared ID map, without deleting them.
void TCineList::RemoveAllEvents() // FUNCTION: SHH 0x107a2aa0
{
	for (iterator i = Begin(); i != End(); ++i)
	{

		TCine_Event* pEvent = *i;
		TCine_Event::RemoveEvent(pEvent);
	}

	Clear();
	m_iLastAccess = iterator();
}
// Lets each event turn the object IDs it read from the file into pointers.
void TCineList::UpdateRefLinks(THash<unsigned char *>& aRefLinkHash, unsigned int nRefType) // FUNCTION: SHH 0x107a2b20
{
	for (iterator i = Begin(); i != End(); ++i)
	{
		(*i)->UpdateRefLinks(aRefLinkHash, nRefType);
	}
}
// Returns whether any event in the list refers to this instance.
bool TCineList::IsRef(unsigned char* nRef, unsigned int nRefType) // FUNCTION: SHH 0x107a2ba0
{
	bool bIsRef = false;

	for (iterator i = Begin(); i != End(); ++i)
	{
		if ((*i)->IsRef(nRef, nRefType))
		{
			bIsRef = true;
			break;
		}
	}

	return bIsRef;
}
// Replaces the old instance with the new one in each event that refers to it.
void TCineList::UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType) // FUNCTION: SHH 0x107a2c30
{
	for (iterator i = Begin(); i != End(); ++i)
	{
		(*i)->UpdateRef(nRefOld, nRefNew, nRefType);
	}
}
// Collects the instances that the events in the list refer to.
void TCineList::AccumulateRef(TArray<unsigned char *>& aRefArray, unsigned int nRefType) // FUNCTION: SHH 0x107a2cb0
{
	for (iterator i = Begin(); i != End(); ++i)
	{
		(*i)->AccumulateRef(aRefArray, nRefType);
	}
}
// Only registers the event under its ID. It does not add the event to the list.
void TCineList::SerializeEvent(TCine_Event* pEvent) // FUNCTION: SHH 0x107a2d30
{
	TCine_Event::AddEvent(pEvent);
}

// Inserts the event by time, after any at the same time. It gets a new ID if it has none or its ID is taken.
void TCineList::AddEvent(TCine_Event* pEvent) // FUNCTION: SHH 0x107a2d50
{
	TCine_Event* pEventPrev = TCine_Event::FindEvent(pEvent->GetID());
	if (pEvent->GetID() <= 0 || (pEventPrev && pEventPrev != pEvent))
	{
		pEvent->NewID();
	}

	m_iLastAccess = GetLastEvent(pEvent->m_fTime);




	if (m_iLastAccess != End())
	{
		++m_iLastAccess;
		m_iLastAccess = Insert(m_iLastAccess, pEvent);
	}
	else
		m_iLastAccess = Insert(GetFirstEvent(pEvent->m_fTime), pEvent);
	TCine_Event::AddEvent(pEvent);
}
void TCineList::ApplyEvent(TCine_Event* pEvent) // FUNCTION: SHH 0x107a2eb0
{
	RemoveEvent(pEvent, false);
	AddEvent(pEvent);
}
// Takes the event out of the list and the ID map. bDelete is ignored: the event is never deleted.
void TCineList::RemoveEvent(TCine_Event* pEvent, bool bDelete) // FUNCTION: SHH 0x107a2ef0
{
	TCine_Event::RemoveEvent(pEvent);
	m_iLastAccess = Remove(pEvent);
}

















// Returns the time of the first event, or FLT_MAX if the list is empty.
float TCineList::GetFirstEventTime() const // FUNCTION: SHH 0x107a2f30
{ return !IsEmpty() ? Front()->GetBeginTime() : FLT_MAX; }


// Returns the time at which the last event ends, or 0 if the list is empty.
float TCineList::GetLastEventTime() const // FUNCTION: SHH 0x107a2f80
{ return !IsEmpty() ? Back()->GetEndTime() : 0.0f; }


// Returns the time of the first event after fTime, or FLT_MAX if there is none.
float TCineList::GetNextEventTime(float fTime) // FUNCTION: SHH 0x107a2fd0
{
	float fNextTime = FLT_MAX;

	TCine_Event::AdjustTick(fTime, false);
	if (m_iLastAccess == End() || (*m_iLastAccess)->m_fTime > fTime)
	{
		m_iLastAccess = Begin();
	}

	for (; m_iLastAccess != End(); ++m_iLastAccess)
	{
		if ((*m_iLastAccess)->m_fTime > fTime)
		{
			fNextTime = (*m_iLastAccess)->m_fTime;
			break;
		}
	}

	return fNextTime;
}

// Returns the time of the last event before fTime, or -FLT_MAX if there is none.
float TCineList::GetPrevEventTime(float fTime) // FUNCTION: SHH 0x107a30e0
{
	float fPrevTime = -FLT_MAX;

	TCine_Event::AdjustTick(fTime, false);
	if (m_iLastAccess == End() || (*m_iLastAccess)->m_fTime < fTime)
	{
		m_iLastAccess = Last();
	}

	for (; m_iLastAccess != End(); --m_iLastAccess)
	{
		if ((*m_iLastAccess)->m_fTime < fTime)
		{
			fPrevTime = (*m_iLastAccess)->m_fTime;
			break;
		}
	}

	return fPrevTime;
}

// Returns the time of the event at this index, or of the last event if the index is too high.
float TCineList::GetEventTimeFromIndex(unsigned int index) // FUNCTION: SHH 0x107a31f0
{
	int i = 0;
	iterator iEvent = Begin();
	TCine_Event* pEvent = 0;

	for (; iEvent != End(); ++iEvent)
	{
		pEvent = *iEvent;
		if (i == index)
		{ break; }
		++i;
	}

	return pEvent ? pEvent->m_fTime : 0.0f;
}
// Appends the events at this time to the array. Returns whether there is any event at or after this time.
bool TCineList::UpdateEventList(TArray<TCine_Event *>& aEventList, float fTime) // FUNCTION: SHH 0x107a32a0
{
	bool bReturn = false;

	TCine_Event::AdjustTick(fTime, false);

	for (iterator iEvent = GetFirstEvent(fTime); iEvent != End(); ++iEvent)
	{
		bReturn = true;

		if (MathIsEqual((*iEvent)->m_fTime, fTime, 0.001f))
		{
			aEventList.Add(*iEvent);
		}
		else
		{
			break;
		}
	}

	return bReturn;
}
// Returns the position of the event with the same ID, or End() if it is not in this list.
TCineList::iterator TCineList::FindEvent(TCine_Event* pEvent) // FUNCTION: SHH 0x107a33c0
{
	iterator iReturn = Begin();
	for (; iReturn != End(); ++iReturn)
	{
		if ((*iReturn)->GetID() == pEvent->GetID())
		{
			break;
		}
	}


	return iReturn;
}
TCineList::iterator TCineList::GetFirstEvent(float fTime) // FUNCTION: SHH 0x107a3450
{
	TCine_Event::AdjustTick(fTime, false);
	fTime -= 0.001f;

	if (m_iLastAccess == End() || (*m_iLastAccess)->m_fTime >= fTime)
	{
		m_iLastAccess = Begin();
	}

	for (; m_iLastAccess != End(); ++m_iLastAccess)
	{
		if ((*m_iLastAccess)->m_fTime >= fTime)
		{
			break;
		}
	}

	return m_iLastAccess;
}
// Returns the last event at or before the given time, or End() if there is none.
TCineList::iterator TCineList::GetLastEvent(float fTime) // FUNCTION: SHH 0x107a3560
{
	TCine_Event::AdjustTick(fTime, false);
	fTime += 0.001f;

	if (m_iLastAccess == End() || (*m_iLastAccess)->m_fTime <= fTime)
	{
		m_iLastAccess = Last();
	}

	for (; m_iLastAccess != End(); --m_iLastAccess)
	{
		if ((*m_iLastAccess)->m_fTime <= fTime)
		{
			break;
		}
	}

	return m_iLastAccess;
}
// Searches for this type from the last event at or before fTime onwards. Finds none if no event is so early.
TCineList::iterator TCineList::GetFirstEventOfType(float fTime, int nType) // FUNCTION: SHH 0x107a3670
{
	iterator iEvent = GetLastEvent(fTime);

	for (; iEvent != End(); ++iEvent)
	{
		if (nType == (*iEvent)->GetEventType())
		{
			break;
		}
	}

	return iEvent;
}
// Returns the last event of this type at or before fTime, or End() if there is none.
TCineList::iterator TCineList::GetLastEventOfType(float fTime, int nType) // FUNCTION: SHH 0x107a3700
{
	iterator iEvent = GetLastEvent(fTime);

	for (; iEvent != End(); --iEvent)
	{
		if (nType == (*iEvent)->GetEventType())
		{
			break;
		}
	}

	return iEvent;
}



// Runs the events that lie in the stretch of time that has just passed, forwards or backwards. If the time was
// set directly instead of played, only joggable events run. Returns whether any event reported a change.
bool TCineInstantEventList::Elapse(TCineElapse& aCineElapse) // FUNCTION: SHH 0x107a3790
{
	bool bReturn = false;
	if (aCineElapse.m_aElapseZone.m_fBeginTime <= aCineElapse.m_aElapseZone.m_fEndTime)
	{
		if (aCineElapse.m_aElapseZone.m_fBeginTime <= GetLastEventTime())
		{
			for (iterator iEvent = Begin(); iEvent != End(); ++iEvent)
			{
				float fBeginTime = (*iEvent)->GetBeginTime();
				float fEndTime = (*iEvent)->GetEndTime();
				if (IStandard->base.pIF->pStaticParams)
					fEndTime = fBeginTime;
				if (aCineElapse.m_aElapseZone.m_fBeginTime <= fEndTime &&
					(aCineElapse.m_aElapseZone.m_fEndTime > fBeginTime ||
					(aCineElapse.m_aElapseZone.m_fEndTime == fBeginTime && aCineElapse.m_aElapseZone.m_fEndTime >= GetLastEventTime())))
				{
					if (!aCineElapse.m_bJog || (*iEvent)->IsJoggable())
					{
						static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->_LogEvent(*iEvent, &aCineElapse);
						if ((*iEvent)->DoEvent(aCineElapse.m_pEventData->m_pObject, aCineElapse.m_aElapseZone.m_fBeginTime, aCineElapse.m_aElapseZone.m_fEndTime))
							bReturn = true;
					}
				}
			}
		}
	}
	else
	{
		if (aCineElapse.m_aElapseZone.m_fBeginTime >= GetFirstEventTime())
		{
			for (iterator iEvent = Begin(); iEvent != End(); ++iEvent)
			{
				float fBeginTime = (*iEvent)->GetBeginTime();
				float fEndTime = (*iEvent)->GetEndTime();
				if (IStandard->base.pIF->pStaticParams)
					fEndTime = fBeginTime;
				if (aCineElapse.m_aElapseZone.m_fBeginTime >= fBeginTime &&
					(aCineElapse.m_aElapseZone.m_fEndTime < fEndTime ||
					(aCineElapse.m_aElapseZone.m_fEndTime == fEndTime && aCineElapse.m_aElapseZone.m_fEndTime <= GetFirstEventTime())))
				{
					if (!aCineElapse.m_bJog || (*iEvent)->IsJoggable())
					{
						static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->_LogEvent(*iEvent, &aCineElapse);
						if ((*iEvent)->DoEvent(aCineElapse.m_pEventData->m_pObject, aCineElapse.m_aElapseZone.m_fBeginTime, aCineElapse.m_aElapseZone.m_fEndTime))
							bReturn = true;
					}
				}
			}
		}
	}
	return bReturn;
}


































// Runs the animation triggers. In the editor, the animation preview is cleared when no trigger covers the
// current time.
bool TCineAnimationTriggerList::Elapse(TCineElapse& aCineElapse) // FUNCTION: SHH 0x107a3ba0
{
	bool bElapsed = TCineInstantEventList::Elapse(aCineElapse);

	if (!bElapsed && TGO::RunningEditor())
	{
		TAnimPreviewData& preview = aCineElapse.m_pEventData->m_pObject->m_pCinematics->GetAnimPreviewData();

		preview.m_strAnimPreview.Empty();
		preview.m_nAnimPreviewMode = 0;
	}

	return bElapsed;
}



// Adds an event of the type that this list holds. An event at the same time is replaced, and the new one takes
// over its ID. The old event is not deleted.
void TCineInterpolatedEventList::AddEvent(TCine_Event* pEvent) // FUNCTION: SHH 0x107a3c00
{
	if (IsValidType(pEvent->GetEventType()))
	{
		TDList<TCine_Event*>::iterator iEvent = GetFirstEvent(pEvent->m_fTime);
		if (iEvent != End() && MathIsEqual((*iEvent)->m_fTime, pEvent->m_fTime, 0.001f))
		{
			pEvent->SetID((*iEvent)->GetID());
			RemoveEvent(*iEvent, true);
		}
		TCineList::AddEvent(pEvent);
	}
}

// Finds the events before and after this time and how far the blend between them is, from 0 to 1 with easing.
// While an event holds, the blend stays at 0. Returns false if the list is empty.
bool TCineInterpolatedEventList::GetInterpolation(float fTime, TCineInterpolatedEventList::TEventInterp& aEventInterp) // FUNCTION: SHH 0x107a3d40
{
	bool bReturn = false;
	TCine_Event::AdjustTick(fTime, false);
	TDList<TCine_Event*>::iterator iNext = GetFirstEvent(fTime);
	if (iNext == End())
		iNext = Last();
	if (iNext != End())
	{
		TDList<TCine_Event*>::iterator iPrev = iNext;
		if ((*iNext)->m_fTime > fTime)
		{
			--iPrev;
			if (iPrev == End())
				iPrev = iNext;
		}
		aEventInterp.m_pInterpPrev = static_cast<TCine_Interp*>(*iPrev);
		aEventInterp.m_pInterpNext = static_cast<TCine_Interp*>(*iNext);
		if (iNext == iPrev || aEventInterp.m_pInterpPrev->m_bHoldToNextEvent)
			aEventInterp.m_fPercentage = 0.0f;
		else
		{
			float fLinear = (fTime - aEventInterp.m_pInterpPrev->m_fTime) / (aEventInterp.m_pInterpNext->m_fTime - aEventInterp.m_pInterpPrev->m_fTime);
			float fSmooth = (MSin((fLinear * 180.0 - 90.0) * 0.017453292f) + 1.0) * 0.5;
			float fTimeInterp = (fLinear < 0.5) ? aEventInterp.m_pInterpPrev->m_fTimeInterp : aEventInterp.m_pInterpNext->m_fTimeInterp;
			aEventInterp.m_fPercentage = fSmooth * fTimeInterp + fLinear * (1.0f - fTimeInterp);
		}
		bReturn = true;
	}
	return bReturn;
}



















// Removes a spline that has only a single key at the origin, since it would not move the object. Playback still
// does not skip the empty spline: IsEmpty() is true only while that one key exists, so m_canSkip always ends up
// false.
void TCinePositionList::InitInLevel() // FUNCTION: SHH 0x107a3f90
{
	if (m_aSpline.userFrames.Length() == 1 && m_aSpline.userFrames[0]->time == 0.0 && static_cast<TKBPosKeyframe*>(m_aSpline.userFrames[0])->position.IsZero())
		m_aSpline.RemoveAll();
	m_canSkip = m_aSpline.IsEmpty();
}





// Adds the position event, in place of any other at the same time, and rebuilds the path.
void TCinePositionList::AddEvent(TCine_Event* pEvent) // FUNCTION: SHH 0x107a4080
{
	TCineInterpolatedEventList::AddEvent(pEvent);
	ResetSpline();
}
// Moves a changed event to its new place in time and rebuilds the path.
void TCinePositionList::ApplyEvent(TCine_Event* pEvent) // FUNCTION: SHH 0x107a40b0
{
	TCineList::ApplyEvent(pEvent);
	ResetSpline();
}
// Rebuilds the path with one key per event, evenly spaced, unless EnableSplineReset() has turned this off.
void TCinePositionList::ResetSpline() // FUNCTION: SHH 0x107a40e0
{
	if (m_bSplineResetEnabled)
	{
		m_aSpline.RemoveAll();

		float fTime = 0.0f;

		for (iterator i = Begin(); i != End(); ++i, fTime += 1.0)
		{
			InsertKeyframe(static_cast<TCine_Position*>(*i), fTime);
		}
	}
}
// Adds a key to the path. The event's spline amount sets how smoothly the path goes through it.
void TCinePositionList::InsertKeyframe(TCine_Position* pPosition, float fTime) // FUNCTION: SHH 0x107a41a0
{
	TKBParameters aParameters;

	aParameters.tension = 0.0f;
	aParameters.continuity = pPosition->m_fContinuity - 1.0;
	aParameters.bias = 0.0f;

	m_aSpline.InsertKeyframe(fTime, pPosition->m_vPosition, &aParameters, false, 0);
}
// Takes the event out of the list and rebuilds the path without it.
void TCinePositionList::RemoveEvent(TCine_Event* pEvent, bool bDelete) // FUNCTION: SHH 0x107a4270
{
	TCineList::RemoveEvent(pEvent, bDelete);
	ResetSpline();
}
// Transforms the positions of all events by the matrix and rebuilds the path.
void TCinePositionList::Transform(TMatrix4x4& tm) // FUNCTION: SHH 0x107a42a0
{
	for (iterator i = Begin(); i != End(); ++i)

	{
		TCine_Position* pPosition = static_cast<TCine_Position*>(*i);
		pPosition->m_vPosition = tm * pPosition->m_vPosition;
	}

	ResetSpline();
}

// Returns the path length up to the end of this time's segment, or 0 from the last key on. Needs two events.
float TCinePositionList::GetArcLength(float Time) // FUNCTION: SHH 0x107a4350
{
	int len = Length();
	if (len == 0)
		return 0.0f;

	if (m_aSpline.IsEmpty())
		return 0.0f;

	TEventInterp aEventInterp;
	if (GetInterpolation(Time, aEventInterp))
	{










		Time = static_cast<float>(GetIndex(aEventInterp.m_pInterpPrev)) + aEventInterp.m_fPercentage;

		return m_aSpline.GetArcLength(Time);
	}
	return 0.0f;
}

// Returns the direction of travel along the path at this time, measured per path segment, not per second. With
// only one event, it returns that event's position instead. Zero if there is no path.
TVector TCinePositionList::GetVelocity(float Time) // FUNCTION: SHH 0x107a4460
{
	TVector vReturn(0.0f, 0.0f, 0.0f);

	int len = Length();
	if (len == 0)
		return vReturn;

	if (m_aSpline.IsEmpty())
		return vReturn;

	TEventInterp aEventInterp;
	if (GetInterpolation(Time, aEventInterp))
	{









		Time = static_cast<float>(GetIndex(aEventInterp.m_pInterpPrev)) + aEventInterp.m_fPercentage;

		m_aSpline.FirstDerivative(Time, vReturn, true);
	}
	return vReturn;
}


// Returns how the direction of travel changes at this time, measured per path segment, not per second. With
// only one event, it returns that event's position instead. Zero if there is no path.
TVector TCinePositionList::GetAcceleration(float Time) // FUNCTION: SHH 0x107a4640
{
	TVector vReturn(0.0f, 0.0f, 0.0f);


	int len = Length();
	if (len == 0)
		return vReturn;

	if (m_aSpline.IsEmpty())
		return vReturn;

	TEventInterp aEventInterp;
	if (GetInterpolation(Time, aEventInterp))
	{









		Time = static_cast<float>(GetIndex(aEventInterp.m_pInterpPrev)) + aEventInterp.m_fPercentage;

		m_aSpline.SecondDerivative(Time, vReturn, true);
	}
	return vReturn;
}

// Returns the position on the path at this time, relative to the object's starting place. Zero if there is no
// path.
TVector TCinePositionList::GetPosition(float fTime) // FUNCTION: SHH 0x107a4820
{
	TVector vReturn(0.0f, 0.0f, 0.0f);


	int len = Length();
	if (len == 0)
		return vReturn;

	if (m_aSpline.IsEmpty())
		return vReturn;

	TEventInterp aEventInterp;
	if (GetInterpolation(fTime, aEventInterp))
	{









		fTime = static_cast<float>(GetIndex(aEventInterp.m_pInterpPrev)) + aEventInterp.m_fPercentage;

		m_aSpline.Interpolate(fTime, vReturn, true);
	}
	return vReturn;
}

// Returns the approximate length of the path between two times, measured in nSteps straight pieces. Returns 0
// if the second time is not later than the first.
float TCinePositionList::GetDistance(float fPrevTime, float fNextTime, int nSteps) // FUNCTION: SHH 0x107a4a00
{
	float fReturn = 0.0f;
	if (fNextTime > fPrevTime)
	{
		float fInc = (fNextTime - fPrevTime) / static_cast<float>(nSteps);
		fNextTime = fPrevTime + fInc;
		for (int ii = 0; ii < nSteps; ++ii)
		{
			fReturn += (GetPosition(fNextTime) - GetPosition(fPrevTime)).Length();
			fPrevTime = fNextTime;
			fNextTime += fInc;
		}
	}
	return fReturn;
}




// Finds the last event at or before fTime and the one after it, which is 0 if there is none. There must be an
// event at or before fTime; without one, the search for the next event goes through a null pointer.
void TCinePositionList::GetSurroundingEvents(float fTime, TCine_Position*& pPrev, TCine_Position*& pNext) // FUNCTION: SHH 0x107a4b10
{
	iterator iEvent = GetLastEvent(fTime);

	pPrev = iEvent != End() ? static_cast<TCine_Position*>(*iEvent) : 0;
	++iEvent;
	pNext = iEvent != End() ? static_cast<TCine_Position*>(*iEvent) : 0;
}
// Estimates the time at which the path is closest to a point. It can be wrong near the first two events.
float TCinePositionList::GetTimeFromClosestPosition(const TVector& pos) // FUNCTION: SHH 0x107a4bd0
{
	float tIndex = m_aSpline.GetTimeFromClosestPosition(pos);
	unsigned int iIndex = static_cast<unsigned int>(tIndex);

	float t0 = GetEventTimeFromIndex(iIndex);
	float t1 = GetEventTimeFromIndex(iIndex + 1);

	float t = t0 + (t1 - t0) * (tIndex - iIndex);

	return t;
}
// Returns the time at which the path is closest to a point. More passes are more exact. Needs two events.
float TCinePositionList::GetTimeFromClosestPosition(const TVector& pos, float SearchPasses) // FUNCTION: SHH 0x107a4c70
{
	float tIndex = m_aSpline.GetTimeFromClosestPosition(pos, static_cast<int>(SearchPasses));
	unsigned int iIndex = static_cast<unsigned int>(tIndex);

	float t0 = GetEventTimeFromIndex(iIndex);
	float t1 = GetEventTimeFromIndex(iIndex + 1);

	float t = t0 + (t1 - t0) * (tIndex - iIndex);

	return t;
}
// Only rebuilds the path. The flag is ignored.
void TCinePositionList::EnableLooping(bool bEnable) // FUNCTION: SHH 0x107a4d10
{
	ResetSpline();
}
// Sets whether changes rebuild the path at once. Loading turns this off until all events are there.
void TCinePositionList::EnableSplineReset(bool bEnable) // FUNCTION: SHH 0x107a4d30
{
	m_bSplineResetEnabled = bEnable;
}




// Returns the pitch, yaw and roll in degrees at this time, blended between the events around it. A single event
// applies at any time. Look-at events count as no rotation.
TVector TCineOrientationList::GetRotation(float fTime) // FUNCTION: SHH 0x107a4d50
{
	TVector vReturn(0.0f, 0.0f, 0.0f);
	int nLength = Length();
	if (nLength == 1)
		return static_cast<TCine_Orientation*>(*Begin())->GetOrientation();
	if (nLength == 0)
		return vReturn;
	TEventInterp aEventInterp;
	if (GetInterpolation(fTime, aEventInterp))
	{
		TCine_Orientation* pPrev = static_cast<TCine_Orientation*>(aEventInterp.m_pInterpPrev);
		TCine_Orientation* pNext = static_cast<TCine_Orientation*>(aEventInterp.m_pInterpNext);
		vReturn = pPrev->GetOrientation() + (pNext->GetOrientation() - pPrev->GetOrientation()) * aEventInterp.m_fPercentage;
	}
	return vReturn;
}








// Returns the rotation around the object's own axes in degrees at this time, blended between the events around
// it. A single event applies at any time.
TVector TCineLocalRotationList::GetRotation(float fTime) // FUNCTION: SHH 0x107a4fa0
{
	TVector vReturn(0.0f, 0.0f, 0.0f);
	int nLength = Length();
	if (nLength == 1)
		return static_cast<TCine_LocalRotation*>(*Begin())->GetOrientation();
	if (nLength == 0)
		return vReturn;
	TEventInterp aEventInterp;
	if (GetInterpolation(fTime, aEventInterp))
	{
		TCine_LocalRotation* pPrev = static_cast<TCine_LocalRotation*>(aEventInterp.m_pInterpPrev);
		TCine_LocalRotation* pNext = static_cast<TCine_LocalRotation*>(aEventInterp.m_pInterpNext);
		vReturn = pPrev->GetOrientation() + (pNext->GetOrientation() - pPrev->GetOrientation()) * aEventInterp.m_fPercentage;
	}
	return vReturn;
}








// Returns the scale at this time, blended between the events around it, or normal size if there are no events.
TVector TCineScaleList::GetScale(float fTime) // FUNCTION: SHH 0x107a51f0
{
	TVector vReturn(1.0f, 1.0f, 1.0f);
	TEventInterp aEventInterp;
	if (GetInterpolation(fTime, aEventInterp))
	{
		TCine_Scale* pPrev = static_cast<TCine_Scale*>(aEventInterp.m_pInterpPrev);
		TCine_Scale* pNext = static_cast<TCine_Scale*>(aEventInterp.m_pInterpNext);
		vReturn = pPrev->GetScale() + (pNext->GetScale() - pPrev->GetScale()) * aEventInterp.m_fPercentage;
	}
	return vReturn;
}







// Passes the field of view for the time just reached to the master camera as a temporary value. Does nothing
// without startup parameters. Always returns false.
bool TCineFOVList::Elapse(TCineElapse& aCineElapse) // FUNCTION: SHH 0x107a5350
{
	if (Length() > 0)
	{
		float fFOV = GetFOV(aCineElapse.m_aElapseZone.m_fEndTime);


		if (IStandard->base.pIF->pStaticParams)
		{
			TGO::Interface_MasterCamera()->SetTempFOV(fFOV);
		}
	}

	return false;
}

// Returns the field of view in degrees at this time. An event with 0, or an empty list, gives 45.
float TCineFOVList::GetFOV(float fTime) // FUNCTION: SHH 0x107a53e0
{
	float fReturn = 45.0f;
	TEventInterp aEventInterp;
	if (GetInterpolation(fTime, aEventInterp))
	{
		TCine_FOV* pFOVPrev = static_cast<TCine_FOV*>(aEventInterp.m_pInterpPrev);
		TCine_FOV* pFOVNext = static_cast<TCine_FOV*>(aEventInterp.m_pInterpNext);

		float fFOVPrev = pFOVPrev->GetFOV();
		float fFOVNext = pFOVNext->GetFOV();

		float fDefault = 45.0f;

		if (0.0 == fFOVPrev)
		{
			fFOVPrev = fDefault;
		}

		if (0.0 == fFOVNext)
		{
			fFOVNext = fDefault;
		}

		fReturn = fFOVPrev + (fFOVNext - fFOVPrev) * aEventInterp.m_fPercentage;
	}

	return fReturn;
}




// Sets the speed of the whole game for one tick. Does nothing while a cutscene is being skipped or the game is
// frozen. Always returns false.
bool TCineTimeScaleList::Elapse(TCineElapse& aCineElapse) // FUNCTION: SHH 0x107a54d0
{
	if (Length() > 0)
	{
		float fScale = GetTimeScale(aCineElapse.m_aElapseZone.m_fEndTime);


		if (IStandard->base.pIF->pStaticParams && !TGO::Cine_IsCutsceneSkipping() && fScale != 1.0 && !TGO::IsGameFrozen())
		{
			TGO::TimeScaleSetOneTick(fScale);
		}
	}


	return false;
}
// Returns the time scale at this time, blended between the events around it, or 1 if there are none.
float TCineTimeScaleList::GetTimeScale(float fTime) // FUNCTION: SHH 0x107a5580
{
	float fReturn = 1.0f;
	TEventInterp aEventInterp;
	if (GetInterpolation(fTime, aEventInterp))
	{
		TCine_TimeScale* pTimeScalePrev = static_cast<TCine_TimeScale*>(aEventInterp.m_pInterpPrev);
		TCine_TimeScale* pTimeScaleNext = static_cast<TCine_TimeScale*>(aEventInterp.m_pInterpNext);
		float fTimeScalePrev = pTimeScalePrev->GetTimeScale();
		float fTimeScaleNext = pTimeScaleNext->GetTimeScale();
		fReturn = fTimeScalePrev + (fTimeScaleNext - fTimeScalePrev) * aEventInterp.m_fPercentage;
	}
	return fReturn;
}








// Returns the object's opacity at this time, blended between the events around it, or 1 if there are no events.
float TCineAlphaList::GetAlpha(float fTime) // FUNCTION: SHH 0x107a5620
{
	float fReturn = 1.0f;
	TEventInterp aEventInterp;
	if (GetInterpolation(fTime, aEventInterp))
	{
		TCine_Alpha* pAlphaPrev = static_cast<TCine_Alpha*>(aEventInterp.m_pInterpPrev);
		TCine_Alpha* pAlphaNext = static_cast<TCine_Alpha*>(aEventInterp.m_pInterpNext);
		float fAlphaPrev = pAlphaPrev->GetAlpha();
		float fAlphaNext = pAlphaNext->GetAlpha();
		fReturn = fAlphaPrev + (fAlphaNext - fAlphaPrev) * aEventInterp.m_fPercentage;
	}
	return fReturn;
}







// Draws the fade color over the whole screen. Does nothing while the cinematics manager runs a fade of its own,
// or when the time is set directly instead of played. Always returns false.
bool TCineFadeList::Elapse(TCineElapse& aCineElapse) // FUNCTION: SHH 0x107a56c0
{
	if (Length() > 0)
	{
		TRGBA rgbaFade = GetFade(aCineElapse.m_aElapseZone.m_fEndTime);
		if (IStandard->base.pIF->pStaticParams && !static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().IsFading() && !aCineElapse.m_bJog)
			TRnd2DPrim::FullScreenRectangle(rgbaFade, true, 0.0f, true, TRndScene::GetDefaultUI2DListID());
	}
	return false;
}








// Keeps a color on the screen while the cinematic is paused. It uses the fade at time 0, not the one at the
// moment of the pause.
void TCineFadeList::PausedTick() // FUNCTION: SHH 0x107a57b0
{
	TRGBA fadeColor(0.0f, 0.0f, 0.0f, 0.0f);
	TEventInterp eventInterp;
	if (GetInterpolation(0.0f, eventInterp))
	{
		TCine_Fade* pFadePrev = static_cast<TCine_Fade*>(eventInterp.m_pInterpPrev);
		fadeColor = pFadePrev->GetFade();
	}

	if (IStandard->base.pIF->pStaticParams)
	{
		TRnd2DPrim::FullScreenRectangle(fadeColor, true, 0.0f, false, TRndScene::GetDefaultUI2DListID());
	}
}

// Returns the fade color at this time, or a transparent black if there are no fades.
TRGBA TCineFadeList::GetFade(float fTime) // FUNCTION: SHH 0x107a5880
{
	TRGBA aReturn(0.0f, 0.0f, 0.0f, 0.0f);
	TEventInterp aEventInterp;
	if (GetInterpolation(fTime, aEventInterp))
	{
		TCine_Fade* pFadePrev = static_cast<TCine_Fade*>(aEventInterp.m_pInterpPrev);
		TCine_Fade* pFadeNext = static_cast<TCine_Fade*>(aEventInterp.m_pInterpNext);
		if (!pFadePrev->IsEventDataEqual(pFadeNext))
			aReturn = pFadePrev->GetFade() + (pFadeNext->GetFade() - pFadePrev->GetFade()) * aEventInterp.m_fPercentage;
		else
			aReturn = pFadePrev->GetFade();
	}
	return aReturn;
}










// Starts without events, name or loop, and with the pivot at the origin. Registers the lists for each kind of
// event, so that other functions can go through all of them.
TCinematic::TCinematic() // FUNCTION: SHH 0x107a5a00
{
	m_isLocalIdentity = false;
	m_noScalePresent = false;

	m_firstEventTime = FLT_MAX;
	m_lastEventTime = 0.0f;


	m_pCineEventData = 0;
	m_nSingleEventCount = 0;
	m_vPivot.Set(0.0f, 0.0f, 0.0f);
	m_bLoop = false;
	m_bInvertRotations = false;

	m_aCineListList.Add(&m_aCinePositionList);
	m_aCineListList.Add(&m_aCineOrientationList);
	m_aCineListList.Add(&m_aCineLocalRotationList);
	m_aCineListList.Add(&m_aCineScaleList);
	m_aCineListList.Add(&m_aCineFOVList);
	m_aCineListList.Add(&m_aCineFadeList);
	m_aCineListList.Add(&m_aCineTimeScaleList);
	m_aCineListList.Add(&m_aCineAlphaList);
	m_aCineListList.Add(&m_aCineAnimationTriggerList);
	m_aCineListList.Add(&m_aCineEventList);
	m_aCineListList.Add(&m_aCineDiffusePositionList);
	m_aCineListList.Add(&m_aCineDiffuseRotationList);
	m_aCineListList.Add(&m_aCineDiffuseScaleList);
	m_aCineListList.Add(&m_aCineSpecularPositionList);
	m_aCineListList.Add(&m_aCineSpecularRotationList);
	m_aCineListList.Add(&m_aCineSpecularScaleList);
	m_aCineListList.Add(&m_aCineNormalPositionList);
	m_aCineListList.Add(&m_aCineNormalRotationList);
	m_aCineListList.Add(&m_aCineNormalScaleList);
	m_aCineListList.Add(&m_aCineAlphaPositionList);
	m_aCineListList.Add(&m_aCineAlphaRotationList);
	m_aCineListList.Add(&m_aCineAlphaScaleList);
}
TCinematic::TCinematic(const TCinematic& aCinematic) // FUNCTION: SHH 0x107a64a0
{
	m_isLocalIdentity = false;
	m_noScalePresent = false;

	m_firstEventTime = aCinematic.m_firstEventTime;
	m_lastEventTime = aCinematic.m_lastEventTime;

	m_pCineEventData = 0;
	m_bInvertRotations = aCinematic.m_bInvertRotations;

	m_aCineListList.Add(&m_aCinePositionList);
	m_aCineListList.Add(&m_aCineOrientationList);
	m_aCineListList.Add(&m_aCineLocalRotationList);
	m_aCineListList.Add(&m_aCineScaleList);
	m_aCineListList.Add(&m_aCineFOVList);
	m_aCineListList.Add(&m_aCineFadeList);
	m_aCineListList.Add(&m_aCineTimeScaleList);
	m_aCineListList.Add(&m_aCineAlphaList);
	m_aCineListList.Add(&m_aCineAnimationTriggerList);
	m_aCineListList.Add(&m_aCineEventList);
	m_aCineListList.Add(&m_aCineDiffusePositionList);
	m_aCineListList.Add(&m_aCineDiffuseRotationList);
	m_aCineListList.Add(&m_aCineDiffuseScaleList);
	m_aCineListList.Add(&m_aCineSpecularPositionList);
	m_aCineListList.Add(&m_aCineSpecularRotationList);
	m_aCineListList.Add(&m_aCineSpecularScaleList);
	m_aCineListList.Add(&m_aCineNormalPositionList);
	m_aCineListList.Add(&m_aCineNormalRotationList);
	m_aCineListList.Add(&m_aCineNormalScaleList);
	m_aCineListList.Add(&m_aCineAlphaPositionList);
	m_aCineListList.Add(&m_aCineAlphaRotationList);
	m_aCineListList.Add(&m_aCineAlphaScaleList);
	*this = aCinematic;
}
TCinematic::~TCinematic() // FUNCTION: SHH 0x107a6f10
{
	int i = m_aCineListList.Length();
	while (i--)
	{
		TCineList* pList = m_aCineListList[i];
		TCineList::TEventIterator iEvent = pList->Begin();
		while (iEvent != pList->End())
		{
			TCine_Event* pEvent = *iEvent;
			if (!Mem_DataIsInGlobalHeap(pEvent))
			{
				iEvent = pList->Remove(iEvent);
				delete pEvent;
			}
			else
				++iEvent;
		}
		if (!Mem_DataIsInGlobalHeap(pList) && !IsStatic(pList))
		{
			delete pList;
			m_aCineListList.Remove(i);
		}
	}
}
// Copies the settings and the event lists. The two cinematics then share their events; see Copy().
TCinematic& TCinematic::operator=(const TCinematic& aCinematic) // FUNCTION: SHH 0x107a73e0
{
	m_isLocalIdentity = false;
	m_noScalePresent = false;
	m_firstEventTime = aCinematic.m_firstEventTime;
	m_lastEventTime = aCinematic.m_lastEventTime;
	m_nSingleEventCount = aCinematic.m_nSingleEventCount;
	m_strName = aCinematic.m_strName;
	m_vPivot = aCinematic.m_vPivot;
	m_bLoop = aCinematic.m_bLoop;
	m_bInvertRotations = aCinematic.m_bInvertRotations;
	m_aCinePositionList = aCinematic.m_aCinePositionList;
	m_aCineOrientationList = aCinematic.m_aCineOrientationList;
	m_aCineLocalRotationList = aCinematic.m_aCineLocalRotationList;
	m_aCineScaleList = aCinematic.m_aCineScaleList;
	m_aCineFOVList = aCinematic.m_aCineFOVList;
	m_aCineFadeList = aCinematic.m_aCineFadeList;
	m_aCineTimeScaleList = aCinematic.m_aCineTimeScaleList;
	m_aCineAlphaList = aCinematic.m_aCineAlphaList;
	m_aCineAnimationTriggerList = aCinematic.m_aCineAnimationTriggerList;
	m_aCineEventList = aCinematic.m_aCineEventList;
	m_aCineDiffusePositionList = aCinematic.m_aCineDiffusePositionList;
	m_aCineDiffuseRotationList = aCinematic.m_aCineDiffuseRotationList;
	m_aCineDiffuseScaleList = aCinematic.m_aCineDiffuseScaleList;
	m_aCineSpecularPositionList = aCinematic.m_aCineSpecularPositionList;
	m_aCineSpecularRotationList = aCinematic.m_aCineSpecularRotationList;
	m_aCineSpecularScaleList = aCinematic.m_aCineSpecularScaleList;
	m_aCineNormalPositionList = aCinematic.m_aCineNormalPositionList;
	m_aCineNormalRotationList = aCinematic.m_aCineNormalRotationList;
	m_aCineNormalScaleList = aCinematic.m_aCineNormalScaleList;
	m_aCineAlphaPositionList = aCinematic.m_aCineAlphaPositionList;
	m_aCineAlphaRotationList = aCinematic.m_aCineAlphaRotationList;
	m_aCineAlphaScaleList = aCinematic.m_aCineAlphaScaleList;
	return *this;
}









// Takes over the settings of another cinematic and fills the lists with duplicates of its events. The old
// events are removed but not deleted.
void TCinematic::Copy(const TCinematic& aCinematic) // FUNCTION: SHH 0x107a7930
{
	m_isLocalIdentity = false;
	m_noScalePresent = false;
	m_firstEventTime = aCinematic.m_firstEventTime;
	m_lastEventTime = aCinematic.m_lastEventTime;
	m_nSingleEventCount = aCinematic.m_nSingleEventCount;
	m_strName = aCinematic.m_strName;
	m_vPivot = aCinematic.m_vPivot;
	m_bLoop = aCinematic.m_bLoop;
	m_bInvertRotations = aCinematic.m_bInvertRotations;
	for (int i = 0, nCount = m_aCineListList.Length(); i < nCount; ++i)
		m_aCineListList[i]->RemoveAllEvents();
	for (int i = 0, nCount = aCinematic.m_aCineListList.Length(); i < nCount; ++i)
	{
		TCineList* pList = aCinematic.m_aCineListList.At(i);
		for (TCineList::TEventIterator iEvent = pList->Begin(); iEvent != pList->End(); ++iEvent)
			AddEvent((*iEvent)->Duplicate(), true, false);
	}
	UpdateLargestSingleEventCount();
}








// Returns whether the list is a member of this cinematic, in which case it must not be deleted.
bool TCinematic::IsStatic(TCineList* pList) // FUNCTION: SHH 0x107a7ae0
{
	if (pList == &m_aCinePositionList ||
		pList == &m_aCineOrientationList ||
		pList == &m_aCineLocalRotationList ||
		pList == &m_aCineScaleList ||
		pList == &m_aCineFOVList ||
		pList == &m_aCineFadeList ||
		pList == &m_aCineTimeScaleList ||
		pList == &m_aCineAlphaList ||
		pList == &m_aCineAnimationTriggerList ||
		pList == &m_aCineEventList ||
		pList == &m_aCineDiffusePositionList ||
		pList == &m_aCineDiffuseRotationList ||
		pList == &m_aCineDiffuseScaleList ||
		pList == &m_aCineSpecularPositionList ||
		pList == &m_aCineSpecularRotationList ||
		pList == &m_aCineSpecularScaleList ||
		pList == &m_aCineNormalPositionList ||
		pList == &m_aCineNormalRotationList ||
		pList == &m_aCineNormalScaleList ||
		pList == &m_aCineAlphaPositionList ||
		pList == &m_aCineAlphaRotationList ||
		pList == &m_aCineAlphaScaleList)

		return true;


	return false;
}
// Prepares the path for playback. The other lists need no preparation.
void TCinematic::InitInLevel() // FUNCTION: SHH 0x107a7c50
{
	m_aCinePositionList.InitInLevel();
}
void TCinematic::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x107a7c70
{
	aArchive << m_strName;
	aArchive << m_vPivot;
	aArchive << m_bLoop;

	if (m_strName.Length() == 0)
	{
		m_strName = TString("Default", this);
		Warning(WARNING_LevelDesign, TString("ERROR: Cinematic sequence has no name: naming it %s.", m_strName.GetBufPtr()));
	}

	if (aArchive.version < 0x5200e)
	{
		if (aArchive.IsReading())
		{
			TDList<TCine_Event*> aAllList;
			int nCount = 0;

			aArchive << nCount;

			for (int ii = 0; ii < nCount; ++ii)
			{
				TString strName;

				aArchive << strName;

				TDList<TCine_Event*> aList;

				aList.Serialize(aArchive);



				aAllList.Insert(aAllList.End(), aList);

			}

			for (TCineList::TEventIterator iEvent = aAllList.Begin(); iEvent != aAllList.End(); ++iEvent)

				AddEvent(*iEvent, true, false);


			EnableLooping(m_bLoop);
		}
		else
		{
			ASSERT(false);
		}
	}
	else
	{
		if (aArchive.IsReading())
		{
			m_aCinePositionList.EnableSplineReset(false);

			int nCount = 0;

			aArchive << nCount;

			for (int ii = 0; ii < nCount; ++ii)
			{
				TCine_Event* pEvent = 0;

				aArchive << pEvent;
				AddEvent(pEvent, true, false);
			}

			m_aCinePositionList.EnableSplineReset(true);
			EnableLooping(m_bLoop);

		}

		else
		{
			int nCount = GetEventCount();

			aArchive << nCount;

			for (TCinematic::iterator iEvent = begin(); iEvent != end(); ++iEvent)
			{
				for (int ii = 0, iTotal = iEvent.Length(); ii < iTotal; ++ii)
					aArchive << iEvent.At(ii);
			}
		}
	}

	UpdateLargestSingleEventCount();
}























































































































































































































































































































































































































































































































































































































































































// FUNCTION: SHH 0x107ad7f0 ?EnableLooping@TCineList@@UAEX_N@Z
// FUNCTION: SHH 0x107ad800 ?GetEventCount@TCineList@@UAEHXZ
// FUNCTION: SHH 0x107adc90 ?GetName@TCineScrollingTextureSpecularRotationList@@UAEPBDXZ
// FUNCTION: SHH 0x107adcb0 ?IsValidType@TCineScrollingTextureSpecularScaleList@@UAE_NH@Z
// FUNCTION: SHH 0x107adcd0 ?GetName@TCineScrollingTextureSpecularScaleList@@UAEPBDXZ
// FUNCTION: SHH 0x107adcf0 ?IsValidType@TCineScrollingTextureNormalPositionList@@UAE_NH@Z
// FUNCTION: SHH 0x107ade70 ?IsValidType@TCinePhaseEventList@@UAE_NH@Z
// FUNCTION: SHH 0x107adec0 ?IsValidType@TCineInterpolatedEventList@@UAE_NH@Z
// FUNCTION: SHH 0x107adf10 ??0TCinePositionList@@QAE@XZ
// FUNCTION: SHH 0x107ae040 ?IsValidType@TCinePositionList@@UAE_NH@Z
// FUNCTION: SHH 0x107ae060 ?GetName@TCinePositionList@@UAEPBDXZ
// FUNCTION: SHH 0x107ae080 ??_GTCinePositionList@@UAEPAXI@Z // Needs the original inline TKBPosSpline destruction boundary.
// FUNCTION: SHH 0x107ae130 ??1TCineInterpolatedEventList@@UAE@XZ
// FUNCTION: SHH 0x107ae150 ??1TCinePositionList@@UAE@XZ // Needs the original inline TKBPosSpline destruction boundary.
// FUNCTION: SHH 0x107ae1e0 ??_GTCineInterpolatedEventList@@UAEPAXI@Z
// FUNCTION: SHH 0x107ae220 ?IsValidType@TCineOrientationList@@UAE_NH@Z
// FUNCTION: SHH 0x107ae270 ?GetName@TCineOrientationList@@UAEPBDXZ
// FUNCTION: SHH 0x107ae290 ??_ETCineOrientationList@@UAEPAXI@Z
// FUNCTION: SHH 0x107ae2d0 ??1TCineOrientationList@@UAE@XZ
// FUNCTION: SHH 0x107ae2f0 ?IsValidType@TCineLocalRotationList@@UAE_NH@Z
// FUNCTION: SHH 0x107ae310 ?GetName@TCineLocalRotationList@@UAEPBDXZ
// FUNCTION: SHH 0x107ae330 ??_GTCineLocalRotationList@@UAEPAXI@Z
// FUNCTION: SHH 0x107ae370 ??1TCineLocalRotationList@@UAE@XZ
// FUNCTION: SHH 0x107ae390 ?IsValidType@TCineScaleList@@UAE_NH@Z
// FUNCTION: SHH 0x107ae3b0 ?GetName@TCineScaleList@@UAEPBDXZ
// FUNCTION: SHH 0x107ae3d0 ??_GTCineScaleList@@UAEPAXI@Z
// FUNCTION: SHH 0x107ae410 ??1TCineScaleList@@UAE@XZ
// FUNCTION: SHH 0x107ae430 ?IsValidType@TCineFOVList@@UAE_NH@Z
// FUNCTION: SHH 0x107ae450 ?GetName@TCineFOVList@@UAEPBDXZ
// FUNCTION: SHH 0x107ae470 ??_ETCineFOVList@@UAEPAXI@Z
// FUNCTION: SHH 0x107ae4b0 ??1TCineFOVList@@UAE@XZ
// FUNCTION: SHH 0x107ae4d0 ?IsValidType@TCineTimeScaleList@@UAE_NH@Z
// FUNCTION: SHH 0x107ae4f0 ?GetName@TCineTimeScaleList@@UAEPBDXZ
// FUNCTION: SHH 0x107ae510 ??_GTCineTimeScaleList@@UAEPAXI@Z
// FUNCTION: SHH 0x107ae550 ??1TCineTimeScaleList@@UAE@XZ
// FUNCTION: SHH 0x107ae570 ?IsValidType@TCineAlphaList@@UAE_NH@Z
// FUNCTION: SHH 0x107ae590 ?GetName@TCineAlphaList@@UAEPBDXZ
// FUNCTION: SHH 0x107ae5b0 ??_ETCineAlphaList@@UAEPAXI@Z
// FUNCTION: SHH 0x107ae5f0 ??1TCineAlphaList@@UAE@XZ
// FUNCTION: SHH 0x107ae610 ?IsValidType@TCineFadeList@@UAE_NH@Z
// FUNCTION: SHH 0x107ae630 ?GetName@TCineFadeList@@UAEPBDXZ
// FUNCTION: SHH 0x107ae650 ??_GTCineFadeList@@UAEPAXI@Z
// FUNCTION: SHH 0x107ae730 ??1TCineAnimationTriggerList@@UAE@XZ
// FUNCTION: SHH 0x107ae750 ??_GTCinePhaseEventList@@UAEPAXI@Z
void TCinematic::UpdateRefLinks(THash<unsigned char*>& aRefLinkHash, unsigned int nRefType) // FUNCTION: SHH 0x107a8220
{
	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		m_aCineListList[i]->UpdateRefLinks(aRefLinkHash, nRefType);
	}
}
// FUNCTION: SHH 0x107ae790 ??0TCineInstantEventList@@QAE@XZ
bool TCinematic::IsRef(unsigned char* nRef, unsigned int nRefType) // FUNCTION: SHH 0x107a8290
{
	bool bIsRef = false;
// FUNCTION: SHH 0x107ae810 ??1TCineInstantEventList@@UAE@XZ
	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		if (m_aCineListList[i]->IsRef(nRef, nRefType))
		{
			bIsRef = true;
			break;
		}
	}
// FUNCTION: SHH 0x107ae830 ??_GTCineInstantEventList@@UAEPAXI@Z
	return bIsRef;
}
// FUNCTION: SHH 0x107ae870 ?SetName@TCinematic@@UAEXPBD@Z
void TCinematic::UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType) // FUNCTION: SHH 0x107a8310
{
	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		m_aCineListList[i]->UpdateRef(nRefOld, nRefNew, nRefType);
	}
}
// FUNCTION: SHH 0x107ae8a0 ?GetName@TCinematic@@UAEPBDXZ
void TCinematic::AccumulateRef(TArray<unsigned char*>& aRefArray, unsigned int nRefType) // FUNCTION: SHH 0x107a8380
{
	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		m_aCineListList[i]->AccumulateRef(aRefArray, nRefType);
	}
}
// FUNCTION: SHH 0x107ae8c0 ?GetTime@TCinematic@@UAEMXZ
int TCinematic::GetEventCount() // FUNCTION: SHH 0x107a83f0
{
	int nEventCount = 0;
// FUNCTION: SHH 0x107ae8e0 ?GetPivot@TCinematic@@UAE?AUTVector@@XZ
	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		nEventCount += m_aCineListList[i]->GetEventCount();
	}
// FUNCTION: SHH 0x107ae930 ?begin@TCinematic@@UAE?AUiterator@1@XZ
	return nEventCount;
}
// FUNCTION: SHH 0x107ae9f0 ?UpdateEventList@iterator@TCinematic@@QAEXXZ
bool TCinematic::AddEvent(TCine_Event* pEvent) // FUNCTION: SHH 0x107a8460
{
	return AddEvent(pEvent, false, true);
}
// FUNCTION: SHH 0x107aea50 ?end@TCinematic@@UAE?AUiterator@1@XZ
bool TCinematic::AddEvent(TCine_Event* pEvent, bool bMinTick, bool bUpdateLargest) // FUNCTION: SHH 0x107a8490
{
	bool bReturn = false;
	if (pEvent)
	{
		if (!m_pCineEventData || GetOwner()->Cine_IsEventTypeSupported(pEvent->GetEventType()))
		{
			if (TCine_Event::IsValidTime(pEvent))
			{
				TCine_Event::AdjustTick(pEvent->m_fTime, !bMinTick);
				for (int i = 0, nCount = m_aCineListList.Length(); i < nCount; ++i)
				{
					if (m_aCineListList[i]->IsValidType(pEvent->GetEventType()))
					{
						m_aCineListList[i]->AddEvent(pEvent);
						break;
					}
				}
				if (bUpdateLargest)
					UpdateLargestSingleEventCount();
				pEvent->OnPropChanged(this);
				bReturn = true;
			}
		}
	}
	CacheFirstLastEventTimes();
	return bReturn;
}
// FUNCTION: SHH 0x107aeb00 ?findnext@TCinematic@@UAE?AUiterator@1@M@Z
void TCinematic::ApplyEvent(TCine_Event* pEvent) // FUNCTION: SHH 0x107a85f0
{
	TCine_Event::AdjustTick(pEvent->m_fTime, true);
// FUNCTION: SHH 0x107aebc0 ??_Giterator@TCinematic@@UAEPAXI@Z
	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		if (m_aCineListList[i]->IsValidType(pEvent->GetEventType()))
		{
			m_aCineListList[i]->ApplyEvent(pEvent);
			break;
		}
	}
// FUNCTION: SHH 0x107aec40 ??1TCineScrollingTextureDiffusePositionList@@UAE@XZ
	pEvent->OnPropChanged(this);
// FUNCTION: SHH 0x107aec60 ??1TCineScrollingTextureDiffuseRotationList@@UAE@XZ
// FUNCTION: SHH 0x107aec80 ??1TCineScrollingTextureDiffuseScaleList@@UAE@XZ
	UpdateLargestSingleEventCount();
	CacheFirstLastEventTimes();
}
// FUNCTION: SHH 0x107aeca0 ??1TCineScrollingTextureSpecularPositionList@@UAE@XZ
void TCinematic::RemoveEvent(TCine_Event* pEvent) // FUNCTION: SHH 0x107a86c0
{
	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		if (m_aCineListList[i]->IsValidType(pEvent->GetEventType()))
		{
			m_aCineListList[i]->RemoveEvent(pEvent, true);
			break;
		}
	}
// FUNCTION: SHH 0x107aecc0 ??1TCineScrollingTextureSpecularRotationList@@UAE@XZ
	UpdateLargestSingleEventCount();
	CacheFirstLastEventTimes();
}
// FUNCTION: SHH 0x107aece0 ??1TCineScrollingTextureSpecularScaleList@@UAE@XZ
void TCinematic::ApplyPosition(TCine_Position& aCinePosition) // FUNCTION: SHH 0x107a8770
{
	bool shouldAdd = true;
	TCine_Position* pPos = static_cast<TCine_Position*>(GetSimilarEvent(&aCinePosition, eventCurrent));
	if (pPos)
	{
		if (MathIsEqual(pPos->m_fTime, aCinePosition.m_fTime, 0.001f))
			shouldAdd = false;
		else if (pPos->m_fTime > aCinePosition.m_fTime)
			pPos = static_cast<TCine_Position*>(GetSimilarEvent(&aCinePosition, eventPrev));
	}
	else
		pPos = static_cast<TCine_Position*>(GetSimilarEvent(&aCinePosition, eventPrev));
// FUNCTION: SHH 0x107aed00 ??1TCineScrollingTextureNormalPositionList@@UAE@XZ
	if (shouldAdd)
	{
		if (pPos)
			aCinePosition.m_fContinuity = pPos->m_fContinuity;
		AddEvent(aCinePosition.Duplicate());
	}
	else
	{
		pPos->m_vPosition = aCinePosition.m_vPosition;
		ApplyEvent(pPos);
	}
}
// FUNCTION: SHH 0x107aed20 ??1TCineScrollingTextureNormalRotationList@@UAE@XZ
TCine_Event* TCinematic::GetSimilarEvent(TCine_Event* pEvent, TCinematic::EEventOrder eOrder) // FUNCTION: SHH 0x107a88d0
{
	TCine_Event* pReturn = 0;
	if (!pEvent->IsInstantEvent())
	{
		for (int i = 0, nCount = m_aCineListList.Length(); i < nCount; ++i)
		{
			TCineList* pList = m_aCineListList[i];
			if (!pList->IsEmpty() && pList->IsValidType(pEvent->GetEventType()))
			{
				TCineList::TEventIterator iEvent = pList->GetFirstEvent(pEvent->m_fTime);
				if (eOrder == eventPrev)
				{
					if (iEvent != pList->Begin() && iEvent != pList->End())
					{
						--iEvent;
						pReturn = *iEvent;
					}
				}
				else
				{
					if (iEvent != pList->End())
					{
						if (iEvent != pList->Begin() && (*iEvent)->m_fTime > pEvent->m_fTime)
							--iEvent;
						if (eOrder == eventNext)
						{
							while (iEvent != pList->End() && (*iEvent)->m_fTime <= pEvent->m_fTime)
								++iEvent;
						}
					}
					if (iEvent == pList->End())
						iEvent = pList->Last();
					pReturn = *iEvent;
				}
				break;
			}
		}
	}
	return pReturn;
}
// FUNCTION: SHH 0x107aed40 ??1TCineScrollingTextureNormalScaleList@@UAE@XZ
void TCinematic::EnableLooping(bool bEnable) // FUNCTION: SHH 0x107a8b60
{
	m_bLoop = bEnable;
// FUNCTION: SHH 0x107aed60 ??1TCineScrollingTextureAlphaPositionList@@UAE@XZ
	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		m_aCineListList[i]->EnableLooping(m_bLoop);
	}
}
// FUNCTION: SHH 0x107aed80 ??1TCineScrollingTextureAlphaRotationList@@UAE@XZ
void TCinematic::UpdateLargestSingleEventCount() // FUNCTION: SHH 0x107a8bd0
{
	m_nSingleEventCount = 0;
	if (m_aCinePositionList.Length())
		m_nSingleEventCount++;
	if (m_aCineOrientationList.Length())
		m_nSingleEventCount++;
	if (m_aCineLocalRotationList.Length())
		m_nSingleEventCount++;
	if (m_aCineScaleList.Length())
		m_nSingleEventCount++;
	if (m_aCineFOVList.Length())
		m_nSingleEventCount++;
	if (m_aCineTimeScaleList.Length())
		m_nSingleEventCount++;
	if (m_aCineFadeList.Length())
		m_nSingleEventCount++;
	if (m_aCineAlphaList.Length())
		m_nSingleEventCount++;
	if (m_aCineAnimationTriggerList.Length())
		m_nSingleEventCount++;
	if (m_aCineDiffusePositionList.Length())
		m_nSingleEventCount++;
	if (m_aCineDiffuseRotationList.Length())
		m_nSingleEventCount++;
	if (m_aCineDiffuseScaleList.Length())
		m_nSingleEventCount++;
	if (m_aCineSpecularPositionList.Length())
		m_nSingleEventCount++;
	if (m_aCineSpecularRotationList.Length())
		m_nSingleEventCount++;
	if (m_aCineSpecularScaleList.Length())
		m_nSingleEventCount++;
	if (m_aCineNormalPositionList.Length())
		m_nSingleEventCount++;
	if (m_aCineNormalRotationList.Length())
		m_nSingleEventCount++;
	if (m_aCineNormalScaleList.Length())
		m_nSingleEventCount++;
	if (m_aCineAlphaPositionList.Length())
		m_nSingleEventCount++;
	if (m_aCineAlphaRotationList.Length())
		m_nSingleEventCount++;
	if (m_aCineAlphaScaleList.Length())
		m_nSingleEventCount++;
	float fPrevTime = -FLT_MAX;
	int nEventCount = 0;
	int nTempCount = 0;
	for (TCineList::TEventIterator iEvent = m_aCineEventList.Begin(); iEvent != m_aCineEventList.End(); ++iEvent)
	{
		if (MathIsEqual((*iEvent)->m_fTime, fPrevTime, 0.001f))
			nTempCount++;
		else
		{
			fPrevTime = (*iEvent)->m_fTime;
			nTempCount = 1;
		}
		nEventCount = MMax(nEventCount, nTempCount);
	}
	m_nSingleEventCount += nEventCount;
}
// FUNCTION: SHH 0x107aeda0 ??1TCineScrollingTextureAlphaScaleList@@UAE@XZ
int TCinematic::GetSingleEventCount() // FUNCTION: SHH 0x107a9470
{
	return m_nSingleEventCount;
}
// FUNCTION: SHH 0x107aedc0 ??_GTCineScrollingTextureDiffusePositionList@@UAEPAXI@Z
int TCinematic::GetEventLevel(TCine_Event* pEvent) // FUNCTION: SHH 0x107a9490
{
	int nLevel = 0;
	for (int i = 0, nCount = m_aCineListList.Length() - 1; i < nCount; ++i)
	{
		TCineList* pList = m_aCineListList.At(i);
		if (pList->IsValidType(pEvent->GetEventType()))
			break;
		else if (pList->GetEventCount() != 0)
			++nLevel;
	}
	if (pEvent->IsInstantEvent())
	{
		TArray<TCine_Event*> aEventList;
		m_aCineEventList.UpdateEventList(aEventList, pEvent->m_fTime);
		for (int i = 0, nCount = aEventList.Length(); i < nCount; ++i)
		{
			if (aEventList[i] == pEvent)
				break;
			++nLevel;
		}
	}
	return nLevel;
}
// FUNCTION: SHH 0x107aee00 ??_ETCineScrollingTextureDiffuseRotationList@@UAEPAXI@Z
float TCinematic::GetEventBeginTime(TCine_Event* pEvent) // FUNCTION: SHH 0x107a95f0
{
	return pEvent->GetBeginTime();
}
// FUNCTION: SHH 0x107aee40 ??_GTCineScrollingTextureDiffuseScaleList@@UAEPAXI@Z
float TCinematic::GetEventEndTime(TCine_Event* pEvent) // FUNCTION: SHH 0x107a9610
{
	float fEndTime = pEvent->GetEndTime();
	if (pEvent->IsInterpolatedEvent())
	{
		TCine_Event* pNextEvent = GetSimilarEvent(pEvent, eventNext);
		if (pNextEvent)
		{
			TCine_Interp* pPrevious = static_cast<TCine_Interp*>(pEvent);
			if (!pPrevious->m_bHoldToNextEvent && !pEvent->IsEventDataEqual(pNextEvent))
				fEndTime = pNextEvent->GetBeginTime();
		}
	}
	return fEndTime;
}
// FUNCTION: SHH 0x107aee80 ??_GTCineScrollingTextureSpecularPositionList@@UAEPAXI@Z
static const TVector NOSCALE(1.0f, 1.0f, 1.0f);
// FUNCTION: SHH 0x107aeec0 ??_ETCineScrollingTextureSpecularRotationList@@UAEPAXI@Z
// FUNCTION: SHH 0x107aef00 ??_ETCineScrollingTextureSpecularScaleList@@UAEPAXI@Z
// FUNCTION: SHH 0x107aef40 ??_ETCineScrollingTextureNormalPositionList@@UAEPAXI@Z
// FUNCTION: SHH 0x107aef80 ??_GTCineScrollingTextureNormalRotationList@@UAEPAXI@Z
// FUNCTION: SHH 0x107aefc0 ??_ETCineScrollingTextureNormalScaleList@@UAEPAXI@Z
// FUNCTION: SHH 0x107af000 ??_GTCineScrollingTextureAlphaPositionList@@UAEPAXI@Z
// FUNCTION: SHH 0x107af040 ??_GTCineScrollingTextureAlphaRotationList@@UAEPAXI@Z
// FUNCTION: SHH 0x107af080 ??_GTCineScrollingTextureAlphaScaleList@@UAEPAXI@Z
// FUNCTION: SHH 0x107af0c0 ??4TCinePositionList@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x107af1e0 ??Eiterator@TCinematic@@QAE?AU01@XZ
// FUNCTION: SHH 0x107af280 ??1iterator@TCinematic@@UAE@XZ
// FUNCTION: SHH 0x107b0ba0 ?MoveToNewBuffer@?$TArray@PAUTCineList@@@@AAEXXZ
// FUNCTION: SHH 0x107b0c50 ??$Add@PBQAUT_Keyframe@@@?$TArray@PAUT_Keyframe@@@@QAEXPBQAUT_Keyframe@@0@Z
void TCinematic::CacheFirstLastEventTimes() // FUNCTION: SHH 0x107a96a0
{
	m_firstEventTime = FindFirstEventTime();
	m_lastEventTime = FindLastEventTime();
}
// FUNCTION: SHH 0x107b0c90 ??$Add@PBQAUTCine_Event@@@?$TArray@PAUTCine_Event@@@@QAEXPBQAUTCine_Event@@0@Z
float TCinematic::FindFirstEventTime() const // FUNCTION: SHH 0x107a96e0
{
	float fFirstTime = FLT_MAX;
// FUNCTION: SHH 0x107b0cd0 ?SetAllocLength@?$TArray@PAUTCineList@@@@QAEXH@Z
	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		fFirstTime = MMin(fFirstTime, m_aCineListList[i]->GetFirstEventTime());
	}
	return fFirstTime;
}
// FUNCTION: SHH 0x107b0e80 ?Allocate@?$TArray@PAUTCineList@@@@CAPAPAUTCineList@@H@Z
float TCinematic::FindLastEventTime() const // FUNCTION: SHH 0x107a9770
{
	float fLastTime = m_aCineListList.Length() ? -FLT_MAX : 0.0f;
// FUNCTION: SHH 0x107b05f0 ?Add@?$TArray@PAUT_Keyframe@@@@QAEXABU1@@Z
	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		fLastTime = MMax(fLastTime, m_aCineListList[i]->GetLastEventTime());
	}
	return fLastTime;
}
// FUNCTION: SHH 0x107b07b0 ?Add@?$TArray@PAUTCine_Event@@@@QAEXABU1@@Z
float TCinematic::GetNextEventTime(float fTime) // FUNCTION: SHH 0x107a9830
{
	float fNextTime = FLT_MAX;
// FUNCTION: SHH 0x107af960 ??4?$TArray@PAUT_Keyframe@@@@QAEAAU0@ABU0@@Z
	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		fNextTime = MMin(fNextTime, m_aCineListList[i]->GetNextEventTime(fTime));
	}
// FUNCTION: SHH 0x107aec00 ??_ETCinematic@@UAEPAXI@Z
	return fNextTime;
}
// FUNCTION: SHH 0x107af160 ??4TSpline@@QAEAAU0@ABU0@@Z
float TCinematic::GetPrevEventTime(float fTime) // FUNCTION: SHH 0x107a98d0
{
	float fPrevTime = m_aCineListList.Length() ? -FLT_MAX : 0.0f;
// FUNCTION: SHH 0x107af2a0 ??0TCineEventData@@QAE@ABU0@@Z
	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		fPrevTime = MMax(fPrevTime, m_aCineListList[i]->GetPrevEventTime(fTime));
	}
// FUNCTION: SHH 0x107af3b0 ?ApplyRotationToMatrix@@YAXAAUTMatrix4@@ABUTVector@@M@Z
	return fPrevTime;
}
// FUNCTION: SHH 0x107af7c0 ?ApplyRotationAnglesToMatrix@@YAXAAUTMatrix4@@ABUTVector@@@Z
bool TCinematic::UpdateEventList(TArray<TCine_Event*>& aEventList, float fTime) // FUNCTION: SHH 0x107a99a0
{
	bool bReturn = false;
	aEventList.SetLength(0, 0);
// FUNCTION: SHH 0x107b0680 ?Insert@?$TDList@PAUTCine_Event@@@@QAE?AUiterator@1@U21@00@Z
	if (fTime > -FLT_MAX && fTime < FLT_MAX)
	{
		for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
		{
			if (m_aCineListList[i]->UpdateEventList(aEventList, fTime))
				bReturn = true;
		}
	}
// FUNCTION: SHH 0x107af910 ??4?$TDList@PAUTCine_Event@@@@QAEAAU0@ABU0@@Z
	return bReturn;
}
// FUNCTION: SHH 0x107afa40 ??1?$TDList@PAUTCine_Event@@@@QAE@XZ
bool TCinematic::IsInterruptable(TCinematic* pCinematic, float& fTime) // FUNCTION: SHH 0x107a9a50
{
	bool bReturn = false;
	if (pCinematic->IsPlaying(fTime))
	{
		if (!IsPlaying(fTime))
		{
			fTime = GetLastEventTime();
			bReturn = true;
		}
		else if (GetFirstEventTime() < pCinematic->GetFirstEventTime())
		{
			fTime = pCinematic->GetFirstEventTime();
			bReturn = true;
		}
	}
	return bReturn;
}
// FUNCTION: SHH 0x107afa70 ?Clear@?$TDList@PAUTCine_Event@@@@QAEXXZ
bool TCinematic::Elapse(float fTime) // FUNCTION: SHH 0x107a9bb0
{
	return Elapse(m_pCineEventData->m_fTime + fTime, false);
}
// FUNCTION: SHH 0x107afaf0 ?Insert@?$TDList@PAUTCine_Event@@@@QAE?AUiterator@1@U21@ABU1@@Z
void TCinematic::PausedTick() // FUNCTION: SHH 0x107a9bf0
{
	for (int iList = 0, nLists = m_aCineListList.Length(); iList < nLists; ++iList)
		m_aCineListList[iList]->PausedTick();
}
// FUNCTION: SHH 0x107afb50 ?Insert@?$TDList@PAUTCine_Event@@@@QAE?AUiterator@1@U21@ABQAUTCine_Event@@@Z
bool TCinematic::SetTime(float fTime) // FUNCTION: SHH 0x107a9c50
{
	return Elapse(fTime, true);
}
// FUNCTION: SHH 0x107afc50 ?Remove@?$TDList@PAUTCine_Event@@@@QAE?AUiterator@1@ABQAUTCine_Event@@@Z
bool TCinematic::Elapse(float fTime, bool bJog) // FUNCTION: SHH 0x107a9c70
{
	bool bReturn = false;
	if ((!bJog && fTime == 0.0 && m_pCineEventData->m_fTime == 0.0) || m_pCineEventData->m_fTime != fTime)
	{
		TElapseZone aElapseZoneList[2];
		int count = GetElapseZones(m_pCineEventData->m_fTime, fTime, aElapseZoneList);
		float fElapsed = 0.0f;
		for (int i = 0; i < count; ++i)
			fElapsed += aElapseZoneList[i].m_fEndTime - aElapseZoneList[i].m_fBeginTime;
		m_pCineEventData->m_pObject->m_pCinematics->GetAnimPreviewData().Tick(fElapsed);
		TCineElapse aCineElapse;
		aCineElapse.m_pEventData = m_pCineEventData;
		aCineElapse.m_bJog = bJog;
		m_pCineEventData->m_fTime = fTime;
		for (int i = 0, nCount = m_aCineListList.Length(); i < nCount; ++i)
		{
			for (int j = 0; j < count; ++j)
			{
				aCineElapse.m_aElapseZone = aElapseZoneList[j];
				if (m_aCineListList[i]->Elapse(aCineElapse))
					bReturn = true;
			}
		}
	}
	return bReturn;
}
// FUNCTION: SHH 0x107afcd0 ?Remove@?$TDList@PAUTCine_Event@@@@QAE?AUiterator@1@U21@@Z
bool TCinematic::TriggerEvents(float TimeStart, float TimeEnd) // FUNCTION: SHH 0x107a9e30
{
	bool bReturn = false;
	TElapseZone aElapseZoneList[2];
	int nZoneCount = GetElapseZones(TimeStart, TimeEnd, aElapseZoneList);
	TCineEventData CineEventData(*m_pCineEventData);
	CineEventData.m_fTime = TimeEnd;
	TCineElapse aCineElapse;
	aCineElapse.m_pEventData = &CineEventData;
	aCineElapse.m_bJog = false;
	for (int i = 0, nCount = m_aCineListList.Length(); i < nCount; ++i)
	{
		for (int j = 0; j < nZoneCount; ++j)
		{
			aCineElapse.m_aElapseZone = aElapseZoneList[j];
			if (m_aCineListList[i]->Elapse(aCineElapse))
				bReturn = true;
		}
	}
	return bReturn;
}
// FUNCTION: SHH 0x107afdb0 ?Serialize@?$TDList@PAUTCine_Event@@@@UAEXAAUTArchive@@@Z
int TCinematic::GetElapseZones(float fPrevTime, float fNextTime, TElapseZone aElapseZoneList[2]) // FUNCTION: SHH 0x107a9f70
{
	int nReturn = 0;
	if (TGO::RunningEditor() && MAbs(fPrevTime - fNextTime) > MathMax(MathMax(fPrevTime, fNextTime), GetLastEventTime()) * 0.75f)
	{
		float fTemp = fPrevTime;
		fPrevTime = fNextTime;
		fNextTime = fTemp;
	}
	float fBeginTime = GetElapseTime(fPrevTime);
	float fEndTime = GetElapseTime(fNextTime);
	if (fPrevTime <= fNextTime)
	{
		if (fBeginTime <= fEndTime)
		{
			aElapseZoneList[nReturn].m_fBeginTime = fBeginTime;
			aElapseZoneList[nReturn].m_fEndTime = fEndTime;
			++nReturn;
		}
		else
		{
			aElapseZoneList[nReturn].m_fBeginTime = fBeginTime;
			aElapseZoneList[nReturn].m_fEndTime = GetLastEventTime();
			++nReturn;
			aElapseZoneList[nReturn].m_fBeginTime = GetFirstEventTime();
			aElapseZoneList[nReturn].m_fEndTime = fEndTime;
			++nReturn;
		}
	}
	else
	{
		if (fBeginTime >= fEndTime)
		{
			aElapseZoneList[nReturn].m_fBeginTime = fBeginTime;
			aElapseZoneList[nReturn].m_fEndTime = fEndTime;
			++nReturn;
		}
		else
		{
			aElapseZoneList[nReturn].m_fBeginTime = fBeginTime;
			aElapseZoneList[nReturn].m_fEndTime = GetFirstEventTime();
			++nReturn;
			aElapseZoneList[nReturn].m_fBeginTime = GetLastEventTime();
			aElapseZoneList[nReturn].m_fEndTime = fEndTime;
			++nReturn;
		}
	}
	return nReturn;
}
// FUNCTION: SHH 0x107b0710 ?PushBack@?$TDList@PAUTCine_Event@@@@QAEXABQAUTCine_Event@@@Z
float TCinematic::GetElapseTime(float fTime) // FUNCTION: SHH 0x107aa220
{
	if (m_bLoop && fTime > GetLastEventTime())
	{
		fTime = MathWrapRangeFloat(fTime, GetFirstEventTime(), GetLastEventTime());
	}
	TCine_Event::AdjustTick(fTime, false);
	return fTime;
}
// FUNCTION: SHH 0x107afef0 ??0?$TArray@PAUTCine_Event@@@@QAE@ABU0@@Z
void TCinematic::Transform(TMatrix4x4& tm) // FUNCTION: SHH 0x107aa2e0
{
	m_vPivot = tm * m_vPivot;
	m_aCinePositionList.Transform(tm);
}
// FUNCTION: SHH 0x107affc0 ?SetLength@?$TArray@PAUTCine_Event@@@@QAEXHABQAUTCine_Event@@@Z
float TCinematic::GetArcLength(float Time) // FUNCTION: SHH 0x107aa340
{
	return m_aCinePositionList.GetArcLength(Time);
}
// FUNCTION: SHH 0x107b00c0 ??0?$TArray@PAUTCineList@@@@QAE@XZ
TVector TCinematic::GetVelocity(float Time) // FUNCTION: SHH 0x107aa360
{
	return m_aCinePositionList.GetVelocity(Time);
}
// FUNCTION: SHH 0x107b0140 ??1?$TArray@PAUTCineList@@@@UAE@XZ
TVector TCinematic::GetAcceleration(float Time) // FUNCTION: SHH 0x107aa390
{
	return m_aCinePositionList.GetAcceleration(Time);
}
// FUNCTION: SHH 0x107ad850 ?Elapse@TCineList@@UAE_NAAUTCineElapse@@@Z
TVector TCinematic::GetPosition(float fTime) // FUNCTION: SHH 0x107aa3c0
{
	if (IStandard->base.pIF->pStaticParams && (!m_bLoop || fTime <= m_lastEventTime))
	{
		return m_aCinePositionList.GetPosition(fTime);
	}
	else
	{
		return m_aCinePositionList.GetPosition(GetElapseTime(fTime));
	}
}
// FUNCTION: SHH 0x107ad870 ?PausedTick@TCineList@@UAEXXZ
TVector TCinematic::GetRotation(float fTime) // FUNCTION: SHH 0x107aa450
{
	if (m_aCineOrientationList.Length() == 1)
		return static_cast<TCine_Orientation*>(*m_aCineOrientationList.Begin())->GetOrientation();
// FUNCTION: SHH 0x107ad880 ?IsValidType@TCineList@@UAE_NH@Z
	TVector vReturn = m_aCineOrientationList.GetRotation(GetElapseTime(fTime));
// FUNCTION: SHH 0x107ad8a0 ?GetName@TCineList@@UAEPBDXZ
	if (IStandard->base.pIF->pStaticParams && m_bInvertRotations)
		vReturn = -vReturn;
// FUNCTION: SHH 0x107ad8c0 ??_GTCineList@@UAEPAXI@Z
	return vReturn;
}
// FUNCTION: SHH 0x107ada90 ??0TCineList@@QAE@XZ
TVector TCinematic::GetLocalRotation(float fTime) // FUNCTION: SHH 0x107aa5f0
{
	if (m_aCineLocalRotationList.Length() == 1)
		return static_cast<TCine_Orientation*>(*m_aCineLocalRotationList.Begin())->GetOrientation();
// FUNCTION: SHH 0x107adb00 ?IsValidType@TCineInstantEventList@@UAE_NH@Z
	TVector vReturn = m_aCineLocalRotationList.GetRotation(GetElapseTime(fTime));
	return vReturn;
}
// FUNCTION: SHH 0x107adb50 ?GetName@TCineInstantEventList@@UAEPBDXZ
TVector TCinematic::GetScale(float fTime) // FUNCTION: SHH 0x107aa6f0
{
	if (m_noScalePresent)
		return NOSCALE;
	int nLength = m_aCineScaleList.Length();
	if (nLength == 1)
	{
		TVector ret = static_cast<TCine_Scale*>(*m_aCineScaleList.Begin())->GetScale();
		m_noScalePresent = ret.Compare(NOSCALE, 0.001f);
		return ret;
	}
	else if (nLength == 0)
	{
		m_noScalePresent = true;
		return NOSCALE;
	}
	return m_aCineScaleList.GetScale(GetElapseTime(fTime));
}
// FUNCTION: SHH 0x107adb70 ?IsValidType@TCineScrollingTextureDiffusePositionList@@UAE_NH@Z
float TCinematic::GetFOV(float fTime) // FUNCTION: SHH 0x107aa8a0
{
	return m_aCineFOVList.GetFOV(GetElapseTime(fTime));
}
// FUNCTION: SHH 0x107adb90 ?GetName@TCineScrollingTextureDiffusePositionList@@UAEPBDXZ
float TCinematic::GetTimeScale(float fTime) // FUNCTION: SHH 0x107aa8e0
{
	return m_aCineTimeScaleList.GetTimeScale(GetElapseTime(fTime));
}
// FUNCTION: SHH 0x107adbb0 ?IsValidType@TCineScrollingTextureDiffuseRotationList@@UAE_NH@Z
TRGBA TCinematic::GetFade(float fTime) // FUNCTION: SHH 0x107aa920
{
	return m_aCineFadeList.GetFade(GetElapseTime(fTime));
}
// FUNCTION: SHH 0x107adbd0 ?GetName@TCineScrollingTextureDiffuseRotationList@@UAEPBDXZ
float TCinematic::GetAlpha(float fTime) // FUNCTION: SHH 0x107aa960
{
	return m_aCineAlphaList.GetAlpha(GetElapseTime(fTime));
}
// FUNCTION: SHH 0x107adbf0 ?IsValidType@TCineScrollingTextureDiffuseScaleList@@UAE_NH@Z
float TCinematic::GetTimeFromClosestPosition(const TVector& pos) // FUNCTION: SHH 0x107aa9a0
{
	return m_aCinePositionList.GetTimeFromClosestPosition(pos);
}
// FUNCTION: SHH 0x107adc10 ?GetName@TCineScrollingTextureDiffuseScaleList@@UAEPBDXZ
float TCinematic::GetTimeFromClosestPosition(const TVector& pos, float SearchPasses) // FUNCTION: SHH 0x107aa9c0
{
	return m_aCinePositionList.GetTimeFromClosestPosition(pos, SearchPasses);
}
// FUNCTION: SHH 0x107adc30 ?IsValidType@TCineScrollingTextureSpecularPositionList@@UAE_NH@Z
void TCinematic::SetPivot(const TVector& vPivot) // FUNCTION: SHH 0x107aa9f0
{
	m_vPivot = vPivot;
}
// FUNCTION: SHH 0x107adc50 ?GetName@TCineScrollingTextureSpecularPositionList@@UAEPBDXZ
TMatrix4 TCinematic::GetParentMatrix(float fTime) // FUNCTION: SHH 0x107aaa20
{
	IObject* pParent = m_pCineEventData->m_pObject->Hier_GetParent();
// FUNCTION: SHH 0x107adc70 ?IsValidType@TCineScrollingTextureSpecularRotationList@@UAE_NH@Z
	if (pParent)
	{
		float fParentTime = pParent->Cine_GetTime();
// FUNCTION: SHH 0x107add10 ?GetName@TCineScrollingTextureNormalPositionList@@UAEPBDXZ
		if (m_pCineEventData->m_fLastParentTime != fParentTime || TGO::RunningEditor())
		{
			m_pCineEventData->m_tmLastParent = pParent->Mtx_GetKeyframeHierarchyRelative(fParentTime, 0);
			m_pCineEventData->m_fLastParentTime = fParentTime;
		}
	}
// FUNCTION: SHH 0x107add30 ?IsValidType@TCineScrollingTextureNormalRotationList@@UAE_NH@Z
	return m_pCineEventData->m_tmLastParent;
}
// FUNCTION: SHH 0x107add50 ?GetName@TCineScrollingTextureNormalRotationList@@UAEPBDXZ
TMatrix4 TCinematic::Mtx_GetLocal(float fTime) // FUNCTION: SHH 0x107aab00
{
	if (m_isLocalIdentity)
		return TMatrix4::IDENTITY;
// FUNCTION: SHH 0x107add70 ?IsValidType@TCineScrollingTextureNormalScaleList@@UAE_NH@Z
	TMatrix4 tm(true);
	tm.InsertScale(GetScale(fTime));
	m_isLocalIdentity = m_noScalePresent;
// FUNCTION: SHH 0x107add90 ?GetName@TCineScrollingTextureNormalScaleList@@UAEPBDXZ
	return tm;
}
// FUNCTION: SHH 0x107addb0 ?IsValidType@TCineScrollingTextureAlphaPositionList@@UAE_NH@Z
inline TVector TMatrix4x4::operator*(const TVector& vec) const // FUNCTION: SHH 0x107ad900
{
	return TVector(
		rx.x * vec.x + ry.x * vec.y + rz.x * vec.z + rl.x,
		rx.y * vec.x + ry.y * vec.y + rz.y * vec.z + rl.y,
		rx.z * vec.x + ry.z * vec.y + rz.z * vec.z + rl.z);
}
// FUNCTION: SHH 0x107addd0 ?GetName@TCineScrollingTextureAlphaPositionList@@UAEPBDXZ
// FUNCTION: SHH 0x107addf0 ?IsValidType@TCineScrollingTextureAlphaRotationList@@UAE_NH@Z
// FUNCTION: SHH 0x107ade10 ?GetName@TCineScrollingTextureAlphaRotationList@@UAEPBDXZ
// FUNCTION: SHH 0x107ade30 ?IsValidType@TCineScrollingTextureAlphaScaleList@@UAE_NH@Z
// FUNCTION: SHH 0x107ade50 ?GetName@TCineScrollingTextureAlphaScaleList@@UAEPBDXZ
// FUNCTION: SHH 0x107ae690 ??1TCineFadeList@@UAE@XZ
// FUNCTION: SHH 0x107ae6b0 ?IsValidType@TCineAnimationTriggerList@@UAE_NH@Z
// FUNCTION: SHH 0x107ae6d0 ?GetName@TCineAnimationTriggerList@@UAEPBDXZ
// FUNCTION: SHH 0x107ae6f0 ??_ETCineAnimationTriggerList@@UAEPAXI@Z
// FUNCTION: SHH 0x107b0230 ?OnHeapSwitch@?$TArray@PAUTCineList@@@@UAEXXZ
// FUNCTION: SHH 0x107b0270 ?OnHeapReset@?$TArray@PAUTCineList@@@@UAEXXZ
TMatrix4 TCinematic::Mtx_GetKeyframeRelative(float fTime) // FUNCTION: SHH 0x107aaba0
{
	TMatrix4 tmReturn(true);
	tmReturn.rl = -(m_vPivot + m_pCineEventData->m_tmInitial.rl);
	TVector vRotation = GetLocalRotation(fTime);
	if (vRotation.IsNonZero())
	{
		if (vRotation.x != 0.0)
			ApplyRotationToMatrix(tmReturn, m_pCineEventData->m_tmInitial.rx.Normal(), vRotation.x * 0.017453292f);
		if (vRotation.y != 0.0)
			ApplyRotationToMatrix(tmReturn, m_pCineEventData->m_tmInitial.ry.Normal(), vRotation.y * 0.017453292f);
		if (vRotation.z != 0.0)
			ApplyRotationToMatrix(tmReturn, m_pCineEventData->m_tmInitial.rz.Normal(), vRotation.z * 0.017453292f);
	}
	vRotation = GetRotation(fTime);
	if (vRotation.IsNonZero())
		ApplyRotationAnglesToMatrix(tmReturn, vRotation);
	if (m_aCinePositionList.CanSkip())
		tmReturn.rl += m_vPivot + m_pCineEventData->m_tmInitial.rl;
	else
		tmReturn.rl += m_vPivot + m_pCineEventData->m_tmInitial.rl + GetPosition(fTime);
	if (GetOwner()->Hier_GetParent())
		tmReturn *= GetParentMatrix(fTime);
	return tmReturn;
}
// FUNCTION: SHH 0x107b0330 ?Add@?$TArray@PAUTCineList@@@@QAEHABQAUTCineList@@@Z
TVector TCinematic::GetAnimationPivot(float fTime) // FUNCTION: SHH 0x107ab130
{
	return GetParentMatrix(fTime) * (m_pCineEventData->m_tmInitial.rl + m_vPivot + GetPosition(fTime));
}
// FUNCTION: SHH 0x107b0490 ?Remove@?$TArray@PAUTCineList@@@@QAE_NH@Z
bool TCinematic::IsTransformationApplicable() // FUNCTION: SHH 0x107ab210
{
	return m_pCineEventData->m_pObject->Hier_GetParent() || !m_aCinePositionList.IsEmpty()
		|| !m_aCineOrientationList.IsEmpty() || !m_aCineScaleList.IsEmpty();
}
// FUNCTION: SHH 0x107b0500 ??_E?$TArray@PAUTCineList@@@@UAEPAXI@Z
CINE_UPDATEMODE TCinematic::GetTranslationUpdateMode() // FUNCTION: SHH 0x107ab2a0
{
	CINE_UPDATEMODE mode = CINE_UPDATEMODE_LOCKED;
	if (!TGO::Cine_IsCutsceneSkipping())
	{
		TCineList::TEventIterator it = m_aCinePositionList.GetLastEvent(GetTime());
		if (it != m_aCinePositionList.End())
		{
			TCine_Position* pPosition = static_cast<TCine_Position*>(*it);
			if (pPosition)
				mode = static_cast<CINE_UPDATEMODE>(pPosition->m_nUpdateMode);
		}
	}
	return mode;
}
// FUNCTION: SHH 0x107b0540 ?Reset@?$TArray@PAUT_Keyframe@@@@QAEXXZ
CINE_UPDATEMODE TCinematic::GetOrientationUpdateMode() // FUNCTION: SHH 0x107ab330
{
	CINE_UPDATEMODE mode = CINE_UPDATEMODE_LOCKED;
	TCineList::TEventIterator it = m_aCineOrientationList.GetLastEvent(GetTime());
	if (it != m_aCineOrientationList.End())
	{
		TCine_Rotation* pRotation = rtti_cast<TCine_Rotation>(*it);
		if (pRotation)
			mode = static_cast<CINE_UPDATEMODE>(pRotation->m_nUpdateMode);
	}
	return mode;
}
// FUNCTION: SHH 0x107b0840 ?At@?$TArray@PAUTCineList@@@@QAEAAPAUTCineList@@H@Z
void TCinematic::OnPropChanged() // FUNCTION: SHH 0x107ab3c0
{
	for (int ii = 0, iTotal = m_aCineListList.Length(); ii < iTotal; ++ii)
	{
		TCineList* pCineList = m_aCineListList[ii];
		if (pCineList)
		{
			for (TCineList::TEventIterator iEvent = pCineList->Begin(); iEvent != pCineList->End(); ++iEvent)
			{
				(*iEvent)->OnPropChanged(this);
			}
		}
	}
// FUNCTION: SHH 0x107b0930 ?At@?$TArray@PAUTCineList@@@@QBEABQAUTCineList@@H@Z
}
// FUNCTION: SHH 0x107b0a20 ?Erase@?$TArray@PAUTCineList@@@@QAEXPAPAUTCineList@@0@Z
TArchive& operator<<(TArchive& aArchive, TCinematic*& pCinematic) // FUNCTION: SHH 0x107ab480
{
	if (aArchive.IsReading())
	{
		pCinematic = new TCinematic;
	}
// FUNCTION: SHH 0x107b0b00 ?Expand@?$TArray@PAUTCineList@@@@AAEXH@Z
	pCinematic->Serialize(aArchive);
	return aArchive;
}