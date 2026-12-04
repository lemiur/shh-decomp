#include "StdHashMulti.h"
#include "../../StdAudioContext.h"
#include <TXMLPropertyFormatter.hpp>
#include <StdDynArray.h>
#include "../../StdAudioEvent.h"
#include "../../StdAudioEventPool.h"
#include "StdAudioFactory.h"
#include "StdAudioLockAuto.h"
#include "StdAudioMemory.h"
#include "StdAudioReaper.h"
#include "StdAudioSpeaker.h"
#include "../../../Standard/StdSimple.h"
#include "../../../Standard/StdMemory.h"
#include "../../../StdGlobal/EGInterface.h"
// include: c:\slayer\PC\Slayer\Standard
using namespace StdAudio;

// GLOBAL: SHH 0x11b7bfc0
StdAudioContext* StdAudio::g_pDefaultStdAudioContext;

namespace
{
// Inferred names for the audio context's reserved IDs.
const int CONTEXT_ID = 0xFF00;
const int FIRST_DYNAMIC_ID = 0x11F00;
const unsigned int CONTEXT_HASH_DIVISOR = 0x7F80;
}

namespace StdAudio
{
static void* Hash_Allocate(int nSize) // FUNCTION: SHH 0x10c29680 static StdAudio::Hash_Allocate
{
	void* pData = StdAudioMemory::Malloc(nSize);
	return pData;
}



static void Hash_Deallocate(void* pData, int nSize) // FUNCTION: SHH 0x10c296a0 static StdAudio::Hash_Deallocate
{
	StdAudioMemory::Free(pData);
}
}





StdAudioContext::StdAudioContext() // STUB: SHH 0x10c29090 // Recover PC speaker creation, heartbeat startup and their cleanup scopes.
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
	// The PC speaker construction and the heartbeat startup remain open.
}















































































StdAudioContext::~StdAudioContext() // STUB: SHH 0x10c296c0 // Recover heartbeat shutdown, pending-removal draining and member teardown.
{
	// Needs the heartbeat shutdown and removal order.
}


























































































































SA_ERROR StdAudioContext::SetPreCaching(bool bIsPreCaching) // FUNCTION: SHH 0x10c29c70
{
	m_bIsPreCaching.Set(bIsPreCaching);
	return SA_ERROR_OK;
}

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


SA_ERROR StdAudioContext::Insert(StdAudioItem* itemToInsert) // STUB: SHH 0x10c29d40 // Resolve assert path and the name hash's empty-string referent.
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
	if (name != "" && name != "Input" && name != "Output" && name != "None")
		m_NameHash.Insert(itemToInsert->GetName().GetHash(), itemToInsert->m_Id);
	Mem_PopCategory("Hash table");
	m_HashLock.Unlock();
	return SA_ERROR_OK;
}









SA_ERROR StdAudioContext::Remove(StdAudioItem* itemToRemove) // STUB: SHH 0x10c29f70 // Body and debug lines match; the frame is 52 bytes short (unaccessed slots of declined inline hash helpers).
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








































SA_ERROR StdAudioContext::RemoveFromHashLockless(int id) // STUB: SHH 0x10c2a2a0 // Resolve inline hash guards, diagnostic paths and temporary slots.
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


















SA_ERROR StdAudioContext::ScheduleIDForRemoval(int id) // STUB: SHH 0x10c2a3e0 // Recover the pending-removal scheduling lock scopes and error exits.
{
	// Needs the pending-removal list and error handling.
	return SA_WARNING_NOT_IMPLEMENTED;
}






































SA_ERROR StdAudioContext::ExecutePendingRemovals() // STUB: SHH 0x10c2a720 // Recover the drain loop, item teardown and pending-event cleanup.
{
	// Needs the pending-removal loop and lock handoff.
	return SA_WARNING_NOT_IMPLEMENTED;
}


































































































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










unsigned int StdAudioContext::GetPreferredChannels() const // FUNCTION: SHH 0x10c2b0f0
{
	if (m_pDefaultOutput)
		return m_pDefaultOutput->GetPreferredChannels();
	return 2;
}



void StdAudioContext::MapUniqueId(int& id, THashMulti<int>& idHash) // STUB: SHH 0x10c2b130 // Resolve the inlined hash insertion frame and reference bindings.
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









StdAudioEvent* StdAudioContext::GetFreeEvent() // FUNCTION: SHH 0x10c2b210
{
	if (!m_pEventPool)
		return reinterpret_cast<StdAudioEvent*>(SA_ERROR_OUT_OF_EVENTS);
	return m_pEventPool->Acquire();
}

SA_ERROR StdAudioContext::ReleaseEvent(StdAudioEvent* pEvent) // FUNCTION: SHH 0x10c2b240
{
	if (m_pEventPool)
		return m_pEventPool->Release(pEvent);
	return SA_ERROR_OUT_OF_EVENTS;
}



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











SA_ERROR StdAudioContext::Heartbeat() // STUB: SHH 0x10c2b3e0 // Recover the context event dispatch and pending-removal heartbeat loop.
{
	// Needs the pending event and playback traversal.
	return SA_WARNING_NOT_IMPLEMENTED;
}
































































































































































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




SA_ERROR StdAudioContext::Pause(const StdAudioString name) // FUNCTION: SHH 0x10c2ba10
{
	return Pause(Find(name));
}

SA_ERROR StdAudioContext::Stop(const int id) // FUNCTION: SHH 0x10c2ba80
{
	StdAudioProcess* pProcess = ValidateProcess(id);
	if (IsError(pProcess))
		return SA_ERROR_NOT_FOUND;
	pProcess->Stop();
	pProcess->Unlock();
	return SA_ERROR_OK;
}




SA_ERROR StdAudioContext::Stop(const StdAudioString name) // FUNCTION: SHH 0x10c2bad0
{
	return Stop(Find(name));
}

SA_ERROR StdAudioContext::Destroy(int idItemToDestroy) // FUNCTION: SHH 0x10c2bb40
{
	if (m_pReaper)
		return m_pReaper->Destroy(idItemToDestroy);
	return SA_ERROR_NOT_FOUND;
}


StdAudioSpeaker* StdAudioContext::GetDefaultOutput() // FUNCTION: SHH 0x10c2bb80
{
	return m_pDefaultOutput;
}

SA_FILE_ACCESS_METHOD StdAudioContext::GetFileAccessMethod() // FUNCTION: SHH 0x10c2bba0
{
	if (IStandard->base.pIF && IStandard->base.pIF->pRes)
		return SA_USING_RESOURCE_MANAGER;
	else
		return SA_USING_STD_FILE;
}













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


void StdAudioContext::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10c2bc80 // Recover formatter instance-list calls and the group pointer-array temporaries.
{
	Halt();
	unsigned int nOldLength = LengthLockless();
	StdAudioItem::XML_Serialize(f);
	f.XML_Attr("NextAvailableID", reinterpret_cast<unsigned int&>(m_NextAvailableId));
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








































SA_ERROR StdAudioContext::SetSerializePossessions(bool bSerializePossessions) // FUNCTION: SHH 0x10c2bdf0
{
	m_bSerializePossessions = bSerializePossessions;
	return SA_ERROR_OK;
}

bool StdAudioContext::GetSerializePossessions() // FUNCTION: SHH 0x10c2be10
{
	return m_bSerializePossessions;
}

void StdAudioContext::SetAsDefaultContext() // FUNCTION: SHH 0x10c2be30
{
	g_pDefaultStdAudioContext = this;
}

StdAudioContext* StdAudioContext::GetDefaultContext() // FUNCTION: SHH 0x10c2be50
{
	return g_pDefaultStdAudioContext;
}

SA_ERROR StdAudioContext::Load(StdAudioString name) // FUNCTION: SHH 0x10c2be60
{
	return SA_ERROR_SERIALIZATION_FAILED;
}


























SA_ERROR StdAudioContext::Save(StdAudioString name) // FUNCTION: SHH 0x10c2be90
{
	return SA_ERROR_SERIALIZATION_FAILED;
}





















// FUNCTION: SHH 0x10c2cbc0 ?XML_GetInstName@StdAudioGroup@StdAudio@@UBEPBDXZ
// STUB: SHH 0x10c2cbe0 ??_GStdAudioEventPool@StdAudio@@UAEPAXI@Z // Resolve the derived event-pool deleting destructor's call and extent.
// FUNCTION: SHH 0x10c2cc30 ?XML_GetInstName@StdAudioContext@StdAudio@@UBEPBDXZ
// FUNCTION: SHH 0x10c2cc50 ??_EStdAudioContext@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c2cc90 ??1StdAudioController@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c2ccb0 ??0?$StdAudioPool@UStdAudioEvent@StdAudio@@@StdAudio@@QAE@XZ
// STUB: SHH 0x10c2cde0 ??1?$StdAudioPool@UStdAudioEvent@StdAudio@@@StdAudio@@UAE@XZ // Resolve event-pool array teardown temporary slots.
// STUB: SHH 0x10c2cf50 ?Acquire@?$StdAudioPool@UStdAudioEvent@StdAudio@@@StdAudio@@QAEPAUStdAudioEvent@2@XZ // Recover the exact exhausted-pool allocation branch and lock scope.
// FUNCTION: SHH 0x10c2d0f0 ?Release@?$StdAudioPool@UStdAudioEvent@StdAudio@@@StdAudio@@QAE?AW4SA_ERROR@2@PAUStdAudioEvent@2@@Z
// FUNCTION: SHH 0x10c2d150 ??1?$StdAudioArray@PAUStdAudioItem@StdAudio@@@StdAudio@@QAE@XZ
// STUB: SHH 0x10c2d170 ??_G?$StdAudioPool@UStdAudioEvent@StdAudio@@@StdAudio@@UAEPAXI@Z // Resolve the pool deleting destructor's call and extent.
// FUNCTION: SHH 0x10c2d1b0 ??0?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAE@P6APAXH@ZP6AXPAXH@Z_N@Z
// FUNCTION: SHH 0x10c2d2d0 ??1?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAE@XZ
// FUNCTION: SHH 0x10c2d320 ?SetDivisor@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAEXI@Z
// FUNCTION: SHH 0x10c2d460 ?Find@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QBEPAU?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@I@Z
// STUB: SHH 0x10c2d500 ?Insert@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAEXIPAUStdAudioItem@StdAudio@@@Z // Recover node acquisition temporaries and the assert file reference.
// FUNCTION: SHH 0x10c2d5c0 ??0?$THashMulti@H@@QAE@P6APAXH@ZP6AXPAXH@Z_N@Z
// FUNCTION: SHH 0x10c2d6e0 ??1?$THashMulti@H@@QAE@XZ
// FUNCTION: SHH 0x10c2d730 ?SetDivisor@?$THashMulti@H@@QAEXI@Z
// FUNCTION: SHH 0x10c2d870 ?Find@?$THashMulti@H@@QBEPAU?$THashNodeMulti@H@@I@Z
// STUB: SHH 0x10c2d910 ?Insert@?$THashMulti@H@@QAEXIH@Z // Recover node acquisition temporaries and the assert file reference.
// FUNCTION: SHH 0x10c2d9d0 ?GetNextWithKey@?$THashNodeMulti@H@@QAEPAU1@I@Z
// STUB: SHH 0x10c2da20 ??$XML_ElementInstanceList@UStdAudioItem@StdAudio@@UStdAudioController@2@@TXMLPropertyFormatter@@QAEXABUStdAudioController@StdAudio@@AAU?$TArray@PAUStdAudioItem@StdAudio@@@@H@Z // Recover the formatter's text and binary instance-list delegation.
// STUB: SHH 0x10c2db80 ?GetNewNode@?$THashMulti@PAUStdAudioItem@StdAudio@@@@AAEPAU?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@XZ // Recover the free-list node acquisition branch and initialization order.
// FUNCTION: SHH 0x10c2dc30 ?Find@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QBEPAU?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@IPAUStdAudioItem@StdAudio@@@Z
// FUNCTION: SHH 0x10c2dce0 ?Remove@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAEXPAU?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@@Z
// STUB: SHH 0x10c2df00 ?GetNewNode@?$THashMulti@H@@AAEPAU?$THashNodeMulti@H@@XZ // Recover the free-list node acquisition branch and initialization order.
// FUNCTION: SHH 0x10c2dfb0 ?Find@?$THashMulti@H@@QBEPAU?$THashNodeMulti@H@@IH@Z
// FUNCTION: SHH 0x10c2e060 ?Remove@?$THashMulti@H@@QAEXPAU?$THashNodeMulti@H@@@Z
// FUNCTION: SHH 0x10c2e280 ??$XML_ElementInstanceList@UStdAudioItem@StdAudio@@UStdAudioController@2@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUStdAudioController@StdAudio@@AAU?$TArray@PAUStdAudioItem@StdAudio@@@@H@Z // Recover text-reader instance-list element traversal.
// FUNCTION: SHH 0x10c2e370 ??$XML_ElementInstanceList@UStdAudioItem@StdAudio@@UStdAudioController@2@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUStdAudioController@StdAudio@@AAU?$TArray@PAUStdAudioItem@StdAudio@@@@H@Z // Recover binary-reader instance-list count and object construction.
// STUB: SHH 0x10c2e490 ??$XML_ElementInstanceList@UStdAudioItem@StdAudio@@UStdAudioController@2@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUStdAudioController@StdAudio@@AAU?$TArray@PAUStdAudioItem@StdAudio@@@@H@Z // Recover text-writer instance-list node and name serialization.
// STUB: SHH 0x10c2e690 ??$XML_ElementInstanceList@UStdAudioItem@StdAudio@@UStdAudioController@2@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUStdAudioController@StdAudio@@AAU?$TArray@PAUStdAudioItem@StdAudio@@@@H@Z // Recover binary-writer instance-list count and object serialization.
// FUNCTION: SHH 0x10c2e7c0 ?FreeNode@?$THashMulti@PAUStdAudioItem@StdAudio@@@@AAEXPAU?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@@Z
// FUNCTION: SHH 0x10c2e860 ?Clear@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAEXXZ
// FUNCTION: SHH 0x10c2e910 ?FreeNode@?$THashMulti@H@@AAEXPAU?$THashNodeMulti@H@@@Z
// FUNCTION: SHH 0x10c2e9b0 ?Clear@?$THashMulti@H@@QAEXXZ

template struct THashMulti<int>;
template struct THashMulti<StdAudioItem*>;
template THashNodeMulti<int>* THashNodeMulti<int>::GetNextWithKey(unsigned int);
