#include "../../StdAudioCue.h"
#include "../../StdAudioEvent.h"
#include "../../StdAudioContext.h"
#include <TXMLPropertyFormatter.hpp>
#include "StdAudioDebug.h"
#include "StdAudioLockAuto.h"
#include "../../../Standard/StdMemory.h"
#include "../../StdAudioFilter.h"
namespace
{
// Inferred name for the time returned when no child is playing.
const double s_UnknownTime = -1.0;
}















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

bool StdAudio::StdAudioTimeline::DoesProduceSound() // FUNCTION: SHH 0x10c62980
{
	return true;
}

void StdAudio::StdAudioTimeline::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c62990
{
	StdAudioGroup::XML_Serialize(f);
	f.XML_Attr("ParentID", reinterpret_cast<unsigned int&>(m_idParent));
	f.XML_Attr("Fermata", m_bFermata);
}

double StdAudio::StdAudioTimeline::GetOffset() // FUNCTION: SHH 0x10c629e0
{
	if (!m_pFavoriteChild)
		return s_UnknownTime;

	return m_pFavoriteChild->GetOffset();
}

double StdAudio::StdAudioTimeline::GetLength() // FUNCTION: SHH 0x10c62a20
{
	if (!m_pFavoriteChild)
		return s_UnknownTime;

	return m_pFavoriteChild->GetLength();
}

bool StdAudio::StdAudioTimeline::IsPlaying() // FUNCTION: SHH 0x10c62a60
{
	if (!m_pFavoriteChild)
		return false;

	return m_pFavoriteChild->IsPlaying();
}

bool StdAudio::StdAudioTimeline::IsPrerolling() // FUNCTION: SHH 0x10c62a90
{
	if (!m_pFavoriteChild)
		return false;

	return m_pFavoriteChild->IsPrerolling();
}

bool StdAudio::StdAudioTimeline::IsPaused() // FUNCTION: SHH 0x10c62ac0
{
	if (!m_pFavoriteChild)
		return false;

	return m_pFavoriteChild->IsPaused();
}

bool StdAudio::StdAudioTimeline::IsStopped() // FUNCTION: SHH 0x10c62af0
{
	if (HasEventsPending())
		return false;
	if (!m_pFavoriteChild)
		return true;
	return m_pFavoriteChild->IsStopped();






}

bool StdAudio::StdAudioTimeline::SetFermata(bool bFermata) // FUNCTION: SHH 0x10c62b40
{
	m_bFermata = bFermata;
	return bFermata;

}

StdAudio::SA_ERROR StdAudio::StdAudioTimeline::Attach() // FUNCTION: SHH 0x10c62b60
{
	return StdAudioGroup::Attach();
}

StdAudio::SA_ERROR StdAudio::StdAudioTimeline::Detach() // FUNCTION: SHH 0x10c62b80
{
	m_pFavoriteChild = 0;
	return StdAudioGroup::Detach();
}






StdAudio::SA_ERROR StdAudio::StdAudioTimeline::EnqueueEvent(StdAudio::StdAudioEvent& theEvent) // FUNCTION: SHH 0x10c62bc0
{
	SA_ERROR result = EnqueueEventToChildren(theEvent);
	if (IsError(result))
		return result;

	return StdAudioProcess::EnqueueEvent(theEvent);








}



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





















StdAudio::SA_ERROR StdAudio::StdAudioTimeline::SetCompletionCallback(StdAudio::SA_ERROR (*pfCompletionCallback)(StdAudio::StdAudioTimeline*)) // FUNCTION: SHH 0x10c634c0
{
	m_pfCompletionCallback = pfCompletionCallback;
	return SA_ERROR_OK;

}

StdAudio::SA_ERROR (*StdAudio::StdAudioTimeline::GetCompletionCallback())(StdAudio::StdAudioTimeline*) // FUNCTION: SHH 0x10c634e0
{
	return m_pfCompletionCallback;
}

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

StdAudio::SA_ERROR StdAudio::StdAudioTimeline::DeleteDependents() // FUNCTION: SHH 0x10c62ba0
{
	return StdAudioGroup::DeleteDependents();
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c63a90 ??_GStdAudioTimeline@StdAudio@@UAEPAXI@Z
