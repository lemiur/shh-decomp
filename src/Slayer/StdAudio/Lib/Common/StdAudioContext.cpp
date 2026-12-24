#include "Slayer\Standard\TXMLPropertyFormatter.h"
#include <Slayer\Standard\StdHashMulti.h>
#include "StdAudioContext.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdDynArray.hpp"
#include "StdAudioEvent.h"
#include "StdAudioEventPool.h"
#include "StdAudioFactory.h"
#include "StdAudioLockAuto.h"
#include "StdAudioMemory.h"
#include "StdAudioReaper.h"
#include "StdAudioSpeaker.h"
#include "../../../Standard/StdSimple.h"
#include "../../../Standard/StdMemory.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../Standard/StdTimer.h"
#include "../PC-Win32/StdAudioClockPCWin32.h"
#include "../../StdAudioFilter.h"
// include: c:\slayer\PC
using namespace StdAudio;
// include: c:\slayer\pc\slayer\stdaudio
// GLOBAL: SHH 0x11b7bfc0
StdAudioContext* StdAudio::g_pDefaultStdAudioContext;
namespace {
const int CONTEXT_ID = 0xFF00; const int FIRST_STATIC_ID = 0x10F00;
const int FIRST_DYNAMIC_ID = 0x11F00; const unsigned int NUM_STARTUP_PASSES = 5;
const unsigned int CONTEXT_HASH_DIVISOR = 0x7F80;
}
namespace StdAudio
{
static void* Hash_Allocate(int nSize) // FUNCTION: SHH 0x10c29680 static StdAudio::Hash_Allocate
{
	void* pData = StdAudioMemory::Malloc(nSize);
	return pData;
}


// Gives a hash table's memory back to the audio heap. The size is not needed.
static void Hash_Deallocate(void* pData, int nSize) // FUNCTION: SHH 0x10c296a0 static StdAudio::Hash_Deallocate
{
	StdAudioMemory::Free(pData);
}
}
#include "../360/StdAudioHeart.h"
#include "../PC-Win32/StdAudioSpeakerPCWin32.h"
#include "StdAudioRest.h"

// Creates the speaker and starts the audio thread. The new context becomes the default one.
StdAudioContext::StdAudioContext() // FUNCTION: SHH 0x10c29090
	: m_Benchmarks(0), m_ItemHash(Hash_Allocate, Hash_Deallocate, false),
	m_NameHash(Hash_Allocate, Hash_Deallocate, false), m_pgPendingRemovals(0)
{
	m_pReaper = 0;
	m_Type = SA_ITEM_CONTEXT;
	m_bSerializeInContext = false;
	m_bSerializePossessions = false;
	m_bIsPreCaching.Set(false);
	m_Size = sizeof(StdAudioContext);






	SetAsDefaultContext();






	if (m_pContext)
		m_pContext->Remove(this);
	m_pContext = this;

	m_Id = CONTEXT_ID;
	{
		StdAudioLockAuto lock(m_pContext->m_IdLock);
		m_NextAvailableId = m_Id;
	}
	m_ItemHash.SetDivisor(CONTEXT_HASH_DIVISOR);
	m_NameHash.SetDivisor(CONTEXT_HASH_DIVISOR);


	m_ItemHash.Insert(m_Id, this);
	m_NameHash.Insert(m_Name.GetHash(), m_Id);

	m_pDefaultOutput = 0;



	m_pEventPool = new StdAudioEventPool;

	m_pgHasEventsPending = new StdAudioGroup;
	m_pgHasEventsPending->m_bSerializeInContext = false;


	m_pDefaultOutput = new StdAudioSpeakerPCWin32;











	CreatePossessions();

	if (m_pDefaultOutput)
		m_pDefaultOutput->Play();

	m_pHeart = new StdAudioHeart;




	for (int t = 0; t < NUM_STARTUP_PASSES; t++)
		Heartbeat();


	if (IsError(m_pHeart->Start()))

		STDAUDIO_DEBUG("Error starting heartbeat; sounds will be unavaible");



	for (int t = 0; t < NUM_STARTUP_PASSES; t++)
		StdAudioRest::Rest();

	m_pgPendingRemovals = new StdAudioGroup;


	m_pReaper = new StdAudioReaper;




	{
		StdAudioLockAuto lock(m_pContext->m_IdLock);
		m_NextAvailableId = FIRST_STATIC_ID;
	}

	for (int t = 0; t < NUM_STARTUP_PASSES; t++)
		StdAudioRest::Rest();

	SetFermata(false);
}

#include "../../StdAudioCoder.h"

// Stops the audio thread and deletes the speaker and all items that are still in the context.
StdAudioContext::~StdAudioContext() // FUNCTION: SHH 0x10c296c0
{
	if (m_pHeart)
	{
		delete m_pHeart;
		m_pHeart = 0;
	}

	if (m_pgHasEventsPending)
	{
		m_pgHasEventsPending->Purge();
		delete m_pgHasEventsPending;
		m_pgHasEventsPending = 0;
	}

	if (m_pEventPool)
	{
		delete m_pEventPool;
		m_pEventPool = 0;
	}

	if (!IsError(m_pDefaultOutput))
		delete m_pDefaultOutput;



	if (m_PossessionGroup)
	{
		StdAudioPossessions* pPossessions = LockTurn<StdAudioPossessions>(m_PossessionGroup);
		if (pPossessions)
		{
			pPossessions->Unlock();
			delete pPossessions;
		}
		m_PossessionGroup = 0;
	}





	ExecutePendingRemovals();

	if (m_pgPendingRemovals)
	{




		StdAudioGroup* pOriginalPendingRemovals = m_pgPendingRemovals;
		m_pgPendingRemovals = 0;
		delete m_pgPendingRemovals; // the original deletes the member it has just cleared (R36)
	}

	unsigned int nItems = LengthLockless();
	int idCurrent;
	StdAudioItem* pItem;


	while (LengthLockless())
	{


		idCurrent = GetFirstLockless();
		pItem = LockTurn<StdAudioItem>(idCurrent, 0x4000);
		if (!IsError(pItem) && pItem->m_pContext == this)
		{
			if (pItem->m_bIsProcess)
			{
				StdAudioProcess* pProcess = static_cast<StdAudioProcess*>(pItem);
				pProcess->m_bIsAttached = false;
				pProcess->m_bEventsEnqueuedLastTick.Set(false);
				pProcess->m_State = SA_PROCESS_STOP;
			}

			delete pItem;
		}
		else
		{




			if (!IsError(idCurrent))
			{
				RemoveLockless(idCurrent);
				STDAUDIO_DEBUG(*TString("Could not lock item %d for destruction: item may be leaked if heap is not reset now", idCurrent));
			}
		}
	}


	StdAudioDecoderOGG::ReleaseAllMemoryPools();

	m_ItemHash.Remove(m_Id, this);








	if (g_pDefaultStdAudioContext == this)
		g_pDefaultStdAudioContext = 0;



















}


// Turns precaching mode on or off. While it is on, audio streams refuse to attach, so they can't start playing.
// Always returns OK.
SA_ERROR StdAudioContext::SetPreCaching(bool bIsPreCaching) // FUNCTION: SHH 0x10c29c70
{
	m_bIsPreCaching.Set(bIsPreCaching);
	return SA_ERROR_OK;
}
// Returns true while precaching mode is on and audio streams must not start.
bool StdAudioContext::GetPreCaching() // FUNCTION: SHH 0x10c29ca0
{
	return m_bIsPreCaching.Get();
}
SA_ERROR StdAudioContext::EnqueueEvent(StdAudioEvent& theEvent) // FUNCTION: SHH 0x10c29cc0
{
	m_pContext->ReleaseEvent(&theEvent);
	STDAUDIO_DEBUG("Context cannot process events");
	m_bEventsEnqueuedLastTick.Set(false);
	return SA_ERROR_CANNOT_ATTACH;
}

// Adds an item, so that it can be found by its ID and, unless the name is a generic one, by its name.
SA_ERROR StdAudioContext::Insert(StdAudioItem* itemToInsert) // FUNCTION: SHH 0x10c29d40
{
	SA_ERROR status;
	while ((status = m_HashLock.Lock(itemToInsert->m_Id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();

	while (IsError(status = StdAudioGroup::Insert(itemToInsert)))
	{
		if (status != SA_ERROR_CANNOT_LOCK)
		{











			STDAUDIO_DEBUG("Could not insert item into context");
			m_HashLock.Unlock();
			return status;
		}
		StdAudioRest::Rest();
	}

	if (IsError(status))

		STDAUDIO_DEBUG("Could not lock hash table for insert");

	Mem_PushCategory("Hash table", MEMORYGROUP_AUDIO);
	m_ItemHash.Insert(itemToInsert->m_Id, itemToInsert);
	StdAudioString name = itemToInsert->GetName();
	if (name != SA_DEFAULT_ITEM_NAME && name != "Input" && name != "Output" && name != "None")
		m_NameHash.Insert(itemToInsert->GetName().GetHash(), itemToInsert->m_Id);
	Mem_PopCategory("Hash table");
	m_HashLock.Unlock();
	return SA_ERROR_OK;
}







// Takes an item out of the context at once, so that it can no longer be found by ID or name. The item is not
// deleted. Returns an error if it was not in the context.
SA_ERROR StdAudioContext::Remove(StdAudioItem* itemToRemove) // FUNCTION: SHH 0x10c29f70
{
	SA_ERROR status;


	while ((status = m_HashLock.Lock(itemToRemove->m_Id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();








	if (IsError(status))
		STDAUDIO_DEBUG("Could not lock hash table for remove");

	while (IsError(status = StdAudioGroup::Remove(itemToRemove)))
	{
		if (status != SA_ERROR_CANNOT_LOCK)
		{
			STDAUDIO_DEBUG("Could not remove item from context");
			m_HashLock.Unlock();
			return status;
		}
		StdAudioRest::Rest();
	}


	if (m_ItemHash.Contains(itemToRemove->m_Id))
	{
		StdAudioItem* pItem = m_ItemHash.Find(itemToRemove->m_Id)->Get();
		if (pItem != itemToRemove)
			STDAUDIO_DEBUG("Item hash table collision: multiple items with same ID");
		if (pItem)
			m_ItemHash.Remove(itemToRemove->m_Id, itemToRemove);
	}
	if (m_NameHash.Contains(itemToRemove->GetName().GetHash(), itemToRemove->m_Id))
		m_NameHash.Remove(itemToRemove->GetName().GetHash(), itemToRemove->m_Id);
	m_HashLock.Unlock();
	return SA_ERROR_OK;
}







// Removes an item from the lookup by ID and by name, but not from the item list. The caller must hold the hash
// lock. Always returns OK.
SA_ERROR StdAudioContext::RemoveFromHashLockless(int id) // FUNCTION: SHH 0x10c2a2a0
{
	StdAudioItem* pItem = 0;
	if (m_ItemHash.Contains(id))
	{
		pItem = m_ItemHash.Find(id)->Get();
		if (pItem)
			m_ItemHash.Remove(id, pItem);
	}
	unsigned int hash;
	if (pItem)
		hash = pItem->GetName().GetHash();
	if (pItem && m_NameHash.Contains(hash, id))
		m_NameHash.Remove(hash, id);
	return SA_ERROR_OK;
}



// Removes an item from the lookup by ID and by name at once, and notes its ID so that ExecutePendingRemovals()
// takes it off the item list later. Fails if the context is starting up or shutting down.
SA_ERROR StdAudioContext::ScheduleIDForRemoval(int id) // FUNCTION: SHH 0x10c2a3e0
{
	if (!m_pgPendingRemovals)
	{

		STDAUDIO_DEBUG("Cannot schedule ID for removal; shutting down context now?");
		return SA_ERROR_NOT_AN_ITEM;
	}
	SA_ERROR eResult = SA_ERROR_OK;
	while ((eResult = m_HashLock.Lock(id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();



	if (IsError(eResult))
		STDAUDIO_DEBUG("Could not lock hash table for remove");
	while ((eResult = m_pgPendingRemovals->Insert(id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	StdAudioItem* pItem = 0;
	if (m_ItemHash.Contains(id))
	{
		pItem = m_ItemHash.Find(id)->Get();



		if (pItem->m_Id != id)
			STDAUDIO_DEBUG("Item hash table collision: multiple items with same ID");
		if (pItem)
			m_ItemHash.Remove(id, pItem);
	}
	if (pItem && m_NameHash.Contains(pItem->GetName().GetHash(), id))
		m_NameHash.Remove(pItem->GetName().GetHash(), id);
	m_HashLock.Unlock();
	return SA_ERROR_OK;
}






// Takes all items noted by ScheduleIDForRemoval() off the item list in one pass, which leaves the list sorted
// by ID. Called by the reaper. If the list of pending removals can't be locked, it returns with the hash lock
// still held.
SA_ERROR StdAudioContext::ExecutePendingRemovals() // FUNCTION: SHH 0x10c2a720 // MATCH-PENDING: R17, one code-free statement (line 569) at X360 _d lines 561-565 (no code there; owner ruling 2026-12-11)
{
	if (!m_pgPendingRemovals)
	{


		STDAUDIO_DEBUG("Cannot execute pending removals -- context shutting down?");
		return SA_ERROR_NOT_AN_ITEM;
	}
	SA_ERROR eResult;
	while ((eResult = m_HashLock.Lock(m_Id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();

	if (IsError(eResult))
		STDAUDIO_DEBUG("Could not lock hash table for remove");

	if (IsError(m_pgPendingRemovals->LockTurn()))
	{
		STDAUDIO_DEBUG("Could not hard lock pending removals group");
		return SA_ERROR_CANNOT_LOCK;
	}


	m_pgPendingRemovals->Sort();
	unsigned int nContextReadIndex = 0;
	unsigned int nContextWriteIndex = 0;
	unsigned int nPendingRemovalsIndex = 0;
	unsigned int nTotalRemovals = 0;
	int idCurrentPendingRemoval = 0;
	int idContextCurrent = 0;
	int idContextLast = 0;


	unsigned int nContextLength = LengthLockless();
	unsigned int nPendingRemovalsLength = m_pgPendingRemovals->LengthLockless();

	if (nPendingRemovalsLength != 0)
	{
		m_Group.QuickSort();


		while (nContextReadIndex < nContextLength)
		{


			if (nPendingRemovalsIndex < nPendingRemovalsLength)
				idCurrentPendingRemoval = m_pgPendingRemovals->GetLockless(nPendingRemovalsIndex++);
			else
				idCurrentPendingRemoval = 0;

			while (idCurrentPendingRemoval > (idContextCurrent = GetLockless(nContextReadIndex)))
			{





				if (idContextCurrent < idContextLast)
					STDAUDIO_DEBUG("Context not in sorted order -- apparently need to call Sort() on context before executing pending removals!");


				idContextLast = idContextCurrent;

				if (nContextReadIndex != nContextWriteIndex)

					m_Group[nContextWriteIndex] = m_Group[nContextReadIndex];
				++nContextWriteIndex;

				++nContextReadIndex;

				if (nContextReadIndex >= nContextLength)
				{
					STDAUDIO_DEBUG("Walked off the edge of the context; apparently couldn't find certain IDs to destroy");
					break;
				}
			}

			if (idCurrentPendingRemoval != 0)
			{
				if (idCurrentPendingRemoval != idContextCurrent)
					STDAUDIO_DEBUG(*TString("Could not find item %d in context; ignoring removal request", idCurrentPendingRemoval));
				else
				{
					++nTotalRemovals;

					++nContextReadIndex;
				}
			}
			else
			{
				if (nContextReadIndex != nContextWriteIndex)

					m_Group[nContextWriteIndex] = m_Group[nContextReadIndex];


				++nContextWriteIndex;

				++nContextReadIndex;
			}
			if (0) {}



		}
	}

	if (nTotalRemovals != nPendingRemovalsLength)

		STDAUDIO_DEBUG(*TString("Couldn't delete pending removals from context (wanted %d, got %d)", nPendingRemovalsLength, nTotalRemovals));
	if (nTotalRemovals != 0)
	{
		m_Group.Erase(m_Group.End() - nTotalRemovals, m_Group.End());
		m_pgPendingRemovals->PurgeLockless();
	}
	m_pgPendingRemovals->Unlock();
	m_HashLock.Unlock();
	return SA_ERROR_OK;
}


























// Takes an item that is being deleted out of the context. While the context is running, only the lookup entries
// go at once and the item list is cleaned up later; during start-up and shutdown everything happens at once.
SA_ERROR StdAudioContext::HandleRemoval(StdAudioItem* pItem) // FUNCTION: SHH 0x10c2ac70
{
	if (m_pgPendingRemovals)
		return ScheduleIDForRemoval(pItem->m_Id);
	else
		return Remove(pItem);
	return SA_ERROR_OK;
}
bool StdAudioContext::IsDying() // FUNCTION: SHH 0x10c2acb0
{
	return m_pHeart == 0;
}
StdAudioLock& StdAudioContext::GetPossessionCreationLock() // FUNCTION: SHH 0x10c2acd0
{
	return m_PossessionCreationLock;
}
StdAudioLock& StdAudioContext::GetTimelineCreationLock() // FUNCTION: SHH 0x10c2acf0
{
	return m_TimelineCreationLock;
}
StdAudioLock& StdAudioContext::GetEventQueueCreationLock() // FUNCTION: SHH 0x10c2ad10
{
	return m_EventQueueCreationLock;
}
int StdAudioContext::Find(const StdAudioString& nameToFind) // FUNCTION: SHH 0x10c2ad30
{
	if (nameToFind.IsEmpty())
		return SA_ERROR_NOT_AN_ITEM;
	StdAudioString nonConstName(nameToFind);
	unsigned int key = nonConstName.GetHash();
	SA_ERROR status;
	while ((status = m_HashLock.Lock(m_Id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	if (IsError(status))
		STDAUDIO_DEBUG("Could not lock hash table for find");

	if (!m_NameHash.Contains(key))
	{
		m_HashLock.Unlock();
		return SA_ERROR_NOT_FOUND;
	}
	int id = m_NameHash.Find(key)->Get();
	m_HashLock.Unlock();
	return id;
}






// Appends the IDs of all items with the given name to idList. Generic names such as "Input" are not indexed and
// are never found. Returns an error if the name is empty or if idList is still empty at the end, so a list that
// already had entries gives OK even when nothing was found.
SA_ERROR StdAudioContext::FindAll(const StdAudioString& nameToFind, StdAudioArray<int>& idList) // FUNCTION: SHH 0x10c2aeb0
{
	if (nameToFind.IsEmpty())
		return SA_ERROR_NOT_AN_ITEM;
	StdAudioString nonConstName(nameToFind);
	unsigned int key = nonConstName.GetHash();
	SA_ERROR status;
	while ((status = m_HashLock.Lock(m_Id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	if (IsError(status))
	{
		STDAUDIO_DEBUG("Could not lock hash table for find");
		return SA_ERROR_CANNOT_LOCK;
	}
	THashNodeMulti<int>* pNode = m_NameHash.Find(key);
	while (pNode)
	{
		idList.Add(pNode->Get());
		pNode = pNode->GetNextWithKey(key);
	}
	m_HashLock.Unlock();
	return idList.Length() > 0 ? SA_ERROR_OK : SA_ERROR_NOT_FOUND;
}






















// Returns an ID that no item in the context has. The IDs count up. The check for the range of the error codes
// is made only when an ID is already taken; the count then goes back to the first dynamic ID. A free ID from
// that range is returned as it is.
int StdAudioContext::FindUnusedID() // FUNCTION: SHH 0x10c2b030
{
	StdAudioLockAuto lock(m_IdLock);
	while (m_ItemHash.Contains(++m_NextAvailableId))
	{
		if (static_cast<unsigned int>(m_NextAvailableId) >= static_cast<unsigned int>(SA_INFORMATION_PATCH_FULL))
			m_NextAvailableId = FIRST_DYNAMIC_ID;
	}
	return m_NextAvailableId;
}









// Returns the number of channels that the speaker wants to play, or 2 if there is no speaker.
unsigned int StdAudioContext::GetPreferredChannels() const // FUNCTION: SHH 0x10c2b0f0
{
	if (m_pDefaultOutput)
		return m_pDefaultOutput->GetPreferredChannels();
	return 2;
}

// Gives an item that moves here from another context a free ID if its own is taken. idHash remembers the
// change, so that all references to the old ID are changed in the same way.
void StdAudioContext::MapUniqueId(int& id, THashMulti<int>& idHash) // FUNCTION: SHH 0x10c2b130
{
	SA_ERROR status;
	while ((status = m_HashLock.Lock(m_Id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();

	if (id)
	{
		THashNodeMulti<int>* pNode = idHash.Find(id);
		if (pNode)
			id = pNode->Get();
		else
		{
			int newId = id;
			if (m_ItemHash.Contains(id))
				newId = FindUnusedID();
			idHash.Insert(id, newId);
			id = newId;
		}
	}
	m_HashLock.Unlock();
}







// Takes an unused event from the event pool and returns it locked. Returns an error code instead of a pointer
// if all events are in use or there is no pool.
StdAudioEvent* StdAudioContext::GetFreeEvent() // FUNCTION: SHH 0x10c2b210
{
	if (!m_pEventPool)
		return reinterpret_cast<StdAudioEvent*>(SA_ERROR_OUT_OF_EVENTS);
	return m_pEventPool->Acquire();
}
// Gives an event back to the event pool.
SA_ERROR StdAudioContext::ReleaseEvent(StdAudioEvent* pEvent) // FUNCTION: SHH 0x10c2b240
{
	if (m_pEventPool)
		return m_pEventPool->Release(pEvent);
	return SA_ERROR_OUT_OF_EVENTS;
}

// Notes that a process has events waiting, so that the next Heartbeat() delivers them. Adding a process twice
// has no effect.
SA_ERROR StdAudioContext::InsertToEventsPending(int id) // FUNCTION: SHH 0x10c2b280
{
	{
		StdAudioLockAuto lock(m_pgHasEventsPending->m_Lock);
		if (m_pgHasEventsPending->ContainsLockless(id))
			return SA_ERROR_OK;
		m_pgHasEventsPending->InsertLockless(id);
	}
	return SA_ERROR_OK;
}
// Takes a process off the list of those with waiting events. Always returns OK.
SA_ERROR StdAudioContext::RemoveFromEventsPending(int id) // FUNCTION: SHH 0x10c2b330
{
	SA_ERROR eResult; // NOTE: The original declares this result and never uses it.
	{
		StdAudioLockAuto autoLock(m_pgHasEventsPending->m_Lock);
		if (!m_pgHasEventsPending->ContainsLockless(id))
			return SA_ERROR_OK;
		m_pgHasEventsPending->RemoveLockless(id);
	}
	return SA_ERROR_OK;
}

// Runs one audio update: delivers the waiting events, then gives every process that is playing its turn to
// work. The audio thread calls this over and over.
SA_ERROR StdAudioContext::Heartbeat() // FUNCTION: SHH 0x10c2b3e0
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "StdAudioEventsProcessing");
	StdAudioClock clock;
	unsigned int curItem;
	unsigned int qLength;
	float fLastTime = static_cast<float>(clock.Get());
	StdAudioProcess* pProcess;
	unsigned int curIndex;
	float fCurrentTime;
	float fActualTime;
	while (!IsError(curItem = m_pgHasEventsPending->GetFirst()))
	{
		fCurrentTime = static_cast<float>(clock.Get());
		pProcess = LockTurn<StdAudioProcess>(curItem);
		RemoveFromEventsPending(curItem);
		if (!IsError(pProcess))
		{
			if (pProcess->m_Id != static_cast<int>(curItem))
























				STDAUDIO_DEBUG("Events-pending queue id mismatch");
			if (pProcess->m_bIsProcess && pProcess->HasEventsPending())
			{
				pProcess->ProcessEvents();
				++m_nEventsProcessed;
			}
			pProcess->Unlock();
		}
		fLastTime = fCurrentTime;
		fCurrentTime = static_cast<float>(clock.Get());
		fActualTime = fCurrentTime - fLastTime;
	}










































	TTimerManager::PopTimer(__FILE__, __LINE__);
	if (!m_pgNowPlaying || IsError(m_pgNowPlaying))
		return SA_ERROR_OK;
	if (IsError(m_pgNowPlaying->m_Id))




		STDAUDIO_DEBUG("WTF?");
	while ((qLength = m_pgNowPlaying->Length()) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	if (IsError(qLength))
		return static_cast<SA_ERROR>(qLength);





	TTimerManager::PushTimer(__FILE__, __LINE__, "StdAudioHeartbeat");
	for (curIndex = 0; curIndex < qLength; ++curIndex)
	{
		curItem = m_pgNowPlaying->Get(curIndex);
		if (!IsError(curItem))
		{
			fLastTime = static_cast<float>(clock.Get());
			pProcess = LockTurn<StdAudioProcess>(curItem);
			if (!IsError(pProcess) && pProcess->m_bIsProcess && pProcess->IsPlaying())
			{
				pProcess->Heartbeat(1.0);
				++m_nHeartbeatsProcessed;
			}
			if (!IsError(pProcess))
				pProcess->Unlock();
			fCurrentTime = static_cast<float>(clock.Get());
			fActualTime = fCurrentTime - fLastTime;
		}
	}









































	TTimerManager::PopTimer(__FILE__, __LINE__);
	return SA_ERROR_OK;
}


// Finds a process by its ID and locks it; the caller must unlock it. Returns an error code instead of a pointer
// if there is no such item or it is not a process. In the latter case the item stays locked.
StdAudioProcess* StdAudioContext::ValidateProcess(const int id) // FUNCTION: SHH 0x10c2b7e0
{
	if (IsError(id))
		return reinterpret_cast<StdAudioProcess*>(SA_ERROR_NOT_FOUND);
	StdAudioItem* pItem = LockTurn<StdAudioItem>(id);
	if (IsError(pItem))
		return reinterpret_cast<StdAudioProcess*>(SA_ERROR_NOT_FOUND);
	if (!pItem->m_bIsProcess)
		return reinterpret_cast<StdAudioProcess*>(SA_ERROR_NOT_A_PROCESS);
	return static_cast<StdAudioProcess*>(pItem);
}

// Starts a process. Returns an error if the ID is unknown or belongs to something else.
SA_ERROR StdAudioContext::Play(const int id) // FUNCTION: SHH 0x10c2b870
{
	StdAudioProcess* pProcess = ValidateProcess(id);

	if (IsError(pProcess))
	{
		STDAUDIO_DEBUG(*TString("Invalid process ID for play request"));
		return SA_ERROR_NOT_FOUND;
	}

	pProcess->Play();
	pProcess->Unlock();

	return SA_ERROR_OK;
}
SA_ERROR StdAudioContext::Play(const StdAudioString name) // FUNCTION: SHH 0x10c2b950
{
	return Play(Find(name));
}
SA_ERROR StdAudioContext::Pause(const int id) // FUNCTION: SHH 0x10c2b9c0
{
	StdAudioProcess* pProcess = ValidateProcess(id);
	if (IsError(pProcess))
		return SA_ERROR_NOT_FOUND;
	pProcess->Pause();
	pProcess->Unlock();
	return SA_ERROR_OK;
}



// Pauses the process with this name. Returns an error if there is none.
SA_ERROR StdAudioContext::Pause(const StdAudioString name) // FUNCTION: SHH 0x10c2ba10
{
	return Pause(Find(name));
}
// Stops a process. Returns an error if the ID is unknown or belongs to something else.
SA_ERROR StdAudioContext::Stop(const int id) // FUNCTION: SHH 0x10c2ba80
{
	StdAudioProcess* pProcess = ValidateProcess(id);
	if (IsError(pProcess))
		return SA_ERROR_NOT_FOUND;
	pProcess->Stop();
	pProcess->Unlock();
	return SA_ERROR_OK;
}



// Stops the process with this name. Returns an error if there is none.
SA_ERROR StdAudioContext::Stop(const StdAudioString name) // FUNCTION: SHH 0x10c2bad0
{
	return Stop(Find(name));
}
// Asks the reaper to delete an item on the audio thread. Fails if there is no reaper or no free event.
SA_ERROR StdAudioContext::Destroy(int idItemToDestroy) // FUNCTION: SHH 0x10c2bb40
{
	if (m_pReaper)
		return m_pReaper->Destroy(idItemToDestroy);
	return SA_ERROR_NOT_FOUND;
}

// Returns the speaker that all sounds of this context are played on.
StdAudioSpeaker* StdAudioContext::GetDefaultOutput() // FUNCTION: SHH 0x10c2bb80
{
	return m_pDefaultOutput;
}
// Tells how to open sound files: through the resource manager if there is one, else as plain files.
SA_FILE_ACCESS_METHOD StdAudioContext::GetFileAccessMethod() // FUNCTION: SHH 0x10c2bba0
{
	if (IStandard->base.pIF && IStandard->base.pIF->pRes)
		return SA_USING_RESOURCE_MANAGER;
	else
		return SA_USING_STD_FILE;
}












// Appends all items that are marked for saving with the context to the list.
void StdAudioContext::FillPtrArray(StdAudioArray<StdAudioItem*>& itemList) // FUNCTION: SHH 0x10c2bbd0
{
	unsigned int nItems = LengthLockless();
	itemList.Reserve(nItems);
	for (unsigned int i = 0; i < nItems; ++i)
	{
		StdAudioItem* pItem = LockTurn<StdAudioItem>(GetLockless(i));
		if (!IsError(pItem))
		{
			if (pItem->m_bSerializeInContext)
				itemList.Add(pItem);
			pItem->Unlock();
		}
	}
}

// Detaches the context, then reads or writes the next free ID and all items that are marked for saving.
void StdAudioContext::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c2bc80
{
	Halt();

















	// R36: The retail build retains the pre-serialization bookkeeping as dead stores.
	int nOriginalGroupLength = LengthLockless();
	int nItems = nOriginalGroupLength;
	StdAudioItem::XML_Serialize(f);

	f.XML_Attr("NextAvailableID", reinterpret_cast<unsigned int&>(m_NextAvailableId));

	StdAudioItem* pCurrentItem = 0;
	TArray<StdAudioItem*> arrayOfOne;
	TArray<StdAudioItem*> itemList;

	StdAudioArray<StdAudioItem*> itemArray;
	if (!f.XML_IsReading())
	{
		FillPtrArray(itemArray);
		itemArray.ToTArray(itemList);
	}



	f.XML_ElementInstanceList(StdAudioController(), itemList, 0x100000);

}











// Sets whether a process's private items, such as its plugs, are written along with it when it is saved as XML.
// Always returns OK.
SA_ERROR StdAudioContext::SetSerializePossessions(bool bSerializePossessions) // FUNCTION: SHH 0x10c2bdf0
{
	m_bSerializePossessions = bSerializePossessions;
	return SA_ERROR_OK;
}
// Returns true if the private items of processes are to be saved with them.
bool StdAudioContext::GetSerializePossessions() // FUNCTION: SHH 0x10c2be10
{
	return m_bSerializePossessions;
}
// Makes this the context that new items and cues are created in.
void StdAudioContext::SetAsDefaultContext() // FUNCTION: SHH 0x10c2be30
{
	g_pDefaultStdAudioContext = this;
}
// Returns the context that new items and cues are created in, or null if there is none.
StdAudioContext* StdAudioContext::GetDefaultContext() // FUNCTION: SHH 0x10c2be50
{
	return g_pDefaultStdAudioContext;
}
// Not implemented; always returns the error for failed serialization.
SA_ERROR StdAudioContext::Load(StdAudioString name) // FUNCTION: SHH 0x10c2be60
{
	return SA_ERROR_SERIALIZATION_FAILED;
}

























// Not implemented; saves nothing and always returns the error for failed serialization.
SA_ERROR StdAudioContext::Save(StdAudioString name) // FUNCTION: SHH 0x10c2be90
{
	return SA_ERROR_SERIALIZATION_FAILED;
}





















// FUNCTION: SHH 0x10c2cbc0 ?XML_GetInstName@StdAudioGroup@StdAudio@@UBEPBDXZ
// FUNCTION: SHH 0x10c2cbe0 ??_GStdAudioEventPool@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c2cc30 ?XML_GetInstName@StdAudioContext@StdAudio@@UBEPBDXZ
// FUNCTION: SHH 0x10c2cc50 ??_EStdAudioContext@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c2cc90 ??1StdAudioController@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c2ccb0 ??0?$StdAudioPool@UStdAudioEvent@StdAudio@@@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c2cde0 ??1?$StdAudioPool@UStdAudioEvent@StdAudio@@@StdAudio@@UAE@XZ
// FUNCTION: SHH 0x10c2cf50 ?Acquire@?$StdAudioPool@UStdAudioEvent@StdAudio@@@StdAudio@@QAEPAUStdAudioEvent@2@XZ
// FUNCTION: SHH 0x10c2d0f0 ?Release@?$StdAudioPool@UStdAudioEvent@StdAudio@@@StdAudio@@QAE?AW4SA_ERROR@2@PAUStdAudioEvent@2@@Z
// FUNCTION: SHH 0x10c2d150 ??1?$StdAudioArray@PAUStdAudioItem@StdAudio@@@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c2d170 ??_G?$StdAudioPool@UStdAudioEvent@StdAudio@@@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c2d1b0 ??0?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAE@P6APAXH@ZP6AXPAXH@Z_N@Z
// FUNCTION: SHH 0x10c2d2d0 ??1?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAE@XZ
// FUNCTION: SHH 0x10c2d320 ?SetDivisor@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAEXI@Z
// FUNCTION: SHH 0x10c2d460 ?Find@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QBEPAU?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@I@Z
// FUNCTION: SHH 0x10c2d500 ?Insert@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAEXIPAUStdAudioItem@StdAudio@@@Z
// FUNCTION: SHH 0x10c2d5c0 ??0?$THashMulti@H@@QAE@P6APAXH@ZP6AXPAXH@Z_N@Z
// FUNCTION: SHH 0x10c2d6e0 ??1?$THashMulti@H@@QAE@XZ
// FUNCTION: SHH 0x10c2d730 ?SetDivisor@?$THashMulti@H@@QAEXI@Z
// FUNCTION: SHH 0x10c2d870 ?Find@?$THashMulti@H@@QBEPAU?$THashNodeMulti@H@@I@Z
// FUNCTION: SHH 0x10c2d910 ?Insert@?$THashMulti@H@@QAEXIH@Z
// FUNCTION: SHH 0x10c2d9d0 ?GetNextWithKey@?$THashNodeMulti@H@@QAEPAU1@I@Z
// FUNCTION: SHH 0x10c2da20 ??$XML_ElementInstanceList@UStdAudioItem@StdAudio@@UStdAudioController@2@@TXMLPropertyFormatter@@QAEXABUStdAudioController@StdAudio@@AAU?$TArray@PAUStdAudioItem@StdAudio@@@@H@Z
// FUNCTION: SHH 0x10c2db80 ?GetNewNode@?$THashMulti@PAUStdAudioItem@StdAudio@@@@AAEPAU?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@XZ
// FUNCTION: SHH 0x10c2dc30 ?Find@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QBEPAU?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@IPAUStdAudioItem@StdAudio@@@Z
// FUNCTION: SHH 0x10c2dce0 ?Remove@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAEXPAU?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@@Z
// FUNCTION: SHH 0x10c2df00 ?GetNewNode@?$THashMulti@H@@AAEPAU?$THashNodeMulti@H@@XZ
// FUNCTION: SHH 0x10c2dfb0 ?Find@?$THashMulti@H@@QBEPAU?$THashNodeMulti@H@@IH@Z
// FUNCTION: SHH 0x10c2e060 ?Remove@?$THashMulti@H@@QAEXPAU?$THashNodeMulti@H@@@Z
// FUNCTION: SHH 0x10c2e280 ??$XML_ElementInstanceList@UStdAudioItem@StdAudio@@UStdAudioController@2@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUStdAudioController@StdAudio@@AAU?$TArray@PAUStdAudioItem@StdAudio@@@@H@Z // Recover text-reader instance-list element traversal.
// FUNCTION: SHH 0x10c2e370 ??$XML_ElementInstanceList@UStdAudioItem@StdAudio@@UStdAudioController@2@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUStdAudioController@StdAudio@@AAU?$TArray@PAUStdAudioItem@StdAudio@@@@H@Z // Recover binary-reader instance-list count and object construction.
// FUNCTION: SHH 0x10c2e490 ??$XML_ElementInstanceList@UStdAudioItem@StdAudio@@UStdAudioController@2@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUStdAudioController@StdAudio@@AAU?$TArray@PAUStdAudioItem@StdAudio@@@@H@Z
// FUNCTION: SHH 0x10c2e690 ??$XML_ElementInstanceList@UStdAudioItem@StdAudio@@UStdAudioController@2@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUStdAudioController@StdAudio@@AAU?$TArray@PAUStdAudioItem@StdAudio@@@@H@Z
// FUNCTION: SHH 0x10c2e7c0 ?FreeNode@?$THashMulti@PAUStdAudioItem@StdAudio@@@@AAEXPAU?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@@Z
// FUNCTION: SHH 0x10c2e860 ?Clear@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAEXXZ
// FUNCTION: SHH 0x10c2e910 ?FreeNode@?$THashMulti@H@@AAEXPAU?$THashNodeMulti@H@@@Z
// FUNCTION: SHH 0x10c2e9b0 ?Clear@?$THashMulti@H@@QAEXXZ




