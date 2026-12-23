#include "../../StdAudioCue.h"
#include "../../StdAudioEvent.h"
#include "StdAudioContext.h"
#include <TXMLPropertyFormatter.hpp>
#include "StdAudioDebug.h"
#include "StdAudioLockAuto.h"
#include "../../../Standard/StdMemory.h"
#include "../../StdAudioFilter.h"


















// Starts without a parent and with nothing playing. The fermata flag is on, so the timeline stops its remaining
// children when its last sound ends.
StdAudio::StdAudioTimeline::StdAudioTimeline() // FUNCTION: SHH 0x10c628e0
{
	m_pgNowPlaying = 0;
	m_nPlayRefCount = 0;
	m_idParent = 0;
	m_pParent = 0;
	m_bFermata = true;
	m_pFavoriteChild = 0;
	m_pfCompletionCallback = 0;
	m_Size = sizeof(StdAudioTimeline);
	m_Type = SA_ITEM_TIMELINE;
}
StdAudio::StdAudioTimeline::~StdAudioTimeline() // FUNCTION: SHH 0x10c62960
{

}
// Returns true, since a timeline is expected to contain sounds.
bool StdAudio::StdAudioTimeline::DoesProduceSound() // FUNCTION: SHH 0x10c62980
{
	return true;
}
// Serializes the group, the parent's id and the fermata flag.
void StdAudio::StdAudioTimeline::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c62990
{
	StdAudioGroup::XML_Serialize(f);
	f.XML_Attr("ParentID", reinterpret_cast<unsigned int&>(m_idParent));
	f.XML_Attr("Fermata", m_bFermata);
}
// Returns the position of the favorite child (the sounding child that last got an event) or SA_TIME_UNKNOWN.
double StdAudio::StdAudioTimeline::GetOffset() // FUNCTION: SHH 0x10c629e0
{
	if (!m_pFavoriteChild)
		return SA_TIME_UNKNOWN;

	return m_pFavoriteChild->GetOffset();
}
// Returns the length of the favorite child, or SA_TIME_UNKNOWN when there is none.
double StdAudio::StdAudioTimeline::GetLength() // FUNCTION: SHH 0x10c62a20
{
	if (!m_pFavoriteChild)
		return SA_TIME_UNKNOWN;

	return m_pFavoriteChild->GetLength();
}
// Returns whether the favorite child is playing, or false when there is none.
bool StdAudio::StdAudioTimeline::IsPlaying() // FUNCTION: SHH 0x10c62a60
{
	if (!m_pFavoriteChild)
		return false;

	return m_pFavoriteChild->IsPlaying();
}
// Returns whether the favorite child is prerolling, or false when there is none.
bool StdAudio::StdAudioTimeline::IsPrerolling() // FUNCTION: SHH 0x10c62a90
{
	if (!m_pFavoriteChild)
		return false;

	return m_pFavoriteChild->IsPrerolling();
}
// Returns whether the favorite child is paused, or false when there is none.
bool StdAudio::StdAudioTimeline::IsPaused() // FUNCTION: SHH 0x10c62ac0
{
	if (!m_pFavoriteChild)
		return false;

	return m_pFavoriteChild->IsPaused();
}
// Returns true if no events are waiting and the favorite child, if there is one, is stopped.
bool StdAudio::StdAudioTimeline::IsStopped() // FUNCTION: SHH 0x10c62af0
{
	if (HasEventsPending())
		return false;
	if (!m_pFavoriteChild)
		return true;
	return m_pFavoriteChild->IsStopped();






}
// Sets whether the end of the last sound also stops the remaining children. Returns the new setting.
bool StdAudio::StdAudioTimeline::SetFermata(bool bFermata) // FUNCTION: SHH 0x10c62b40
{
	m_bFermata = bFermata;
	return bFermata;

}
// Attaches all children, then the timeline itself.
StdAudio::SA_ERROR StdAudio::StdAudioTimeline::Attach() // FUNCTION: SHH 0x10c62b60
{
	return StdAudioGroup::Attach();
}
// Forgets the favorite child and detaches all children.
StdAudio::SA_ERROR StdAudio::StdAudioTimeline::Detach() // FUNCTION: SHH 0x10c62b80
{
	m_pFavoriteChild = 0;
	return StdAudioGroup::Detach();
}
// Deletes all children and what depends on them, but stops at a child that can only be deleted later.
StdAudio::SA_ERROR StdAudio::StdAudioTimeline::DeleteDependents() // FUNCTION: SHH 0x10c62ba0
{
	return StdAudioGroup::DeleteDependents();
}
// Sends a copy of the event to every child, then queues the event for the timeline itself.
StdAudio::SA_ERROR StdAudio::StdAudioTimeline::EnqueueEvent(StdAudio::StdAudioEvent& theEvent) // FUNCTION: SHH 0x10c62bc0
{
	SA_ERROR result = EnqueueEventToChildren(theEvent);
	if (IsError(result))
		return result;

	return StdAudioProcess::EnqueueEvent(theEvent);








}

// Sends a copy of the event to every child and becomes their parent; attaches the timeline first if needed. The
// last child that produces sound becomes the favorite child.
StdAudio::SA_ERROR StdAudio::StdAudioTimeline::EnqueueEventToChildren(StdAudio::StdAudioEvent& theEvent) // FUNCTION: SHH 0x10c62c10
{
	if (!m_bIsAttached)
	{
		SA_ERROR result = Attach();
		if (IsError(result))
			return result;
	}

	unsigned int nLength = LengthLockless();
	if (!nLength)
		return SA_ERROR_OK;

	int id;
	SA_ERROR result;
	for (unsigned int t = 0; t < nLength; ++t)
	{
		id = GetLockless(t);
		StdAudioProcess* pProcess = LockTurn<StdAudioProcess>(id);
		if (IsError(pProcess))
			return SA_ERROR_EVENT_GROUP_FULL;

		StdAudioEvent* pNewEvent = m_pContext->GetFreeEvent();
		if (IsError(pNewEvent))
		{
			pProcess->Unlock();








			STDAUDIO_DEBUG("Timeline cannot get free event to duplicate for children");
			return SA_ERROR_EVENT_GROUP_FULL;
		}

		pNewEvent->m_bActive = theEvent.m_bActive;
		pNewEvent->m_Callback = theEvent.m_Callback;
		pNewEvent->m_CallbackParameter = theEvent.m_CallbackParameter;
		pNewEvent->m_DispatchTime = theEvent.m_DispatchTime;
		pNewEvent->m_EventType = theEvent.m_EventType;
		pNewEvent->m_Process = theEvent.m_Process;
		result = pProcess->EnqueueEvent(*pNewEvent);
		pProcess->SetParent(this);
		if (pProcess->DoesProduceSound())
			m_pFavoriteChild = static_cast<StdAudioTimeline*>(pProcess);
		pProcess->Unlock();

		if (IsError(result))
			break;
	}
	return result;
}























// Sets the timeline whose playlist this one joins when it starts and leaves when it stops.
StdAudio::SA_ERROR StdAudio::StdAudioTimeline::SetParent(StdAudio::StdAudioProcess* pParent) // FUNCTION: SHH 0x10c62e10
{
	m_pParent = static_cast<StdAudioTimeline*>(pParent);
	return SA_ERROR_OK;
}
StdAudio::StdAudioProcess* StdAudio::StdAudioTimeline::GetParent() // FUNCTION: SHH 0x10c62e30
{
	return m_pParent;
}
StdAudio::SA_ERROR StdAudio::StdAudioTimeline::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c62e50
{
	switch (pCurrentEvent->m_EventType)
	{
		case SA_EVENT_START:
			if (m_pParent)
				m_pParent->InsertToPlaylist(m_Id, this);
			break;
		case SA_EVENT_STOP:
			if (m_pParent)
				m_pParent->RemoveFromPlaylist(m_Id, this);
			break;
		default:
			return SA_WARNING_UNKNOWN_EVENT_TYPE;
	}
	return StdAudioProcess::ProcessEvent(pCurrentEvent);
}
StdAudio::SA_ERROR StdAudio::StdAudioTimeline::InsertToPlaylist(int id, StdAudio::StdAudioProcess* pProcess) // FUNCTION: SHH 0x10c62ef0
{
	SA_ERROR eResult;
	{
		StdAudioLockAuto autoLock(m_pContext->GetTimelineCreationLock());
		if (!m_pgNowPlaying)
		{
			Mem_PushCategory("Timeline group", MEMORYGROUP_AUDIO);
			m_pgNowPlaying = new StdAudioGroup;
			Mem_PopCategory("Timeline group");
			m_pgNowPlaying->Lock();
			m_pgNowPlaying->m_bSerializeInContext = false;
			if (m_pgNowPlaying->m_pContext != m_pContext)
				STDAUDIO_DEBUG("Timeline group inserted into wrong context!");
			InsertToPossessions(m_pgNowPlaying->m_Id);
			m_pgNowPlaying->Unlock();
		}
	}
	if (m_pgNowPlaying->m_Type != SA_ITEM_GROUP)
	{






		STDAUDIO_DEBUG("Timeline group suddenly became an incorrect type!");
		return SA_ERROR_EVENT_GROUP_FULL;
	}
	{
		StdAudioLockAuto autoLock(m_pgNowPlaying->m_Lock);
		if (m_pgNowPlaying->ContainsLockless(id))
			return SA_ERROR_OK;
	}
	while ((eResult = m_pgNowPlaying->Insert(id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	if (pProcess && pProcess->DoesProduceSound())
		++m_nPlayRefCount;
	return eResult;
}


























// Queues a stop event for each child except the given one, then for itself. Does nothing without children.
StdAudio::SA_ERROR StdAudio::StdAudioTimeline::StopAllExcept(int exceptId) // FUNCTION: SHH 0x10c63140
{
	int id;
	StdAudioEvent* pEvent;
	SA_ERROR result;
	unsigned int nLength = LengthLockless();
	if (!nLength)
		return SA_ERROR_OK;

	for (unsigned int t = 0; t < nLength; ++t)
	{
		id = GetLockless(t);
		if (id == exceptId)
			continue;

		StdAudioProcess* pProcess = LockTurn<StdAudioProcess>(id);
		if (IsError(pProcess))
			return SA_ERROR_EVENT_GROUP_FULL;
		StdAudioEvent* pNewEvent = m_pContext->GetFreeEvent();
		if (IsError(pNewEvent))
		{
			pProcess->Unlock();
			STDAUDIO_DEBUG("Timeline cannot get free event to duplicate for children");
			return SA_ERROR_EVENT_GROUP_FULL;
		}

		pNewEvent->m_bActive = true;
		pNewEvent->m_Callback = 0;
		pNewEvent->m_CallbackParameter = 0;
		pNewEvent->m_EventType = SA_EVENT_STOP;
		pNewEvent->m_Process = m_Id;
		result = pProcess->EnqueueEvent(*pNewEvent);
		pProcess->Unlock();
		if (IsError(result))
			break;
	}

	pEvent = m_pContext->GetFreeEvent();
	if (IsError(pEvent))
		return SA_ERROR_OUT_OF_EVENTS;
	pEvent->m_EventType = SA_EVENT_STOP;
	StdAudioProcess::EnqueueEvent(*pEvent);
	return SA_ERROR_OK;
}












// Takes a child that has stopped off the playlist. If it was the last one that produces sound and the fermata
// flag is on, stops all other children and calls the completion callback.
StdAudio::SA_ERROR StdAudio::StdAudioTimeline::RemoveFromPlaylist(int id, StdAudio::StdAudioProcess* pProcess) // FUNCTION: SHH 0x10c63300
{
	SA_ERROR eResult;
	if (!m_pgNowPlaying)
	{
		STDAUDIO_DEBUG("Tried to remove from nonexistent playlist");
		return SA_ERROR_CANNOT_LOCK;
	}

	{
		StdAudioLockAuto autoLock(m_pgNowPlaying->m_Lock);
		if (!m_pgNowPlaying->ContainsLockless(id))
			return SA_ERROR_OK;
	}
	while ((eResult = m_pgNowPlaying->Remove(id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();

	if (pProcess && pProcess->DoesProduceSound())
	{
		--m_nPlayRefCount;
		if (!m_nPlayRefCount && m_bFermata)
		{
			StopAllExcept(id);
			if (m_pfCompletionCallback)
				return m_pfCompletionCallback(this);
		}
	}

	if (m_nPlayRefCount < 0 || static_cast<unsigned int>(m_nPlayRefCount) > 0x100000)
















		STDAUDIO_DEBUG("Insane play ref count");
	return eResult;
}



















// Sets the function to call when the last sound of the timeline has ended. It is only called while the fermata
// flag is on.
StdAudio::SA_ERROR StdAudio::StdAudioTimeline::SetCompletionCallback(StdAudio::SA_ERROR (*pfCompletionCallback)(StdAudio::StdAudioTimeline*)) // FUNCTION: SHH 0x10c634c0
{
	m_pfCompletionCallback = pfCompletionCallback;
	return SA_ERROR_OK;

}
// Returns the function that is called when the last sound of the timeline has ended, or 0.
StdAudio::SA_ERROR (*StdAudio::StdAudioTimeline::GetCompletionCallback())(StdAudio::StdAudioTimeline*) // FUNCTION: SHH 0x10c634e0
{
	return m_pfCompletionCallback;
}
// Adds the cues on the playlist to the list; cues that are locked at the moment are left out.
void StdAudio::StdAudioTimeline::GetPlayingCues(StdAudio::StdAudioArray<StdAudio::StdAudioCue *>& cueList) // FUNCTION: SHH 0x10c63500
{
	if (!m_pgNowPlaying)
		return;
	if (IsError(m_pgNowPlaying->Lock()))
		return;

	unsigned int length = m_pgNowPlaying->LengthLockless();
	StdAudioItem* pItem;
	for (unsigned int i = 0; i < length; ++i)
	{
		pItem = Lock<StdAudioItem>(m_pgNowPlaying->GetLockless(i));
		if (!IsError(pItem))
		{
			if (pItem->m_Type == SA_ITEM_CUE)
				cueList.Add(static_cast<StdAudioCue*>(pItem));
			pItem->Unlock();
		}
	}
	m_pgNowPlaying->Unlock();









}







// Compiler-generated in this object:
// FUNCTION: SHH 0x10c63a90 ??_GStdAudioTimeline@StdAudio@@UAEPAXI@Z
