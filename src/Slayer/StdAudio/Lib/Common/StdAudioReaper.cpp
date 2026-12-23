#include "StdAudioReaper.h"
#include "StdAudioContext.h"
#include "../../StdAudioEvent.h"
#include "StdAudioSpeaker.h"
#include "StdAudioDebug.h"
#include "../PC-Win32/StdAudioClockPCWin32.h"
#include "../../StdAudioFilter.h"












// Sets up the process that deletes audio items later, on the audio thread. It is not saved with the context.
StdAudio::StdAudioReaper::StdAudioReaper() // FUNCTION: SHH 0x10c574c0
{
	m_Type = SA_ITEM_REAPER;
	m_Size = sizeof(StdAudioReaper);
	m_bSerializeInContext = false;
	m_nMaxReap = 4;
}
// Nothing to release beyond the members.
StdAudio::StdAudioReaper::~StdAudioReaper() // FUNCTION: SHH 0x10c57510
{

}
// Deletes the items that are waiting for it. The audio thread calls this on each pass through its loop.
StdAudio::SA_ERROR StdAudio::StdAudioReaper::Reap() // FUNCTION: SHH 0x10c57530
{
	return StdAudioReaper::ProcessEvents();
}
// Returns true if the speaker's buffer queue is less than about 94% full, or if there is no context.
bool StdAudio::StdAudioReaper::IsSpeakerTooHungry() // FUNCTION: SHH 0x10c57550
{
	if (!m_pContext)
		return true;


	return m_pContext->GetDefaultOutput()->GetHunger() < 120;
}
StdAudio::SA_ERROR StdAudio::StdAudioReaper::ProcessEvents() // FUNCTION: SHH 0x10c57590
{
	StdAudioEvent* pCurrentEvent;
	int result;
	unsigned int nEventsProcessed = 0;
	result = SA_ERROR_OK;

	DequeueEvent(&pCurrentEvent);
	while (pCurrentEvent)
	{
		result &= ProcessEvent(pCurrentEvent);
		m_pContext->ReleaseEvent(pCurrentEvent);
		++nEventsProcessed;
		DequeueEvent(&pCurrentEvent);
	}

	m_bEventsEnqueuedLastTick.Set(true);
	m_pContext->ExecutePendingRemovals();
	return static_cast<SA_ERROR>(result);
}





















// Deletes the item that a destroy event names. An item that cannot be locked is only reported and stays alive.
StdAudio::SA_ERROR StdAudio::StdAudioReaper::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c57630
{

	StdAudioItem* pItemToDestroy;
	int idItemToDestroy;
	switch (pCurrentEvent->m_EventType)
	{


	case SA_EVENT_DESTROY:
		{
			StdAudioClock clock;

			float fStartTime = clock.Get(); // The original retains the timing read with capture disabled.
			idItemToDestroy = pCurrentEvent->m_idParameter;

			pItemToDestroy = m_pContext->LockTurn<StdAudioItem>(idItemToDestroy);
			if (IsError(pItemToDestroy)) {
				STDAUDIO_DEBUG(*TString("Could not lock item %d for destruction", idItemToDestroy));
				return StdAudioProcess::ProcessEvent(pCurrentEvent);
			}














			float fEndTime; // the timing capture that reads these is compiled out (the X360 debug build keeps both)
			float fDifference;
			bool bCapturing = false;





















			delete pItemToDestroy;
		}
		break;
	}
	return StdAudioProcess::ProcessEvent(pCurrentEvent);
}
StdAudio::SA_ERROR StdAudio::StdAudioReaper::Destroy(int idItemToDestroy) // FUNCTION: SHH 0x10c577c0
{


	StdAudioEvent* pEvent = m_pContext->GetFreeEvent();
	if (IsOK(pEvent))
	{
		pEvent->m_EventType = SA_EVENT_DESTROY;
		pEvent->m_idParameter = idItemToDestroy;
		EnqueueEvent(*pEvent);
		return SA_ERROR_OK;
	}
	return SA_ERROR_OUT_OF_EVENTS;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c57900 ??_GStdAudioReaper@StdAudio@@UAEPAXI@Z
