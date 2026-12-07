#include "Slayer/Standard/TXMLPropertyFormatter.h"
#include "../../StdAudioContext.h"
#include "../../StdAudioEvent.h"
#include "../../StdAudioPlug.h"
#include "StdAudioLockAuto.h"
#include "StdAudioDebug.h"
#include "StdAudioMemory.h"
using namespace StdAudio;
namespace
{
// Inferred names for the unknown time and default frame count.
const double UNKNOWN_TIME = -1.0;
const unsigned int DEFAULT_PROCESS_FRAMES = 512;
StdAudioString SA_NAME_OUTPUT("Output");
}
#include "../../../Standard/StdMemory.h"
#include "../../StdAudioPatch.h"
#include "XMLDataLoader.hpp"
// include: c:\slayer\PC
StdAudioProcess::StdAudioProcess() // FUNCTION: SHH 0x10c53b40
{
	m_Type = SA_ITEM_PROCESS;
	m_Size = sizeof(StdAudioProcess);
	m_InputPlugs = 0;
	m_OutputPlugs = 0;
	m_EventGroup = 0;
	m_PossessionGroup = 0;
	m_State = SA_PROCESS_STOP;
	m_bIsProcess = true;
	m_bIsAttached = false;
	m_bEventsEnqueuedLastTick.Set(false);
}

StdAudioProcess::~StdAudioProcess() // FUNCTION: SHH 0x10c53c20
{
	while (m_bEventsEnqueuedLastTick.Get())
	{
		StdAudioProcess::ProcessEvents();
		StdAudioRest::Rest();
	}
	if (m_bIsAttached)
		StdAudioProcess::Detach();
	while (m_bEventsEnqueuedLastTick.Get())
	{
		StdAudioProcess::ProcessEvents();
		StdAudioRest::Rest();
	}
	if (m_PossessionGroup)
	{
		StdAudioPossessions* pPossessions = LockTurn<StdAudioPossessions>(m_PossessionGroup);
		if (!IsError(pPossessions))
			delete pPossessions;
	}
}













int StdAudioProcess::MoveToContext(StdAudioContext& context, THashMulti<int>& idHash) // FUNCTION: SHH 0x10c53d50
{
	StdAudioContext* pNewContext = &context;
	StdAudioContext* pOldContext = m_pContext;
	if (pOldContext != pNewContext)
	{
		StdAudioItem::MoveToContext(context, idHash);
		pNewContext->MapUniqueId(m_InputPlugs, idHash);
		pNewContext->MapUniqueId(m_OutputPlugs, idHash);
		pNewContext->MapUniqueId(m_EventGroup, idHash);
		if (m_PossessionGroup)
		{
			StdAudioPossessions* pPossessions = pOldContext->LockTurn<StdAudioPossessions>(m_PossessionGroup);
			if (!IsError(pPossessions))
			{
				pPossessions->Unlock();
				m_PossessionGroup = pPossessions->MoveToContext(context, idHash);
			}
		}
	}
	return m_Id;
}












SA_ERROR StdAudioProcess::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c53e40
{
	return SA_ERROR_OK;
}


SA_ERROR StdAudioProcess::ChangeImpedance(SA_PATCH_MAJOR_TYPE* pMajorType, StdAudioPatchMinorType* pMinorType) // FUNCTION: SHH 0x10c53e50
{
	return SA_ERROR_OK;
}
SA_ERROR StdAudioProcess::EnqueueEvent(StdAudioEvent& theEvent) // FUNCTION: SHH 0x10c53e60
{
	if (!m_bIsProcess)
	{
		STDAUDIO_DEBUG("Attempting to enqueue event to item; releasing event");
		m_pContext->ReleaseEvent(&theEvent);
		return SA_ERROR_OK;
	}


	// NOTE: The temporary releases the creation lock before the group check.
	StdAudioLockAuto(m_pContext->GetEventQueueCreationLock());
	if (!m_EventGroup)
	{
		Mem_PushCategory("Event queue", MEMORYGROUP_AUDIO);
		StdAudioGroup* pEventGroup = new StdAudioGroup;
		Mem_PopCategory("Event queue");
		pEventGroup->Lock();
		pEventGroup->m_bIsProcess = false;
		pEventGroup->m_bSerializeInContext = false;
		InsertToPossessions(pEventGroup->m_Id);
		m_EventGroup = pEventGroup->m_Id;
		pEventGroup->Unlock();
	}

	theEvent.m_Process = m_Id;
	StdAudioGroup* pEventGroup = 0;
	pEventGroup = LockTurn<StdAudioGroup>(m_EventGroup);
	if (IsError(pEventGroup))
	{



















		STDAUDIO_DEBUG("StdAudio event group failure; request will be dropped");
		return SA_ERROR_EVENT_IN_USE;
	}


	pEventGroup->InsertLockless(theEvent.m_Id);
	if (IsError(m_pContext->InsertToEventsPending(m_Id)))
	{

		STDAUDIO_DEBUG("Could not insert into events pending list");
	}


	m_bEventsEnqueuedLastTick.Set(true);
	theEvent.Unlock();
	pEventGroup->Unlock();
	return SA_ERROR_OK;
}






SA_ERROR StdAudioProcess::DequeueEvent(StdAudioEvent** theEvent) // FUNCTION: SHH 0x10c54100
{
	int idEvent;
	StdAudioGroup* pEventGroup = 0;
	pEventGroup = 0; // NOTE: Retail repeats initialization of the event group pointer.
	StdAudioEvent* pEvent = 0;

	if (!m_EventGroup)
	{
		*theEvent = 0;
		return SA_INFORMATION_NOT_ATTACHED;
	}

	pEventGroup = LockTurn<StdAudioGroup>(m_EventGroup);
	if (IsError(pEventGroup) || pEventGroup->m_Type != SA_ITEM_GROUP)
	{








		STDAUDIO_DEBUG(TString("Event group contention for item %d: processing will be delayed one heartbeat", m_Id).GetBufPtr());
		DumpToDebug();
		*theEvent = 0;
		return SA_WARNING_EVENT_GROUP_BUSY;
	}


	idEvent = pEventGroup->GetFirstLockless();
	if (IsError(idEvent))
	{
		pEventGroup->Unlock();
		*theEvent = 0;
		return static_cast<SA_ERROR>(idEvent);
	}

	pEventGroup->RemoveLockless(idEvent);
	pEvent = LockTurn<StdAudioEvent>(idEvent);
	if (IsError(pEvent))
	{
		pEventGroup->Unlock();
		return SA_ERROR_CANNOT_LOCK;
	}

	*theEvent = pEvent;
	pEventGroup->Unlock();
	return SA_ERROR_OK;
}





SA_ERROR StdAudioProcess::ProcessEvent(StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c542e0
{
	switch (pCurrentEvent->m_EventType)
	{
		case SA_EVENT_START:
			if (m_State == SA_PROCESS_PAUSE)
				m_State = SA_PROCESS_UNPAUSING;
			else
				m_State = SA_PROCESS_PLAY;
			return m_pContext->InsertToPlaylist(m_Id, this);
			break;
		case SA_EVENT_PAUSE:
			m_State = SA_PROCESS_PAUSING;
			break;
		case SA_EVENT_STOP:
			m_State = SA_PROCESS_STOP;
			return m_pContext->RemoveFromPlaylist(m_Id, this);
			break;
		case SA_EVENT_DESTROY:
			break;
		default:
			return SA_WARNING_UNKNOWN_EVENT_TYPE;
	}
	return SA_ERROR_OK;
}








SA_ERROR StdAudioProcess::ProcessEvents() // FUNCTION: SHH 0x10c543c0
{
	StdAudioEvent* pCurrentEvent;
	int result;
	unsigned int nEventsProcessed = 0;
	result = SA_ERROR_OK;

	DequeueEvent(&pCurrentEvent);
	while (pCurrentEvent)
	{
		if (!StdAudioMemory::IsValid(pCurrentEvent))
		{



			STDAUDIO_DEBUG("Invalid event pointer, discarding; memory may be corrupted");
			return SA_ERROR_OUT_OF_EVENTS;
		}


		if (!m_bIsAttached && pCurrentEvent->m_EventType != SA_EVENT_STOP)
		{
			SA_ERROR result = Attach();
			if (IsError(result))
			{





				STDAUDIO_DEBUG(*TString("Couldn't attach for process %d; event discarded", m_Id));
				m_pContext->ReleaseEvent(pCurrentEvent);
				return result;
			}
		}


		// Retail retains an empty switch on m_EventType from diagnostics.
		switch (pCurrentEvent->m_EventType) {}
		result &= ProcessEvent(pCurrentEvent);
		m_pContext->ReleaseEvent(pCurrentEvent);
		++nEventsProcessed;
		DequeueEvent(&pCurrentEvent);
	}

	m_bEventsEnqueuedLastTick.Set(false);
	return static_cast<SA_ERROR>(result);
}














SA_ERROR StdAudioProcess::CreatePossessions() // FUNCTION: SHH 0x10c545b0
{
	return StdAudioItem::CreatePossessions();
}

unsigned int StdAudioProcess::DetermineFramesToProcess(const double& timeToWork) // FUNCTION: SHH 0x10c545d0
{
	return DEFAULT_PROCESS_FRAMES;
}

bool StdAudioProcess::HasEventsPending() // FUNCTION: SHH 0x10c545f0
{
	return m_bEventsEnqueuedLastTick.Get();
}

bool StdAudioProcess::IsPlaying() // FUNCTION: SHH 0x10c54610
{
	return m_State != SA_PROCESS_STOP;
}

bool StdAudioProcess::IsStopped() // FUNCTION: SHH 0x10c54630
{
	return m_State == SA_PROCESS_STOP && !HasEventsPending();
}

SA_ERROR StdAudioProcess::Reset() // FUNCTION: SHH 0x10c54670
{
	return SA_ERROR_OK;
}



unsigned int StdAudioProcess::CountPlugs(int idPlugs) // FUNCTION: SHH 0x10c54680
{
	StdAudioGroup* pGroup = LockTurn<StdAudioGroup>(idPlugs);
	if (IsError(pGroup))
		return 0;

	if (pGroup->m_Type != SA_ITEM_GROUP)
	{







		STDAUDIO_DEBUG("Tried to count the number of plugs in a thing that's not a group!");
		return 0;
	}


	unsigned int nLength = pGroup->LengthLockless();
	pGroup->Unlock();
	return nLength;
}









unsigned int StdAudioProcess::CountInputPlugs() // FUNCTION: SHH 0x10c54730
{
	return CountPlugs(m_InputPlugs);
}

unsigned int StdAudioProcess::CountOutputPlugs() // FUNCTION: SHH 0x10c54760
{
	return CountPlugs(m_OutputPlugs);
}

SA_ERROR StdAudioProcess::GetInputType(SA_PATCH_MAJOR_TYPE** ppMajorType, StdAudioPatchMinorType** ppMinorType) // FUNCTION: SHH 0x10c54790
{
	*ppMajorType = 0;
	*ppMinorType = 0;
	if (CountInputPlugs() != 1)
		return SA_ERROR_CANNOT_ATTACH;
	StdAudioPlug* pPlug = GetFirstPlug(m_InputPlugs);
	if (IsError(pPlug))
		return SA_ERROR_INCORRECT_TYPE;
	*ppMajorType = &pPlug->m_MajorType;
	*ppMinorType = &pPlug->m_MinorType;
	pPlug->Unlock();
	return SA_ERROR_OK;
}








SA_ERROR StdAudioProcess::GetOutputType(SA_PATCH_MAJOR_TYPE** ppMajorType, StdAudioPatchMinorType** ppMinorType) // FUNCTION: SHH 0x10c54820
{
	if (CountOutputPlugs() != 1)
		return SA_ERROR_CANNOT_ATTACH;
	StdAudioPlug* pPlug = GetFirstPlug(m_OutputPlugs);
	if (IsError(pPlug))
		return SA_ERROR_INCORRECT_TYPE;
	*ppMajorType = &pPlug->m_MajorType;
	*ppMinorType = &pPlug->m_MinorType;
	pPlug->Unlock();
	return SA_ERROR_OK;
}






StdAudioPlug* StdAudioProcess::GetFirstPlug(int idPlugs) // FUNCTION: SHH 0x10c548a0
{
	if (idPlugs)
	{
		StdAudioGroup* pGroup = LockTurn<StdAudioGroup>(idPlugs);
		if (IsError(pGroup))
			return reinterpret_cast<StdAudioPlug*>(SA_ERROR_INCORRECT_TYPE);
		int idFirstPlug = pGroup->GetFirstLockless();
		StdAudioPlug* pPlug = LockTurn<StdAudioPlug>(idFirstPlug);
		if (IsError(pPlug))
		{
			pGroup->Unlock();
			return reinterpret_cast<StdAudioPlug*>(SA_ERROR_INCORRECT_TYPE);
		}
		pGroup->Unlock();
		return pPlug;
	}
	return reinterpret_cast<StdAudioPlug*>(SA_ERROR_INCORRECT_TYPE);
}








StdAudioPlug* StdAudioProcess::LockPlug(int idPlugs, unsigned int nPlug) // FUNCTION: SHH 0x10c54960
{
	if (idPlugs)
	{
		int idPlug;
		StdAudioGroup* pGroup = LockTurn<StdAudioGroup>(idPlugs);
		if (IsError(pGroup))
			return reinterpret_cast<StdAudioPlug*>(SA_ERROR_INCORRECT_TYPE);
		idPlug = pGroup->GetLockless(nPlug);
		StdAudioPlug* pPlug = LockTurn<StdAudioPlug>(idPlug);
		pGroup->Unlock();
		return pPlug;
	}
	return reinterpret_cast<StdAudioPlug*>(SA_ERROR_INCORRECT_TYPE);
}












StdAudioPlug* StdAudioProcess::GetNamedPlug(const StdAudioString& sPlugName, const int idPlugs) // FUNCTION: SHH 0x10c54a00
{
	if (!idPlugs)
		return 0;
	StdAudioGroup* pgPlugs = m_pContext->LockTurn<StdAudioGroup>(idPlugs);
	if (IsOK(pgPlugs))
	{
		int idFoundPlug = pgPlugs->Find(sPlugName);
		pgPlugs->Unlock();
		if (IsOK(idFoundPlug))
		{
			StdAudioPlug* pPlug = m_pContext->LockTurn<StdAudioPlug>(idFoundPlug);
			if (IsOK(pPlug))
				return pPlug;
		}
	}
	return 0;
}












SA_ERROR StdAudioProcess::Attach() // FUNCTION: SHH 0x10c54af0
{
	m_bIsAttached = true;
	return SA_ERROR_OK;
}






SA_ERROR StdAudioProcess::AttachToDefaultOutput() // FUNCTION: SHH 0x10c54b10
{
	int idOutput;
	StdAudioSpeaker* pOutput = 0; // NOTE: The PC path resolves the speaker by ID.
	if (!m_pContext)
		return SA_ERROR_CANNOT_ATTACH;
	idOutput = m_pContext->Find("Default Output");
	if (IsError(idOutput))
		return SA_ERROR_CANNOT_ATTACH;
	return AttachTo(idOutput);
}






SA_ERROR StdAudioProcess::Detach() // FUNCTION: SHH 0x10c54bd0
{
	if (!m_bIsAttached)
		return SA_INFORMATION_NOT_ATTACHED;
	Stop();
	ProcessEvents();
	m_bIsAttached = false;
	return SA_ERROR_OK;
}



SA_ERROR StdAudioProcess::AttachTo(int idDownstreamProcess) // FUNCTION: SHH 0x10c54c20
{
	StdAudioPlug* pOutputPlug;
	int idCurrentInputPlug;
	StdAudioProcess* pDownstreamProcess;
	StdAudioPlug* pCurrentInputPlug;
	StdAudioGroup* pInputPlugs;
	unsigned int nLengthInputPlugs;
	SA_ERROR eResult;
	StdAudioGroup* pOutputPlugs;
	int idOutputPlug;

	if (!m_OutputPlugs)
	{
		Mem_PushCategory("Default output plugs", MEMORYGROUP_AUDIO);
		StdAudioGroup* pPlugs = new StdAudioGroup;
		StdAudioPlug* pPlug = new StdAudioPlug;
		Mem_PopCategory("Default output plugs");
		pPlugs->Lock();
		pPlug->Lock();
		InsertToPossessions(pPlug->m_Id);
		InsertToPossessions(pPlugs->m_Id);
		pPlug->SetName(SA_NAME_OUTPUT);
		pPlug->m_Process = m_Id;
		pPlugs->InsertLockless(pPlug->m_Id);
		m_OutputPlugs = pPlugs->m_Id;
		pPlug->Unlock();
		pPlugs->Unlock();
	}

	pOutputPlugs = LockTurn<StdAudioGroup>(m_OutputPlugs);
	if (IsError(pOutputPlugs))
		return SA_ERROR_CANNOT_ATTACH;
	if (!pOutputPlugs->LengthLockless())
	{
		StdAudioPlug* pPlug = new StdAudioPlug;
		pPlug->Lock();
		InsertToPossessions(pPlug->m_Id);
		pPlug->m_Process = m_Id;
		pOutputPlugs->InsertLockless(pPlug->m_Id);
		pPlug->Unlock();
	}

	idOutputPlug = pOutputPlugs->GetFirstLockless();
	if (IsError(idOutputPlug))
	{
		pOutputPlugs->Unlock();
		return SA_ERROR_CANNOT_ATTACH;
	}
	pOutputPlug = LockTurn<StdAudioPlug>(idOutputPlug);
	if (IsError(pOutputPlug))
	{
		pOutputPlugs->Unlock();
		return SA_ERROR_CANNOT_ATTACH;
	}

	pDownstreamProcess = LockTurn<StdAudioProcess>(idDownstreamProcess);
	if (IsError(pDownstreamProcess))
	{
		pOutputPlug->Unlock();
		pOutputPlugs->Unlock();
		return SA_ERROR_CANNOT_ATTACH;
	}
	pDownstreamProcess->Unlock();
	pInputPlugs = LockTurn<StdAudioGroup>(pDownstreamProcess->m_InputPlugs);
	if (IsError(pInputPlugs))
	{
		pOutputPlug->Unlock();
		pOutputPlugs->Unlock();
		return SA_ERROR_CANNOT_ATTACH;
	}
	pInputPlugs->Unlock();

	nLengthInputPlugs = pInputPlugs->LengthLockless();
	for (int t = 0; t < nLengthInputPlugs; ++t)
	{
		idCurrentInputPlug = pInputPlugs->GetLockless(t);
		pCurrentInputPlug = LockTurn<StdAudioPlug>(idCurrentInputPlug);
		pCurrentInputPlug->Unlock();
		if (pCurrentInputPlug->m_bControlDataRate)
			continue;

		eResult = pOutputPlug->ConnectTo(pCurrentInputPlug);
		if (!IsError(eResult))
		{
			pOutputPlug->Unlock();
			pOutputPlugs->Unlock();
			return SA_ERROR_OK;
		}
	}

	pOutputPlug->Unlock();
	pOutputPlugs->Unlock();

















	STDAUDIO_DEBUG(*TString("Attach %d to %d failed", m_Id, idDownstreamProcess));
	return SA_ERROR_CANNOT_ATTACH;
}














template <class T>
T* StdAudioProcess::CacheInputPatch(StdAudioString sPlugName)
{
	if (!m_InputPlugs)
		return 0;

	StdAudioItem* pItem = m_pContext->LockTurn<StdAudioItem>(m_InputPlugs);
	if (!IsError(pItem))
	{
		int idTarget = pItem->Find(sPlugName);
		if (!IsError(idTarget))
		{
			pItem->Unlock();
			StdAudioPlug* pPlug = m_pContext->LockTurn<StdAudioPlug>(idTarget);
			if (!IsError(pPlug))
			{
				if (pPlug->m_Type != SA_ITEM_PLUG)
				{
					pPlug->Unlock();
					return 0;
				}

				T* pPatch = m_pContext->LockTurn<T>(pPlug->m_Patch);
				pPlug->Unlock();
				if (!IsError(pPatch))
				{
					pPatch->Unlock();
					return pPatch;
				}
				return 0;
			}
			return 0;
		}
		pItem->Unlock();
		return 0;
	}
	return 0;
}

template <class T>
T* StdAudioProcess::GetInputPatch()
{
	T* pPatch;
	SA_ERROR eResult;
	if (CountInputPlugs() == 1)
	{
		T* pPatch;
		StdAudioPlug* pPlug = GetFirstPlug(m_InputPlugs);
		if (IsError(pPlug))
			return reinterpret_cast<T*>(SA_ERROR_INCORRECT_TYPE);
		pPatch = LockTurn<T>(pPlug->m_Patch);
		if (IsError(pPatch))
		{
			pPlug->Unlock();
			return reinterpret_cast<T*>(SA_ERROR_INCORRECT_TYPE);
		}
		pPlug->Unlock();
		return pPatch;
	}

	pPatch = CacheInputPatch<T>("Input");
	if (!pPatch)
		return reinterpret_cast<T*>(SA_ERROR_INCORRECT_TYPE);
	while ((eResult = pPatch->Lock()) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	if (IsError(eResult))
		return reinterpret_cast<T*>(eResult);
	return pPatch;
}

template <class T>
T* StdAudioProcess::GetOutputPatch()
{
	T* pPatch;
	StdAudioPlug* pPlug;
	if (CountOutputPlugs() != 1)
		return reinterpret_cast<T*>(SA_ERROR_INCORRECT_TYPE);
	pPlug = GetFirstPlug(m_OutputPlugs);
	if (IsError(pPlug))
		return reinterpret_cast<T*>(SA_ERROR_INCORRECT_TYPE);
	pPatch = LockTurn<T>(pPlug->m_Patch);
	if (IsError(pPatch))
	{
		pPlug->Unlock();
		return reinterpret_cast<T*>(SA_ERROR_INCORRECT_TYPE);
	}
	pPlug->Unlock();
	return pPatch;
}

template StdAudioPatchFloat* StdAudioProcess::CacheInputPatch<StdAudioPatchFloat>(StdAudioString);
template StdAudioPatchByte* StdAudioProcess::CacheInputPatch<StdAudioPatchByte>(StdAudioString);
template StdAudioPatchFloat* StdAudioProcess::GetInputPatch<StdAudioPatchFloat>();
template StdAudioPatchByte* StdAudioProcess::GetInputPatch<StdAudioPatchByte>();
template StdAudioPatchFloat* StdAudioProcess::GetOutputPatch<StdAudioPatchFloat>();
template StdAudioPatchByte* StdAudioProcess::GetOutputPatch<StdAudioPatchByte>();

// FUNCTION: SHH 0x10c56c60 ??$CacheInputPatch@UStdAudioPatchFloat@StdAudio@@@StdAudioProcess@StdAudio@@QAEPAUStdAudioPatchFloat@1@UStdAudioString@1@@Z
// FUNCTION: SHH 0x10c571e0 ??$CacheInputPatch@UStdAudioPatchByte@StdAudio@@@StdAudioProcess@StdAudio@@QAEPAUStdAudioPatchByte@1@UStdAudioString@1@@Z
// FUNCTION: SHH 0x10c567a0 ??$GetInputPatch@UStdAudioPatchFloat@StdAudio@@@StdAudioProcess@StdAudio@@QAEPAUStdAudioPatchFloat@1@XZ
// FUNCTION: SHH 0x10c56910 ??$GetInputPatch@UStdAudioPatchByte@StdAudio@@@StdAudioProcess@StdAudio@@QAEPAUStdAudioPatchByte@1@XZ
// FUNCTION: SHH 0x10c56a80 ??$GetOutputPatch@UStdAudioPatchFloat@StdAudio@@@StdAudioProcess@StdAudio@@QAEPAUStdAudioPatchFloat@1@XZ
// FUNCTION: SHH 0x10c56b70 ??$GetOutputPatch@UStdAudioPatchByte@StdAudio@@@StdAudioProcess@StdAudio@@QAEPAUStdAudioPatchByte@1@XZ






















SA_ERROR StdAudioProcess::Play() // FUNCTION: SHH 0x10c55170
{
	StdAudioEvent* pEvent = m_pContext->GetFreeEvent();
	if (IsOK(pEvent))
	{
		pEvent->m_EventType = SA_EVENT_START;
		EnqueueEvent(*pEvent);
		return SA_ERROR_OK;
	}
	return SA_ERROR_OUT_OF_EVENTS;
}














SA_ERROR StdAudioProcess::Play(const int id) // FUNCTION: SHH 0x10c551d0
{
	return SA_WARNING_NOT_IMPLEMENTED;
}

SA_ERROR StdAudioProcess::Play(const StdAudioString) // FUNCTION: SHH 0x10c551f0
{
	return SA_WARNING_NOT_IMPLEMENTED;
}

SA_ERROR StdAudioProcess::Pause() // FUNCTION: SHH 0x10c55220
{
	if (m_State == SA_PROCESS_PAUSE)
		return SA_ERROR_OK;
	StdAudioEvent* pEvent = m_pContext->GetFreeEvent();
	if (IsError(pEvent))
		return SA_ERROR_OUT_OF_EVENTS;
	pEvent->m_EventType = SA_EVENT_PAUSE;
	EnqueueEvent(*pEvent);
	return SA_ERROR_OK;
}




SA_ERROR StdAudioProcess::Resume() // FUNCTION: SHH 0x10c55290
{
	StdAudioEvent* pEvent = m_pContext->GetFreeEvent();
	if (IsError(pEvent))
		return SA_ERROR_OUT_OF_EVENTS;
	pEvent->m_EventType = SA_EVENT_START;
	EnqueueEvent(*pEvent);
	return SA_ERROR_OK;
}



SA_ERROR StdAudioProcess::Pause(const int id) // FUNCTION: SHH 0x10c552f0
{
	return SA_WARNING_NOT_IMPLEMENTED;
}

SA_ERROR StdAudioProcess::Pause(const StdAudioString) // FUNCTION: SHH 0x10c55310
{
	return SA_WARNING_NOT_IMPLEMENTED;
}

SA_ERROR StdAudioProcess::Stop() // FUNCTION: SHH 0x10c55340
{
	StdAudioEvent* pEvent = m_pContext->GetFreeEvent();
	if (IsError(pEvent))
		return SA_ERROR_OUT_OF_EVENTS;
	pEvent->m_EventType = SA_EVENT_STOP;
	EnqueueEvent(*pEvent);
	return SA_ERROR_OK;
}












SA_ERROR StdAudioProcess::Stop(const int id) // FUNCTION: SHH 0x10c553a0
{
	return SA_WARNING_NOT_IMPLEMENTED;
}

SA_ERROR StdAudioProcess::Stop(const StdAudioString) // FUNCTION: SHH 0x10c553c0
{
	return SA_WARNING_NOT_IMPLEMENTED;
}

SA_ERROR StdAudioProcess::Destroy() // FUNCTION: SHH 0x10c553f0
{
	if (m_pContext)
		return m_pContext->Destroy(m_Id);
	return SA_ERROR_NOT_AN_ITEM;
}


SA_ERROR StdAudioProcess::Halt() // FUNCTION: SHH 0x10c55430
{
	return Detach();
}

SA_ERROR StdAudioProcess::CreatePatches() // FUNCTION: SHH 0x10c55450
{
	return SA_ERROR_OK;
}

SA_ERROR StdAudioProcess::CreatePlugs() // FUNCTION: SHH 0x10c55460
{
	return SA_ERROR_OK;
}

SA_ERROR StdAudioProcess::InsertToPossessions(int idToInsert) // FUNCTION: SHH 0x10c55470
{
	StdAudioPossessions* pgPossessions;
	SA_ERROR eResult;
	if (IsError(idToInsert))
		return SA_ERROR_NOT_AN_ITEM;

	{
		StdAudioLockAuto autoLock(m_pContext->GetPossessionCreationLock());
		if (!m_PossessionGroup)
		{
			Mem_PushCategory("Possessions", MEMORYGROUP_AUDIO);
			StdAudioPossessions* pgPossessions = new StdAudioPossessions;
			Mem_PopCategory("Possessions");
			pgPossessions->Lock();
			m_PossessionGroup = pgPossessions->m_Id;
			pgPossessions->m_bSerializeInContext = false;
			pgPossessions->Unlock();
		}
	}
	pgPossessions = LockTurn<StdAudioPossessions>(m_PossessionGroup);
	if (IsError(pgPossessions))
		return SA_ERROR_CANNOT_LOCK;
	if (pgPossessions->m_Type != SA_ITEM_POSSESSIONS)
	{
		STDAUDIO_DEBUG("Possession group incorrect");
		pgPossessions->Unlock();
		return SA_ERROR_NOT_AN_ITEM;
	}
	if (pgPossessions->ContainsLockless(idToInsert))
	{


		STDAUDIO_DEBUG("Item already exists in possessions, skipping insert");
		pgPossessions->Unlock();
		return SA_ERROR_OK;
	}
	eResult = pgPossessions->InsertLockless(idToInsert);
	if (IsError(eResult))
	{

		STDAUDIO_DEBUG("Cannot insert item into possessions");
		pgPossessions->Unlock();
		return eResult;
	}
	pgPossessions->Unlock();
	return SA_ERROR_OK;
}















SA_ERROR StdAudioProcess::RemoveFromPossessions(int idToRemove) // FUNCTION: SHH 0x10c556f0
{
	StdAudioPossessions* pgPossessions;
	SA_ERROR eResult;
	if (IsError(idToRemove))
		return SA_ERROR_NOT_AN_ITEM;
	if (!m_PossessionGroup)
		return SA_ERROR_NOT_AN_ITEM;
	pgPossessions = LockTurn<StdAudioPossessions>(m_PossessionGroup);
	if (IsError(pgPossessions))
		return SA_ERROR_CANNOT_LOCK;
	if (pgPossessions->m_Type != SA_ITEM_POSSESSIONS)
	{
		STDAUDIO_DEBUG("Possession group incorrect");
		pgPossessions->Unlock();
		return SA_ERROR_NOT_AN_ITEM;
	}
	eResult = pgPossessions->RemoveLockless(idToRemove);
	if (IsError(eResult))
	{

		STDAUDIO_DEBUG("Cannot remove item from possessions");
		pgPossessions->Unlock();
		return eResult;
	}
	pgPossessions->Unlock();
	return SA_ERROR_OK;
}





bool StdAudioProcess::DoesProduceSound() // FUNCTION: SHH 0x10c55850
{
	return false;
}
float StdAudioProcess::GetPlugControlVariable(StdAudioString plugName) const // FUNCTION: SHH 0x10c55860
{
	STDAUDIO_DEBUG(*TString("Unable to find control variable for plug '%s'", *plugName));
	return 0.0f;
}

void StdAudioProcess::SetPlugControlVariable(StdAudioString plugName, float value) // FUNCTION: SHH 0x10c55930
{
	STDAUDIO_DEBUG(*TString("Unable to find control variable for plug '%s'", *plugName));
}













SA_ERROR StdAudioProcess::SetParent(StdAudioProcess* pParent) // FUNCTION: SHH 0x10c559f0
{
	return SA_WARNING_NOT_IMPLEMENTED;
}

StdAudioProcess* StdAudioProcess::GetParent() // FUNCTION: SHH 0x10c55a10
{
	return 0;
}

SA_ERROR StdAudioProcess::BecomeBusProcess() // FUNCTION: SHH 0x10c55a20
{
	return SA_ERROR_OK;
}

void StdAudioProcess::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c55a30
{
	if (!f.XML_IsReading())
		Halt();

	StdAudioItem::XML_Serialize(f);
	f.XML_Attr("InputPlugs", reinterpret_cast<unsigned int&>(m_InputPlugs));
	f.XML_Attr("OutputPlugs", reinterpret_cast<unsigned int&>(m_OutputPlugs));
	f.XML_Attr("PossessionGroup", reinterpret_cast<unsigned int&>(m_PossessionGroup));

	if (m_pContext->GetSerializePossessions() && m_PossessionGroup && !IsError(m_PossessionGroup))
	{
		StdAudioPossessions* pPossessions;
		if (f.XML_IsReading())
		{
			pPossessions = new StdAudioPossessions;
			f.XML_Element("Possessions", *pPossessions, 0, "id");
		}
		else
		{
			pPossessions = LockTurn<StdAudioPossessions>(m_PossessionGroup);
			if (!IsError(pPossessions))
			{
				f.XML_Element("Possessions", *pPossessions, 0, "id");
				pPossessions->Unlock();
			}
		}
	}

	m_bIsAttached = false;
}









double StdAudioProcess::GetOffset() // FUNCTION: SHH 0x10c55c10
{
	return UNKNOWN_TIME;
}

double StdAudioProcess::GetLength() // FUNCTION: SHH 0x10c55c30
{
	return UNKNOWN_TIME;
}
// The map extent also covers the following XML name validator.

// FUNCTION: SHH 0x10c56600 ??_GStdAudioProcess@StdAudio@@UAEPAXI@Z
// Verify the compiler-generated deleting destructor with the process vtable.

// FUNCTION: SHH 0x10c56640 ??$XML_Element@UStdAudioPossessions@StdAudio@@@TXMLPropertyFormatter@@QAEXPBDAAUStdAudioPossessions@StdAudio@@00@Z

template void TXMLPropertyFormatter::XML_Element<StdAudio::StdAudioPossessions>(char const*, StdAudio::StdAudioPossessions&, char const*, char const*);
// Needs the XML formatter element template.

// FUNCTION: SHH 0x10c56f40 ??$XML_Element@UStdAudioPossessions@StdAudio@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUStdAudioPossessions@StdAudio@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<StdAudio::StdAudioPossessions>(TXMLPropertyFormatter&, char const*, StdAudio::StdAudioPossessions&, char const*, char const*);
// Needs the XML text-writer element template.

// FUNCTION: SHH 0x10c55c50 static ValidateName
// Needs the Standard XML name validator at its original header path.
